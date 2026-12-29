"""Lo comun de los mapas de las islas 2 y 3 y del infierno: dibujos, animaciones, colisiones, entradas y musica de una
escena de Unity.

No se ejecuta solo: lo llaman pack_world2_map.py, pack_world3_map.py y pack_world4_map.py con un `Isle`. Escribe, para la isla N:
    assets/map_wN_base_{n}.png        terreno ya compuesto (agua, islas y lo que siempre queda debajo del jugador)
    assets/map_wN_atlas_{n}.png       lo demas, recortado en piezas
    assets/map_ui/title_wN_*.png      titulos de las tarjetas de los jefes
    assets/audio/bgm_worldN.wav       musica (y bgm_worldN_piano.wav, si `Isle.piano`)
    shared/worldN_map_atlas.h         piezas, animaciones y orden de dibujo (tipos en shared/isle_map.h)
    core/src/worldmap/worldN_data.rs  colisiones, compuertas, entradas y pasadizos
Necesita Pillow, numpy y ffmpeg. Los SpriteAtlas y la musica se leen de los bundles sin UnityPy (unity_bundle.py).
"""
import argparse
import math
import re
import subprocess
import tempfile
from dataclasses import dataclass, field as attr
from pathlib import Path

import numpy as np
from PIL import Image

import unity_bundle
from atlas_packer import pack_items_multipage
from fsb_vorbis import clip_to_ogg
from world_map_scene import Names, Scene, default_clip, field, guid, levels_of, numbers, ref

ROOT = Path(__file__).resolve().parents[1]
PAGE = 1360
MARGIN = 4  # pixeles de verdad alrededor de cada pieza: sin ellos se ven costuras al filtrar
CELL = 224
FLAGS = [('NONE', 'boss_flag_noA_noContract', 17, 12), ('EXPERT', 'boss_flag_ANY_expert', 17, 12),
         ('EXPERT_S', 'boss_flag_S_expert', 17, 12), ('CONTRACT_A', 'boss_flag_A_contract', 17, 12),
         ('CONTRACT', 'boss_flag_noA_contract', 17, 12), ('SHADOW', 'boss_flag_shadow', 1, 3),
         ('RUN', 'level_flag_noA', 11, 10), ('RUN_A', 'level_flag_A', 11, 10), ('RUN_P', 'level_flag_P', 11, 10)]
GROUND, SORTED, OVER = range(3)
ALWAYS, OPEN, CLOSED, OPEN_LATE = range(4)


@dataclass
class Isle:
    number: int
    bounds: tuple           # Map.cameraProperties.bounds: izquierda, derecha, abajo, arriba
    tiles: tuple            # columnas y filas del terreno; en PSP cada pieza cae en una hoja de 512
    bundles: tuple
    gates: list             # (nombre, obstaculo de la escena, su bandera o None): bit i de las compuertas abiertas
    entries: list           # (id de worldmap/mod.rs sin ENTRY_, objeto de la escena)
    titles: list            # title_card_*, en el orden de `entries`
    skip: re.Pattern        # objetos que no se dibujan
    music: str              # bundle music_*
    bosses: int = 5
    shared_gates: dict = attr(default_factory=dict)  # SharedMapGate: {compuerta: niveles, cualquiera la abre}
    always_open: tuple = ()  # obstaculos que ya no dependen de ningun nivel del juego
    no_walls: tuple = ()     # objetos cuyo colisionador no cuenta
    first_flag: str = ''     # bandera de otra isla que siempre esta puesta
    canvas: tuple = ()       # lo que se hornea, si la camara ve mas alla de `bounds` (MapZoomOut); como `bounds`
    soft: tuple = ()         # [(patron, k)]: luces difuminadas, guardadas a 1/k. Lo fijo que las tapa no se hornea
    page: int = PAGE
    piano: str = ''          # bundle de la version de piano, si no la saca pack_missing_music.py

    def __post_init__(self):
        self.left, self.right, self.bottom, self.top = self.canvas or self.bounds
        self.width, self.height = round((self.right - self.left) * 100), round((self.top - self.bottom) * 100)
        self.gate_names = [g[1] for g in self.gates if g[1]]  # sin obstaculo solo hay bandera: van al final

    def soft_scale(self, name):
        return next((k for pattern, k in self.soft if re.match(pattern, name)), 1)


class Sprites:
    """Dibujos de los SpriteAtlas, con el sitio que ocupan respecto a su pivote."""

    def __init__(self, assets, bundles):
        self.items, self.done, self.assets = {}, {}, assets
        for name in bundles:
            for key, draw in unity_bundle.atlas_drawings(assets / 'StreamingAssets/AssetBundles' / f'atlas_{name}').items():
                self.items.setdefault(key, draw)

    def loose(self, name):
        """Los pocos que no van en un SpriteAtlas tienen su propia textura en el export."""
        text = (self.assets / 'Sprite' / (name + '.asset')).read_text(encoding='utf8')
        img = Image.open(self.assets / 'Texture2D' / (name + '.png')).convert('RGBA')
        x, y, w, h = (float(re.search(rf'm_Rect:.*?\n    {k}: (\S+)', text, re.S)[1]) for k in ('x', 'y', 'width', 'height'))
        pivot = numbers(field(text, 'm_Pivot'))
        img = img.crop((round(x), round(img.height - y - h), round(x + w), round(img.height - y)))
        return img, -pivot[0] * w, -(1 - pivot[1]) * h, float(field(text, 'm_PixelsToUnits'))

    def clean(self, name):
        """AssetRipper escribe dos veces algunos sprites, el segundo con _0."""
        short = re.sub(r'_\d$', '', name)
        return short if name not in self.items and short in self.items else name

    def __call__(self, name, scale=1):
        """(imagen, x, y): esquina superior izquierda en pixeles del mapa desde el pivote, hacia abajo."""
        name = self.clean(name)
        if name not in self.done:
            img, x, y, unit = self.items[name]() if name in self.items else self.loose(name)
            if abs(unit - 100) > .01 and not name.startswith('title_card'):  # PixelsToUnits propio: a pixeles del mapa
                k = 100 / unit
                img, x, y = img.resize((round(img.width * k), round(img.height * k)), Image.Resampling.LANCZOS), x * k, y * k
            self.done[name] = (img, x, y)
        img, x, y = self.done[name]
        if scale == 1:
            return img, x, y
        return img.resize((round(img.width * scale), round(img.height * scale)), Image.Resampling.LANCZOS), x * scale, y * scale


def placed(isle, sprites, name, matrix, tint=None):
    """(imagen, x, y) en pixeles del mapa."""
    img, x, y = sprites(name)
    a, b, c, d, px, py = matrix[:6]
    if abs(a - 1) + abs(d - 1) > .002:
        x, y = x * a, y * d
        img = img.resize((round(img.width * a), round(img.height * d)), Image.Resampling.LANCZOS)
    if tint and tint[:3] != [1, 1, 1]:
        rgb = np.asarray(img).astype(float)
        rgb[..., :3] *= tint[:3]
        img = Image.fromarray(rgb.astype(np.uint8))
    return img, round((px - isle.left) * 100 + x), round((isle.top - py) * 100 + y)


def shrink(img, x, y, k):
    """Reduce una luz a 1/k con su esquina en un multiplo de k. Se promedia con el alfa ya multiplicado."""
    left, top = x // k * k, y // k * k
    w, h = -((left - x - img.width) // k), -((top - y - img.height) // k)
    big = np.zeros((h * k, w * k, 4), np.float32)
    big[y - top:y - top + img.height, x - left:x - left + img.width] = np.asarray(img)
    big[..., :3] *= big[..., 3:] / 255
    small = big.reshape(h, k, w, k, 4).mean((1, 3))
    small[..., :3] *= 255 / np.maximum(small[..., 3:], .25)
    return Image.fromarray(np.clip(np.round(small), 0, 255).astype(np.uint8)), left // k, top // k


def over(canvas, img, x, y):
    layer = Image.new('RGBA', canvas.size)
    layer.paste(img, (x, y))
    canvas.alpha_composite(layer)


class Atlas:
    def __init__(self):
        self.items, self.frames, self.steps, self.anims = [], [], [], []
        self.known = {}

    def pieces(self, img, x, y, split, label, floor=6):
        """Recorta en celdas, tira lo vacio (alfa hasta `floor`) y ajusta cada una a lo que se ve: (primera, cuantas)."""
        key = (label, x, y)
        if key in self.known:
            return self.known[key]
        first, alpha = len(self.frames), np.asarray(img)[..., 3]
        big = Image.new('RGBA', (img.width + 2 * MARGIN, img.height + 2 * MARGIN))
        big.paste(img, (MARGIN, MARGIN))
        step = CELL if split else max(img.size)
        for top in range(0, img.height, step):
            for left in range(0, img.width, step):
                part = alpha[top:top + step, left:left + step] > floor
                if not part.any():
                    continue
                rows, cols = np.flatnonzero(part.any(1)), np.flatnonzero(part.any(0))
                l, t, w, h = left + cols[0], top + rows[0], cols[-1] - cols[0] + 1, rows[-1] - rows[0] + 1
                cut = big.crop((l, t, l + w + 2 * MARGIN, t + h + 2 * MARGIN))
                item = dict(name=f'{label}@{l},{t},{x},{y}', img=cut, w=cut.width, h=cut.height)
                self.items.append(item)
                self.frames.append((item, int(x + l), int(y + t), int(w), int(h)))
        self.known[key] = (first, len(self.frames) - first)
        return self.known[key]

    def anim(self, steps, fps, label, scale=1):
        key = tuple(steps)
        for i, a in enumerate(self.anims):
            if a[3] == key and a[2] == fps and a[5] == scale:
                return i
        self.anims.append((len(self.steps), len(steps), fps, key, label, scale))
        self.steps += steps
        return len(self.anims) - 1


def frames_of(d, sprites, assets, names):
    """[nombre de sprite] por paso y cuadros por segundo del clip por defecto (o el dibujo fijo)."""
    if d['animator'] and d['animator'][0]:
        clip = default_clip(assets, names, d['animator'][0])
        curves = [c for c in clip.curves if c.kind == 'sprite'] if clip else []
        own = '' if d['animator'][1] == d['node'] else d['name']  # la pieza que mueve cada curva
        curves = [c for c in curves if c.path.split('/')[-1] == own]
        if curves and len(curves[0].keys) > 1:
            keys = curves[0].keys
            ticks = max(1, round(clip.stop * clip.fps))
            step = []
            for i in range(ticks):
                step.append(sprites.clean(names[[k for k in keys if k.t <= i / clip.fps + 1e-4][-1].v[0]]))
            return step, clip.fps
    return [sprites.clean(d['sprite'])], 0


def gate_of(isle, gate):
    """(bit de compuerta o -1, cuando se ve) de lo que cuelga de un obstaculo. None: no se ve nunca."""
    if not gate or not gate[1]:
        return -1, ALWAYS
    if gate[0] in isle.always_open:
        return None if gate[1] == 'ToDisable' else (-1, ALWAYS)
    if gate[0] == 'Mausoleum':
        return len(isle.gates), OPEN if gate[1] == 'ToEnable' else CLOSED
    return isle.gate_names.index(gate[0]), OPEN if gate[1] == 'ToEnable' else CLOSED


def build_art(isle, scene, sprites, assets, names):
    atlas, draws, front = Atlas(), [], []
    # seeDisabledOnlyDuringTransition: lo nuevo no sale hasta que se quita lo viejo.
    late = {name for _, name, _, _, parts in scene.walk() for *_, b, s in parts if 'seeDisabledOnlyDuringTransition: 1' in b}
    for d in scene.drawings():
        if isle.skip.match(d['name']) or not d['sprite'] and not d['animator'] or d['name'] in ('Flag', 'Shadow', 'Coin'):
            continue
        if d['name'].startswith('Flag_') or not d['active'] or d['gate'] and d['gate'][0] == 'BoatmanEnabler':
            continue
        found = gate_of(isle, d['gate'])
        if not found:
            continue
        gate, when = found
        if when == OPEN and d['gate'][0] in late:
            when = OPEN_LATE
        steps, fps = frames_of(d, sprites, assets, names)
        if d['parallax']:
            front.append(dict(d, steps=steps, fps=fps))
            continue
        # Las orillas de orden 0 y 1 y los botes estan en el agua, donde el jugador no llega: van con el suelo.
        water = not d['sorted'] and d['order'] in (0, 1) and abs(d['depth']) < .01
        band = SORTED if d['order'] == 0 and not water else GROUND if d['order'] < 0 or water else OVER
        if d['layer'] != 3 and d['order'] > 0:
            band = OVER
        draws.append(dict(d, steps=steps, fps=fps, band=band, slot=gate, when=when, wave='Wave' in d['name']))
    draws.sort(key=lambda d: (d['band'], d['layer'], d['order'], -d['depth']))

    size = isle.width, isle.height
    base = Image.new('RGBA', size)
    fixed = lambda d: len(d['steps']) == 1 and d['slot'] < 0  # noqa: E731
    soft = lambda d: isle.soft_scale(d['steps'][0])  # noqa: E731
    ground = [d for d in draws if d['band'] == GROUND]
    lit = next((i for i, d in enumerate(ground) if soft(d) > 1), len(ground))
    loose = {id(d) for d in ground[lit:]}  # desde la primera luz, el suelo va por capas y no horneado
    baked = lambda d: d['band'] != SORTED and fixed(d) and id(d) not in loose  # noqa: E731
    # Lo fijo se hornea; a lo animado o con compuerta se le borra lo que le taparia algo fijo de encima.
    cover = np.ones((isle.height, isle.width), np.float32)
    covers = {}
    for d in reversed(ground):
        if baked(d):
            img, x, y = placed(isle, sprites, d['steps'][0], d['matrix'], d['tint'])
            layer = Image.new('L', size)
            layer.paste(img.getchannel('A'), (x, y))
            cover = cover * (1 - np.asarray(layer, np.float32) / 255)
        else:
            covers[id(d)] = cover
    for d in ground:
        if baked(d):
            over(base, *placed(isle, sprites, d['steps'][0], d['matrix'], d['tint']))
    # Lo fijo de encima va en una lamina por tramo: MapLayerChanger sube al jugador entre dos de ellas.
    lights = {d['order'] for d in draws if d['band'] == OVER and soft(d) > 1}
    cuts = sorted({order for _, order, _, _ in scene.layer_changers() if order > 0} | lights) + [32767]
    sheets = {}
    for d in draws:
        if d['band'] == OVER and fixed(d):
            tier = next(c for c in cuts if d['order'] <= c)
            if tier not in sheets:
                sheets[tier] = [Image.new('RGBA', size), 0]
            over(sheets[tier][0], *placed(isle, sprites, d['steps'][0], d['matrix'], d['tint']))
            sheets[tier][1] = d['order']

    layers = []
    for d in draws:
        if baked(d):
            continue
        steps, k = [], soft(d)
        for name in d['steps']:
            img, x, y = placed(isle, sprites, name, d['matrix'], d['tint'])
            label = f"{name}*{d['matrix'][0]:.3f}" if abs(d['matrix'][0] - 1) > .002 else name
            if d['band'] == GROUND and id(d) not in loose:
                hidden = Image.fromarray((covers[id(d)] * 255).astype(np.uint8))
                clip = Image.new('L', img.size)
                clip.paste(hidden, (-x, -y))
                a = np.asarray(img).copy()
                keep = np.asarray(clip, np.float32) / 255
                alpha = np.round(a[..., 3] * keep).astype(np.uint8)
                if (alpha != a[..., 3]).any():
                    label = f'{name}#{x},{y}'
                    a[..., 3] = alpha
                    img = Image.fromarray(a)
            ox, oy = round((d['matrix'][4] - isle.left) * 100), round((isle.top - d['matrix'][5]) * 100)
            if k > 1:
                small, x, y = shrink(img, x - ox, y - oy, k)
                steps.append(atlas.pieces(small, x, y, False, f'{label}/{k}', 0))
                continue
            split = max(img.size) > 420 and ('water' in name or 'ripple' in name or 'tent-flowers' in name)
            steps.append(atlas.pieces(img, x - ox, y - oy, split, label))
        anim = atlas.anim(steps, d['fps'], d['steps'][0], k)
        layers.append((anim, d['matrix'][4], d['matrix'][5], d['depth'], d['order'], d['band'], d['slot'], d['when'],
                       d['wave'], d['name']))
    for tier, (sheet, order) in sheets.items():
        steps = [atlas.pieces(sheet, 0, 0, True, f'top{tier}')]
        after = order if lights else tier  # una luz del mismo tramo va encima de lo que la precede
        at = next((i for i, l in enumerate(layers) if l[5] == OVER and l[4] > after), len(layers))
        layers.insert(at, (atlas.anim(steps, 0, f'top{tier}'), isle.left, isle.top, 0, order, OVER, -1, ALWAYS, False,
                           f'fijo de encima, hasta {tier}'))

    flags = []
    size_of = {name: scale for name, *_, scale in flag_spots(isle, scene)}
    for label, name, start, count in FLAGS:
        run = label.startswith('RUN')
        scale = next((size_of[f] for i, (_, _, f) in enumerate(isle.gates) if f and (i >= isle.bosses) == run), None)
        if scale is None:  # sin Run & Gun no hacen falta sus banderas
            flags.append((label, 0))
            continue
        steps = []
        for i in range(count):
            img, x, y = sprites(f'{name}_{start + i:04d}', scale)
            steps.append(atlas.pieces(img, round(x), round(y), False, f'{name}_{start + i:04d}'))
        flags.append((label, atlas.anim(steps, 12 if label == 'SHADOW' else 24, name)))
    if isle.first_flag:  # al otro lado del agua: si se llega aqui, ya se gano
        x, y, sx, sy = next(s[1:5] for s in flag_spots(isle, scene, [isle.first_flag]))
        anims = dict(flags)
        first_sorted = next(i for i, l in enumerate(layers) if l[5] == SORTED)
        layers.insert(first_sorted, (anims['SHADOW'], sx, sy, 0, 0, GROUND, -1, ALWAYS, False, isle.first_flag))
        layers.append((anims['CONTRACT_A'], x, y, 0, 100, OVER, -1, ALWAYS, False, isle.first_flag))
    return base, atlas, layers, flags, [parallax_layer(isle, sprites, atlas, d) for d in front]


def parallax_layer(isle, sprites, atlas, d):
    """MapParallaxLayer.UpdateComparative: (animacion, x, y, porcentaje, nombre); la posicion es (x, y) + camara * porcentaje."""
    img, x, y = placed(isle, sprites, d['steps'][0], d['matrix'], d['tint'])
    ox, oy = round((d['matrix'][4] - isle.left) * 100), round((isle.top - d['matrix'][5]) * 100)
    k = isle.soft_scale(d['steps'][0])
    if k > 1:
        img, x, y = shrink(img, x - ox, y - oy, k)
        steps = [atlas.pieces(img, x, y, False, f"{d['steps'][0]}/{k}", 0)]
    else:
        steps = [atlas.pieces(img, x - ox, y - oy, True, d['steps'][0])]
    rate, start = d['parallax']
    return atlas.anim(steps, 0, d['steps'][0], k), d['matrix'][4] - start[0], d['matrix'][5] - start[1], rate, d['name']


def flag_spots(isle, scene, wanted=None):
    """Por bandera: nombre, (x, y) del dibujo, (x, y) de la sombra, altura con la que se ordena, orden si va siempre
    encima (0: se ordena con el jugador) y escala. La sombra que queda bajo el terreno no se ve: va fuera del mapa."""
    out = {}
    for t, name, _, _, _ in scene.walk():
        if name.startswith('Flag_'):
            kids = {scene.objects[scene.nodes[k]['go']]['name']: k for k in scene.nodes[t]['kids']}
            cloth = scene.nodes[kids['Flag']]['kids'][0]
            a, z = scene.world(cloth), scene.world(kids['Flag'])[5]
            b = scene.world(kids['Shadow']) if 'Shadow' in kids else a
            if 'Shadow' in kids and any(d['order'] < -100 for d in scene.drawings_cache() if d['node'] == kids['Shadow']):
                b = [0, 0, 0, 0, -1000, -1000]
            over = next((d['order'] for d in scene.drawings_cache() if d['node'] == cloth and not d['sorted']), 0)
            out[name] = (name, a[4], a[5], b[4], b[5], z, over, a[0])
    return [out[f] for f in (wanted or [flag for *_, flag in isle.gates if flag])]


def poof_spots(isle, scene):
    out = {}
    for _, name, _, _, parts in scene.walk():
        for _, _, body, script in parts:
            if script in ('MapLevelDependentObstacle', 'SharedMapGate'):
                w = scene.world(ref(field(body, 'poofRoot')))
                out[name] = (w[4], w[5])
    return [out[gate] for gate in isle.gate_names]


def coin_of(scene):
    """(x, y, radio del colisionador, escala del dibujo, giro en grados)."""
    t = next(t for t, name, *_ in scene.walk() if name == 'Coin')
    w = scene.world(t)
    radius = next(data[2] for name, *_, kind, _, data in scene.colliders() if name == 'Coin' and kind == 'circle')
    return w[4], w[5], radius, math.hypot(w[0], w[1]), math.degrees(math.atan2(w[1], w[0]))


def write_header(isle, atlas, layers, flags, front, scene, pages):
    w = f'W{isle.number}_'
    page_of = lambda it: (it['page'], it['ax'] + MARGIN, it['ay'] + MARGIN)  # noqa: E731
    out = ['#pragma once',
           f'// Generado por tools/pack_world{isle.number}_map.py desde scene_map_world_{isle.number}.unity. No editar a mano.',
           '#include "isle_map.h"', '',
           f'const float {w}LEFT = {isle.left}f, {w}RIGHT = {isle.right}f, {w}TOP = {isle.top}f, {w}BOTTOM = {isle.bottom}f;',
           f'const int {w}COLUMNS = {isle.tiles[0]};', f'const int {w}ROWS = {isle.tiles[1]};',
           f'const int {w}PAGES = {len(pages)};', f'const int {w}GATES = {len(isle.gate_names)};',
           f'const int {w}FLAG_COUNT = {len([g for g in isle.gates if g[2]])};', '',
           f'static const SpriteFrame {w}FRAMES[{len(atlas.frames)}] = {{']
    for it, x, y, width, height in atlas.frames:
        p, ax, ay = page_of(it)
        out.append(f'    {{{p}, {ax}, {ay}, {width}, {height}, {x}, {y}}},')
    out += ['};', '', f'static const IsleStep {w}STEPS[{len(atlas.steps)}] = {{']
    row = [f'{{{a}, {n}}}' for a, n in atlas.steps]
    out += ['    ' + ', '.join(row[i:i + 10]) + ',' for i in range(0, len(row), 10)]
    out += ['};', '', f'static const IsleAnim {w}ANIMS[{len(atlas.anims)}] = {{']
    out += [f'    {{{a}, {n}, {fps:.1f}f{f", {k}.0f" if k > 1 else ""}}}, // {i}: {label}'
            for i, (a, n, fps, _, label, k) in enumerate(atlas.anims)]
    bands = ('ISLE_GROUND', 'ISLE_SORTED', 'ISLE_OVER')
    whens = ('ISLE_ALWAYS', 'ISLE_OPEN', 'ISLE_CLOSED', 'ISLE_OPEN_LATE')
    out += ['};', '', '// En orden de dibujo; las ISLE_SORTED se mezclan con el jugador por `depth`.',
            f'const int {w}LAYER_COUNT = {len(layers)};', f'static const IsleLayer {w}LAYERS[{w}LAYER_COUNT] = {{']
    for anim, x, y, depth, order, band, gate, when, wave, name in layers:
        order = order if band == OVER else 0
        out.append(f'    {{{anim}, {x:.3f}f, {y:.3f}f, {depth:.3f}f, {order}, {bands[band]}, {gate}, {whens[when]}, '
                   f'{"true" if wave else "false"}}}, // {name}')
    out += ['};', '', '// En el orden de IsleFlag', f'static const uint8_t {w}FLAG_ANIMS[ISLE_FLAG_KINDS] = {{'
            + ', '.join(str(anim) for _, anim in flags) + '};', '',
            f'static const IsleFlagSpot {w}FLAG_SPOTS[{w}FLAG_COUNT] = {{']
    out += ['    {' + ', '.join(f'{v:.3f}f' for v in spot[1:6]) + f', {spot[6]}}}, // {spot[0]}'
            for spot in flag_spots(isle, scene)]
    out += ['};', '', '// MapLevelDependentObstacle.poofRoot', f'static const float {w}POOF[{w}GATES][2] = {{']
    out += [f'    {{{x:.3f}f, {y:.3f}f}}, // {g[0]}' for (x, y), g in zip(poof_spots(isle, scene), isle.gates)]
    x, y, _, scale, angle = coin_of(scene)
    out += ['};', '', f'const float {w}COIN_X = {x:.3f}f, {w}COIN_Y = {y:.3f}f, {w}COIN_SCALE = {scale:.2f}f;']
    if front:
        out += ['', '// MapParallaxLayer, delante de todo y en orden: la posicion es (x, y) + camara * rate.',
                f'const int {w}FRONT_COUNT = {len(front)};', f'static const IsleParallax {w}FRONT[{w}FRONT_COUNT] = {{']
        out += [f'    {{{anim}, {x:.3f}f, {y:.3f}f, {rate:.2f}f}}, // {name}' for anim, x, y, rate, name in front] + ['};']
    if isle.canvas:
        left, right, bottom, top = isle.bounds
        out += ['', f'const float {w}COIN_ANGLE = {angle:.1f}f;', '// Map.cameraProperties.bounds: lo horneado (LEFT, RIGHT...) es mas '
                'grande, porque al alejarse la camara se ve mas alla.',
                f'const float {w}CAM_LEFT = {left}f, {w}CAM_RIGHT = {right}f, {w}CAM_TOP = {top}f, {w}CAM_BOTTOM = {bottom}f;']
    (ROOT / f'shared/world{isle.number}_map_atlas.h').write_text('\n'.join(out) + '\n', encoding='utf8', newline='\n')


def write_core(isle, scene):
    f = lambda v: f'{v:.3f}'  # noqa: E731
    gate_name = lambda slot: f'MAP{isle.number}_GATE_{isle.gates[slot][0]}' if slot >= 0 else '0'  # noqa: E731
    walls, circles = {(-1, 0): []}, []
    flags = {g[2]: i for i, g in enumerate(isle.gates) if g[2]}
    for name, parent, active, gate, kind, trigger, data in scene.colliders():
        if trigger or gate and gate[0] == 'BoatmanEnabler' or not active and not gate or name in isle.no_walls:
            continue
        # Las dos caras del mausoleo chocan igual: siempre esta puesto.
        found = gate_of(isle, gate) if not gate or gate[0] != 'Mausoleum' else (-1, ALWAYS)
        if not found:
            continue
        slot, when = found
        if name.startswith('Flag_'):
            if name not in flags:
                continue
            slot, when = flags[name], OPEN
        if kind == 'circle':
            circles.append((slot, when, data, name))
            continue
        if kind == 'box':
            x, y, hw, hh = data
            data = [(x - hw, y - hh), (x + hw, y - hh), (x + hw, y + hh), (x - hw, y + hh), (x - hw, y - hh)]
        walls.setdefault((slot, when), []).append((name if name != 'Colliders' else 'orilla', data))
    when_name = ('Always', 'Open', 'Closed')
    out = [f'// Generado por tools/pack_world{isle.number}_map.py desde scene_map_world_{isle.number}.unity. No editar a mano.',
           'use super::When::*;', 'use super::*;', '',
           '// Map.cameraProperties.bounds', f'pub const LEFT: f32 = {isle.bounds[0]};', f'pub const RIGHT: f32 = {isle.bounds[1]};',
           f'pub const BOTTOM: f32 = {isle.bounds[2]};', f'pub const TOP: f32 = {isle.bounds[3]};']
    first = next(p for t, n, _, _, p in scene.walk() if n == 'Map')
    first = next(b for _, _, b, s in first if s == 'Map')
    node = scene.blocks[ref(field(first, 'firstNode'))][1]
    spawn = entry_of(scene, ref(field(node, 'm_GameObject')))
    out += ['// Map.firstNode + returnPositions.singlePlayer', f'pub const SPAWN: (f32, f32) = ({f(spawn[3])}, {f(spawn[4])});', '',
            'pub const WALLS: &[Wall] = &[']
    for (slot, when), rows in sorted(walls.items()):
        for name, data in rows:
            out.append(f'    // {name}')
            out.append(f'    Wall {{ gate: {gate_name(slot)}, when: {when_name[when]}, points: &[')
            pts = [f'[{f(x)}, {f(y)}]' for x, y in data]
            out += ['        ' + ', '.join(pts[i:i + 5]) + ',' for i in range(0, len(pts), 5)]
            out.append('    ] },')
    out += ['];', '', 'pub const CIRCLES: &[Circle] = &[']
    for slot, when, (x, y, r), name in circles:
        out.append(f'    Circle {{ gate: {gate_name(slot)}, when: {when_name[when]}, x: {f(x)}, y: {f(y)}, r: {f(r)} }}, // {name}')
    out += ['];', '', '// MapLayerChanger: al cruzarlos el jugador cambia de orden de dibujo (negativo: detras de la montana).',
            'pub const PASSAGES: &[Passage] = &[']
    for name, order, gate, data in scene.layer_changers():
        slot, when = gate_of(isle, gate)
        pts = ', '.join(f'[{f(x)}, {f(y)}]' for x, y in data)
        out.append(f'    Passage {{ order: {order}, gate: {gate_name(slot)}, when: {when_name[when]}, points: &[{pts}] }}, // {name}')
    out += ['];', '', '// MapLevelLoader: posicion + interactionPoint, interactionDistance y returnPositions.singlePlayer',
            'pub const ENTRIES: &[EntryDef] = &[']
    for label, name in isle.entries:
        go = next(scene.nodes[t]['go'] for t, n, *_ in scene.walk() if n == name)
        if name == 'Mausoleum':
            go = next(scene.nodes[t]['go'] for t, n, _, g, _ in scene.walk() if n == 'ToDisable' and g[0] == 'Mausoleum')
        x, y, dist, rx, ry = entry_of(scene, go)
        out.append(f'    EntryDef {{ id: ENTRY_{label}, point: ({f(x)}, {f(y)}), distance: {dist:.2f}, ret: ({f(rx)}, {f(ry)}) }},')
    x, y, radius, *_ = coin_of(scene)
    out += ['];', '', f'pub const COIN: (f32, f32, f32) = ({f(x)}, {f(y)}, {f(radius)});']
    out += camera_zones(scene)
    (ROOT / f'core/src/worldmap/world{isle.number}_data.rs').write_text('\n'.join(out) + '\n', encoding='utf8', newline='\n')


def camera_zones(scene):
    """MapZoomOut y ChangeLightingZone: solo los hay en el infierno."""
    f = lambda v: f'{v:.3f}'  # noqa: E731
    out, boxes = [], {name: data for name, *_, kind, _, data in scene.colliders() if kind == 'box'}
    for t, name, _, _, parts in scene.walk():
        for _, _, body, script in parts:
            if script not in ('MapZoomOut', 'ChangeLightingZone'):
                continue
            w, area = scene.world(t), ', '.join(f(v) for v in boxes[name])
            if script == 'MapZoomOut':
                out += ['', '// MapZoomOut: al subir la escalera del casino la camara se aleja.',
                        f"pub const ZOOM: ZoomOut = ZoomOut {{ x: {f(w[4])}, y: {f(w[5])}, area: ({area}), "
                        f"max: {float(field(body, '_maxZoomOut'))} }};"]
            else:
                low = re.search(r'_minTint: \{r: ([\d.]+)', body)[1]
                out += ['', '// ChangeLightingZone: en la cueva de la entrada el jugador va a oscuras.',
                        f"pub const SHADE: Shade = Shade {{ x: {f(w[4])}, y: {f(w[5])}, area: ({area}), "
                        f"reach: {float(field(body, '_maxDistance'))}, min: {float(low):.4f} }};"]
    return out


def entry_of(scene, go):
    t = next(i for i, n in scene.nodes.items() if n['go'] == go)
    w = scene.world(t)
    body = next(scene.blocks[c][1] for c in scene.objects[go]['parts'] if 'interactionPoint' in scene.blocks[c][1])
    p = numbers(field(body, 'interactionPoint'))
    back = numbers(re.search(r'singlePlayer: (.*)', body)[1])
    return w[4] + p[0], w[5] + p[1], float(field(body, 'interactionDistance')), w[4] + back[0], w[5] + back[1]


def check_gates(isle, scene):
    """Cada compuerta y cada bandera dependen de un solo nivel, y es el mismo; las compartidas, de los que dice `isle`."""
    seen = {}
    for _, name, _, _, parts in scene.walk():
        for _, _, body, script in parts:
            if script in ('MapLevelDependentObstacle', 'SharedMapGate', 'MapFlagpole'):
                seen[name] = levels_of(body)
    level_of = {label: seen[flag] for label, _, flag in isle.gates if flag}
    for label, gate, flag in isle.gates:
        if not gate:
            continue
        if flag:
            assert len(seen[gate]) == 1 and seen[gate] == seen[flag], (label, seen[gate], seen[flag])
        else:
            assert sorted(seen[gate]) == sorted(sum((level_of[n] for n in isle.shared_gates[label]), [])), label


def music(bundle, assets, out):
    with tempfile.TemporaryDirectory() as tmp:
        raw = Path(tmp) / 'in.ogg'
        raw.write_bytes(clip_to_ogg(assets / 'StreamingAssets/AssetBundles' / bundle))
        subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', str(raw), '-ar', '22050', '-ac', '2', '-c:a', 'pcm_s16le',
                        '-map_metadata', '-1', '-fflags', '+bitexact', str(out)], check=True)


def main(isle, doc):
    ap = argparse.ArgumentParser(description=doc, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--assets', type=Path)
    ap.add_argument('--guids', type=Path, default=ROOT / 'build/unity_guids_map.json')
    ap.add_argument('--no-audio', action='store_true')
    args = ap.parse_args()
    if not args.assets:
        root = subprocess.run(['git', 'config', '--get', 'cuphead.unityRoot'], cwd=ROOT, capture_output=True, text=True).stdout
        args.assets = Path(root.strip()) / 'Assets'
    args.guids.parent.mkdir(exist_ok=True)
    names = Names(args.assets, args.guids)
    scene = Scene(args.assets / f'_CUPHEAD/Scenes/Maps/scene_map_world_{isle.number}.unity', names)
    check_gates(isle, scene)
    write_core(isle, scene)
    sprites = Sprites(args.assets, isle.bundles)
    base, atlas, layers, flags, front = build_art(isle, scene, sprites, args.assets, names)
    pages = pack_items_multipage(atlas.items, isle.page, 1)
    write_header(isle, atlas, layers, flags, front, scene, pages)
    art, (columns, rows) = ROOT / 'assets', isle.tiles
    for i in range(columns * rows):
        # Los mismos cortes que worldmap2.cpp: divisiones enteras del ancho y del alto.
        c, r = i % columns, i // columns
        box = [isle.width * c // columns, isle.height * r // rows, isle.width * (c + 1) // columns, isle.height * (r + 1) // rows]
        base.crop(box).convert('RGB').save(art / f'map_w{isle.number}_base_{i}.png')
    for i, page in enumerate(pages):
        page.save(art / f'map_w{isle.number}_atlas_{i}.png')
    for name in isle.titles:
        # Recortado como los de la isla 1: el nombre queda a la misma altura y el centro de la tarjeta no se mueve.
        img, *_ = sprites(f'title_card_{name}')
        filled, cols = np.nonzero(np.asarray(img)[..., 3] > 8)
        half = max(img.width // 2 - cols.min(), cols.max() + 1 - img.width // 2)
        img.crop((img.width // 2 - half, 46, img.width // 2 + half, filled.max() + 1)).save(
            art / f'map_ui/title_w{isle.number}_{name}.png')
    if not args.no_audio:
        music(isle.music, args.assets, art / f'audio/bgm_world{isle.number}.wav')
        if isle.piano:
            music(isle.piano, args.assets, art / f'audio/bgm_world{isle.number}_piano.wav')
    print(f'{len(pages)} paginas, {len(atlas.frames)} piezas, {len(atlas.anims)} animaciones, {len(layers)} capas')
