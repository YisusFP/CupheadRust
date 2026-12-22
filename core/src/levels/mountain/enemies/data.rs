// GENERADO por tools/gen_mountain_scene.py desde scene_level_platforming_3_2F.unity. No editar a mano.
use super::types::*;

/// MountainPlatformingLevelScale: scaleSpeed, scaleChangeAmount y y de cada BoxCollider2D (ScalePart).
pub const SCALES: [ScaleDef; 3] = [
    ScaleDef { speed: 120.0, change: 120.0, off: (0.0, -366.9), half: (147.875, 21.45) },
    ScaleDef { speed: 120.0, change: 120.0, off: (0.0, -366.9), half: (147.875, 21.45) },
    ScaleDef { speed: 120.0, change: 130.0, off: (0.0, -366.9), half: (147.875, 21.45) },
];
/// MountainPlatformingLevelElevatorHandler: triggerPoint.x, ScrollingPieces, pointA, speed y time.
pub const ELEVATOR: ElevatorDef = ElevatorDef { trigger_x: 10114.0, start: (12212.0, -2578.0), point_a: (9663.0, 92.0), speed: 900.0, time: 17.0 };
/// MountainPlatformingLevelMinerSpawner: posicion, xRange, deathDelayTime y spawnTime.
pub const MINERS: [MinerSpawnerDef; 5] = [
    MinerSpawnerDef { x: 411.0, y: 635.0, range: 0.0, death: (3.0, 4.0), spawn: (0.0, 0.3) },
    MinerSpawnerDef { x: 1834.0, y: 586.0, range: 200.0, death: (3.0, 4.0), spawn: (0.0, 0.3) },
    MinerSpawnerDef { x: 2679.0, y: 778.0, range: 0.0, death: (3.0, 4.0), spawn: (0.0, 0.3) },
    MinerSpawnerDef { x: 4007.0, y: 677.0, range: 0.0, death: (3.0, 4.0), spawn: (0.0, 0.3) },
    MinerSpawnerDef { x: 7966.0, y: 874.0, range: 0.0, death: (3.0, 4.0), spawn: (0.0, 0.3) },
];
/// MountainPlatformingLevelSatyrSpawner: posicion (si `scroll`, viaja con ScrollingPieces), xRange, directionString
/// (R, L o P = hacia el jugador) y spawnDelayRange. spawnString solo cambia la capa de dibujo.
pub const SATYRS: [SatyrSpawnerDef; 6] = [
    SatyrSpawnerDef { x: 13393.0, y: -2786.0, scroll: true, range: 50.0, dirs: b"RPLP", delay: (3.0, 5.0) },
    SatyrSpawnerDef { x: 13853.0, y: -125.0, scroll: false, range: 220.0, dirs: b"RPPL", delay: (2.0, 3.0) },
    SatyrSpawnerDef { x: 14805.0, y: -2786.0, scroll: true, range: 200.0, dirs: b"RRPP", delay: (3.0, 5.0) },
    SatyrSpawnerDef { x: 14836.0, y: -125.0, scroll: false, range: 200.0, dirs: b"P", delay: (2.0, 3.5) },
    SatyrSpawnerDef { x: 15549.0, y: -2786.0, scroll: true, range: 50.0, dirs: b"RPL", delay: (3.0, 5.0) },
    SatyrSpawnerDef { x: 16595.0, y: -125.0, scroll: false, range: 80.0, dirs: b"RPLP", delay: (3.0, 5.0) },
];
/// MountainPlatformingLevelFlamer: posicion, loopSize, startDelayRange y _startDelay desde OnLevelStart (-1 =
/// StartCondition.Instant, en Start).
pub const FLAMERS: [FlamerDef; 10] = [
    FlamerDef { x: 1165.0, y: 25.0, loop_size: 280.0, start: (0.0, 1.0), delay: -1.0, col_on: true }, // Mountains/Flamer
    FlamerDef { x: 3158.0, y: 9.0, loop_size: 300.0, start: (1.0, 3.0), delay: -1.0, col_on: false }, // Mountains/Flamer (1)
    FlamerDef { x: 6461.0, y: 138.0, loop_size: 310.0, start: (0.0, 3.0), delay: -1.0, col_on: false }, // Mountains/Flamer (2)
    FlamerDef { x: 19773.0, y: 203.0, loop_size: 200.0, start: (0.0, 3.0), delay: 1.0, col_on: true }, // Castle/Flamer
    FlamerDef { x: 23236.0, y: 199.0, loop_size: 170.0, start: (0.0, 3.0), delay: 0.0, col_on: true }, // Castle/Flamer (2)
    FlamerDef { x: 26089.0, y: 180.0, loop_size: 220.0, start: (0.0, 2.0), delay: 2.3, col_on: true }, // Castle/Flamer (3)
    FlamerDef { x: 27255.0, y: 337.0, loop_size: 270.0, start: (0.0, 4.0), delay: 0.0, col_on: true }, // Castle/Flamer (4)
    FlamerDef { x: 28470.0, y: 355.0, loop_size: 180.0, start: (0.0, 2.0), delay: 3.0, col_on: true }, // Castle/Flamer (5)
    FlamerDef { x: 30720.0, y: 294.0, loop_size: 300.0, start: (0.0, 3.0), delay: 1.2, col_on: true }, // Castle/Flamer (6)
    FlamerDef { x: 32266.0, y: 342.0, loop_size: 340.0, start: (0.0, 3.0), delay: 2.3, col_on: true }, // Castle/Flamer (7)
];
/// MountainPlatformingLevelFan: posicion y caja del FanBlow (centro y medios tamanos).
pub const FANS: [FanDef; 2] = [
    FanDef { x: 5019.3113, y: 197.0928, blow: (4617.66, 100.5561, 550.0, 250.0) },
    FanDef { x: 15686.9908, y: 370.3238, blow: (15287.3395, 245.9902, 550.0, 250.0) },
];
/// MountainPlatformingLevelWall: transform, Head, startTrigger.x, groundPosY.y y ProjectileRoot.
pub const WALLS: [WallDef; 2] = [
    WallDef { x: 15200.0, y: -2170.0, scroll: true, head: (15208.0, -2197.0), trigger_x: 14570.0, ground_y: -2445.0, root: (15072.0, -2344.0) },
    WallDef { x: 16967.0, y: 455.0, scroll: false, head: (16975.0, 428.0), trigger_x: 16337.0, ground_y: 180.0, root: (16839.0, 281.0) },
];
/// MountainPlatformingLevelDragonSpawner: posicion, spawnPoints, spawnString y spawnDelay.
pub const DRAGON_SPAWNER: (f32, f32) = (10096.0004, 109.0);
pub const DRAGON_POINTS: [(f32, f32); 3] = [(9596.0004, 569.0), (10046.0004, 569.0), (10496.0004, 569.0)];
pub const DRAGON_ORDER: [u8; 7] = [3, 2, 3, 1, 2, 3, 1];
pub const DRAGON_DELAY: f32 = 2.75;
/// MountainPlatformingLevelMudmanSpawner: spawnPoints, spawnDelayRange y las cadenas (0 = sin segundo punto).
pub const MUD_POINTS: [(f32, f32); 4] = [(9543.0004, 197.3921), (9794.0004, 197.3921), (10255.0004, 197.3921), (10531.0004, 197.3921)];
pub const MUD_DELAY: (f32, f32) = (3.3, 4.3);
pub const MUD_SIZES: &[u8; 8] = b"SSSSBSSB";
pub const MUD_BIG: [[u8; 2]; 12] = [[1, 0], [1, 0], [4, 0], [1, 0], [4, 0], [1, 0], [4, 0], [4, 0], [1, 0], [4, 0], [1, 0], [4, 0]];
pub const MUD_SMALL: [[u8; 2]; 9] = [[3, 1], [4, 1], [3, 0], [2, 4], [1, 4], [2, 0], [1, 3], [2, 4], [3, 0]];
/// MountainPlatformingLevelCyclops: transform, endPosition.x, autoScrollMultiplier y BoxCollider2D.
pub const CYCLOPS: CyclopsDef = CyclopsDef { x: 18747.8535, y: 450.0, end_x: 32800.8535, mult: 1.9, off: (-81.2, -192.6), half: (291.52, 600.0) };
