// Generado por tools/gen_animator.py desde Logstacker_A.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_PICK: u8 = 0;
pub const S_A_ATTACK_LEGS: u8 = 1;
pub const S_A_IDLE: u8 = 2;
pub const S_A_ATTACK: u8 = 3;
pub const S_A_IDLE_LEGS: u8 = 4;

pub const P_HASLEGS: u8 = 0; // bool
pub const P_ONSHOOT: u8 = 1; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_SHOOT: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Pick (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 0.1f32, self_ok: true, conds: &[] }, Tr { to: 4, has_exit: true, exit: 0.1f32, self_ok: true, conds: &[] }], events: &[] },
        // A_Attack_Legs (anim_platforming_log_a_legs_attack)
        State { len: 0.41666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.125f32, id: 0 }] },
        // A_Idle (anim_platforming_log_a_idle)
        State { len: 0.7083334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // A_Attack (anim_platforming_log_a_attack)
        State { len: 0.41666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.125f32, id: 0 }] },
        // A_Idle_Legs (anim_platforming_log_a_legs_idle)
        State { len: 0.7083334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
    ],
};

