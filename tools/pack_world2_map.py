"""Mapa de Inkwell Isle Two desde `scene_map_world_2.unity`: dibujos, animaciones, colisiones, entradas y musica.

    python tools/pack_world2_map.py --assets <export de Unity>/Assets [--guids cache.json]

Escribe:
    assets/map_w2_base_{0..3}.png     terreno ya compuesto (agua, islas y lo que siempre queda debajo del jugador)
    assets/map_w2_atlas_{n}.png       lo demas, recortado en piezas
    assets/map_ui/title_w2_*.png      titulos de las tarjetas de los cinco jefes
    assets/audio/bgm_world2.wav       musica
    shared/world2_map_atlas.h         piezas, animaciones y orden de dibujo
    core/src/worldmap/world2_data.rs  colisiones, compuertas, entradas y pasadizos
Necesita UnityPy, Pillow, numpy y ffmpeg (como pack_world1_extras.py).
"""
import argparse
import re
import subprocess
import tempfile
from pathlib import Path

import numpy as np
import UnityPy
from PIL import Image

from atlas_packer import pack_items_multipage
from world_map_scene import Names, Scene, default_clip, field, guid, levels_of, numbers, ref

ROOT = Path(__file__).resolve().parents[1]
LEFT, RIGHT, TOP, BOTTOM = -15.6, 12.7, 12.5, -14.7  # Map.cameraProperties.bounds
WIDTH, HEIGHT = 2830, 2720
TILE_W, TILE_H = WIDTH // 2, HEIGHT // 2  # en PSP cada una cae en una hoja de 512 a 3/8, un texel por pixel
PAGE = 1360
MARGIN = 4  # pixeles de verdad alrededor de cada pieza: sin ellos se ven costuras al filtrar
CELL = 224
BUNDLES = ('world_2', 'world_2_common', 'world_2_common2', 'map_common', 'world_1', 'world_1_common', 'world_3',
           'world_3_common', 'titlecards_w2')

# Compuertas: bit i de `unlocked_gates` y de la mascara de banderas. El nombre es el del obstaculo de la escena.
GATES = [('BARONESS', 'Gate Baroness', 'Flag_Baroness'), ('DJIMMI', 'Gate Genie', 'Flag_Genie'),
         ('CLOWN', 'Gate Clown', 'Flag_Clown'), ('GRIM', 'Gate Dragon', 'Flag_Dragon'),
         ('WALLY', 'Bridge Bird', 'Flag_Birdhouse'), ('CIRCUS', 'Gate Level 2-1', 'Flag_2-1'),
         ('FUNHOUSE', 'Gate Level 2-2', 'Flag_2-2')]
# Entradas: id de worldmap/mod.rs y objeto de la escena.
ENTRIES = [('BARONESS', 'Baroness'), ('DJIMMI', 'Genie'), ('CLOWN', 'Clown'), ('GRIM', 'Dragon'), ('WALLY', 'Birdhouse'),
           ('CIRCUS', 'Platforming 2-1'), ('FUNHOUSE', 'Platforming 2-2'), ('SHOP_2', 'Shop'),
           ('MAUSOLEUM_2', 'Mausoleum'), ('DIE_HOUSE_1', 'DiceHouse1'), ('DIE_HOUSE_2', 'DiceHouse2')]
TITLES = ['baroness', 'genie', 'clown', 'dragon', 'bird']  # en el orden de ENTRIES
# Lo que no va: el barquero es del DLC, a Peanutgirl y al cuarto barbero los enciende el dialogo, y Quadratus es invisible
# (alfa 0) hasta que se le habla.
SKIP = re.compile(r'(Boatman|Boat|Blink|Peanutgirl|EntitySprite|d)$')
FLAGS = [('NONE', 'boss_flag_noA_noContract', 17, 12), ('EXPERT', 'boss_flag_ANY_expert', 17, 12),
         ('EXPERT_S', 'boss_flag_S_expert', 17, 12), ('CONTRACT_A', 'boss_flag_A_contract', 17, 12),
         ('CONTRACT', 'boss_flag_noA_contract', 17, 12), ('SHADOW', 'boss_flag_shadow', 1, 3),
         ('RUN', 'level_flag_noA', 11, 10), ('RUN_A', 'level_flag_A', 11, 10), ('RUN_P', 'level_flag_P', 11, 10)]
GROUND, SORTED, OVER = range(3)


class Sprites:
    """Dibujos de los SpriteAtlas, con el sitio que ocupan respecto a su pivote."""

    def __init__(self, assets):
        self.items, self.done = {}, {}
        for name in BUNDLES:
            env = UnityPy.load(str(assets / 'StreamingAssets/AssetBundles' / f'atlas_{name}'))
            atlas = next(o.read() for o in env.objects if o.type.name == 'SpriteAtlas')
            render = {self.key(k[0]): v for k, v in atlas.m_RenderDataMap}
            for o in env.objects:
                if o.type.name == 'Sprite':
                    s = o.read()
                    self.items.setdefault(s.m_Name, (s, render[self.key(s.m_RenderDataKey[0])]))

    @staticmethod
    def key(g):
        return (g.data_0_, g.data_1_, g.data_2_, g.data_3_) if hasattr(g, 'data_0_') else str(g)

    def clean(self, name):
        """AssetRipper escribe dos veces algunos sprites, el segundo con _0."""
        return name if name in self.items else re.sub(r'_\d$', '', name)

    def __call__(self, name):
        """(imagen, x, y): esquina superior izquierda en pixeles desde el pivote, hacia abajo."""
        name = self.clean(name)
        if name not in self.done:
            s, r = self.items[name]
            img = s.image.convert('RGBA')
            assert s.m_PixelsToUnits == 100, name
            x = r.textureRectOffset.x - s.m_Pivot.x * s.m_Rect.width
            y = s.m_Pivot.y * s.m_Rect.height - r.textureRectOffset.y - img.height
            self.done[name] = (img, x, y)
        return self.done[name]


def placed(sprites, name, matrix, tint=None):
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
    return img, round((px - LEFT) * 100 + x), round((TOP - py) * 100 + y)


def over(canvas, img, x, y):
    layer = Image.new('RGBA', canvas.size)
    layer.paste(img, (x, y))
    canvas.alpha_composite(layer)


class Atlas:
    def __init__(self):
        self.items, self.frames, self.steps, self.anims = [], [], [], []
        self.known = {}

    def pieces(self, img, x, y, split, label):
        """Recorta en celdas, tira lo vacio y ajusta cada una a lo que se ve. Devuelve (primera, cuantas)."""
        key = (label, x, y)
        if key in self.known:
            return self.known[key]
        first, alpha = len(self.frames), np.asarray(img)[..., 3]
        big = Image.new('RGBA', (img.width + 2 * MARGIN, img.height + 2 * MARGIN))
        big.paste(img, (MARGIN, MARGIN))
        step = CELL if split else max(img.size)
        for top in range(0, img.height, step):
            for left in range(0, img.width, step):
                part = alpha[top:top + step, left:left + step] > 6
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

    def anim(self, steps, fps, label):
        key = tuple(steps)
        for i, a in enumerate(self.anims):
            if a[3] == key and a[2] == fps:
                return i
        self.anims.append((len(self.steps), len(steps), fps, key, label))
        self.steps += steps
        return len(self.anims) - 1


def frames_of(d, sprites, assets, names):
    """[nombre de sprite] por paso y cuadros por segundo del clip por defecto (o el dibujo fijo)."""
    if d['animator']:
        clip = default_clip(assets, names, d['animator'][0])
        curves = [c for c in clip.curves if c.kind == 'sprite'] if clip else []
        curves = [c for c in curves if not c.path or c.path.split('/')[-1] == d['name']]
        if curves and len(curves[0].keys) > 1:
            keys = curves[0].keys
            ticks = max(1, round(clip.stop * clip.fps))
            step = []
            for i in range(ticks):
                step.append(sprites.clean(names[[k for k in keys if k.t <= i / clip.fps + 1e-4][-1].v[0]]))
            return step, clip.fps
    return [sprites.clean(d['sprite'])], 0


def build_art(scene, sprites, assets, names):
    atlas, draws = Atlas(), []
    for d in scene.drawings():
        gate, when = -1, 0  # when: 0 siempre, 1 con la compuerta abierta, 2 cerrada
        if SKIP.match(d['name']) or not d['sprite'] and not d['animator'] or d['name'] in ('Flag', 'Shadow', 'Coin'):
            continue
        if d['name'].startswith('Flag_') or not d['active']:
            continue
        if d['gate'] and d['gate'][0] == 'BoatmanEnabler':
            continue
        if d['gate'] and d['gate'][0] == 'Mausoleum':
            gate, when = len(GATES), 1 if d['gate'][1] == 'ToEnable' else 2
        elif d['gate'] and d['gate'][1]:
            index = [g[1] for g in GATES].index(d['gate'][0]) if d['gate'][0] != 'Bridge Arcade' else None
            if index is None:  # el puente del arcade no depende de ningun nivel del juego: siempre esta puesto
                if d['gate'][1] == 'ToDisable':
                    continue
            else:
                gate, when = index, 1 if d['gate'][1] == 'ToEnable' else 2
        steps, fps = frames_of(d, sprites, assets, names)
        # Las orillas de orden 0 y 1 y los botes estan en el agua, donde el jugador no llega: van con el suelo.
        water = not d['sorted'] and d['order'] in (0, 1) and abs(d['depth']) < .01
        band = SORTED if d['order'] == 0 and not water else GROUND if d['order'] < 0 or water else OVER
        if d['layer'] != 3 and d['order'] > 0:
            band = OVER
        draws.append(dict(d, steps=steps, fps=fps, band=band, slot=gate, when=when, wave='Wave' in d['name']))
    draws.sort(key=lambda d: (d['band'], d['layer'], d['order'], -d['depth']))

    base, top = Image.new('RGBA', (WIDTH, HEIGHT)), Image.new('RGBA', (WIDTH, HEIGHT))
    fixed = lambda d: len(d['steps']) == 1 and d['slot'] < 0  # noqa: E731
    ground = [d for d in draws if d['band'] == GROUND]
    # Lo fijo se hornea; a lo animado o con compuerta se le borra lo que le taparia algo fijo de encima.
    cover = np.ones((HEIGHT, WIDTH), np.float32)
    covers = {}
    for d in reversed(ground):
        if fixed(d):
            img, x, y = placed(sprites, d['steps'][0], d['matrix'], d['tint'])
            layer = Image.new('L', (WIDTH, HEIGHT))
            layer.paste(img.getchannel('A'), (x, y))
            cover = cover * (1 - np.asarray(layer, np.float32) / 255)
        else:
            covers[id(d)] = cover
    for d in ground:
        if fixed(d):
            over(base, *placed(sprites, d['steps'][0], d['matrix'], d['tint']))
    for d in draws:
        if d['band'] == OVER and fixed(d):
            over(top, *placed(sprites, d['steps'][0], d['matrix'], d['tint']))

    layers = []
    for d in draws:
        if d['band'] != SORTED and fixed(d):
            continue
        steps = []
        for name in d['steps']:
            img, x, y = placed(sprites, name, d['matrix'], d['tint'])
            label = name
            if d['band'] == GROUND:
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
            ox, oy = round((d['matrix'][4] - LEFT) * 100), round((TOP - d['matrix'][5]) * 100)
            split = max(img.size) > 420 and ('water' in name or 'ripple' in name or 'tent-flowers' in name)
            steps.append(atlas.pieces(img, x - ox, y - oy, split, label))
        anim = atlas.anim(steps, d['fps'], d['steps'][0])
        layers.append((anim, d['matrix'][4], d['matrix'][5], d['depth'], d['band'], d['slot'], d['when'], d['wave'],
                       d['name']))
    over_steps = [atlas.pieces(top, 0, 0, True, 'top')]
    layers.append((atlas.anim(over_steps, 0, 'top'), LEFT, TOP, 0, OVER, -1, 0, False, 'world2_top-pieces'))

    flags = []
    for label, name, start, count in FLAGS:
        steps = []
        for i in range(count):
            img, x, y = sprites(f'{name}_{start + i:04d}')
            steps.append(atlas.pieces(img, round(x), round(y), False, f'{name}_{start + i:04d}'))
        flags.append((label, atlas.anim(steps, 12 if label == 'SHADOW' else 24, name)))
    # La bandera de Cagney, al otro lado del agua: si se llega aqui, ya se le gano.
    cloth = next(k for t, n, *_ in scene.walk() if n == 'Flag_Flower' for k in scene.nodes[t]['kids'])
    spots = {scene.objects[scene.nodes[k]['go']]['name']: scene.world(k) for k in scene.nodes[scene.nodes[cloth]['father']]['kids']}
    spots['Flag'] = next(scene.world(scene.nodes[k]['kids'][0]) for k in scene.nodes[scene.nodes[cloth]['father']]['kids']
                         if scene.nodes[k]['kids'])
    anims = dict(flags)
    first_sorted = next(i for i, l in enumerate(layers) if l[4] == SORTED)
    layers.insert(first_sorted, (anims['SHADOW'], *spots['Shadow'][4:6], 0, GROUND, -1, 0, False, 'Flag_Flower'))
    layers.append((anims['CONTRACT_A'], *spots['Flag'][4:6], 0, OVER, -1, 0, False, 'Flag_Flower'))
    return base, atlas, layers, flags


def flag_spots(scene):
    """Por compuerta: (x, y) del dibujo de la bandera, (x, y) de la sombra y altura con la que se ordena."""
    out = {}
    for t, name, _, _, _ in scene.walk():
        if name.startswith('Flag_'):
            kids = {scene.objects[scene.nodes[k]['go']]['name']: k for k in scene.nodes[t]['kids']}
            cloth = scene.nodes[kids['Flag']]['kids'][0]
            a, z = scene.world(cloth), scene.world(kids['Flag'])[5]
            b = scene.world(kids['Shadow']) if 'Shadow' in kids else a
            out[name] = (a[4], a[5], b[4], b[5], z)
    return [out[flag] for _, _, flag in GATES]


def poof_spots(scene):
    out = {}
    for _, name, _, _, parts in scene.walk():
        for _, _, body, script in parts:
            if script == 'MapLevelDependentObstacle':
                w = scene.world(ref(field(body, 'poofRoot')))
                out[name] = (w[4], w[5])
    return [out[gate] for _, gate, _ in GATES]


def write_header(atlas, layers, flags, scene, pages):
    page_of = lambda it: (it['page'], it['ax'] + MARGIN, it['ay'] + MARGIN)  # noqa: E731
    out = ['#pragma once', '// Generado por tools/pack_world2_map.py desde scene_map_world_2.unity. No editar a mano.',
           '#include "atlas_types.h"', '',
           f'const float W2_LEFT = {LEFT}f, W2_RIGHT = {RIGHT}f, W2_TOP = {TOP}f, W2_BOTTOM = {BOTTOM}f;',
           f'const int W2_TILE_W = {TILE_W};', f'const int W2_TILE_H = {TILE_H};',
           f'const int W2_PAGES = {len(pages)};', f'const int W2_GATES = {len(GATES)};', '',
           'struct W2Step { uint16_t first; uint8_t count; };  // piezas de un cuadro: W2_FRAMES[first ...]',
           'struct W2Anim { uint16_t first; uint8_t steps; float fps; };  // cuadros: W2_STEPS[first ...]',
           'enum W2Band : uint8_t { W2_GROUND, W2_SORTED, W2_OVER };',
           'enum W2When : uint8_t { W2_ALWAYS, W2_OPEN, W2_CLOSED };',
           '// depth: altura del objeto en el mapa (MapSprite pone z = y). gate: bit de compuerta, W2_GATES = mausoleo, -1 ninguna.',
           'struct W2Layer { uint8_t anim; float wx, wy, depth; W2Band band; int8_t gate; W2When when; bool wave; };',
           'struct W2FlagSpot { float wx, wy, shadow_x, shadow_y, depth; };', '',
           f'static const SpriteFrame W2_FRAMES[{len(atlas.frames)}] = {{']
    for it, x, y, w, h in atlas.frames:
        p, ax, ay = page_of(it)
        out.append(f'    {{{p}, {ax}, {ay}, {w}, {h}, {x}, {y}}},')
    out += ['};', '', f'static const W2Step W2_STEPS[{len(atlas.steps)}] = {{']
    row = [f'{{{a}, {n}}}' for a, n in atlas.steps]
    out += ['    ' + ', '.join(row[i:i + 10]) + ',' for i in range(0, len(row), 10)]
    out += ['};', '', f'static const W2Anim W2_ANIMS[{len(atlas.anims)}] = {{']
    out += [f'    {{{a}, {n}, {fps:.1f}f}}, // {i}: {label}' for i, (a, n, fps, _, label) in enumerate(atlas.anims)]
    bands = ('W2_GROUND', 'W2_SORTED', 'W2_OVER')
    whens = ('W2_ALWAYS', 'W2_OPEN', 'W2_CLOSED')
    out += ['};', '', '// En orden de dibujo; las W2_SORTED se mezclan con el jugador por `depth`.',
            f'const int W2_LAYER_COUNT = {len(layers)};', 'static const W2Layer W2_LAYERS[W2_LAYER_COUNT] = {']
    for anim, x, y, depth, band, gate, when, wave, name in layers:
        out.append(f'    {{{anim}, {x:.3f}f, {y:.3f}f, {depth:.3f}f, {bands[band]}, {gate}, {whens[when]}, '
                   f'{"true" if wave else "false"}}}, // {name}')
    out += ['};', '', 'enum W2FlagAnim : uint8_t {']
    out += [f'    W2_FLAG_{label} = {anim},' for label, anim in flags]
    out += ['};', '', 'static const W2FlagSpot W2_FLAG_SPOTS[W2_GATES] = {']
    out += ['    {' + ', '.join(f'{v:.3f}f' for v in spot) + f'}}, // {g[0]}' for spot, g in zip(flag_spots(scene), GATES)]
    out += ['};', '', '// MapLevelDependentObstacle.poofRoot', 'static const float W2_POOF[W2_GATES][2] = {']
    out += [f'    {{{x:.3f}f, {y:.3f}f}}, // {g[0]}' for (x, y), g in zip(poof_spots(scene), GATES)]
    coin = next(scene.world(t) for t, name, *_ in scene.walk() if name == 'Coin')
    out += ['};', '', f'const float W2_COIN_X = {coin[4]:.3f}f, W2_COIN_Y = {coin[5]:.3f}f, W2_COIN_SCALE = {coin[0]:.2f}f;']
    (ROOT / 'shared/world2_map_atlas.h').write_text('\n'.join(out) + '\n', encoding='utf8', newline='\n')


def write_core(scene):
    f = lambda v: f'{v:.3f}'  # noqa: E731
    walls, circles, triggers = {(-1, 0): []}, [], []
    for name, parent, active, gate, kind, trigger, data in scene.colliders():
        if gate and gate[0] == 'BoatmanEnabler' or not active and not gate or name in ('Peanutgirl', 'd'):
            continue
        slot, when = -1, 0
        if gate and gate[1] and gate[0] not in ('Bridge Arcade', 'Mausoleum'):
            slot, when = [g[1] for g in GATES].index(gate[0]), 1 if gate[1] == 'ToEnable' else 2
        elif gate == ('Bridge Arcade', 'ToDisable'):
            continue
        if name.startswith('Flag_'):
            if name not in [g[2] for g in GATES]:
                continue
            slot, when = [g[2] for g in GATES].index(name), 1
        if trigger:
            if kind == 'edge':
                triggers.append((name, name.endswith('_Hide'), data))
        elif kind == 'circle':
            circles.append((slot, when, data, name))
        else:
            assert kind == 'edge', name  # la unica caja de la escena esta apagada
            walls.setdefault((slot, when), []).append((name if name != 'Colliders' else 'orilla', data))
    when_name = ('Always', 'Open', 'Closed')
    out = ['// Generado por tools/pack_world2_map.py desde scene_map_world_2.unity. No editar a mano.',
           'use super::When::*;', 'use super::*;', '',
           '// Map.cameraProperties.bounds', f'pub const LEFT: f32 = {LEFT};', f'pub const RIGHT: f32 = {RIGHT};',
           f'pub const BOTTOM: f32 = {BOTTOM};', f'pub const TOP: f32 = {TOP};']
    first = next(p for t, n, _, _, p in scene.walk() if n == 'Map')
    first = next(b for _, _, b, s in first if s == 'Map')
    node = scene.blocks[ref(field(first, 'firstNode'))][1]
    spawn = entry_of(scene, ref(field(node, 'm_GameObject')))
    out += ['// Map.firstNode + returnPositions.singlePlayer', f'pub const SPAWN: (f32, f32) = ({f(spawn[3])}, {f(spawn[4])});', '',
            'pub const WALLS: &[Wall] = &[']
    for (slot, when), rows in sorted(walls.items()):
        gate = f'MAP2_GATE_{GATES[slot][0]}' if slot >= 0 else '0'
        for name, data in rows:
            out.append(f'    // {name}')
            out.append(f'    Wall {{ gate: {gate}, when: {when_name[when]}, points: &[')
            pts = [f'[{f(x)}, {f(y)}]' for x, y in data]
            out += ['        ' + ', '.join(pts[i:i + 5]) + ',' for i in range(0, len(pts), 5)]
            out.append('    ] },')
    out += ['];', '', 'pub const CIRCLES: &[Circle] = &[']
    for slot, when, (x, y, r), name in circles:
        gate = f'MAP2_GATE_{GATES[slot][0]}' if slot >= 0 else '0'
        out.append(f'    Circle {{ gate: {gate}, when: {when_name[when]}, x: {f(x)}, y: {f(y)}, r: {f(r)} }}, // {name}')
    out += ['];', '', '// MapLayerChanger: al cruzarlos el jugador queda detras de la montana o vuelve a verse.',
            'pub const PASSAGES: &[Passage] = &[']
    for name, hide, (a, b) in triggers:
        out.append(f'    Passage {{ hide: {str(hide).lower()}, a: ({f(a[0])}, {f(a[1])}), b: ({f(b[0])}, {f(b[1])}) }}, // {name}')
    out += ['];', '', '// MapLevelLoader: posicion + interactionPoint, interactionDistance y returnPositions.singlePlayer',
            'pub const ENTRIES: &[EntryDef] = &[']
    for label, name in ENTRIES:
        go = next(scene.nodes[t]['go'] for t, n, *_ in scene.walk() if n == name)
        if name == 'Mausoleum':
            go = next(scene.nodes[t]['go'] for t, n, _, g, _ in scene.walk() if n == 'ToDisable' and g[0] == 'Mausoleum')
        x, y, dist, rx, ry = entry_of(scene, go)
        out.append(f'    EntryDef {{ id: ENTRY_{label}, point: ({f(x)}, {f(y)}), distance: {dist:.2f}, ret: ({f(rx)}, {f(ry)}) }},')
    coin = next(scene.world(t) for t, name, *_ in scene.walk() if name == 'Coin')
    out += ['];', '', f'pub const COIN: (f32, f32, f32) = ({f(coin[4])}, {f(coin[5])}, 0.250);']
    (ROOT / 'core/src/worldmap/world2_data.rs').write_text('\n'.join(out) + '\n', encoding='utf8', newline='\n')


def entry_of(scene, go):
    t = next(i for i, n in scene.nodes.items() if n['go'] == go)
    w = scene.world(t)
    body = next(scene.blocks[c][1] for c in scene.objects[go]['parts'] if 'interactionPoint' in scene.blocks[c][1])
    p = numbers(field(body, 'interactionPoint'))
    back = numbers(re.search(r'singlePlayer: (.*)', body)[1])
    return w[4] + p[0], w[5] + p[1], float(field(body, 'interactionDistance')), w[4] + back[0], w[5] + back[1]


def check_gates(scene):
    """Cada compuerta y cada bandera dependen de un solo nivel, y es el mismo."""
    seen = {}
    for _, name, _, _, parts in scene.walk():
        for _, _, body, script in parts:
            if script in ('MapLevelDependentObstacle', 'MapFlagpole'):
                seen[name] = levels_of(body)
    for label, gate, flag in GATES:
        assert len(seen[gate]) == 1 and seen[gate] == seen[flag], (label, seen[gate], seen[flag])


def music(assets, out):
    clip = next(o.read() for o in UnityPy.load(str(assets / 'StreamingAssets/AssetBundles/music_mus_inkwellisletwo_mixa')).objects
                if o.type.name == 'AudioClip')
    with tempfile.TemporaryDirectory() as tmp:
        raw = Path(tmp) / 'in.wav'
        raw.write_bytes(next(iter(clip.samples.values())))
        subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', str(raw), '-ar', '22050', '-ac', '2', '-c:a', 'pcm_s16le',
                        '-map_metadata', '-1', '-fflags', '+bitexact', str(out)], check=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--assets', type=Path)
    ap.add_argument('--guids', type=Path, default=ROOT / 'build/unity_guids_map.json')
    ap.add_argument('--no-audio', action='store_true')
    args = ap.parse_args()
    if not args.assets:
        root = subprocess.run(['git', 'config', '--get', 'cuphead.unityRoot'], cwd=ROOT, capture_output=True, text=True).stdout
        args.assets = Path(root.strip()) / 'Assets'
    args.guids.parent.mkdir(exist_ok=True)
    names = Names(args.assets, args.guids)
    scene = Scene(args.assets / '_CUPHEAD/Scenes/Maps/scene_map_world_2.unity', names)
    check_gates(scene)
    write_core(scene)
    sprites = Sprites(args.assets)
    base, atlas, layers, flags = build_art(scene, sprites, args.assets, names)
    pages = pack_items_multipage(atlas.items, PAGE, 1)
    write_header(atlas, layers, flags, scene, pages)
    art = ROOT / 'assets'
    for i in range(4):
        x, y = i % 2 * TILE_W, i // 2 * TILE_H
        base.crop((x, y, x + TILE_W, y + TILE_H)).convert('RGB').save(art / f'map_w2_base_{i}.png')
    for i, page in enumerate(pages):
        page.save(art / f'map_w2_atlas_{i}.png')
    for name in TITLES:
        # Recortado como los de la isla 1: el nombre queda a la misma altura y el centro de la tarjeta no se mueve.
        img, *_ = sprites(f'title_card_{name}')
        rows, cols = np.nonzero(np.asarray(img)[..., 3] > 8)
        half = max(img.width // 2 - cols.min(), cols.max() + 1 - img.width // 2)
        img.crop((img.width // 2 - half, 46, img.width // 2 + half, rows.max() + 1)).save(
            art / f'map_ui/title_w2_{name}.png')
    if not args.no_audio:
        music(args.assets, art / 'audio/bgm_world2.wav')
    print(f'{len(pages)} paginas, {len(atlas.frames)} piezas, {len(atlas.anims)} animaciones, {len(layers)} capas')


if __name__ == '__main__':
    main()
