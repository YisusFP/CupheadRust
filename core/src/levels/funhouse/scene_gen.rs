// GENERADO por tools/gen_funhouse_scene.py desde scene_level_platforming_2_2F.unity. No editar a mano.
use super::geom::{CEIL, Col, GROUND, WALL};
pub const SPAWN_P1: (f32, f32) = (-460.0, -183.0);
pub const LEVEL_LEFT: f32 = -840.0;
pub const LEVEL_RIGHT: f32 = 31705.0;
pub const LEVEL_BOTTOM: f32 = -700.0;
pub const CAMERA_ZOOM: f32 = 0.811;
pub const CAMERA_MOVE_X: bool = true;
pub const CAMERA_MOVE_Y: bool = false;
pub const CAMERA_STABILIZE_Y: bool = false;
pub const CAMERA_PAD_TOP: f32 = 50.0;
pub const CAMERA_PAD_BOTTOM: f32 = 100.0;
pub const CAMERA_PATH: [(f32, f32); 29] = [
    (-86.0, 145.0),
    (1216.0, 145.0),
    (2316.0, 145.0),
    (3416.0, 145.0),
    (4395.0, 145.0),
    (5202.0, 145.0),
    (5932.0, 145.0),
    (6663.0, 145.0),
    (7174.0, 152.0),
    (7538.0, 108.0),
    (8148.0, 108.0),
    (8548.0, 190.0),
    (8788.0, 190.0),
    (9094.0, 130.0),
    (9865.0, 130.0),
    (10350.0, 140.0),
    (10698.0, 83.0),
    (11057.0, 140.0),
    (11336.0, 140.0),
    (11667.0, 83.0),
    (12113.0, 140.0),
    (12462.0, 114.0),
    (12961.0, 114.0),
    (13435.0, 232.0),
    (13892.0, 232.0),
    (16116.0, 152.0),
    (18328.0, 163.0),
    (20050.0, 90.0),
    (23790.0, 145.0),
];
pub const PIT_EXTRA_OFFSET: f32 = 0.0;
pub const PIT_FORCE_MULT: f32 = 1.0;
pub const EXIT_X: f32 = 24012.8;
pub const EXIT_DISTANCE: f32 = 500.0;
pub const EXIT_WAIT: f32 = 2.0;
pub const COINS: [(f32, f32); 5] = [
    (2777.0, 262.0),
    (7572.0, 79.0),
    (11152.598, 142.047),
    (15871.801, 76.969),
    (19727.807, 125.746),
];
/// PlatformingLevelReverseGravitySwitch: (cx, cy, medio ancho, medio alto, ParrySwitch.coolDown).
pub const SWITCHES: [(f32, f32, f32, f32, f32); 33] = [
    (-100.0, 161.0, 34.295, 47.25, 0.4),
    (714.0, 184.0, 34.295, 47.25, 0.4),
    (1528.0, 161.0, 34.295, 47.25, 0.4),
    (2342.0, 179.0, 34.295, 47.25, 0.4),
    (3156.0, 169.0, 34.295, 47.25, 0.4),
    (3970.0, 169.0, 34.295, 47.25, 0.4),
    (4784.0, 287.0, 34.295, 47.25, 0.4),
    (5397.0, 55.0, 34.295, 47.25, 0.4),
    (7103.0, 166.0, 34.295, 47.25, 0.4),
    (7972.0, 82.0, 34.295, 47.25, 0.4),
    (9008.801, 184.969, 34.295, 47.25, 0.4),
    (9822.801, 95.969, 34.295, 47.25, 0.4),
    (10728.0, 111.969, 34.295, 47.25, 0.4),
    (11450.801, 175.969, 34.295, 47.25, 0.4),
    (12264.801, 117.969, 34.295, 47.25, 0.4),
    (14175.801, 149.969, 34.295, 47.25, 0.4),
    (14665.801, 251.969, 34.295, 47.25, 0.4),
    (15155.801, 154.969, 34.295, 47.25, 0.4),
    (15645.801, 241.969, 34.295, 47.25, 0.4),
    (16135.801, 140.969, 34.295, 47.25, 0.4),
    (16625.8, 260.969, 34.295, 47.25, 0.4),
    (17115.8, 159.969, 34.295, 47.25, 0.4),
    (17605.8, 255.969, 34.295, 47.25, 0.4),
    (18095.8, 154.969, 34.295, 47.25, 0.4),
    (18585.8, 255.969, 34.295, 47.25, 0.4),
    (19075.8, 154.969, 34.295, 47.25, 0.4),
    (19565.8, 265.969, 34.295, 47.25, 0.4),
    (20055.8, 154.969, 34.295, 47.25, 0.4),
    (20545.8, 251.969, 34.295, 47.25, 0.4),
    (21035.8, 149.969, 34.295, 47.25, 0.4),
    (21525.8, 260.969, 34.295, 47.25, 0.4),
    (22384.8, 115.258, 34.295, 47.25, 0.4),
    (22964.8, 195.429, 34.295, 47.25, 0.4),
];
/// FunhousePlatformingLevelMovingFloor: caja y velocidad de la fuerza de suelo.
pub const FLOORS: [(Col, f32); 17] = [
    // Gameplay/PT03/lv2-2_large_platform3 (1)
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 14470.801, cy: 440.4688, hw: 390.0, hh: 32.65, rot: 180.0, sx: 1.0, mover: -1, sag: 0.0 }, -100.0),
    // Gameplay/PT03/lv2-2_large-platform1
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 14552.601, cy: -85.0312, hw: 410.0, hh: 40.7, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 }, 100.0),
    // Gameplay/PT03/lv2-2_single_platform1
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 15298.5199, cy: 347.4916, hw: 265.0, hh: 35.0, rot: -3.275, sx: 1.0, mover: -1, sag: 0.0 }, -100.0),
    // Gameplay/PT03/lv2-2_large-platform2
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 16068.4956, cy: -153.9451, hw: 405.0, hh: 40.0, rot: 176.8913, sx: 1.0, mover: -1, sag: 0.0 }, 100.0),
    // Gameplay/PT03/lv2-2_large-platform1 (1)
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 16130.6012, cy: 404.7291, hw: 410.0, hh: 40.7, rot: -174.4905, sx: 1.0, mover: -1, sag: 0.0 }, 100.0),
    // Gameplay/PT03/lv2-2_large_platform3
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 17164.1018, cy: -84.4863, hw: 390.0, hh: 32.65, rot: 1.4252, sx: 1.0, mover: -1, sag: 0.0 }, -100.0),
    // Gameplay/PT03/lv2-2_large-platform2 (1)
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 17271.5075, cy: 472.8031, hw: 410.0, hh: 40.7, rot: 1.353, sx: 1.0, mover: -1, sag: 0.0 }, -100.0),
    // Gameplay/PT03/lv2-2_single_platform2
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 17945.348, cy: -0.1248, hw: 265.0, hh: 40.0, rot: 1.6526, sx: 1.0, mover: -1, sag: 0.0 }, -100.0),
    // Gameplay/PT03/lv2-2_large-platform1 (2)
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 18305.6, cy: 447.0, hw: 410.0, hh: 40.7, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 }, 100.0),
    // Gameplay/PT03/lv2-2_single_platform1 (2)
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 19108.1777, cy: -55.4256, hw: 272.5, hh: 29.4, rot: 177.0618, sx: 1.0, mover: -1, sag: 0.0 }, 100.0),
    // Gameplay/PT03/lv2-2_large_platform3 (2)
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 19420.8, cy: 347.4688, hw: 395.0, hh: 32.65, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 }, 100.0),
    // Gameplay/PT03/lv2-2_double_platform_middle (2)
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 19914.6, cy: -139.6312, hw: 375.0, hh: 48.55, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 }, 100.0),
    // Gameplay/PT03/lv2-2_single_platform2 (1)
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 20638.2104, cy: 392.8977, hw: 272.5, hh: 29.4, rot: -4.5099, sx: 1.0, mover: -1, sag: 0.0 }, -100.0),
    // Gameplay/PT03/lv2-2_large-platform2 (2)
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 21345.6326, cy: -119.1962, hw: 410.0, hh: 40.7, rot: 5.0599, sx: 1.0, mover: -1, sag: 0.0 }, -100.0),
    // Gameplay/PT03/lv2-2_single_platform1 (1)
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 21711.2478, cy: 397.2315, hw: 265.0, hh: 40.0, rot: -2.398, sx: 1.0, mover: -1, sag: 0.0 }, -100.0),
    // Gameplay/PT03/lv2-2_xlarge-platform1
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 22664.3, cy: 441.4688, hw: 517.5, hh: 62.66, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 }, 100.0),
    // Gameplay/PT03/lv2-2_xlarge_platform2
    (Col { kind: GROUND, platform: false, fall_through: false, cx: 22691.3, cy: -118.5312, hw: 498.375, hh: 62.66, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 }, 100.0),
];
/// Grupo de cada collider: 0 fijo; 1 + 4 * pared + (boca arriba, boca abajo, centro, muerta).
pub const GROUPS: [u8; 323] = [0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 7, 6, 5, 1];
pub const COLLIDERS: [Col; 323] = [
    // Gameplay/PT03/lv2-2_large_platform3 (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 14470.201, cy: 656.4688, hw: 25.0, hh: 10.0, rot: 180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large_platform3 (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 14470.201, cy: 651.9688, hw: 25.0, hh: 14.5, rot: 180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large_platform3 (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 14470.201, cy: 647.4688, hw: 25.0, hh: 10.0, rot: 180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (14)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11236.801, cy: 956.0621, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (14)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11236.801, cy: 698.9688, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (14)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11236.801, cy: 441.8755, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (6)/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13166.3298, cy: -138.4091, hw: 163.9854, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (6)/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 13275.801, cy: -371.0312, hw: 163.9854, hh: 247.0934, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (6)/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13385.2722, cy: -603.6533, hw: 163.9854, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/FunhouseWall1/BLOCKAGE
    Col { kind: GROUND, platform: false, fall_through: false, cx: 5875.0, cy: 251.677, hw: 53.0133, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/FunhouseWall1/BLOCKAGE
    Col { kind: WALL, platform: false, fall_through: false, cx: 5875.0, cy: 166.0, hw: 53.0133, hh: 75.677, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/FunhouseWall1/BLOCKAGE
    Col { kind: CEIL, platform: false, fall_through: false, cx: 5875.0, cy: 80.323, hw: 53.0133, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (7)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11188.282, cy: -90.9379, hw: 90.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (7)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11188.282, cy: -348.0312, hw: 90.0, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (7)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11188.282, cy: -605.1245, hw: 90.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform1 (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 16110.1155, cy: 606.6952, hw: 25.0, hh: 10.0, rot: -174.4905, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform1 (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 16108.6753, cy: 621.6259, hw: 25.0, hh: 5.0, rot: -174.4905, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform1 (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 16107.2351, cy: 636.5566, hw: 25.0, hh: 10.0, rot: -174.4905, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage2 (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 23423.8, cy: 315.8981, hw: 42.485, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage2 (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 23423.8, cy: 161.3, hw: 42.485, hh: 144.5981, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage2 (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 23423.8, cy: 6.7019, hw: 42.485, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (9)/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 12568.801, cy: 947.0621, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (9)/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 12568.801, cy: 689.9688, hw: 362.3685, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (9)/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 12568.801, cy: 432.8755, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1 (3)/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 12275.1488, cy: -139.5533, hw: 115.0, hh: 10.0, rot: -26.4931, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1 (3)/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 12150.801, cy: -389.0312, hw: 115.0, hh: 268.7501, rot: -26.4931, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1 (3)/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 12026.4532, cy: -638.5091, hw: 115.0, hh: 10.0, rot: -26.4931, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (7)/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6633.865, cy: 983.325, hw: 163.9854, hh: 10.0, rot: -25.2, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (7)/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 6524.4, cy: 750.7, hw: 163.9854, hh: 247.0934, rot: -25.2, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (7)/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6414.935, cy: 518.075, hw: 163.9854, hh: 10.0, rot: -25.2, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (5)/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6028.4, cy: 1065.7933, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (5)/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 6028.4, cy: 808.7, hw: 362.3685, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (5)/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6028.4, cy: 551.6067, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (12)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 22669.801, cy: 870.9688, hw: 506.25, hh: 10.0, rot: 0.0, sx: 0.75, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (12)
    Col { kind: WALL, platform: false, fall_through: false, cx: 22669.801, cy: 680.9688, hw: 506.25, hh: 180.0, rot: 0.0, sx: 0.75, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (12)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 22669.801, cy: 490.9688, hw: 506.25, hh: 10.0, rot: 0.0, sx: 0.75, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (7)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13541.801, cy: 1.0621, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (7)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 13541.801, cy: -256.0312, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (7)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13541.801, cy: -513.1245, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (13)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9829.801, cy: 859.0621, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (13)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9829.801, cy: 601.9688, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (13)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9829.801, cy: 344.8755, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (8)/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7549.865, cy: 875.325, hw: 163.9854, hh: 10.0, rot: -25.2, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (8)/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7440.4, cy: 642.7, hw: 163.9854, hh: 247.0934, rot: -25.2, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (8)/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7330.935, cy: 410.075, hw: 163.9854, hh: 10.0, rot: -25.2, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_xlarge_platform2/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 22685.3, cy: -151.5312, hw: 477.8647, hh: 10.0, rot: 180.0, sx: 0.7306875, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_xlarge_platform2/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 22685.3, cy: -353.0312, hw: 477.8647, hh: 191.5, rot: 180.0, sx: 0.7306875, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_xlarge_platform2/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 22685.3, cy: -554.5312, hw: 477.8647, hh: 10.0, rot: 180.0, sx: 0.7306875, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (21)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11024.801, cy: -91.243, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (21)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11024.801, cy: -348.3363, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (21)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11024.801, cy: -605.4297, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (9)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9301.801, cy: 955.0621, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (9)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9301.801, cy: 697.9688, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (9)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9301.801, cy: 440.8755, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (13)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7547.4, cy: 856.7934, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (13)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7547.4, cy: 599.7, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (13)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7547.4, cy: 342.6067, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (5)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11715.801, cy: -188.9379, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (5)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11715.801, cy: -446.0312, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (5)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11715.801, cy: -703.1245, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (6)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 12092.883, cy: -90.0195, hw: 85.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (6)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 12092.883, cy: -347.1128, hw: 85.0, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (6)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 12092.883, cy: -604.2061, hw: 85.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (3)/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9844.2741, cy: 868.59, hw: 139.5663, hh: 10.0, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (3)/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9734.801, cy: 635.9688, hw: 139.5663, hh: 247.0934, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (3)/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9625.3279, cy: 403.3476, hw: 139.5663, hh: 10.0, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (15)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11638.801, cy: 846.0621, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (15)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11638.801, cy: 588.9688, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (15)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11638.801, cy: 331.8755, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform1
    Col { kind: GROUND, platform: false, fall_through: false, cx: 14553.801, cy: -118.0312, hw: 400.0, hh: 10.0, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform1
    Col { kind: WALL, platform: false, fall_through: false, cx: 14553.801, cy: -308.0312, hw: 400.0, hh: 180.0, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform1
    Col { kind: CEIL, platform: false, fall_through: false, cx: 14553.801, cy: -498.0312, hw: 400.0, hh: 10.0, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (11)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19418.801, cy: 755.9688, hw: 382.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (11)
    Col { kind: WALL, platform: false, fall_through: false, cx: 19418.801, cy: 565.9688, hw: 382.5, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (11)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19418.801, cy: 375.9688, hw: 382.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage1 (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 5857.4, cy: 320.5981, hw: 43.665, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage1 (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 5857.4, cy: 166.0, hw: 43.665, hh: 144.5981, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage1 (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 5857.4, cy: 11.4019, hw: 43.665, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (14)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7883.4, cy: 856.7934, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (14)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7883.4, cy: 599.7, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (14)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7883.4, cy: 342.6067, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform2
    Col { kind: GROUND, platform: false, fall_through: false, cx: 16072.0377, cy: -169.8606, hw: 398.65, hh: 10.0, rot: 176.8913, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform2
    Col { kind: WALL, platform: false, fall_through: false, cx: 16061.4356, cy: -365.0729, hw: 398.65, hh: 185.5, rot: 176.8913, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform2
    Col { kind: CEIL, platform: false, fall_through: false, cx: 16050.8335, cy: -560.2852, hw: 398.65, hh: 10.0, rot: 176.8913, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (4)/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 12682.801, cy: -191.9379, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (4)/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 12682.801, cy: -449.0312, hw: 362.3685, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (4)/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 12682.801, cy: -706.1245, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large_platform3
    Col { kind: GROUND, platform: false, fall_through: false, cx: 17165.2239, cy: -105.4649, hw: 382.9, hh: 10.0, rot: 1.4252, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large_platform3
    Col { kind: WALL, platform: false, fall_through: false, cx: 17170.0864, cy: -300.9044, hw: 382.9, hh: 185.5, rot: 1.4252, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large_platform3
    Col { kind: CEIL, platform: false, fall_through: false, cx: 17174.9489, cy: -496.3439, hw: 382.9, hh: 10.0, rot: 1.4252, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 5431.0, cy: -195.0, hw: 650.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 5431.0, cy: -245.0, hw: 650.0, hh: 40.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 5431.0, cy: -295.0, hw: 650.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform1 (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 21711.8544, cy: 411.7188, hw: 257.5, hh: 10.0, rot: -2.398, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform1 (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 21711.6662, cy: 407.2227, hw: 257.5, hh: 14.5, rot: -2.398, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform1 (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 21711.4779, cy: 402.7266, hw: 257.5, hh: 10.0, rot: -2.398, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (10)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13527.801, cy: 1044.0621, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (10)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 13527.801, cy: 786.9688, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (10)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13527.801, cy: 529.8755, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 27415.8, cy: -195.0312, hw: 878.423, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 27415.8, cy: -245.0312, hw: 878.423, hh: 40.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 27415.8, cy: -295.0312, hw: 878.423, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (22)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11798.201, cy: 846.1621, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (22)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11798.201, cy: 589.0688, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (22)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11798.201, cy: 331.9755, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_double_platform_middle (2)/Collider
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19910.0687, cy: -145.7731, hw: 365.8237, hh: 10.0, rot: 174.7426, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_double_platform_middle (2)/Collider
    Col { kind: WALL, platform: false, fall_through: false, cx: 19891.5137, cy: -347.4212, hw: 365.8237, hh: 192.5, rot: 174.7426, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_double_platform_middle (2)/Collider
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19872.9587, cy: -549.0693, hw: 365.8237, hh: 10.0, rot: 174.7426, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (21)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11076.801, cy: 956.0621, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (21)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11076.801, cy: 698.9688, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (21)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11076.801, cy: 441.8755, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8338.5288, cy: -155.3779, hw: 139.5663, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8448.0, cy: -388.0, hw: 139.5663, hh: 247.0934, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8557.4712, cy: -620.6221, hw: 139.5663, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 24186.8, cy: 691.9688, hw: 878.423, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 24186.8, cy: 591.9688, hw: 878.423, hh: 90.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 24186.8, cy: 491.9688, hw: 878.423, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 16088.8032, cy: 805.0166, hw: 402.5, hh: 10.0, rot: 5.7385, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 16107.801, cy: 615.9688, hw: 402.5, hh: 180.0, rot: 5.7385, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 16126.7988, cy: 426.921, hw: 402.5, hh: 10.0, rot: 5.7385, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (2)/Collider (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11375.242, cy: -140.1776, hw: 117.7698, hh: 10.0, rot: -25.6778, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (2)/Collider (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11263.841, cy: -371.8818, hw: 117.7698, hh: 247.0934, rot: -25.6778, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (2)/Collider (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11152.44, cy: -603.5859, hw: 117.7698, hh: 10.0, rot: -25.6778, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (12)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9458.801, cy: 955.0621, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (12)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9458.801, cy: 697.9688, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (12)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9458.801, cy: 440.8755, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (6)/Collider (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10672.6991, cy: 853.1725, hw: 117.7698, hh: 10.0, rot: 25.678, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (6)/Collider (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10784.101, cy: 621.4688, hw: 117.7698, hh: 247.0934, rot: 25.678, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (6)/Collider (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10895.5029, cy: 389.7651, hw: 117.7698, hh: 10.0, rot: 25.678, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (8)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11554.801, cy: -189.1379, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (8)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11554.801, cy: -446.2312, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (8)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11554.801, cy: -703.3246, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 14470.801, cy: 846.9688, hw: 382.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 14470.801, cy: 656.9688, hw: 382.5, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 14470.801, cy: 466.9688, hw: 382.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (19)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10280.801, cy: -94.0665, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (19)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10280.801, cy: -351.1598, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (19)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10280.801, cy: -608.2532, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (18)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9989.801, cy: 859.0621, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (18)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9989.801, cy: 601.9688, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (18)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9989.801, cy: 344.8755, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (1)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8166.2256, cy: -193.9067, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (1)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8166.2256, cy: -451.0, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (1)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8166.2256, cy: -708.0933, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7122.0, cy: -95.9067, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7122.0, cy: -353.0, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7122.0, cy: -610.0933, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (5)/Collider (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9943.3991, cy: 857.6725, hw: 117.7698, hh: 10.0, rot: 25.678, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (5)/Collider (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10054.801, cy: 625.9688, hw: 117.7698, hh: 247.0934, rot: 25.678, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (5)/Collider (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10166.2029, cy: 394.2651, hw: 117.7698, hh: 10.0, rot: 25.678, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6738.1995, cy: -158.4916, hw: 163.9854, hh: 10.0, rot: 23.0838, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 6839.0, cy: -395.0, hw: 163.9854, hh: 247.0934, rot: 23.0838, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6939.8005, cy: -631.5084, hw: 163.9854, hh: 10.0, rot: 23.0838, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (4)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9902.801, cy: -190.9379, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (4)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9902.801, cy: -448.0312, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (4)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9902.801, cy: -705.1245, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1 (5)/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10469.5249, cy: -144.11, hw: 120.0, hh: 10.0, rot: -25.0059, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1 (5)/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10351.694, cy: -396.7312, hw: 120.0, hh: 268.7501, rot: -25.0059, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1 (5)/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10233.8631, cy: -649.3524, hw: 120.0, hh: 10.0, rot: -25.0059, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (20)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10715.801, cy: 854.0621, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (20)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10715.801, cy: 596.9688, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (20)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10715.801, cy: 339.8755, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (8)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7709.4, cy: 856.7934, hw: 100.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (8)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7709.4, cy: 599.7, hw: 100.0, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (8)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7709.4, cy: 342.6067, hw: 100.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_right_endcap2/Collider (9)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13853.801, cy: 1045.0621, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_right_endcap2/Collider (9)
    Col { kind: WALL, platform: false, fall_through: false, cx: 13853.801, cy: 787.9688, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_right_endcap2/Collider (9)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13853.801, cy: 530.8755, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform2 (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 21343.5164, cy: -145.1841, hw: 398.65, hh: 10.0, rot: 5.0599, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform2 (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 21360.7591, cy: -339.9223, hw: 398.65, hh: 185.5, rot: 5.0599, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform2 (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 21378.0018, cy: -534.6604, hw: 398.65, hh: 10.0, rot: 5.0599, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (5)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8704.801, cy: -95.9379, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (5)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8704.801, cy: -353.0312, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (5)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8704.801, cy: -610.1245, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop-001 (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 2643.0, cy: -196.0, hw: 2150.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop-001 (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 2643.0, cy: -246.0, hw: 2150.0, hh: 40.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop-001 (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 2643.0, cy: -296.0, hw: 2150.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (12)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13699.801, cy: 1.0621, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (12)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 13699.801, cy: -256.0312, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (12)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13699.801, cy: -513.1245, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (1)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6960.0, cy: -95.9067, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (1)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 6960.0, cy: -353.0, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (1)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6960.0, cy: -610.0933, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (8)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 17264.6123, cy: 866.9651, hw: 397.5, hh: 10.0, rot: 0.3584, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (8)
    Col { kind: WALL, platform: false, fall_through: false, cx: 17265.801, cy: 676.9688, hw: 397.5, hh: 180.0, rot: 0.3584, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (8)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 17266.9897, cy: 486.9725, hw: 397.5, hh: 10.0, rot: 0.3584, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (6)/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6915.4, cy: 964.7934, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (6)/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 6915.4, cy: 707.7, hw: 362.3685, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (6)/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6915.4, cy: 450.6067, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_start
    Col { kind: GROUND, platform: false, fall_through: false, cx: -321.0, cy: -196.0, hw: 1000.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_start
    Col { kind: WALL, platform: false, fall_through: false, cx: -321.0, cy: -250.0, hw: 1000.0, hh: 44.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_start
    Col { kind: CEIL, platform: false, fall_through: false, cx: -321.0, cy: -304.0, hw: 1000.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1 (2)/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 12939.4538, cy: 980.447, hw: 111.498, hh: 10.0, rot: 26.493, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1 (2)/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 13063.801, cy: 730.9688, hw: 111.498, hh: 268.75, rot: 26.493, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1 (2)/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13188.1482, cy: 481.4906, hw: 111.498, hh: 10.0, rot: 26.493, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform2 (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 17262.2518, cy: 678.3419, hw: 25.0, hh: 10.0, rot: 1.353, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform2 (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 17262.358, cy: 673.8432, hw: 25.0, hh: 14.5, rot: 1.353, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform2 (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 17262.4643, cy: 669.3444, hw: 25.0, hh: 10.0, rot: 1.353, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform2
    Col { kind: GROUND, platform: false, fall_through: false, cx: 17945.7662, cy: -14.6188, hw: 257.5, hh: 10.0, rot: 1.6526, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform2
    Col { kind: WALL, platform: false, fall_through: false, cx: 17945.6364, cy: -10.1206, hw: 257.5, hh: 14.5, rot: 1.6526, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform2
    Col { kind: CEIL, platform: false, fall_through: false, cx: 17945.5066, cy: -5.6225, hw: 257.5, hh: 10.0, rot: 1.6526, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (3)/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9456.801, cy: -190.9379, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (3)/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9456.801, cy: -448.0312, hw: 362.3685, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (3)/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9456.801, cy: -705.1245, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (3)/Collider (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7837.0304, cy: 856.4192, hw: 117.7698, hh: 10.0, rot: 25.67, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (3)/Collider (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7948.4, cy: 624.7, hw: 117.7698, hh: 247.0934, rot: 25.67, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (3)/Collider (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8059.7696, cy: 392.9808, hw: 117.7698, hh: 10.0, rot: 25.67, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7306.2794, cy: -145.5885, hw: 115.0, hh: 10.0, rot: -25.1077, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7188.0, cy: -398.0, hw: 115.0, hh: 268.75, rot: -25.1077, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal1/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7069.7206, cy: -650.4115, hw: 115.0, hh: 10.0, rot: -25.1077, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (6)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9070.801, cy: -191.9379, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (6)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9070.801, cy: -449.0312, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (6)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9070.801, cy: -706.1245, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform1 (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19107.4344, cy: -69.9065, hw: 257.5, hh: 10.0, rot: 177.0618, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform1 (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 19107.6651, cy: -65.4124, hw: 257.5, hh: 14.5, rot: 177.0618, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform1 (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19107.8958, cy: -60.9184, hw: 257.5, hh: 10.0, rot: 177.0618, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (18)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13687.801, cy: 1044.0621, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (18)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 13687.801, cy: 786.9688, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (18)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13687.801, cy: 529.8755, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (19)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10343.801, cy: 960.0621, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (19)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10343.801, cy: 702.9688, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (19)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10343.801, cy: 445.8755, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (7)/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11888.6348, cy: -148.2073, hw: 139.5663, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (7)/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11998.106, cy: -380.8295, hw: 139.5663, hh: 247.0934, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (7)/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 12107.5772, cy: -613.4516, hw: 139.5663, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (23)/Collider (6)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 12155.801, cy: 947.0621, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (23)/Collider (6)
    Col { kind: WALL, platform: false, fall_through: false, cx: 12155.801, cy: 689.9688, hw: 77.7181, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left-endcap2 (23)/Collider (6)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 12155.801, cy: 432.8755, hw: 77.7181, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop-001 (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: -339.0, cy: 630.5, hw: 2150.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop-001 (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: -339.0, cy: 588.0, hw: 2150.0, hh: 32.5, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop-001 (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: -339.0, cy: 545.5, hw: 2150.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop-001
    Col { kind: GROUND, platform: false, fall_through: false, cx: 3933.0, cy: 646.0, hw: 2150.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop-001
    Col { kind: WALL, platform: false, fall_through: false, cx: 3933.0, cy: 596.0, hw: 2150.0, hh: 40.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/lv2-2_main_playable_floor_loop-001
    Col { kind: CEIL, platform: false, fall_through: false, cx: 3933.0, cy: 546.0, hw: 2150.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_xlarge-platform1/Collider (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 22668.8, cy: 613.4688, hw: 18.2672, hh: 10.0, rot: 0.0, sx: 0.7306875, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_xlarge-platform1/Collider (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 22668.8, cy: 614.9688, hw: 18.2672, hh: 8.5, rot: 0.0, sx: 0.7306875, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_xlarge-platform1/Collider (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 22668.8, cy: 616.4688, hw: 18.2672, hh: 10.0, rot: 0.0, sx: 0.7306875, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (8)/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8672.801, cy: 1051.0621, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (8)/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8672.801, cy: 793.9688, hw: 362.3685, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (8)/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8672.801, cy: 536.8755, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (8)/Collider (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8047.0304, cy: 956.4192, hw: 117.7698, hh: 10.0, rot: 25.67, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (8)/Collider (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8158.4, cy: 724.7, hw: 117.7698, hh: 247.0934, rot: 25.67, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (8)/Collider (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8269.7696, cy: 492.9808, hw: 117.7698, hh: 10.0, rot: 25.67, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (10)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18306.801, cy: 867.9688, hw: 404.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (10)
    Col { kind: WALL, platform: false, fall_through: false, cx: 18306.801, cy: 677.9688, hw: 404.5, hh: 180.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_main_playable_platform_grid_left-endcap2/Collider (10)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18306.801, cy: 487.9688, hw: 404.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (16)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13011.801, cy: 947.0621, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (16)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 13011.801, cy: 689.9688, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (16)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13011.801, cy: 432.8755, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform1
    Col { kind: GROUND, platform: false, fall_through: false, cx: 15300.4908, cy: 381.9352, hw: 260.0, hh: 10.0, rot: -3.275, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform1
    Col { kind: WALL, platform: false, fall_through: false, cx: 15300.2338, cy: 377.4426, hw: 260.0, hh: 14.5, rot: -3.275, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform1
    Col { kind: CEIL, platform: false, fall_through: false, cx: 15299.9767, cy: 372.9499, hw: 260.0, hh: 10.0, rot: -3.275, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large_platform3 (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 19420.2, cy: 558.4688, hw: 25.0, hh: 10.0, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large_platform3 (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 19420.2, cy: 553.9688, hw: 25.0, hh: 14.5, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large_platform3 (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 19420.2, cy: 549.4688, hw: 25.0, hh: 10.0, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (6)/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10824.3308, cy: -148.8585, hw: 139.5663, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (6)/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10933.802, cy: -381.4806, hw: 139.5663, hh: 247.0934, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (6)/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11043.2732, cy: -614.1027, hw: 139.5663, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (9)/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 9300.2741, cy: 974.59, hw: 163.9854, hh: 10.0, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (9)/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 9190.801, cy: 741.9688, hw: 163.9854, hh: 247.0934, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (9)/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 9081.3279, cy: 509.3476, hw: 163.9854, hh: 10.0, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (17)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13369.801, cy: 1045.0621, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (17)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 13369.801, cy: 787.9688, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (17)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13369.801, cy: 530.8755, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage1
    Col { kind: GROUND, platform: false, fall_through: false, cx: 5940.0, cy: 251.0, hw: 125.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage1
    Col { kind: WALL, platform: false, fall_through: false, cx: 5940.0, cy: 166.0, hw: 125.0, hh: 75.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage1
    Col { kind: CEIL, platform: false, fall_through: false, cx: 5940.0, cy: 81.0, hw: 125.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (3)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8549.801, cy: -95.9379, hw: 92.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (3)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8549.801, cy: -353.0312, hw: 92.5, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (3)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8549.801, cy: -610.1245, hw: 92.5, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (1)/Collider (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 8888.2652, cy: -143.7004, hw: 120.0, hh: 10.0, rot: -23.6333, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (1)/Collider (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 8785.201, cy: -379.2312, hw: 120.0, hh: 247.0934, rot: -23.6333, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (1)/Collider (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 8682.1368, cy: -614.762, hw: 120.0, hh: 10.0, rot: -23.6333, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 24179.8, cy: -188.0312, hw: 878.423, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 24179.8, cy: -288.0312, hw: 878.423, hh: 90.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 24179.8, cy: -388.0312, hw: 878.423, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (1)/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13338.3298, cy: -57.4091, hw: 139.5663, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (1)/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 13447.801, cy: -290.0312, hw: 139.5663, hh: 247.0934, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (1)/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13557.2722, cy: -522.6533, hw: 139.5663, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 28786.8, cy: -195.0249, hw: 878.423, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 28786.8, cy: -245.0249, hw: 878.423, hh: 40.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 28786.8, cy: -295.0249, hw: 878.423, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 25765.8, cy: -195.0312, hw: 878.423, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 25765.8, cy: -245.0312, hw: 878.423, hh: 40.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT01/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 25765.8, cy: -295.0312, hw: 878.423, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage2
    Col { kind: GROUND, platform: false, fall_through: false, cx: 23509.8, cy: 274.9088, hw: 125.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage2
    Col { kind: WALL, platform: false, fall_through: false, cx: 23509.8, cy: 175.9688, hw: 125.0, hh: 88.94, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/DeadBlockage2
    Col { kind: CEIL, platform: false, fall_through: false, cx: 23509.8, cy: 77.0288, hw: 125.0, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (7)/Collider (3)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11755.3991, cy: 846.6725, hw: 117.7698, hh: 10.0, rot: 25.678, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (7)/Collider (3)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11866.801, cy: 614.9688, hw: 117.7698, hh: 247.0934, rot: 25.678, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal2 (7)/Collider (3)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11978.2029, cy: 383.2651, hw: 117.7698, hh: 10.0, rot: 25.678, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (4)/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 11655.2741, cy: 854.59, hw: 139.5663, hh: 10.0, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (4)/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 11545.801, cy: 621.9688, hw: 139.5663, hh: 247.0934, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (4)/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 11436.3279, cy: 389.3476, hw: 139.5663, hh: 10.0, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (1)/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 7720.0, cy: -194.9067, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (1)/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 7720.0, cy: -452.0, hw: 362.3685, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop (1)/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 7720.0, cy: -709.0933, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (5)/Collider (5)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10075.3298, cy: -151.4091, hw: 139.5663, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (5)/Collider (5)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10184.801, cy: -384.0312, hw: 139.5663, hh: 247.0934, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal4 (5)/Collider (5)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10294.2722, cy: -616.6533, hw: 139.5663, hh: 10.0, rot: 25.2015, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform2 (1)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 20639.3505, cy: 407.3528, hw: 257.5, hh: 10.0, rot: -4.5099, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform2 (1)
    Col { kind: WALL, platform: false, fall_through: false, cx: 20638.9967, cy: 402.8668, hw: 257.5, hh: 14.5, rot: -4.5099, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_single_platform2 (1)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 20638.6429, cy: 398.3807, hw: 257.5, hh: 10.0, rot: -4.5099, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform1 (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 18306.8, cy: 624.5, hw: 25.0, hh: 10.0, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform1 (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 18306.8, cy: 620.0, hw: 25.0, hh: 14.5, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT03/lv2-2_large-platform1 (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 18306.8, cy: 615.5, hw: 25.0, hh: 10.0, rot: -180.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (20)/Collider (7)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10650.801, cy: -189.9379, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (20)/Collider (7)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10650.801, cy: -447.0312, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_left_endcap1 (20)/Collider (7)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10650.801, cy: -704.1245, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (10)/Collider (4)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 10712.2741, cy: 873.59, hw: 163.9854, hh: 10.0, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (10)/Collider (4)
    Col { kind: WALL, platform: false, fall_through: false, cx: 10602.801, cy: 640.9688, hw: 163.9854, hh: 247.0934, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_diagonal3 (10)/Collider (4)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 10493.3279, cy: 408.3476, hw: 163.9854, hh: 10.0, rot: -25.202, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop/Collider (2)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 6304.0986, cy: -194.9067, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop/Collider (2)
    Col { kind: WALL, platform: false, fall_through: false, cx: 6304.0986, cy: -452.0, hw: 362.3685, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_loop/Collider (2)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 6304.0986, cy: -709.0933, hw: 362.3685, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_right_endcap1/Collider (8)
    Col { kind: GROUND, platform: false, fall_through: false, cx: 13856.801, cy: 1.0621, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_right_endcap1/Collider (8)
    Col { kind: WALL, platform: false, fall_through: false, cx: 13856.801, cy: -256.0312, hw: 83.7237, hh: 247.0933, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/PT02/lv2-2_main_playable_platform_grid_right_endcap1/Collider (8)
    Col { kind: CEIL, platform: false, fall_through: false, cx: 13856.801, cy: -513.1245, hw: 83.7237, hh: 10.0, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/FunhouseWall1/BlockageMouthBottom
    Col { kind: WALL, platform: false, fall_through: false, cx: 5893.0, cy: -60.0364, hw: 70.65, hh: 223.085, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/FunhouseWall2/BLOCKAGE
    Col { kind: WALL, platform: false, fall_through: false, cx: 23441.8, cy: 171.0688, hw: 58.18, hh: 108.45, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/FunhouseWall2/BlockageMouthBottom
    Col { kind: WALL, platform: false, fall_through: false, cx: 23477.5324, cy: -100.8586, hw: 95.9531, hh: 259.5162, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/FunhouseWall2/BlockageMouthTop
    Col { kind: WALL, platform: false, fall_through: false, cx: 23509.2793, cy: 399.5123, hw: 126.7568, hh: 161.5977, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
    // Gameplay/Ennemies/FunhouseWall1/BlockageMouthTop
    Col { kind: WALL, platform: false, fall_through: false, cx: 5893.0, cy: 401.7, hw: 70.65, hh: 156.49, rot: 0.0, sx: 1.0, mover: -1, sag: 0.0 },
];
