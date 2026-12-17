// GENERADO por tools/gen_forest_scene.py desde scene_level_platforming_1_1F.unity. No editar a mano.
use super::geom::{Col, Mosq, Mover, PitTrigger, Tr, CEIL, GROUND, WALL};

pub const SPAWN_P1: (f32, f32) = (-520.0, -93.0); // spawns.playerOneSingle
/// Level.bounds (left, right, top, bottom); solo bottom esta habilitado.
pub const LEVEL_LEFT: f32 = -840.0;
pub const LEVEL_RIGHT: f32 = 25300.0;
pub const LEVEL_BOTTOM: f32 = -700.0;
pub const LEVEL_BOTTOM_ENABLED: bool = true;
pub const CAMERA_ZOOM: f32 = 0.811;
pub const CAMERA_MOVE_X: bool = true;
pub const CAMERA_MOVE_Y: bool = false;
/// stabilizeY / stabilizePaddingTop / stabilizePaddingBottom (CupheadLevelCamera.UpdatePath).
pub const CAMERA_STABILIZE_Y: bool = false;
pub const CAMERA_PAD_TOP: f32 = 50.0;
pub const CAMERA_PAD_BOTTOM: f32 = 100.0;
pub const CAMERA_PATH: [(f32, f32); 29] = [
    (-86.0, 185.0),
    (5036.0, 185.0),
    (5508.0, 269.0),
    (6280.0, 378.0),
    (7094.0, 473.0),
    (7729.0, 478.0),
    (8285.0, 466.0),
    (8826.0, 469.0),
    (9607.0, 263.0),
    (10039.0, 147.0),
    (10909.0, 269.0),
    (11515.0, 161.0),
    (12160.0, 221.0),
    (12743.0, 358.0),
    (13389.0, 366.0),
    (14372.0, 412.0),
    (15098.0, 512.0),
    (15785.0, 506.0),
    (17704.0, 418.0),
    (18402.0, 240.0),
    (18578.0, 92.0),
    (19824.0, 41.0),
    (20341.0, -56.0),
    (20907.0, 11.0),
    (21707.0, 8.0),
    (22413.0, -42.0),
    (23017.0, -42.0),
    (23408.0, -28.0),
    (24229.0, -36.0),
];
/// LevelPit.extraOffset / forceMultiplier.
pub const PIT_EXTRA_OFFSET: f32 = 0.0;
pub const PIT_FORCE_MULT: f32 = 1.0;
/// PlatformingLevelExit (posicion, _exitDistance, onCompleteWaitTime).
pub const EXIT_X: f32 = 23817.0;
pub const EXIT_Y: f32 = 40.0;
pub const EXIT_DISTANCE: f32 = 500.0;
pub const EXIT_WAIT: f32 = 2.0;
/// LevelCoin ordenadas por x (PlatformingLevel.Start ordena LevelCoinsIDs por xPos).
pub const COINS: [(f32, f32); 5] = [
    (3183.093, 505.19),
    (8637.0, 653.0),
    (13025.0, 713.0),
    (16991.234, 802.0),
    (22082.0, -13.0),
];
pub const MOVERS: [Mover; 6] = [
    Mover { ox: 8125.0, oy: 554.0, p0: (0.0, 0.0), p1: (0.0, 0.0), speed: 50.0, going_up: false, delay: 0.0 },
    Mover { ox: 22077.0, oy: -317.0, p0: (0.0, 50.0), p1: (0.0, -50.0), speed: 50.0, going_up: true, delay: 0.0 },
    Mover { ox: 11829.0, oy: -120.0, p0: (0.0, 80.0), p1: (0.0, -50.0), speed: 50.0, going_up: true, delay: 0.0 },
    Mover { ox: 20623.0, oy: -345.0, p0: (0.0, 50.0), p1: (0.0, -50.0), speed: 200.0, going_up: true, delay: 0.0 },
    Mover { ox: 3188.0, oy: 257.0, p0: (200.0, 0.0), p1: (-200.0, 0.0), speed: 200.0, going_up: false, delay: 0.0 },
    Mover { ox: 21273.0, oy: -250.0, p0: (0.0, 50.0), p1: (0.0, -50.0), speed: 50.0, going_up: true, delay: 0.0 },
];
/// Transform de la PlatformingLevelPlatformSag hija de cada mover, relativo a su origen (BossCapture la graba).
pub const MOVER_PLAT: [(f32, f32); 6] = [
    (0.0, -0.1),
    (0.0, 23.1),
    (0.0, -0.2),
    (0.0, 23.9),
    (0.0, 0.0),
    (0.0, 24.0),
];
/// TreePlatformingLevelMosquito (posicion de escena, YPositionUp, returnTime, reappearDelay, type, disparo arriba,
/// LevelPlatform hija relativa al mosquito).
pub const MOSQS: [Mosq; 0] = [
];
/// PlatformingLevelPitMoveTrigger: rectangulo (x0, y0, x1, y1) y LevelPit.ExtraOffset que pone.
pub const PIT_TRIGGERS: [PitTrigger; 0] = [
];
/// Colliders (suelo, pared, techo) de ForestPlatformingLevelAcornMaker: Die() apaga todos sus Collider2D.
pub const ACORN_MAKER_COLS: [i16; 3] = [97, 98, 99];
/// Transforms locales (raiz -> LevelPlatform) de cada plataforma; COL_CHAIN = (inicio, niveles, nivel movil o 255).
/// El nivel movil es el GameObject del PlatformingLevelMovingPlatform: su posicion sale del mover en cada cuadro.
pub const CHAIN: [Tr; 42] = [
    Tr { x: 20920.0, y: -415.0, rot: 8.718609877173673, sx: 1.0, sy: 1.0 },
    Tr { x: 27.0, y: 282.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17003.586, y: 169.32605, rot: 2.969789772851533, sx: 1.0006475, sy: 1.0 },
    Tr { x: 1.0, y: 329.0, rot: 0.8199942838541996, sx: 1.0, sy: 1.0 },
    Tr { x: 9181.0, y: 267.0, rot: -14.141198066453475, sx: 1.0, sy: 1.0 },
    Tr { x: 13019.0, y: 208.0, rot: 0.11497752226267845, sx: 1.0, sy: 1.0 },
    Tr { x: 22791.0, y: -200.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -48.0, y: 294.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 3159.0, y: -11.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 24.0, y: 62.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14014.0, y: 242.0, rot: 2.0443895796219596, sx: 1.0, sy: 1.0 },
    Tr { x: -6.0, y: 55.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 5561.0, y: -83.6, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -39.0, y: 237.4, rot: -1.1783256622138312, sx: 1.0, sy: 1.0 },
    Tr { x: 21601.0, y: -413.0, rot: -8.464203962574905, sx: 1.0, sy: 1.0 },
    Tr { x: 33.0, y: 277.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 23456.0, y: -313.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -66.0, y: 248.0, rot: 1.2335286853418215, sx: 1.0, sy: 1.0 },
    Tr { x: 22694.0, y: -422.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -1.0, y: 213.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10684.0, y: 115.0, rot: 13.62492779954295, sx: 1.0, sy: 1.0 },
    Tr { x: 20300.0, y: -511.0, rot: -2.8729452305228858, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 282.0, rot: -3.8527145967800323, sx: 1.0, sy: 1.0 },
    Tr { x: 11293.0, y: -207.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 82.0, y: 291.0, rot: -2.5053724352830598, sx: 1.0, sy: 1.0 },
    Tr { x: 5217.0, y: 13.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -21.0, y: 46.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 16331.0, y: -126.43574, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -320.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7385.0, y: 372.0, rot: -3.0715824027209035, sx: 1.0, sy: 1.0 },
    Tr { x: 8125.0, y: 554.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -0.1, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 22077.0, y: -317.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 23.1, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11829.0, y: -120.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -0.2, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 20623.0, y: -345.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 23.9, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 3188.0, y: 257.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 21273.0, y: -250.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 24.0, rot: 0.0, sx: 1.0, sy: 1.0 },
];
pub const COL_CHAIN: [(u16, u8, u8); 135] = [(0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (2, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (4, 1, 255), (5, 1, 255), (6, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (8, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (10, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (12, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (14, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (16, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (18, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (20, 1, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (21, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (23, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (25, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (27, 2, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (29, 1, 255), (0, 0, 255), (30, 2, 0), (32, 2, 0), (34, 2, 0), (36, 2, 0), (38, 2, 0), (40, 2, 0)];
pub const COLLIDERS: [Col; 135] = [
    // low_stump_0003
    Col { kind: GROUND, platform: false, fall_through: false, cx: 4290.2, cy: 10.0, hw: 77.86, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // low_stump_0003
    Col { kind: WALL, platform: false, fall_through: false, cx: 4290.2, cy: -45.0, hw: 77.86, hh: 45.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // low_stump_0003
    Col { kind: CEIL, platform: false, fall_through: false, cx: 4290.2, cy: -100.0, hw: 77.86, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_001/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7114.8674, cy: 294.7357, hw: 60.0, hh: 10.0, rot: -2.5355, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_001/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 7102.923, cy: 25.0, hw: 60.0, hh: 260.0, rot: -2.5355, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_001/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7090.9786, cy: -244.7357, hw: 60.0, hh: 10.0, rot: -2.5355, sx: 1.0, mover: -1, sag: 0.0 },
    // Platform_Chunk_001 (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: false, cx: 20903.9419, cy: -132.1659, hw: 150.0, hh: 25.0, rot: 8.7186, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_001/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 5862.8002, cy: 219.6943, hw: 321.5118, hh: 10.0, rot: 6.8177, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_001/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 5896.0, cy: -58.0, hw: 321.5118, hh: 269.6719, rot: 6.8177, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_001/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 5929.1998, cy: -335.6943, hw: 321.5118, hh: 10.0, rot: 6.8177, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_004_Reverse/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13357.5144, cy: 149.089, hw: 95.0, hh: 10.0, rot: 2.873, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_004_Reverse/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 13373.0, cy: -159.4804, hw: 95.0, hh: 298.9577, rot: 2.873, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_004_Reverse/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13388.4856, cy: -468.0498, hw: 95.0, hh: 10.0, rot: 2.873, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_002 (1)/Collider
    Col { kind: GROUND, platform: true, fall_through: true, cx: 16992.5369, cy: 422.5014, hw: 595.3853, hh: 25.0, rot: 3.7898, sx: 1.0006475, mover: -1, sag: 0.0 },
    // Complex_001/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11315.4042, cy: -84.0837, hw: 220.0, hh: 10.0, rot: -0.4902, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_001/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 11312.0, cy: -482.0, hw: 220.0, hh: 387.9308, rot: -0.4902, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_001/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11308.5958, cy: -879.9163, hw: 220.0, hh: 10.0, rot: -0.4902, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_Dip_001/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10002.9667, cy: -14.792, hw: 277.5, hh: 10.0, rot: 7.8753, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_Dip_001/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 10029.0, cy: -203.0, hw: 277.5, hh: 180.0, rot: 7.8753, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_Dip_001/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10055.0333, cy: -391.208, hw: 277.5, hh: 10.0, rot: 7.8753, sx: 1.0, mover: -1, sag: 0.0 },
    // Collider (2)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 9181.0, cy: 267.0, hw: 460.0, hh: 50.0, rot: -14.1412, sx: 1.0, mover: -1, sag: 0.0 },
    // Collider (4)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 13019.0, cy: 208.0, hw: 425.0, hh: 50.0, rot: 0.115, sx: 1.0, mover: -1, sag: 0.0 },
    // Platform_Chunk_002 (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 22743.0, cy: 94.0, hw: 135.0, hh: 14.0553, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_004 (3)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 23911.0629, cy: -57.2316, hw: 472.1577, hh: 10.0, rot: -1.1573, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_004 (3)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 23903.1, cy: -451.4, hw: 472.1577, hh: 384.2488, rot: -1.1573, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_004 (3)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 23895.1371, cy: -845.5684, hw: 472.1577, hh: 10.0, rot: -1.1573, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003 (2)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19866.357, cy: -139.0191, hw: 78.3446, hh: 10.0, rot: -4.2648, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003 (2)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 19846.0, cy: -412.0, hw: 78.3446, hh: 263.7389, rot: -4.2648, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003 (2)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19825.643, cy: -684.9809, hw: 78.3446, hh: 10.0, rot: -4.2648, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002_Reverse (1)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 5559.6323, cy: 183.1429, hw: 85.1158, hh: 10.0, rot: 7.2993, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002_Reverse (1)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 5599.0, cy: -124.2, hw: 85.1158, hh: 299.854, rot: 7.2993, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002_Reverse (1)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 5638.3677, cy: -431.5429, hw: 85.1158, hh: 10.0, rot: 7.2993, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_001 (1)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 17070.4174, cy: -586.2643, hw: 60.0, hh: 10.0, rot: -2.5355, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_001 (1)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 17058.473, cy: -856.0, hw: 60.0, hh: 260.0, rot: -2.5355, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_001 (1)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 17046.5286, cy: -1125.7357, hw: 60.0, hh: 10.0, rot: -2.5355, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003_Reverse (1)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 16633.3153, cy: -477.3415, hw: 78.3446, hh: 10.0, rot: 7.0684, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003_Reverse (1)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 16667.0, cy: -749.0, hw: 78.3446, hh: 263.7389, rot: 7.0684, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003_Reverse (1)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 16700.6847, cy: -1020.6585, hw: 78.3446, hh: 10.0, rot: 7.0684, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_002/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 12534.8407, cy: 146.3446, hw: 205.0, hh: 10.0, rot: -1.4705, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_002/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 12525.0, cy: -237.0, hw: 205.0, hh: 373.4708, rot: -1.4705, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_002/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 12515.1593, cy: -620.3446, hw: 205.0, hh: 10.0, rot: -1.4705, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002_Reverse/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7695.9854, cy: 279.7527, hw: 100.0, hh: 10.0, rot: 1.8521, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002_Reverse/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 7706.0, cy: -29.9394, hw: 100.0, hh: 299.854, rot: 1.8521, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002_Reverse/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7716.0146, cy: -339.6315, hw: 100.0, hh: 10.0, rot: 1.8521, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_004 (2)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 17823.0, cy: 206.2488, hw: 472.1577, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_004 (2)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 17823.0, cy: -188.0, hw: 472.1577, hh: 384.2488, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_004 (2)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 17823.0, cy: -582.2488, hw: 472.1577, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Platform_003/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 3183.0, cy: 51.0, hw: 178.2474, hh: 17.1849, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_002 (2)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19324.7944, cy: -140.8781, hw: 475.3228, hh: 10.0, rot: 1.122, sx: 0.9742517, mover: -1, sag: 0.0 },
    // Ground_002 (2)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 19330.0852, cy: -411.0263, hw: 475.3228, hh: 260.2, rot: 1.122, sx: 0.9742517, mover: -1, sag: 0.0 },
    // Ground_002 (2)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19335.3761, cy: -681.1744, hw: 475.3228, hh: 10.0, rot: 1.122, sx: 0.9742517, mover: -1, sag: 0.0 },
    // Diagonal_Dip_001/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9721.92, cy: -43.531, hw: 100.0, hh: 10.0, rot: -0.9075, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_Dip_001/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 9718.0, cy: -291.0, hw: 100.0, hh: 237.5, rot: -0.9075, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_Dip_001/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9714.08, cy: -538.469, hw: 100.0, hh: 10.0, rot: -0.9075, sx: 1.0, mover: -1, sag: 0.0 },
    // Platform_001/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 14006.0418, cy: 296.7509, hw: 320.0, hh: 21.2493, rot: 2.0444, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_004/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 1514.0, cy: -106.0, hw: 4000.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_004/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 1514.0, cy: -346.0, hw: 4000.0, hh: 230.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_004/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 1514.0, cy: -586.0, hw: 4000.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002_Reverse (1)/Collider (1)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 5522.0, cy: 153.8, hw: 100.0, hh: 50.0, rot: -1.1783, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8817.6847, cy: 269.6585, hw: 85.0, hh: 10.0, rot: -7.0684, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 8784.0, cy: -2.0, hw: 85.0, hh: 263.7389, rot: -7.0684, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8750.3153, cy: -273.6585, hw: 85.0, hh: 10.0, rot: -7.0684, sx: 1.0, mover: -1, sag: 0.0 },
    // Platform_Chunk_005 (2)/Platform
    Col { kind: GROUND, platform: true, fall_through: false, cx: 21674.4126, cy: -143.8744, hw: 195.0, hh: 25.0, rot: -8.4642, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002_Reverse (2)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18763.2355, cy: -152.27, hw: 90.0, hh: 10.0, rot: 1.6209, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002_Reverse (2)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 18772.0, cy: -462.0, hw: 90.0, hh: 299.854, rot: 1.6209, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002_Reverse (2)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18780.7645, cy: -771.73, hw: 90.0, hh: 10.0, rot: 1.6209, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_004_Reverse (1)/Collider
    Col { kind: GROUND, platform: true, fall_through: false, cx: 23390.0, cy: -65.0, hw: 75.8126, hh: 25.0, rot: 1.2335, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_001 (1)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 16103.3849, cy: 249.8848, hw: 321.5118, hh: 10.0, rot: -8.0956, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_001 (1)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 16064.0, cy: -27.0, hw: 321.5118, hh: 269.6719, rot: -8.0956, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_001 (1)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 16024.6151, cy: -303.8848, hw: 321.5118, hh: 10.0, rot: -8.0956, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_002 (3)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 24825.5838, cy: -45.9806, hw: 475.6306, hh: 10.0, rot: 2.5697, sx: 0.9748825, mover: -1, sag: 0.0 },
    // Ground_002 (3)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 24837.6982, cy: -315.9089, hw: 475.6306, hh: 260.2, rot: 2.5697, sx: 0.9748825, mover: -1, sag: 0.0 },
    // Ground_002 (3)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 24849.8126, cy: -585.8372, hw: 475.6306, hh: 10.0, rot: 2.5697, sx: 0.9748825, mover: -1, sag: 0.0 },
    // Ground_004 (1)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8266.0, cy: 281.2488, hw: 472.1577, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_004 (1)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 8266.0, cy: -113.0, hw: 472.1577, hh: 384.2488, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_004 (1)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8266.0, cy: -507.2488, hw: 472.1577, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_004/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 15108.9856, cy: 260.7624, hw: 75.8126, hh: 10.0, rot: -2.0377, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_004/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 15098.0, cy: -48.0, hw: 75.8126, hh: 298.9577, rot: -2.0377, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_004/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 15087.0144, cy: -356.7624, hw: 75.8126, hh: 10.0, rot: -2.0377, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003_Reverse/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 15701.784, cy: 289.0228, hw: 87.5, hh: 10.0, rot: 4.0464, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003_Reverse/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 15721.1, cy: 15.9663, hw: 87.5, hh: 263.7389, rot: 4.0464, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003_Reverse/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 15740.416, cy: -257.0903, hw: 87.5, hh: 10.0, rot: 4.0464, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_002/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6622.4299, cy: 275.7413, hw: 485.0, hh: 10.0, rot: 2.5697, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_002/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 6634.5443, cy: 5.813, hw: 485.0, hh: 260.2, rot: 2.5697, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_002/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6646.6587, cy: -264.1153, hw: 485.0, hh: 10.0, rot: 2.5697, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_003 (1)/Collider
    Col { kind: GROUND, platform: true, fall_through: false, cx: 22693.0, cy: -209.0, hw: 395.0, hh: 25.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_001/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11068.0, cy: 105.5, hw: 160.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_001/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 11068.0, cy: -247.0, hw: 160.0, hh: 342.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_001/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11068.0, cy: -599.5, hw: 160.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_001_Reverse/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9430.9175, cy: 118.4695, hw: 70.0, hh: 10.0, rot: -3.5924, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_001_Reverse/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 9414.0, cy: -151.0, hw: 70.0, hh: 260.0, rot: -3.5924, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_001_Reverse/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9397.0825, cy: -420.4695, hw: 70.0, hh: 10.0, rot: -3.5924, sx: 1.0, mover: -1, sag: 0.0 },
    // Collider (3)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 10684.0, cy: 115.0, hw: 385.0, hh: 50.0, rot: 13.6249, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_Dip_001/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9737.2493, cy: 49.232, hw: 250.0, hh: 10.0, rot: -15.3357, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_Dip_001/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 9687.0, cy: -134.0, hw: 250.0, hh: 179.9973, rot: -15.3357, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_Dip_001/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9636.7507, cy: -317.232, hw: 250.0, hh: 10.0, rot: -15.3357, sx: 1.0, mover: -1, sag: 0.0 },
    // Platform_Chunk_004 (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: false, cx: 20314.1342, cy: -229.3544, hw: 167.5, hh: 10.0, rot: -6.7257, sx: 1.0, mover: -1, sag: 0.0 },
    // Acorn_Machine
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19413.0, cy: 219.0, hw: 5.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Acorn_Machine
    Col { kind: WALL, platform: false, fall_through: false, cx: 19413.0, cy: 49.0, hw: 5.0, hh: 160.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Acorn_Machine
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19413.0, cy: -121.0, hw: 5.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_001/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11375.0, cy: 84.0, hw: 157.5, hh: 25.0, rot: -2.5054, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003 (1)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18366.1911, cy: 196.036, hw: 85.0, hh: 10.0, rot: -7.0684, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003 (1)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 18318.2, cy: -191.0, hw: 85.0, hh: 380.0, rot: -7.0684, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_003 (1)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18270.2089, cy: -578.036, hw: 85.0, hh: 10.0, rot: -7.0684, sx: 1.0, mover: -1, sag: 0.0 },
    // low_stump_0002
    Col { kind: GROUND, platform: false, fall_through: false, cx: 2100.53, cy: 18.0, hw: 81.21, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // low_stump_0002
    Col { kind: WALL, platform: false, fall_through: false, cx: 2100.53, cy: -37.0, hw: 81.21, hh: 45.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // low_stump_0002
    Col { kind: CEIL, platform: false, fall_through: false, cx: 2100.53, cy: -92.0, hw: 81.21, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_001/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13945.4, cy: 153.75, hw: 506.9, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_001/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 13945.4, cy: -125.0, hw: 506.9, hh: 268.75, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_001/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13945.4, cy: -403.75, hw: 506.9, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Platform_002/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 5196.0, cy: 59.0, hw: 200.0, hh: 20.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_003 (1)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 16896.0, cy: 206.15, hw: 540.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_003 (1)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 16896.0, cy: -72.6, hw: 540.0, hh: 268.75, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Ground_003 (1)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 16896.0, cy: -351.3501, hw: 540.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Platform_Chunk_005 (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 16331.0, cy: -446.4357, hw: 170.1637, hh: 28.1183, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10344.1746, cy: 14.1085, hw: 75.0, hh: 10.0, rot: -7.2993, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 10304.807, cy: -293.2345, hw: 75.0, hh: 299.854, rot: -7.2993, sx: 1.0, mover: -1, sag: 0.0 },
    // Endcap_002/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10265.4394, cy: -600.5774, hw: 75.0, hh: 10.0, rot: -7.2993, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_001/Platform (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11585.2337, cy: -88.4206, hw: 85.0, hh: 10.0, rot: -2.5054, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_001/Platform (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11566.0, cy: -528.0, hw: 85.0, hh: 430.0, rot: -2.5054, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_001/Platform (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11546.7663, cy: -967.5794, hw: 85.0, hh: 10.0, rot: -2.5054, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_002/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 12149.7198, cy: 34.8701, hw: 179.0, hh: 10.0, rot: 1.3191, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_002/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 12161.0, cy: -455.0, hw: 179.0, hh: 480.0, rot: 1.3191, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_002/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 12172.2802, cy: -944.8701, hw: 179.0, hh: 10.0, rot: 1.3191, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_002 (1)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 14686.8509, cy: 207.8591, hw: 360.0, hh: 10.0, rot: 8.7658, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_002 (1)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 14728.0, cy: -59.0, hw: 360.0, hh: 260.013, rot: 8.7658, sx: 1.0, mover: -1, sag: 0.0 },
    // Diagonal_002 (1)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 14769.1491, cy: -325.8591, hw: 360.0, hh: 10.0, rot: 8.7658, sx: 1.0, mover: -1, sag: 0.0 },
    // Collider (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 7385.0, cy: 372.0, hw: 400.0, hh: 50.0, rot: -3.0716, sx: 1.0, mover: -1, sag: 0.0 },
    // Complex_002/Collider_Static
    Col { kind: WALL, platform: false, fall_through: false, cx: 12129.6104, cy: -248.6632, hw: 66.1197, hh: 259.436, rot: 11.1629, sx: 0.3005439, mover: -1, sag: 0.0 },
    // Platform_Floating_003/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.8, hw: 205.645, hh: 25.0, rot: 0.0, sx: 1.0, mover: 0, sag: 10.0 },
    // Platform_Floating_002 (4)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 36.1, hw: 77.5, hh: 22.5, rot: 0.0, sx: 1.0, mover: 1, sag: 10.0 },
    // Platform_Floating_002/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 12.8, hw: 77.5, hh: 22.5, rot: 0.0, sx: 1.0, mover: 2, sag: 10.0 },
    // Platform_Floating_001 (2)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 37.9, hw: 84.525, hh: 22.0, rot: 0.0, sx: 1.0, mover: 3, sag: 10.0 },
    // Platform_Floating_001/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 14.0, hw: 84.525, hh: 22.0, rot: 0.0, sx: 1.0, mover: 4, sag: 10.0 },
    // Platform_Floating_002 (3)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 37.0, hw: 77.5, hh: 22.5, rot: 0.0, sx: 1.0, mover: 5, sag: 10.0 },
];
