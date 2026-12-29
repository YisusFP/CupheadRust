//! Constantes de los mausoleos (MausoleumLevel.cs, scene_level_mausoleum.unity). Lo que cambia de una isla a otra
//! (LevelProperties.Mausoleum.GetMode) esta en `props.rs`.

pub const GROUND_Y: f32 = -294.0;
pub const X_BOUNDS: (f32, f32) = (-675.0, 675.0);
pub const SPAWN_P1: (f32, f32) = (-410.0, -285.0);

pub const URN_POS: (f32, f32) = (2.0, -22.0);
/// Chalice_Character viaja 400 px a la derecha desde la urna (legendarychaliceappear_cr).
pub const CHALICE_TRAVEL_X: f32 = 400.0;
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
/// Assets/GameObject/Mausoleum_Circle_Ghost.prefab: offset (0, 0), size (55.4, 89.1)
pub const CIRCLE_PARRY_OFF_X: f32 = 0.0;
pub const CIRCLE_PARRY_OFF_Y: f32 = 0.0;
pub const CIRCLE_PARRY_HW: f32 = 27.7;
pub const CIRCLE_PARRY_HH: f32 = 44.55;
/// Assets/GameObject/Mausoleum_Big_Ghost.prefab: offset (0, -1.06), size (126.9, 157.4)
pub const BIG_PARRY_OFF_X: f32 = 0.0;
pub const BIG_PARRY_OFF_Y: f32 = -1.06;
pub const BIG_PARRY_HW: f32 = 63.45;
pub const BIG_PARRY_HH: f32 = 78.7;
/// SmallRoot1 y SmallRoot2: de ahi salen los dos chicos, en un radio de 60 y girados con el grande.
pub const SMALL_ROOTS: [(f32, f32); 2] = [(-53.0, 69.0), (-55.0, -70.0)];
pub const SMALL_RADIUS: f32 = 60.0;
/// MausoleumLevelBigGhost.OnParry: SetScale(0.7).
pub const SMALL_SCALE: f32 = 0.7;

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

pub const SINE_WAVE_SPEED: f32 = 6.0;
pub const SINE_WAVE_AMOUNT: f32 = 3.0;
/// Assets/GameObject/Mausoleum_Sine_Ghost_Hat.prefab (SpriteDeathParts): GRAVITY se suma en cada cuadro.
pub const HAT_VX: (f32, f32) = (-500.0, 500.0);
pub const HAT_VY: (f32, f32) = (300.0, 500.0);
pub const HAT_GRAVITY: f32 = -100.0;
pub const HAT_GONE_Y: f32 = -360.0 - 100.0;
/// CupheadTime.WaitForSeconds: un cuadro mas de lo pedido.
pub const WAIT_EXTRA: f32 = 1.0 / 60.0;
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
/// Dialogo Chalice_R1 (dialoguer_data_object.asset): cambia con los mausoleos ya ganados (variable global 14), no con
/// la isla. De cada charla, cuantas paginas tiene y cual sale a la vez que PowerUpGiven.
pub const CHALICE_TALKS: [(u8, u8); 3] = [(6, 4), (4, 3), (4, 2)];
/// Mensaje "Wait 2" del dialogo tras PowerUpGiven: el boton no responde mientras tanto.
pub const POWER_UP_LOCK: f32 = 122.0 / 60.0;
/// Del ultimo boton a pedir el mapa: WaitForSeconds(0.5).
pub const LEAVE_TIME: f32 = 0.5 + 1.0 / 60.0;

pub const KIND_REGULAR: u8 = 0;
pub const KIND_SINE: u8 = 1;
pub const KIND_CIRCLE: u8 = 2;
/// Al pararlo se parte en dos `KIND_SMALL`.
pub const KIND_BIG: u8 = 3;
/// El normal a 0.7 de tamano.
pub const KIND_SMALL: u8 = 4;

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
pub const MAUS_SFX_CIRCLE_DEATH: u32 = 1 << 9; // MausoleumLevelCircleGhost.OnParry
