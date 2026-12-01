// Extraido de mod.rs (sin cambios de logica).

pub(super) const INTRO_LEN: f32 = 3.2083335; // anim_level_slime_small_slime_intro.anim
pub(super) const INTRO_LOOP_LEN: f32 = 0.41666666; // anim_level_slime_small_slime_intro_loop.anim (bucle)
pub(super) const SQUISH_START: f32 = 0.125;
// Jump_Squish_Loop (0.0833 s, bucle): sus salidas tienen exitTime, asi que esperan al final del ciclo.
pub(super) const SQUISH_LOOP: f32 = 0.083333336;
// WaitForAnimationToStart + WaitForSeconds + SetTrigger("Continue"): Steam termina cada espera de
// jump_cr/punch_cr 2 cuadros despues del tiempo pedido (Pre_Hold 41, Punch_Hold 26, suelo 34/37).
pub(super) const CR_LAG: f32 = 2.0 / 60.0;
pub(super) const SQUISH_END_SMALL: f32 = 0.16666667;
pub(super) const SQUISH_END_BIG: f32 = 0.125;
pub(super) const APEX_LEN: f32 = 0.2083334;
pub(super) const TURN_LEN: f32 = 0.125; // Up_Turn / Down_Turn
pub(super) const PUNCH_START: f32 = 0.25;
pub(super) const PUNCH_START_TURN_SMALL: f32 = 0.625;
pub(super) const PUNCH_START_TURN_BIG: f32 = 0.3333333;
pub(super) const PUNCH_TURN_EVENT_SMALL: f32 = 0.25;
pub(super) const PUNCH_TURN_EVENT_BIG: f32 = 0.29166666;
pub(super) const BLINK_PRE: f32 = 0.975; // Punch_Blink_Start: 0.9 * 1.0833
pub(super) const BLINK_TURN_EVENT: f32 = 0.25; // Punch_Blink_Start_Turn: PunchTurn @0.25
// Punch_Blink_Start_Turn -> Pre_Hold: exitTime (clip completo, 1.25 s) aunque Continue llegue en 0.25.
pub(super) const BLINK_TURN_LEN: f32 = 1.25;
// Punch_Blink_Start -> Pre_Hold: m_TransitionDuration 0.1 s fijos; WaitForAnimationToStart espera al final.
pub(super) const BLINK_FADE: f32 = 0.1;
pub(super) const PUNCH_CLIP_SMALL: f32 = 0.0833333; // anim_level_slime_small_slime_punch
pub(super) const PUNCH_CLIP_BIG: f32 = 0.29166666; // anim_level_slime_big_slime_punch
pub(super) const PUNCH_END_SMALL: f32 = 0.2083334;
pub(super) const PUNCH_END_BIG: f32 = 0.4583333;
pub(super) const MORPH_LEN: f32 = 7.5;
pub(super) const MORPH_TO_BIG: f32 = 6.5; // evento TurnBig
pub(super) const MORPH_QMARK_ON: f32 = 2.5; // evento QuestionMarksOn
pub(super) const MORPH_QMARK_OFF: f32 = 6.1666665;
pub(super) const DEATH_GROUND_LEN: f32 = 0.5416666;
pub(super) const TOMB_WAIT_AFTER_DEATH: f32 = 3.5;
