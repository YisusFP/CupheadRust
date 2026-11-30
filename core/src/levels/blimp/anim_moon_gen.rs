// Generado por tools/gen_animator.py desde anim_level_flying_blimp_moon_lady_controller.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_MOON_MORPH_START: u8 = 0;
pub const S_MORPH_CRAZY_A: u8 = 1;
pub const S_MORPH_DARKEN: u8 = 2;
pub const S_MORPH_CRAZY_B: u8 = 3;
pub const S_MORPH_END: u8 = 4;
pub const S_MOON_IDLE: u8 = 5;
pub const S_MOON_DEATH: u8 = 6;
pub const S_MOON_ANTICIPATION: u8 = 7;
pub const S_MOON_ATTACK: u8 = 8;
pub const S_MOON_ATTACK_LOOP: u8 = 9;
pub const S_MOON_ATTACK_TO_IDLE: u8 = 10;
pub const S_L1_OFF: u8 = 0;
pub const S_L1_MOON_SMOKE: u8 = 1;

pub const P_TO_B: u8 = 0; // trigger
pub const P_END: u8 = 1; // trigger
pub const P_TO_A: u8 = 2; // trigger
pub const P_DEATH: u8 = 3; // trigger
pub const P_CONTINUE: u8 = 4; // trigger
pub const P_TO_ATK: u8 = 5; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_SMOKEEFFECT: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[Tr { to: 6, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }],
    states: &[
        // Moon_Morph_Start (anim_level_flying_blimp_moon_morph_start)
        State { len: 0.041666668f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Morph_Crazy_A (anim_level_flying_blimp_moon_morph_crazy_a)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Morph_Darken (anim_level_flying_blimp_moon_morph_darken)
        State { len: 0.3333333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Morph_Crazy_B (anim_level_flying_blimp_moon_morph_crazy_b)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Morph_End (anim_level_flying_blimp_moon_morph_end)
        State { len: 1.4583333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Moon_Idle (anim_level_flying_blimp_moon_idle)
        State { len: 0.6666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 7, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Moon_Death (anim_level_flying_blimp_moon_death)
        State { len: 0.6666667f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Moon_Anticipation (anim_level_flying_blimp_moon_attack_anticipation)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 8, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Moon_Attack (anim_level_flying_blimp_moon_attack)
        State { len: 0.29166666f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 9, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.125f32, id: 0 }] },
        // Moon_Attack_Loop (anim_level_flying_blimp_moon_attack_loop)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 10, has_exit: false, exit: 0.24999994f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Moon_Attack_To_Idle (anim_level_flying_blimp_moon_attack_to_idle)
        State { len: 0.25f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.125f32, id: 0 }] },
    ],
};

pub static TABLE_L1: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Moon_Smoke (anim_level_flying_blimp_moon_smoke)
        State { len: 0.625f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
    ],
};

