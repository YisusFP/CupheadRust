// Extraido de menu/mod.rs (sin cambios de logica).

pub const MENU_SCREEN_SPLASH: u8 = 0;
pub const MENU_SCREEN_TITLE: u8 = 1;
pub const MENU_SCREEN_MAIN: u8 = 2;
pub const MENU_SCREEN_SLOTS: u8 = 3;
pub const MENU_SCREEN_PLAYER_SELECT: u8 = 4;
pub const MENU_SCREEN_CONFIRM_DELETE: u8 = 5;
pub const MENU_SCREEN_OPTIONS: u8 = 6;
pub const MENU_SCREEN_OPT_AUDIO: u8 = 7;
pub const MENU_SCREEN_OPT_VISUAL: u8 = 8;
pub const MENU_SCREEN_OPT_CONTROLS: u8 = 9;
pub const MENU_SCREEN_OPT_LANGUAGE: u8 = 10;
pub const MENU_SCREEN_PAUSE: u8 = 11;

pub const MENU_ACT_NONE: u8 = 0;
pub const MENU_ACT_START_NEW_GAME: u8 = 1;
pub const MENU_ACT_CONTINUE_GAME: u8 = 2;
pub const MENU_ACT_QUIT: u8 = 3;
pub const MENU_ACT_APPLY_OPTIONS: u8 = 4;
pub const MENU_ACT_PAUSE_RESUME: u8 = 5;
pub const MENU_ACT_PAUSE_RETRY: u8 = 6;
pub const MENU_ACT_PAUSE_EXIT_MAP: u8 = 7;
pub const MENU_ACT_PAUSE_EXIT_TITLE: u8 = 8;
pub const MENU_ACT_SAVE_SLOTS: u8 = 9;

pub const MENU_SFX_MDHR_STING: u32 = 1 << 0;
pub const MENU_SFX_START_BGM: u32 = 1 << 1;
pub const MENU_SFX_MOVE: u32 = 1 << 2;
pub const MENU_SFX_SELECT: u32 = 1 << 3;
pub const MENU_SFX_CONFIRM: u32 = 1 << 4;
pub const MENU_SFX_BACK: u32 = 1 << 5;
pub const MENU_SFX_LEVEL_SELECT: u32 = 1 << 6;
pub const MENU_SFX_SLOT_MOVE: u32 = 1 << 7;
pub const MENU_SFX_PLAYER_OK: u32 = 1 << 8;
pub const MENU_SFX_LOCKED: u32 = 1 << 9;
pub const MENU_SFX_ALT_BGM: u32 = 1 << 10; // codigo secreto: musica alterna del titulo

pub const FILTER_NONE: u8 = 0;
pub const FILTER_2STRIP: u8 = 1;
pub const FILTER_BW: u8 = 2;

pub const LANG_EN: u8 = 0;
pub const LANG_ES_LA: u8 = 1;
pub const LANG_ES_EU: u8 = 2;

pub const PSEL_NONE: u8 = 0;
pub const PSEL_ZOOM_IN: u8 = 1;
pub const PSEL_ACTIVE: u8 = 2;
pub const PSEL_ZOOM_OUT: u8 = 3;
pub const PSEL_CONFIRM: u8 = 4;
pub const PSEL_LAUNCH: u8 = 5;

// Tiempos exactos de StartScreen.cs, SlotSelectScreen.cs y SceneLoader.cs:
pub const MDHR_PRE_WAIT: f32 = 1.0;
pub const MDHR_FADE_IN: f32 = 1.0;
pub const MDHR_SPLASH_FPS: f32 = 24.0;
pub const MDHR_SPLASH_FRAMES: f32 = 100.0;
pub const MDHR_ANIM_END: f32 = MDHR_PRE_WAIT + MDHR_FADE_IN + MDHR_SPLASH_FRAMES / MDHR_SPLASH_FPS;
pub const MDHR_TOTAL_DUR: f32 = MDHR_ANIM_END + 0.4;
pub const TITLE_IRIS_DUR: f32 = 0.6666667;
pub const PSEL_ZOOM_DUR: f32 = 0.125;
pub const PSEL_CONFIRM_DUR: f32 = 0.75; // 45 frames @ 60fps (game_start_cr)
pub const SLOT_NOISE_RESTORE_DUR: f32 = 10.0 / 60.0; // activate_noise_cr
