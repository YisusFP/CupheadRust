// Generado por tools/gen_animator.py desde Crab.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_PICK: u8 = 0;
pub const S_TURN_LEFT: u8 = 1;
pub const S_WALK_BACK: u8 = 2;
pub const S_TURN_RIGHT: u8 = 3;
pub const S_IDLE_RIGHT: u8 = 4;
pub const S_WALK_BACK_RIGHT: u8 = 5;
pub const S_IDLE_LEFT: u8 = 6;
pub const S_TURN: u8 = 7;

pub const P_GOINGLEFT: u8 = 0; // bool
pub const P_WALKINGBACK: u8 = 1; // bool

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}


pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Pick (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: true, exit: 0.1f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }, Tr { to: 4, has_exit: true, exit: 0.1f32, self_ok: true, conds: &[Cond { p: 0, mode: 2, v: 0.0f32 }] }], events: &[] },
        // Turn_Left (anim_platforming_crab_turn)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 2, v: 0.0f32 }] }, Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Walk_Back (anim_platforming_crab_walk_back)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Turn_Right (anim_platforming_crab_turn_right)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 2, v: 0.0f32 }] }, Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Idle_Right (anim_platforming_crab_idle_right)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Walk_Back_Right (anim_platforming_crab_walk_back_right)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Idle_Left (anim_platforming_crab_idle)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Turn (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 2, v: 0.0f32 }] }, Tr { to: 3, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
    ],
};
