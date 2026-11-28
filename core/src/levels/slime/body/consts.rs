// Extraido de mod.rs (sin cambios de logica).

pub(super) const INTRO_LEN: f32 = 3.2083335; // anim_level_slime_small_slime_intro.anim
pub(super) const SQUISH_START: f32 = 0.125;
pub(super) const SQUISH_END_SMALL: f32 = 0.16666667;
pub(super) const SQUISH_END_BIG: f32 = 0.125;
pub(super) const APEX_LEN: f32 = 0.2083334;
pub(super) const TURN_LEN: f32 = 0.125; // Up_Turn / Down_Turn
pub(super) const PUNCH_START: f32 = 0.25;
pub(super) const PUNCH_START_TURN_SMALL: f32 = 0.625;
pub(super) const PUNCH_START_TURN_BIG: f32 = 0.3333333;
pub(super) const PUNCH_TURN_EVENT_SMALL: f32 = 0.25;
pub(super) const PUNCH_TURN_EVENT_BIG: f32 = 0.29166666;
pub(super) const BLINK_PRE: f32 = 0.975;          // Punch_Blink_Start: 0.9 * 1.0833
pub(super) const BLINK_TURN_EVENT: f32 = 0.25;    // Punch_Blink_Start_Turn: PunchTurn @0.25
pub(super) const PUNCH_CLIP_SMALL: f32 = 0.0833333; // anim_level_slime_small_slime_punch
pub(super) const PUNCH_CLIP_BIG: f32 = 0.29166666;  // anim_level_slime_big_slime_punch
pub(super) const PUNCH_END_SMALL: f32 = 0.2083334;
pub(super) const PUNCH_END_BIG: f32 = 0.4583333;
pub(super) const MORPH_LEN: f32 = 7.5;
pub(super) const MORPH_TO_BIG: f32 = 6.5;      // evento TurnBig
pub(super) const MORPH_QMARK_ON: f32 = 2.5;    // evento QuestionMarksOn
pub(super) const MORPH_QMARK_OFF: f32 = 6.1666665;
pub(super) const DEATH_GROUND_LEN: f32 = 0.5416666;
pub(super) const TOMB_WAIT_AFTER_DEATH: f32 = 3.5;
