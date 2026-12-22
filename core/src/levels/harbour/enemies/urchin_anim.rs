// Generado por tools/gen_animator.py desde Urchin.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_WALK: u8 = 0;
pub const S_TURN: u8 = 1;
pub const S_TURN_END: u8 = 2;


/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}


pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Walk (anim_platforming_urchin_walk)
        State { len: 0.625f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Turn (anim_platforming_urchin_turn)
        State { len: 0.29166666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Turn_End (anim_platforming_urchin_turn_end)
        State { len: 0.20833334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
    ],
};
