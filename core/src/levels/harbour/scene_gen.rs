// GENERADO por tools/gen_harbour_scene.py desde scene_level_platforming_3_1F.unity. No editar a mano.
use super::geom::{CEIL, Col, GROUND, Mosq, Mover, PitTrigger, Tr, WALL};

pub const SPAWN_P1: (f32, f32) = (-520.0, 0.0); // spawns.playerOneSingle
/// Level.bounds (left, right, bottom); solo bottom esta habilitado.
pub const LEVEL_LEFT: f32 = -840.0;
pub const LEVEL_RIGHT: f32 = 31500.0;
pub const LEVEL_BOTTOM: f32 = -3052.0;
pub const LEVEL_BOTTOM_ENABLED: bool = true;
pub const CAMERA_ZOOM: f32 = 0.811;
pub const CAMERA_MOVE_X: bool = true;
pub const CAMERA_MOVE_Y: bool = false;
pub const CAMERA_PATH: [(f32, f32); 27] = [
    (-86.0, 145.0),
    (3664.0, 111.0),
    (6671.0, -793.0),
    (7687.0, -813.0),
    (10858.0, -806.0),
    (11291.0, -879.0),
    (11807.0, -889.0),
    (12174.0, -831.0),
    (12481.0, -806.0),
    (12890.0, -814.0),
    (13189.0, -881.0),
    (13513.0, -907.0),
    (14000.0, -912.0),
    (14372.0, -947.0),
    (14660.0, -961.0),
    (14915.0, -933.0),
    (15344.0, -914.0),
    (15918.0, -889.0),
    (16356.0, -857.0),
    (16865.0, -874.0),
    (17360.0, -917.0),
    (18004.0, -890.0),
    (18671.0, -895.0),
    (19049.0, -907.0),
    (19792.0, -927.0),
    (21715.0, -990.0),
    (29939.0, -991.0),
];
/// LevelPit.extraOffset / forceMultiplier.
pub const PIT_EXTRA_OFFSET: f32 = 0.0;
pub const PIT_FORCE_MULT: f32 = 1.0;
/// PlatformingLevelExit (posicion, _exitDistance, onCompleteWaitTime).
pub const EXIT_X: f32 = 30105.0;
pub const EXIT_Y: f32 = -1108.0;
pub const EXIT_DISTANCE: f32 = 590.0;
pub const EXIT_WAIT: f32 = 2.0;
/// LevelCoin ordenadas por x (PlatformingLevel.Start ordena LevelCoinsIDs por xPos).
pub const COINS: [(f32, f32); 5] = [
    (4325.0, 205.0),
    (8724.0, -434.0),
    (13166.747, -888.0),
    (18591.0, -1029.0),
    (25452.0, -701.0),
];
/// LevelPlatform que mueven los objetos del puerto (4 tentaculos, 3 cangrejos, cabeza del pulpo): transform de
/// escena y tramo de x que pueden recorrer. Las mueve enemies::step_platforms, no pingpong_cr.
pub const MOVERS: [Mover; 8] = [
    // Gameplay/Octopus/Tentacle_Platform_A/Platform
    Mover { ox: 19768.0, oy: -1177.6781, p0: (0.0, 0.0), p1: (0.0, 0.0), speed: 1.0, going_up: true, delay: 0.0 },
    // Gameplay/Octopus/Tentacle_Platform_B/Platform
    Mover { ox: 20421.0, oy: -1236.0, p0: (0.0, 0.0), p1: (0.0, 0.0), speed: 1.0, going_up: true, delay: 0.0 },
    // Gameplay/Octopus/Tentacle_Platform_C/Platform (1)
    Mover { ox: 21558.0, oy: -1246.1528, p0: (0.0, 0.0), p1: (0.0, 0.0), speed: 1.0, going_up: true, delay: 0.0 },
    // Gameplay/Octopus/Tentacle_Platform_A (1)/Platform
    Mover { ox: 22128.0, oy: -1262.0, p0: (0.0, 0.0), p1: (0.0, 0.0), speed: 1.0, going_up: true, delay: 0.0 },
    // Gameplay/Docks/Crab/Platform
    Mover { ox: 6972.35, oy: -1019.42, p0: (-2500.0, 0.0), p1: (2500.0, 0.0), speed: 1.0, going_up: true, delay: 0.0 },
    // Gameplay/Docks/Crab (2)/Platform
    Mover { ox: 8672.35, oy: -1019.42, p0: (-2500.0, 0.0), p1: (2500.0, 0.0), speed: 1.0, going_up: true, delay: 0.0 },
    // Gameplay/Docks/Crab (3)/Platform
    Mover { ox: 10372.35, oy: -1019.42, p0: (-2500.0, 0.0), p1: (2500.0, 0.0), speed: 1.0, going_up: true, delay: 0.0 },
    // Gameplay/Octopus/OctopusHandler/Octopus/Platform
    Mover { ox: 22951.2051, oy: -1259.92, p0: (-100.0, 0.0), p1: (7000.0, 0.0), speed: 1.0, going_up: true, delay: 0.0 },
];
/// Sin mosquitos ni PlatformingLevelPitMoveTrigger en este nivel (los pide el motor compartido).
pub const MOSQS: [Mosq; 0] = [];
pub const PIT_TRIGGERS: [PitTrigger; 0] = [];
/// Transforms locales (raiz -> LevelPlatform); COL_CHAIN = (inicio, niveles, nivel movil o 255). Las de MOVERS
/// llevan un solo nivel con su escala en mundo.
pub const CHAIN: [Tr; 80] = [
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12356.0, y: -946.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 6.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 6993.3643, y: -1123.6, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -1024.0, y: 50.8, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12808.55, y: -1139.2114, rot: 5.000001626893865, sx: 1.0, sy: 1.0 },
    Tr { x: 3.0, y: 196.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 16598.0, y: -987.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -6.0, y: 5.000305, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -129.0, y: -500.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: 391.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12002.0, y: -935.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 246.0, y: -6.0, rot: -15.485750459241505, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 17363.0, y: -1328.0, rot: -5.000001626893865, sx: 1.0, sy: 1.0 },
    Tr { x: -2.0, y: 203.8, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14172.0, y: -1028.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -211.0, y: 8.0, rot: 15.993460215914476, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13757.0, y: -1035.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -4.0, y: -1.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14172.0, y: -1028.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 42.0, y: -17.0, rot: -10.858560578871012, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11556.0, y: -994.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -6.0, y: 5.000305, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 15372.0, y: -1307.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -18.0, y: 237.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1625.0, y: -500.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 1.0, y: 391.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12002.0, y: -935.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -8.0, y: -27.0, rot: 10.084801285169824, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14500.0, y: -1093.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 6.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13406.0, y: -839.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14941.0, y: -895.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 3443.0, y: 20.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10893.0, y: -882.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 0.9999999800000001, sy: 0.9999999800000001 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 0.92, sy: 0.92 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 0.9999999800000001, sy: 0.9999999800000001 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 0.9999999800000001, sy: 0.9999999800000001 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 0.9559, sy: 0.9559 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 0.9559, sy: 0.9559 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 0.9559, sy: 0.9559 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 0.9936000000000001, sy: 0.9936000000000001 },
];
pub const COL_CHAIN: [(u16, u8, u8); 86] = [(0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (4, 4, 255), (8, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (12, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (16, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (20, 4, 255), (24, 4, 255), (28, 4, 255), (32, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (36, 4, 255), (40, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (44, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (48, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (52, 4, 255), (56, 4, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (60, 3, 255), (63, 3, 255), (66, 3, 255), (69, 3, 255), (72, 1, 0), (73, 1, 0), (74, 1, 0), (75, 1, 0), (76, 1, 0), (77, 1, 0), (78, 1, 0), (79, 1, 0)];
pub const COLLIDERS: [Col; 86] = [
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18567.0, cy: -1110.0, hw: 675.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 18567.0, cy: -1300.0, hw: 675.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18567.0, cy: -1490.0, hw: 675.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_edge/Collider (8)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10039.0, cy: -1062.0, hw: 746.644, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_edge/Collider (8)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10039.0, cy: -1252.0, hw: 746.644, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_edge/Collider (8)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10039.0, cy: -1442.0, hw: 746.644, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (10)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19259.0, cy: -1008.0, hw: 32.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (10)
    Col { kind: WALL, platform: false, fall_through: false, cx: 19259.0, cy: -1248.0, hw: 32.5, hh: 230.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (10)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19259.0, cy: -1488.0, hw: 32.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_platform_small/Collider (3)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 12356.0, cy: -940.0, hw: 175.6823, hh: 20.2482, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_box_platform_0003/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 3441.0, cy: 114.0, hw: 110.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_box_platform_0003/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 3441.0, cy: 24.0, hw: 110.0, hh: 80.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_box_platform_0003/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 3441.0, cy: -66.0, hw: 110.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_box_platform_0001 (2)/Platform
    Col { kind: GROUND, platform: false, fall_through: false, cx: 942.0, cy: 112.4, hw: 100.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_box_platform_0001 (2)/Platform
    Col { kind: WALL, platform: false, fall_through: false, cx: 942.0, cy: 32.4, hw: 100.0, hh: 70.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_box_platform_0001 (2)/Platform
    Col { kind: CEIL, platform: false, fall_through: false, cx: 942.0, cy: -47.6, hw: 100.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_loop/Collider (8)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 5969.3643, cy: -1072.8, hw: 500.0, hh: 20.7197, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_log_0002/Collider (5)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 12794.4561, cy: -943.6958, hw: 84.0473, hh: 20.2482, rot: 5.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_last (1)/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6129.0, cy: -838.0, hw: 315.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_last (1)/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 6129.0, cy: -1028.0, hw: 315.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_last (1)/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6129.0, cy: -1218.0, hw: 315.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_platform_medium_0002 (1)/Collider (3)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 16592.0, cy: -981.9997, hw: 309.8635, hh: 18.2234, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (11)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18668.0, cy: -922.2, hw: 187.65, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (11)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18668.0, cy: -937.2, hw: 187.65, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18810.8, cy: -904.0, hw: 47.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 18810.8, cy: -1044.0, hw: 47.5, hh: 130.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18810.8, cy: -1184.0, hw: 47.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_wall_loop/Collider (5)
    Col { kind: GROUND, platform: true, fall_through: false, cx: -128.0, cy: -109.0, hw: 878.423, hh: 60.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (8)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 17874.0, cy: -1057.0, hw: 35.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (8)
    Col { kind: WALL, platform: false, fall_through: false, cx: 17874.0, cy: -1297.0, hw: 35.0, hh: 230.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (8)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 17874.0, cy: -1537.0, hw: 35.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_ramp-up/Collider (6)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 12248.0, cy: -941.0, hw: 60.0, hh: 30.0, rot: -15.4858, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_log_0001/Collider (4)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 17378.77, cy: -1124.8012, hw: 92.0948, hh: 20.2482, rot: -5.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_ramp_down/Collider (6)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 13961.0, cy: -1020.0, hw: 60.0, hh: 20.0, rot: 15.9935, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_platform_medium_0001 (1)/Collider (2)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 13753.0, cy: -1036.0, hw: 309.8635, hh: 18.2234, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_first/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 4240.0, cy: -262.0, hw: 335.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_first/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 4240.0, cy: -452.0, hw: 335.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_first/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 4240.0, cy: -642.0, hw: 335.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18650.1, cy: -872.8, hw: 219.827, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 18650.1, cy: -888.8, hw: 219.827, hh: 6.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18650.1, cy: -904.8, hw: 219.827, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_ramp_down/Collider (5)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 14214.0, cy: -1045.0, hw: 215.0, hh: 20.0, rot: -10.8586, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_platform_medium_0002/Collider (3)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 11550.0, cy: -988.9997, hw: 309.8635, hh: 18.2234, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_last/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 4884.5986, cy: -465.4841, hw: 312.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_last/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 4884.5986, cy: -655.4841, hw: 312.5, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_last/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 4884.5986, cy: -845.4841, hw: 312.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_wall_final_edge/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 3175.0, cy: -59.0, hw: 736.4107, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_wall_final_edge/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 3175.0, cy: -199.0, hw: 736.4107, hh: 130.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_wall_final_edge/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 3175.0, cy: -339.0, hw: 736.4107, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_loop (1)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8587.0, cy: -1062.0803, hw: 817.0676, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_loop (1)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8587.0, cy: -1072.8, hw: 817.0676, hh: 0.7197, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_loop (1)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8587.0, cy: -1083.5197, hw: 817.0676, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_log_triple/Collider (6)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 15354.0, cy: -1070.0, hw: 119.9756, hh: 20.2482, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18963.3186, cy: -1110.3287, hw: 292.2265, hh: 10.0, rot: 11.6671, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 18968.0, cy: -1133.0, hw: 292.2265, hh: 13.1496, rot: 11.6671, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18972.6814, cy: -1155.6713, hw: 292.2265, hh: 10.0, rot: 11.6671, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_wall_loop (1)/Collider (5)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 1626.0, cy: -109.0, hw: 878.423, hh: 60.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_repeat/Collider (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 5486.0, cy: -648.0, hw: 335.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_repeat/Collider (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 5486.0, cy: -838.0, hw: 335.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Harbor/lv3-1_mg_stone_step_repeat/Collider (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 5486.0, cy: -1028.0, hw: 335.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_loop/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7136.3643, cy: -1062.0803, hw: 650.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_loop/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7136.3643, cy: -1072.8, hw: 650.0, hh: 0.7197, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_loop/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7136.3643, cy: -1083.5197, hw: 650.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv3-1_mg_dock_edge 1/Collider (8)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 30596.0, cy: -1198.8648, hw: 746.644, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv3-1_mg_dock_edge 1/Collider (8)
    Col { kind: WALL, platform: false, fall_through: false, cx: 30596.0, cy: -1567.0, hw: 746.644, hh: 358.1352, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv3-1_mg_dock_edge 1/Collider (8)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 30596.0, cy: -1935.1352, hw: 746.644, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_ramp-up/Collider (5)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 11994.0, cy: -962.0, hw: 215.0, hh: 30.0, rot: 10.0848, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_dock_platform_small (1)/Collider (3)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 14500.0, cy: -1087.0, hw: 175.6823, hh: 20.2482, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/BulletColliders_ceiling
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18652.0, cy: -897.8, hw: 209.5, hh: 35.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/BulletColliders_bow
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19081.0, cy: -1328.0, hw: 284.5, hh: 30.0, rot: 61.2819, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/BulletColliders_frontSlope
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18968.0, cy: -1132.0, hw: 290.9, hh: 30.0, rot: 10.3335, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/BulletColider_side
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18816.3008, cy: -1031.0, hw: 24.2136, hh: 163.2, rot: 5.0, sx: 0.9685457, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/BulletColliders_backSlope
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18310.0, cy: -1196.0, hw: 400.0, hh: 50.0, rot: -1.6545, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_boat_back/BulletColliders_main
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18548.0, cy: -1326.0, hw: 650.0, hh: 147.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Docks/lv3-1_mg_box_platform_0003 (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 13406.0, cy: -747.33, hw: 115.01, hh: 11.46, rot: 0.0, sx: 1.0, mover: -1, sag: 30.0 },
    // Gameplay/Docks/lv3-1_mg_box_platform_0002
    Col { kind: GROUND, platform: true, fall_through: true, cx: 14941.0, cy: -803.6, hw: 110.25, hh: 8.95, rot: 0.0, sx: 1.0, mover: -1, sag: 30.0 },
    // Gameplay/Harbor/lv3-1_mg_box_platform_0003
    Col { kind: GROUND, platform: true, fall_through: true, cx: 3443.0, cy: -1980.0, hw: 115.01, hh: 11.46, rot: 0.0, sx: 1.0, mover: -1, sag: 30.0 },
    // Gameplay/Docks/lv3-1_mg_box_platform_0001 (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: 10893.0, cy: -792.1, hw: 94.45, hh: 11.5, rot: 0.0, sx: 1.0, mover: -1, sag: 30.0 },
    // Gameplay/Octopus/Tentacle_Platform_A/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 20.0, cy: 158.82, hw: 135.03, hh: 13.355, rot: 0.0, sx: 1.0, mover: 0, sag: 0.0 },
    // Gameplay/Octopus/Tentacle_Platform_B/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 20.0284, cy: 153.732, hw: 132.802, hh: 12.374, rot: 0.0, sx: 0.92, mover: 1, sag: 0.0 },
    // Gameplay/Octopus/Tentacle_Platform_C/Platform (1)
    Col { kind: GROUND, platform: true, fall_through: true, cx: -21.8, cy: 152.7, hw: 135.03, hh: 13.355, rot: 0.0, sx: 1.0, mover: 2, sag: 0.0 },
    // Gameplay/Octopus/Tentacle_Platform_A (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 20.0, cy: 158.82, hw: 135.03, hh: 13.355, rot: 0.0, sx: 1.0, mover: 3, sag: 0.0 },
    // Gameplay/Docks/Crab/Platform
    Col { kind: GROUND, platform: true, fall_through: false, cx: 16.8238, cy: 136.8849, hw: 126.131, hh: 14.8164, rot: 0.0, sx: 0.9559, mover: 4, sag: 0.0 },
    // Gameplay/Docks/Crab (2)/Platform
    Col { kind: GROUND, platform: true, fall_through: false, cx: 16.8238, cy: 136.8849, hw: 126.131, hh: 14.8164, rot: 0.0, sx: 0.9559, mover: 5, sag: 0.0 },
    // Gameplay/Docks/Crab (3)/Platform
    Col { kind: GROUND, platform: true, fall_through: false, cx: 16.8238, cy: 136.8849, hw: 126.131, hh: 14.8164, rot: 0.0, sx: 0.9559, mover: 6, sag: 0.0 },
    // Gameplay/Octopus/OctopusHandler/Octopus/Platform
    Col { kind: GROUND, platform: true, fall_through: false, cx: -89.424, cy: 82.6874, hw: 149.04, hh: 18.2922, rot: 0.0, sx: 0.9936, mover: 7, sag: 0.0 },
];
