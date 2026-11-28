// Generado por tools/gen_animator.py desde animator_flower_cloud_bomb.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_IDLE: u8 = 0;
pub const S_EXPLODING: u8 = 1;

pub const P_EXPLODE: u8 = 0; // trigger
pub const P_VARIANT: u8 = 1; // int
pub const P_MAXVARIANTS: u8 = 2; // int
pub const P_PARRY: u8 = 3; // bool
pub const P_ONDEATH: u8 = 4; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(a: &mut Animator) {
    a.set_int(2, 1);
}

pub const EV_DIE: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Idle (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Exploding (anim_level_flower_man_cloud_bomb_post_boom)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.45833334f32, id: 0 }] },
    ],
};

