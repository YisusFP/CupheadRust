// Generado por tools/gen_animator.py desde animator_player_plane.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_IDLE: u8 = 0;
pub const S_UP: u8 = 1;
pub const S_DOWN: u8 = 2;
pub const S_UP_IDLE: u8 = 3;
pub const S_DOWN_IDLE: u8 = 4;
pub const S_UP_BACK: u8 = 5;
pub const S_DOWN_BACK: u8 = 6;
pub const S_PARRY: u8 = 7;
pub const S_SHRINK_IN: u8 = 8;
pub const S_SHRINK_OUT: u8 = 9;
pub const S_EX_UP: u8 = 10;
pub const S_EX_DOWN: u8 = 11;
pub const S_EX_END: u8 = 12;
pub const S_PARRY_END: u8 = 13;
pub const S_STONE_IDLE: u8 = 14;
pub const S_STONE_SHAKE_A: u8 = 15;
pub const S_BREAKOUT: u8 = 16;
pub const S_STONE_SHAKE_B: u8 = 17;
pub const S_STONE_SHAKE_C: u8 = 18;
pub const S_STONE_SHAKE_D: u8 = 19;
pub const S_STONE_SHAKE_E: u8 = 20;
pub const S_INTRO: u8 = 21;
pub const S_INTRO_ALT: u8 = 22;
pub const S_OFF: u8 = 23;
pub const S_PARRYPLUS: u8 = 24;
pub const S_PARRYATTACK: u8 = 25;
pub const S_PARRYATTACKEND: u8 = 26;
pub const S_INTRO_CHALICE_CUPHEAD: u8 = 27;
pub const S_INTRO_CHALICE_CUPHEAD_FAIL: u8 = 28;
pub const S_INTRO_CHALICE_MUGMAN: u8 = 29;
pub const S_INTRO_CHALICE_MUGMAN_FAIL: u8 = 30;
pub const S_INTRO_CHALICE_CUPHEAD_P2: u8 = 31;
pub const S_INTRO_CHALICE_MUGMAN_P2: u8 = 32;
pub const S_L1_IDLE: u8 = 0;
pub const S_L1_UP: u8 = 1;
pub const S_L1_DOWN: u8 = 2;
pub const S_L1_UP_IDLE: u8 = 3;
pub const S_L1_DOWN_IDLE: u8 = 4;
pub const S_L1_UP_BACK: u8 = 5;
pub const S_L1_DOWN_BACK: u8 = 6;
pub const S_L1_PARRY: u8 = 7;
pub const S_L1_SHRINK_IN: u8 = 8;
pub const S_L1_SHRINK_OUT: u8 = 9;
pub const S_L1_EX_UP: u8 = 10;
pub const S_L1_EX_DOWN: u8 = 11;
pub const S_L1_EX_END: u8 = 12;
pub const S_L1_PARRY_END: u8 = 13;
pub const S_L1_STONE_IDLE: u8 = 14;
pub const S_L1_STONE_SHAKE_A: u8 = 15;
pub const S_L1_BREAKOUT: u8 = 16;
pub const S_L1_STONE_SHAKE_B: u8 = 17;
pub const S_L1_STONE_SHAKE_C: u8 = 18;
pub const S_L1_STONE_SHAKE_D: u8 = 19;
pub const S_L1_STONE_SHAKE_E: u8 = 20;
pub const S_L1_INTRO: u8 = 21;
pub const S_L1_INTRO_ALT: u8 = 22;
pub const S_L1_OFF: u8 = 23;
pub const S_L1_PARRYPLUS: u8 = 24;
pub const S_L1_PARRYATTACK: u8 = 25;
pub const S_L1_PARRYATTACKEND: u8 = 26;
pub const S_L1_INTRO_CHALICE_CUPHEAD: u8 = 27;
pub const S_L1_INTRO_CHALICE_CUPHEAD_FAIL: u8 = 28;
pub const S_L1_INTRO_CHALICE_MUGMAN: u8 = 29;
pub const S_L1_INTRO_CHALICE_MUGMAN_FAIL: u8 = 30;
pub const S_L1_INTRO_CHALICE_CUPHEAD_P2: u8 = 31;
pub const S_L1_INTRO_CHALICE_MUGMAN_P2: u8 = 32;
pub const S_L2_IDLE: u8 = 0;
pub const S_L2_UP: u8 = 1;
pub const S_L2_DOWN: u8 = 2;
pub const S_L2_UP_IDLE: u8 = 3;
pub const S_L2_DOWN_IDLE: u8 = 4;
pub const S_L2_UP_BACK: u8 = 5;
pub const S_L2_DOWN_BACK: u8 = 6;
pub const S_L2_PARRY: u8 = 7;
pub const S_L2_SHRINK_IN: u8 = 8;
pub const S_L2_SHRINK_OUT: u8 = 9;
pub const S_L2_EX_UP: u8 = 10;
pub const S_L2_EX_DOWN: u8 = 11;
pub const S_L2_EX_END: u8 = 12;
pub const S_L2_PARRY_END: u8 = 13;
pub const S_L2_STONE_IDLE: u8 = 14;
pub const S_L2_STONE_SHAKE_A: u8 = 15;
pub const S_L2_BREAKOUT: u8 = 16;
pub const S_L2_STONE_SHAKE_B: u8 = 17;
pub const S_L2_STONE_SHAKE_C: u8 = 18;
pub const S_L2_STONE_SHAKE_D: u8 = 19;
pub const S_L2_STONE_SHAKE_E: u8 = 20;
pub const S_L2_INTRO: u8 = 21;
pub const S_L2_INTRO_ALT: u8 = 22;
pub const S_L2_OFF: u8 = 23;
pub const S_L2_PARRYPLUS: u8 = 24;
pub const S_L2_PARRYATTACK: u8 = 25;
pub const S_L2_PARRYATTACKEND: u8 = 26;
pub const S_L2_INTRO_CHALICE_CUPHEAD: u8 = 27;
pub const S_L2_INTRO_CHALICE_CUPHEAD_FAIL: u8 = 28;
pub const S_L2_INTRO_CHALICE_MUGMAN: u8 = 29;
pub const S_L2_INTRO_CHALICE_MUGMAN_FAIL: u8 = 30;
pub const S_L2_INTRO_CHALICE_CUPHEAD_P2: u8 = 31;
pub const S_L2_INTRO_CHALICE_MUGMAN_P2: u8 = 32;

pub const P_Y: u8 = 0; // int
pub const P_SHRINK: u8 = 1; // trigger
pub const P_GROW: u8 = 2; // trigger
pub const P_PARRYSUCCESS: u8 = 3; // bool
pub const P_BREAKOUT: u8 = 4; // trigger
pub const P_SHAKEFRAME: u8 = 5; // int
pub const P_SHAKE: u8 = 6; // trigger
pub const P_ISALT: u8 = 7; // bool
pub const P_PARRYPLUSCHARM: u8 = 8; // bool

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_SOUNDPLANEPARRY: u8 = 0;
pub const EV_ONSHRINKINCOMPLETE: u8 = 1;
pub const EV_ONSHRINKOUTCOMPLETE: u8 = 2;
pub const EV_ONPARRYEND: u8 = 3;
pub const EV_BREAKOUT: u8 = 4;
pub const EV_RESETPOSITION: u8 = 5;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Idle (anim_player_plane_idle)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 0.0f32 }] }, Tr { to: 1, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: 0.0f32 }] }], events: &[] },
        // Up (anim_player_plane_up)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: 0.0f32 }] }, Tr { to: 5, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 1.0f32 }] }], events: &[] },
        // Down (anim_player_plane_down)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 0.0f32 }] }, Tr { to: 6, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: -1.0f32 }] }], events: &[] },
        // Up_Idle (anim_player_plane_up_idle)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 1.0f32 }] }], events: &[] },
        // Down_Idle (anim_player_plane_down_idle)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: -1.0f32 }] }], events: &[] },
        // Up_Back (anim_player_plane_up_back)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 1.0f32 }] }, Tr { to: 1, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: 0.0f32 }] }], events: &[] },
        // Down_Back (anim_player_plane_down_back)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: -1.0f32 }] }, Tr { to: 2, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 0.0f32 }] }], events: &[] },
        // Parry (anim_player_plane_parry)
        State { len: 0.3f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }, Tr { to: 13, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }, Cond { p: 8, mode: 2, v: 0.0f32 }] }, Tr { to: 24, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }, Cond { p: 8, mode: 1, v: 0.0f32 }] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // Shrink_In (anim_player_plane_shrink_in)
        State { len: 0.13333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.1f32, id: 1 }] },
        // Shrink_Out (anim_player_plane_shrink_out)
        State { len: 0.13333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.1f32, id: 2 }] },
        // Ex_Up (anim_player_plane_up_ex)
        State { len: 0.4583333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 12, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Ex_Down (anim_player_plane_down_ex)
        State { len: 0.4583333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 12, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Ex_End (anim_player_plane_ex_end)
        State { len: 0.41666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Parry_End (anim_player_plane_parry_end)
        State { len: 0.36666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.33333334f32, id: 3 }] },
        // Stone_Idle (anim_player_plane_stone_idle)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 15, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 0.0f32 }, Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 16, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }, Tr { to: 17, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 1.0f32 }, Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 18, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }, Cond { p: 5, mode: 6, v: 2.0f32 }] }, Tr { to: 19, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }, Cond { p: 5, mode: 6, v: 3.0f32 }] }, Tr { to: 20, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 4.0f32 }, Cond { p: 6, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Stone_Shake_A (anim_player_plane_stone_shake_A)
        State { len: 0.041666668f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 17, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Breakout (anim_player_plane_stone_breakout)
        State { len: 0.083333336f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.041666668f32, id: 4 }] },
        // Stone_Shake_B (anim_player_plane_stone_shake_B)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 18, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Stone_Shake_C (anim_player_plane_stone_shake_C)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 19, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Stone_Shake_D (anim_player_plane_stone_shake_B)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 20, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Stone_Shake_E (anim_player_plane_stone_shake_B)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 15, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro (anim_player_plane_intro)
        State { len: 1.791666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Alt (anim_player_plane_intro_alt)
        State { len: 2.1666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 2.125f32, id: 5 }] },
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // ParryPlus (anim_player_plane_parry)
        State { len: 0.3f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 13, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }] }, Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // ParryAttack (anim_player_plane_parry_attack)
        State { len: 0.3f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }, Tr { to: 26, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // ParryAttackEnd (anim_player_plane_parry_attack_end)
        State { len: 0.36666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.33333334f32, id: 3 }] },
        // Intro_Chalice_Cuphead (anim_player_plane_chalice_intro_cuphead)
        State { len: 1.5833329f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Cuphead_Fail (anim_player_plane_chalice_intro_cuphead_fail)
        State { len: 2.5f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Mugman (anim_player_plane_chalice_intro_mugman)
        State { len: 1.5833329f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Mugman_Fail (anim_player_plane_chalice_intro_mugman_fail)
        State { len: 2.5f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Cuphead_P2 (anim_player_plane_chalice_intro_cuphead_p2)
        State { len: 1.583333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Mugman_P2 (anim_player_plane_chalice_intro_mugman_p2)
        State { len: 1.583333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
    ],
};

pub static TABLE_L1: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Idle (anim_player_plane_idle)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 0.0f32 }] }, Tr { to: 1, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: 0.0f32 }] }], events: &[] },
        // Up (anim_player_plane_up)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: 0.0f32 }] }, Tr { to: 5, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 1.0f32 }] }], events: &[] },
        // Down (anim_player_plane_down)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 0.0f32 }] }, Tr { to: 6, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: -1.0f32 }] }], events: &[] },
        // Up_Idle (anim_player_plane_up_idle)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 1.0f32 }] }], events: &[] },
        // Down_Idle (anim_player_plane_down_idle)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: -1.0f32 }] }], events: &[] },
        // Up_Back (anim_player_plane_up_back)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 1.0f32 }] }, Tr { to: 1, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: 0.0f32 }] }], events: &[] },
        // Down_Back (anim_player_plane_down_back)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: -1.0f32 }] }, Tr { to: 2, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 0.0f32 }] }], events: &[] },
        // Parry (anim_player_plane_parry)
        State { len: 0.3f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }, Tr { to: 13, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }, Cond { p: 8, mode: 2, v: 0.0f32 }] }, Tr { to: 24, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }, Cond { p: 8, mode: 1, v: 0.0f32 }] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // Shrink_In (anim_player_plane_shrink_in)
        State { len: 0.13333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.1f32, id: 1 }] },
        // Shrink_Out (anim_player_plane_shrink_out)
        State { len: 0.13333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.1f32, id: 2 }] },
        // Ex_Up (anim_player_plane_up_ex)
        State { len: 0.4583333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 12, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Ex_Down (anim_player_plane_down_ex)
        State { len: 0.4583333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 12, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Ex_End (anim_player_plane_ex_end)
        State { len: 0.41666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Parry_End (anim_player_plane_parry_end)
        State { len: 0.36666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.33333334f32, id: 3 }] },
        // Stone_Idle (anim_player_plane_stone_idle)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 15, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 0.0f32 }, Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 16, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }, Tr { to: 17, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 1.0f32 }, Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 18, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }, Cond { p: 5, mode: 6, v: 2.0f32 }] }, Tr { to: 19, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }, Cond { p: 5, mode: 6, v: 3.0f32 }] }, Tr { to: 20, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 4.0f32 }, Cond { p: 6, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Stone_Shake_A (anim_player_plane_stone_shake_A)
        State { len: 0.041666668f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 17, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Breakout (anim_player_plane_stone_breakout)
        State { len: 0.083333336f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.041666668f32, id: 4 }] },
        // Stone_Shake_B (anim_player_plane_stone_shake_B)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 18, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Stone_Shake_C (anim_player_plane_stone_shake_C)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 19, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Stone_Shake_D (anim_player_plane_stone_shake_B)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 20, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Stone_Shake_E (anim_player_plane_stone_shake_B)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 15, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro (anim_player_plane_intro)
        State { len: 1.791666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Alt (anim_player_plane_intro_alt)
        State { len: 2.1666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 2.125f32, id: 5 }] },
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // ParryPlus (anim_player_plane_parry)
        State { len: 0.3f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 13, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }] }, Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // ParryAttack (anim_player_plane_parry_attack)
        State { len: 0.3f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }, Tr { to: 26, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // ParryAttackEnd (anim_player_plane_parry_attack_end)
        State { len: 0.36666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.33333334f32, id: 3 }] },
        // Intro_Chalice_Cuphead (anim_player_plane_chalice_intro_cuphead)
        State { len: 1.5833329f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Cuphead_Fail (anim_player_plane_chalice_intro_cuphead_fail)
        State { len: 2.5f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Mugman (anim_player_plane_chalice_intro_mugman)
        State { len: 1.5833329f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Mugman_Fail (anim_player_plane_chalice_intro_mugman_fail)
        State { len: 2.5f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Cuphead_P2 (anim_player_plane_chalice_intro_cuphead_p2)
        State { len: 1.583333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Mugman_P2 (anim_player_plane_chalice_intro_mugman_p2)
        State { len: 1.583333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
    ],
};

pub static TABLE_L2: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Idle (anim_player_plane_idle)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 0.0f32 }] }, Tr { to: 1, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: 0.0f32 }] }], events: &[] },
        // Up (anim_player_plane_up)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: 0.0f32 }] }, Tr { to: 5, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 1.0f32 }] }], events: &[] },
        // Down (anim_player_plane_down)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 0.0f32 }] }, Tr { to: 6, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: -1.0f32 }] }], events: &[] },
        // Up_Idle (anim_player_plane_up_idle)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 1.0f32 }] }], events: &[] },
        // Down_Idle (anim_player_plane_down_idle)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: -1.0f32 }] }], events: &[] },
        // Up_Back (anim_player_plane_up_back)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 1.0f32 }] }, Tr { to: 1, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: 0.0f32 }] }], events: &[] },
        // Down_Back (anim_player_plane_down_back)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 3, v: -1.0f32 }] }, Tr { to: 2, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 4, v: 0.0f32 }] }], events: &[] },
        // Parry (anim_player_plane_parry)
        State { len: 0.3f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }, Tr { to: 13, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }, Cond { p: 8, mode: 2, v: 0.0f32 }] }, Tr { to: 24, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }, Cond { p: 8, mode: 1, v: 0.0f32 }] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // Shrink_In (anim_player_plane_shrink_in)
        State { len: 0.13333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.1f32, id: 1 }] },
        // Shrink_Out (anim_player_plane_shrink_out)
        State { len: 0.13333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.1f32, id: 2 }] },
        // Ex_Up (anim_player_plane_up_ex)
        State { len: 0.4583333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 12, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Ex_Down (anim_player_plane_down_ex)
        State { len: 0.4583333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 12, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Ex_End (anim_player_plane_ex_end)
        State { len: 0.41666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Parry_End (anim_player_plane_parry_end)
        State { len: 0.36666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.33333334f32, id: 3 }] },
        // Stone_Idle (anim_player_plane_stone_idle)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 15, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 0.0f32 }, Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 16, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }, Tr { to: 17, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 1.0f32 }, Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 18, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }, Cond { p: 5, mode: 6, v: 2.0f32 }] }, Tr { to: 19, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }, Cond { p: 5, mode: 6, v: 3.0f32 }] }, Tr { to: 20, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 4.0f32 }, Cond { p: 6, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Stone_Shake_A (anim_player_plane_stone_shake_A)
        State { len: 0.041666668f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 17, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Breakout (anim_player_plane_stone_breakout)
        State { len: 0.083333336f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.041666668f32, id: 4 }] },
        // Stone_Shake_B (anim_player_plane_stone_shake_B)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 18, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Stone_Shake_C (anim_player_plane_stone_shake_C)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 19, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Stone_Shake_D (anim_player_plane_stone_shake_B)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 20, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Stone_Shake_E (anim_player_plane_stone_shake_B)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 15, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 14, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro (anim_player_plane_intro)
        State { len: 1.791666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Alt (anim_player_plane_intro_alt)
        State { len: 2.1666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 2.125f32, id: 5 }] },
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // ParryPlus (anim_player_plane_parry)
        State { len: 0.3f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 13, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }] }, Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // ParryAttack (anim_player_plane_parry_attack)
        State { len: 0.3f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }, Tr { to: 26, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // ParryAttackEnd (anim_player_plane_parry_attack_end)
        State { len: 0.36666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.33333334f32, id: 3 }] },
        // Intro_Chalice_Cuphead (anim_player_plane_chalice_intro_cuphead)
        State { len: 1.5833329f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Cuphead_Fail (anim_player_plane_chalice_intro_cuphead_fail)
        State { len: 2.5f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Mugman (anim_player_plane_chalice_intro_mugman)
        State { len: 1.5833329f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Mugman_Fail (anim_player_plane_chalice_intro_mugman_fail)
        State { len: 2.5f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Cuphead_P2 (anim_player_plane_chalice_intro_cuphead_p2)
        State { len: 1.583333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Intro_Chalice_Mugman_P2 (anim_player_plane_chalice_intro_mugman_p2)
        State { len: 1.583333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
    ],
};

