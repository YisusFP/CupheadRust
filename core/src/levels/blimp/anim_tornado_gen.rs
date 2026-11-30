// Generado por tools/gen_animator.py desde animator_flying_blimp_level_tornado.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_TORNADO_START: u8 = 0;
pub const S_TORNADO_LOOP: u8 = 1;


/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}


pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Tornado_Start (anim_level_flying_blimp_tornado_start)
        State { len: 0.75f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Tornado_Loop (anim_level_flying_blimp_tornado)
        State { len: 0.6666667f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

