// Generado por tools/gen_animator.py desde ClamMain.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_OFF: u8 = 0;
pub const S_SLOW: u8 = 1;
pub const S_SHOOT: u8 = 2;
pub const S_FAST: u8 = 3;
pub const S_SLOW_2: u8 = 4;

pub const P_ONPOPUP: u8 = 0; // trigger
pub const P_ONSLOWDOWN: u8 = 1; // trigger
pub const P_SHOOT: u8 = 2; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_SHOOT: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Slow (anim_platforming_clam_spin_slow)
        State { len: 0.625f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }, Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Shoot (anim_platforming_clam_attack)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.16666667f32, id: 0 }] },
        // Fast (anim_platforming_clam_spin_fast)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Slow_2 (anim_platforming_clam_spin_slow_2)
        State { len: 0.50000006f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }, Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
    ],
};
