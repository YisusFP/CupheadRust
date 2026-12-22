// Generado por tools/gen_animator.py desde Lobster.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_OFF: u8 = 0;
pub const S_IDLE: u8 = 1;
pub const S_TUCK_START: u8 = 2;
pub const S_TUCK: u8 = 3;
pub const S_WARNING_START: u8 = 4;
pub const S_WARNING_LOOP: u8 = 5;
pub const S_ATTACK: u8 = 6;
pub const S_ATTACK_TRANS_IDLE: u8 = 7;
pub const S_EMERGE: u8 = 8;
pub const S_L1_OFF: u8 = 0;
pub const S_L1_SPLASH_WARNING: u8 = 1;
pub const S_L1_SPLASH_EMERGE: u8 = 2;

pub const P_ONATTACKSTART: u8 = 0; // trigger
pub const P_CONTINUE: u8 = 1; // trigger
pub const P_ONTUCK: u8 = 2; // trigger
pub const P_ONEMERGE: u8 = 3; // trigger
pub const P_ATTACK: u8 = 4; // trigger
pub const P_SHOOT: u8 = 5; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_ATTACKSFX: u8 = 0;
pub const EV_SHOOT: u8 = 1;
pub const EV_EMERGESFX: u8 = 2;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 8, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Idle (anim_platforming_lobster_idle)
        State { len: 1.0f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }, Tr { to: 4, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Tuck_Start (anim_platforming_lobster_tuck_start)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Tuck (anim_platforming_lobster_tuck)
        State { len: 0.41666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 8, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Warning_Start (anim_platforming_lobster_warning_start)
        State { len: 0.29166666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Warning_Loop (anim_platforming_lobster_warning_loop)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Attack (anim_platforming_lobster_attack)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 7, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 0 }, Ev { t: 0.125f32, id: 1 }] },
        // Attack_Trans_Idle (anim_platforming_lobster_attack_trans_idle)
        State { len: 1.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Emerge (anim_platforming_lobster_emerge)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 2 }] },
    ],
};
