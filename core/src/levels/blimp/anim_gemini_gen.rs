// Generado por tools/gen_animator.py desde animator_flying_blimp_level_gemini_shoot.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_SPHERE_INTRO: u8 = 0;
pub const S_SPHERE_ATTACK: u8 = 1;
pub const S_SPHERE_LEAVE: u8 = 2;
pub const S_L1_OFF: u8 = 0;
pub const S_L1_SPHERE_LARGE_FX: u8 = 1;

pub const P_ATTACK: u8 = 0; // bool
pub const P_LEAVE: u8 = 1; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_DIE: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Sphere_Intro (anim_level_flying_blimp_gemini_sphere_intro)
        State { len: 0.29166666f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Sphere_Attack (anim_level_flying_blimp_gemini_sphere_attack)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Sphere_Leave (anim_level_flying_blimp_gemini_sphere_leave)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.29166666f32, id: 0 }] },
    ],
};

pub static TABLE_L1: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Sphere_Large_FX (anim_level_flying_blimp_gemini_sphere_large_fx)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 2, v: 0.0f32 }] }], events: &[] },
    ],
};

