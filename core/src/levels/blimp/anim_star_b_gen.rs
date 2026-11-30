// Generado por tools/gen_animator.py desde anim_level_flying_blimp_star_b_controller.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_ANIM_LEVEL_FLYING_BLIMP_STAR_B: u8 = 0;

pub const P_MAXVARIANTS: u8 = 0; // int
pub const P_VARIANT: u8 = 1; // int
pub const P_PARRY: u8 = 2; // bool
pub const P_ONDEATH: u8 = 3; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}


pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // anim_level_flying_blimp_star_b (anim_level_flying_blimp_star_b)
        State { len: 0.29166666f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

