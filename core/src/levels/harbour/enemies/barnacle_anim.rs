// Generado por tools/gen_animator.py desde Barnacle.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_IDLE: u8 = 0;
pub const S_SHOOT: u8 = 1;

pub const P_SHOOT: u8 = 0; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_ATTACKSFX: u8 = 0;
pub const EV_SHOOT: u8 = 1;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Idle (anim_platforming_barnacle_idle)
        State { len: 0.9583334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Shoot (anim_platforming_barnacle_attack)
        State { len: 0.9166667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 0 }, Ev { t: 0.33333334f32, id: 1 }] },
    ],
};
