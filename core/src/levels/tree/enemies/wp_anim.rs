// Generado por tools/gen_animator.py desde Woodpecker.controller (ASSETS=<ExportedProject/Assets>). NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_OFF: u8 = 0;
pub const S_ATTACK_WARNING: u8 = 1;
pub const S_ATTACK: u8 = 2;
pub const S_MOVING_UP: u8 = 3;
pub const S_MOVING_DOWN: u8 = 4;
pub const S_L1_OFF: u8 = 0;
pub const S_L1_FX: u8 = 1;

pub const P_MOVINGDOWN: u8 = 0; // bool
pub const P_ISATTACKING: u8 = 1; // bool
pub const P_CONTINUE: u8 = 2; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_SOUNDWOODPECKERSTART: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Attack_Warning (anim_platforming_woodpecker_attack_warning)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Attack (anim_platforming_woodpecker_attack_start)
        State { len: 0.29166666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 2, v: 0.0f32 }] }], events: &[Ev { t: 0.041666668f32, id: 0 }] },
        // Moving_Up (anim_platforming_woodpecker_moving_up)
        State { len: 0.41666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 2, v: 0.0f32 }] }], events: &[] },
        // Moving_Down (anim_platforming_woodpecker_moving_down)
        State { len: 0.13333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
    ],
};

pub static TABLE_L1: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // FX (anim_platforming_woodpecker_fx)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 2, v: 0.0f32 }] }], events: &[] },
    ],
};

