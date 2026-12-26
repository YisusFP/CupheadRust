// Extraido de intro/mod.rs (sin cambios de logica).

pub const MAX_INTRO_BULLETS: usize = 24;
pub const MAX_INTRO_EX: usize = 4;
pub const MAX_INTRO_VFX: usize = 24;

pub const HOUSE_GROUND_Y: f32 = -240.0;
pub const HOUSE_MIN_X: f32 = -615.0;
pub const HOUSE_MAX_X: f32 = 595.0;
pub const HOUSE_SPAWN_SINGLE_X: f32 = -460.0; // playerOneSingle en scene_level_house_elder_kettle.unity
pub const HOUSE_TUTORIAL_RADIUS: f32 = 84.09; // interactionDistance de cada zona en scene_level_house_elder_kettle.unity
pub const HOUSE_TALK_RADIUS: f32 = 99.23;
pub const HOUSE_EXIT_RADIUS: f32 = 100.0;
pub const HOUSE_EXIT_RUN_TIME: f32 = 1.0; // HouseLevelExit.go_cr: corre 1 s antes de cargar el mapa
pub const HOUSE_STAGE_EXIT_RUN: u8 = 3; // HouseState._h1 mientras corre hacia la puerta
pub const HOUSE_DLG_INITIAL_PAGES: u8 = 11; // ElderKettle_W0_S1_Initial_Line1_B..11_B
pub const HOUSE_DLG_BOTTLE_PAGE: u8 = 7; // Line8_B: antes manda ElderKettleBottle y Wait 1
pub const HOUSE_DLG_POTION_PAGE: u8 = 8; // Line9_B: antes manda ElderKettleFirstWeapon y Wait 2

// HouseLevel.Start pone la variable ElderKettle_State segun el avance; cada valor es otra conversacion.
pub const HOUSE_TALK_INITIAL: u8 = 0;
pub const HOUSE_TALK_POST: u8 = 1; // ya hablo, falta el tutorial
pub const HOUSE_TALK_TUTORIAL_DONE: u8 = 2;
pub const HOUSE_TALK_SOME_BOSSES: u8 = 3; // mas de un jefe de la isla 1
pub const HOUSE_TALK_ISLE_DONE: u8 = 4;
pub const HOUSE_TALK_COUNT: usize = 5;

/// metadata de cada pagina en dialoguer_data_object (Elderkettle_W1): m mckellen, l laugh, e excitedburst.
pub const HOUSE_TALK_VOICES: [&[u8]; HOUSE_TALK_COUNT] = [b"mmlemelmeme", b"eme", b"ee", b"elee", b"el"];

/// WaitForSeconds(0.5) de housePattern_cr y el primer `yield null` de move_cr.
pub const HOUSE_WALK_DELAY: f32 = 0.5;
/// Entre llegar y la primera frase.
pub const HOUSE_TALK_DELAY: f32 = 2.0 / 60.0;
/// SpeechBubble.waitForFade: 0.07 s de fundido, 0.125 s de la flecha y sus `yield null`.
pub const HOUSE_PAGE_LOCK: f32 = 17.0 / 60.0;
pub const HOUSE_BOTTLE_LOCK: f32 = 62.0 / 60.0; // Wait 1
pub const HOUSE_POTION_LOCK: f32 = 122.0 / 60.0; // Wait 2
pub const HOUSE_REVEAL_AT: f32 = 7.0 / 60.0; // bottle_sound_cr: 0.1 s
pub const HOUSE_POTION_AT: f32 = 9.0 / 60.0; // power_up_cr: 0.15 s
pub const HOUSE_POWER_UP_LEN: f32 = 69.0 / 24.0; // anim_player_powerup
pub const HOUSE_DIALOGUE_X: f32 = 217.8; // playerOneDialoguePosition
pub const HOUSE_CAM_SPAN: f32 = 40.0; // bounds de camara 680 - media pantalla
pub const HOUSE_LEVEL_HALF_W: f32 = 640.0;

pub const HOUSE_STAGE_TALK: u8 = 0;
pub const HOUSE_STAGE_WAIT: u8 = 1;
pub const HOUSE_STAGE_WALK: u8 = 2;
pub const HOUSE_STAGE_ARRIVED: u8 = 4;

// Clips del Animator "Elder Kettle" y su duracion en cuadros a 24 por segundo.
pub const HOUSE_EK_IDLE: u8 = 0;
pub const HOUSE_EK_TALK_A: u8 = 1;
pub const HOUSE_EK_TALK_B: u8 = 2;
pub const HOUSE_EK_AB: u8 = 3;
pub const HOUSE_EK_BA: u8 = 4;
pub const HOUSE_EK_BOTTLE: u8 = 5;
pub const HOUSE_EK_BOIL: u8 = 6;
pub const HOUSE_EK_DRINK: u8 = 7;
pub const HOUSE_EK_FRAMES: [f32; 8] = [16.0, 40.0, 46.0, 5.0, 5.0, 24.0, 5.0, 15.0];

pub const HOUSE_PROMPT_NONE: u8 = 0;
pub const HOUSE_PROMPT_EXIT: u8 = 1;
pub const HOUSE_PROMPT_TUTORIAL: u8 = 2;
pub const HOUSE_PROMPT_TALK: u8 = 3;

pub const HOUSE_ACT_NONE: u8 = 0;
pub const HOUSE_ACT_EXIT_WORLDMAP: u8 = 1;
pub const HOUSE_ACT_ENTER_TUTORIAL: u8 = 2;

pub const HOUSE_SFX_TALK: u8 = 1 << 0;
pub const HOUSE_SFX_POTION: u8 = 1 << 1; // sfx_potion_poof y player_powerup
pub const HOUSE_SFX_REVEAL: u8 = 1 << 2; // sfx_potion_reveal

pub const HOUSE_VOICE_MCKELLEN: u8 = 0; // y su segunda version en +1
pub const HOUSE_VOICE_LAUGH: u8 = 2;
pub const HOUSE_VOICE_EXCITED: u8 = 4;

pub const TUT_GROUND_Y: f32 = -275.0;
pub const TUT_MIN_X: f32 = -640.0;
pub const TUT_MAX_X: f32 = 7610.0;
pub const TUT_SPAWN_SINGLE_X: f32 = -410.0; // playerOneSingle en scene_level_tutorial.unity
pub const TUT_CAM_ZOOM: f32 = 0.811; // camera.zoom en scene_level_tutorial.unity
pub const TUT_CAM_MIN_X: f32 = 59.04; // -460 + 640 * 0.811 (LevelCamera = 59.0)
pub const TUT_CAM_MAX_X: f32 = 7080.96; // 7600 - 640 * 0.811
/// Medio ancho visible: orthographicSize = 360 / zoom. No es el 640 * zoom con que se acota la camara.
pub const TUT_VIEW_HALF_W: f32 = 640.0 / TUT_CAM_ZOOM;

pub const TUT_TARGET_X: f32 = 3713.0;
pub const TUT_TARGET_Y: f32 = 145.0;
pub const TUT_TARGET_HP: f32 = 20.0;
pub const METER_PER_DAMAGE: f32 = 0.0625; // PlayerStatsManager.OnDealDamage

pub const TUT_SPHERE_POS: [(f32, f32); 3] = [(4115.0, 70.0), (4361.0, 70.0), (4607.0, 70.0)];
pub const TUT_GHOST_X: f32 = 5154.0;
pub const TUT_GHOST_START_Y: f32 = -676.0; // Resurrect (124) + Player_Death (-800)
pub const TUT_GHOST_TOP_Y: f32 = 394.0; // localPosition.y >= 270 bajo Resurrect (124)
pub const TUT_COIN_X: f32 = 6774.7;
pub const TUT_COIN_Y: f32 = 27.4;
pub const TUT_DOOR_X: f32 = 7502.0;
pub const TUT_DOOR_Y: f32 = -175.05; // Door (-275) + interactionPoint (99.95)
pub const TUT_DOOR_RADIUS: f32 = 200.0;

pub const TUT_ACT_NONE: u8 = 0;
pub const TUT_ACT_EXIT_HOUSE: u8 = 1;

pub const TUT_SFX_EXPLODE: u8 = 1 << 0;
pub const TUT_SFX_COIN: u8 = 1 << 1;
pub const TUT_SFX_REVIVE: u8 = 1 << 2;
