// Generado por tools/gen_animator.py desde animator_flower_boomerang.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_IDLE: u8 = 0;
pub const S_L1_IDLE: u8 = 0;

pub const P_VARIANT: u8 = 0; // int
pub const P_MAXVARIANTS: u8 = 1; // int
pub const P_PARRY: u8 = 2; // bool
pub const P_ONDEATH: u8 = 3; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(a: &mut Animator) {
    a.set_int(1, 1);
}


pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Idle (anim_level_flower_boomerang_projectile)
        State { len: 0.33333334f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

pub static TABLE_L1: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Idle (anim_level_flower_boomerang_projectile)
        State { len: 0.33333334f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

