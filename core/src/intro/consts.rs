// Extraido de intro/mod.rs (sin cambios de logica).

pub const MAX_INTRO_BULLETS: usize = 24;
pub const MAX_INTRO_EX: usize = 4;
pub const MAX_INTRO_VFX: usize = 24;

pub const HOUSE_GROUND_Y: f32 = -240.0;
pub const HOUSE_MIN_X: f32 = -615.0;
pub const HOUSE_MAX_X: f32 = 595.0;
pub const HOUSE_SPAWN_SINGLE_X: f32 = -460.0; // playerOneSingle en scene_level_house_elder_kettle.unity
pub const HOUSE_DLG_INITIAL_PAGES: u8 = 11; // ElderKettle_W0_S1_Initial_Line1_B..11_B
pub const HOUSE_DLG_POTION_PAGE: u8 = 7; // Line8_B: ElderKettleFirstWeapon
pub const HOUSE_DLG_POST_PAGES: u8 = 3; // ElderKettle_W0_S2_PostTutorial_Line1_B..3_B

pub const HOUSE_PROMPT_NONE: u8 = 0;
pub const HOUSE_PROMPT_EXIT: u8 = 1;
pub const HOUSE_PROMPT_TUTORIAL: u8 = 2;
pub const HOUSE_PROMPT_TALK: u8 = 3;

pub const HOUSE_ACT_NONE: u8 = 0;
pub const HOUSE_ACT_EXIT_WORLDMAP: u8 = 1;
pub const HOUSE_ACT_ENTER_TUTORIAL: u8 = 2;

pub const HOUSE_SFX_TALK: u8 = 1 << 0;
pub const HOUSE_SFX_POTION: u8 = 1 << 1;

pub const TUT_GROUND_Y: f32 = -275.0;
pub const TUT_MIN_X: f32 = -640.0;
pub const TUT_MAX_X: f32 = 7610.0;
pub const TUT_SPAWN_SINGLE_X: f32 = -410.0; // playerOneSingle en scene_level_tutorial.unity
pub const TUT_CAM_ZOOM: f32 = 0.811; // camera.zoom en scene_level_tutorial.unity
pub const TUT_CAM_MIN_X: f32 = 59.04; // -460 + 640 * 0.811 (LevelCamera = 59.0)
pub const TUT_CAM_MAX_X: f32 = 7080.96; // 7600 - 640 * 0.811

pub const TUT_TARGET_X: f32 = 3713.0;
pub const TUT_TARGET_Y: f32 = 145.0;
pub const TUT_TARGET_HP: f32 = 20.0;

pub const TUT_SPHERE_POS: [(f32, f32); 3] = [(4115.0, 70.0), (4361.0, 70.0), (4607.0, 70.0)];
pub const TUT_GHOST_X: f32 = 5154.0;
pub const TUT_GHOST_START_Y: f32 = -275.0;
pub const TUT_GHOST_TOP_Y: f32 = 270.0;
pub const TUT_COIN_X: f32 = 6774.7;
pub const TUT_COIN_Y: f32 = 27.4;
pub const TUT_DOOR_X: f32 = 7502.0;

pub const TUT_ACT_NONE: u8 = 0;
pub const TUT_ACT_EXIT_HOUSE: u8 = 1;

pub const TUT_SFX_EXPLODE: u8 = 1 << 0;
pub const TUT_SFX_COIN: u8 = 1 << 1;
pub const TUT_SFX_REVIVE: u8 = 1 << 2;
