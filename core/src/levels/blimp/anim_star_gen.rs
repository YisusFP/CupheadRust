// Generado por tools/gen_animator.py desde animator_level_flying_blimp_sagittarius_star.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_MOVE: u8 = 0;
pub const S_DEAD: u8 = 1;

pub const P_PICKANI: u8 = 0; // int
pub const P_DEAD: u8 = 1; // trigger
pub const P_MAXVARIANTS: u8 = 2; // int
pub const P_VARIANT: u8 = 3; // int
pub const P_PARRY: u8 = 4; // bool
pub const P_ONDEATH: u8 = 5; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_DESTROY: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Move (anim_level_flying_blimp_sagittarius_star_move)
        State { len: 0.5416667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Dead (anim_level_flying_blimp_star_death)
        State { len: 0.6666667f32, looped: false, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.625f32, id: 0 }] },
    ],
};

