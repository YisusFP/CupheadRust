// Generado por tools/gen_animator.py desde animator_level_flower_plants_explosion.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_OFF: u8 = 0;
pub const S_CHOMPER_DEATH: u8 = 1;
pub const S_MINI_FLOWER_DEATH: u8 = 2;
pub const S_DEATH: u8 = 3;

pub const P_ONDEATH: u8 = 0; // trigger
pub const P_VARIANT: u8 = 1; // int

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}


pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[Tr { to: 3, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Chomper_Death (anim_level_flower_plants_chomper_death_explosion)
        State { len: 1.0f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 0.96439695f32, self_ok: true, conds: &[] }], events: &[] },
        // Mini_Flower_Death (anim_level_flower_plants_mini_flower_death_explosion)
        State { len: 1.1666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 0.95230687f32, self_ok: true, conds: &[] }], events: &[] },
        // Death (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 6, v: 0.0f32 }] }, Tr { to: 2, has_exit: true, exit: 0.2f32, self_ok: true, conds: &[Cond { p: 1, mode: 6, v: 1.0f32 }] }], events: &[] },
    ],
};

