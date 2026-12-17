// GENERADO por tools/gen_forest_scene.py desde scene_level_platforming_1_2F.unity. No editar a mano.
use super::geom::{Col, Mosq, Mover, PitTrigger, Tr, CEIL, GROUND, WALL};

pub const SPAWN_P1: (f32, f32) = (-520.0, -358.0); // spawns.playerOneSingle
/// Level.bounds (left, right, top, bottom); solo bottom esta habilitado.
pub const LEVEL_LEFT: f32 = -840.0;
pub const LEVEL_RIGHT: f32 = 21500.0;
pub const LEVEL_BOTTOM: f32 = -700.0;
pub const LEVEL_BOTTOM_ENABLED: bool = true;
pub const CAMERA_ZOOM: f32 = 0.811;
pub const CAMERA_MOVE_X: bool = true;
pub const CAMERA_MOVE_Y: bool = true;
/// stabilizeY / stabilizePaddingTop / stabilizePaddingBottom (CupheadLevelCamera.UpdatePath).
pub const CAMERA_STABILIZE_Y: bool = true;
pub const CAMERA_PAD_TOP: f32 = -50.0;
pub const CAMERA_PAD_BOTTOM: f32 = 330.0;
pub const CAMERA_PATH: [(f32, f32); 11] = [
    (-86.0, -8.0),
    (705.0, -81.0),
    (10082.0, 1396.0),
    (10424.0, 1832.0),
    (10701.0, 2377.0),
    (10823.0, 3651.0),
    (10818.0, 5694.0),
    (11923.0, 5699.0),
    (15111.0, 5678.0),
    (15701.0, 5723.0),
    (19682.0, 5730.0),
];
/// LevelPit.extraOffset / forceMultiplier.
pub const PIT_EXTRA_OFFSET: f32 = 0.0;
pub const PIT_FORCE_MULT: f32 = 1.0;
/// PlatformingLevelExit (posicion, _exitDistance, onCompleteWaitTime).
pub const EXIT_X: f32 = 19761.9997;
pub const EXIT_Y: f32 = 5612.7235;
pub const EXIT_DISTANCE: f32 = 500.0;
pub const EXIT_WAIT: f32 = 2.0;
/// LevelCoin ordenadas por x (PlatformingLevel.Start ordena LevelCoinsIDs por xPos).
pub const COINS: [(f32, f32); 5] = [
    (5089.553, 870.724),
    (10790.253, 1716.024),
    (11302.553, 3893.724),
    (11844.553, 5969.724),
    (16433.553, 5688.724),
];
pub const MOVERS: [Mover; 18] = [
    Mover { ox: 10515.0, oy: 4979.999900000001, p0: (160.0, 0.0), p1: (-160.0, 0.0), speed: 200.0, going_up: true, delay: 0.0 },
    Mover { ox: 11141.9997, oy: 4557.999900000001, p0: (0.0, 0.0), p1: (0.0, -100.0), speed: 200.0, going_up: true, delay: 0.0 },
    Mover { ox: 13852.5527, oy: 5711.7235, p0: (0.0, 140.0), p1: (0.0, -230.0), speed: 200.0, going_up: true, delay: 0.0 },
    Mover { ox: 10618.0, oy: 3195.0, p0: (0.0, 140.0), p1: (0.0, -200.0), speed: 200.0, going_up: true, delay: 0.0 },
    Mover { ox: 10525.0, oy: 4277.999900000001, p0: (180.0, 0.0), p1: (-180.0, 0.0), speed: 200.0, going_up: false, delay: 0.0 },
    Mover { ox: 10694.0, oy: 3990.9999000000003, p0: (0.0, 60.0), p1: (0.0, -60.0), speed: 150.0, going_up: false, delay: 0.0 },
    Mover { ox: 10515.0, oy: 5209.999900000001, p0: (80.0, 0.0), p1: (-80.0, 0.0), speed: 200.0, going_up: true, delay: 0.0 },
    Mover { ox: 16578.5527, oy: 5487.7235, p0: (180.0, 0.0), p1: (-180.0, 0.0), speed: 230.0, going_up: false, delay: 0.0 },
    Mover { ox: 17514.5527, oy: 5601.7235, p0: (-100.0, 0.0), p1: (100.0, 0.0), speed: 200.0, going_up: true, delay: 0.0 },
    Mover { ox: 10328.0, oy: 1699.0, p0: (0.0, 100.0), p1: (0.0, -150.0), speed: 200.0, going_up: true, delay: 0.0 },
    Mover { ox: 12402.5527, oy: 5626.7235, p0: (0.0, 150.0), p1: (0.0, -140.0), speed: 200.0, going_up: true, delay: 0.0 },
    Mover { ox: 13347.5527, oy: 5666.7235, p0: (150.0, 0.0), p1: (-150.0, 0.0), speed: 200.0, going_up: true, delay: 0.0 },
    Mover { ox: 15482.5527, oy: 5484.7235, p0: (120.0, 0.0), p1: (-120.0, 0.0), speed: 200.0, going_up: true, delay: 0.0 },
    Mover { ox: 11151.9997, oy: 2653.0, p0: (100.0, 0.0), p1: (-100.0, 0.0), speed: 200.0, going_up: false, delay: 0.0 },
    Mover { ox: 10515.0, oy: 5439.9999, p0: (160.0, 0.0), p1: (-160.0, 0.0), speed: 200.0, going_up: false, delay: 0.0 },
    Mover { ox: 14915.5527, oy: 5655.7235, p0: (200.0, 0.0), p1: (-200.0, 0.0), speed: 200.0, going_up: false, delay: 0.0 },
    Mover { ox: 11290.9997, oy: 3580.9999000000003, p0: (0.0, 140.0), p1: (0.0, -200.0), speed: 200.0, going_up: false, delay: 0.0 },
    Mover { ox: 10471.0, oy: 2200.0, p0: (150.0, 0.0), p1: (-50.0, 0.0), speed: 200.0, going_up: true, delay: 0.0 },
];
/// Transform de la PlatformingLevelPlatformSag hija de cada mover, relativo a su origen (BossCapture la graba).
pub const MOVER_PLAT: [(f32, f32); 18] = [
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
    (0.0, 0.0),
];
/// TreePlatformingLevelMosquito (posicion de escena, YPositionUp, returnTime, reappearDelay, type, disparo arriba,
/// LevelPlatform hija relativa al mosquito).
pub const MOSQS: [Mosq; 18] = [
    // Gameplay/DragonflyMiniBoss (2)/Platforms/Mosquito
    Mosq { x: 18556.5527, y: 5767.7235, y_up: 0.0, return_time: 3.3, reappear: 1.6, kind: 4, shoots_up: false, shoot_up_time: 0.0, speed: 0.0, plat: (-10.662, 10.8966) },
    // Gameplay/DragonflyMiniBoss (2)/Platforms/Mosquito (1)
    Mosq { x: 18211.5527, y: 5786.7235, y_up: 0.0, return_time: 3.3, reappear: 1.8, kind: 1, shoots_up: false, shoot_up_time: 0.0, speed: 0.0, plat: (-10.662, 10.8966) },
    // Gameplay/DragonflyMiniBoss (2)/Platforms/Mosquito (2)
    Mosq { x: 18276.5527, y: 5473.7235, y_up: 0.0, return_time: 3.0, reappear: 1.6, kind: 6, shoots_up: false, shoot_up_time: 0.0, speed: 0.0, plat: (-10.662, 10.8966) },
    // Gameplay/DragonflyMiniBoss (2)/Platforms/Mosquito (3)
    Mosq { x: 17944.5527, y: 5617.7235, y_up: 0.0, return_time: 3.0, reappear: 1.8, kind: 8, shoots_up: false, shoot_up_time: 0.0, speed: 0.0, plat: (-10.662, 10.8966) },
    // Gameplay/DragonflyMiniBoss (2)/Platforms/Mosquito (4)
    Mosq { x: 18733.5527, y: 5559.7235, y_up: 0.0, return_time: 3.0, reappear: 1.8, kind: 2, shoots_up: false, shoot_up_time: 0.0, speed: 0.0, plat: (-10.662, 10.8966) },
    // Gameplay/Mosquito (14)
    Mosq { x: 12127.5527, y: 5545.7235, y_up: 0.0, return_time: 2.0, reappear: 0.5, kind: 0, shoots_up: true, shoot_up_time: 0.0, speed: 550.0, plat: (-10.662, 10.8966) },
    // Gameplay/Mosquito (15)
    Mosq { x: 12687.5527, y: 5553.7235, y_up: 0.0, return_time: 2.0, reappear: 1.0, kind: 4, shoots_up: true, shoot_up_time: 0.0, speed: 550.0, plat: (-10.662, 10.8966) },
    // Gameplay/Mosquito (16)
    Mosq { x: 12978.5527, y: 5746.7235, y_up: 0.0, return_time: 2.0, reappear: 1.0, kind: 2, shoots_up: true, shoot_up_time: 0.0, speed: 550.0, plat: (-10.662, 9.4) },
    // Gameplay/Mosquito (17)
    Mosq { x: 14097.5527, y: 5788.7235, y_up: 0.0, return_time: 2.0, reappear: 2.0, kind: 6, shoots_up: true, shoot_up_time: 0.0, speed: 600.0, plat: (-10.662, 10.8966) },
    // Gameplay/Mosquito (18)
    Mosq { x: 14268.5527, y: 5478.7235, y_up: 0.0, return_time: 2.0, reappear: 2.0, kind: 5, shoots_up: true, shoot_up_time: 0.0, speed: 600.0, plat: (-10.662, 10.8966) },
    // Gameplay/Mosquito (19)
    Mosq { x: 14419.5527, y: 5767.7235, y_up: 0.0, return_time: 2.0, reappear: 2.0, kind: 2, shoots_up: true, shoot_up_time: 0.0, speed: 600.0, plat: (-10.662, 10.8966) },
    // Gameplay/Mosquito (20)
    Mosq { x: 14580.5527, y: 5386.7235, y_up: 0.0, return_time: 2.0, reappear: 2.0, kind: 1, shoots_up: true, shoot_up_time: 0.0, speed: 600.0, plat: (-10.662, 10.8966) },
    // Gameplay/Mosquito (21)
    Mosq { x: 15837.5527, y: 5625.7235, y_up: 0.0, return_time: 2.0, reappear: 2.0, kind: 0, shoots_up: true, shoot_up_time: 0.0, speed: 650.0, plat: (-10.662, 9.4) },
    // Gameplay/Mosquito (22)
    Mosq { x: 16143.5527, y: 5778.7235, y_up: 0.0, return_time: 2.0, reappear: 2.0, kind: 8, shoots_up: true, shoot_up_time: 0.0, speed: 650.0, plat: (-10.662, 10.8966) },
    // Gameplay/Mosquito (23)
    Mosq { x: 16460.5527, y: 5868.7235, y_up: 0.0, return_time: 2.0, reappear: 2.0, kind: 3, shoots_up: true, shoot_up_time: 0.0, speed: 650.0, plat: (-10.662, 10.8966) },
    // Gameplay/Mosquito (24)
    Mosq { x: 16765.5527, y: 5778.7235, y_up: 0.0, return_time: 2.0, reappear: 2.0, kind: 2, shoots_up: true, shoot_up_time: 0.0, speed: 650.0, plat: (-10.662, 10.8966) },
    // Gameplay/Mosquito (25)
    Mosq { x: 17108.5527, y: 5664.7235, y_up: 0.0, return_time: 2.0, reappear: 2.0, kind: 5, shoots_up: true, shoot_up_time: 0.0, speed: 650.0, plat: (-10.662, 10.8966) },
    // Gameplay/Mosquito (26)
    Mosq { x: 13437.5527, y: 5374.7235, y_up: 0.0, return_time: 2.0, reappear: 2.0, kind: 8, shoots_up: true, shoot_up_time: 0.0, speed: 550.0, plat: (-10.662, 10.8966) },
];
/// PlatformingLevelPitMoveTrigger: rectangulo (x0, y0, x1, y1) y LevelPit.ExtraOffset que pone.
pub const PIT_TRIGGERS: [PitTrigger; 4] = [
    PitTrigger { x0: 9971.0, y0: 1099.123, x1: 10071.0, y1: 2099.123, offset: -220.0 }, // Gameplay/PitMoveTrigger
    PitTrigger { x0: 11831.9997, y0: 5350.9999, x1: 11931.9997, y1: 6350.9999, offset: 0.0 }, // Gameplay/PitMoveTrigger (3)
    PitTrigger { x0: 9772.0, y0: 1099.123, x1: 9872.0, y1: 2099.123, offset: 0.0 }, // Gameplay/PitMoveTrigger (1)
    PitTrigger { x0: 11674.9997, y0: 5350.9999, x1: 11774.9997, y1: 6350.9999, offset: -220.0 }, // Gameplay/PitMoveTrigger (2)
];
/// Colliders (suelo, pared, techo) de ForestPlatformingLevelAcornMaker: Die() apaga todos sus Collider2D.
pub const ACORN_MAKER_COLS: [i16; 0] = [];
/// Transforms locales (raiz -> LevelPlatform) de cada plataforma; COL_CHAIN = (inicio, niveles, nivel movil o 255).
/// El nivel movil es el GameObject del PlatformingLevelMovingPlatform: su posicion sale del mover en cada cuadro.
pub const CHAIN: [Tr; 142] = [
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7753.4473, y: 1549.2765, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -29.0, y: 121.0, rot: -2.3889944102548735, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8212.447, y: 1143.2765, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -143.9, y: 108.8, rot: 4.014859012374315, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8400.353, y: 4112.3125, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -63.0, y: 125.0, rot: 1.708391445443369, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8451.967, y: 1942.2765, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 3.0, y: 115.0, rot: -3.2925367352304153, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8049.4473, y: 663.2765, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -24.0, y: 118.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8400.447, y: 2997.2764, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 43.0, y: 128.0, rot: 2.898958782944214, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7751.4473, y: 2416.2764, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -6.0, y: 173.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7721.4473, y: 3452.2764, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -5.0, y: 132.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7758.4473, y: 3804.2764, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8385.447, y: 3382.2764, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11096.0, y: 4536.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7861.4473, y: 2019.2765, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7768.4473, y: 3102.2764, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7937.4473, y: 2815.2764, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7758.4473, y: 4034.2764, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13822.0, y: 4312.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14758.0, y: 4426.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7571.4473, y: 523.2765, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 9646.0, y: 4451.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10591.0, y: 4491.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12726.0, y: 4309.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8395.447, y: 1477.2765, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7758.4473, y: 4264.2764, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 12159.0, y: 4480.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 8534.447, y: 2405.2764, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 7714.4473, y: 1024.2765, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 15931.0, y: 4490.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -131.0, y: 102.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 15931.0, y: 4490.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -476.0, y: 121.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 15931.0, y: 4490.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -411.0, y: -192.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 15931.0, y: 4490.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: -743.0, y: -48.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 15931.0, y: 4490.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 0.0, y: 0.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 46.0, y: -106.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 9371.0, y: 4370.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 9931.0, y: 4378.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10222.0, y: 4571.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 10.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11341.0, y: 4613.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11512.0, y: 4303.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11663.0, y: 4592.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 11824.0, y: 4211.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13081.0, y: 4450.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 10.0, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13387.0, y: 4603.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 13704.0, y: 4693.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14009.0, y: 4603.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 14352.0, y: 4489.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 2756.5527, y: 1175.7235, rot: 0.0, sx: 1.0, sy: 1.0 },
    Tr { x: 10681.0, y: 4199.0, rot: 0.0, sx: 0.94, sy: 0.94 },
    Tr { x: -11.342529, y: 11.592163, rot: 0.0, sx: 1.0, sy: 1.0 },
];
pub const COL_CHAIN: [(u16, u8, u8); 183] = [(0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 3, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (3, 3, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (6, 3, 255), (9, 3, 255), (12, 3, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (15, 3, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (18, 3, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (21, 3, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (0, 0, 255), (24, 3, 1), (27, 3, 1), (30, 3, 1), (33, 3, 1), (36, 3, 1), (39, 3, 1), (42, 3, 1), (45, 3, 1), (48, 3, 1), (51, 3, 1), (54, 3, 1), (57, 3, 1), (60, 3, 1), (63, 3, 1), (66, 3, 1), (69, 3, 1), (72, 3, 1), (75, 3, 1), (78, 5, 3), (83, 5, 3), (88, 5, 3), (93, 5, 3), (98, 5, 3), (103, 3, 1), (106, 3, 1), (109, 3, 1), (112, 3, 1), (115, 3, 1), (118, 3, 1), (121, 3, 1), (124, 3, 1), (127, 3, 1), (130, 3, 1), (133, 3, 1), (136, 3, 1), (139, 3, 1)];
pub const COLLIDERS: [Col; 183] = [
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11540.0, cy: 6205.9999, hw: 122.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11540.0, cy: 5965.9999, hw: 122.5, hh: 230.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11540.0, cy: 5725.9999, hw: 122.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0004/Collider (3)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 10481.0, cy: 2846.0, hw: 375.0, hh: 25.0, rot: -2.389, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10212.9997, cy: 2848.0, hw: 100.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10212.9997, cy: 2608.0, hw: 100.0, hh: 230.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10212.9997, cy: 2368.0, hw: 100.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 12022.4406, cy: 2655.9058, hw: 100.0, hh: 10.0, rot: -15.8232, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11956.9997, cy: 2425.0, hw: 100.0, hh: 230.0, rot: -15.8232, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11891.5588, cy: 2194.0942, hw: 100.0, hh: 10.0, rot: -15.8232, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 3548.8, cy: 111.7, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 3548.8, cy: -78.3, hw: 25.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 3548.8, cy: -268.3, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10185.0, cy: 4754.9999, hw: 78.3446, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10185.0, cy: 4264.9999, hw: 78.3446, hh: 480.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10185.0, cy: 3774.9999, hw: 78.3446, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11467.0, cy: 5434.9999, hw: 78.3446, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11467.0, cy: 4869.9999, hw: 78.3446, hh: 555.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11467.0, cy: 4304.9999, hw: 78.3446, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 3006.2744, cy: 41.1796, hw: 525.0, hh: 10.0, rot: 7.8143, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 3008.3138, cy: 26.3189, hw: 525.0, hh: 5.0, rot: 7.8143, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 3010.3533, cy: 11.4582, hw: 525.0, hh: 10.0, rot: 7.8143, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (8)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11174.3097, cy: 5380.8969, hw: 43.95, hh: 10.0, rot: 36.172, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (8)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11319.0, cy: 5182.9999, hw: 43.95, hh: 235.15, rot: 36.172, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (8)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11463.6903, cy: 4985.1029, hw: 43.95, hh: 10.0, rot: 36.172, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8894.4204, cy: 945.7765, hw: 190.4, hh: 10.0, rot: 9.9026, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8897.0, cy: 931.0, hw: 190.4, hh: 5.0, rot: 9.9026, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8899.5796, cy: 916.2235, hw: 190.4, hh: 10.0, rot: 9.9026, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0001 (1)/Collider (1)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 10825.0997, cy: 2427.8, hw: 200.0, hh: 23.9, rot: 4.0149, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6578.9369, cy: 587.8574, hw: 545.0, hh: 10.0, rot: 7.9053, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 6581.0, cy: 573.0, hw: 545.0, hh: 5.0, rot: 7.9053, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6583.0631, cy: 558.1426, hw: 545.0, hh: 10.0, rot: 7.9053, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 4807.637, cy: 316.8127, hw: 941.0, hh: 10.0, rot: 9.0639, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 4810.0, cy: 302.0, hw: 941.0, hh: 5.0, rot: 9.0639, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 4812.363, cy: 287.1873, hw: 941.0, hh: 10.0, rot: 9.0639, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10158.0, cy: 6277.9999, hw: 78.3446, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10158.0, cy: 4537.9999, hw: 78.3446, hh: 1730.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10158.0, cy: 2797.9999, hw: 78.3446, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11495.0, cy: 3222.9999, hw: 78.3446, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11495.0, cy: 2732.9999, hw: 78.3446, hh: 480.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11495.0, cy: 2242.9999, hw: 78.3446, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 3878.7, cy: 167.2, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 3878.7, cy: -22.8, hw: 25.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 3878.7, cy: -212.8, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 20429.9997, cy: 5517.9999, hw: 1000.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 20429.9997, cy: 5277.9999, hw: 1000.0, hh: 230.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 20429.9997, cy: 5037.9999, hw: 1000.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (9)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11077.2104, cy: 5356.0746, hw: 56.55, hh: 10.0, rot: 80.9133, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (9)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11259.0, cy: 5326.9999, hw: 56.55, hh: 174.1, rot: 80.9133, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (9)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11440.7896, cy: 5297.9252, hw: 56.55, hh: 10.0, rot: 80.9133, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (10)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11911.3261, cy: 4398.7222, hw: 87.0, hh: 10.0, rot: 10.1084, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (10)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11971.0, cy: 4063.9999, hw: 87.0, hh: 330.0, rot: 10.1084, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (10)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 12030.6739, cy: 3729.2776, hw: 87.0, hh: 10.0, rot: 10.1084, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0005/Collider (7)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 11093.9057, cy: 5413.036, hw: 325.0, hh: 23.9, rot: 1.7084, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0002/Collider (3)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 11211.5197, cy: 3233.0, hw: 338.45, hh: 23.9, rot: -3.2925, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0005 (1)/Collider (7)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 10782.0, cy: 1957.0, hw: 360.0, hh: 23.9, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (8)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6043.8, cy: 511.7, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (8)
    Col { kind: WALL, platform: false, fall_through: false, cx: 6043.8, cy: 321.7, hw: 25.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (8)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6043.8, cy: 131.7, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0005 (1)/Collider (8)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11501.5866, cy: 1228.7966, hw: 299.9999, hh: 10.0, rot: 67.9437, sx: 0.9999998, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0005 (1)/Collider (8)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11585.0, cy: 1195.0, hw: 299.9999, hh: 80.0, rot: 67.9437, sx: 0.9999998, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0005 (1)/Collider (8)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11668.4134, cy: 1161.2034, hw: 299.9999, hh: 10.0, rot: 67.9437, sx: 0.9999998, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (9)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9354.0106, cy: 1736.7754, hw: 414.75, hh: 10.0, rot: 8.5952, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (9)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9356.9997, cy: 1717.0, hw: 414.75, hh: 10.0, rot: 8.5952, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (9)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9359.9888, cy: 1697.2246, hw: 414.75, hh: 10.0, rot: 8.5952, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11348.7481, cy: 5420.7032, hw: 67.77, hh: 10.0, rot: 10.7534, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11411.3464, cy: 5091.0948, hw: 67.77, hh: 325.5, rot: 10.7534, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11473.9447, cy: 4761.4864, hw: 67.77, hh: 10.0, rot: 10.7534, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (8)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 5753.0, cy: 462.0, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (8)
    Col { kind: WALL, platform: false, fall_through: false, cx: 5753.0, cy: 272.0, hw: 25.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/Collider (8)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 5753.0, cy: 82.0, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0004 (1)/Collider (3)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 11199.9997, cy: 4300.9999, hw: 390.0, hh: 25.0, rot: 2.899, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (8)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10671.8218, cy: 1424.1923, hw: 400.0, hh: 10.0, rot: 4.2652, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (8)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10677.3997, cy: 1349.4, hw: 400.0, hh: 65.0, rot: 4.2652, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (8)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10682.9776, cy: 1274.6077, hw: 400.0, hh: 10.0, rot: 4.2652, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (11)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9409.1, cy: 1028.5, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (11)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9409.1, cy: 738.5, hw: 25.0, hh: 280.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (11)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9409.1, cy: 448.5, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0003/Collider (8)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 10502.0, cy: 3764.9999, hw: 338.45, hh: 23.9, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10002.0054, cy: 2092.2352, hw: 414.75, hh: 10.0, rot: 48.5656, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10016.9997, cy: 2079.0, hw: 414.75, hh: 10.0, rot: 48.5656, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10031.994, cy: 2065.7647, hw: 414.75, hh: 10.0, rot: 48.5656, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_bg_entrance-back/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: -253.0, cy: -369.7734, hw: 669.1521, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_bg_entrance-back/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: -253.0, cy: -423.0, hw: 669.1521, hh: 43.2266, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_bg_entrance-back/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: -253.0, cy: -476.2266, hw: 669.1521, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (9)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8712.0, cy: 913.5, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (9)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8712.0, cy: 723.5, hw: 25.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (9)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8712.0, cy: 533.5, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 426.0, cy: 484.0, hw: 150.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 426.0, cy: 294.0, hw: 150.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 426.0, cy: 104.0, hw: 150.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10657.4218, cy: 1434.7923, hw: 400.0, hh: 10.0, rot: 4.2652, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10662.9997, cy: 1360.0, hw: 400.0, hh: 65.0, rot: 4.2652, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10668.5776, cy: 1285.2077, hw: 400.0, hh: 10.0, rot: 4.2652, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 1463.2923, cy: -200.3008, hw: 1150.0, hh: 10.0, rot: 9.2768, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 1493.9211, cy: -387.8158, hw: 1150.0, hh: 180.0, rot: 9.2768, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 1524.5499, cy: -575.3308, hw: 1150.0, hh: 10.0, rot: 9.2768, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19900.229, cy: 5097.9999, hw: 397.328, hh: 0.8684, rot: 90.0, sx: 3.9732804, mover: -1, sag: 0.0 },
    // Gameplay/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 19923.9997, cy: 5097.9999, hw: 397.328, hh: 22.9024, rot: 90.0, sx: 3.9732804, mover: -1, sag: 0.0 },
    // Gameplay/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19947.7704, cy: 5097.9999, hw: 397.328, hh: 0.8684, rot: 90.0, sx: 3.9732804, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11096.7578, cy: 2031.0, hw: 400.0, hh: 10.0, rot: 90.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11149.9997, cy: 2031.0, hw: 400.0, hh: 43.2419, rot: 90.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Turn_wallColliders/Collider (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11203.2416, cy: 2031.0, hw: 400.0, hh: 10.0, rot: 90.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9893.2853, cy: 1150.5327, hw: 500.0, hh: 10.0, rot: 14.3384, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9897.0, cy: 1136.0, hw: 500.0, hh: 5.0, rot: 14.3384, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9900.7147, cy: 1121.4673, hw: 500.0, hh: 10.0, rot: 14.3384, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7206.8258, cy: 675.8416, hw: 300.0, hh: 10.0, rot: 8.3342, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7209.0, cy: 661.0, hw: 300.0, hh: 5.0, rot: 8.3342, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7211.1742, cy: 646.1584, hw: 300.0, hh: 10.0, rot: 8.3342, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7887.4591, cy: 784.7832, hw: 510.0, hh: 10.0, rot: 9.7525, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7890.0, cy: 770.0, hw: 510.0, hh: 5.0, rot: 9.7525, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7892.5409, cy: 755.2168, hw: 510.0, hh: 10.0, rot: 9.7525, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (9)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8411.0, cy: 869.5, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (9)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8411.0, cy: 679.5, hw: 25.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/Collider (9)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8411.0, cy: 489.5, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0005 (1)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10878.0, cy: 1659.0, hw: 300.0, hh: 10.0, rot: 90.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0005 (1)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10968.0, cy: 1659.0, hw: 300.0, hh: 80.0, rot: 90.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0005 (1)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11058.0, cy: 1659.0, hw: 300.0, hh: 10.0, rot: 90.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0001 (1)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11400.9997, cy: 2454.9, hw: 400.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0001 (1)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 11400.9997, cy: 2441.0, hw: 400.0, hh: 3.9, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0001 (1)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11400.9997, cy: 2427.1, hw: 400.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (10)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9104.0, cy: 977.5, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (10)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9104.0, cy: 687.5, hw: 25.0, hh: 280.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/Collider (10)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9104.0, cy: 397.5, hw: 25.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11517.0, cy: 4379.9999, hw: 78.3446, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11517.0, cy: 3789.9999, hw: 78.3446, hh: 580.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0001 (1)/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11517.0, cy: 3199.9999, hw: 78.3446, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_bark-platform_0002 (1)/Collider (3)
    Col { kind: GROUND, platform: true, fall_through: false, cx: 10473.0, cy: 4759.9999, hw: 338.45, hh: 23.9, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0002/Collider (11)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11735.884, cy: 5426.326, hw: 225.32, hh: 10.0, rot: -2.3289, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0002/Collider (11)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11732.0, cy: 5330.8235, hw: 225.32, hh: 85.5814, rot: -2.3289, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_vert-bark-loop_0002/Collider (11)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11728.116, cy: 5235.321, hw: 225.32, hh: 10.0, rot: -2.3289, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/walls (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8749.0, cy: 738.5, hw: 51.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/LogColliders/LogCeiling2
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8005.5527, cy: 1517.7235, hw: 1819.3487, hh: 50.0, rot: 8.439, sx: 3.6386974, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/walls (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 3915.0, cy: -11.5, hw: 51.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/walls (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9076.0, cy: 737.5, hw: 51.0, hh: 238.65, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop (1)/walls (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9441.0, cy: 794.5, hw: 51.0, hh: 238.65, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/LogColliders/LogCeiling1
    Col { kind: CEIL, platform: false, fall_through: false, cx: 4016.5527, cy: 868.7235, hw: 3582.8884, hh: 50.0, rot: 9.351, sx: 7.1657767, mover: -1, sag: 0.0 },
    // Gameplay/LogColliders/LogFloor5
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8912.5527, cy: 893.7235, hw: 190.0, hh: 50.0, rot: 9.9353, sx: 0.38, mover: -1, sag: 0.0 },
    // Gameplay/LogColliders/LogFloor1
    Col { kind: GROUND, platform: false, fall_through: false, cx: 2086.5527, cy: -112.2765, hw: 1486.837, hh: 20.0, rot: 8.3234, sx: 2.973674, mover: -1, sag: 0.0 },
    // Gameplay/LogColliders/LogFloor6
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9961.5527, cy: 1104.7235, hw: 557.0089, hh: 50.0, rot: 12.96, sx: 1.1140177, mover: -1, sag: 0.0 },
    // Gameplay/LogColliders/LogFloor3
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6954.5527, cy: 584.7235, hw: 922.3448, hh: 50.0, rot: 8.288, sx: 1.8446895, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/walls (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8376.0, cy: 686.5, hw: 51.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop/lv1-2_mg_diag-bark-ground-loop/walls
    Col { kind: WALL, platform: false, fall_through: false, cx: 6082.0, cy: 331.5, hw: 51.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/walls (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 3517.0, cy: -74.5, hw: 51.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/LogColliders/LogFloor2
    Col { kind: GROUND, platform: false, fall_through: false, cx: 4817.5527, cy: 300.7235, hw: 950.0, hh: 20.0, rot: 9.0639, sx: 1.9, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_diag-bark-ground-loop (1)/walls
    Col { kind: WALL, platform: false, fall_through: false, cx: 5723.6, cy: 281.7, hw: 51.0, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/LogColliders/LogFloor4
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7506.5527, cy: 663.7235, hw: 922.345, hh: 50.0, rot: 9.9353, sx: 1.84469, mover: -1, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0003 (4)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 86.235, hh: 31.2, rot: 0.0, sx: 1.0, mover: 0, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0003 (2)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 86.235, hh: 31.2, rot: 0.0, sx: 1.0, mover: 1, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0002 (4)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 91.0, hh: 28.585, rot: 0.0, sx: 1.0, mover: 2, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0002 (1)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 91.0, hh: 28.585, rot: 0.0, sx: 1.0, mover: 3, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0002 (2)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 91.0, hh: 28.585, rot: 0.0, sx: 1.0, mover: 4, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0003 (5)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 86.235, hh: 31.2, rot: 0.0, sx: 1.0, mover: 5, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0001 (2)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 91.5, hh: 40.065, rot: 0.0, sx: 1.0, mover: 6, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0002 (5)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 91.0, hh: 28.585, rot: 0.0, sx: 1.0, mover: 7, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0003 (9)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 86.235, hh: 31.2, rot: 0.0, sx: 1.0, mover: 8, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0001 (1)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 91.5, hh: 40.065, rot: 0.0, sx: 1.0, mover: 9, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0001 (3)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 91.5, hh: 40.065, rot: 0.0, sx: 1.0, mover: 10, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0003 (6)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 86.235, hh: 31.2, rot: 0.0, sx: 1.0, mover: 11, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0001 (4)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 91.5, hh: 40.065, rot: 0.0, sx: 1.0, mover: 12, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0002/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 91.0, hh: 28.585, rot: 0.0, sx: 1.0, mover: 13, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0002 (3)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 91.0, hh: 28.585, rot: 0.0, sx: 1.0, mover: 14, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0003 (7)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 86.235, hh: 31.2, rot: 0.0, sx: 1.0, mover: 15, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0003 (1)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 86.235, hh: 31.2, rot: 0.0, sx: 1.0, mover: 16, sag: 0.0 },
    // Gameplay/lv1-2_mg_floating-platform_0003 (3)/Sprite
    Col { kind: GROUND, platform: true, fall_through: true, cx: 0.0, cy: 10.0, hw: 86.235, hh: 31.2, rot: 0.0, sx: 1.0, mover: 17, sag: 0.0 },
    // Gameplay/DragonflyMiniBoss (2)/Platforms/Mosquito/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 18, sag: 0.0 },
    // Gameplay/DragonflyMiniBoss (2)/Platforms/Mosquito (1)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 19, sag: 0.0 },
    // Gameplay/DragonflyMiniBoss (2)/Platforms/Mosquito (2)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 20, sag: 0.0 },
    // Gameplay/DragonflyMiniBoss (2)/Platforms/Mosquito (3)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 21, sag: 0.0 },
    // Gameplay/DragonflyMiniBoss (2)/Platforms/Mosquito (4)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 22, sag: 0.0 },
    // Gameplay/Mosquito (14)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 23, sag: 0.0 },
    // Gameplay/Mosquito (15)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 24, sag: 0.0 },
    // Gameplay/Mosquito (16)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 25, sag: 0.0 },
    // Gameplay/Mosquito (17)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 26, sag: 0.0 },
    // Gameplay/Mosquito (18)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 27, sag: 0.0 },
    // Gameplay/Mosquito (19)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 28, sag: 0.0 },
    // Gameplay/Mosquito (20)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 29, sag: 0.0 },
    // Gameplay/Mosquito (21)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 30, sag: 0.0 },
    // Gameplay/Mosquito (22)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 31, sag: 0.0 },
    // Gameplay/Mosquito (23)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 32, sag: 0.0 },
    // Gameplay/Mosquito (24)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 33, sag: 0.0 },
    // Gameplay/Mosquito (25)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 34, sag: 0.0 },
    // Gameplay/Mosquito (26)/Platform
    Col { kind: GROUND, platform: true, fall_through: true, cx: 11.374, cy: 37.271, hw: 106.5678, hh: 11.0074, rot: 0.0, sx: 0.94, mover: 35, sag: 0.0 },
];
