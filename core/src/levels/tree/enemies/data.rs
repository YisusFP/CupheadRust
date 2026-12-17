// GENERADO por tools/gen_tree_enemies.py desde scene_level_platforming_1_2F.unity. No editar a mano.
use super::types::*;

/// TreePlatformingLevelWoodpecker: transform (posicion, giro z, escala), setEndPos, volumen de disparo
/// (TriggerVolumeProperties en espacio relativo) y BoxCollider2D.
pub const WOODPECKERS: [WoodpeckerDef; 4] = [
    WoodpeckerDef {
        name: "Woodpecker",
        x: 2112.9999700000003, y: 1234.99999, rot: 89.63819, sx: 0.94000036, sy: 0.94000036,
        end: (2208.968, 355.4761),
        vol: (5.300293, -719.32776, 2300.0, 2000.0),
        initial: (0.0, 0.0),
        size: (858.01, 90.0), off: (23.66, -74.0),
    },
    WoodpeckerDef {
        name: "Woodpecker (1)",
        x: 4411.0, y: 1595.0, rot: 80.81003, sx: 0.94000036, sy: 0.94000036,
        end: (4371.504, 703.4437),
        vol: (5.300293, -719.32776, 2200.0, 2000.0),
        initial: (0.0, 0.0),
        size: (858.01, 90.0), off: (23.66, -74.0),
    },
    WoodpeckerDef {
        name: "Woodpecker (2)",
        x: 6128.0, y: 1854.0, rot: 80.81003, sx: 0.94000036, sy: 0.94000036,
        end: (6088.504, 962.4437),
        vol: (5.2998047, -719.32776, 2000.0, 1800.0),
        initial: (0.0, 0.0),
        size: (858.01, 90.0), off: (23.66, -74.0),
    },
    WoodpeckerDef {
        name: "Woodpecker (3)",
        x: 8880.0, y: 2278.0, rot: 80.81003, sx: 0.94000036, sy: 0.94000036,
        end: (8840.504, 1386.4437),
        vol: (5.3007812, -719.32776, 1900.0, 2000.0),
        initial: (0.0, 0.0),
        size: (858.01, 90.0), off: (23.66, -74.0),
    },
];
/// TreePlatformingLevelBeetleSpawner (PlatformingLevelEnemySpawner): posicion, startTrigger / stopTrigger
/// (centro relativo y tamano), initalSpawnDelay y spawnDelay.
pub const BEETLE_SPAWNER: BeetleSpawnerDef = BeetleSpawnerDef {
    x: 10981.9997, y: 1618.7235,
    start: (-11350.0, -1100.0, 400.0, 2170.0),
    stop: (1554.86, 0.0, 100.0, 2170.0),
    initial: (0.0, 0.3),
    delay: (6.2, 6.4),
};
/// TreePlatformingLevelBeetle hijos del spawner, en orden de GetComponentsInChildren: transform, path (puntos
/// relativos), loopRepeatDelay, startPosition y CircleCollider2D.
pub const BEETLES: [BeetleDef; 12] = [
    BeetleDef { name: "Beetle", x: 11205.9997, y: 6452.7235, path: 0, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
    BeetleDef { name: "Beetle2", x: 11205.9997, y: 6352.7235, path: 1, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
    BeetleDef { name: "Beetle3", x: 11205.9997, y: 6252.7235, path: 2, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
    BeetleDef { name: "Beetle4", x: 11205.9997, y: 6152.7235, path: 2, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
    BeetleDef { name: "Beetle4 (1)", x: 11205.9997, y: 6152.7235, path: 2, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
    BeetleDef { name: "Beetle2 (1)", x: 11205.9997, y: 6352.7235, path: 1, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
    BeetleDef { name: "Beetle3 (1)", x: 11205.9997, y: 6252.7235, path: 2, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
    BeetleDef { name: "Beetle (1)", x: 11205.9997, y: 6452.7235, path: 0, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
    BeetleDef { name: "Beetle (2)", x: 11205.9997, y: 6452.7235, path: 0, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
    BeetleDef { name: "Beetle3 (2)", x: 11205.9997, y: 6252.7235, path: 2, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
    BeetleDef { name: "Beetle2 (2)", x: 11205.9997, y: 6352.7235, path: 1, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
    BeetleDef { name: "Beetle4 (2)", x: 11205.9997, y: 6152.7235, path: 2, delay: 0.0, start: 0.0, r: 55.86, off: (0.0, 0.0) },
];
/// Paths (VectorPath._points) de los escarabajos.
pub const BEETLE_PATHS: [&[(f32, f32)]; 3] = [
    &[(0.0, 0.0), (-870.0, -919.0), (0.0, -1542.0), (-809.0, -2090.0), (103.0, -2630.0), (-712.0, -3080.0), (74.0, -3523.0), (-799.0, -4049.0), (-479.0, -4240.0), (-1084.0, -4517.0), (-359.0, -4727.0), (-2048.0, -5505.0), (-1310.0, -5876.0), (-1211.0, -5953.0)],
    &[(0.0, 0.0), (-866.0, -919.0), (13.0, -1542.0), (-813.0, -2090.0), (95.0, -2559.0), (-754.0, -3054.0), (78.0, -3489.0), (-815.0, -3950.0), (-469.0, -4148.0), (-1128.0, -4402.0), (-434.0, -4633.0), (-2048.0, -5411.0), (-1310.0, -5876.0), (-1211.0, -5953.0)],
    &[(0.0, 0.0), (-858.0, -919.0), (-13.0, -1542.0), (-796.0, -2090.0), (100.0, -2391.0), (-700.0, -2849.0), (73.0, -3388.0), (-787.0, -3708.0), (-491.0, -3932.0), (-1083.0, -4218.0), (-425.0, -4403.0), (-2048.0, -5208.0), (-1310.0, -5876.0), (-1211.0, -5953.0)],
];
/// Level.Ceiling (bounds.top de la escena): los troncos se instancian 300 por encima.
pub const LEVEL_CEILING: f32 = 600.0;
/// TreePlatformingLevelLogHandler: posicion, maxHP, facingRight y logOrder (indices de LOG_TYPES, de abajo arriba).
pub const LOG_HANDLERS: [LogHandlerDef; 5] = [
    LogHandlerDef { name: "LogHandler", x: 10902.0, y: 2015.0, max_hp: 48.0, facing_right: false, order: &[2, 4, 1, 4] },
    LogHandlerDef { name: "LogHandler (1)", x: 10373.0, y: 2924.7235, max_hp: 60.0, facing_right: true, order: &[1, 4, 3, 0, 5] },
    LogHandlerDef { name: "LogHandler (2)", x: 11057.9997, y: 3291.9999000000003, max_hp: 36.0, facing_right: false, order: &[2, 3, 0] },
    LogHandlerDef { name: "LogHandler (3)", x: 11326.9997, y: 4375.7235, max_hp: 60.0, facing_right: false, order: &[1, 3, 2, 4, 0] },
    LogHandlerDef { name: "LogHandler (4)", x: 11164.9997, y: 5484.9999, max_hp: 48.0, facing_right: false, order: &[2, 3, 4, 1] },
];
/// Prefabs Logstacker_A..F: BoxCollider2D de la raiz (tamano, offset), canShoot, shootDelay, ROOT del proyectil
/// (local, sin reflejar) y pinkString (P = rosa).
pub const LOG_TYPES: [LogTypeDef; 6] = [
    LogTypeDef { name: "Logstacker_A", size: (142.9, 63.0), off: (0.0, -5.0), can_shoot: true, shoot_delay: 3.0, root: (-94.0, -21.0), pink: &[false, false, false, true] },
    LogTypeDef { name: "Logstacker_B", size: (148.23, 71.0), off: (0.0, 2.0), can_shoot: true, shoot_delay: 3.0, root: (-106.0, -26.0), pink: &[false, false, false, true] },
    LogTypeDef { name: "Logstacker_C", size: (142.42, 67.0), off: (0.0, 0.0), can_shoot: true, shoot_delay: 3.0, root: (-90.9, -9.4), pink: &[false, false, false, true] },
    LogTypeDef { name: "Logstacker_D", size: (140.1, 62.0), off: (0.0, 0.0), can_shoot: false, shoot_delay: 0.0, root: (0.0, 0.0), pink: &[false, false, false, true] },
    LogTypeDef { name: "Logstocker_E", size: (134.23, 61.17), off: (0.0, 0.0), can_shoot: false, shoot_delay: 0.0, root: (0.0, 0.0), pink: &[false, false, false, true] },
    LogTypeDef { name: "Logstacker_F", size: (133.04, 45.0), off: (0.0, -5.0), can_shoot: false, shoot_delay: 0.0, root: (0.0, 0.0), pink: &[false, false, false, true] },
];
/// TreePlatformingLevelLadybugSpawner: posicion, startTrigger / stopTrigger (centro relativo y tamano),
/// initalSpawnDelay, spawnDelay, typeString (Type) y sideString (true = L).
pub const LADYBUG_SPAWNERS: [LadybugSpawnerDef; 17] = [
    LadybugSpawnerDef {
        x: 771.0000000000002, y: 18.0,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (2900.0, 200.0, 100.0, 1300.0),
        initial: (0.2, 0.6), delay: (2.2, 2.8),
        types: &[3, 4, 2, 3, 4, 3, 3, 4, 2, 4, 3, 3], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 1126.5527000000002, y: 126.72350000000006,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (900.0, 100.0, 100.0, 1300.0),
        initial: (0.1, 0.5), delay: (9999.0, 9999.0),
        types: &[1, 0], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 6506.5527, y: 944.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (700.0, 100.0, 100.0, 1300.0),
        initial: (1.5, 1.5), delay: (9999.0, 9999.0),
        types: &[4], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 7067.5527, y: 944.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (1500.0, 100.0, 100.0, 1300.0),
        initial: (0.1, 0.3), delay: (8.0, 9.5),
        types: &[0, 1, 0], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 7412.5527, y: 944.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (600.0, 100.0, 100.0, 1300.0),
        initial: (0.0, 0.0), delay: (9999.0, 9999.0),
        types: &[2], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 7412.5527, y: 944.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (600.0, 100.0, 100.0, 1300.0),
        initial: (0.3, 0.3), delay: (9999.0, 9999.0),
        types: &[2], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 7412.5527, y: 944.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (600.0, 100.0, 100.0, 1300.0),
        initial: (0.6, 0.6), delay: (9999.0, 9999.0),
        types: &[2], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 7412.5527, y: 944.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (600.0, 100.0, 100.0, 1300.0),
        initial: (1.0, 1.0), delay: (9999.0, 9999.0),
        types: &[4], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 4843.5527, y: 540.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (700.0, 100.0, 100.0, 1300.0),
        initial: (0.1, 0.3), delay: (9999.0, 9999.0),
        types: &[4], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 9381.5527, y: 1145.7235,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (200.0, 100.0, 100.0, 1300.0),
        initial: (0.0, 0.1), delay: (9999.0, 9999.0),
        types: &[2, 3], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 6506.5527, y: 944.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (700.0, 100.0, 100.0, 1300.0),
        initial: (0.0, 0.0), delay: (9999.0, 9999.0),
        types: &[3], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 2251.5527, y: 126.72350000000006,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (800.0, 100.0, 100.0, 1300.0),
        initial: (0.1, 0.3), delay: (9999.0, 9999.0),
        types: &[1, 0], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 3758.5527, y: 300.72350000000006,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (2100.0, 100.0, 100.0, 1300.0),
        initial: (0.7, 1.2), delay: (2.5, 3.0),
        types: &[1, 0, 1, 0, 1, 1, 0, 0], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 4192.5527, y: 540.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (700.0, 100.0, 100.0, 1300.0),
        initial: (0.1, 0.3), delay: (9999.0, 9999.0),
        types: &[3, 2, 3], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 5643.5527, y: 540.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (700.0, 100.0, 100.0, 1300.0),
        initial: (0.1, 0.3), delay: (9999.0, 9999.0),
        types: &[2], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 6506.5527, y: 944.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (700.0, 100.0, 100.0, 1300.0),
        initial: (0.5, 0.5), delay: (9999.0, 9999.0),
        types: &[3], sides: &[true, true],
    },
    LadybugSpawnerDef {
        x: 6506.5527, y: 944.7235000000001,
        start: (-100.0, 0.0, 100.0, 1300.0),
        stop: (700.0, 100.0, 100.0, 1300.0),
        initial: (1.0, 1.0), delay: (9999.0, 9999.0),
        types: &[3], sides: &[true, true],
    },
];
/// TreePlatformingLevelButterflySpawner (Level/ButterflySpawner): startButterflies.x y endButterflies.y.
pub const BUTTERFLY_SPAWNER: ButterflySpawnerDef = ButterflySpawnerDef { start_x: -919.0, end_y: 3700.0 };
