"""Genera core/src/levels/harbour/scene_gen.rs (Perilous Piers, scene_level_platforming_3_1F).

Uso: python3 gen_harbour_scene.py <escena.unity> <guidmap.json> <salida.rs>

Mismas fuentes que gen_forest_scene.py (PlatformingLevelEditorPlatform, colliders sueltos en capas 18/19/20,
PlatformingLevelPlatformSag, Level, LevelPit, salida y monedas) y ademas las LevelPlatform que mueven los objetos del
puerto, que van como MOVERS (en este orden): HarbourPlatformingLevelTentaclePlatform, LevelPlatform de los cangrejos y
HarbourPlatformingLevelOctopusHead. enemies::step_platforms escribe su posicion en cada cuadro; el path p0..p1 solo
acota por donde pueden pasar (motor/candidates.rs).
"""
import math
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_forest_scene import CEIL, GROUND, WALL, f, obb  # noqa: E402
from uscene import Scene  # noqa: E402

KINDS = {GROUND: 'GROUND', WALL: 'WALL', CEIL: 'CEIL'}


def b(v):
    return 'true' if int(v) else 'false'


def editor_platforms(s, cols, chain):
    for _, v, go in s.monos('PlatformingLevelEditorPlatform'):
        if not s.active(go):
            continue
        size, off, name = v['_size'], v['_offset'], s.path(go)
        if int(v['_type']) == 0:
            chain[len(cols)] = go
            cols.append((GROUND, True, bool(int(v['_canFallThrough']))) + obb(s, go, size, off) + (-1, 0.0, name))
            continue
        sx, sy, ox, oy = float(size['x']), float(size['y']), float(off['x']), float(off['y'])
        for kind, h, dy in ((GROUND, 20, sy / 2 - 10), (WALL, sy - 40, 0), (CEIL, 20, 10 - sy / 2)):
            box = obb(s, go, {'x': sx, 'y': h}, {'x': ox, 'y': oy + dy})
            if h > 0:
                cols.append((kind, False, False) + box + (-1, 0.0, name))


def box_of(s, go):
    return [c for c in s.comps(go) if c[1] == 'BoxCollider2D'][0][2]


def main(scene, guidmap, out):
    s = Scene(scene, guidmap)
    cols, chain_go = [], {}
    editor_platforms(s, cols, chain_go)
    for fid, (cls, v) in s.objs.items():
        if cls != 'GameObject' or int(v.get('m_Layer', 0)) not in (18, 19, 20) or not s.active(fid):
            continue
        kind = {20: GROUND, 18: WALL, 19: CEIL}[int(v['m_Layer'])]
        for c in s.comps(fid):
            if c[1] == 'BoxCollider2D':
                cols.append((kind, False, False) + obb(s, fid, c[2]['m_Size'], c[2]['m_Offset']) + (-1, 0.0, s.path(fid)))
    for _, v, go in s.monos('PlatformingLevelPlatformSag'):
        if not s.active(go):
            continue
        box = box_of(s, go)
        chain_go[len(cols)] = go
        cols.append((GROUND, True, bool(int(v['canFallThrough']))) + obb(s, go, box['m_Size'], box['m_Offset'])
                    + (-1, float(v['sagAmount']), s.path(go)))

    movers = []  # (x, y, (p0), (p1), nombre)
    dyn = {}  # collider -> (sx, sy) de su unico nivel movil
    for script, x0, x1 in (('HarbourPlatformingLevelTentaclePlatform', 0, 0), ('LevelPlatform', -2500, 2500),
                           ('HarbourPlatformingLevelOctopusHead', -100, 7000)):
        for _, v, go in sorted(s.monos(script), key=lambda m: s.go_world(m[2])[0]):
            if not s.active(go):
                continue
            gx, gy, sx, sy, _ = s.go_world(go)
            box = box_of(s, go)
            cx, cy, hw, hh, r, psx = obb(s, go, box['m_Size'], box['m_Offset'])
            dyn[len(cols)] = (sx, sy)
            cols.append((GROUND, True, bool(int(v['canFallThrough'])), cx - gx, cy - gy, hw, hh, r, psx, len(movers), 0.0,
                         s.path(go)))
            movers.append((gx, gy, x0, x1, s.path(go)))

    lv = s.monos('PlatformingLevel')[0][1]
    cam, bd = lv['camera'], lv['bounds']
    pit = s.monos('LevelPit')[0][1]
    _, exv, exgo = s.monos('PlatformingLevelExit')[0]
    ex = s.go_world(exgo)
    coins = sorted(s.go_world(go)[:2] for _, _, go in s.monos('LevelCoin'))
    p1 = lv['spawns']['playerOneSingle']
    o = []
    w = o.append
    w('// GENERADO por tools/gen_harbour_scene.py desde %s. No editar a mano.' % os.path.basename(scene))
    w('use super::geom::{CEIL, Col, GROUND, Mosq, Mover, PitTrigger, Tr, WALL};')
    w('')
    w('pub const SPAWN_P1: (f32, f32) = (%s, %s); // spawns.playerOneSingle' % (f(p1['x']), f(p1['y'])))
    w('/// Level.bounds (left, right, bottom); solo bottom esta habilitado.')
    w('pub const LEVEL_LEFT: f32 = %s;' % f(-int(bd['left'])))
    w('pub const LEVEL_RIGHT: f32 = %s;' % f(int(bd['right'])))
    w('pub const LEVEL_BOTTOM: f32 = %s;' % f(-int(bd['bottom'])))
    w('pub const LEVEL_BOTTOM_ENABLED: bool = %s;' % b(bd['bottomEnabled']))
    w('pub const CAMERA_ZOOM: f32 = %s;' % f(cam['zoom']))
    w('pub const CAMERA_MOVE_X: bool = %s;' % b(cam['moveX']))
    w('pub const CAMERA_MOVE_Y: bool = %s;' % b(cam['moveY']))
    assert not int(cam['stabilizeY']) and not int(cam['pathMovesOnlyForward'])
    pts = cam['path']['_points']
    w('pub const CAMERA_PATH: [(f32, f32); %d] = [' % len(pts))
    o.extend('    (%s, %s),' % (f(p['x']), f(p['y'])) for p in pts)
    w('];')
    w('/// LevelPit.extraOffset / forceMultiplier.')
    w('pub const PIT_EXTRA_OFFSET: f32 = %s;' % f(pit['extraOffset']))
    w('pub const PIT_FORCE_MULT: f32 = %s;' % f(pit['forceMultiplier']))
    w('/// PlatformingLevelExit (posicion, _exitDistance, onCompleteWaitTime).')
    w('pub const EXIT_X: f32 = %s;' % f(ex[0]))
    w('pub const EXIT_Y: f32 = %s;' % f(ex[1]))
    w('pub const EXIT_DISTANCE: f32 = %s;' % f(exv['_exitDistance']))
    w('pub const EXIT_WAIT: f32 = %s;' % f(exv['onCompleteWaitTime']))
    w('/// LevelCoin ordenadas por x (PlatformingLevel.Start ordena LevelCoinsIDs por xPos).')
    w('pub const COINS: [(f32, f32); %d] = [' % len(coins))
    o.extend('    (%s, %s),' % (f(round(x, 3)), f(round(y, 3))) for x, y in coins)
    w('];')
    w('/// LevelPlatform que mueven los objetos del puerto (4 tentaculos, 3 cangrejos, cabeza del pulpo): transform de')
    w('/// escena y tramo de x que pueden recorrer. Las mueve enemies::step_platforms, no pingpong_cr.')
    w('pub const MOVERS: [Mover; %d] = [' % len(movers))
    for x, y, x0, x1, name in movers:
        w('    // %s' % name)
        w('    Mover { ox: %s, oy: %s, p0: (%s, 0.0), p1: (%s, 0.0), speed: 1.0, going_up: true, delay: 0.0 },'
          % (f(round(x, 4)), f(round(y, 4)), f(x0), f(x1)))
    w('];')
    w('/// Sin mosquitos ni PlatformingLevelPitMoveTrigger en este nivel (los pide el motor compartido).')
    w('pub const MOSQS: [Mosq; 0] = [];')
    w('pub const PIT_TRIGGERS: [PitTrigger; 0] = [];')
    chain, col_chain = [], []
    for i in range(len(cols)):
        if i in dyn:
            col_chain.append((len(chain), 1, 0))
            chain.append((0, 0, 0) + dyn[i])
            continue
        if i not in chain_go:
            col_chain.append((0, 0, 255))
            continue
        lvs, tr = [], s.go_tr[chain_go[i]]
        while tr:
            v = s.objs[tr][1]
            p, q, sc = v['m_LocalPosition'], v['m_LocalRotation'], v['m_LocalScale']
            r = math.degrees(2 * math.atan2(float(q['z']), float(q['w'])))
            lvs.append((p['x'], p['y'], r, sc['x'], sc['y']))
            tr = v.get('m_Father', {}).get('fileID')
        col_chain.append((len(chain), len(lvs), 255))
        chain.extend(reversed(lvs))
    w('/// Transforms locales (raiz -> LevelPlatform); COL_CHAIN = (inicio, niveles, nivel movil o 255). Las de MOVERS')
    w('/// llevan un solo nivel con su escala en mundo.')
    w('pub const CHAIN: [Tr; %d] = [' % len(chain))
    o.extend('    Tr { x: %s, y: %s, rot: %s, sx: %s, sy: %s },' % tuple(f(v) for v in t) for t in chain)
    w('];')
    w('pub const COL_CHAIN: [(u16, u8, u8); %d] = [%s];' % (len(col_chain), ', '.join('(%d, %d, %d)' % c for c in col_chain)))
    w('pub const COLLIDERS: [Col; %d] = [' % len(cols))
    for k, plat, fall, cx, cy, hw, hh, r, sx, mi, sag, name in cols:
        w('    // %s' % name)
        w('    Col { kind: %s, platform: %s, fall_through: %s, cx: %s, cy: %s, hw: %s, hh: %s, rot: %s, sx: %s, mover: %d, sag: %s },'
          % (KINDS[k], b(plat), b(fall), f(round(cx, 4)), f(round(cy, 4)), f(round(hw, 4)), f(round(hh, 4)),
             f(round(r, 4)), f(round(sx, 7)), mi, f(sag)))
    w('];')
    open(out, 'w', newline='\n').write('\n'.join(o) + '\n')
    print(len(cols), 'colliders,', len(movers), 'movers,', len(coins), 'monedas')


if __name__ == '__main__':
    main(*sys.argv[1:4])
