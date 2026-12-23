"""Atlas de Perilous Piers para PC: assets/harbour_atlas_*.qoi y shared/harbour_atlas.h.

Uso: python3 pack_harbour_atlas.py [Assets] (por defecto, el export de unity_extract.py)

Todo sale de scene_level_platforming_3_1F y sus prefabs:
- Decorado: cada SpriteRenderer con PlatformingLevelParallax (posicion = basePos + camara * speed, orden y color de la
  capa, Resources/parallax/data.asset), los fijos y los que se hunden con su PlatformSag.
- Agua: 70 cuadros por capa. Bajo las olas solo hay color plano, asi que se guarda la franja de olas y `Water` dice
  hasta donde sigue el color.
- Actores: un clip por estado de cada capa de su Animator, con las pistas de sus SpriteRenderer (posicion del hijo,
  capa y orden). El core da el estado y el tiempo (levels/harbour/view.rs).
- Paginas QOI por tramo: cada grupo junta los sprites que se ven en los mismos tramos y `group_cam` dice entre que x de
  camara hacen falta.
"""
import json
import math
import os
import re
import subprocess
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageChops, ImageDraw

import unity_extract
from atlas_packer import _place_in_page
from pack_forest_atlas import PLAYER_LAYER, ancestors, mono, scripts
from pack_tree_enemies import Hier, controller_states, fl, layer_of
from uscene import _L, Scene

ROOT = Path(__file__).resolve().parents[1]
PAGE = 2048
GAP = 2
WATER_FRAMES = 70
ZOOM = 0.811
HALF_W = 640 / ZOOM
SCENE = '_CUPHEAD/Scenes/Levels/Platforming/scene_level_platforming_3_1F.unity'
# Tramos por x de camara: muelle de piedra, muelles de madera, mar abierto, y donde salen la langosta y el pulpo.
ZONES = [('Harbour', -1e9, 10600), ('Docks', 6000, 18900), ('Sea', 18000, 1e9), ('Lobster', 10300, 18700),
         ('Ride', 21300, 1e9)]
HARBOUR, DOCKS, SEA, LOBSTER, RIDE = (1 << i for i in range(len(ZONES)))
PLACES = HARBOUR | DOCKS | SEA
# PlatformSag en el orden de HarbourView.sag (x de su caja).
SAGS = [13406, 14941, 3443, 10893]
SPRITES = r'(near_|far_)?lv3-1|merdusa_megasplash_lrg|(generic|lg|sm)_|boss_explosion|level_coin|level_world_1_exit|Water_|death_card_mugshot_lvl3_1'

# (nombre, 'scene' o 'prefab', ruta o prefab, tramos)
ACTORS = [
    ('Barnacle', 'scene', 'Gameplay/Harbor/Barnacle (3)', HARBOUR | DOCKS),
    ('Urchin', 'scene', 'Gameplay/Harbor/Urchin', HARBOUR | DOCKS),
    ('Crab', 'scene', 'Gameplay/Docks/Crab', DOCKS),
    ('Lobster', 'scene', 'Gameplay/Docks/Lobster/LobsterMain', LOBSTER),
    ('Buoy', 'scene', 'Gameplay/Docks/Buoy', DOCKS | SEA),
    ('Octopus', 'scene', 'Gameplay/Octopus/OctopusHandler/Octopus', RIDE),
    ('Clam', 'scene', 'Gameplay/Octopus/Clam/ClamMain', RIDE),
    ('TentacleA', 'scene', 'Gameplay/Octopus/Tentacle_Platform_A', SEA),
    ('TentacleB', 'scene', 'Gameplay/Octopus/Tentacle_Platform_B', SEA),
    ('TentacleC', 'scene', 'Gameplay/Octopus/Tentacle_Platform_C', SEA),
    ('IcebergA', 'scene', 'Gameplay/Octopus/Iceberg1', RIDE),
    ('IcebergB', 'scene', 'Gameplay/Octopus/Iceberg2 (1)', RIDE),
    ('IcebergC', 'scene', 'Gameplay/Octopus/Iceberg3', RIDE),
    ('Coin', 'scene', 'Gameplay/Level_Coin :: 26ba2e1d-4b0a-4964-ba4d-f58655ef47db', PLACES),
    ('Fish', 'prefab', 'Fish', HARBOUR | DOCKS),
    ('Krill', 'prefab', 'Krill', RIDE),
    ('Starfish', 'prefab', 'Starfish', DOCKS),
    ('StarPop', 'prefab', 'Starfish_Explode_Effect', DOCKS),
    ('BubbleBlue', 'prefab', 'Starfish_Bubbles_Normal', DOCKS),
    ('BubblePink', 'prefab', 'Starfish_Bubbles_Pink', DOCKS),
    ('BarnacleShot', 'prefab', 'Barnacle_Projectile', HARBOUR | DOCKS),
    ('ClamShot', 'prefab', 'Clam_Projectile', RIDE),
    ('LobsterShot', 'prefab', 'Lobster_Projectile', LOBSTER),
    ('Megasplash', 'prefab', 'LobsterSplash', LOBSTER),
    ('OctopusShot', 'prefab', 'OctopusProjectile', RIDE),
    ('OctopusPuff', 'prefab', 'Octopus_Effect_Puff', RIDE),
    ('SmallBang', 'prefab', 'SmallExplosion', PLACES),
    ('SmallZap', 'prefab', 'SmallExplosion_Lightning', PLACES),
    ('SmallStars', 'prefab', 'SmallExplosion_Stars', PLACES),
    ('BigBang', 'prefab', 'BigExplosion', RIDE),
    ('BigZap', 'prefab', 'BigExplosion_Lightning', RIDE),
    ('BigStars', 'prefab', 'BigExplosion_Stars', RIDE),
    ('BossBang', 'prefab', 'Boss_Death_Explosion_Foreground', LOBSTER),
] + [('RockPiece' + c, 'prefab', 'Rock_Piece_' + c, RIDE) for c in 'ABCDE']
# Los Clam_Death_Part no van: SpriteDeathParts los destruye por debajo de y = -460 y la almeja nunca llega ahi.


def num(v):
    s = f'{float(v):.4f}'.rstrip('0')
    return (s + '0' if s.endswith('.') else s) + 'f'


class Art:
    """Sprites del export recortados a lo opaco: esquina superior izquierda respecto al pivote y unidades por texel."""

    def __init__(self, assets):
        self.assets = assets
        unity_extract.UNITY_ASSETS = str(assets)
        self.textures = self.metas('Texture2D', '.png')
        self.names = {g: Path(p).stem for g, p in self.metas('Sprite', '.asset', SPRITES).items()}
        self.clips = self.metas('AnimationClip', '.anim', r'anim_(level_)?platform|anim_level_(coin|flying_mermaid)|'
                                                         r'anim_effect_boss_death|Water_')
        self.controllers = self.metas('AnimatorController', '.controller')
        self.sheets, self.items, self.order = {}, {}, []

    def metas(self, folder, ext, prefix=''):
        base, out = self.assets / folder, {}
        for f in os.listdir(base):
            if f.endswith(ext + '.meta') and re.match(prefix, f):
                with (base / f).open('rb') as s:
                    out[re.search(rb'guid: (\w+)', s.read(256))[1].decode()] = str(base / f[:-5])
        return out

    def load(self, guid):
        """(imagen, x izquierda, y superior, unidades por texel) sin redondear a pixeles del mundo."""
        info = unity_extract.parse_sprite_asset(str(self.assets / 'Sprite' / (self.names[guid] + '.asset')))
        path = self.textures[info['guid']]
        if path not in self.sheets:
            if len(self.sheets) > 6:
                self.sheets.clear()
            self.sheets[path] = Image.open(path).convert('RGBA')
        sheet = self.sheets[path]
        return self.cut(sheet, info['verts'], info['indices'])

    @staticmethod
    def cut(sheet, verts, indices):
        """Recorta la malla del sprite y deshace el giro del atlas de Unity con la transformacion exacta uv -> mundo."""
        pts = [(x, y, u * sheet.width, (1 - v) * sheet.height) for x, y, u, v in verts]
        u0, v0 = (max(0, math.floor(min(p[k] for p in pts))) for k in (2, 3))
        u1, v1 = math.ceil(max(p[2] for p in pts)), math.ceil(max(p[3] for p in pts))
        img = sheet.crop((u0, v0, u1, v1))
        mask = Image.new('L', img.size)
        draw = ImageDraw.Draw(mask)
        tris = [[pts[i] for i in indices[t:t + 3]] for t in range(0, len(indices), 3)]
        for t in tris:
            draw.polygon([(p[2] - u0, p[3] - v0) for p in t], fill=255)
        img.putalpha(ImageChops.multiply(img.getchannel('A'), mask))

        def det(t):
            return (t[1][2] - t[0][2]) * (t[2][3] - t[0][3]) - (t[2][2] - t[0][2]) * (t[1][3] - t[0][3])
        a, b, c = max(tris, key=lambda t: abs(det(t)))
        d = det((a, b, c))
        du = [((b[k] - a[k]) * (c[3] - a[3]) - (c[k] - a[k]) * (b[3] - a[3])) / d for k in (0, 1)]
        dv = [((c[k] - a[k]) * (b[2] - a[2]) - (b[k] - a[k]) * (c[2] - a[2])) / d for k in (0, 1)]
        corner = [[a[k] + (u - a[2]) * du[k] + (v - a[3]) * dv[k] for k in (0, 1)] for u, v in ((u0, v0), (u1, v1))]
        turned = abs(dv[0]) > abs(du[0])
        if turned:
            img = img.transpose(Image.Transpose.TRANSPOSE)
        if (dv if turned else du)[0] < 0:
            img = img.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
        if (du if turned else dv)[1] > 0:
            img = img.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
        left, top = min(p[0] for p in corner), max(p[1] for p in corner)
        unit = abs(corner[1][0] - corner[0][0]) / img.width
        box = img.getchannel('A').getbbox() or (0, 0, 1, 1)
        return img.crop(box), left + box[0] * unit, top - box[1] * unit, unit

    def put(self, name, img, left, top, unit, zones):
        if name not in self.items:
            self.items[name] = dict(name=name, img=img, w=img.width, h=img.height, left=left, top=top, unit=unit,
                                    zones=0, id=len(self.order))
            self.order.append(name)
        self.items[name]['zones'] |= zones
        return self.items[name]['id']

    def sprite(self, guid, zones):
        name = self.names[guid]
        if name in self.items:
            return self.put(name, None, 0, 0, 0, zones)
        img, left, top, unit = self.load(guid)
        assert max(img.size) <= PAGE, (name, img.size)
        return self.put(name, img, left, top, unit, zones)


def load_clip(path):
    import yaml
    text = open(path, encoding='utf8').read()
    d = yaml.load(text[text.index('AnimationClip:'):], Loader=_L)['AnimationClip']
    st = d['m_AnimationClipSettings']
    length = fl(st['m_StopTime'])
    ends = [fl(e['time']) for e in d.get('m_Events') or []
            if e['functionName'] in ('OnEffectComplete', 'OnDeathAnimComplete')]
    return dict(
        len=length, end=min(ends + [length]), loop=int(st['m_LoopTime']),
        sprites={c['path'] or '': [(fl(k['time']), k['value'].get('guid') if k['value'].get('fileID') else None)
                                   for k in c['curve']] for c in d.get('m_PPtrCurves') or []},
        flip={c['path'] or '' for c in d.get('m_FloatCurves') or []
              if c['attribute'] == 'm_FlipX' and fl(c['curve']['m_Curve'][0]['value']) > 0.5})


class Actors:
    def __init__(self, art, scene):
        self.art, self.scene = art, scene
        self.clips, self.tracks, self.keys, self.bases = [], [], [], []
        self.cache = {}
        self.by_path = {scene.path(g): g for g, (c, _) in scene.objs.items() if c == 'GameObject'}

    def clip_info(self, path):
        if path not in self.cache:
            self.cache[path] = load_clip(path)
        return self.cache[path]

    def add(self, name, source, where, zones):
        if source == 'scene':
            hier = Hier(self.scene, self.by_path[where])
        else:
            s = Scene(str(self.art.assets / 'GameObject' / (where + '.prefab')))
            hier = Hier(s, next(g for g, (c, _) in s.objs.items() if c == 'GameObject' and s.path(g) == where))
        ctrl = self.art.controllers[hier.animator(hier.root)['m_Controller']['guid']]

        class Guids:  # lo que controller_states pide de pack_tree_enemies.Assets
            clip_by_guid = self.art.clips
        for li, (layer, states, _) in enumerate(controller_states(ctrl, Guids)):
            self.bases.append((name + (re.sub(r'\W', '', layer).title() if li else ''), len(self.clips)))
            for state, path in states:
                info = self.clip_info(path) if path else dict(len=0, end=0, loop=0, sprites={}, flip=())
                first = len(self.tracks)
                for child, keys in sorted(info['sprites'].items()):  # las variantes A..D quedan en orden
                    if child == 'Blink':  # parpado del pez: capa Default, tapado por el propio pez
                        continue
                    self.track(hier, child, keys, child in info['flip'], zones)
                self.clips.append((f'{self.bases[-1][0]}_{re.sub(r"[^A-Za-z0-9]", "", str(state))}', info['len'],
                                   info['end'], info['loop'], len(self.tracks) - first, first))

    def track(self, hier, child, keys, flip, zones):
        go = hier.by_path(hier.root, child)
        sr = hier.renderer(go) if go is not None else None
        if sr is None:
            return
        (x, y, rot, sx, sy, px, py), (lx, ly) = hier.track_xf(go)
        assert rot == 0
        first = len(self.keys)
        for t, guid in keys:
            spr = self.art.sprite(guid, zones) if guid else -1
            if len(self.keys) == first or self.keys[-1][1] != spr:
                self.keys.append((t, spr))
        self.tracks.append((first, len(self.keys) - first, int(sr['m_SortingOrder']), layer_of(sr),
                            x + lx * px, y + ly * py, -sx if flip else sx, sy, child))


def view_range(x, reach, speed):
    """x de camara entre las que se ve algo de medio ancho `reach` puesto en x + camara * speed."""
    return (x - reach - HALF_W) / (1 - speed), (x + reach + HALF_W) / (1 - speed)


def zones_of(lo, hi):
    return sum(1 << i for i, (_, a, b) in enumerate(ZONES[:3]) if hi >= a and lo <= b)


class Decor:
    SKIP = ('HarbourPlatformingLevel', 'LevelCoin')

    def __init__(self, art, scene):
        self.art, self.s = art, scene
        self.rows, self.water, self.strips = [], [], []

    def add_all(self):
        for _, (cls, v) in self.s.objs.items():
            if cls == 'SpriteRenderer' and int(v.get('m_Enabled', 1)) and (v.get('m_Sprite') or {}).get('guid'):
                go = v['m_GameObject']['fileID']
                if self.s.active(go):
                    self.add(go, v)
        self.rows.sort(key=lambda d: (d['layer'], d['order']))

    def add(self, go, v):
        s = self.s
        chain = list(ancestors(s, go))
        if any(n.startswith(self.SKIP) for a in chain for n in scripts(s, a) if n):
            return
        if any(s.path(go) == a[2] for a in ACTORS) or s.path(go).startswith('Gameplay/Octopus/Tentacle_Platform'):
            return
        x, y, sx, sy, rot = s.go_world(go)
        sx, sy = (-sx if int(v.get('m_FlipX', 0)) else sx), (-sy if int(v.get('m_FlipY', 0)) else sy)
        d = dict(rot=rot, col=v['m_Color'], layer=layer_of(v), order=int(v['m_SortingOrder']), speed=0.0, sag=-1,
                 name=s.path(go))
        for a in chain:
            p = mono(s, a, 'PlatformingLevelParallax')
            if p is not None:
                k, back = int(p['_layer']) + 1, int(p['_side']) == 0
                assert not int(p['overrideLayerYSpeed'])
                rx, ry, *_ = s.go_world(a)
                x, y = float(p['basePos']['x']) + x - rx, float(p['basePos']['y']) + y - ry
                child = mono(s, go, 'PlatformingLevelParallaxChild')
                d.update(speed=(0.05 if back else -0.05) * k, layer=0 if back else 7, col=p['_color'],
                         order=(-100 if back else 100) * k + int(p['_sortingOrderOffset'])
                         + (int(child['_sortingOrderOffset']) if child else 0))
                break
        for a in chain:
            if mono(s, a, 'PlatformingLevelPlatformSag') is not None:
                d['sag'] = SAGS.index(round(s.go_world(a)[0]))
        guid = v['m_Sprite']['guid']
        strip = re.match(r'lv3-1_harbour_water_(\d)', self.art.names[guid])
        if strip:
            self.add_water(d, int(strip[1]), x, y, sx, sy)
        elif any(c[1] == 'Animator' for c in s.comps(go)):
            raise SystemExit('decorado animado sin soportar: ' + d['name'])
        else:
            self.row(d, self.art.sprite(guid, 0), x, y, sx, sy)

    def row(self, d, sid, x, y, sx, sy, water=0):
        it = self.art.items[self.art.order[sid]]
        reach = max(abs(it['left']), abs(it['left'] + it['w'] * it['unit']), abs(it['top']),
                    abs(it['top'] - it['h'] * it['unit'])) * max(abs(sx), abs(sy))
        lo, hi = view_range(x, reach, d['speed'])
        it['zones'] |= zones_of(lo, hi)
        self.rows.append(dict(d, spr=sid, x=x, y=y, sx=sx, sy=sy, lo=lo, hi=hi, water=water))

    def add_water(self, d, n, x, y, sx, sy):
        if not any(w['n'] == n for w in self.water):
            self.water.append(self.load_water(n))
            self.water.sort(key=lambda w: w['n'])
        frames = next(w for w in self.water if w['n'] == n)['frames']
        self.row(d, frames[0], x, y, sx, sy, n)
        items = [self.art.items[self.art.order[f]] for f in frames]
        for it in items:
            it['zones'] |= items[0]['zones']

    def load_water(self, n):
        """Los 70 cuadros de Water_n recortados a las olas; lo de abajo es un rectangulo de `color` hasta `bottom`."""
        guids = {v: g for g, v in self.art.names.items()}
        frames, color = [], None
        for i in range(1, WATER_FRAMES + 1):
            img, left, top, unit = self.art.load(guids[f'lv3-1_harbour_water_{n}_{i:04d}'])
            if color is None:
                color = np.median(np.array(img)[-6:-3, 8:-8, :3].reshape(-1, 3), axis=0)
                edges = left, left + img.width * unit, top - img.height * unit
            px = np.array(img).astype(int)[:, 4:-4]
            busy = (np.abs(px[..., :3] - color).max(axis=2) > 9) | (px[..., 3] < 250)
            rows = min(img.height, np.nonzero(busy[:-3].any(axis=1))[0].max() + 4)
            frames.append(self.art.put(f'water_{n}_{i:04d}', img.crop((0, 0, min(img.width, PAGE), rows)), left, top, unit, 0))
        assert frames == list(range(frames[0], frames[0] + WATER_FRAMES))
        return dict(n=n, frames=frames, color=[int(c) for c in color], left=edges[0], right=edges[1], bottom=edges[2])


def pack_pages(items):
    """MaxRects sin margen exterior: las tiras de 2048 px ocupan el ancho entero."""
    free, places = [], []
    for it in sorted(items, key=lambda it: (max(it['w'], it['h']), it['w'] * it['h']), reverse=True):
        for page in range(len(free) + 1):
            if page == len(free):
                free.append([(0, 0, PAGE + GAP, PAGE + GAP)])
            at = _place_in_page(free[page], it['w'] + GAP, it['h'] + GAP)
            if at:
                it['page'], (it['ax'], it['ay']) = page, at
                places.append(it)
                break
    pages = []
    for i in range(len(free)):
        mine = [it for it in places if it['page'] == i]
        used = max(it['ay'] + it['h'] for it in mine)
        page = Image.new('RGBA', (PAGE, next(h for h in (256, 512, 1024, 2048) if h >= used)))
        for it in mine:
            page.paste(it['img'], (it['ax'], it['ay']))
        pages.append(page)
    return pages


def pack(art):
    masks = sorted({it['zones'] for it in art.items.values()}, key=lambda m: (-bin(m).count('1'), m))
    assert 0 not in masks, [n for n, it in art.items.items() if not it['zones']][:5]
    pages, groups = [], []
    for m in masks:
        mine = [it for it in art.items.values() if it['zones'] == m]
        done = pack_pages(mine)
        for it in mine:
            it['page'] += len(pages)
        lo = min(ZONES[i][1] for i in range(len(ZONES)) if m >> i & 1)
        hi = max(ZONES[i][2] for i in range(len(ZONES)) if m >> i & 1)
        name = ''.join(z[0] for i, z in enumerate(ZONES) if m >> i & 1) if m != PLACES else 'Always'
        groups.append((name, len(pages), len(done), lo, hi))
        pages += done
        print('grupo', name, len(mine), 'sprites', len(done), 'paginas')
        assert len(done) <= 24
    assert len(pages) <= 64
    return pages, groups


def save(pages):
    out = ROOT / 'assets'
    for old in out.glob('harbour_atlas_*'):
        old.unlink()
    names = [str(out / f'harbour_atlas_{i}.png') for i in range(len(pages))]
    for page, name in zip(pages, names):
        page.save(name, compress_level=1)
    subprocess.run([os.environ.get('PNG2QOI', str(ROOT / 'tools/png2qoi.exe')), *names], check=True,
                   stdout=subprocess.DEVNULL)
    for name in names:
        os.remove(name)


def table(kind, name, rows):
    return [f'static constexpr {kind} {name}[] = {{', *('    {' + r for r in rows), '};']


def header(art, actors, decor, mugshot, groups, pages):
    c = ['#pragma once', '#include <cstdint>', '// GENERADO por tools/pack_harbour_atlas.py. No editar a mano.',
         '// Perilous Piers (scene_level_platforming_3_1F): sprites, clips de los Animator y decorado.',
         'namespace harbour_art', '{', f'constexpr int pages = {pages};',
         '/// left/top: esquina respecto al pivote (y hacia arriba); unit: unidades de mundo por texel.',
         'struct Image { uint8_t page; int16_t x, y, w, h; float left, top, unit; };',
         'struct Key { float t; int16_t spr; };',
         '/// Un SpriteRenderer de un clip: posicion y escala del hijo respecto a la raiz, capa y orden.',
         'struct Track { uint16_t first, count; int16_t order; uint8_t layer; float x, y, sx, sy; };',
         '/// end: evento con el que se destruye el efecto, o la duracion.',
         'struct Clip { float len, end; bool loop; uint8_t tracks; uint16_t first; };',
         '/// Posicion = (x, y) + camara * speed; se ve con la camara entre lo y hi. sag: HarbourView.sag; water: capa de agua.',
         'struct Decor { uint16_t spr; float x, y, speed, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer; '
         'int8_t sag; uint8_t water; float lo, hi; };',
         '/// Sus cuadros van seguidos desde Decor.spr; bajo las olas sigue un rectangulo de color plano hasta bottom.',
         'struct Water { uint8_t r, g, b; float left, right, bottom; };',
         f'constexpr int water_frames = {WATER_FRAMES};', '',
         'enum ClipId : uint16_t', '{']
    c += [f'    {name} = {i},' for i, (name, *_) in enumerate(actors.clips)]
    c += ['    CLIPS', '};', '/// Primer estado de cada capa de cada Animator (el core cuenta los estados desde ahi).']
    c += [f'constexpr uint16_t {name}Base = {first};' for name, first in actors.bases]
    c.append('')
    c += table('Clip', 'clips', [f'{num(ln)}, {num(end)}, {str(bool(loop)).lower()}, {n}, {first}}}, // {name}'
                                 for name, ln, end, loop, n, first in actors.clips])
    c += table('Track', 'tracks', [
        f'{k}, {n}, {order}, {layer}, {num(x)}, {num(y)}, {num(sx)}, {num(sy)}}}, // {child or "(raiz)"}'
        for k, n, order, layer, x, y, sx, sy, child in actors.tracks])
    c += table('Key', 'keys', [f'{num(t)}, {spr}}},' for t, spr in actors.keys])
    c += table('Image', 'sprites', [
        '{page}, {ax}, {ay}, {w}, {h}, '.format(**art.items[n]) +
        f'{num(art.items[n]["left"])}, {num(art.items[n]["top"])}, {num(art.items[n]["unit"])}}}, // {n}'
        for n in art.order])
    c += table('Water', 'water', [
        f'{w["color"][0]}, {w["color"][1]}, {w["color"][2]}, {num(w["left"])}, {num(w["right"])}, '
        f'{num(w["bottom"])}}}, // Water_{w["n"]}' for w in decor.water])
    byte = lambda v: max(0, min(255, round(float(v) * 255)))  # noqa: E731
    c += table('Decor', 'decor', [
        f'{d["spr"]}, {num(d["x"])}, {num(d["y"])}, {num(d["speed"])}, {num(d["sx"])}, {num(d["sy"])}, {num(d["rot"])}, '
        + ', '.join(str(byte(d['col'][k])) for k in 'rgba') +
        f', {d["order"]}, {d["layer"]}, {d["sag"]}, {d["water"]}, {num(d["lo"])}, {num(d["hi"])}}}, // {d["name"][-52:]}'
        for d in decor.rows])
    front = next(i for i, d in enumerate(decor.rows) if d['layer'] > PLAYER_LAYER)
    c += ['/// Primer decorado por delante del jugador.', f'constexpr int decor_front = {front};',
          '/// PlatformingLevel._bossPortrait (tarjeta de derrota).', f'constexpr uint16_t mugshot = {mugshot};',
          'enum Group { ' + ', '.join(g[0] for g in groups) + ', GROUPS };',
          'static constexpr int group_first[] = {' + ', '.join(str(g[1]) for g in groups) + '};',
          'static constexpr int group_count[] = {' + ', '.join(str(g[2]) for g in groups) + '};',
          '/// x de camara entre las que hace falta cada grupo.',
          'static constexpr float group_cam[][2] = {' +
          ', '.join(f'{{{num(max(g[3], -1e6))}, {num(min(g[4], 1e6))}}}' for g in groups) + '};', '}', '']
    (ROOT / 'shared/harbour_atlas.h').write_text('\n'.join(c), encoding='utf8')


def main(assets):
    art = Art(Path(assets))
    guids = {}
    for f in (art.assets / 'Scripts').rglob('*.cs.meta') if (art.assets / 'Scripts').exists() else []:
        guids[re.search(r'guid: (\w+)', f.read_text())[1]] = f.name[:-8]
    if os.environ.get('SCRIPT_GUIDS'):
        guids = json.loads(Path(os.environ['SCRIPT_GUIDS']).read_text())
    scene = Scene(str(art.assets / SCENE))
    scene.guid = guids
    decor = Decor(art, scene)
    decor.add_all()
    actors = Actors(art, scene)
    for a in ACTORS:
        actors.add(*a)
    mugshot = art.sprite(next(g for g, n in art.names.items() if n == 'death_card_mugshot_lvl3_1'), PLACES)
    pages, groups = pack(art)
    save(pages)
    header(art, actors, decor, mugshot, groups, len(pages))
    print(len(art.order), 'sprites', len(actors.clips), 'clips', len(decor.rows), 'decorados', len(pages), 'paginas')


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else unity_extract.UNITY_ASSETS)
