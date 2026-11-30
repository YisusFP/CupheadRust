// Generado por tools/gen_animator.py desde animator_level_flying_blimp_UFO_B.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_OFF: u8 = 0;
pub const S_BEAM_START: u8 = 1;
pub const S_BEAM: u8 = 2;
pub const S_BEAM_END: u8 = 3;
pub const S_WARNING: u8 = 4;
pub const S_L1_MOVE: u8 = 0;

pub const P_CONTINUE: u8 = 0; // trigger
pub const P_END: u8 = 1; // trigger
pub const P_STARTBEAM: u8 = 2; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}


pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Beam_Start (anim_level_flying_blimp_ufo_b_beam_start)
        State { len: 0.083333336f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Beam (anim_level_flying_blimp_ufo_b_beam)
        State { len: 0.20833334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Beam_End (anim_level_flying_blimp_ufo_b_beam_end)
        State { len: 0.3333333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 0.24999994f32, self_ok: true, conds: &[] }], events: &[] },
        // Warning (anim_level_flying_blimp_ufo_b_warning)
        State { len: 0.375f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 0.3333333f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
    ],
};

pub static TABLE_L1: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Move (anim_level_flying_blimp_ufo_b_move)
        State { len: 0.6666667f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

