// Generado por tools/gen_animator.py desde animator_levelflower_man_mini_flower_projectile.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_IDLE: u8 = 0;
pub const S_DEATH: u8 = 1;

pub const P_ONDEATH: u8 = 0; // trigger
pub const P_PARRY: u8 = 1; // bool
pub const P_VARIANT: u8 = 2; // int
pub const P_MAXVARIANTS: u8 = 3; // int

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_ONDIEANIMATIONCOMPLETE: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[Tr { to: 1, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }],
    states: &[
        // Idle (anim_level_flower_man_projectiles_mini_flower_projectile)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Death (anim_level_flower_man_projectiles_mini_flower_projectile_death)
        State { len: 0.4166667f32, looped: true, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.33333334f32, id: 0 }] },
    ],
};

