"""Genera core/src/levels/harbour/enemies/data.rs: objetos de Perilous Piers puestos en la escena 3_1F.

Uso: python3 gen_harbour_enemies.py <escena.unity> <guidmap.json> <salida.rs>
Las propiedades de EnemyDatabase (data_enemies.asset) y de los prefabs van como constantes en cada enemies/*.rs; los
Animator (*_anim.rs) los genera gen_animator.py.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_forest_scene import f  # noqa: E402
from uscene import Scene  # noqa: E402

H = 'HarbourPlatformingLevel'


def r(v):
    return f(round(float(v), 4))


def pt(p):
    return '(%s, %s)' % (r(p[0]), r(p[1]))


def mm(v):
    return '(%s, %s)' % (f(v['min']), f(v['max']))


def rect(x, y, t):
    """RectUtils.NewFromCenter en mundo: (x0, y0, x1, y1)."""
    cx, cy, w, h = x + float(t['Position']['x']), y + float(t['Position']['y']), float(t['Size']['x']), float(t['Size']['y'])
    return '(%s, %s, %s, %s)' % (r(cx - w / 2), r(cy - h / 2), r(cx + w / 2), r(cy + h / 2))


def floats(v):
    return '&[%s]' % ', '.join(f(x) for x in str(v).split(','))


def main(scene, guidmap, out):
    s = Scene(scene, guidmap)

    def objs(name):
        found = [(s.go_world(go), v, go) for _, v, go in s.monos(H + name) if s.active(go)]
        return sorted(found, key=lambda t: t[0][0])

    def tr(ref):
        return s.world(ref['fileID'])[:2]

    o = ['// GENERADO por tools/gen_harbour_enemies.py desde %s. No editar a mano.' % os.path.basename(scene),
         'use super::types::*;', '']

    def table(doc, name, ty, rows):
        o.append('/// %s' % doc)
        o.append('pub const %s: [%s; %d] = [' % (name, ty, len(rows)))
        o.extend('    %s,' % x for x in rows)
        o.append('];')

    table('HarbourPlatformingLevelBarnacle: transform.position.', 'BARNACLES', '(f32, f32)',
          [pt(w) for w, _, _ in objs('Barnacle')])
    table('HarbourPlatformingLevelUrchin: transform.position y Type (0 = A, 1 = B).', 'URCHINS', '(f32, f32, u8)',
          ['(%s, %s, %d)' % (r(w[0]), r(w[1]), int(v['type'])) for w, v, _ in objs('Urchin')])
    table('HarbourPlatformingLevelCrab: transform.position.', 'CRABS', '(f32, f32)', [pt(w) for w, _, _ in objs('Crab')])
    rows = []
    for w, v, _ in objs('FishSpawner'):
        types = ', '.join("(%d, %s)" % (ord(t[0]) - 65, 'true' if t[1] == 'A' else 'false') for t in v['typeString'].split(','))
        sides = ', '.join('true' if t[0] == 'L' else 'false' for t in v['spawnSideString'].split(','))
        rows.append('FishSpawnerDef { start: %s, stop: %s, delays: %s, ys: %s, left: &[%s], types: &[%s] }' % (
            rect(w[0], w[1], v['startTrigger']), rect(w[0], w[1], v['stopTrigger']), floats(v['spawnDelayString']),
            floats(v['spawnPositionString']), sides, types))
        assert v['initalSpawnDelay'] == {'min': 0, 'max': 0}
    table('HarbourPlatformingLevelFishSpawner.', 'FISH_SPAWNERS', 'FishSpawnerDef', rows)
    (w, v, _), = objs('KrillSpawner')
    types = ', '.join('(%d, %d)' % (ord(t[0]) - 65, ord(t[1]) - 65) for t in v['typeString'].split(','))
    assert v['initalSpawnDelay'] == {'min': 0, 'max': 0}
    o.append('/// HarbourPlatformingLevelKrillSpawner.')
    o.append('pub const KRILL_SPAWNER: KrillSpawnerDef = KrillSpawnerDef { start: %s, stop: %s, delays: %s, xs: %s, types: &[%s] };' % (
        rect(w[0], w[1], v['startTrigger']), rect(w[0], w[1], v['stopTrigger']), floats(v['delayString']), floats(v['posString']), types))
    rows = []
    for w, v, _ in objs('StarfishSpawner'):
        assert float(v['loopSize']) == 70
        rows.append('StarSpawnerDef { x: %s, y: %s, initial: %s, delay: %s, speeds: %s, types: &[%s], rise: %s, range: %s }' % (
            r(w[0]), r(w[1]), mm(v['initialSpawnTime']), mm(v['spawnTime']), floats(v['speedXString']),
            ', '.join(str(ord(t) - 65) for t in v['typeString'].split(',')), mm(v['speedYRange']), f(v['xRange'])))
    table('HarbourPlatformingLevelStarfishSpawner (loopSize 70 en todos).', 'STAR_SPAWNERS', 'StarSpawnerDef', rows)
    table('HarbourPlatformingLevelBuoy: transform.position.', 'BUOYS', '(f32, f32)', [pt(w) for w, _, _ in objs('Buoy')])
    polys = []
    for w, _, go in objs('Iceberg'):
        pts = [c for c in s.comps(go) if c[1] == 'PolygonCollider2D'][0][2]['m_Points']['m_Paths'][0]
        polys.append('Iceberg { x: %s, y: %s, poly: &[%s] }' % (r(w[0]), r(w[1]), ', '.join(pt((p['x'], p['y'])) for p in pts)))
    table('HarbourPlatformingLevelIceberg: posicion y PolygonCollider2D (local).', 'ICEBERGS', 'Iceberg', polys)
    (w, v, go), = objs('Lobster')
    o.append('/// HarbourPlatformingLevelLobster: transform, onTrigger/offTrigger y leftBoundary/rightBoundary (x).')
    o.append('pub const LOBSTER: (f32, f32) = %s;' % pt(w))
    for k in ('onTrigger', 'offTrigger', 'leftBoundary', 'rightBoundary'):
        o.append('pub const LOBSTER_%s: f32 = %s;' % ({'onTrigger': 'ON_X', 'offTrigger': 'OFF_X', 'leftBoundary': 'LEFT_X', 'rightBoundary': 'RIGHT_X'}[k], r(tr(v[k])[0])))
    (w, v, _), = objs('Clam')
    pr = tr(v['_projectileRoot'])
    o.append('/// HarbourPlatformingLevelClam: transform, offTrigger (x) y ProjectileRoot relativo.')
    o.append('pub const CLAM: (f32, f32) = %s;' % pt(w))
    o.append('pub const CLAM_OFF_X: f32 = %s;' % r(tr(v['offTrigger'])[0]))
    o.append('pub const CLAM_ROOT: (f32, f32) = %s;' % pt((pr[0] - w[0], pr[1] - w[1])))
    (w, v, _), = objs('Octopus')
    pr = tr(v['projectileRoot'])
    o.append('/// HarbourPlatformingLevelOctopus: transform, endPosition (x) y projectileRoot relativo.')
    o.append('pub const OCTOPUS: (f32, f32) = %s;' % pt(w))
    o.append('pub const OCTOPUS_END_X: f32 = %s;' % r(tr(v['endPosition'])[0]))
    o.append('pub const OCTOPUS_ROOT: (f32, f32) = %s;' % pt((pr[0] - w[0], pr[1] - w[1])))
    open(out, 'w', newline='\n').write('\n'.join(o) + '\n')
    print(len(o), 'lineas')


if __name__ == '__main__':
    main(*sys.argv[1:4])
