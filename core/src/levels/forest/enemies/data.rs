// GENERADO por tools/gen_forest_enemies.py desde scene_level_platforming_1_1F.unity. No editar a mano.
use super::types::*;

/// ForestPlatformingLevelAcornMaker (Acorn_Machine): posicion, SpawnRoot, triggerRange, _initialShotDelay.
pub const ACORN_MAKER: AcornMakerDef = AcornMakerDef { x: 19413.0, y: 79.0, spawn: (19420.0, 260.0), range: 800.0, initial_delay: (0.0, 0.0) };
/// ForestPlatformingLevelAcornSpawner (Acorn_Spawner): triggers, retrasos, leftRightString y yString.
pub const ACORN_SPAWNER: SpawnerDef = SpawnerDef { x: 12224.0, y: 242.0, start: (350.0, 0.0, 100.0, 2000.0), stop: (6300.0, 0.0, 100.0, 2000.0), delay: (3.4, 4.5), initial: (0.0, 0.0) };
pub const ACORN_LR: &[u8] = b"LRLLRLRR";
pub const ACORN_Y: [f32; 3] = [150.0, 50.0, 120.0];
/// Enemigos de tierra puestos en la escena (BlobRunner / FlowerGrunt): tipo, posicion, _direction.
pub const GROUND: [GroundDef; 10] = [
    GroundDef { kind: GK_BLOB, x: 7269.0, y: 506.0, dir: 1 }, // BlobRunner
    GroundDef { kind: GK_BLOB, x: 20899.0, y: -92.0, dir: 1 }, // BlobRunner (1)
    GroundDef { kind: GK_BLOB, x: 9320.706, y: 333.95593, dir: 1 }, // BlobRunner (2)
    GroundDef { kind: GK_BLOB, x: 12144.231, y: 44.20511, dir: 1 }, // BlobRunner (3)
    GroundDef { kind: GK_BLOB, x: 21701.0, y: -86.0, dir: 1 }, // BlobRunner (4)
    GroundDef { kind: GK_BLOB, x: 14043.467, y: 357.0, dir: 1 }, // BlobRunner (5)
    GroundDef { kind: GK_BLOB, x: 17987.602, y: 213.92036, dir: 1 }, // BlobRunner (6)
    GroundDef { kind: GK_GRUNT, x: 6222.0, y: 306.0, dir: 1 }, // FlowerGrunt
    GroundDef { kind: GK_GRUNT, x: 8043.0, y: 317.0, dir: 1 }, // FlowerGrunt (1)
    GroundDef { kind: GK_GRUNT, x: 9795.0, y: 84.0, dir: 1 }, // FlowerGrunt (2)
];
/// PlatformingLevelGroundMovementEnemySpawner (FlowerGrunt_Spawner): triggers, retrasos y patternString.
pub const GRUNT_SPAWNERS: [GruntSpawnerDef; 2] = [
    GruntSpawnerDef { sp: SpawnerDef { x: 754.0, y: -22.0, start: (-350.0, 127.1276, 183.6295, 1000.0), stop: (4440.0, 100.0, 280.0411, 1000.0), delay: (2.8, 3.5), initial: (0.0, 0.0) }, random_side: false, pattern: b"LLLLLRLLLLR" }, // FlowerGrunt_Spawner
    GruntSpawnerDef { sp: SpawnerDef { x: 15741.0, y: 321.0, start: (-150.0, 127.1276, 183.6295, 557.9561), stop: (2300.0, 100.0, 280.0411, 616.7531), delay: (3.0, 3.7), initial: (0.0, 0.0) }, random_side: false, pattern: b"LLRLLLR" }, // FlowerGrunt_Spawner (1)
];
/// PlatformingLevelFloatingSpawner (FloatingFlowerGrunt_Spawner): posicion, xRange, initialSpawnTime, spawnTime.
pub const FLOAT_SPAWNERS: [FloatSpawnerDef; 7] = [
    FloatSpawnerDef { x: 6263.0, y: 1029.0, x_range: 400.0, initial: (0.1, 0.25), every: (6.0, 7.0) }, // FloatingFlowerGrunt_Spawner
    FloatSpawnerDef { x: 2624.0, y: 699.0, x_range: 200.0, initial: (0.3, 0.6), every: (6.0, 7.0) }, // FloatingFlowerGrunt_Spawner (1)
    FloatSpawnerDef { x: 1359.0, y: 692.0, x_range: 200.0, initial: (0.1, 0.25), every: (4.5, 5.5) }, // FloatingFlowerGrunt_Spawner (2)
    FloatSpawnerDef { x: 3711.0, y: 699.0, x_range: 200.0, initial: (1.5, 2.0), every: (5.0, 6.0) }, // FloatingFlowerGrunt_Spawner (3)
    FloatSpawnerDef { x: 8441.0, y: 1016.0, x_range: 50.0, initial: (0.0, 0.1), every: (11.0, 13.0) }, // FloatingFlowerGrunt_Spawner (4)
    FloatSpawnerDef { x: 9979.0, y: 821.0, x_range: 100.0, initial: (0.1, 0.25), every: (5.0, 6.0) }, // FloatingFlowerGrunt_Spawner (5)
    FloatSpawnerDef { x: 14637.0, y: 748.0, x_range: 150.0, initial: (0.1, 0.25), every: (5.5, 6.5) }, // FloatingFlowerGrunt_Spawner (6)
];
/// PlatformingLevelJumpTrigger: caja (centro, medio tamano) y direction.
pub const JUMP_TRIGGERS: [JumpTriggerDef; 21] = [
    JumpTriggerDef { x: 2033.0, y: 14.0, hw: 50.0, hh: 250.0, dir: 1 }, // JumpTrigger
    JumpTriggerDef { x: 2155.0, y: 14.0, hw: 50.0, hh: 250.0, dir: -1 }, // JumpTrigger (1)
    JumpTriggerDef { x: 4217.0, y: 7.0, hw: 50.0, hh: 250.0, dir: 1 }, // JumpTrigger (4)
    JumpTriggerDef { x: 4357.0, y: 6.0, hw: 50.0, hh: 250.0, dir: -1 }, // JumpTrigger (5)
    JumpTriggerDef { x: 6902.0, y: 541.0, hw: 25.0, hh: 250.0, dir: 1 }, // JumpTrigger (6)
    JumpTriggerDef { x: 7090.0, y: 554.0, hw: 25.0, hh: 250.0, dir: -1 }, // JumpTrigger (17)
    JumpTriggerDef { x: 7606.0, y: 547.0, hw: 25.0, hh: 250.0, dir: 1 }, // JumpTrigger (7)
    JumpTriggerDef { x: 7868.0, y: 523.0, hw: 25.0, hh: 250.0, dir: -1 }, // JumpTrigger (16)
    JumpTriggerDef { x: 8634.0, y: 509.0, hw: 25.0, hh: 250.0, dir: 1 }, // JumpTrigger (8)
    JumpTriggerDef { x: 8847.0, y: 529.0, hw: 25.0, hh: 250.0, dir: -1 }, // JumpTrigger (15)
    JumpTriggerDef { x: 9538.0, y: 352.0, hw: 25.0, hh: 250.0, dir: 1 }, // JumpTrigger (9)
    JumpTriggerDef { x: 9635.0, y: 297.0, hw: 25.0, hh: 250.0, dir: -1 }, // JumpTrigger (14)
    JumpTriggerDef { x: 10222.0, y: 233.0, hw: 25.0, hh: 250.0, dir: 1 }, // JumpTrigger (10)
    JumpTriggerDef { x: 10397.0, y: 284.0, hw: 25.0, hh: 250.0, dir: -1 }, // JumpTrigger (13)
    JumpTriggerDef { x: 10918.0, y: 396.0, hw: 25.0, hh: 250.0, dir: 1 }, // JumpTrigger (11)
    JumpTriggerDef { x: 11119.0, y: 340.0, hw: 25.0, hh: 250.0, dir: -1 }, // JumpTrigger (12)
    JumpTriggerDef { x: 12592.0, y: 404.0, hw: 25.0, hh: 250.0, dir: 1 }, // JumpTrigger (20)
    JumpTriggerDef { x: 12785.0, y: 410.0, hw: 25.0, hh: 250.0, dir: -1 }, // JumpTrigger (19)
    JumpTriggerDef { x: 13290.0, y: 404.0, hw: 25.0, hh: 250.0, dir: 1 }, // JumpTrigger (21)
    JumpTriggerDef { x: 13505.0, y: 397.0, hw: 25.0, hh: 250.0, dir: -1 }, // JumpTrigger (18)
    JumpTriggerDef { x: 17515.0, y: 707.0, hw: 25.0, hh: 250.0, dir: 1 }, // JumpTrigger (22)
];
/// ForestPlatformingLevelChomper: posicion, speed, gravityUp, gravityDown, initialDelay, mainDelay, _startDelay.
pub const CHOMPERS: [ChomperDef; 8] = [
    ChomperDef { x: 7390.0, y: -102.0, speed: 1150.0, g_up: 2000.0, g_down: 2300.0, initial: (0.0, 0.5), main: (2.0, 3.0), start_delay: 0.0 }, // Chomper
    ChomperDef { x: 10673.0, y: -350.0, speed: 1140.0, g_up: 2000.0, g_down: 2300.0, initial: (0.0, 0.5), main: (2.0, 3.0), start_delay: 0.0 }, // Chomper (1)
    ChomperDef { x: 20050.0, y: -652.0, speed: 1850.0, g_up: 2000.0, g_down: 2300.0, initial: (0.0, 0.2), main: (1.4, 1.5), start_delay: 0.0 }, // Chomper (12)
    ChomperDef { x: 20625.0, y: -602.0, speed: 1850.0, g_up: 2000.0, g_down: 2300.0, initial: (1.8, 2.0), main: (1.4, 1.5), start_delay: 0.0 }, // Chomper (13)
    ChomperDef { x: 21275.0, y: -652.0, speed: 1850.0, g_up: 2000.0, g_down: 2300.0, initial: (3.8, 4.0), main: (1.4, 1.5), start_delay: 0.0 }, // Chomper (14)
    ChomperDef { x: 21985.0, y: -602.0, speed: 1850.0, g_up: 2000.0, g_down: 2300.0, initial: (2.5, 2.7), main: (1.4, 1.5), start_delay: 2.5 }, // Chomper (15)
    ChomperDef { x: 22194.0, y: -602.0, speed: 1850.0, g_up: 2000.0, g_down: 2300.0, initial: (3.6, 3.8), main: (1.4, 1.5), start_delay: 0.0 }, // Chomper (16)
    ChomperDef { x: 23240.0, y: -582.0, speed: 1850.0, g_up: 2000.0, g_down: 2300.0, initial: (6.0, 6.5), main: (1.4, 1.5), start_delay: 0.0 }, // Chomper (17)
];
/// ForestPlatformingLevelChomperSpawner: startTrigger (centro relativo, tamano, xVariation) y chompers (bits de CHOMPERS).
pub const CHOMPER_SPAWNERS: [ChomperSpawnerDef; 2] = [
    ChomperSpawnerDef { x: 7000.0, y: 502.0, rect: (0.0, 0.0, 100.0, 1000.0), x_var: 0.0, mask: 0b11 }, // Chomper_Spawner
    ChomperSpawnerDef { x: 19597.0, y: 279.0, rect: (0.0, 0.0, 100.0, 1000.0), x_var: 0.0, mask: 0b11111100 }, // Chomper_Spawner (4)
];
/// ForestPlatformingLevelLobber (PlatformingLevelShootingEnemy): posicion, ProjectileRoot local, _initialShotDelay,
/// _ArcExtraSpeedUnderPlayerMultiplier, onScreenTriggerPadding.
pub const LOBBERS: [ShooterDef; 4] = [
    ShooterDef { x: 5195.0, y: 233.08281, root: (0.0, 14.0), initial: (0.0, 0.0), arc_extra: 0.0, pad: 100.0 }, // Lobber (1)
    ShooterDef { x: 8122.0, y: 440.0, root: (0.0, 14.0), initial: (0.3, 0.31), arc_extra: 0.0, pad: 100.0 }, // Lobber (2)
    ShooterDef { x: 11402.0, y: 77.0, root: (0.0, 14.0), initial: (0.0, 0.0), arc_extra: 0.7, pad: 100.0 }, // Lobber (3)
    ShooterDef { x: 14015.0, y: 468.0, root: (0.0, 14.0), initial: (0.0, 0.0), arc_extra: 0.0, pad: 100.0 }, // Lobber (4)
];
/// ForestPlatformingLevelMushroom (PlatformingLevelShootingEnemy): posicion, ProjectileRoot local, _initialShotDelay,
/// _ArcExtraSpeedUnderPlayerMultiplier, onScreenTriggerPadding.
pub const MUSHROOMS: [ShooterDef; 7] = [
    ShooterDef { x: 22920.0, y: -101.0, root: (-93.6, 5.2), initial: (1.8, 2.8), arc_extra: 0.0, pad: 0.0 }, // Mushroom
    ShooterDef { x: 3944.0, y: -16.563507, root: (-93.6, 5.2), initial: (1.2, 1.6), arc_extra: 0.0, pad: 0.0 }, // Mushroom (1)
    ShooterDef { x: 6764.6797, y: 359.0, root: (-93.6, 5.2), initial: (1.0, 2.3), arc_extra: 0.0, pad: 0.0 }, // Mushroom (3)
    ShooterDef { x: 10466.64, y: 183.3819, root: (-93.6, 5.2), initial: (1.5, 2.5), arc_extra: 0.0, pad: 0.0 }, // Mushroom (4)
    ShooterDef { x: 16507.55, y: 509.0, root: (-93.6, 5.2), initial: (1.0, 2.0), arc_extra: 0.0, pad: 0.0 }, // Mushroom (5)
    ShooterDef { x: 16976.73, y: 300.9458, root: (-93.6, 5.2), initial: (2.0, 3.0), arc_extra: 0.0, pad: 0.0 }, // Mushroom (6)
    ShooterDef { x: 17417.762, y: 562.0, root: (-93.6, 5.2), initial: (2.5, 3.5), arc_extra: 0.0, pad: 0.0 }, // Mushroom (7)
];
/// PlatformingLevelPathMovementEnemy (Spiker): posicion, path de dos puntos, startPosition.
pub const SPIKERS: [SpikerDef; 4] = [
    SpikerDef { x: 7412.0815, y: 697.0, p0: (0.0, -200.0), p1: (0.0, 200.0), start: 0.0 }, // Spiker
    SpikerDef { x: 9186.0, y: 565.0, p0: (0.0, -200.0), p1: (0.0, 200.0), start: 1.0 }, // Spiker (1)
    SpikerDef { x: 10659.0, y: 417.0, p0: (0.0, -200.0), p1: (0.0, 200.0), start: 0.0 }, // Spiker (2)
    SpikerDef { x: 13019.0, y: 618.0, p0: (0.0, -200.0), p1: (0.0, 10.0), start: 0.5 }, // Spiker (4)
];
/// TreePlatformingLevelButterflySpawner: posicion, startButterflies.x y endButterflies.y.
pub const BUTTERFLY_SPAWNER: (f32, f32, f32, f32) = (8275.0, 200.0, 15791.0, 3944.0);
