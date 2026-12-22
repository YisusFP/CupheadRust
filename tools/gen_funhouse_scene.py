"""Genera core/src/levels/funhouse/scene_gen.rs desde scene_level_platforming_2_2F.unity (Funhouse Frazzle).

Uso: python3 gen_funhouse_scene.py <escena.unity> <guidmap.json> <salida.rs>

La geometria sigue las reglas de gen_forest_scene.py (PlatformingLevelEditorPlatform y colliders sueltos en capas
18/19/20). Propio del nivel: grupos de los bloqueos de boca de FunhousePlatformingLevelWall (se apagan al abrir),
FunhousePlatformingLevelMovingFloor y PlatformingLevelReverseGravitySwitch.
"""
import os
import math
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_forest_scene import CEIL, GROUND, WALL, f, obb  # noqa: E402
from uscene import Scene  # noqa: E402

KIND = {GROUND: 'GROUND', WALL: 'WALL', CEIL: 'CEIL'}
BLOCKS = ('mouthBlockageTop', 'mouthBlockageBottom', 'middleBlockage', 'deadBlockage')


def yn(v):
    return 'true' if v else 'false'


def install_world(s):
    """uscene solo compone giros en z; aqui hay plataformas giradas 180 grados en x (cuaternion x~1), que en 2D son
    un espejo. Se compone la submatriz xy completa y se descompone en giro + escala con signo."""
    cache = {}

    def mat(tr):
        if tr in cache:
            return cache[tr]
        v = s.objs[tr][1]
        p, sc, q = v.get('m_LocalPosition', {}), v.get('m_LocalScale', {}), v.get('m_LocalRotation', {})
        x, y, z, w = (float(q.get(k, d)) for k, d in (('x', 0), ('y', 0), ('z', 0), ('w', 1)))
        lx, ly = float(p.get('x', 0)), float(p.get('y', 0))
        kx, ky = float(sc.get('x', 1)), float(sc.get('y', 1))
        m = ((1 - 2 * (y * y + z * z)) * kx, 2 * (x * y - z * w) * ky,
             2 * (x * y + z * w) * kx, (1 - 2 * (x * x + z * z)) * ky)
        father = v.get('m_Father', {}).get('fileID')
        if father:
            tx, ty, n = mat(father)
            lx, ly = tx + n[0] * lx + n[1] * ly, ty + n[2] * lx + n[3] * ly
            m = (n[0] * m[0] + n[1] * m[2], n[0] * m[1] + n[1] * m[3],
                 n[2] * m[0] + n[3] * m[2], n[2] * m[1] + n[3] * m[3])
        cache[tr] = (lx, ly, m)
        return cache[tr]

    def world(tr):
        x, y, m = mat(tr)
        kx = math.hypot(m[0], m[2])
        return (x, y, kx, (m[0] * m[3] - m[1] * m[2]) / kx, math.degrees(math.atan2(m[2], m[0])))

    s.world = world


def main(scene, guidmap, out):
    s = Scene(scene, guidmap)
    install_world(s)
    groups = {}  # GameObject -> grupo (1 + 4 * pared + indice en BLOCKS)
    walls = sorted(s.monos('FunhousePlatformingLevelWall'), key=lambda m: s.go_world(m[2])[0])
    for w, (_, v, _go) in enumerate(walls):
        for k, name in enumerate(BLOCKS):
            fid = v[name]['fileID']
            cls, obj = s.objs[fid]
            go = fid if cls == 'GameObject' else obj['m_GameObject']['fileID']
            groups[go] = 1 + w * 4 + k

    cols = []  # (kind, platform, fall, cx, cy, hw, hh, rot, sx, group, name)

    def add(kind, plat, fall, box, go):
        cols.append((kind, plat, fall) + box + (groups.get(go, 0), s.path(go)))

    for _, v, go in s.monos('PlatformingLevelEditorPlatform'):
        if not s.active(go):
            continue
        size, off = v['_size'], v['_offset']
        if int(v['_type']) == 0:
            add(GROUND, True, bool(int(v['_canFallThrough'])), obb(s, go, size, off), go)
        else:
            sx, sy = float(size['x']), float(size['y'])
            ox, oy = float(off['x']), float(off['y'])
            add(GROUND, False, False, obb(s, go, {'x': sx, 'y': 20}, {'x': ox, 'y': oy + sy / 2 - 10}), go)
            add(WALL, False, False, obb(s, go, {'x': sx, 'y': sy - 40}, {'x': ox, 'y': oy}), go)
            add(CEIL, False, False, obb(s, go, {'x': sx, 'y': 20}, {'x': ox, 'y': oy - (sy / 2 - 10)}), go)
    for fid, (cls, v) in s.objs.items():
        if cls != 'GameObject' or int(v.get('m_Layer', 0)) not in (18, 19, 20) or not s.active(fid):
            continue
        kind = {20: GROUND, 18: WALL, 19: CEIL}[int(v['m_Layer'])]
        for c in s.comps(fid):
            if c[1] == 'BoxCollider2D':
                add(kind, False, False, obb(s, fid, c[2]['m_Size'], c[2]['m_Offset']), fid)

    floors = []
    for _, v, go in s.monos('FunhousePlatformingLevelMovingFloor'):
        if not s.active(go):
            continue
        box = [c for c in s.comps(go) if c[1] == 'BoxCollider2D'][0][2]
        cx, cy, hw, hh, r, sx = obb(s, go, box['m_Size'], box['m_Offset'])
        vel = float(v['velocity'])
        # Start(): localScale.x == 1 -> -velocity; si no, +velocity
        floors.append((cx, cy, hw, hh, r, -vel if float(s.objs[s.go_tr[go]][1]['m_LocalScale']['x']) == 1.0 else vel, s.path(go)))
    floors.sort()
    switches = []
    for _, v, go in s.monos('PlatformingLevelReverseGravitySwitch'):
        if not s.active(go):
            continue
        box = [c for c in s.comps(go) if c[1] == 'BoxCollider2D'][0][2]
        cx, cy, hw, hh, _r, _ = obb(s, go, box['m_Size'], box['m_Offset'])
        switches.append((cx, cy, hw, hh, float(v['coolDown'])))
    switches.sort()

    lv = s.monos('PlatformingLevel')[0][1]
    cam, b = lv['camera'], lv['bounds']
    pit = s.monos('LevelPit')[0]
    ex = [m for m in s.monos('PlatformingLevelExit') if s.active(m[2])][0]
    coins = sorted((s.go_world(go)[0], s.go_world(go)[1]) for _, _, go in s.monos('LevelCoin'))

    o = []
    w = o.append
    w('// GENERADO por tools/gen_funhouse_scene.py desde %s. No editar a mano.' % os.path.basename(scene))
    w('use super::geom::{CEIL, Col, GROUND, WALL};')
    w('pub const SPAWN_P1: (f32, f32) = (%s, %s);' %
      (f(lv['spawns']['playerOneSingle']['x']), f(lv['spawns']['playerOneSingle']['y'])))
    w('pub const LEVEL_LEFT: f32 = %s;' % f(-int(b['left'])))
    w('pub const LEVEL_RIGHT: f32 = %s;' % f(int(b['right'])))
    w('pub const LEVEL_BOTTOM: f32 = %s;' % f(-int(b['bottom'])))
    w('pub const CAMERA_ZOOM: f32 = %s;' % f(cam['zoom']))
    w('pub const CAMERA_MOVE_X: bool = %s;' % yn(int(cam['moveX'])))
    w('pub const CAMERA_MOVE_Y: bool = %s;' % yn(int(cam['moveY'])))
    w('pub const CAMERA_STABILIZE_Y: bool = %s;' % yn(int(cam['stabilizeY'])))
    w('pub const CAMERA_PAD_TOP: f32 = %s;' % f(cam['stabilizePaddingTop']))
    w('pub const CAMERA_PAD_BOTTOM: f32 = %s;' % f(cam['stabilizePaddingBottom']))
    pts = cam['path']['_points']
    w('pub const CAMERA_PATH: [(f32, f32); %d] = [' % len(pts))
    for p in pts:
        w('    (%s, %s),' % (f(p['x']), f(p['y'])))
    w('];')
    w('pub const PIT_EXTRA_OFFSET: f32 = %s;' % f(pit[1]['extraOffset']))
    w('pub const PIT_FORCE_MULT: f32 = %s;' % f(pit[1]['forceMultiplier']))
    e = s.go_world(ex[2])
    w('pub const EXIT_X: f32 = %s;' % f(round(e[0], 3)))
    w('pub const EXIT_DISTANCE: f32 = %s;' % f(ex[1]['_exitDistance']))
    w('pub const EXIT_WAIT: f32 = %s;' % f(ex[1]['onCompleteWaitTime']))
    w('pub const COINS: [(f32, f32); %d] = [' % len(coins))
    for c in coins:
        w('    (%s, %s),' % (f(round(c[0], 3)), f(round(c[1], 3))))
    w('];')
    w('/// PlatformingLevelReverseGravitySwitch: (cx, cy, medio ancho, medio alto, ParrySwitch.coolDown).')
    w('pub const SWITCHES: [(f32, f32, f32, f32, f32); %d] = [' % len(switches))
    for sw in switches:
        w('    (%s),' % ', '.join(f(round(v, 3)) for v in sw))
    w('];')
    w('/// FunhousePlatformingLevelMovingFloor: caja y velocidad de la fuerza de suelo.')
    w('pub const FLOORS: [(Col, f32); %d] = [' % len(floors))
    for cx, cy, hw, hh, r, v, name in floors:
        w('    // %s' % name)
        w('    (Col { kind: GROUND, platform: false, fall_through: false, cx: %s, cy: %s, hw: %s, hh: %s, rot: %s, '
          'sx: 1.0, mover: -1, sag: 0.0 }, %s),' % (f(round(cx, 4)), f(round(cy, 4)), f(round(hw, 4)),
                                                  f(round(hh, 4)), f(round(r, 4)), f(v)))
    w('];')
    w('/// Grupo de cada collider: 0 fijo; 1 + 4 * pared + (boca arriba, boca abajo, centro, muerta).')
    w('pub const GROUPS: [u8; %d] = [%s];' % (len(cols), ', '.join(str(c[9]) for c in cols)))
    w('pub const COLLIDERS: [Col; %d] = [' % len(cols))
    for k, plat, fall, cx, cy, hw, hh, r, sx, _g, name in cols:
        w('    // %s' % name)
        w('    Col { kind: %s, platform: %s, fall_through: %s, cx: %s, cy: %s, hw: %s, hh: %s, rot: %s, sx: %s, '
          'mover: -1, sag: 0.0 },' % (KIND[k], yn(plat), yn(fall), f(round(cx, 4)), f(round(cy, 4)), f(round(hw, 4)),
                                      f(round(hh, 4)), f(round(r, 4)), f(round(sx, 7))))
    w('];')
    open(out, 'w', newline='\n').write('\n'.join(o) + '\n')
    print(len(cols), 'colliders,', len(floors), 'floors,', len(switches), 'switches,', len(coins), 'coins')


if __name__ == '__main__':
    main(*sys.argv[1:4])
