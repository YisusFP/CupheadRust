"""Empaqueta los sprites animados de Treetop Trouble (enemigos, efectos, monedas y helices) en atlas PNG +
tree_enemy_atlas.h.

Uso: python3 pack_tree_enemies.py <Assets> <escena.unity> <guidmap.json> <sprite_guid.json> <dir_sprites> <salida_assets> <salida.h>
- Assets: carpeta con AnimationClip/, AnimatorController/, GameObject/ y Sprite/ (los .asset de los sprites) del
  export; dir_sprites: PNG de CupheadSprites_Isla1 (+ otras carpetas separadas por os.pathsep, p. ej. las monedas).
- Un objeto = su Animator (estado por estado, en el orden del controller, una tabla por capa) mas los SpriteRenderer
  de su jerarquia que no mueve ese Animator: fijos (su m_Sprite) o de un Animator hijo (las ramitas de los troncos:
  el clip del estado por defecto en bucle con su propio reloj). El core da el estado y el tiempo del Animator principal
  (core/src/levels/tree/view.rs); render_tree_enemies.cpp suma TEN_<OBJ> + estado.
- Cada pista guarda la transformacion del padre del SpriteRenderer respecto a la raiz del objeto (posicion, giro y
  escala; la raiz la pone el core), su capa (indice de pack_forest_atlas.SORT_LAYERS) y su orden.
"""
import json
import math
import os
import re
import sys

import yaml
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from pack_forest_atlas import SORT_LAYERS, asset_pivot, asset_ppu  # noqa: E402
from pack_forest_enemies import eval_pos, f, fl  # noqa: E402
from uscene import Scene, _L  # noqa: E402

PAGE = 2048
PAD = 2
L_FX = 6

# (NOMBRE, fuente, ruta en la escena o prefab, controller por nombre o None = el del Animator (por guid))
OBJS = [
    ('WOODPECKER', 'scene', 'Gameplay/Woodpecker', 'Woodpecker'),
    ('BEETLE', 'scene', 'Gameplay/BeetleHandler/Beetle', 'Beetle'),
    ('DRAGONFLY', 'scene', 'Gameplay/DragonflyMiniBoss (2)/Dragonfly', 'Dragonfly'),
    ('MOSQUITO', 'scene', 'Gameplay/Mosquito (14)', 'Mosquito'),
    ('LOG_A', 'prefab', 'Logstacker_A', 'Logstacker_A'),
    ('LOG_B', 'prefab', 'Logstacker_B', 'Logstacker_B'),
    ('LOG_C', 'prefab', 'Logstacker_C', 'Logstacker_C'),
    ('LOG_D', 'prefab', 'Logstacker_D', 'Logstacker_D'),
    ('LOG_E', 'prefab', 'Logstocker_E', 'Logstocker_E'),
    ('LOG_F', 'prefab', 'Logstacker_F', 'Logstacker_F'),
    ('LADYBUG', 'prefab', 'Lady_Bug', 'Lady_Bug'),
    ('LOG_SHOT', 'prefab', 'Projectile_Log', 'animator_level_projectile_log'),
    ('DF_SHOT', 'prefab', 'DragonflyProjectile', None),
    ('BUTTERFLY', 'prefab', 'SmallButterfly', 'SmallButterfly'),
    ('LOG_PUFF', 'prefab', 'Log_Puff', None),
    ('LOG_FX', 'prefab', 'Logstacker_Log_FX', None),
    ('LOG_EXPLODE', 'prefab', 'Logstacker_Explode_FX', None),
    ('DF_SHOT_FX', 'prefab', 'Cigar_Bullet_FX', None),
] + [('LOG_PIECE_%d_%s' % (n, c), 'prefab', 'Log_Piece_%d_%s' % (n, c), 'Log_Piece_%d_%s' % (n, c))
     for n in range(1, 6) for c in 'ABCD']

# Clips sueltos (un SpriteRenderer en la raiz): efectos de PlatformingLevelGenericExplosion y monedas, como en
# pack_forest_enemies.py.
LOOSE = [('PROPELLER', 'anim_platforming_level_propellor', 0, -1),  # Propeller_Normal: capa Background, orden -1
         ('COIN_IDLE', 'anim_level_coin_idle', 1, 0), ('COIN_DEATH', 'anim_level_coin_death', 1, 0)] + [
    ('%s_EXPLOSION_%s' % (b.upper(), c), 'anim_platformer_%s_explosion_%s' % (b, c), L_FX, 0) for b in ('big', 'small') for c in 'ABC'] + [
    ('%s_LIGHTNING' % b.upper(), 'anim_platformer_%s_explosion_lightning' % b, L_FX, 0) for b in ('big', 'small')] + [
    ('%s_STARS_%s' % (b.upper(), c), 'anim_platformer_%s_explosion_stars_%s' % (b, c), L_FX, 0) for b in ('big', 'small') for c in 'AB']
ALLOW_MISSING = {'COIN_DEATH'}
# TreePlatformingLevelButterfly.SelectColor: hijo activo segun el color (sprite1..3).
SELECT = {'Purple': 1, 'Yellow': 2, 'Pink': 3}


def layer_of(v):
    return SORT_LAYERS.get(int(v.get('m_SortingLayerID', 0)) & 0xFFFFFFFF, 1)


def zrot(q):
    return math.degrees(2.0 * math.atan2(float(q['z']), float(q['w'])))


def load_yaml_objs(path):
    txt = open(path, encoding='utf-8').read()
    parts = re.split(r'^--- !u!(\d+) &(-?\d+).*$', txt, flags=re.M)
    objs = {}
    for i in range(1, len(parts), 3):
        d = yaml.load(parts[i + 2], Loader=_L) or {}
        if d:
            (k, v), = d.items()
            objs[int(parts[i + 1])] = (k, v)
    return objs


class Assets:
    def __init__(self, roots):
        self.roots = roots
        self.clip_by_guid = {}
        self.ctrl_by_guid = {}
        for r in roots:
            for sub, dst in (('AnimationClip', self.clip_by_guid), ('AnimatorController', self.ctrl_by_guid)):
                d = os.path.join(r, sub)
                if not os.path.isdir(d):
                    continue
                for fn in os.listdir(d):
                    if fn.endswith('.meta'):
                        m = re.search(r'guid: (\w+)', open(os.path.join(d, fn)).read(400))
                        if m:
                            dst.setdefault(m.group(1), os.path.join(d, fn[:-5]))

    def find(self, sub, name):
        for r in self.roots:
            p = os.path.join(r, sub, name)
            if os.path.exists(p):
                return p
        raise SystemExit('falta %s/%s' % (sub, name))


def load_clip(path):
    txt = open(path, encoding='utf-8').read()
    d = yaml.load(txt[txt.index('AnimationClip:'):], Loader=_L)['AnimationClip']
    sprites = {}
    for c in d.get('m_PPtrCurves') or []:
        if c.get('attribute') == 'm_Sprite':
            sprites[c.get('path') or ''] = [(fl(k['time']), (k['value'] or {}).get('guid')) for k in c['curve']]
    pos = {}
    for c in d.get('m_PositionCurves') or []:
        pos[c.get('path') or ''] = c['curve']['m_Curve']
    st = d['m_AnimationClipSettings']
    ln = fl(st['m_StopTime'])
    ends = ('OnEffectComplete', 'OnDeathAnimComplete')
    end = min([fl(e['time']) for e in d.get('m_Events') or [] if e.get('functionName') in ends] + [ln])
    return {'len': ln, 'end': end, 'loop': int(st['m_LoopTime']), 'sprites': sprites, 'pos': pos}


def controller_states(path, A):
    """[(capa, [(nombre, ruta del clip o None)], indice del estado por defecto)]"""
    o = load_yaml_objs(path)
    ctl = [v for k, v in o.values() if k == 'AnimatorController'][0]
    out = []
    for L in ctl['m_AnimatorLayers']:
        sm = o[L['m_StateMachine']['fileID']][1]
        sts, default = [], 0
        for i, cs in enumerate(sm['m_ChildStates']):
            st = o[cs['m_State']['fileID']][1]
            if cs['m_State']['fileID'] == sm['m_DefaultState']['fileID']:
                default = i
            g = (st.get('m_Motion') or {}).get('guid')
            sts.append((st['m_Name'], A.clip_by_guid.get(g) if g else None))
        out.append((L['m_Name'], sts, default))
    return out


class Hier:
    """Jerarquia de un GameObject (escena o prefab): hijos por nombre y transformaciones locales."""

    def __init__(self, s, root):
        self.s, self.root = s, root

    def tr(self, go):
        return self.s.objs[self.s.go_tr[go]][1]

    def children(self, go):
        return [self.s.objs[c['fileID']][1]['m_GameObject']['fileID'] for c in self.tr(go).get('m_Children', [])]

    def by_path(self, base, path):
        go = base
        for part in [p for p in path.split('/') if p]:
            nxt = [c for c in self.children(go) if self.s.go_name(c) == part]
            if not nxt:
                return None
            go = nxt[0]
        return go

    def path_from(self, base, go):
        names = []
        while go != base:
            names.append(self.s.go_name(go))
            p = self.tr(go).get('m_Father', {}).get('fileID')
            go = self.s.objs[p][1]['m_GameObject']['fileID']
        return '/'.join(reversed(names))

    def parent_xf(self, go):
        """Transformacion (x, y, giro, sx, sy) del padre de `go` respecto a la raiz (la raiz no cuenta)."""
        chain = []
        g = go
        while g != self.root:
            p = self.tr(g).get('m_Father', {}).get('fileID')
            g = self.s.objs[p][1]['m_GameObject']['fileID']
            if g != self.root:
                chain.append(g)
        x = y = rot = 0.0
        sx = sy = 1.0
        for g in reversed(chain):
            t = self.tr(g)
            lx, ly = float(t['m_LocalPosition']['x']) * sx, float(t['m_LocalPosition']['y']) * sy
            r = math.radians(rot)
            x, y = x + math.cos(r) * lx - math.sin(r) * ly, y + math.sin(r) * lx + math.cos(r) * ly
            rot += zrot(t['m_LocalRotation'])
            sx *= float(t['m_LocalScale']['x'])
            sy *= float(t['m_LocalScale']['y'])
        return x, y, rot, sx, sy

    def track_xf(self, go):
        """Pista de un SpriteRenderer: (x, y, giro, sx, sy del propio objeto; sx, sy del padre) y su posicion local.
        La raiz no lleva nada: su transform lo pone el core."""
        if go == self.root:
            return (0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0), (0.0, 0.0)
        t = self.tr(go)
        x, y, rot, sx, sy = self.parent_xf(go)
        xf = (x, y, rot + zrot(t['m_LocalRotation']), sx * float(t['m_LocalScale']['x']),
              sy * float(t['m_LocalScale']['y']), sx, sy)
        return xf, (float(t['m_LocalPosition']['x']), float(t['m_LocalPosition']['y']))

    def root_scale(self):
        t = self.tr(self.root)
        return float(t['m_LocalScale']['x']), float(t['m_LocalScale']['y'])

    def renderer(self, go):
        for c in self.s.comps(go):
            if c[1] == 'SpriteRenderer':
                return c[2]
        return None

    def animator(self, go):
        for c in self.s.comps(go):
            if c[1] == 'Animator':
                return c[2]
        return None

    def active(self, go):
        g = go
        while True:
            if not int(self.s.objs[g][1].get('m_IsActive', 1)):
                return False
            if g == self.root:
                return True
            p = self.tr(g).get('m_Father', {}).get('fileID')
            if not p:
                return True
            g = self.s.objs[p][1]['m_GameObject']['fileID']

    def walk(self, go=None):
        go = self.root if go is None else go
        yield go
        for c in self.children(go):
            yield from self.walk(c)


class Packer:
    def __init__(self, A, spr_name, pngs):
        self.A, self.spr_name, self.pngs = A, spr_name, pngs
        self.sprites, self.order = {}, []
        self.clips, self.tracks, self.keys = [], [], []

    def sprite(self, guid, allow_missing=False):
        if guid in self.sprites:
            return self.sprites[guid]['id']
        name = self.spr_name.get(guid)
        png = self.pngs.get(name) or self.pngs.get(re.sub(r'_\d$', '', name or ''))
        if png is None:
            if allow_missing:
                return -1
            raise SystemExit('falta el PNG del sprite %s' % name)
        im = Image.open(png).convert('RGBA')
        W, H = im.size
        bx0, by0, bx1, by1 = im.getchannel('A').getbbox() or (0, 0, 1, 1)
        ap = self.A.find('Sprite', name + '.asset')
        px, py = asset_pivot(ap)
        if abs(asset_ppu(ap) - 1.0) > 1e-4:
            raise SystemExit('%s tiene m_PixelsToUnits != 1' % name)
        self.sprites[guid] = {'id': len(self.order), 'name': name, 'img': im.crop((bx0, by0, bx1, by1)),
                              'ox': bx0 - px * W, 'oy': (H - by0) - py * H}
        self.order.append(guid)
        return self.sprites[guid]['id']

    def track(self, clip, path, base_pos, xf, layer, order, loop_len, allow_missing=False):
        sk = clip['sprites'].get(path, []) if clip else []
        pk = clip['pos'].get(path, []) if clip else []
        times = sorted(set([t for t, _ in sk] + [fl(k['time']) for k in pk] + [0.0]))
        k0 = len(self.keys)
        last = None
        for t in times:
            g = None
            for kt, kg in sk:
                if kt <= t + 1e-6:
                    g = kg
            sid = self.sprite(g, allow_missing) if g else -1
            p = eval_pos(pk, t) or base_pos
            cur = (sid, round(p[0], 3), round(p[1], 3))
            if cur != last:
                self.keys.append((t,) + cur)
                last = cur
        self.tracks.append((k0, len(self.keys) - k0, order, layer, xf, loop_len, path))

    def static_track(self, guid, base_pos, xf, layer, order):
        k0 = len(self.keys)
        self.keys.append((0.0, self.sprite(guid), round(base_pos[0], 3), round(base_pos[1], 3)))
        self.tracks.append((k0, 1, order, layer, xf, 0.0, 'static'))

    def add_clip(self, cname, src, clip):
        self.clips.append((cname, src, clip['len'] if clip else 0.0, clip['end'] if clip else 0.0,
                           clip['loop'] if clip else 0))

    def obj(self, name, h, ctrl_path):
        """Tablas de estados del Animator de la raiz; devuelve [(capa, primer clip, n estados)]."""
        A = self.A
        layers = controller_states(ctrl_path, A)
        main_paths = set()
        loaded = {}
        for _ln, sts, _d in layers:
            for _sn, cp in sts:
                if cp and cp not in loaded:
                    loaded[cp] = load_clip(cp)
                    main_paths |= set(loaded[cp]['sprites'])
        # renderers que no mueve el Animator principal: fijos o de un Animator hijo
        extras = []
        for go in h.walk():
            sr = h.renderer(go)
            if sr is None or not int(sr.get('m_Enabled', 1)) or not h.active(go):
                continue
            rel = h.path_from(h.root, go)
            if rel in main_paths:
                continue
            sub = None
            g = go
            while g != h.root:
                if h.animator(g) is not None:
                    sub = g
                    break
                p = h.tr(g).get('m_Father', {}).get('fileID')
                g = h.s.objs[p][1]['m_GameObject']['fileID']
            extras.append((go, rel, sub, sr))
        out = []
        for li, (ln, sts, default) in enumerate(layers):
            first = len(self.clips)
            for sn, cp in sts:
                clip = loaded.get(cp)
                t0 = len(self.tracks)
                if clip:
                    for path in clip['sprites']:
                        go = h.by_path(h.root, path)
                        if go is None:
                            continue
                        sr = h.renderer(go)
                        xf, base = h.track_xf(go)
                        self.track(clip, path, base, xf, layer_of(sr or {}), int((sr or {}).get('m_SortingOrder', 0)), 0.0)
                if li == 0:
                    for go, rel, sub, sr in extras:
                        xf, base = h.track_xf(go)
                        if sub is not None:
                            sg = h.animator(sub)['m_Controller'].get('guid')
                            sp = A.ctrl_by_guid.get(sg)
                            if not sp:
                                continue
                            _l, ssts, sd = controller_states(sp, A)[0]
                            scp = ssts[sd][1]
                            if not scp:
                                continue
                            sc = load_clip(scp)
                            spath = h.path_from(sub, go)
                            if spath in sc['sprites']:
                                self.track(sc, spath, base, xf, layer_of(sr), int(sr.get('m_SortingOrder', 0)), sc['len'])
                                continue
                        g = sr.get('m_Sprite', {}).get('guid')
                        if g and g in self.spr_name:
                            self.static_track(g, base, xf, layer_of(sr), int(sr.get('m_SortingOrder', 0)))
                self.clips.append(('%s_%s%s' % (name, ('L%d_' % li) if li else '', re.sub(r'\W', '_', str(sn)).upper()),
                                   os.path.basename(cp or ''), clip['len'] if clip else 0.0,
                                   clip['end'] if clip else 0.0, clip['loop'] if clip else 0, t0, len(self.tracks) - t0))
            out.append((ln, first, len(sts)))
        return out


def main(assets, scene, guidmap, sprite_json, spr_dir, out_assets, out_h):
    roots = assets.split(os.pathsep)
    A = Assets(roots)
    spr_name = json.load(open(sprite_json))
    pngs = {}
    for d in spr_dir.split(os.pathsep):
        for root, _dirs, files in os.walk(d):
            for fn in files:
                if fn.endswith('.png'):
                    pngs.setdefault(fn[:-4], os.path.join(root, fn))
    P = Packer(A, spr_name, pngs)
    sc = Scene(scene, guidmap)
    gos = {}
    for fid, (c, v) in sc.objs.items():
        if c == 'GameObject':
            gos.setdefault(sc.path(fid), fid)
    tables = []
    root_sc = []
    for name, src, where, ctrl in OBJS:
        if src == 'scene':
            h = Hier(sc, gos[where])
        else:
            ps = Scene(A.find('GameObject', where + '.prefab'))
            root = [g for g, (c, v) in ps.objs.items() if c == 'GameObject' and ps.path(g) == where][0]
            h = Hier(ps, root)
        if ctrl:
            cpath = A.find('AnimatorController', ctrl + '.controller')
        else:
            an = h.animator(h.root)
            cpath = A.ctrl_by_guid.get(an['m_Controller']['guid'])
            if not cpath:
                raise SystemExit('falta el controller de %s' % where)
        for ln, first, n in P.obj(name, h, cpath):
            tables.append((name, ln, first, n))
        root_sc.append((name, h.root_scale()))
    loose = []
    for cname, cfile, layer, order in LOOSE:
        clip = load_clip(A.find('AnimationClip', cfile + '.anim'))
        t0 = len(P.tracks)
        P.track(clip, '', (0.0, 0.0), (0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0), layer, order, 0.0, cname in ALLOW_MISSING)
        loose.append(len(P.clips))
        P.clips.append((cname, cfile, clip['len'], clip['end'], clip['loop'], t0, 1))

    import rectpack
    pk = rectpack.newPacker(mode=rectpack.PackingMode.Offline, pack_algo=rectpack.MaxRectsBssf,
                            sort_algo=rectpack.SORT_AREA, rotation=False)
    for g in P.order:
        w, hh = P.sprites[g]['img'].size
        pk.add_rect(w + PAD, hh + PAD, g)
    pk.add_bin(PAGE, PAGE, count=float('inf'))
    pk.pack()
    pos = {rid: (b, x, y) for b, x, y, w, hh, rid in pk.rect_list()}
    npages = 1 + max(v[0] for v in pos.values())
    pages = [Image.new('RGBA', (PAGE, PAGE), (0, 0, 0, 0)) for _ in range(npages)]
    for g, (pg, x, y) in pos.items():
        pages[pg].paste(P.sprites[g]['img'], (x, y))
    for i, p in enumerate(pages):
        used = p.getbbox() or (0, 0, 1, 1)
        hpx = min(PAGE, 1 << max(0, math.ceil(math.log2(max(1, used[3])))))
        p.crop((0, 0, PAGE, hpx)).save(os.path.join(out_assets, 'tree_en_atlas_%d.png' % i))

    o = ['#pragma once', '#include "atlas_types.h"', '#include "forest_atlas.h"',
         '// GENERADO por tools/pack_tree_enemies.py desde los Animator de Treetop Trouble. No editar a mano.',
         '// Clip = un estado de un Animator (TEN_<OBJ> + indice del estado en su controller) -> pistas (un SpriteRenderer',
         '// cada una: transformacion de su padre respecto a la raiz, capa y orden) -> llaves (tiempo, sprite, posicion local).',
         '// Las pistas con len > 0 son de un Animator hijo (ramitas): van en bucle con su propio reloj.',
         '', 'const int TREE_EN_ATLAS_PAGES = %d;' % npages, '',
         'struct TreeEnKey { float t; int16_t spr; float dx, dy; };',
         '// sel: SelectColor de la mariposa (1 Purple, 2 Yellow, 3 Pink); 0 = siempre.',
         'struct TreeEnTrack { uint16_t key0, nkeys; int16_t order; uint8_t layer; float px, py, rot, sx, sy, psx, psy, len; uint8_t sel; };',
         'struct TreeEnClip { float len, end; uint8_t loop, ntracks; uint16_t track0; };', '']
    o.append('enum TreeEnClipId : uint16_t')
    o.append('{')
    for i, cl in enumerate(P.clips):
        o.append('    TEN_%s = %d, // %s' % (cl[0], i, cl[1]))
    o.append('    TEN_CLIP_COUNT = %d' % len(P.clips))
    o.append('};')
    o.append('// Primer clip y numero de estados de cada capa de cada Animator')
    for name, ln, first, n in tables:
        lname = '' if first == [t for t in tables if t[0] == name][0][2] else '_' + re.sub(r'\W', '_', str(ln)).upper()
        o.append('const int TEN_%s%s_BASE = %d, TEN_%s%s_STATES = %d; // capa %s' % (name, lname, first, name, lname, n, ln))
    o.append('// localScale de la raiz de cada objeto en la escena o el prefab (el core solo da el espejo)')
    for name, (sx, sy) in root_sc:
        o.append('const float TEN_%s_SX = %sf, TEN_%s_SY = %sf;' % (name, f(sx), name, f(sy)))
    o.append('')
    o.append('const SpriteFrame TREE_EN_FRAMES[%d] = {' % len(P.order))
    for g in P.order:
        pg, x, y = pos[g]
        w, hh = P.sprites[g]['img'].size
        o.append('    {%d, %d, %d, %d, %d, 0, 0},' % (pg, x, y, w, hh))
    o.append('};')
    o.append('const ForestSprite TREE_EN_SPRITES[%d] = {' % len(P.order))
    for g in P.order:
        sp = P.sprites[g]
        pg, x, y = pos[g]
        w, hh = sp['img'].size
        o.append('    {%d, %d, %d, %d, %d, %s, %s}, // %s' % (pg, x, y, w, hh, f(sp['ox']), f(sp['oy']), sp['name']))
    o.append('};')
    o.append('const TreeEnKey TREE_EN_KEYS[%d] = {' % len(P.keys))
    for t, sid, dx, dy in P.keys:
        o.append('    {%s, %d, %s, %s},' % (f(t), sid, f(dx), f(dy)))
    o.append('};')
    o.append('const TreeEnTrack TREE_EN_TRACKS[%d] = {' % len(P.tracks))
    for k0, n, order, layer, xf, ln, path in P.tracks:
        sel = SELECT.get(path.split('/')[0], 0)
        o.append('    {%d, %d, %d, %d, %s, %s, %s, %s, %s, %s, %s, %s, %d}, // %s' % (
            k0, n, order, layer, f(xf[0]), f(xf[1]), f(xf[2]), f(xf[3]), f(xf[4]), f(xf[5]), f(xf[6]), f(ln), sel,
            path or '(raiz)'))
    o.append('};')
    o.append('const TreeEnClip TREE_EN_CLIPS[%d] = {' % len(P.clips))
    for cname, _cf, ln, end, loop, t0, nt in P.clips:
        o.append('    {%s, %s, %d, %d, %d}, // %s' % (f(ln), f(end), loop, nt, t0, cname))
    o.append('};')
    open(out_h, 'w').write('\n'.join(o) + '\n')
    print(len(P.order), 'sprites,', len(P.clips), 'clips,', len(P.keys), 'llaves,', npages, 'paginas')


if __name__ == '__main__':
    main(*sys.argv[1:8])
