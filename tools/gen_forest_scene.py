"""Genera el scene_gen.rs de un nivel de plataformas: levels/forest (scene_level_platforming_1_1F, Forest Follies)
y levels/tree (scene_level_platforming_1_2F, Treetop Trouble).

Uso: python3 gen_forest_scene.py <escena.unity> <guidmap.json> <salida.rs>

Fuentes:
- PlatformingLevelEditorPlatform.Awake: Platform = BoxCollider2D (trigger) + LevelPlatform (capa Bounds_Ground);
  Solid = hijos ground (capa 20, alto 20 arriba), walls (18, size - (0,40)) y ceiling (19, alto 20 abajo).
- Colliders sueltos en capas 18/19/20 (Complex_002/Collider_Static).
- PlatformingLevelPlatformSag (LevelPlatform con su BoxCollider2D) hijo de PlatformingLevelMovingPlatform.
- Level (PlatformingLevel): spawns, bounds, camara (modo Path, zoom, path), LevelPit, Exit, LevelCoin.
- PlatformingLevelPitMoveTrigger: rectangulo (Start: RectUtils.NewFromCenter) que pone LevelPit.ExtraOffset.
- TreePlatformingLevelMosquito: su LevelPlatform hija va como mover extra (indice MOVERS.len() + k); la mueven
  las corrutinas del mosquito (levels/tree), no pingpong_cr.
"""
import math
import sys

sys.path.insert(0, __file__.rsplit('/', 1)[0])
from uscene import Scene  # noqa: E402

GROUND, WALL, CEIL = 0, 1, 2


def f(v):
    s = repr(float(v))
    return s if ('.' in s or 'e' in s) else s + '.0'


def obb(s, go, size, offset):
    """Caja del collider en mundo: (cx, cy, hw, hh, rot_grados, escala_x_mundo)."""
    x, y, sx, sy, r = s.go_world(go)
    ox, oy = float(offset['x']) * sx, float(offset['y']) * sy
    c, sn = math.cos(math.radians(r)), math.sin(math.radians(r))
    return (x + c * ox - sn * oy, y + sn * ox + c * oy,
            abs(float(size['x']) * sx) / 2, abs(float(size['y']) * sy) / 2, r, sx)


def main(scene, guidmap, out):
    s = Scene(scene, guidmap)
    cols = []  # (kind, platform, fall, cx, cy, hw, hh, rot, sx, mover, sag, name)
    chain_go = {}  # indice de collider -> (GameObject de su LevelPlatform, GameObject movil o None)

    for _, v, go in s.monos('PlatformingLevelEditorPlatform'):
        if not s.active(go):
            continue
        size, off = v['_size'], v['_offset']
        name = s.path(go)
        if int(v['_type']) == 0:
            chain_go[len(cols)] = (go, None)
            cols.append((GROUND, True, bool(int(v['_canFallThrough']))) + obb(s, go, size, off) + (-1, 0.0, name))
        else:
            sx, sy = float(size['x']), float(size['y'])
            ox, oy = float(off['x']), float(off['y'])
            top = obb(s, go, {'x': sx, 'y': 20}, {'x': ox, 'y': oy + sy / 2 - 10})
            mid = obb(s, go, {'x': sx, 'y': sy - 40}, {'x': ox, 'y': oy})
            bot = obb(s, go, {'x': sx, 'y': 20}, {'x': ox, 'y': oy - (sy / 2 - 10)})
            cols.append((GROUND, False, False) + top + (-1, 0.0, name))
            cols.append((WALL, False, False) + mid + (-1, 0.0, name))
            cols.append((CEIL, False, False) + bot + (-1, 0.0, name))

    for fid, (cls, v) in s.objs.items():
        if cls != 'GameObject' or int(v.get('m_Layer', 0)) not in (18, 19, 20) or not s.active(fid):
            continue
        kind = {20: GROUND, 18: WALL, 19: CEIL}[int(v['m_Layer'])]
        for c in s.comps(fid):
            if c[1] == 'BoxCollider2D':
                cols.append((kind, False, False) + obb(s, fid, c[2]['m_Size'], c[2]['m_Offset']) + (-1, 0.0, s.path(fid)))

    movers = []  # (ox, oy, p0x, p0y, p1x, p1y, speed, going_up, delay)
    mover_plat = []  # transform de la PlatformingLevelPlatformSag relativo al origen del mover
    for _, v, go in s.monos('PlatformingLevelPlatformSag'):
        if not s.active(go):
            continue
        box = [c for c in s.comps(go) if c[1] == 'BoxCollider2D'][0][2]
        # padre con PlatformingLevelMovingPlatform
        tr = s.objs[s.go_tr[go]][1]['m_Father']['fileID']
        pgo = s.objs[tr][1]['m_GameObject']['fileID']
        mv = [c[2] for c in s.comps(pgo) if c[1] == 'MonoBehaviour' and s.script_name(c[2]) == 'PlatformingLevelMovingPlatform']
        mi = -1
        if mv:
            m = mv[0]
            px, py, *_ = s.go_world(pgo)
            pts = m['path']['_points']
            movers.append((px, py, pts[0]['x'], pts[0]['y'], pts[-1]['x'], pts[-1]['y'],
                           float(m['speed']), bool(int(m['goingUp'])), float(m['loopRepeatDelay'])))
            mi = len(movers) - 1
            gx, gy, *_ = s.go_world(go)
            mover_plat.append((gx - px, gy - py))
        chain_go[len(cols)] = (go, pgo if mi >= 0 else None)
        cx, cy, hw, hh, r, psx = obb(s, go, box['m_Size'], box['m_Offset'])
        if mi >= 0:
            # el collider se guarda relativo al origen del mover (path.Lerp se suma a _offset)
            cx -= movers[mi][0]
            cy -= movers[mi][1]
        cols.append((GROUND, True, bool(int(v['canFallThrough'])), cx, cy, hw, hh, r, psx, mi,
                     float(v['sagAmount']), s.path(go)))

    # mosquitos: (x, y, YPositionUp, returnTime, reappearDelay, type, shootsUp, shootUpTime, speed)
    mosqs = []
    for _, v, go in sorted(s.monos('TreePlatformingLevelMosquito'), key=lambda m: s.path(m[2])):
        if not s.active(go):
            continue
        mx, my, *_ = s.go_world(go)
        mosqs.append((mx, my, float(v['YPositionUp']), float(v['returnTime']), float(v['reappearDelay']), int(v['type']),
                      bool(int(v['projectileShootsUP'])), float(v['projectileShootUpTime']), float(v['projectileSpeed']),
                      s.path(go)))
        pl = v['platform']['fileID']
        pgo = s.objs[pl][1]['m_GameObject']['fileID']
        box = [c for c in s.comps(pgo) if c[1] == 'BoxCollider2D'][0][2]
        cx, cy, hw, hh, r, psx = obb(s, pgo, box['m_Size'], box['m_Offset'])
        # el mover es la LevelPlatform hija (lo que graba BossCapture en las filas L); la caja va relativa a ella
        chain_go[len(cols)] = (pgo, go)  # el mosquito vuela: su LevelPlatform hija va con el
        gx, gy, *_ = s.go_world(pgo)
        mosqs[-1] = mosqs[-1][:9] + (gx - mx, gy - my) + mosqs[-1][9:]
        cols.append((GROUND, True, bool(int(s.objs[pl][1]['canFallThrough'])), cx - gx, cy - gy, hw, hh, r, psx,
                     -2 - (len(mosqs) - 1), 0.0, s.path(pgo)))
    pits = []
    for _, v, go in s.monos('PlatformingLevelPitMoveTrigger'):
        px, py, *_ = s.go_world(go)
        t = v['trigger']
        cx, cy = float(t['Position']['x']) + px, float(t['Position']['y']) + py
        w_, h_ = float(t['Size']['x']), float(t['Size']['y'])
        pits.append((cx - w_ / 2, cy - h_ / 2, cx + w_ / 2, cy + h_ / 2, float(v['pitOffset']), s.path(go)))

    lv = s.monos('PlatformingLevel')[0][1]
    cam = lv['camera']
    pit = s.monos('LevelPit')[0]
    ex_go = s.monos('PlatformingLevelExit')[0]
    coins = sorted((s.go_world(go)[0], s.go_world(go)[1]) for _, _, go in s.monos('LevelCoin'))

    o = []
    w = o.append
    # los mosquitos van detras de los movers de pingpong_cr
    cols = [c[:9] + ((len(movers) - 2 - c[9]),) + c[10:] if c[9] <= -2 else c for c in cols]
    import os
    w('// GENERADO por tools/gen_forest_scene.py desde %s. No editar a mano.' % os.path.basename(scene))
    w('use super::geom::{Col, Mosq, Mover, PitTrigger, Tr, CEIL, GROUND, WALL};')
    w('')
    w('pub const SPAWN_P1: (f32, f32) = (%s, %s); // spawns.playerOneSingle' %
      (f(lv['spawns']['playerOneSingle']['x']), f(lv['spawns']['playerOneSingle']['y'])))
    b = lv['bounds']
    w('/// Level.bounds (left, right, top, bottom); solo bottom esta habilitado.')
    w('pub const LEVEL_LEFT: f32 = %s;' % f(-int(b['left'])))
    w('pub const LEVEL_RIGHT: f32 = %s;' % f(int(b['right'])))
    w('pub const LEVEL_BOTTOM: f32 = %s;' % f(-int(b['bottom'])))
    w('pub const LEVEL_BOTTOM_ENABLED: bool = %s;' % ('true' if int(b['bottomEnabled']) else 'false'))
    w('pub const CAMERA_ZOOM: f32 = %s;' % f(cam['zoom']))
    w('pub const CAMERA_MOVE_X: bool = %s;' % ('true' if int(cam['moveX']) else 'false'))
    w('pub const CAMERA_MOVE_Y: bool = %s;' % ('true' if int(cam['moveY']) else 'false'))
    w('/// stabilizeY / stabilizePaddingTop / stabilizePaddingBottom (CupheadLevelCamera.UpdatePath).')
    w('pub const CAMERA_STABILIZE_Y: bool = %s;' % ('true' if int(cam['stabilizeY']) else 'false'))
    w('pub const CAMERA_PAD_TOP: f32 = %s;' % f(cam['stabilizePaddingTop']))
    w('pub const CAMERA_PAD_BOTTOM: f32 = %s;' % f(cam['stabilizePaddingBottom']))
    pts = cam['path']['_points']
    w('pub const CAMERA_PATH: [(f32, f32); %d] = [' % len(pts))
    for p in pts:
        w('    (%s, %s),' % (f(p['x']), f(p['y'])))
    w('];')
    w('/// LevelPit.extraOffset / forceMultiplier.')
    w('pub const PIT_EXTRA_OFFSET: f32 = %s;' % f(pit[1]['extraOffset']))
    w('pub const PIT_FORCE_MULT: f32 = %s;' % f(pit[1]['forceMultiplier']))
    ex = s.go_world(ex_go[2])
    w('/// PlatformingLevelExit (posicion, _exitDistance, onCompleteWaitTime).')
    w('pub const EXIT_X: f32 = %s;' % f(ex[0]))
    w('pub const EXIT_Y: f32 = %s;' % f(ex[1]))
    w('pub const EXIT_DISTANCE: f32 = %s;' % f(ex_go[1]['_exitDistance']))
    w('pub const EXIT_WAIT: f32 = %s;' % f(ex_go[1]['onCompleteWaitTime']))
    w('/// LevelCoin ordenadas por x (PlatformingLevel.Start ordena LevelCoinsIDs por xPos).')
    w('pub const COINS: [(f32, f32); %d] = [' % len(coins))
    for c in coins:
        w('    (%s, %s),' % (f(round(c[0], 3)), f(round(c[1], 3))))
    w('];')
    w('pub const MOVERS: [Mover; %d] = [' % len(movers))
    for m in movers:
        w('    Mover { ox: %s, oy: %s, p0: (%s, %s), p1: (%s, %s), speed: %s, going_up: %s, delay: %s },' %
          (f(m[0]), f(m[1]), f(m[2]), f(m[3]), f(m[4]), f(m[5]), f(m[6]), 'true' if m[7] else 'false', f(m[8])))
    w('];')
    w('/// Transform de la PlatformingLevelPlatformSag hija de cada mover, relativo a su origen (BossCapture la graba).')
    w('pub const MOVER_PLAT: [(f32, f32); %d] = [' % len(mover_plat))
    for p in mover_plat:
        w('    (%s, %s),' % (f(round(p[0], 4)), f(round(p[1], 4))))
    w('];')
    w('/// TreePlatformingLevelMosquito (posicion de escena, YPositionUp, returnTime, reappearDelay, type, disparo arriba,')
    w('/// LevelPlatform hija relativa al mosquito).')
    w('pub const MOSQS: [Mosq; %d] = [' % len(mosqs))
    for m in mosqs:
        w('    // %s' % m[11])
        w('    Mosq { x: %s, y: %s, y_up: %s, return_time: %s, reappear: %s, kind: %d, shoots_up: %s, shoot_up_time: %s, speed: %s, plat: (%s, %s) },' %
          (f(round(m[0], 4)), f(round(m[1], 4)), f(m[2]), f(m[3]), f(m[4]), m[5], 'true' if m[6] else 'false', f(m[7]), f(m[8]),
           f(round(m[9], 4)), f(round(m[10], 4))))
    w('];')
    w('/// PlatformingLevelPitMoveTrigger: rectangulo (x0, y0, x1, y1) y LevelPit.ExtraOffset que pone.')
    w('pub const PIT_TRIGGERS: [PitTrigger; %d] = [' % len(pits))
    for p in pits:
        w('    PitTrigger { x0: %s, y0: %s, x1: %s, y1: %s, offset: %s }, // %s' % (f(round(p[0], 4)), f(round(p[1], 4)), f(round(p[2], 4)), f(round(p[3], 4)), f(p[4]), p[5]))
    w('];')
    acorn = [i for i, c in enumerate(cols) if c[11].endswith('Acorn_Machine')]
    w('/// Colliders (suelo, pared, techo) de ForestPlatformingLevelAcornMaker: Die() apaga todos sus Collider2D.')
    w('pub const ACORN_MAKER_COLS: [i16; %d] = [%s];' % (len(acorn), ', '.join(str(i) for i in acorn)))
    kinds = {GROUND: 'GROUND', WALL: 'WALL', CEIL: 'CEIL'}
    # LevelPlatform.AddChild: el jugador pasa a hijo del GameObject de la plataforma. Move() suma en localPosition y
    # Unity convierte mundo <-> local nivel por nivel (cada resta/suma redondea en f32): se guarda la cadena de
    # transforms locales, de la raiz a la plataforma.
    chain, col_chain = [], []
    for i in range(len(cols)):
        if i not in chain_go:
            col_chain.append((0, 0, 255))
            continue
        go, dyn_go = chain_go[i]
        lv = []
        dyn = 255
        tr = s.go_tr[go]
        while tr:
            v = s.objs[tr][1]
            if dyn_go is not None and v['m_GameObject']['fileID'] == dyn_go:
                dyn = len(lv)
            p, q, sc = v.get('m_LocalPosition', {}), v.get('m_LocalRotation', {}), v.get('m_LocalScale', {})
            r = math.degrees(2 * math.atan2(float(q.get('z', 0)), float(q.get('w', 1))))
            lv.append((p.get('x', 0), p.get('y', 0), r, sc.get('x', 1), sc.get('y', 1)))
            tr = v.get('m_Father', {}).get('fileID')
        if dyn != 255:
            dyn = len(lv) - 1 - dyn
        col_chain.append((len(chain), len(lv), dyn))
        chain.extend(reversed(lv))
    w('/// Transforms locales (raiz -> LevelPlatform) de cada plataforma; COL_CHAIN = (inicio, niveles, nivel movil o 255).')
    w('/// El nivel movil es el GameObject del PlatformingLevelMovingPlatform: su posicion sale del mover en cada cuadro.')
    w('pub const CHAIN: [Tr; %d] = [' % len(chain))
    for x, y, r, sx, sy in chain:
        w('    Tr { x: %s, y: %s, rot: %s, sx: %s, sy: %s },' % (f(x), f(y), f(r), f(sx), f(sy)))
    w('];')
    w('pub const COL_CHAIN: [(u16, u8, u8); %d] = [%s];' % (len(col_chain), ', '.join('(%d, %d, %d)' % c for c in col_chain)))
    w('pub const COLLIDERS: [Col; %d] = [' % len(cols))
    for c in cols:
        k, plat, fall, cx, cy, hw, hh, r, sx, mi, sag, name = c
        w('    // %s' % name)
        w('    Col { kind: %s, platform: %s, fall_through: %s, cx: %s, cy: %s, hw: %s, hh: %s, rot: %s, sx: %s, mover: %d, sag: %s },' %
          (kinds[k], 'true' if plat else 'false', 'true' if fall else 'false',
           f(round(cx, 4)), f(round(cy, 4)), f(round(hw, 4)), f(round(hh, 4)), f(round(r, 4)), f(round(sx, 7)), mi, f(sag)))
    w('];')
    open(out, 'w').write('\n'.join(o) + '\n')
    print(len(cols), 'colliders,', len(movers), 'movers,', len(mosqs), 'mosquitos,', len(pits), 'pit triggers,', len(coins), 'coins')


if __name__ == '__main__':
    main(*sys.argv[1:4])
