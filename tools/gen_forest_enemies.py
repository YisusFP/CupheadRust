"""Genera core/src/levels/forest/enemies/data.rs (enemigos de Forest Follies) desde scene_level_platforming_1_1F.unity.

Uso: python3 gen_forest_enemies.py <escena.unity> <guidmap.json> <salida.rs>
<guidmap.json>: guid de cada script (.cs.meta de Assets/Scripts/Assembly-CSharp) -> nombre de la clase.

Fuentes (todo sale de la escena; las propiedades por EnemyID estan en data_enemies.asset y van a mano en
enemies/props.rs):
- ForestPlatformingLevelAcornMaker (+ SpawnRoot), ForestPlatformingLevelAcornSpawner.
- ForestPlatformingLevelBlobRunner / ForestPlatformingLevelFlowerGrunt (PlatformingLevelGroundMovementEnemy).
- PlatformingLevelGroundMovementEnemySpawner, PlatformingLevelFloatingSpawner, PlatformingLevelJumpTrigger.
- ForestPlatformingLevelChomper + ForestPlatformingLevelChomperSpawner.
- ForestPlatformingLevelLobber / ForestPlatformingLevelMushroom (PlatformingLevelShootingEnemy + ProjectileRoot).
- PlatformingLevelPathMovementEnemy (Spiker), TreePlatformingLevelButterflySpawner.
"""
import sys

sys.path.insert(0, __file__.rsplit('/', 1)[0])
from uscene import Scene  # noqa: E402


def f(v):
    s = repr(float(v))
    return s if ('.' in s or 'e' in s) else s + '.0'


def v2(d):
    return '(%s, %s)' % (f(d['x']), f(d['y']))


def mm(d):
    return '(%s, %s)' % (f(d['min']), f(d['max']))


def main(scene, guidmap, out):
    s = Scene(scene, guidmap)

    def pos(go):
        x, y = s.go_world(go)[:2]
        return (x, y)

    def ref_pos(ref):
        cls, v = s.objs[ref['fileID']]
        return s.world(ref['fileID'])[:2] if cls == 'Transform' else pos(ref['fileID'])

    def mono_of(go, name):
        for fid, cls, v in s.comps(go):
            if cls == 'MonoBehaviour' and s.script_name(v) == name:
                return v
        return None

    def name_key(go):
        return s.path(go)

    L = []
    w = L.append
    w('// GENERADO por tools/gen_forest_enemies.py desde scene_level_platforming_1_1F.unity. No editar a mano.')
    w('use super::types::*;')
    w('')

    (_, am, go), = s.monos('ForestPlatformingLevelAcornMaker')
    x, y = pos(go)
    sr = ref_pos(am['spawnRoot'])
    w('/// ForestPlatformingLevelAcornMaker (Acorn_Machine): posicion, SpawnRoot, triggerRange, _initialShotDelay.')
    w('pub const ACORN_MAKER: AcornMakerDef = AcornMakerDef { x: %s, y: %s, spawn: (%s, %s), range: %s, initial_delay: %s };'
      % (f(x), f(y), f(sr[0]), f(sr[1]), f(am['triggerRange']), mm(am['_initialShotDelay'])))

    (_, sp, go), = s.monos('ForestPlatformingLevelAcornSpawner')
    x, y = pos(go)
    ys = [float(t) for t in sp['yString'].split(',')]
    w('/// ForestPlatformingLevelAcornSpawner (Acorn_Spawner): triggers, retrasos, leftRightString y yString.')
    w('pub const ACORN_SPAWNER: SpawnerDef = SpawnerDef { x: %s, y: %s, start: (%s, %s, %s, %s), stop: (%s, %s, %s, %s), delay: %s, initial: %s };'
      % (f(x), f(y), f(sp['startTrigger']['Position']['x']), f(sp['startTrigger']['Position']['y']),
         f(sp['startTrigger']['Size']['x']), f(sp['startTrigger']['Size']['y']),
         f(sp['stopTrigger']['Position']['x']), f(sp['stopTrigger']['Position']['y']),
         f(sp['stopTrigger']['Size']['x']), f(sp['stopTrigger']['Size']['y']), mm(sp['spawnDelay']), mm(sp['initalSpawnDelay'])))
    w('pub const ACORN_LR: &[u8] = b"%s";' % sp['leftRightString'])
    w('pub const ACORN_Y: [f32; %d] = [%s];' % (len(ys), ', '.join(f(t) for t in ys)))

    ground = []
    for cls_name, kind in (('ForestPlatformingLevelBlobRunner', 'GK_BLOB'), ('ForestPlatformingLevelFlowerGrunt', 'GK_GRUNT')):
        for _, v, go in sorted(s.monos(cls_name), key=lambda t: name_key(t[2])):
            if s.active(go):
                x, y = pos(go)
                ground.append((kind, x, y, int(v['_direction']), name_key(go)))
    w('/// Enemigos de tierra puestos en la escena (BlobRunner / FlowerGrunt): tipo, posicion, _direction.')
    w('pub const GROUND: [GroundDef; %d] = [' % len(ground))
    for kind, x, y, d, n in ground:
        w('    GroundDef { kind: %s, x: %s, y: %s, dir: %d }, // %s' % (kind, f(x), f(y), d, n))
    w('];')

    gsp = sorted(s.monos('PlatformingLevelGroundMovementEnemySpawner'), key=lambda t: name_key(t[2]))
    w('/// PlatformingLevelGroundMovementEnemySpawner (FlowerGrunt_Spawner): triggers, retrasos y patternString.')
    w('pub const GRUNT_SPAWNERS: [GruntSpawnerDef; %d] = [' % len(gsp))
    for _, v, go in gsp:
        x, y = pos(go)
        st, sp2 = v['startTrigger'], v['stopTrigger']
        w('    GruntSpawnerDef { sp: SpawnerDef { x: %s, y: %s, start: (%s, %s, %s, %s), stop: (%s, %s, %s, %s), delay: %s, initial: %s }, random_side: %s, pattern: b"%s" }, // %s'
          % (f(x), f(y), f(st['Position']['x']), f(st['Position']['y']), f(st['Size']['x']), f(st['Size']['y']),
             f(sp2['Position']['x']), f(sp2['Position']['y']), f(sp2['Size']['x']), f(sp2['Size']['y']),
             mm(v['spawnDelay']), mm(v['initalSpawnDelay']), 'true' if int(v['chooseSideRandomly']) else 'false',
             v['patternString'], name_key(go)))
    w('];')

    fl = sorted(s.monos('PlatformingLevelFloatingSpawner'), key=lambda t: name_key(t[2]))
    w('/// PlatformingLevelFloatingSpawner (FloatingFlowerGrunt_Spawner): posicion, xRange, initialSpawnTime, spawnTime.')
    w('pub const FLOAT_SPAWNERS: [FloatSpawnerDef; %d] = [' % len(fl))
    for _, v, go in fl:
        x, y = pos(go)
        w('    FloatSpawnerDef { x: %s, y: %s, x_range: %s, initial: %s, every: %s }, // %s'
          % (f(x), f(y), f(v['xRange']), mm(v['initialSpawnTime']), mm(v['spawnTime']), name_key(go)))
    w('];')

    jt = []
    for _, v, go in s.monos('PlatformingLevelJumpTrigger'):
        if not s.active(go):
            continue
        for fid, cls, c in s.comps(go):
            if cls == 'BoxCollider2D':
                x, y = pos(go)
                jt.append((x + float(c['m_Offset']['x']), y + float(c['m_Offset']['y']),
                           float(c['m_Size']['x']) / 2, float(c['m_Size']['y']) / 2, int(v['direction']), name_key(go)))
    jt.sort(key=lambda t: t[0])
    w('/// PlatformingLevelJumpTrigger: caja (centro, medio tamano) y direction.')
    w('pub const JUMP_TRIGGERS: [JumpTriggerDef; %d] = [' % len(jt))
    for x, y, hw, hh, d, n in jt:
        w('    JumpTriggerDef { x: %s, y: %s, hw: %s, hh: %s, dir: %d }, // %s' % (f(x), f(y), f(hw), f(hh), d, n))
    w('];')

    ch = {}
    for fid, v, go in s.monos('ForestPlatformingLevelChomper'):
        ch[fid] = (go, v)
    order = sorted(ch, key=lambda k: name_key(ch[k][0]))
    w('/// ForestPlatformingLevelChomper: posicion, speed, gravityUp, gravityDown, initialDelay, mainDelay, _startDelay.')
    w('pub const CHOMPERS: [ChomperDef; %d] = [' % len(order))
    for k in order:
        go, v = ch[k]
        x, y = pos(go)
        w('    ChomperDef { x: %s, y: %s, speed: %s, g_up: %s, g_down: %s, initial: %s, main: %s, start_delay: %s }, // %s'
          % (f(x), f(y), f(v['speed']), f(v['gravityUp']), f(v['gravityDown']), mm(v['initialDelay']), mm(v['mainDelay']),
             f(v['_startDelay']), name_key(go)))
    w('];')
    cs = sorted(s.monos('ForestPlatformingLevelChomperSpawner'), key=lambda t: name_key(t[2]))
    w('/// ForestPlatformingLevelChomperSpawner: startTrigger (centro relativo, tamano, xVariation) y chompers (bits de CHOMPERS).')
    w('pub const CHOMPER_SPAWNERS: [ChomperSpawnerDef; %d] = [' % len(cs))
    for _, v, go in cs:
        x, y = pos(go)
        st = v['startTrigger']
        mask = 0
        for r in v['chompers']:
            mask |= 1 << order.index(r['fileID'])
        w('    ChomperSpawnerDef { x: %s, y: %s, rect: (%s, %s, %s, %s), x_var: %s, mask: 0b%s }, // %s'
          % (f(x), f(y), f(st['Position']['x']), f(st['Position']['y']), f(st['Size']['x']), f(st['Size']['y']),
             f(st.get('xVariation', 0)), bin(mask)[2:], name_key(go)))
    w('];')

    for cname, const, kind in (('ForestPlatformingLevelLobber', 'LOBBERS', 'lobber'),
                               ('ForestPlatformingLevelMushroom', 'MUSHROOMS', 'mushroom')):
        ms = sorted(s.monos(cname), key=lambda t: name_key(t[2]))
        w('/// %s (PlatformingLevelShootingEnemy): posicion, ProjectileRoot local, _initialShotDelay,' % cname)
        w('/// _ArcExtraSpeedUnderPlayerMultiplier, onScreenTriggerPadding.')
        w('pub const %s: [ShooterDef; %d] = [' % (const, len(ms)))
        for _, v, go in ms:
            x, y = pos(go)
            pr = ref_pos(v['_projectileRoot'])
            w('    ShooterDef { x: %s, y: %s, root: (%s, %s), initial: %s, arc_extra: %s, pad: %s }, // %s'
              % (f(x), f(y), f(round(pr[0] - x, 4)), f(round(pr[1] - y, 4)), mm(v['_initialShotDelay']), f(v['_ArcExtraSpeedUnderPlayerMultiplier']),
                 f(v['onScreenTriggerPadding']), name_key(go)))
        w('];')

    sk = sorted(s.monos('PlatformingLevelPathMovementEnemy'), key=lambda t: name_key(t[2]))
    w('/// PlatformingLevelPathMovementEnemy (Spiker): posicion, path de dos puntos, startPosition.')
    w('pub const SPIKERS: [SpikerDef; %d] = [' % len(sk))
    for _, v, go in sk:
        x, y = pos(go)
        p = v['path']['_points']
        assert len(p) == 2 and int(v['_easeType']) == 14 and int(v['_direction']) == 1
        w('    SpikerDef { x: %s, y: %s, p0: %s, p1: %s, start: %s }, // %s'
          % (f(x), f(y), v2(p[0]), v2(p[1]), f(v['startPosition']), name_key(go)))
    w('];')

    (_, bs, go), = s.monos('TreePlatformingLevelButterflySpawner')
    st = ref_pos(bs['startButterflies'])
    en = ref_pos(bs['endButterflies'])
    x, y = pos(go)
    w('/// TreePlatformingLevelButterflySpawner: posicion, startButterflies.x y endButterflies.y.')
    w('pub const BUTTERFLY_SPAWNER: (f32, f32, f32, f32) = (%s, %s, %s, %s);' % (f(x), f(y), f(st[0]), f(en[1])))
    open(out, 'w').write('\n'.join(L) + '\n')


if __name__ == '__main__':
    main(*sys.argv[1:4])
