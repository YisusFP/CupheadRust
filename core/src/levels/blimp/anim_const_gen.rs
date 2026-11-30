// Generado por tools/gen_animator.py desde anim_level_flying_blimp_constellation_handler.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_OFF: u8 = 0;
pub const S_SAGITTARIUS: u8 = 1;
pub const S_GEMINI: u8 = 2;
pub const S_TAURUS: u8 = 3;

pub const P_END: u8 = 0; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}


pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Sagittarius (anim_level_flying_blimp_constellation_sagittarius)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Gemini (anim_level_flying_blimp_constellation_gemini)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Taurus (anim_level_flying_blimp_constellation_taurus)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
    ],
};

