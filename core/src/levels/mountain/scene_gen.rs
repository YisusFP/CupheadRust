// GENERADO por tools/gen_mountain_scene.py desde scene_level_platforming_3_2F.unity. No editar a mano.
use super::geom::{CEIL, Col, GROUND, Mosq, Mover, PitTrigger, Tr, WALL};

pub const SPAWN_P1: (f32, f32) = (-520.0, 299.0); // spawns.playerOneSingle
/// Level.bounds (left, right, bottom); solo bottom esta habilitado.
pub const LEVEL_LEFT: f32 = -840.0;
pub const LEVEL_RIGHT: f32 = 35000.0;
pub const LEVEL_BOTTOM: f32 = -3405.0;
pub const LEVEL_BOTTOM_ENABLED: bool = true;
pub const CAMERA_ZOOM: f32 = 0.811;
pub const CAMERA_MOVE_X: bool = true;
pub const CAMERA_MOVE_Y: bool = false;
pub const CAMERA_PATH: [(f32, f32); 10] = [
    (-86.0, 145.0),
    (5036.0, 183.0),
    (6075.0, 360.0),
    (8148.0, 331.0),
    (12854.0, 331.0),
    (14198.0, 341.0),
    (16333.0, 320.0),
    (17600.0, 495.0),
    (24480.0, 495.0),
    (33940.0, 495.0),
];
/// LevelPit.extraOffset / forceMultiplier.
pub const PIT_EXTRA_OFFSET: f32 = 0.0;
pub const PIT_FORCE_MULT: f32 = 1.0;
/// PlatformingLevelExit (posicion, _exitDistance, onCompleteWaitTime).
pub const EXIT_X: f32 = 34143.0;
pub const EXIT_DISTANCE: f32 = 200.0;
pub const EXIT_WAIT: f32 = 2.0;
/// LevelCoin ordenadas por x (PlatformingLevel.Start ordena LevelCoinsIDs por xPos).
pub const COINS: [(f32, f32); 5] = [
    (3730.0, 84.0),
    (8184.0, 263.0),
    (12272.0, -1624.0),
    (14350.0, 588.0),
    (26065.0, 449.0),
];
/// pingpong_cr (los primeros N_PINGPONG), luego Scale_Left/Scale_Right de cada balanza y al final ScrollingPieces.
/// En los dos ultimos grupos p0/p1 es el recorrido maximo (lo usa el indice por x), no un path de Unity.
pub const N_PINGPONG: usize = 3;
pub const MV_SCALE: usize = 3;
pub const MV_ELEVATOR: usize = 9;
pub const MOVERS: [Mover; 10] = [
    // Gameplay/Mountains/mg_floating_platform_3
    Mover { ox: 2592.0, oy: -97.0, p0: (150.0, 0.0), p1: (-150.0, 0.0), speed: 125.0, going_up: false, delay: 0.0 },
    // Gameplay/Ruins/mg_floating_platform_2
    Mover { ox: 13998.0, oy: 1615.0, p0: (-150.0, 0.0), p1: (0.0, 0.0), speed: 125.0, going_up: true, delay: 0.0 },
    // Gameplay/Castle/Small_Platform_A (3)
    Mover { ox: 23792.0, oy: 446.0, p0: (5.0, 0.0), p1: (5.0, 0.0), speed: 50.0, going_up: false, delay: 0.0 },
    // Gameplay/Mountains/Scale/Scale_Left
    Mover { ox: 99.0, oy: 433.871, p0: (0.0, -120.0), p1: (0.0, 120.0), speed: 120.0, going_up: false, delay: 0.0 },
    // Gameplay/Mountains/Scale/Scale_Right
    Mover { ox: 728.0, oy: 433.871, p0: (0.0, -120.0), p1: (0.0, 120.0), speed: 120.0, going_up: false, delay: 0.0 },
    // Gameplay/Mountains/Scale (1)/Scale_Left
    Mover { ox: 3717.0, oy: 360.0, p0: (0.0, -120.0), p1: (0.0, 120.0), speed: 120.0, going_up: false, delay: 0.0 },
    // Gameplay/Mountains/Scale (1)/Scale_Right
    Mover { ox: 4334.0, oy: 360.0, p0: (0.0, -120.0), p1: (0.0, 120.0), speed: 120.0, going_up: false, delay: 0.0 },
    // Gameplay/Mountains/Scale (2)/Scale_Left
    Mover { ox: 7201.0, oy: 547.871, p0: (0.0, -130.0), p1: (0.0, 130.0), speed: 120.0, going_up: false, delay: 0.0 },
    // Gameplay/Mountains/Scale (2)/Scale_Right
    Mover { ox: 7678.0, oy: 547.871, p0: (0.0, -130.0), p1: (0.0, 130.0), speed: 120.0, going_up: false, delay: 0.0 },
    // Gameplay/Elevator/ScrollingPieces
    Mover { ox: 12212.0, oy: -2578.0, p0: (0.0, 0.0), p1: (-2549.0, 2670.0), speed: 900.0, going_up: false, delay: 0.0 },
];
/// Sin mosquitos ni PlatformingLevelPitMoveTrigger (los pide el motor compartido).
pub const MOSQS: [Mosq; 0] = [];
pub const PIT_TRIGGERS: [PitTrigger; 0] = [];
/// MountainLevelGiantPlatform: COLLIDERS[FIRST_GIANT..FIRST_GIANT + N_GIANT], ordenadas por x.
pub const FIRST_GIANT: usize = 105;
pub const N_GIANT: usize = 50;
/// invisibleWall del elevador (suelo, pared, techo).
pub const DOOR_COLS: [i16; 3] = [15, 16, 17];
/// Platform (1) de cada MountainPlatformingLevelWall (suelo, pared, techo).
pub const WALL_COLS: [[i16; 3]; 2] = [
    [70, 71, 72],
    [11, 12, 13],
];
/// Transforms locales (raiz -> LevelPlatform); COL_CHAIN = (inicio, niveles, nivel movil o 255).
pub const CHAIN: [Tr; 315] = [
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2788.0, y: -18.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13.9, y: 316.8, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1993.0, y: -283.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -40.0, y: 270.46423, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7554.0, y: 418.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 243.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 113.6001, y: 16.0, rot: 20.153999149809685, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13704.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 413.0, y: 1615.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 3274.0, y: -196.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -0.3, y: 272.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 6567.0, y: -67.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: 288.4, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 498.0, y: 304.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 349.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7001.0, y: 2.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 5.9, y: 315.5, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 4110.0, y: 270.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 343.0, y: 90.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 4110.0, y: 270.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 343.0, y: 90.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 113.6001, y: 16.0, rot: 20.153999149809685, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 498.0, y: 304.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 349.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -117.0, y: 16.0, rot: -20.153888759146188, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 498.0, y: 304.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -280.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 4110.0, y: 270.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 343.0, y: 90.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -117.0, y: 16.0, rot: -20.153888759146188, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2711.0, y: -97.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8084.0, y: 72.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 3.0, y: 304.3, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -394.0, y: -282.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -1.1, y: 273.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 4110.0, y: 270.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -274.0, y: 90.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -117.0, y: 16.0, rot: -20.153887630907864, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2437.0, y: -125.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 4.0, y: 303.1, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7554.0, y: 418.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -234.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 113.6001, y: 16.0, rot: 20.153999149809685, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7554.0, y: 418.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -234.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7554.0, y: 418.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 243.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 5902.0, y: -148.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.1, y: 256.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7554.0, y: 418.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -234.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -117.0, y: 16.0, rot: -20.153887630907864, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1266.0, y: -140.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 284.9276, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 498.0, y: 304.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -280.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 113.6001, y: 16.0, rot: 20.153999149809685, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 4122.0, y: -119.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14.0, y: 317.4, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7554.0, y: 418.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 243.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -117.0, y: 16.0, rot: -20.153888759146188, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 4110.0, y: 270.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -274.0, y: 90.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 113.6001, y: 16.0, rot: 20.153999149809685, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 498.0, y: 304.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 349.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 113.6001, y: 16.0, rot: 20.153999149809685, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 5085.0, y: -283.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 272.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10171.0, y: -46.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2160.0, y: -2532.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -3109.0, y: 2599.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 156.0, y: -479.0, rot: -44.14299350684189, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 520.0, y: -90.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11.5, y: 302.4, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 4110.0, y: 270.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -274.0, y: 90.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 498.0, y: 304.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -280.0, y: 129.87097, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: -397.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -117.0, y: 16.0, rot: -20.153887630907864, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1917.252, y: 215.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2248.0, y: 331.23535, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2907.0684, y: 425.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 3466.496, y: 184.00186, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 3849.3008, y: 308.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 4367.5605, y: 431.35242, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 4503.0137, y: 195.78052, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 4715.0, y: 643.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 5227.8555, y: 185.10764, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 5678.051, y: 361.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 5920.8066, y: 587.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 6262.0, y: 446.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 6599.0, y: 174.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 6891.824, y: 220.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 6952.0, y: 220.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7033.0, y: 409.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7125.75, y: 620.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7907.0, y: 280.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8107.8223, y: 469.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8286.0, y: 624.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8601.1875, y: 257.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8671.0, y: 642.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8981.0, y: 167.45288, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 9189.0, y: 655.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 9371.0, y: 277.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 9758.367, y: 455.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10117.719, y: 684.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10346.0, y: 268.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10495.668, y: 678.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10742.969, y: 300.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10816.0, y: 300.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10956.0, y: 485.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11034.0, y: 485.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11224.0, y: 314.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11326.949, y: 670.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11719.0, y: 452.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11892.16, y: 239.98288, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12194.451, y: 610.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12603.299, y: 776.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12757.453, y: 251.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13260.156, y: 413.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13648.895, y: 490.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13723.0, y: 701.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13790.0, y: 701.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14391.0, y: 229.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14768.0, y: 602.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14777.93, y: 379.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 15176.23, y: 689.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 15216.0, y: 689.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -119.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17649.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 15861.0, y: 324.0, rot: 0.0, sx: 1.0, sy: 1.0 },
];
pub const COL_CHAIN: [(u16, u8, u8); 155] = [(0, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (4, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (8, 6, 3), (0, 0, 255), (0, 0, 255), (0, 0, 255), (14, 3, 2), (14, 3, 2), (17, 4, 255), (21, 4, 255), (25, 5, 3), (30, 4, 255), (34, 5, 3), (39, 6, 3), (0, 0, 255), (0, 0, 255), (0, 0, 255), (45, 6, 3), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (51, 5, 3), (0, 0, 255), (0, 0, 255), (0, 0, 255), (56, 6, 3), (62, 3, 2), (62, 3, 2), (0, 0, 255), (0, 0, 255), (0, 0, 255), (65, 4, 255), (69, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (73, 6, 3), (79, 4, 255), (83, 6, 3), (89, 5, 3), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (94, 5, 3), (99, 4, 255), (103, 6, 3), (109, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (113, 6, 3), (119, 4, 255), (123, 6, 3), (129, 6, 3), (135, 6, 3), (141, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (145, 5, 2), (150, 4, 255), (154, 5, 3), (0, 0, 255), (0, 0, 255), (0, 0, 255), (159, 6, 3), (165, 3, 255), (168, 3, 255), (171, 3, 255), (174, 3, 255), (177, 3, 255), (180, 3, 255), (183, 3, 255), (186, 3, 255), (189, 3, 255), (192, 3, 255), (195, 3, 255), (198, 3, 2), (201, 3, 255), (204, 3, 255), (207, 3, 255), (210, 3, 255), (213, 3, 255), (216, 3, 255), (219, 3, 255), (222, 3, 255), (225, 3, 255), (228, 3, 255), (231, 3, 255), (234, 3, 255), (237, 3, 255), (240, 3, 255), (243, 3, 255), (246, 3, 255), (249, 3, 255), (252, 3, 255), (255, 3, 255), (258, 3, 255), (261, 3, 255), (264, 3, 255), (267, 3, 255), (270, 3, 255), (273, 3, 255), (276, 3, 255), (279, 3, 255), (282, 3, 255), (285, 3, 255), (288, 3, 255), (291, 3, 255), (294, 3, 255), (297, 3, 255), (300, 3, 255), (303, 3, 255), (306, 3, 255), (309, 3, 255), (312, 3, 255)];
pub const COLLIDERS: [Col; 155] = [
    // Gameplay/Mountains/mg_single_platform_3/Platform (6)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 2682.9, cy: 298.8, hw: 107.3365, hh: 9.9987, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_1 (1)/Platform (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 17595.0, cy: 1039.0, hw: 100.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_1 (1)/Platform (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 17595.0, cy: 849.0, hw: 100.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_1 (1)/Platform (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 17595.0, cy: 659.0, hw: 100.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_large_3/Platform (12)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 1834.0, cy: -12.5358, hw: 293.2514, hh: 17.7508, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_3 (2)/Platform (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 15213.6446, cy: 677.9434, hw: 58.2218, hh: 10.0, rot: 4.0729, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_3 (2)/Platform (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 15215.2, cy: 656.1, hw: 58.2218, hh: 11.8987, rot: 4.0729, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_3 (2)/Platform (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 15216.7554, cy: 634.2566, hw: 58.2218, hh: 10.0, rot: 4.0729, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_mossy_ground_start/Platform (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 1462.13, cy: 86.3437, hw: 525.75, hh: 10.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_mossy_ground_start/Platform (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 1462.13, cy: -125.6, hw: 525.75, hh: 201.9437, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_mossy_ground_start/Platform (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 1462.13, cy: -337.5437, hw: 525.75, hh: 10.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Ruins/Mountain Wall/Platform (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 17024.0, cy: 554.0, hw: 95.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Mountain Wall/Platform (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 17024.0, cy: 334.0, hw: 95.0, hh: 210.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Mountain Wall/Platform (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 17024.0, cy: 114.0, hw: 95.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/Scale (2)/Scale_Right/Platform (6)/Platform (4)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 114.6001, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: 20.154, sx: 1.0, mover: 8, sag: 0.0 },
    // Gameplay/ElevatorStatic/ElevatorDoorPlatform (8)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9473.559, cy: 1832.083, hw: 21.8289, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/ElevatorStatic/ElevatorDoorPlatform (8)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9473.559, cy: -39.0, hw: 21.8289, hh: 1861.083, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/ElevatorStatic/ElevatorDoorPlatform (8)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9473.559, cy: -1910.083, hw: 21.8289, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/mg_floating_platform_2
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 30.0, hw: 50.0, hh: 12.5, rot: 0.0, sx: 1.0, mover: 1, sag: 0.0 },
    // Gameplay/Ruins/mg_floating_platform_2
    Col { kind: GROUND, platform: true, fall_through: true, cx: -2.2, cy: 27.3, hw: 98.93, hh: 14.95, rot: 0.0, sx: 1.0, mover: 1, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_medium_2/Platform (15)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 3154.7, cy: 76.0, hw: 190.8106, hh: 17.7508, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_medium_3/Platform (16)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 6449.0, cy: 221.4, hw: 205.1214, hh: 17.7508, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/Scale/Scale_Right/Platform (6)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 1.0, cy: -397.0, hw: 94.1852, hh: 7.9979, rot: 0.0, sx: 1.0, mover: 4, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_1/Platform (4)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 6887.9, cy: 317.5, hw: 110.3648, hh: 9.9987, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/Scale (1)/Scale_Right/Platform (6)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 1.0, cy: -397.0, hw: 94.1852, hh: 7.9979, rot: 0.0, sx: 1.0, mover: 6, sag: 0.0 },
    // Gameplay/Mountains/Scale (1)/Scale_Right/Platform (6)/Platform (4)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 114.6001, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: 20.154, sx: 1.0, mover: 6, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_loop/Platform (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18161.9547, cy: 145.9864, hw: 604.0, hh: 10.0, rot: -0.8, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_loop/Platform (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 18160.0, cy: 6.0, hw: 604.0, hh: 130.0, rot: -0.8, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_loop/Platform (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18158.0453, cy: -133.9864, hw: 604.0, hh: 10.0, rot: -0.8, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/Scale/Scale_Right/Platform (6)/Platform (5)
    Col { kind: GROUND, platform: true, fall_through: false, cx: -116.0, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: -20.1539, sx: 1.0, mover: 4, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_loop (2)/Platform (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 35123.297, cy: 128.0, hw: 482.4191, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_loop (2)/Platform (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 35123.297, cy: -12.0, hw: 482.4191, hh: 130.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_loop (2)/Platform (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 35123.297, cy: -152.0, hw: 482.4191, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Arch_1/Platform (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 2102.7032, cy: 636.7364, hw: 60.6843, hh: 10.0, rot: 4.189, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Arch_1/Platform (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 2104.2, cy: 616.3, hw: 60.6843, hh: 10.4911, rot: 4.189, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Arch_1/Platform (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 2105.6968, cy: 595.8636, hw: 60.6843, hh: 10.0, rot: 4.189, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Arch_3 (3)/Platform (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 1471.6209, cy: 631.5429, hw: 64.5696, hh: 10.0, rot: 4.7943, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Arch_3 (3)/Platform (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 1473.0, cy: 615.1, hw: 64.5696, hh: 6.5007, rot: 4.7943, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Arch_3 (3)/Platform (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 1474.3791, cy: 598.6571, hw: 64.5696, hh: 10.0, rot: 4.7943, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Mountains/Scale/Scale_Left/Platform (1)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 0.0, cy: -397.0, hw: 90.6979, hh: 7.9979, rot: 0.0, sx: 1.0, mover: 3, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/BASE/Platform (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: -3253.0, cy: 2755.0, hw: 575.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/BASE/Platform (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: -3253.0, cy: 1765.0, hw: 575.0, hh: 980.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/BASE/Platform (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: -3253.0, cy: 775.0, hw: 575.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Mountains/Scale (1)/Scale_Right/Platform (6)/Platform (5)
    Col { kind: GROUND, platform: true, fall_through: false, cx: -116.0, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: -20.1539, sx: 1.0, mover: 6, sag: 0.0 },
    // Gameplay/Mountains/mg_floating_platform_3
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 30.0, hw: 100.0, hh: 12.5, rot: 0.0, sx: 1.0, mover: 0, sag: 0.0 },
    // Gameplay/Mountains/mg_floating_platform_3
    Col { kind: GROUND, platform: true, fall_through: true, cx: -2.2, cy: 27.3, hw: 98.93, hh: 14.95, rot: 0.0, sx: 1.0, mover: 0, sag: 0.0 },
    // Gameplay/ElevatorStatic/ElevatorPlatform (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10019.559, cy: 177.3921, hw: 577.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/ElevatorStatic/ElevatorPlatform (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10019.559, cy: -12.6079, hw: 577.5, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/ElevatorStatic/ElevatorPlatform (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10019.559, cy: -202.6079, hw: 577.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_5/Platform (8)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 7968.0, cy: 376.3, hw: 110.0199, hh: 9.9987, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_large_1/Platform (10)
    Col { kind: GROUND, platform: true, fall_through: false, cx: -514.1, cy: -9.0, hw: 327.1759, hh: 17.7508, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_arch_topper/Platform (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 1783.2135, cy: 616.9999, hw: 262.945, hh: 10.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_arch_topper/Platform (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 1783.2135, cy: 607.0, hw: 262.945, hh: 0.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_arch_topper/Platform (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 1783.2135, cy: 597.0, hw: 262.945, hh: 10.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_mossy_ground_start/Platform (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 1066.2159, cy: 96.2486, hw: 50.0, hh: 10.0, rot: -15.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_mossy_ground_start/Platform (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 1066.2159, cy: 96.2486, hw: 50.0, hh: 10.0, rot: -15.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_mossy_ground_start/Platform (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 1066.2159, cy: 96.2486, hw: 50.0, hh: 10.0, rot: -15.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_right_edge/Platform (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18933.0, cy: 139.0, hw: 204.5107, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_right_edge/Platform (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 18933.0, cy: -1.0, hw: 204.5107, hh: 130.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_right_edge/Platform (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18933.0, cy: -141.0, hw: 204.5107, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/mg_mossy_ground_loop (1)/Platform (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 14488.0, cy: 156.4286, hw: 1000.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/mg_mossy_ground_loop (1)/Platform (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 14488.0, cy: -31.0, hw: 1000.0, hh: 177.4286, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/mg_mossy_ground_loop (1)/Platform (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 14488.0, cy: -218.4286, hw: 1000.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/Scale (1)/Scale_Left/Platform (1)/Platform (2)
    Col { kind: GROUND, platform: true, fall_through: false, cx: -117.0, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: -20.1539, sx: 1.0, mover: 5, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_4/Platform (7)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 2322.0, cy: 178.1, hw: 110.0199, hh: 9.9987, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/Scale (2)/Scale_Left/Platform (1)/Platform (3)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 113.6001, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: 20.154, sx: 1.0, mover: 7, sag: 0.0 },
    // Gameplay/Mountains/Scale (2)/Scale_Left/Platform (1)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 0.0, cy: -397.0, hw: 90.6979, hh: 7.9979, rot: 0.0, sx: 1.0, mover: 7, sag: 0.0 },
    // Gameplay/Ruins/mg_mossy_ground_loop (2)/Platform (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 16486.0, cy: 153.705, hw: 1104.8, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/mg_mossy_ground_loop (2)/Platform (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 16486.0, cy: -53.0, hw: 1104.8, hh: 196.705, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/mg_mossy_ground_loop (2)/Platform (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 16486.0, cy: -259.705, hw: 1104.8, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Mountain Wall (1)/Platform (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 3045.0, cy: 507.0, hw: 95.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Mountain Wall (1)/Platform (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 3045.0, cy: 287.0, hw: 95.0, hh: 210.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Mountain Wall (1)/Platform (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 3045.0, cy: 67.0, hw: 95.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Mountains/Scale (2)/Scale_Right/Platform (6)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 1.0, cy: -397.0, hw: 94.1852, hh: 7.9979, rot: 0.0, sx: 1.0, mover: 8, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_large_2/Platform (11)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 5783.1, cy: 108.0, hw: 300.7707, hh: 17.7508, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/Scale (2)/Scale_Left/Platform (1)/Platform (2)
    Col { kind: GROUND, platform: true, fall_through: false, cx: -117.0, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: -20.1539, sx: 1.0, mover: 7, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_medium_1/Platform (14)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 1147.0, cy: 144.9276, hw: 195.7031, hh: 17.7508, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Arch_3/Platform (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 3593.2945, cy: 650.2026, hw: 60.6681, hh: 10.0, rot: 4.4165, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Arch_3/Platform (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 3594.6, cy: 633.3, hw: 60.6681, hh: 6.9529, rot: 4.4165, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/Arch_3/Platform (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 3595.9055, cy: 616.3974, hw: 60.6681, hh: 10.0, rot: 4.4165, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_mossy_ground_loop/Platform (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 2981.9907, cy: 86.5615, hw: 1000.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_mossy_ground_loop/Platform (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 2981.9907, cy: -118.0, hw: 1000.0, hh: 194.5615, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/END/DragUp/mg_mossy_ground_loop/Platform (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 2981.9907, cy: -322.5615, hw: 1000.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_left_edge/Platform (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 33767.0, cy: 127.0, hw: 145.1214, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_left_edge/Platform (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 33767.0, cy: -13.0, hw: 145.1214, hh: 130.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_left_edge/Platform (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 33767.0, cy: -153.0, hw: 145.1214, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_1 (1)/Platform (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 16194.5246, cy: 700.3445, hw: 61.6466, hh: 10.0, rot: 4.339, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_1 (1)/Platform (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 16196.0, cy: 680.9, hw: 61.6466, hh: 9.5004, rot: 4.339, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_1 (1)/Platform (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 16197.4754, cy: 661.4555, hw: 61.6466, hh: 10.0, rot: 4.339, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/Scale/Scale_Left/Platform (1)/Platform (3)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 113.6001, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: 20.154, sx: 1.0, mover: 3, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_2/Platform (5)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 4017.0, cy: 198.4, hw: 107.3365, hh: 9.9987, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/Scale (2)/Scale_Right/Platform (6)/Platform (5)
    Col { kind: GROUND, platform: true, fall_through: false, cx: -116.0, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: -20.1539, sx: 1.0, mover: 8, sag: 0.0 },
    // Gameplay/Mountains/Scale (1)/Scale_Left/Platform (1)/Platform (3)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 113.6001, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: 20.154, sx: 1.0, mover: 5, sag: 0.0 },
    // Gameplay/Mountains/Scale/Scale_Right/Platform (6)/Platform (4)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 114.6001, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: 20.154, sx: 1.0, mover: 4, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_large_4/Platform (13)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 4966.0, cy: -11.0, hw: 366.5643, hh: 17.7508, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_3 (1)/Platform (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 14360.7043, cy: 732.9422, hw: 56.1433, hh: 10.0, rot: 3.5069, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_3 (1)/Platform (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 14362.0, cy: 711.8, hw: 56.1433, hh: 11.1819, rot: 3.5069, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ruins/Arch_3 (1)/Platform (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 14363.2957, cy: 690.6578, hw: 56.1433, hh: 10.0, rot: 3.5069, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Elevator/ScrollingPieces/BASE/Platform (7)
    Col { kind: GROUND, platform: true, fall_through: true, cx: -2953.0, cy: 2120.0, hw: 218.0946, hh: 16.4986, rot: -44.143, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/Mountains/mg_single_platform_6/Platform (9)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 412.5, cy: 212.4, hw: 107.2708, hh: 9.9987, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/Scale (1)/Scale_Left/Platform (1)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 0.0, cy: -397.0, hw: 90.6979, hh: 7.9979, rot: 0.0, sx: 1.0, mover: 5, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_loop (1)/Platform (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 34197.0, cy: 128.0, hw: 482.4191, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_loop (1)/Platform (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 34197.0, cy: -12.0, hw: 482.4191, hh: 130.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/mg_castle_ground_loop (1)/Platform (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 34197.0, cy: -152.0, hw: 482.4191, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Mountains/Scale/Scale_Left/Platform (1)/Platform (2)
    Col { kind: GROUND, platform: true, fall_through: false, cx: -117.0, cy: -381.0, hw: 40.9997, hh: 7.9979, rot: -20.1539, sx: 1.0, mover: 3, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 19366.252, cy: 235.5, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_A (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 19753.6, cy: 351.7353, hw: 88.81, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_E (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 20432.5684, cy: 437.0, hw: 107.4, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_A (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 20944.296, cy: 200.2019, hw: 60.59, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 21308.5008, cy: 328.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_B (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 21873.1605, cy: 451.8524, hw: 103.74, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (2)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 21952.0137, cy: 216.2805, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_A (2)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 22192.8, cy: 659.2, hw: 60.59, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_D (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 22764.7555, cy: 198.6276, hw: 103.265, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_E (2)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 23203.551, cy: 373.0, hw: 107.4, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (3)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 23369.8066, cy: 607.5, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_A (3)
    Col { kind: GROUND, platform: true, fall_through: true, cx: -52.2, cy: 16.2, hw: 60.59, hh: 17.19, rot: 0.0, sx: 1.0, mover: 2, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (4)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 24048.0, cy: 194.5, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (3)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 24351.024, cy: 240.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (4)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 24411.2, cy: 240.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_A (2)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 24538.6, cy: 429.5, hw: 88.81, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_E (3)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 24651.25, cy: 632.0, hw: 107.4, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_A (4)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 25384.8, cy: 296.2, hw: 60.59, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (5)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 25556.8223, cy: 489.5, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (5)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 25745.2, cy: 644.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (6)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 26060.3875, cy: 277.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_B (2)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 26176.6, cy: 662.5, hw: 103.74, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (2)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 26440.2, cy: 187.9529, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_E (5)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 26714.5, cy: 667.0, hw: 107.4, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (6)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 26820.0, cy: 297.5, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_A (3)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 27263.967, cy: 475.5, hw: 88.81, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_A (5)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 27595.519, cy: 700.2, hw: 60.59, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (7)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 27805.2, cy: 288.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_D (2)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 28032.568, cy: 691.52, hw: 103.265, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (7)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 28191.969, cy: 320.5, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (8)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 28265.0, cy: 320.5, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (8)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 28415.2, cy: 505.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (9)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 28493.2, cy: 505.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (9)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 28673.0, cy: 334.5, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_B (3)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 28832.549, cy: 690.5, hw: 103.74, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_C (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 29240.4, cy: 472.5, hw: 100.65, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_A
    Col { kind: GROUND, platform: true, fall_through: true, cx: 29369.96, cy: 256.1829, hw: 60.59, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (10)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 29653.651, cy: 630.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_E (6)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 30128.799, cy: 788.0, hw: 107.4, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_A (4)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 30263.053, cy: 271.5, hw: 88.81, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_A (6)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 30737.956, cy: 429.2, hw: 60.59, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_D (3)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 31185.795, cy: 503.52, hw: 103.265, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (10)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 31172.0, cy: 721.5, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (11)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 31239.0, cy: 721.5, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (11)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 31850.2, cy: 249.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_C (2)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 32289.4, cy: 622.5, hw: 100.65, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Giant_Platform_B (4)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 32283.53, cy: 399.5, hw: 103.74, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (12)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 32635.43, cy: 709.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_B (13)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 32675.2, cy: 709.5, hw: 44.3, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Castle/Small_Platform_C (12)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 33310.0, cy: 344.5, hw: 40.15, hh: 17.19, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
];
