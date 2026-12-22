// GENERADO por tools/gen_circus_scene.py desde scene_level_platforming_2_1F.unity. No editar a mano.
use super::geom::{Col, Mosq, Mover, PitTrigger, Tr, CEIL, GROUND, WALL};

pub const SPAWN_P1: (f32, f32) = (-300.0, -95.0); // spawns.playerOneSingle
/// Level.bounds (left, right, bottom); solo bottom esta habilitado.
pub const LEVEL_LEFT: f32 = -840.0;
pub const LEVEL_RIGHT: f32 = 28000.0;
pub const LEVEL_BOTTOM: f32 = -3052.0;
/// Level.Ceiling.
pub const LEVEL_TOP: f32 = 1300.0;
pub const LEVEL_BOTTOM_ENABLED: bool = true;
pub const CAMERA_ZOOM: f32 = 0.811;
pub const CAMERA_MOVE_X: bool = true;
pub const CAMERA_MOVE_Y: bool = false;
pub const CAMERA_STABILIZE_Y: bool = false;
pub const CAMERA_PAD_TOP: f32 = 50.0;
pub const CAMERA_PAD_BOTTOM: f32 = 100.0;
pub const CAMERA_PATH: [(f32, f32); 15] = [
    (-86.0, 145.0),
    (1380.0, 145.0),
    (2000.0, 200.0),
    (6461.0, 200.0),
    (7118.0, 145.0),
    (10310.0, 145.0),
    (10890.0, 200.0),
    (15331.0, 200.0),
    (15975.0, 145.0),
    (19384.0, 145.0),
    (19785.0, 249.0),
    (19961.0, 753.0),
    (20221.0, 820.0),
    (25996.0, 820.0),
    (27157.0, 735.0),
];
/// LevelPit.extraOffset / forceMultiplier.
pub const PIT_EXTRA_OFFSET: f32 = 0.0;
pub const PIT_FORCE_MULT: f32 = 1.0;
/// PlatformingLevelExit (posicion, _exitDistance, onCompleteWaitTime).
pub const EXIT_X: f32 = 27033.0;
pub const EXIT_Y: f32 = 603.7;
pub const EXIT_DISTANCE: f32 = 770.0;
pub const EXIT_WAIT: f32 = 2.0;
/// LevelCoin ordenadas por x (PlatformingLevel.Start ordena LevelCoinsIDs por xPos).
pub const COINS: [(f32, f32); 5] = [
    (4388.0, 490.0),
    (8721.0, 417.0),
    (13458.425, 165.197),
    (17168.0, 95.0),
    (23100.764, 1185.0),
];
pub const MOVERS: [Mover; 14] = [
    // Gameplay/BigSign/Platform_Floating_S2
    Mover { ox: 25936.0, oy: 489.0, p0: (0.0, 300.0), p1: (0.0, 0.0), speed: 175.0, going_up: false, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_E1
    Mover { ox: 24582.0, oy: 811.0, p0: (0.0, 0.0), p1: (0.0, -300.0), speed: 175.0, going_up: true, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_A2
    Mover { ox: 25034.0, oy: 511.0, p0: (0.0, 300.0), p1: (0.0, 0.0), speed: 175.0, going_up: false, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_S1
    Mover { ox: 22532.0, oy: 830.8274, p0: (0.0, 0.0), p1: (0.0, -300.0), speed: 175.0, going_up: true, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_N1
    Mover { ox: 20719.0, oy: 819.0, p0: (0.0, 0.0), p1: (0.0, -300.0), speed: 175.0, going_up: true, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_C1
    Mover { ox: 21637.0, oy: 830.8274, p0: (0.0, 0.0), p1: (0.0, -300.0), speed: 175.0, going_up: true, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_S1
    Mover { ox: 20255.0, oy: 429.0, p0: (0.0, 300.0), p1: (0.0, 0.0), speed: 175.0, going_up: false, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_T1
    Mover { ox: 23672.0, oy: 811.0, p0: (0.0, 0.0), p1: (0.0, -300.0), speed: 175.0, going_up: true, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_&
    Mover { ox: 23111.0, oy: 511.0, p0: (0.0, 300.0), p1: (0.0, 0.0), speed: 175.0, going_up: false, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_R1
    Mover { ox: 24149.0, oy: 511.0, p0: (0.0, 300.0), p1: (0.0, 0.0), speed: 175.0, going_up: false, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_A1
    Mover { ox: 21175.0, oy: 530.8274, p0: (0.0, 300.0), p1: (0.0, 0.0), speed: 175.0, going_up: false, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_K1
    Mover { ox: 22090.0, oy: 530.8274, p0: (0.0, 300.0), p1: (0.0, 0.0), speed: 175.0, going_up: false, delay: 0.0 },
    // Gameplay/BigSign/Platform_Floating_T2
    Mover { ox: 25492.0, oy: 811.0, p0: (0.0, 0.0), p1: (0.0, -300.0), speed: 175.0, going_up: true, delay: 0.0 },
    // Gameplay/TrampolineTent/Trampoline
    Mover { ox: 4299.0, oy: 18.0, p0: (-2000.0, 0.0), p1: (2000.0, 0.0), speed: 1.0, going_up: true, delay: 0.0 },
];
/// Mover del suelo de la trampolin: su path solo acota el indice de candidatos; la posicion la pone el enemigo.
pub const TRAMP_MOVER: usize = 13;
/// Transform de la LevelPlatform hija de cada mover, relativo a su origen (BossCapture la graba en las filas L).
pub const MOVER_PLAT: [(f32, f32); 14] = [
    (0.0, 17.8),
    (0.0, 17.3),
    (-14.0, 19.3444),
    (0.0, 26.8),
    (11.0, 24.1),
    (0.0, 30.3),
    (0.0, 24.1),
    (0.0, 16.1),
    (0.0, 30.3),
    (0.0, 17.3),
    (9.0, 16.0),
    (0.0, 31.1),
    (0.0, 17.1),
    (0.0, 0.0),
];
/// Sin mosquitos ni PitMoveTrigger en este nivel (los pide el motor comun).
pub const MOSQS: [Mosq; 0] = [];
pub const PIT_TRIGGERS: [PitTrigger; 0] = [];
/// Collider de la LevelPlatform de cada CircusPlatformingLevelDunkPlatform, por x.
pub const DUNK_COLS: [i16; 12] = [127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138];
/// Transforms locales (raiz -> LevelPlatform); COL_CHAIN = (inicio, niveles, nivel movil o 255).
pub const CHAIN: [Tr; 137] = [
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 24350.0, y: 489.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 7.5, rot: 0.0, sx: 0.9, sy: 0.9 },
    Tr { x: 0.0, y: 11.444445, rot: 0.0, sx: 1.1111112, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 22996.0, y: 811.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 7.0, rot: 0.0, sx: 0.9, sy: 0.9 },
    Tr { x: 0.0, y: 11.444445, rot: 0.0, sx: 1.1111112, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 18250.0, y: 626.0, rot: 0.0, sx: 0.82, sy: 0.82 },
    Tr { x: 18.292683, y: -173.37003, rot: 0.0, sx: 1.2195122, sy: 1.2195122 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1374.0, y: -70.7, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1664.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 18250.0, y: 626.0, rot: 0.0, sx: 0.82, sy: 0.82 },
    Tr { x: 18.292683, y: -500.7, rot: 0.0, sx: 1.2195122, sy: 1.2195122 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1374.0, y: -70.7, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2580.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 23448.0, y: 511.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 7.899994, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -14.0, y: 11.444445, rot: 0.0, sx: 1.0, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 20946.0, y: 830.8274, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 17.799988, rot: 0.0, sx: 0.9, sy: 0.9 },
    Tr { x: 0.0, y: 10.0, rot: 0.0, sx: 1.1111112, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 19133.0, y: 819.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11.0, y: 13.8, rot: 0.0, sx: 0.9, sy: 0.9 },
    Tr { x: 0.0, y: 11.444445, rot: 0.0, sx: 1.1111112, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 20051.0, y: 830.8274, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 20.0, rot: 0.0, sx: 0.9, sy: 0.9 },
    Tr { x: 0.0, y: 11.444445, rot: 0.0, sx: 1.1111112, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 18669.0, y: 429.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 13.8, rot: 0.0, sx: 0.9, sy: 0.9 },
    Tr { x: 0.0, y: 11.444445, rot: 0.0, sx: 1.1111112, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1374.0, y: -70.7, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 22086.0, y: 811.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 5.799988, rot: 0.0, sx: 0.9, sy: 0.9 },
    Tr { x: 0.0, y: 11.444445, rot: 0.0, sx: 1.1111112, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 21525.0, y: 511.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 20.0, rot: 0.0, sx: 0.9, sy: 0.9 },
    Tr { x: 0.0, y: 11.444445, rot: 0.0, sx: 1.1111112, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 22563.0, y: 511.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 6.9999847, rot: 0.0, sx: 0.9, sy: 0.9 },
    Tr { x: 0.0, y: 11.444445, rot: 0.0, sx: 1.1111112, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 18250.0, y: 626.0, rot: 0.0, sx: 0.82, sy: 0.82 },
    Tr { x: 18.292683, y: 145.55681, rot: 0.0, sx: 1.2195122, sy: 1.2195122 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 19589.0, y: 530.8274, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 9.0, y: 6.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 10.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 20504.0, y: 530.8274, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 20.799988, rot: 0.0, sx: 0.9, sy: 0.9 },
    Tr { x: 0.0, y: 11.444445, rot: 0.0, sx: 1.1111112, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 23906.0, y: 811.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 6.8, rot: 0.0, sx: 0.9, sy: 0.9 },
    Tr { x: 0.0, y: 11.444445, rot: 0.0, sx: 1.1111112, sy: 1.1111112 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 9594.0, y: -116.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 9976.0, y: -352.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10308.0, y: -116.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10602.0, y: 116.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10761.0, y: -342.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11343.0, y: -116.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11729.0, y: 116.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11805.0, y: -352.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12203.0, y: -116.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12788.0, y: 116.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12871.0, y: -352.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1586.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13158.0, y: -116.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 26.300003, y: 155.9, rot: 0.0, sx: 1.0, sy: 1.0 },
];
pub const COL_CHAIN: [(u16, u8, u8); 139] = [(0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 5, 2), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (5, 5, 2), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (10, 4, 255), (14, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (18, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (22, 4, 255), (26, 5, 2), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (31, 5, 2), (0, 0, 255), (0, 0, 255), (0, 0, 255), (36, 5, 2), (41, 5, 2), (46, 5, 2), (0, 0, 255), (0, 0, 255), (0, 0, 255), (51, 4, 255), (55, 5, 2), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (60, 5, 2), (65, 5, 2), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (70, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (74, 5, 2), (79, 5, 2), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (84, 5, 2), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (89, 4, 255), (93, 4, 255), (97, 4, 255), (101, 4, 255), (105, 4, 255), (109, 4, 255), (113, 4, 255), (117, 4, 255), (121, 4, 255), (125, 4, 255), (129, 4, 255), (133, 4, 255)];
pub const COLLIDERS: [Col; 139] = [
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_1/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 2877.0, cy: 383.725, hw: 60.0, hh: 9.3, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_1/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 2877.0, cy: 109.84, hw: 60.0, hh: 264.585, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_1/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 2877.0, cy: -164.045, hw: 60.0, hh: 9.3, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_S2/Plank (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 17.8, hw: 205.0, hh: 12.5, rot: 0.0, sx: 1.0000001, mover: 0, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_2/Collider_tall
    Col { kind: GROUND, platform: false, fall_through: false, cx: 16822.6, cy: 303.7496, hw: 78.8, hh: 8.0, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_2/Collider_tall
    Col { kind: WALL, platform: false, fall_through: false, cx: 16822.6, cy: 67.4, hw: 78.8, hh: 228.3496, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_2/Collider_tall
    Col { kind: CEIL, platform: false, fall_through: false, cx: 16822.6, cy: -168.9496, hw: 78.8, hh: 8.0, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_sweet_spot/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 27631.0, cy: 488.7933, hw: 402.4, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_sweet_spot/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 27631.0, cy: 231.7, hw: 402.4, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_sweet_spot/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 27631.0, cy: -25.3933, hw: 402.4, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_E1/Plank (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 17.3, hw: 205.0, hh: 12.5, rot: 0.0, sx: 1.0000001, mover: 1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (15)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: -1460.0, cy: -109.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (15)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: -1460.0, cy: -388.1716, hw: 955.0, hh: 268.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (15)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: -1460.0, cy: -666.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (10)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18202.0, cy: -109.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (10)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 18202.0, cy: -388.1716, hw: 955.0, hh: 268.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (10)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18202.0, cy: -666.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1/Collider_pad
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9934.0, cy: -37.9, hw: 100.0, hh: 8.0, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1/Collider_pad
    Col { kind: WALL, platform: false, fall_through: false, cx: 9934.0, cy: -69.9, hw: 100.0, hh: 24.0, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1/Collider_pad
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9934.0, cy: -101.9, hw: 100.0, hh: 8.0, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_left/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10607.178, cy: -61.7143, hw: 277.5, hh: 10.0, rot: 10.8, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_left/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 10659.448, cy: -335.7233, hw: 277.5, hh: 268.95, rot: 10.8, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_left/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10711.718, cy: -609.7324, hw: 277.5, hh: 10.0, rot: 10.8, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_rope-ladder/Platform (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 19851.0, cy: 483.8366, hw: 102.1, hh: 14.0553, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/RingColliders/Collider (5)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 4624.0, cy: -70.7, hw: 925.0, hh: 60.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_right/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 15707.1665, cy: -60.2816, hw: 303.4, hh: 10.0, rot: -9.5223, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_right/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 15660.9, cy: -336.1, hw: 303.4, hh: 269.6719, rot: -9.5223, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_right/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 15614.6335, cy: -611.9184, hw: 303.4, hh: 10.0, rot: -9.5223, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (3)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9943.0, cy: -109.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (3)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 9943.0, cy: -388.1716, hw: 955.0, hh: 268.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (3)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9943.0, cy: -666.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_locked_crate/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7889.0, cy: 124.0, hw: 87.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_locked_crate/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7889.0, cy: 6.5, hw: 87.5, hh: 107.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_locked_crate/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7889.0, cy: -111.0, hw: 87.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_trunk/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8863.0, cy: 124.5, hw: 87.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_trunk/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8863.0, cy: 7.0, hw: 87.5, hh: 107.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_trunk/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8863.0, cy: -110.5, hw: 87.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_rope-ladder/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 19851.0, cy: 215.426, hw: 102.1, hh: 14.0553, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_left/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10901.4002, cy: -9.3, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_left/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10901.4002, cy: -249.3, hw: 25.0, hh: 230.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_left/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10901.4002, cy: -489.3, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (11)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 16346.5, cy: -109.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (11)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 16346.5, cy: -388.1716, hw: 955.0, hh: 268.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (11)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 16346.5, cy: -666.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/RingColliders/Collider (5)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 5540.0, cy: -70.7, hw: 925.0, hh: 60.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_A2/Plank (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: -14.0, cy: 19.3444, hw: 226.805, hh: 13.8889, rot: 0.0, sx: 1.0, mover: 2, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (1)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 2356.0, cy: -109.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (1)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 2356.0, cy: -388.1716, hw: 955.0, hh: 268.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (1)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 2356.0, cy: -666.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (5)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6168.0, cy: -109.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (5)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 6168.0, cy: -388.1716, hw: 955.0, hh: 268.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (5)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6168.0, cy: -666.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_S1/Plank (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 26.8, hw: 205.0, hh: 12.5, rot: 0.0, sx: 1.0000001, mover: 3, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1/Collider_tall
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10067.6, cy: 314.0496, hw: 78.8, hh: 8.0, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1/Collider_tall
    Col { kind: WALL, platform: false, fall_through: false, cx: 10067.6, cy: 77.7, hw: 78.8, hh: 228.3496, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1/Collider_tall
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10067.6, cy: -158.6496, hw: 78.8, hh: 8.0, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_N1/Plank/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.0, cy: 24.1, hw: 205.0, hh: 12.5, rot: 0.0, sx: 1.0000001, mover: 4, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_C1/Plank (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 30.3, hw: 205.0, hh: 12.5, rot: 0.0, sx: 1.0000001, mover: 5, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_S1/Plank/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 24.1, hw: 205.0, hh: 12.5, rot: 0.0, sx: 1.0000001, mover: 6, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_hot_dog_stand/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 26851.0, cy: 488.9207, hw: 387.25, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_hot_dog_stand/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 26851.0, cy: 231.8273, hw: 387.25, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_hot_dog_stand/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 26851.0, cy: -25.266, hw: 387.25, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/RingColliders/Collider (5)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 2960.0, cy: -70.7, hw: 878.423, hh: 60.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_T1/Plank (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 16.1, hw: 205.0, hh: 12.5, rot: 0.0, sx: 1.0000001, mover: 7, sag: 0.0 },
    // Gameplay/TrampolineTent/Trampoline/Platform
    Col { kind: GROUND, platform: false, fall_through: false, cx: -3.0, cy: 20.0, hw: 100.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: 13, sag: 0.0 },
    // Gameplay/TrampolineTent/Trampoline/Platform
    Col { kind: WALL, platform: false, fall_through: false, cx: -3.0, cy: 0.0, hw: 100.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: 13, sag: 0.0 },
    // Gameplay/TrampolineTent/Trampoline/Platform
    Col { kind: CEIL, platform: false, fall_through: false, cx: -3.0, cy: -20.0, hw: 100.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: 13, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1 (1)/Collider_pad
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18464.0, cy: -37.2, hw: 100.0, hh: 8.0, rot: 0.0, sx: 0.7999999, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1 (1)/Collider_pad
    Col { kind: WALL, platform: false, fall_through: false, cx: 18464.0, cy: -69.2, hw: 100.0, hh: 24.0, rot: 0.0, sx: 0.7999999, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1 (1)/Collider_pad
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18464.0, cy: -101.2, hw: 100.0, hh: 8.0, rot: 0.0, sx: 0.7999999, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_trampoline_ramp_right/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6771.6248, cy: -67.4366, hw: 324.72, hh: 10.0, rot: -7.5249, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_trampoline_ramp_right/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 6735.0, cy: -344.7, hw: 324.72, hh: 269.6719, rot: -7.5249, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_trampoline_ramp_right/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6698.3752, cy: -621.9634, hw: 324.72, hh: 10.0, rot: -7.5249, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (4)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8072.0, cy: -109.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (4)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 8072.0, cy: -388.1716, hw: 955.0, hh: 268.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (4)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8072.0, cy: -666.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_&/Plank (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 30.3, hw: 205.0, hh: 12.5, rot: 0.0, sx: 1.0000001, mover: 8, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_R1/Plank (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 17.3, hw: 205.0, hh: 12.5, rot: 0.0, sx: 1.0000001, mover: 9, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_patterned-platform_1/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19946.0, cy: -9.7, hw: 154.1115, hh: 10.0, rot: 0.0, sx: 0.9, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_patterned-platform_1/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 19946.0, cy: -74.7, hw: 154.1115, hh: 55.0, rot: 0.0, sx: 0.9, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_patterned-platform_1/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19946.0, cy: -139.7, hw: 154.1115, hh: 10.0, rot: 0.0, sx: 0.9, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_1 (1)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 5708.6, cy: 383.725, hw: 60.0, hh: 9.3, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_1 (1)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 5708.6, cy: 109.84, hw: 60.0, hh: 264.585, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_1 (1)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 5708.6, cy: -164.045, hw: 60.0, hh: 9.3, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1 (1)/Collider_tall
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18597.6, cy: 314.7496, hw: 78.8, hh: 8.0, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1 (1)/Collider_tall
    Col { kind: WALL, platform: false, fall_through: false, cx: 18597.6, cy: 78.4, hw: 78.8, hh: 228.3496, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_1 (1)/Collider_tall
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18597.6, cy: -157.9496, hw: 78.8, hh: 8.0, rot: 0.0, sx: 0.8, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 448.0, cy: -109.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 448.0, cy: -388.1716, hw: 955.0, hh: 268.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 448.0, cy: -666.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_patterned-platform_1/Collider_side
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19926.4378, cy: -107.3724, hw: 27.0, hh: 10.0, rot: -35.0, sx: 0.9, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_patterned-platform_1/Collider_side
    Col { kind: WALL, platform: false, fall_through: false, cx: 19892.0232, cy: -156.5215, hw: 27.0, hh: 50.0, rot: -35.0, sx: 0.9, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_patterned-platform_1/Collider_side
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19857.6087, cy: -205.6706, hw: 27.0, hh: 10.0, rot: -35.0, sx: 0.9, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_2/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 4938.5661, cy: 398.462, hw: 60.0, hh: 9.3, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_2/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 4938.5661, cy: 123.705, hw: 60.0, hh: 265.457, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_2/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 4938.5661, cy: -151.052, hw: 60.0, hh: 9.3, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_rope-ladder/Platform (2)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 19851.0, cy: 745.3566, hw: 102.1, hh: 14.0553, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_1 (2)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 3754.0, cy: 383.725, hw: 60.0, hh: 9.3, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_1 (2)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 3754.0, cy: 109.84, hw: 60.0, hh: 264.585, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_hanging_barrier_1 (2)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 3754.0, cy: -164.045, hw: 60.0, hh: 9.3, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_A1/Plank/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 9.0, cy: 16.0, hw: 224.61, hh: 12.5, rot: 0.0, sx: 1.0, mover: 10, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_K1/Plank (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 31.1, hw: 205.0, hh: 12.5, rot: 0.0, sx: 1.0000001, mover: 11, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (9)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 20106.0, cy: -109.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (9)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 20106.0, cy: -388.1716, hw: 955.0, hh: 268.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (9)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 20106.0, cy: -666.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_concession-stand/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 20801.8, cy: 303.13, hw: 313.45, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_concession-stand/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 20801.8, cy: 42.43, hw: 313.45, hh: 250.7, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_concession-stand/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 20801.8, cy: -218.27, hw: 313.45, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_right/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 15386.4, cy: -10.3, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_right/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 15386.4, cy: -250.3, hw: 25.0, hh: 230.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_right/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 15386.4, cy: -490.3, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_2/Collider_pad
    Col { kind: GROUND, platform: false, fall_through: false, cx: 16689.0, cy: -50.2, hw: 100.0, hh: 8.0, rot: 0.0, sx: 0.7999999, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_2/Collider_pad
    Col { kind: WALL, platform: false, fall_through: false, cx: 16689.0, cy: -82.2, hw: 100.0, hh: 24.0, rot: 0.0, sx: 0.7999999, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_high_striker_2/Collider_pad
    Col { kind: CEIL, platform: false, fall_through: false, cx: 16689.0, cy: -114.2, hw: 100.0, hh: 8.0, rot: 0.0, sx: 0.7999999, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_trampoline_ramp_left/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 1778.276, cy: -65.8636, hw: 321.5118, hh: 10.0, rot: 8.1658, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_trampoline_ramp_left/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 1818.0, cy: -342.7, hw: 321.5118, hh: 269.6719, rot: 8.1658, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/TrampolineTent/lv2-1_tramp_tent_trampoline_ramp_left/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 1857.724, cy: -619.5364, hw: 321.5118, hh: 10.0, rot: 8.1658, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/Platform_Floating_T2/Plank (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 17.1, hw: 205.0, hh: 12.5, rot: 0.0, sx: 1.0000001, mover: 12, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_wooden_crate/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 17517.0, cy: 117.5, hw: 87.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_wooden_crate/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 17517.0, cy: 0.0, hw: 87.5, hh: 107.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_wooden_crate/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 17517.0, cy: -117.5, hw: 87.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_patterned-platform_1/Collider_side
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19968.2622, cy: -105.3724, hw: 27.0, hh: 10.0, rot: 35.0, sx: 0.9, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_patterned-platform_1/Collider_side
    Col { kind: WALL, platform: false, fall_through: false, cx: 20002.6768, cy: -154.5215, hw: 27.0, hh: 50.0, rot: 35.0, sx: 0.9, mover: -1, sag: 0.0 },
    // Gameplay/BigSign/lv2-1_bg_outside_patterned-platform_1/Collider_side
    Col { kind: CEIL, platform: false, fall_through: false, cx: 20037.0913, cy: -203.6706, hw: 27.0, hh: 10.0, rot: 35.0, sx: 0.9, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (2)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 4260.0, cy: -109.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (2)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 4260.0, cy: -388.1716, hw: 955.0, hh: 268.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Fairground/lv2-1_main_playable_ground_loop (2)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 4260.0, cy: -666.6716, hw: 955.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform (11)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11228.2528, cy: 152.7, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11610.2528, cy: -83.3, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11942.2528, cy: 152.7, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform (2)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 12236.2528, cy: 384.7, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform (3)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 12395.2528, cy: -73.3, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform (4)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 12977.2528, cy: 152.7, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform (5)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 13363.2528, cy: 384.7, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform (6)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 13439.2528, cy: -83.3, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform (7)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 13837.2528, cy: 152.7, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform (8)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 14422.2528, cy: 384.7, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform (9)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 14505.2528, cy: -83.3, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PitTent/DunkPlatform (10)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 14792.2528, cy: 152.7, hw: 129.2714, hh: 16.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
];
