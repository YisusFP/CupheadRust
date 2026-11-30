// Generado por tools/gen_animator.py desde animator_level_flying_blimp_trail.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_PICK: u8 = 0;
pub const S_TRAIL_2: u8 = 1;
pub const S_TRAIL_3: u8 = 2;
pub const S_TRAIL_1: u8 = 3;

pub const P_PICKANI: u8 = 0; // int

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_ONEFFECTCOMPLETE: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Pick (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 0.1f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 0.0f32 }] }, Tr { to: 1, has_exit: true, exit: 0.1f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 1.0f32 }] }, Tr { to: 2, has_exit: true, exit: 0.1f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 2.0f32 }] }], events: &[] },
        // Trail_2 (anim_level_flying_blimp_sagittarius_star_trail_2)
        State { len: 0.5416667f32, looped: false, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.5f32, id: 0 }] },
        // Trail_3 (anim_level_flying_blimp_sagittarius_star_trail_3)
        State { len: 0.5416667f32, looped: false, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.5f32, id: 0 }] },
        // Trail_1 (anim_level_flying_blimp_sagittarius_star_trail)
        State { len: 0.5416667f32, looped: false, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.5f32, id: 0 }] },
    ],
};

