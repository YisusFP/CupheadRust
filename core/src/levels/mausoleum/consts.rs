//! Constantes de Mausoleum I (MausoleumLevel.cs, LevelProperties.Mausoleum.GetMode(Easy), scene_level_mausoleum.unity).

pub const GROUND_Y: f32 = -294.0;
pub const X_BOUNDS: (f32, f32) = (-675.0, 675.0);
pub const SPAWN_P1: (f32, f32) = (-410.0, -285.0);

pub const URN_POS: (f32, f32) = (2.0, -22.0);
/// Chalice_Character dentro de URN_WORLD1 (0, -20): sale de la urna y viaja 400 px a la derecha.
pub const CHALICE_POS: (f32, f32) = (3.0, 25.9);
pub const DIST_TO_DIE: f32 = 30.0;
/// Assets/GameObject/Mausoleum_Regular_Ghost.prefab: offset (0, 3.7), size (79.33, 94.3)
pub const REG_PARRY_OFF_X: f32 = 0.0;
pub const REG_PARRY_OFF_Y: f32 = 3.7;
pub const REG_PARRY_HW: f32 = 39.665;
pub const REG_PARRY_HH: f32 = 47.15;
/// Assets/GameObject/Mausoleum_Sine_Ghost.prefab: offset (2.69, -16.9), size (72.8, 66.71)
pub const SINE_PARRY_OFF_X: f32 = 2.69;
pub const SINE_PARRY_OFF_Y: f32 = -16.9;
pub const SINE_PARRY_HW: f32 = 36.4;
pub const SINE_PARRY_HH: f32 = 33.355;

/// MiddlePlatform en scene_level_mausoleum.unity: (-3.4, -104.1)
pub const MID_PLAT_X: f32 = -3.4;
pub const MID_PLAT_Y: f32 = -104.1 + 16.26; // Se pisa el borde de arriba de la caja (Steam: -87.8375).
pub const MID_PLAT_HW: f32 = 167.05;

/// Roots/Position1..9 (sin Position5): 1->0, 2->1, 3->2, 4->3, 6->4, 7->5, 8->6, 9->7
pub const SPAWN_POSITIONS: [(f32, f32); 8] = [
    (-819.0, -186.0), // Position1
    (404.0, 468.0),   // Position2
    (854.0, -186.0),  // Position3
    (-819.0, 133.0),  // Position4
    (854.0, 133.0),   // Position6
    (-819.0, 468.0),  // Position7
    (-365.0, 468.0),  // Position8
    (854.0, 468.0),   // Position9
];

pub const GHOST_COUNT: u8 = 7;

pub const REG_SPEED: f32 = 160.0;
pub const REG_ADD_DELAY: f32 = 0.6; // Se suma por cada fantasma del grupo (R-R: 1.2 s).

pub const SINE_SPEED: f32 = 240.0;
pub const SINE_WAVE_SPEED: f32 = 6.0;
pub const SINE_WAVE_AMOUNT: f32 = 3.0;
pub const SINE_ADD_DELAY: f32 = 0.7; // Este sustituye a lo acumulado.
/// main_pattern_cr: entre dos apariciones hay `yield null`, WaitForSeconds (un cuadro mas de lo pedido) y otro
/// `yield null` (Steam 210114: 99 cuadros para 1 + 0.6 s).
pub const SPAWN_EXTRA: f32 = 3.0 / 60.0;
/// Con todos fuera revisa si queda alguno: WaitForSeconds(0.25) + `yield null`.
pub const CLEAR_POLL: f32 = 0.25 + 2.0 / 60.0;
/// urnrandomanimation_cr: WaitForSeconds(2) son 121 cuadros (Steam: 121, 252 - 10 de pausa...).
pub const URN_SHAKE_EVERY: f32 = 2.0 + 1.0 / 60.0;
/// CupheadLevelCamera (Relative): bounds 675 - 640 * zoom 0.9, sobre los 700 px de medio nivel.
pub const CAM_SPAN: f32 = 675.0 - 576.0;
pub const LEVEL_HALF_W: f32 = 700.0;
/// MausoleumDialogueInteraction.playerOneDialoguePosition: el jugador camina hasta aqui (MoveToX_cr).
pub const DIALOGUE_X: f32 = 101.11;
/// SpeechBubble.waitForFade: fundido (0.07 s), espera de la flecha (0.125 s) y sus `yield null`.
pub const PAGE_LOCK: f32 = 17.0 / 60.0;
pub const CHALICE_PAGES: u8 = 6;
/// "Speaking of magic... please accept this gift": sale a la vez que PowerUpGiven.
pub const CHALICE_GIFT_PAGE: u8 = 4;
/// Mensaje "Wait 2" del dialogo tras PowerUpGiven: el boton no responde mientras tanto.
pub const POWER_UP_LOCK: f32 = 122.0 / 60.0;
/// Del ultimo boton a pedir el mapa: WaitForSeconds(0.5).
pub const LEAVE_TIME: f32 = 0.5 + 1.0 / 60.0;

pub const KIND_REGULAR: u8 = 0;
pub const KIND_SINE: u8 = 1;

// legendarychaliceappear_cr() & win_no_chalice() (MausoleumLevel.cs)
pub const CHALICE_STATE_NONE: u8 = 0;
pub const CHALICE_STATE_SPARKLE: u8 = 1;
pub const CHALICE_STATE_LID_POP: u8 = 2;
pub const CHALICE_STATE_ARC: u8 = 3;
pub const CHALICE_STATE_DIALOGUE: u8 = 4;
pub const CHALICE_STATE_MAGIC_BURST: u8 = 5;
pub const CHALICE_STATE_DONE: u8 = 6;
pub const CHALICE_STATE_NO_CHALICE: u8 = 7;

pub const CHALICE_SPARKLE_TIME: f32 = 2.5;
pub const CHALICE_POP_TIME: f32 = 2.0;
pub const CHALICE_TRAVEL_TIME: f32 = 1.5;
pub const CHALICE_ARC_HEIGHT: f32 = 150.0;
/// Chalice_Magic_Burst y su tramo medio; al acabar, el rayo y Power_Up del jugador.
pub const CHALICE_SOUND_AT: f32 = 28.0 / 60.0;
pub const CHALICE_MAGIC_TIME: f32 = 69.0 / 60.0;
/// anim_player_powerup_super: 69 cuadros a 24 por segundo.
pub const POWER_UP_LEN: f32 = 69.0 / 24.0;
pub const CHALICE_NO_CHALICE_WAIT: f32 = 0.5;
pub const HELP_SIGN_TIME: f32 = 1.5;

pub const MAUS_SFX_JAR_SHAKE: u32 = 1 << 0;
pub const MAUS_SFX_LID_POP: u32 = 1 << 1;
pub const MAUS_SFX_JAR_TRAVEL: u32 = 1 << 2;
pub const MAUS_SFX_QUEEN_APPEAR: u32 = 1 << 3;
pub const MAUS_SFX_POWER_UP: u32 = 1 << 4;
pub const MAUS_SFX_JAR_BURST: u32 = 1 << 5;
pub const MAUS_SFX_VICTORY: u32 = 1 << 6;
pub const MAUS_SFX_GHOST_DEATH: u32 = 1 << 7; // MausoleumLevelRegularGhost.OnParry (el ondulado no suena)
pub const MAUS_SFX_SPEECH: u32 = 1 << 8; // MausoleumDialogueInteraction.OnDialogueTextSound: en cada pagina

pub const W1_DELAYS: [&str; 3] = ["1,1,1.5,1,1,2", "1,1.5,1,1,1,2", "1,1,1,1.5,1,2"];
pub const W1_SPAWNS: [&str; 4] = ["1,3,4,6,7,9,4,6", "1,9,3,7,4,6,1,9", "1,4,7,3,6,9,1,4", "7,4,1,9,6,3,7,4"];
pub const W1_TYPES: [&str; 1] = ["R,R"];

pub const W2_DELAYS: [&str; 3] = ["1.5,1.4,2", "1.4,1.5,2", "1.5,1.5,1.9"];
pub const W2_SPAWNS: [&str; 6] = ["1,9", "7,3", "4,6", "1,3", "7,9", "4,6"];
pub const W2_TYPES: [&str; 1] = ["R-R,R,R-R,R,R"];

pub const W3_DELAYS: [&str; 3] = [
    "1.3,1.3,1.7,1.4,1.4,1.6,1.2,1.2,1.7",
    "1.3,1.2,1.7,1.4,1.3,1.6,1.2,1.4,1.7",
    "1.4,1.2,1.7,1.4,1.3,1.7,1.2,1.3,1.6",
];
pub const W3_SPAWNS: [&str; 4] = ["4,6,1,9,3,7", "6,4,3,7,1,9", "9,6,3,1,4,7", "7,4,1,3,6,9"];
pub const W3_TYPES: [&str; 3] = ["R,R,S,R,R,S,R,S", "S,R,R,R,S,R,S,R", "R,S,R,R,S,S,R,R"];
