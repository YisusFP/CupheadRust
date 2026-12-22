"""Genera core/src/levels/mountain/scene_gen.rs y core/src/levels/mountain/enemies/data.rs de Rugged Ridge
(Platforming_Level_3_2 = scene_level_platforming_3_2F.unity).

Uso: python3 gen_mountain_scene.py <escena.unity> <guidmap.json> <scene_gen.rs> <data.rs>

Reutiliza las cajas de gen_forest_scene.py (PlatformingLevelEditorPlatform -> suelo/pared/techo) y agrega lo propio:
- MountainLevelGiantPlatform (LevelPlatform con su BoxCollider2D): las rompe el ciclope.
- mg_floating_platform: dos cajas en el mismo GameObject (la suya y la que agrega PlatformingLevelEditorPlatform).
- Movers extra detras de los de pingpong_cr: Scale_Left/Right de cada balanza y ScrollingPieces (elevador).
- ElevatorDoorPlatform (8) (invisibleWall) y la Platform de cada Mountain Wall: arrancan apagadas.
"""
import math
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_forest_scene import CEIL, GROUND, WALL, f, obb  # noqa: E402
from uscene import Scene  # noqa: E402

KINDS = {GROUND: 'GROUND', WALL: 'WALL', CEIL: 'CEIL'}


def b(v):
    return 'true' if v else 'false'


def r4(v):
    return f(round(float(v), 4))


def pair(v):
    return '(%s, %s)' % (f(v['min']), f(v['max']))


def ancestors(s, go):
    out, tr = [], s.go_tr[go]
    while tr:
        v = s.objs[tr][1]
        out.append(v['m_GameObject']['fileID'])
        tr = v.get('m_Father', {}).get('fileID')
    return out


def box_of(s, go):
    return [c[2] for c in s.comps(go) if c[1] == 'BoxCollider2D'][0]


def by_x(s, name):
    ms = [m for m in s.monos(name) if s.active(m[2])]
    return sorted(ms, key=lambda m: s.go_world(m[2])[0])


def main(scene, guidmap, out_scene, out_data):
    s = Scene(scene, guidmap)
    lv = s.monos('PlatformingLevel')[0][1]
    ev = s.monos('MountainPlatformingLevelElevatorHandler')[0][1]
    door = ev['invisibleWall']['fileID']
    scroll = ev['scrollingObject']['fileID']

    # movers: (GameObject, ox, oy, p0, p1, speed, going_up, delay)
    movers = []
    plats = sorted((m for m in s.monos('PlatformingLevelMovingPlatform') if s.active(m[2])), key=lambda m: s.go_world(m[2])[0])
    for _, v, go in plats:
        pts = v['path']['_points']
        if all(float(p['x']) == 0 and float(p['y']) == 0 for p in pts):
            continue  # Castle: path nulo, la plataforma no se mueve
        x, y, *_ = s.go_world(go)
        movers.append((go, x, y, (pts[0]['x'], pts[0]['y']), (pts[-1]['x'], pts[-1]['y']), float(v['speed']),
                       bool(int(v['goingUp'])), float(v['loopRepeatDelay'])))
    n_ping = len(movers)
    scales = by_x(s, 'MountainPlatformingLevelScale')
    parts = []
    for _, v, _ in scales:
        a = float(v['scaleChangeAmount'])
        for side in ('ScaleLeft', 'ScaleRight'):
            go = s.objs[v[side]['fileID']][1]['m_GameObject']['fileID']
            x, y, *_ = s.go_world(go)
            parts.append((go, x, y))
            movers.append((go, x, y, (0, -a), (0, a), float(v['scaleSpeed']), False, 0.0))
    ex, ey, *_ = s.go_world(scroll)
    px, py, *_ = s.world(ev['pointA']['fileID'])
    movers.append((scroll, ex, ey, (0, 0), (px - ex, py - ey), float(ev['speed']), False, 0.0))
    mover_i = {m[0]: i for i, m in enumerate(movers)}

    cols = []  # (kind, platform, fall, cx, cy, hw, hh, rot, sx, mover, name)
    chain_go = {}

    def add(kind, plat, fall, o, go):
        cx, cy, hw, hh, r, sx = o
        mi = next((mover_i[a] for a in ancestors(s, go) if a in mover_i), -1)
        if mi >= 0:
            cx, cy = cx - movers[mi][1], cy - movers[mi][2]
        if plat:
            chain_go[len(cols)] = (go, movers[mi][0] if mi >= 0 else None)
        cols.append((kind, plat, fall, cx, cy, hw, hh, r, sx, mi, s.path(go)))

    for _, v, go in s.monos('PlatformingLevelEditorPlatform'):
        if not s.active(go) and go != door:
            continue
        size, off = v['_size'], v['_offset']
        if int(v['_type']) == 0:
            add(GROUND, True, bool(int(v['_canFallThrough'])), obb(s, go, size, off), go)
            for c in s.comps(go):
                if c[1] == 'BoxCollider2D':  # misma capa Bounds_Ground (LevelPlatform.Awake)
                    add(GROUND, True, bool(int(v['_canFallThrough'])), obb(s, go, c[2]['m_Size'], c[2]['m_Offset']), go)
            continue
        sx, sy = float(size['x']), float(size['y'])
        ox, oy = float(off['x']), float(off['y'])
        add(GROUND, False, False, obb(s, go, {'x': sx, 'y': 20}, {'x': ox, 'y': oy + sy / 2 - 10}), go)
        add(WALL, False, False, obb(s, go, {'x': sx, 'y': sy - 40}, {'x': ox, 'y': oy}), go)
        add(CEIL, False, False, obb(s, go, {'x': sx, 'y': 20}, {'x': ox, 'y': oy - (sy / 2 - 10)}), go)
    first_giant = len(cols)
    for _, v, go in by_x(s, 'MountainLevelGiantPlatform'):
        bx = box_of(s, go)
        add(GROUND, True, bool(int(v['canFallThrough'])), obb(s, go, bx['m_Size'], bx['m_Offset']), go)
    n_giant = len(cols) - first_giant

    coins = sorted((s.go_world(go)[0], s.go_world(go)[1]) for _, _, go in s.monos('LevelCoin'))
    cam, bd = lv['camera'], lv['bounds']
    pit = s.monos('LevelPit')[0][1]
    ex_m = s.monos('PlatformingLevelExit')[0]
    o = []
    w = o.append
    w('// GENERADO por tools/gen_mountain_scene.py desde %s. No editar a mano.' % os.path.basename(scene))
    w('use super::geom::{CEIL, Col, GROUND, Mosq, Mover, PitTrigger, Tr, WALL};')
    w('')
    sp = lv['spawns']['playerOneSingle']
    w('pub const SPAWN_P1: (f32, f32) = (%s, %s); // spawns.playerOneSingle' % (f(sp['x']), f(sp['y'])))
    w('/// Level.bounds (left, right, bottom); solo bottom esta habilitado.')
    w('pub const LEVEL_LEFT: f32 = %s;' % f(-int(bd['left'])))
    w('pub const LEVEL_RIGHT: f32 = %s;' % f(int(bd['right'])))
    w('pub const LEVEL_BOTTOM: f32 = %s;' % f(-int(bd['bottom'])))
    w('pub const LEVEL_BOTTOM_ENABLED: bool = %s;' % b(int(bd['bottomEnabled'])))
    w('pub const CAMERA_ZOOM: f32 = %s;' % f(cam['zoom']))
    w('pub const CAMERA_MOVE_X: bool = %s;' % b(int(cam['moveX'])))
    w('pub const CAMERA_MOVE_Y: bool = %s;' % b(int(cam['moveY'])))
    assert not int(cam['stabilizeY']) and not int(cam['pathMovesOnlyForward'])
    pts = cam['path']['_points']
    w('pub const CAMERA_PATH: [(f32, f32); %d] = [' % len(pts))
    for p in pts:
        w('    (%s, %s),' % (f(p['x']), f(p['y'])))
    w('];')
    w('/// LevelPit.extraOffset / forceMultiplier.')
    w('pub const PIT_EXTRA_OFFSET: f32 = %s;' % f(pit['extraOffset']))
    w('pub const PIT_FORCE_MULT: f32 = %s;' % f(pit['forceMultiplier']))
    e = s.go_world(ex_m[2])
    w('/// PlatformingLevelExit (posicion, _exitDistance, onCompleteWaitTime).')
    w('pub const EXIT_X: f32 = %s;' % f(e[0]))
    w('pub const EXIT_DISTANCE: f32 = %s;' % f(ex_m[1]['_exitDistance']))
    w('pub const EXIT_WAIT: f32 = %s;' % f(ex_m[1]['onCompleteWaitTime']))
    w('/// LevelCoin ordenadas por x (PlatformingLevel.Start ordena LevelCoinsIDs por xPos).')
    w('pub const COINS: [(f32, f32); %d] = [' % len(coins))
    for c in coins:
        w('    (%s, %s),' % (r4(c[0]), r4(c[1])))
    w('];')
    w('/// pingpong_cr (los primeros N_PINGPONG), luego Scale_Left/Scale_Right de cada balanza y al final ScrollingPieces.')
    w('/// En los dos ultimos grupos p0/p1 es el recorrido maximo (lo usa el indice por x), no un path de Unity.')
    w('pub const N_PINGPONG: usize = %d;' % n_ping)
    w('pub const MV_SCALE: usize = %d;' % n_ping)
    w('pub const MV_ELEVATOR: usize = %d;' % (len(movers) - 1))
    w('pub const MOVERS: [Mover; %d] = [' % len(movers))
    for m in movers:
        w('    // %s' % s.path(m[0]))
        w('    Mover { ox: %s, oy: %s, p0: (%s, %s), p1: (%s, %s), speed: %s, going_up: %s, delay: %s },' %
          (r4(m[1]), r4(m[2]), r4(m[3][0]), r4(m[3][1]), r4(m[4][0]), r4(m[4][1]), f(m[5]), b(m[6]), f(m[7])))
    w('];')
    w('/// Sin mosquitos ni PlatformingLevelPitMoveTrigger (los pide el motor compartido).')
    w('pub const MOSQS: [Mosq; 0] = [];')
    w('pub const PIT_TRIGGERS: [PitTrigger; 0] = [];')
    w('/// MountainLevelGiantPlatform: COLLIDERS[FIRST_GIANT..FIRST_GIANT + N_GIANT], ordenadas por x.')
    w('pub const FIRST_GIANT: usize = %d;' % first_giant)
    w('pub const N_GIANT: usize = %d;' % n_giant)
    dc = [i for i, c in enumerate(cols) if 'ElevatorDoorPlatform' in c[10]]
    w('/// invisibleWall del elevador (suelo, pared, techo).')
    w('pub const DOOR_COLS: [i16; 3] = [%s];' % ', '.join(map(str, dc)))
    walls = by_x(s, 'MountainPlatformingLevelWall')
    w('/// Platform (1) de cada MountainPlatformingLevelWall (suelo, pared, techo).')
    w('pub const WALL_COLS: [[i16; 3]; %d] = [' % len(walls))
    for _, v, _ in walls:
        pg = s.path(s.objs[v['platform']['fileID']][1]['m_GameObject']['fileID'])
        w('    [%s],' % ', '.join(str(i) for i, c in enumerate(cols) if c[10] == pg))
    w('];')
    chain, col_chain, cache = [], [], {}
    for i in range(len(cols)):
        if i not in chain_go:
            col_chain.append((0, 0, 255))
            continue
        go, dyn_go = chain_go[i]
        if go in cache:
            col_chain.append(cache[go])
            continue
        lvl, dyn, tr = [], 255, s.go_tr[go]
        while tr:
            v = s.objs[tr][1]
            if dyn_go is not None and v['m_GameObject']['fileID'] == dyn_go:
                dyn = len(lvl)
            p, q, sc = v.get('m_LocalPosition', {}), v.get('m_LocalRotation', {}), v.get('m_LocalScale', {})
            r = math.degrees(2 * math.atan2(float(q.get('z', 0)), float(q.get('w', 1))))
            lvl.append((p.get('x', 0), p.get('y', 0), r, sc.get('x', 1), sc.get('y', 1)))
            tr = v.get('m_Father', {}).get('fileID')
        if dyn != 255:
            dyn = len(lvl) - 1 - dyn
        cache[go] = (len(chain), len(lvl), dyn)
        col_chain.append(cache[go])
        chain.extend(reversed(lvl))
    w('/// Transforms locales (raiz -> LevelPlatform); COL_CHAIN = (inicio, niveles, nivel movil o 255).')
    w('pub const CHAIN: [Tr; %d] = [' % len(chain))
    for x, y, r, sx, sy in chain:
        w('    Tr { x: %s, y: %s, rot: %s, sx: %s, sy: %s },' % (f(x), f(y), f(r), f(sx), f(sy)))
    w('];')
    w('pub const COL_CHAIN: [(u16, u8, u8); %d] = [%s];' % (len(col_chain), ', '.join('(%d, %d, %d)' % c for c in col_chain)))
    w('pub const COLLIDERS: [Col; %d] = [' % len(cols))
    for k, plat, fall, cx, cy, hw, hh, r, sx, mi, name in cols:
        w('    // %s' % name)
        w('    Col { kind: %s, platform: %s, fall_through: %s, cx: %s, cy: %s, hw: %s, hh: %s, rot: %s, sx: %s, mover: %d, sag: 0.0 },' %
          (KINDS[k], b(plat), b(fall), r4(cx), r4(cy), r4(hw), r4(max(hh, 0)), r4(r), f(round(sx, 7)), mi))
    w('];')
    open(out_scene, 'w').write('\n'.join(o) + '\n')
    data(s, scene, ev, scales, parts, walls, out_data)
    print(len(cols), 'colliders,', len(movers), 'movers,', n_giant, 'plataformas del ciclope,', len(coins), 'monedas')


def data(s, scene, ev, scales, parts, walls, out):
    o = []
    w = o.append

    def wx(ref):
        return s.world(ref['fileID'])

    def tr(go):
        return s.go_world(go)

    w('// GENERADO por tools/gen_mountain_scene.py desde %s. No editar a mano.' % os.path.basename(scene))
    w('use super::types::*;')
    w('')
    w('/// MountainPlatformingLevelScale: scaleSpeed, scaleChangeAmount y y de cada BoxCollider2D (ScalePart).')
    w('pub const SCALES: [ScaleDef; %d] = [' % len(scales))
    for i, (_, v, _) in enumerate(scales):
        bx = [box_of(s, parts[2 * i + k][0]) for k in (0, 1)]
        assert bx[0]['m_Size'] == bx[1]['m_Size'] and bx[0]['m_Offset'] == bx[1]['m_Offset']
        w('    ScaleDef { speed: %s, change: %s, off: (%s, %s), half: (%s, %s) },' % (
            f(v['scaleSpeed']), f(v['scaleChangeAmount']), f(bx[0]['m_Offset']['x']), f(bx[0]['m_Offset']['y']),
            r4(bx[0]['m_Size']['x'] / 2), r4(bx[0]['m_Size']['y'] / 2)))
    w('];')
    tp, pa, so = wx(ev['triggerPoint']), wx(ev['pointA']), tr(ev['scrollingObject']['fileID'])
    w('/// MountainPlatformingLevelElevatorHandler: triggerPoint.x, ScrollingPieces, pointA, speed y time.')
    w('pub const ELEVATOR: ElevatorDef = ElevatorDef { trigger_x: %s, start: (%s, %s), point_a: (%s, %s), speed: %s, time: %s };' % (
        r4(tp[0]), r4(so[0]), r4(so[1]), r4(pa[0]), r4(pa[1]), f(ev['speed']), f(ev['time'])))
    ms = by_x(s, 'MountainPlatformingLevelMinerSpawner')
    w('/// MountainPlatformingLevelMinerSpawner: posicion, xRange, deathDelayTime y spawnTime.')
    w('pub const MINERS: [MinerSpawnerDef; %d] = [' % len(ms))
    for _, v, go in ms:
        x, y, *_ = tr(go)
        w('    MinerSpawnerDef { x: %s, y: %s, range: %s, death: %s, spawn: %s },' % (r4(x), r4(y), f(v['xRange']), pair(v['deathDelayTime']), pair(v['spawnTime'])))
    w('];')
    scroll = ev['scrollingObject']['fileID']
    ms = by_x(s, 'MountainPlatformingLevelSatyrSpawner')
    w('/// MountainPlatformingLevelSatyrSpawner: posicion (si `scroll`, viaja con ScrollingPieces), xRange, directionString')
    w('/// (R, L o P = hacia el jugador) y spawnDelayRange. spawnString solo cambia la capa de dibujo.')
    w('pub const SATYRS: [SatyrSpawnerDef; %d] = [' % len(ms))
    for _, v, go in ms:
        x, y, *_ = tr(go)
        w('    SatyrSpawnerDef { x: %s, y: %s, scroll: %s, range: %s, dirs: b"%s", delay: %s },' % (
            r4(x), r4(y), b(scroll in ancestors(s, go)), f(v['xRange']), str(v['directionString']).replace(',', ''), pair(v['spawnDelayRange'])))
    w('];')
    ms = by_x(s, 'MountainPlatformingLevelFlamer')
    w('/// MountainPlatformingLevelFlamer: posicion, loopSize, startDelayRange y _startDelay desde OnLevelStart (-1 =')
    w('/// StartCondition.Instant, en Start).')
    w('pub const FLAMERS: [FlamerDef; %d] = [' % len(ms))
    for _, v, go in ms:
        x, y, *_ = tr(go)
        cond = int(v['_startCondition'])
        assert cond in (0, 2) and (cond == 0 or float(v['_startDelay']) == 0)
        w('    FlamerDef { x: %s, y: %s, loop_size: %s, start: %s, delay: %s, col_on: %s }, // %s' % (
            r4(x), r4(y), f(v['loopSize']), pair(v['startDelayRange']), f(v['_startDelay'] if cond == 0 else -1),
            b([c[2] for c in s.comps(go) if c[1] == 'CircleCollider2D'][0]['m_Enabled']), s.path(go).split('/', 1)[1]))
    w('];')
    ms = by_x(s, 'MountainPlatformingLevelFan')
    blows = {v['parent']['fileID']: go for _, v, go in s.monos('MountainPlatformingLevelFanBlow')}
    w('/// MountainPlatformingLevelFan: posicion y caja del FanBlow (centro y medios tamanos).')
    w('pub const FANS: [FanDef; %d] = [' % len(ms))
    for fid, v, go in ms:
        assert s.go_world(go)[2] == 1
        x, y, *_ = tr(go)
        bx = box_of(s, blows[fid])
        c = obb(s, blows[fid], bx['m_Size'], bx['m_Offset'])
        w('    FanDef { x: %s, y: %s, blow: (%s, %s, %s, %s) },' % (r4(x), r4(y), r4(c[0]), r4(c[1]), r4(c[2]), r4(c[3])))
    w('];')
    w('/// MountainPlatformingLevelWall: transform, Head, startTrigger.x, groundPosY.y y ProjectileRoot.')
    w('pub const WALLS: [WallDef; %d] = [' % len(walls))
    for _, v, go in walls:
        x, y, *_ = tr(go)
        h, t, g, p = wx(v['head']), wx(v['startTrigger']), wx(v['groundPosY']), wx(v['projectileRoot'])
        w('    WallDef { x: %s, y: %s, scroll: %s, head: (%s, %s), trigger_x: %s, ground_y: %s, root: (%s, %s) },' % (
            r4(x), r4(y), b(scroll in ancestors(s, go)), r4(h[0]), r4(h[1]), r4(t[0]), r4(g[1]), r4(p[0]), r4(p[1])))
    w('];')
    v = s.monos('MountainPlatformingLevelDragonSpawner')[0]
    x, y, *_ = tr(v[2])
    w('/// MountainPlatformingLevelDragonSpawner: posicion, spawnPoints, spawnString y spawnDelay.')
    w('pub const DRAGON_SPAWNER: (f32, f32) = (%s, %s);' % (r4(x), r4(y)))
    pts = [wx(p) for p in v[1]['spawnPoints']]
    w('pub const DRAGON_POINTS: [(f32, f32); %d] = [%s];' % (len(pts), ', '.join('(%s, %s)' % (r4(p[0]), r4(p[1])) for p in pts)))
    ds = str(v[1]['spawnString']).split(',')
    w('pub const DRAGON_ORDER: [u8; %d] = [%s];' % (len(ds), ', '.join(ds)))
    w('pub const DRAGON_DELAY: f32 = %s;' % f(v[1]['spawnDelay']))
    v = s.monos('MountainPlatformingLevelMudmanSpawner')[0][1]
    pts = [wx(p) for p in v['spawnPoints']]
    w('/// MountainPlatformingLevelMudmanSpawner: spawnPoints, spawnDelayRange y las cadenas (0 = sin segundo punto).')
    w('pub const MUD_POINTS: [(f32, f32); %d] = [%s];' % (len(pts), ', '.join('(%s, %s)' % (r4(p[0]), r4(p[1])) for p in pts)))
    assert float(v['initialDelayRange']['max']) == 0
    w('pub const MUD_DELAY: (f32, f32) = %s;' % pair(v['spawnDelayRange']))
    sz = str(v['mudmanSizeString']).split(',')
    w('pub const MUD_SIZES: &[u8; %d] = b"%s";' % (len(sz), ''.join(sz)))
    for nm, key in (('MUD_BIG', 'mudmanBigSpawnString'), ('MUD_SMALL', 'mudmanSmallSpawnString')):
        ps = [[int(q) for q in t.split('-')] + [0] for t in str(v[key]).split(',')]
        w('pub const %s: [[u8; 2]; %d] = [%s];' % (nm, len(ps), ', '.join('[%d, %d]' % (p[0], p[1]) for p in ps)))
    _, v, go = s.monos('MountainPlatformingLevelCyclops')[0]
    x, y, *_ = tr(go)
    bx = box_of(s, go)
    w('/// MountainPlatformingLevelCyclops: transform, endPosition.x, autoScrollMultiplier y BoxCollider2D.')
    w('pub const CYCLOPS: CyclopsDef = CyclopsDef { x: %s, y: %s, end_x: %s, mult: %s, off: (%s, %s), half: (%s, %s) };' % (
        r4(x), r4(y), r4(wx(v['endPosition'])[0]), f(v['autoScrollMultiplier']), f(bx['m_Offset']['x']), f(bx['m_Offset']['y']),
        r4(bx['m_Size']['x'] / 2), r4(bx['m_Size']['y'] / 2)))
    open(out, 'w').write('\n'.join(o) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:5])
