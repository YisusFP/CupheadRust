"""Genera core/src/levels/tree/enemies/data.rs con los enemigos de scene_level_platforming_1_2F (Treetop Trouble):
posiciones, campos serializados de cada script y colliders: TreePlatformingLevelWoodpecker y
TreePlatformingLevelBeetleSpawner con sus TreePlatformingLevelBeetle hijos (GetComponentsInChildren: orden de m_Children),
TreePlatformingLevelLogHandler y los prefabs de sus troncos (Assets/GameObject).

Uso: python3 gen_tree_enemies.py <escena.unity> <guidmap.json> <salida.rs>
Fuentes: TreePlatformingLevelWoodpecker (setEndPos), PlatformingLevelShootingEnemy (_triggerType 1 = TriggerVolumes,
_triggerVolumes, _initialShotDelay) y su BoxCollider2D (858.01 x 90, offset 23.66, -74, en el transform girado y escalado).
"""
import math
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from uscene import Scene  # noqa: E402


def f(v):
    s = repr(float(v))
    return s if ('.' in s or 'e' in s) else s + '.0'


def main(scene, guidmap, out):
    s = Scene(scene, guidmap)
    o = ['// GENERADO por tools/gen_tree_enemies.py desde %s. No editar a mano.' % os.path.basename(scene),
         'use super::types::*;', '']
    wps = sorted((m for m in s.monos('TreePlatformingLevelWoodpecker') if s.active(m[2])), key=lambda m: s.path(m[2]))
    o.append('/// TreePlatformingLevelWoodpecker: transform (posicion, giro z, escala), setEndPos, volumen de disparo')
    o.append('/// (TriggerVolumeProperties en espacio relativo) y BoxCollider2D.')
    o.append('pub const WOODPECKERS: [WoodpeckerDef; %d] = [' % len(wps))
    for _, v, go in wps:
        x, y, sx, sy, r = s.go_world(go)
        ex, ey, *_ = s.world(v['setEndPos']['fileID'])
        assert int(v['_triggerType']) == 1 and len(v['_triggerVolumes']) == 1
        tv = v['_triggerVolumes'][0]
        assert int(tv['shape']) == 0 and int(tv['space']) == 0
        isd = v['_initialShotDelay']
        box = [c[2] for c in s.comps(go) if c[1] == 'BoxCollider2D'][0]
        name = s.path(go).rsplit('/', 1)[-1]
        o.append('    WoodpeckerDef {')
        o.append('        name: "%s",' % name)
        o.append('        x: %s, y: %s, rot: %s, sx: %s, sy: %s,' % (f(x), f(y), f(round(r, 5)), f(sx), f(sy)))
        o.append('        end: (%s, %s),' % (f(round(ex, 4)), f(round(ey, 4))))
        o.append('        vol: (%s, %s, %s, %s),' % (f(tv['position']['x']), f(tv['position']['y']), f(tv['boxSize']['x']), f(tv['boxSize']['y'])))
        o.append('        initial: (%s, %s),' % (f(isd['min']), f(isd['max'])))
        o.append('        size: (%s, %s), off: (%s, %s),' % (f(box['m_Size']['x']), f(box['m_Size']['y']), f(box['m_Offset']['x']), f(box['m_Offset']['y'])))
        o.append('    },')
    o.append('];')

    # BeetleSpawner con hijos (el BeetleHandler (1) no tiene escarabajos)
    sps = []
    for _, v, go in s.monos('TreePlatformingLevelBeetleSpawner'):
        tr = s.objs[s.go_tr[go]][1]
        kids = [s.objs[c['fileID']][1]['m_GameObject']['fileID'] for c in tr.get('m_Children', [])]
        bees = [k for k in kids if any(m[2] == k for m in s.monos('TreePlatformingLevelBeetle'))]
        if bees and s.active(go):
            sps.append((go, v, bees))
    assert len(sps) == 1
    go, v, bees = sps[0]
    x, y, *_ = s.go_world(go)
    st, sp = v['startTrigger'], v['stopTrigger']
    o.append('/// TreePlatformingLevelBeetleSpawner (PlatformingLevelEnemySpawner): posicion, startTrigger / stopTrigger')
    o.append('/// (centro relativo y tamano), initalSpawnDelay y spawnDelay.')
    o.append('pub const BEETLE_SPAWNER: BeetleSpawnerDef = BeetleSpawnerDef {')
    o.append('    x: %s, y: %s,' % (f(x), f(y)))
    o.append('    start: (%s, %s, %s, %s),' % (f(st['Position']['x']), f(st['Position']['y']), f(st['Size']['x']), f(st['Size']['y'])))
    o.append('    stop: (%s, %s, %s, %s),' % (f(sp['Position']['x']), f(sp['Position']['y']), f(sp['Size']['x']), f(sp['Size']['y'])))
    o.append('    initial: (%s, %s),' % (f(v['initalSpawnDelay']['min']), f(v['initalSpawnDelay']['max'])))
    o.append('    delay: (%s, %s),' % (f(v['spawnDelay']['min']), f(v['spawnDelay']['max'])))
    o.append('};')
    paths = []
    o.append('/// TreePlatformingLevelBeetle hijos del spawner, en orden de GetComponentsInChildren: transform, path (puntos')
    o.append('/// relativos), loopRepeatDelay, startPosition y CircleCollider2D.')
    o.append('pub const BEETLES: [BeetleDef; %d] = [' % len(bees))
    for go in bees:
        v = [m[1] for m in s.monos('TreePlatformingLevelBeetle') if m[2] == go][0]
        assert int(v['_startCondition']) == 3 and int(v['_easeType']) == 21 and int(v['_direction']) == 1
        bx, by, *_ = s.go_world(go)
        pts = [(p['x'], p['y']) for p in v['path']['_points']]
        if pts not in paths:
            paths.append(pts)
        cc = [c[2] for c in s.comps(go) if c[1] == 'CircleCollider2D'][0]
        o.append('    BeetleDef { name: "%s", x: %s, y: %s, path: %d, delay: %s, start: %s, r: %s, off: (%s, %s) },' % (
            s.path(go).rsplit('/', 1)[-1], f(bx), f(by), paths.index(pts), f(v['loopRepeatDelay']), f(v['startPosition']),
            f(cc['m_Radius']), f(cc['m_Offset']['x']), f(cc['m_Offset']['y'])))
    o.append('];')
    o.append('/// Paths (VectorPath._points) de los escarabajos.')
    o.append('pub const BEETLE_PATHS: [&[(f32, f32)]; %d] = [' % len(paths))
    for pts in paths:
        o.append('    &[%s],' % ', '.join('(%s, %s)' % (f(a), f(b)) for a, b in pts))
    o.append('];')
    hs, types = logs(s, scene, o)
    lbs = ladybugs(s, o)
    butterflies(s, o)
    open(out, 'w').write('\n'.join(o) + '\n')
    print(len(wps), 'woodpeckers,', len(bees), 'beetles,', len(paths), 'paths,', hs, 'log handlers,', types, 'log types,', lbs, 'ladybug spawners')


def butterflies(s, o):
    """TreePlatformingLevelButterflySpawner activo: x de startButterflies e y de endButterflies."""
    sps = [(v, go) for _, v, go in s.monos('TreePlatformingLevelButterflySpawner') if s.active(go)]
    assert len(sps) == 1
    v, go = sps[0]
    sx = s.world(v['startButterflies']['fileID'])[0]
    ey = s.world(v['endButterflies']['fileID'])[1]
    o.append('/// TreePlatformingLevelButterflySpawner (%s): startButterflies.x y endButterflies.y.' % s.path(go))
    o.append('pub const BUTTERFLY_SPAWNER: ButterflySpawnerDef = ButterflySpawnerDef { start_x: %s, end_y: %s };' % (f(sx), f(ey)))


LB_TYPES = {'GF': 0, 'GS': 1, 'BF': 2, 'BS': 3, 'P': 4}


def ladybugs(s, o):
    """TreePlatformingLevelLadybugSpawner (PlatformingLevelEnemySpawner): posicion, rectangulos, demoras y las cadenas
    typeString (TreePlatformingLevelLadyBug.Type: GF 0, GS 1, BF 2, BS 3, P 4) y sideString (true = 'L')."""
    sps = sorted((m for m in s.monos('TreePlatformingLevelLadybugSpawner') if s.active(m[2])), key=lambda m: s.path(m[2]))
    o.append('/// TreePlatformingLevelLadybugSpawner: posicion, startTrigger / stopTrigger (centro relativo y tamano),')
    o.append('/// initalSpawnDelay, spawnDelay, typeString (Type) y sideString (true = L).')
    o.append('pub const LADYBUG_SPAWNERS: [LadybugSpawnerDef; %d] = [' % len(sps))
    for _, v, go in sps:
        x, y, *_ = s.go_world(go)
        st, sp = v['startTrigger'], v['stopTrigger']
        assert int(v['destroyEnemyAfterLeavingScreen']) == 1
        types = [LB_TYPES[t] for t in str(v['typeString']).split(',')]
        sides = ['true' if t[0] == 'L' else 'false' for t in str(v['sideString']).split(',')]
        o.append('    LadybugSpawnerDef {')
        o.append('        x: %s, y: %s,' % (f(x), f(y)))
        o.append('        start: (%s, %s, %s, %s),' % (f(st['Position']['x']), f(st['Position']['y']), f(st['Size']['x']), f(st['Size']['y'])))
        o.append('        stop: (%s, %s, %s, %s),' % (f(sp['Position']['x']), f(sp['Position']['y']), f(sp['Size']['x']), f(sp['Size']['y'])))
        o.append('        initial: (%s, %s), delay: (%s, %s),' % (f(v['initalSpawnDelay']['min']), f(v['initalSpawnDelay']['max']), f(v['spawnDelay']['min']), f(v['spawnDelay']['max'])))
        o.append('        types: &[%s], sides: &[%s],' % (', '.join(map(str, types)), ', '.join(sides)))
        o.append('    },')
    o.append('];')
    return len(sps)


def all_monos(s):
    """MonoBehaviours de la escena con un campo bounds {left, right, top, bottom} (el Level)."""
    out = []
    for k, (cls, v) in s.objs.items():
        if cls == 'MonoBehaviour' and isinstance(v, dict) and isinstance(v.get('bounds'), dict) and 'top' in v['bounds']:
            out.append((k, v, v.get('m_GameObject', {}).get('fileID')))
    return out


def prefab(path):
    """{fileID: (clase, cuerpo yaml crudo)} de un .prefab."""
    t = open(path, encoding='utf-8', errors='ignore').read()
    d = re.split(r'\n--- !u!(\d+) &(\d+)', t)
    return {d[i + 1]: (d[i], d[i + 2]) for i in range(1, len(d), 3)}


def logs(s, scene, o):
    """TreePlatformingLevelLogHandler (logOrder: int[] en hex en la escena) y los prefabs Logstacker_A..F de logPrefabs
    (GameObject/<guid>.prefab): BoxCollider2D de la raiz, canShoot, shootDelay, pinkString y ROOT del proyectil."""
    assets = scene.split('/_CUPHEAD/')[0]
    lines = open(scene, encoding='utf-8', errors='ignore').read().split('\n')
    orders = {}
    for i, l in enumerate(lines):
        if l.strip().startswith('logOrder:'):
            j = i
            while 'm_GameObject' not in lines[j]:
                j -= 1
            go = int(re.search(r'fileID: (-?\d+)', lines[j])[1])
            h = l.split(':', 1)[1].strip()
            orders[go] = [int.from_bytes(bytes.fromhex(h[k:k + 8]), 'little') for k in range(0, len(h), 8)]
    tops = sorted({float(m[1]['bounds']['top']) for m in all_monos(s)})
    assert len(tops) == 1, tops
    o.append('/// Level.Ceiling (bounds.top de la escena): los troncos se instancian 300 por encima.')
    o.append('pub const LEVEL_CEILING: f32 = %s;' % f(tops[0]))
    hs = sorted((m for m in s.monos('TreePlatformingLevelLogHandler') if s.active(m[2])), key=lambda m: s.path(m[2]))
    guids = None
    o.append('/// TreePlatformingLevelLogHandler: posicion, maxHP, facingRight y logOrder (indices de LOG_TYPES, de abajo arriba).')
    o.append('pub const LOG_HANDLERS: [LogHandlerDef; %d] = [' % len(hs))
    for _, v, go in hs:
        x, y, *_ = s.go_world(go)
        g = [p['guid'] for p in v['logPrefabs']]
        assert guids in (None, g)
        guids = g
        o.append('    LogHandlerDef { name: "%s", x: %s, y: %s, max_hp: %s, facing_right: %s, order: &[%s] },' % (
            s.path(go).rsplit('/', 1)[-1], f(x), f(y), f(v['maxHP']), 'true' if int(v['facingRight']) else 'false',
            ', '.join(str(k) for k in orders[go])))
    o.append('];')
    metas = {}
    gdir = os.path.join(assets, 'GameObject')
    for fn in os.listdir(gdir):
        if fn.endswith('.prefab.meta'):
            m = re.search(r'guid: (\w+)', open(os.path.join(gdir, fn)).read())
            metas[m[1]] = os.path.join(gdir, fn[:-5])
    o.append('/// Prefabs Logstacker_A..F: BoxCollider2D de la raiz (tamano, offset), canShoot, shootDelay, ROOT del proyectil')
    o.append('/// (local, sin reflejar) y pinkString (P = rosa).')
    o.append('pub const LOG_TYPES: [LogTypeDef; %d] = [' % len(guids))
    for g in guids:
        objs = prefab(metas[g])
        gos = {k: b for k, (c, b) in objs.items() if c == '1'}
        trs = {re.search(r'm_GameObject: \{fileID: (\d+)', b)[1]: (k, b) for k, (c, b) in objs.items() if c == '4'}
        mono = [b for c, b in objs.values() if c == '114' and 'shootDelay:' in b][0]
        rgo = re.search(r'm_GameObject: \{fileID: (\d+)', mono)[1]
        box = [b for c, b in objs.values() if c == '61' and re.search(r'm_GameObject: \{fileID: (\d+)', b)[1] == rgo][0]
        num = lambda b, key: [float(z) for z in re.search(key + r': \{x: ([-\d.e]+), y: ([-\d.e]+)', b).groups()]
        sz, off = num(box, 'm_Size'), num(box, 'm_Offset')
        root = re.search(r'\n  root: \{fileID: (\d+)', mono)[1]
        rp = (0.0, 0.0)
        if root != '0':
            tb = objs[root][1]
            rp = num(tb, 'm_LocalPosition')
        pink = re.search(r'pinkString: (.*)', mono)[1].strip().split(',')
        name = re.search(r'm_Name: (.*)', gos[rgo])[1].strip()
        o.append('    LogTypeDef { name: "%s", size: (%s, %s), off: (%s, %s), can_shoot: %s, shoot_delay: %s, root: (%s, %s), pink: &[%s] },' % (
            name, f(sz[0]), f(sz[1]), f(off[0]), f(off[1]), 'true' if int(re.search(r'canShoot: (\d)', mono)[1]) else 'false',
            f(re.search(r'shootDelay: ([-\d.e]+)', mono)[1]), f(rp[0]), f(rp[1]), ', '.join('true' if p[0] == 'P' else 'false' for p in pink)))
    o.append('];')
    return len(hs), len(guids)


if __name__ == '__main__':
    main(*sys.argv[1:4])
