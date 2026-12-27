"""Atlas de Funfair Fever para PC: assets/circus_atlas_*.qoi y shared/circus_atlas.h.

Uso: python3 pack_circus_atlas.py [Assets] (por defecto, el export de unity_extract.py)
     META_CACHE=<carpeta> guarda las tablas guid -> archivo, que es lo que mas tarda.

Todo sale de scene_level_platforming_2_1F y sus prefabs:
- Decorado: cada SpriteRenderer con PlatformingLevelParallax (posicion = basePos + camara * speed, orden y color de la
  capa, Resources/parallax/data.asset), los fijos y los que cuelgan de una plataforma movil (letras y tablones).
- Ventanas de la carpa: el cielo y las colinas *_TentMasked solo se ven por mat_stencil_mask. La mascara es un rectangulo
  de bordes ondulados que tapa el marco, asi que basta su caja (`windows`).
- Actores: un clip por estado de cada capa de su Animator, con las pistas de sus SpriteRenderer (posicion del hijo,
  capa y orden). El core da el estado y el tiempo (levels/circus/view.rs) y circus_fx.cpp lo que es solo visual.
- Paginas QOI por tramo: cada grupo junta los sprites que se ven en los mismos tramos y `group_cam` dice entre que x de
  camara hacen falta.
"""
import json
import math
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import yaml
from PIL import Image, ImageChops, ImageDraw

import unity_extract
from atlas_packer import _place_in_page
from pack_forest_atlas import PLAYER_LAYER, ancestors, mono, scripts
from pack_tree_enemies import Hier, fl, layer_of, load_yaml_objs
from uscene import _L, Scene

ROOT = Path(__file__).resolve().parents[1]
PAGE = 2048
GAP = 2
CACHE = 'circus'  # prefijo de las tablas de META_CACHE
MAX_GROUPS = 14  # QoiGroupAtlas admite 16
ZOOM = 0.811
HALF_W = 640 / ZOOM
SCENE = '_CUPHEAD/Scenes/Levels/Platforming/scene_level_platforming_2_1F.unity'
# Tramos por x de camara: entrada, carpa del trampolin, feria, carpa del pozo, feria y letrero.
ZONES = [('Gate', -1e9, 2600), ('Tent', 1200, 7600), ('Fair', 6000, 11200), ('Pit', 9800, 16600), ('Arcade', 15000, 20400),
         ('Sign', 18900, 1e9)]
GATE, TENT, FAIR, PIT, ARCADE, SIGN = (1 << i for i in range(len(ZONES)))
PLACES = (1 << len(ZONES)) - 1
SPRITES = (r'lv_?2-1|(generic|sm|lg)_|boss_explosion|level_coin|level_world_1_exit|blimp_enemy_bullet_[abc]_|'
           r'death_card_mugshot_lvl2_1')
CLIPS = (r'anim_(lv2-1|circus_level|platformer_(small|big)|effect_boss_death|level_coin|level_flying_blimp_enemy_bullet|'
         r'platforming_(level_arcade|ball_runner))')
CONTROLLERS = (r'animator_(lv2-1|level_coin|platforming_(small|big)|effect_boss_death|level_flying_blimp_enemy_projectile)|'
               r'Arcade|Ball|Spiker|Spawn_Spark')

FAIRGROUND, PITTENT = 'Gameplay/Fairground/', 'Gameplay/PitTent/'
# (nombre, 'scene' o 'prefab', ruta o prefab, tramos)
ACTORS = [
    ('Trampoline', 'scene', 'Gameplay/TrampolineTent/Trampoline', TENT),
    ('Bell', 'scene', FAIRGROUND + 'Spiker (11)', FAIR | ARCADE),
    ('Runner', 'scene', FAIRGROUND + 'BallRunner', FAIR | ARCADE),
    ('Ball', 'scene', FAIRGROUND + 'BallRunner/Ball', FAIR | ARCADE),
    ('Magician', 'scene', FAIRGROUND + 'Magician (7)/Magician', GATE | FAIR | ARCADE),
    ('MagicShot', 'prefab', 'Magician_Bullet', GATE | FAIR | ARCADE),
    ('Balloon', 'prefab', 'Balloon', GATE | TENT),
    ('BalloonShot', 'prefab', 'BalloonShot', GATE | TENT),
    ('Dunk', 'scene', PITTENT + 'DunkPlatform', PIT),
    ('Rope', 'scene', PITTENT + 'PoleHandler', PIT),
    ('PoleBot', 'prefab', 'PoleBot', PIT),
    ('Cannon', 'scene', PITTENT + 'Cannon', PIT),
    ('CannonShot', 'prefab', 'CannonProjectile', PIT),
    ('Arcade', 'scene', FAIRGROUND + 'Arcade (1)', ARCADE),
    ('ArcadeShot', 'prefab', 'Arcade_Bullet', ARCADE),
    ('ArcadeIntro', 'prefab', 'Arcade_Bullet_Intro', ARCADE),
    ('Pretzel', 'scene', 'Gameplay/BigSign/Platform_Floating_A1/PretzelNew', SIGN),
    ('Hotdog', 'scene', 'Gameplay/BigSign/Hotdog', SIGN),
    ('HotdogShot', 'prefab', 'HotdogProjectile', SIGN),
    ('HotdogSpark', 'prefab', 'Spawn_Spark', SIGN),
    ('Coin', 'scene', 'Gameplay/Coins/Level_Coin :: 24ef654a-a65b-4a1c-b5e5-c3c64e250646', PLACES),
    ('SmallBang', 'prefab', 'SmallExplosion', PLACES),
    ('SmallZap', 'prefab', 'SmallExplosion_Lightning', PLACES),
    ('SmallStars', 'prefab', 'SmallExplosion_Stars', PLACES),
    ('BigBang', 'prefab', 'BigExplosion', ARCADE),
    ('BigZap', 'prefab', 'BigExplosion_Lightning', ARCADE),
    ('BigStars', 'prefab', 'BigExplosion_Stars', ARCADE),
    ('BossBang', 'prefab', 'Boss_Death_Explosion', PIT | ARCADE | SIGN),
]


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
        self.clips = self.metas('AnimationClip', '.anim', CLIPS)
        self.controllers = self.metas('AnimatorController', '.controller', CONTROLLERS)
        self.sheets, self.items, self.order = {}, {}, []

    def metas(self, folder, ext, prefix=''):
        base, cache = self.assets / folder, os.environ.get('META_CACHE')
        saved = Path(cache) / f'{CACHE}_{folder}.json' if cache else None
        if saved and saved.exists():
            return {g: str(base / f) for g, f in json.loads(saved.read_text()).items()}

        def guid(f):
            with (base / f).open('rb') as s:
                return re.search(rb'guid: (\w+)', s.read(256))[1].decode(), f[:-5]
        with ThreadPoolExecutor(32) as pool:
            out = dict(pool.map(guid, [f for f in os.listdir(base) if f.endswith(ext + '.meta') and re.match(prefix, f)]))
        if saved:
            saved.write_text(json.dumps(out))
        return {g: str(base / f) for g, f in out.items()}

    def load(self, guid):
        """(imagen, x izquierda, y superior, unidades por texel) sin redondear a pixeles del mundo."""
        info = unity_extract.parse_sprite_asset(str(self.assets / 'Sprite' / (self.names[guid] + '.asset')))
        path = self.textures[info['guid']]
        if path not in self.sheets:
            if len(self.sheets) > 6:
                self.sheets.clear()
            self.sheets[path] = Image.open(path).convert('RGBA')
        return self.cut(self.sheets[path], info['verts'], info['indices'])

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

    def sprite(self, guid, zones):
        name = self.names[guid]
        if name not in self.items:
            img, left, top, unit = self.load(guid)
            assert max(img.size) <= PAGE, (name, img.size)
            self.items[name] = dict(name=name, img=img, w=img.width, h=img.height, left=left, top=top, unit=unit,
                                    zones=0, id=len(self.order))
            self.order.append(name)
        self.items[name]['zones'] |= zones
        return self.items[name]['id']


def load_clip(path):
    text = open(path, encoding='utf8').read()
    d = yaml.load(text[text.index('AnimationClip:'):], Loader=_L)['AnimationClip']
    st = d['m_AnimationClipSettings']
    length = fl(st['m_StopTime'])
    ends = [fl(e['time']) for e in d.get('m_Events') or []
            if e['functionName'] in ('OnEffectComplete', 'OnDeathAnimComplete', 'Die')]
    return dict(
        len=length, end=min(ends + [length]), loop=int(st['m_LoopTime']),
        sprites={c['path'] or '': [(fl(k['time']), k['value'].get('guid') if k['value'].get('fileID') else None)
                                   for k in c['curve']] for c in d.get('m_PPtrCurves') or []},
        pos={c['path'] or '': [(fl(k['time']), fl(k['value']['x']), fl(k['value']['y'])) for k in c['curve']['m_Curve']]
             for c in d.get('m_PositionCurves') or []})


def controller_states(path, clips):
    """[(capa, [(estado, guid del clip o None)])]. Una capa sincronizada repite los estados de la otra con sus clips; el
    export los pierde (m_Motions vacio), pero se llaman como el de la otra mas el nombre de la capa."""
    by_name = {Path(p).stem: g for g, p in clips.items()}
    objs = load_yaml_objs(path)
    layers = next(v for c, v in objs.values() if c == 'AnimatorController')['m_AnimatorLayers']

    def states(layer):
        machine = objs[layer['m_StateMachine']['fileID']][1]
        return [objs[c['m_State']['fileID']][1] for c in machine['m_ChildStates']]
    out = []
    for layer in layers:
        sync = int(layer.get('m_SyncedLayerIndex', -1))
        if sync >= 0:
            base = {s['m_Name']: (s.get('m_Motion') or {}).get('guid') for s in states(layers[sync])}
            rows = [(n, {'guid': by_name[f"{Path(clips[g]).stem}_{layer['m_Name'].lower()}"]} if g else None)
                    for n, g in base.items()]
        else:
            rows = [(s['m_Name'], s.get('m_Motion')) for s in states(layer)]
        out.append((layer['m_Name'], [(n, (m or {}).get('guid')) for n, m in rows]))
    return out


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
            s = Scene(str(self.art.assets / 'GameObject' / (where.split('/')[0] + '.prefab')))
            hier = Hier(s, next(g for g, (c, _) in s.objs.items() if c == 'GameObject' and s.path(g) == where))
        ctrl = self.art.controllers[hier.animator(hier.root)['m_Controller']['guid']]
        for li, (layer, states) in enumerate(controller_states(ctrl, self.art.clips)):
            self.bases.append((name + (re.sub(r'\W', '', layer).title() if li else ''), len(self.clips)))
            for state, guid in states:
                info = self.clip_info(self.art.clips[guid]) if guid else dict(len=0, end=0, loop=0, sprites={}, pos={})
                first = len(self.tracks)
                for child, keys in sorted(info['sprites'].items()):
                    self.track(hier, child, keys, info['pos'].get(child), zones)
                self.clips.append((f'{self.bases[-1][0]}_{re.sub(r"[^A-Za-z0-9]", "", str(state))}', info['len'],
                                   info['end'], info['loop'], len(self.tracks) - first, first))

    def track(self, hier, child, keys, pos, zones):
        go = hier.by_path(hier.root, child)
        sr = hier.renderer(go) if go is not None else None
        if sr is None:
            return
        (x, y, _, sx, sy, sx0, sy0), (lx, ly) = hier.track_xf(go)
        sx, sy = (-sx if int(sr.get('m_FlipX', 0)) else sx), (-sy if int(sr.get('m_FlipY', 0)) else sy)
        first = len(self.keys)
        if pos and pos[0][0] > 0:
            # El rebote de la tabla al caer empieza a medio clip: Steam lo suma a la posicion de reposo (trazas _av)
            pos = [(0.0, lx, ly)] + [(t, lx + a - pos[0][1], ly + b - pos[0][2]) for t, a, b in pos]
        times = sorted({t for t, _ in keys} | {t for t, *_ in pos or []})
        for t in times:
            guid = next((g for kt, g in reversed(keys) if kt <= t + 1e-5), None)
            # curva de posicion con escalones: vale la ultima clave (o la primera si aun no llega)
            at = next((p for p in reversed(pos) if p[0] <= t + 1e-5), pos[0])[1:] if pos else (lx, ly)
            key = (self.art.sprite(guid, zones) if guid else -1, at[0] * sx0 + x, at[1] * sy0 + y)
            if len(self.keys) == first or self.keys[-1][1:] != key:
                self.keys.append((t, *key))
        self.tracks.append((first, len(self.keys) - first, int(sr['m_SortingOrder']), layer_of(sr), sx, sy, child))


def places(scene, name, script):
    """(x, y) de cada objeto `name` (o con el script pedido), por x: el orden que usa el core."""
    out = []
    for go, (cls, _) in scene.objs.items():
        if cls == 'GameObject' and scene.active(go) and script in scripts(scene, go):
            out.append(tuple(scene.go_world(go)[:2]))
    return name, sorted(out)


def view_range(x, reach, speed):
    """x de camara entre las que se ve algo de medio ancho `reach` puesto en x + camara * speed."""
    return (x - reach - HALF_W) / (1 - speed), (x + reach + HALF_W) / (1 - speed)


def zones_of(lo, hi):
    return sum(1 << i for i, (_, a, b) in enumerate(ZONES) if hi >= a and lo <= b)


class Decor:
    SKIP = ('CircusPlatformingLevel', 'LevelCoin')
    MASK, MASKED = '1c5f2d50404c9d946ace306472b59e51', '50a162dbca453424f89eefb8625e5fb9'  # mat_stencil_*

    def __init__(self, art, scene):
        self.art, self.s = art, scene
        self.rows, self.windows = [], []
        # el mismo orden que MOVERS en scene_gen.rs (gen_circus_scene.py)
        self.movers = [v['m_GameObject']['fileID'] for c, v in scene.objs.values() if c == 'MonoBehaviour'
                       and scene.script_name(v) == 'PlatformingLevelMovingPlatform']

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
        x, y, sx, sy, rot = s.go_world(go)
        sx, sy = (-sx if int(v.get('m_FlipX', 0)) else sx), (-sy if int(v.get('m_FlipY', 0)) else sy)
        d = dict(rot=rot, col=v['m_Color'], layer=layer_of(v), order=int(v['m_SortingOrder']), speed=0.0, speed_y=0.0, mover=-1,
                 name=s.path(go))
        for a in chain:
            p = mono(s, a, 'PlatformingLevelParallax')
            if p is not None:
                k, back = int(p['_layer']) + 1, int(p['_side']) == 0
                rx, ry, *_ = s.go_world(a)
                x, y = float(p['basePos']['x']) + x - rx, float(p['basePos']['y']) + y - ry
                child = mono(s, go, 'PlatformingLevelParallaxChild')
                speed = (0.05 if back else -0.05) * k
                d.update(speed=speed, speed_y=float(p['overrideYSpeed']) if int(p['overrideLayerYSpeed']) else speed,
                         layer=0 if back else 7, col=p['_color'], order=(-100 if back else 100) * k + int(p['_sortingOrderOffset'])
                         + (int(child['_sortingOrderOffset']) if child else 0))
                break
            if a in self.movers:  # la posicion queda relativa al objeto que se mueve
                rx, ry, *_ = s.go_world(a)
                d['mover'] = self.movers.index(a)
                d['at'] = (rx, ry)
                break
        if any(c[1] == 'Animator' for c in s.comps(go)):
            raise SystemExit('decorado animado sin soportar: ' + d['name'])
        material = (v.get('m_Materials') or [{}])[0].get('guid')
        if material == self.MASK:
            _, left, top, unit = shape = self.art.load(v['m_Sprite']['guid'])
            self.windows.append((x + left, y + top, x + left + shape[0].width * unit, y + top - shape[0].height * unit))
            return
        sid = self.art.sprite(v['m_Sprite']['guid'], 0)
        it = self.art.items[self.art.order[sid]]
        reach = max(abs(it['left']), abs(it['left'] + it['w'] * it['unit']), abs(it['top']),
                    abs(it['top'] - it['h'] * it['unit'])) * max(abs(sx), abs(sy))
        lo, hi = view_range(x, reach, d['speed'])
        masked = material == self.MASKED
        it['zones'] |= TENT if masked else zones_of(lo, hi)
        if 'at' in d:
            x, y = x - d['at'][0], y - d['at'][1]
        self.rows.append(dict(d, spr=sid, x=x, y=y, sx=sx, sy=sy, lo=lo, hi=hi, masked=masked))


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


def group_by_span(items):
    """{(primera zona, ultima): sprites}. Un hueco en medio se carga igual; se juntan los tramos que menos area de mas
    cargan hasta que caben en QoiGroupAtlas."""
    groups = {}
    for it in items:
        on = [i for i in range(len(ZONES)) if it['zones'] >> i & 1]
        groups.setdefault((on[0], on[-1]), []).append(it)

    def area(span):
        return sum(it['w'] * it['h'] for it in groups[span])

    def waste(p, q):
        both = max(p[1], q[1]) - min(p[0], q[0]) + 1
        return sum(area(s) * (both - (s[1] - s[0] + 1)) for s in (p, q))
    while len(groups) > MAX_GROUPS:
        p, q = min(((p, q) for p in groups for q in groups if p < q), key=lambda pq: waste(*pq))
        both = groups.pop(p) + groups.pop(q)
        groups.setdefault((min(p[0], q[0]), max(p[1], q[1])), []).extend(both)
    return sorted(groups.items(), key=lambda g: (g[0][0] - g[0][1], g[0]))


def pack(art):
    unused = [n for n, it in art.items.items() if not it['zones']]
    assert not unused, unused[:5]
    pages, groups = [], []
    for (a, b), mine in group_by_span(art.items.values()):
        done = pack_pages(mine)
        for it in mine:
            it['page'] += len(pages)
        name = 'Always' if (a, b) == (0, len(ZONES) - 1) else ZONES[a][0] if a == b else ZONES[a][0] + ZONES[b][0]
        groups.append((name, len(pages), len(done), ZONES[a][1], ZONES[b][2]))
        pages += done
        print('grupo', name, len(mine), 'sprites', len(done), 'paginas', [p.height for p in done])
        assert len(done) <= 24
    assert len(pages) <= 64
    for x in range(0, 28000, 200):
        near = sum(g[2] for g in groups if g[3] <= x <= g[4])
        if x == 0 or near > most:
            most = near
    print('como mucho', most, 'paginas a la vez')
    return pages, groups


def save(pages, level='circus'):
    out = Path(os.environ.get('ATLAS_OUT', ROOT / 'assets'))
    out.mkdir(exist_ok=True)
    for old in out.glob(f'{level}_atlas_*'):
        old.unlink()
    for i, page in enumerate(pages):
        name = str(out / f'{level}_atlas_{i}.png')
        page.save(name, compress_level=1)
        subprocess.run([os.environ.get('PNG2QOI', str(ROOT / 'tools/png2qoi.exe')), name], check=True, stdout=subprocess.DEVNULL)
        os.remove(name)


def table(kind, name, rows):
    return [f'static constexpr {kind} {name}[] = {{', *('    {' + r for r in rows), '};']


TITLES = {'circus': 'Funfair Fever (scene_level_platforming_2_1F)', 'mountain': 'Rugged Ridge (scene_level_platforming_3_2F)'}


def spot_lines(decor, spots):
    c = ['/// Transform de lo que no viene en circus_enemy_view, en el orden del core (por x).']
    c += [f'static constexpr float {name}[][2] = {{' + ', '.join(f'{{{num(x)}, {num(y)}}}' for x, y in at) + '};'
          for name, at in spots]
    c += ['/// Ventanas de la carpa: izquierda, arriba, derecha, abajo.', 'static constexpr float windows[][4] = {'
          + ', '.join('{' + ', '.join(num(e) for e in w) + '}' for w in sorted(decor.windows)) + '};']
    return c


DECOR_DOC = [
    '/// Posicion = (x, y) + camara * (speed, speed_y), o relativa a CircusView.mover[mover]; se ve con la camara entre lo y hi.',
    '/// masked: solo a traves de `windows`.',
    'struct Decor { uint16_t spr; float x, y, speed, speed_y, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer; '
    'int8_t mover; bool masked; float lo, hi; };']


def decor_line(d):
    def byte(v):
        return max(0, min(255, round(float(v) * 255)))
    return (f'{d["spr"]}, {num(d["x"])}, {num(d["y"])}, {num(d["speed"])}, {num(d["speed_y"])}, {num(d["sx"])}, '
            f'{num(d["sy"])}, {num(d["rot"])}, ' + ', '.join(str(byte(d['col'][k])) for k in 'rgba') +
            f', {d["order"]}, {d["layer"]}, {d["mover"]}, {str(d["masked"]).lower()}, {num(d["lo"])}, {num(d["hi"])}}}, // {d["name"][-52:]}')


def header(art, actors, decor, spots, mugshot, groups, pages, level='circus', decor_doc=DECOR_DOC, line=decor_line):
    c = ['#pragma once', '#include <cstdint>', f'// GENERADO por tools/pack_{level}_atlas.py. No editar a mano.',
         f'// {TITLES[level]}: sprites, clips de los Animator y decorado.',
         f'namespace {level}_art', '{', f'constexpr int pages = {pages};',
         '/// left/top: esquina respecto al pivote (y hacia arriba); unit: unidades de mundo por texel.',
         'struct Image { uint8_t page; int16_t x, y, w, h; float left, top, unit; };',
         '/// x, y: posicion del hijo respecto a la raiz desde t.',
         'struct Key { float t; int16_t spr; float x, y; };',
         '/// Un SpriteRenderer de un clip: escala, capa y orden.',
         'struct Track { uint16_t first, count; int16_t order; uint8_t layer; float sx, sy; };',
         '/// end: evento con el que se destruye el efecto, o la duracion.',
         'struct Clip { float len, end; bool loop; uint8_t tracks; uint16_t first; };',
         *decor_doc, '',
         'enum ClipId : uint16_t', '{']
    c += [f'    {name} = {i},' for i, (name, *_) in enumerate(actors.clips)]
    c += ['    CLIPS', '};', '/// Primer estado de cada capa de cada Animator (el core cuenta los estados desde ahi).']
    c += [f'constexpr uint16_t {name}Base = {first};' for name, first in actors.bases]
    c.append('')
    c += table('Clip', 'clips', [f'{num(ln)}, {num(end)}, {str(bool(loop)).lower()}, {n}, {first}}}, // {name}'
                                 for name, ln, end, loop, n, first in actors.clips])
    c += table('Track', 'tracks', [f'{k}, {n}, {order}, {layer}, {num(sx)}, {num(sy)}}}, // {child or "(raiz)"}'
                                   for k, n, order, layer, sx, sy, child in actors.tracks])
    c += table('Key', 'keys', [f'{num(t)}, {spr}, {num(x)}, {num(y)}}},' for t, spr, x, y in actors.keys])
    c += table('Image', 'sprites', [
        '{page}, {ax}, {ay}, {w}, {h}, '.format(**art.items[n]) +
        f'{num(art.items[n]["left"])}, {num(art.items[n]["top"])}, {num(art.items[n]["unit"])}}}, // {n}'
        for n in art.order])

    c += table('Decor', 'decor', [line(d) for d in decor.rows])
    if spots:
        c += spot_lines(decor, spots)
    front = next(i for i, d in enumerate(decor.rows) if d['layer'] > PLAYER_LAYER)
    c += ['/// Primer decorado por delante del jugador.', f'constexpr int decor_front = {front};',
          '/// PlatformingLevel._bossPortrait (tarjeta de derrota).', f'constexpr uint16_t mugshot = {mugshot};',
          'enum Group { ' + ', '.join(g[0] for g in groups) + ', GROUPS };',
          'static constexpr int group_first[] = {' + ', '.join(str(g[1]) for g in groups) + '};',
          'static constexpr int group_count[] = {' + ', '.join(str(g[2]) for g in groups) + '};',
          '/// x de camara entre las que hace falta cada grupo.',
          'static constexpr float group_cam[][2] = {' +
          ', '.join(f'{{{num(max(g[3], -1e6))}, {num(min(g[4], 1e6))}}}' for g in groups) + '};', '}', '']
    (ROOT / f'shared/{level}_atlas.h').write_text('\n'.join(c), encoding='utf8')


def script_guids(assets):
    if os.environ.get('SCRIPT_GUIDS'):
        return json.loads(Path(os.environ['SCRIPT_GUIDS']).read_text())
    return {re.search(r'guid: (\w+)', f.read_text())[1]: f.name[:-8] for f in (assets / 'Scripts').rglob('*.cs.meta')}


def main(assets):
    art = Art(Path(assets))
    scene = Scene(str(art.assets / SCENE))
    scene.guid = script_guids(art.assets)
    decor = Decor(art, scene)
    decor.add_all()
    actors = Actors(art, scene)
    for a in ACTORS:
        actors.add(*a)
    mugshot = art.sprite(next(g for g, n in art.names.items() if n == 'death_card_mugshot_lvl2_1'), PLACES)
    pages, groups = pack(art)
    save(pages)
    spots = [places(scene, 'dunk_at', 'CircusPlatformingLevelDunkPlatform'),
             places(scene, 'rope_at', 'CircusPlatformingLevelPoleHandler'), places(scene, 'coin_at', 'LevelCoin')]
    header(art, actors, decor, spots, mugshot, groups, len(pages))
    print(len(art.order), 'sprites', len(actors.clips), 'clips', len(decor.rows), 'decorados', len(pages), 'paginas')


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else unity_extract.UNITY_ASSETS)
