// Generado por tools/gen_animator.py desde Logstacker_F.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_ANIM_PLATFORMING_LOG_F_IDLE: u8 = 0;
pub const S_ANIM_PLATFORMING_LOG_F_LEGS_IDLE: u8 = 1;

pub const P_HASLEGS: u8 = 0; // bool

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}


pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // anim_platforming_log_f_idle (anim_platforming_log_f_idle)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // anim_platforming_log_f_legs_idle (anim_platforming_log_f_legs_idle)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

