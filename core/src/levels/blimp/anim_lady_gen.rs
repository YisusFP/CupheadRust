// Generado por tools/gen_animator.py desde animator_level_flying_blimp_blimp_lady.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_INTRO_START: u8 = 0;
pub const S_DASH_START: u8 = 1;
pub const S_DASH_HOLD: u8 = 2;
pub const S_DASH_FINISH: u8 = 3;
pub const S_DASH_DEFLATE: u8 = 4;
pub const S_DASH_DASHING: u8 = 5;
pub const S_SUMMON_START: u8 = 6;
pub const S_SUMMON_FINISH: u8 = 7;
pub const S_TORNADO_START: u8 = 8;
pub const S_TORNADO_HOLD: u8 = 9;
pub const S_TORNADO_FINISH: u8 = 10;
pub const S_SHOOT_START: u8 = 11;
pub const S_SHOOT_END: u8 = 12;
pub const S_DEATH: u8 = 13;
pub const S_TAURUS_IDLE: u8 = 14;
pub const S_TAURUS_ATTACK: u8 = 15;
pub const S_GEMINI: u8 = 16;
pub const S_IDLE: u8 = 17;
pub const S_INTRO_CONTINUE: u8 = 18;
pub const S_INTRO_END: u8 = 19;
pub const S_APPEAR: u8 = 20;
pub const S_SAGITTARIUS_IDLE: u8 = 21;
pub const S_SAGITTARIUS_ATTACK: u8 = 22;
pub const S_SAGITTARIUS_ATTACK_START: u8 = 23;
pub const S_SAGITTARIUS_ATTACK_LOOP: u8 = 24;
pub const S_GEMINI_ATTACK: u8 = 25;
pub const S_GEMINI_CONTINUE: u8 = 26;
pub const S_ANIM_LEVEL_FLYING_BLIMP_BLIMP_DASH_EFFECT: u8 = 27;
pub const S_L1_OFF: u8 = 0;
pub const S_L1_BIG_CLOUD: u8 = 1;
pub const S_L1_DASH_SMOKE: u8 = 2;
pub const S_L2_SAG_OFF: u8 = 0;
pub const S_L2_SAG_CLOUD: u8 = 1;
pub const S_L3_OFF: u8 = 0;
pub const S_L3_SPHERE_LEAVE: u8 = 1;
pub const S_L3_SPHERE_REAPPEAR: u8 = 2;
pub const S_L3_SPHERE_IDLE: u8 = 3;

pub const P_MOVE: u8 = 0; // trigger
pub const P_FINISHTORNADO: u8 = 1; // trigger
pub const P_DEFLATE: u8 = 2; // bool
pub const P_STARTSUMMON: u8 = 3; // trigger
pub const P_DEATH: u8 = 4; // trigger
pub const P_TAURUSATK: u8 = 5; // trigger
pub const P_SAGITTARIUSATK: u8 = 6; // trigger
pub const P_CONTINUE: u8 = 7; // trigger
pub const P_GEMINIATK: u8 = 8; // trigger
pub const P_TOOFF: u8 = 9; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_STARTSMOKE: u8 = 0;
pub const EV_MOVETORNADO: u8 = 1;
pub const EV_TAURUSIDLESFX: u8 = 2;
pub const EV_SWITCHSPHERELAYER: u8 = 3;
pub const EV_FIREARROWSSTARS: u8 = 4;
pub const EV_SAGATTACKSFX: u8 = 5;
pub const EV_SWITCHCLONEBOTTOMLAYER: u8 = 6;
pub const EV_SWITCHCLONETOPLAYER: u8 = 7;
pub const EV_SELECT_CONSTELLATION_CR: u8 = 8;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[Tr { to: 13, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }],
    states: &[
        // Intro_Start (anim_level_flying_blimp_blimp_intro_start)
        State { len: 1.375f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 18, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Dash_Start (anim_level_flying_blimp_blimp_dash_start)
        State { len: 0.4583333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 0.9f32, self_ok: true, conds: &[] }], events: &[] },
        // Dash_Hold (anim_level_flying_blimp_blimp_dash_hold)
        State { len: 0.083333336f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Dash_Finish (anim_level_flying_blimp_blimp_dash_finish)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Dash_Deflate (anim_level_flying_blimp_blimp_dash_deflate)
        State { len: 0.29166666f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: true, exit: 0.14285713f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Dash_Dashing (anim_level_flying_blimp_blimp_dash_dashing)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // Summon_Start (anim_level_flying_blimp_blimp_summon_start)
        State { len: 0.625f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Summon_Finish (anim_level_flying_blimp_blimp_summon_finish)
        State { len: 0.25f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Tornado_Start (anim_level_flying_blimp_blimp_tornado_start)
        State { len: 1.2083333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 9, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 1.0416666f32, id: 1 }] },
        // Tornado_Hold (anim_level_flying_blimp_blimp_tornado_hold)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 10, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Tornado_Finish (anim_level_flying_blimp_blimp_tornado_finish)
        State { len: 0.125f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 17, has_exit: true, exit: 0.9f32, self_ok: true, conds: &[] }], events: &[] },
        // Shoot_Start (anim_level_flying_blimp_blimp_shoot_start)
        State { len: 0.20833334f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 12, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Shoot_End (anim_level_flying_blimp_blimp_shoot_end)
        State { len: 0.5833333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 17, has_exit: true, exit: 0.57142854f32, self_ok: true, conds: &[] }], events: &[] },
        // Death (anim_level_flying_blimp_blimp_die)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Taurus_Idle (anim_level_flying_blimp_blimp_taurus_idle)
        State { len: 0.7083334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 15, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 1, v: 0.0f32 }] }], events: &[Ev { t: 0.0f32, id: 2 }] },
        // Taurus_Attack (anim_level_flying_blimp_blimp_taurus_attack)
        State { len: 0.875f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 14, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Gemini (anim_level_flying_blimp_blimp_gemini)
        State { len: 0.4583333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 26, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 3 }, Ev { t: 0.41666666f32, id: 3 }] },
        // Idle (anim_level_flying_blimp_blimp_idle)
        State { len: 0.875f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Intro_Continue (anim_level_flying_blimp_blimp_intro_continue)
        State { len: 0.41666666f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 19, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_End (anim_level_flying_blimp_blimp_intro_end)
        State { len: 1.1666666f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 17, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Appear (anim_level_flying_blimp_blimp_appear)
        State { len: 0.5833334f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 17, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Sagittarius_Idle (anim_level_flying_blimp_blimp_sagittarius_idle)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 23, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Sagittarius_Attack (anim_level_flying_blimp_blimp_sagittarius_attack)
        State { len: 0.375f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 21, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.041666668f32, id: 4 }] },
        // Sagittarius_Attack_Start (anim_level_flying_blimp_blimp_sagittarius_attack_start)
        State { len: 0.125f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 24, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 5 }] },
        // Sagittarius_Attack_Loop (anim_level_flying_blimp_blimp_sagittarius_attack_loop)
        State { len: 0.083333336f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 22, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 7, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Gemini_Attack (anim_level_flying_blimp_blimp_gemini_attack)
        State { len: 1.9166666f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 26, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Gemini_Continue (anim_level_flying_blimp_blimp_gemini_continue)
        State { len: 0.87499994f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 16, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.125f32, id: 6 }, Ev { t: 0.125f32, id: 3 }, Ev { t: 0.6666667f32, id: 3 }, Ev { t: 0.7916667f32, id: 7 }] },
        // anim_level_flying_blimp_blimp_dash_effect (anim_level_flying_blimp_blimp_dash_effect)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

pub static TABLE_L1: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Big_Cloud (anim_level_flying_blimp_blimp_cloud)
        State { len: 0.7916667f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.20833333f32, id: 8 }] },
        // Dash_Smoke (anim_level_flying_blimp_blimp_dash_effect)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 9, mode: 1, v: 0.0f32 }] }], events: &[] },
    ],
};

pub static TABLE_L2: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Sag_Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Sag_Cloud (anim_level_flying_blimp_blimp_sagittarius_cloud)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

pub static TABLE_L3: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Sphere_Leave (anim_level_flying_blimp_blimp_gemini_sphere_leave)
        State { len: 0.625f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Sphere_Reappear (anim_level_flying_blimp_blimp_gemini_sphere_reappear)
        State { len: 0.3333333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Sphere_Idle (anim_level_flying_blimp_blimp_gemini_sphere_idle)
        State { len: 1.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 0.8125f32, self_ok: true, conds: &[Cond { p: 8, mode: 1, v: 0.0f32 }] }], events: &[] },
    ],
};

