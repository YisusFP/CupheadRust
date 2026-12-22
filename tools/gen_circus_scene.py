"""Genera core/src/levels/circus/scene_gen.rs (scene_level_platforming_2_1F, Funfair Fever).

Uso: python3 gen_circus_scene.py <escena.unity> <guidmap.json> <salida.rs>

Reutiliza `obb` y `f` de gen_forest_scene.py. Diferencias con Forest Follies / Treetop Trouble:
- Las plataformas moviles (PlatformingLevelMovingPlatform) llevan un PlatformingLevelEditorPlatform hijo, sin Sag.
- Las CircusPlatformingLevelDunkPlatform tienen una LevelPlatform hija suelta (BoxCollider2D propio); DUNK_COLS da su
  indice en COLLIDERS, en el mismo orden que enemies/data.rs (por x de la escena).
- No hay mosquitos ni PlatformingLevelPitMoveTrigger (MOSQS y PIT_TRIGGERS van vacios: los pide el motor comun).
"""
import math
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_forest_scene import CEIL, GROUND, WALL, f, obb  # noqa: E402
from uscene import Scene  # noqa: E402


TRAMP = -2


def b(v):
    return 'true' if v else 'false'


def ancestor(s, go, script):
    """GameObject mas cercano (el propio incluido) con el script pedido, y sus datos."""
    tr = s.go_tr[go]
    while tr:
        v = s.objs[tr][1]
        g = v['m_GameObject']['fileID']
        for c in s.comps(g):
            if c[1] == 'MonoBehaviour' and s.script_name(c[2]) == script:
                return g, c[2]
        tr = v.get('m_Father', {}).get('fileID')
    return None, None


def chain(s, go, mover_go):
    """Transforms locales de la raiz a `go` y el nivel que mueve pingpong_cr (255 = ninguno)."""
    out, dyn, tr = [], 255, s.go_tr[go]
    while tr:
        v = s.objs[tr][1]
        if mover_go is not None and v['m_GameObject']['fileID'] == mover_go:
            dyn = len(out)
        p, q, sc = v['m_LocalPosition'], v['m_LocalRotation'], v['m_LocalScale']
        r = math.degrees(2 * math.atan2(float(q['z']), float(q['w'])))
        out.append((p['x'], p['y'], r, sc['x'], sc['y']))
        tr = v.get('m_Father', {}).get('fileID')
    out.reverse()
    return out, (255 if dyn == 255 else len(out) - 1 - dyn)


def main(scene, guidmap, out):
    s = Scene(scene, guidmap)
    cols, chains, movers, plats, mover_ids = [], {}, [], [], {}

    # La trampolin mueve su suelo solido (enemies/trampoline.rs): va como un mover mas, al final de MOVERS.
    tramp = s.monos('CircusPlatformingLevelTrampoline')[0]
    tx, ty, *_ = s.go_world(tramp[2])

    def mover_of(go):
        if ancestor(s, go, 'CircusPlatformingLevelTrampoline')[0] is not None:
            return TRAMP, None
        mgo, m = ancestor(s, go, 'PlatformingLevelMovingPlatform')
        if mgo is None:
            return -1, None
        if mgo not in mover_ids:
            mover_ids[mgo] = len(movers)
            x, y, *_ = s.go_world(mgo)
            pts = m['path']['_points']
            movers.append((x, y, pts[0], pts[-1], m, s.path(mgo)))
            gx, gy, *_ = s.go_world(go)
            plats.append((gx - x, gy - y))
        return mover_ids[mgo], mgo

    def add(kind, plat, fall, box, mi, name):
        cx, cy, hw, hh, r, sx = box
        if mi == TRAMP:
            cx, cy = cx - tx, cy - ty
        elif mi >= 0:
            cx, cy = cx - movers[mi][0], cy - movers[mi][1]
        cols.append((kind, plat, fall, cx, cy, hw, hh, r, sx, mi, name))

    for _, v, go in s.monos('PlatformingLevelEditorPlatform'):
        if not s.active(go):
            continue
        size, off, name = v['_size'], v['_offset'], s.path(go)
        mi, mgo = mover_of(go)
        if int(v['_type']) == 0:
            chains[len(cols)] = chain(s, go, mgo)
            add(GROUND, True, bool(int(v['_canFallThrough'])), obb(s, go, size, off), mi, name)
            continue
        w, h, ox, oy = float(size['x']), float(size['y']), float(off['x']), float(off['y'])
        add(GROUND, False, False, obb(s, go, {'x': w, 'y': 20}, {'x': ox, 'y': oy + h / 2 - 10}), mi, name)
        add(WALL, False, False, obb(s, go, {'x': w, 'y': h - 40}, {'x': ox, 'y': oy}), mi, name)
        add(CEIL, False, False, obb(s, go, {'x': w, 'y': 20}, {'x': ox, 'y': oy - (h / 2 - 10)}), mi, name)

    dunk = []
    for _, v, go in sorted(s.monos('LevelPlatform'), key=lambda m: s.go_world(m[2])[0]):
        if not s.active(go):
            continue
        box = [c for c in s.comps(go) if c[1] == 'BoxCollider2D'][0][2]
        assert ancestor(s, go, 'CircusPlatformingLevelDunkPlatform')[0] is not None
        dunk.append(len(cols))
        chains[len(cols)] = chain(s, go, None)
        add(GROUND, True, bool(int(v['canFallThrough'])), obb(s, go, box['m_Size'], box['m_Offset']), -1, s.path(go))

    bd_t = float(tramp[1]['bounds'])
    cols = [c[:9] + ((len(movers) if c[9] == TRAMP else c[9]),) + c[10:] for c in cols]
    movers.append((tx, ty, {'x': -bd_t, 'y': 0}, {'x': bd_t, 'y': 0},
                   {'speed': 1, 'goingUp': 1, 'loopRepeatDelay': 0}, s.path(tramp[2])))
    plats.append((0.0, 0.0))

    lv = s.monos('PlatformingLevel')[0][1]
    cam, pit = lv['camera'], s.monos('LevelPit')[0][1]
    ex = s.monos('PlatformingLevelExit')[0]
    ex_w = s.go_world(ex[2])
    coins = sorted(s.go_world(go)[:2] for _, _, go in s.monos('LevelCoin'))
    bd = lv['bounds']
    o = []
    w = o.append
    w('// GENERADO por tools/gen_circus_scene.py desde %s. No editar a mano.' % os.path.basename(scene))
    w('use super::geom::{Col, Mosq, Mover, PitTrigger, Tr, CEIL, GROUND, WALL};')
    w('')
    sp = lv['spawns']['playerOneSingle']
    w('pub const SPAWN_P1: (f32, f32) = (%s, %s); // spawns.playerOneSingle' % (f(sp['x']), f(sp['y'])))
    w('/// Level.bounds (left, right, bottom); solo bottom esta habilitado.')
    w('pub const LEVEL_LEFT: f32 = %s;' % f(-int(bd['left'])))
    w('pub const LEVEL_RIGHT: f32 = %s;' % f(int(bd['right'])))
    w('pub const LEVEL_BOTTOM: f32 = %s;' % f(-int(bd['bottom'])))
    w('/// Level.Ceiling.')
    w('pub const LEVEL_TOP: f32 = %s;' % f(int(bd['top'])))
    w('pub const LEVEL_BOTTOM_ENABLED: bool = %s;' % b(int(bd['bottomEnabled'])))
    w('pub const CAMERA_ZOOM: f32 = %s;' % f(cam['zoom']))
    w('pub const CAMERA_MOVE_X: bool = %s;' % b(int(cam['moveX'])))
    w('pub const CAMERA_MOVE_Y: bool = %s;' % b(int(cam['moveY'])))
    w('pub const CAMERA_STABILIZE_Y: bool = %s;' % b(int(cam['stabilizeY'])))
    w('pub const CAMERA_PAD_TOP: f32 = %s;' % f(cam['stabilizePaddingTop']))
    w('pub const CAMERA_PAD_BOTTOM: f32 = %s;' % f(cam['stabilizePaddingBottom']))
    pts = cam['path']['_points']
    w('pub const CAMERA_PATH: [(f32, f32); %d] = [' % len(pts))
    for p in pts:
        w('    (%s, %s),' % (f(p['x']), f(p['y'])))
    w('];')
    w('/// LevelPit.extraOffset / forceMultiplier.')
    w('pub const PIT_EXTRA_OFFSET: f32 = %s;' % f(pit['extraOffset']))
    w('pub const PIT_FORCE_MULT: f32 = %s;' % f(pit['forceMultiplier']))
    w('/// PlatformingLevelExit (posicion, _exitDistance, onCompleteWaitTime).')
    w('pub const EXIT_X: f32 = %s;' % f(round(ex_w[0], 4)))
    w('pub const EXIT_Y: f32 = %s;' % f(round(ex_w[1], 4)))
    w('pub const EXIT_DISTANCE: f32 = %s;' % f(ex[1]['_exitDistance']))
    w('pub const EXIT_WAIT: f32 = %s;' % f(ex[1]['onCompleteWaitTime']))
    w('/// LevelCoin ordenadas por x (PlatformingLevel.Start ordena LevelCoinsIDs por xPos).')
    w('pub const COINS: [(f32, f32); %d] = [' % len(coins))
    for c in coins:
        w('    (%s, %s),' % (f(round(c[0], 3)), f(round(c[1], 3))))
    w('];')
    w('pub const MOVERS: [Mover; %d] = [' % len(movers))
    for x, y, p0, p1, m, name in movers:
        w('    // %s' % name)
        w('    Mover { ox: %s, oy: %s, p0: (%s, %s), p1: (%s, %s), speed: %s, going_up: %s, delay: %s },' % (
            f(round(x, 4)), f(round(y, 4)), f(p0['x']), f(p0['y']), f(p1['x']), f(p1['y']), f(m['speed']),
            b(int(m['goingUp'])), f(m['loopRepeatDelay'])))
    w('];')
    w('/// Mover del suelo de la trampolin: su path solo acota el indice de candidatos; la posicion la pone el enemigo.')
    w('pub const TRAMP_MOVER: usize = %d;' % (len(movers) - 1))
    w('/// Transform de la LevelPlatform hija de cada mover, relativo a su origen (BossCapture la graba en las filas L).')
    w('pub const MOVER_PLAT: [(f32, f32); %d] = [' % len(plats))
    for p in plats:
        w('    (%s, %s),' % (f(round(p[0], 4)), f(round(p[1], 4))))
    w('];')
    w('/// Sin mosquitos ni PitMoveTrigger en este nivel (los pide el motor comun).')
    w('pub const MOSQS: [Mosq; 0] = [];')
    w('pub const PIT_TRIGGERS: [PitTrigger; 0] = [];')
    w('/// Collider de la LevelPlatform de cada CircusPlatformingLevelDunkPlatform, por x.')
    w('pub const DUNK_COLS: [i16; %d] = [%s];' % (len(dunk), ', '.join(map(str, dunk))))
    flat, col_chain = [], []
    for i in range(len(cols)):
        lv_, dyn = chains.get(i, ([], 255))
        col_chain.append((len(flat) if lv_ else 0, len(lv_), dyn))
        flat.extend(lv_)
    w('/// Transforms locales (raiz -> LevelPlatform); COL_CHAIN = (inicio, niveles, nivel movil o 255).')
    w('pub const CHAIN: [Tr; %d] = [' % len(flat))
    for x, y, r, sx, sy in flat:
        w('    Tr { x: %s, y: %s, rot: %s, sx: %s, sy: %s },' % (f(x), f(y), f(r), f(sx), f(sy)))
    w('];')
    w('pub const COL_CHAIN: [(u16, u8, u8); %d] = [%s];' % (len(col_chain), ', '.join('(%d, %d, %d)' % c for c in col_chain)))
    kinds = {GROUND: 'GROUND', WALL: 'WALL', CEIL: 'CEIL'}
    w('pub const COLLIDERS: [Col; %d] = [' % len(cols))
    for k, plat, fall, cx, cy, hw, hh, r, sx, mi, name in cols:
        w('    // %s' % name)
        w('    Col { kind: %s, platform: %s, fall_through: %s, cx: %s, cy: %s, hw: %s, hh: %s, rot: %s, sx: %s, mover: %d, sag: 0.0 },' % (
            kinds[k], b(plat), b(fall), f(round(cx, 4)), f(round(cy, 4)), f(round(hw, 4)), f(round(hh, 4)),
            f(round(r, 4)), f(round(sx, 7)), mi))
    w('];')
    with open(out, 'w', newline='\n') as fh:
        fh.write('\n'.join(o) + '\n')
    print(len(cols), 'colliders,', len(movers), 'movers,', len(dunk), 'dunk,', len(coins), 'monedas')


if __name__ == '__main__':
    main(*sys.argv[1:4])
