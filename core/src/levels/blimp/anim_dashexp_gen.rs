// Generado por tools/gen_animator.py desde animator_level_flying_blimp_dash_explode.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_ANIM_LEVEL_FLYING_BLIMP_DASH_EXPLOSION: u8 = 0;


/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_ONEFFECTCOMPLETE: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // anim_level_flying_blimp_dash_explosion (anim_level_flying_blimp_dash_explosion)
        State { len: 0.6666667f32, looped: true, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.625f32, id: 0 }] },
    ],
};

