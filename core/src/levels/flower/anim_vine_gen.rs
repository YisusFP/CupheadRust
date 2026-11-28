// Generado por tools/gen_animator.py desde animator_level_flower_phase_two_back_vinehand.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_FRONT_START: u8 = 0;
pub const S_FRONT_FIRST_HOLD: u8 = 1;
pub const S_FRONT_GROW: u8 = 2;
pub const S_FRONT_SECOND_HOLD: u8 = 3;
pub const S_FRONT_RETRACT: u8 = 4;
pub const S_L1_OFF: u8 = 0;
pub const S_L1_BACK_FIRST_HOLD: u8 = 1;
pub const S_L1_BACK_GROW: u8 = 2;
pub const S_L1_BACK_SECOND_HOLD: u8 = 3;
pub const S_L1_BACK_RETRACT: u8 = 4;
pub const S_L1_BACK_START: u8 = 5;

pub const P_ONHOLD: u8 = 0; // bool
pub const P_CONTINUEBACKANIMATION: u8 = 1; // trigger
pub const P_VARIANT: u8 = 2; // int
pub const P_MAXVARIANTS: u8 = 3; // int
pub const P_PARRY: u8 = 4; // bool
pub const P_ONDEATH: u8 = 5; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(a: &mut Animator) {
    a.set_int(3, 1);
}

pub const EV_CONTINUEBACKANIMATION: u8 = 0;
pub const EV_SOUNDVINEHANDGROW: u8 = 1;
pub const EV_ONHOLD: u8 = 2;
pub const EV_SOUNDVINEHANDGROWCONTINUE: u8 = 3;
pub const EV_SOUNDVINEHANDGROWRETRACT: u8 = 4;
pub const EV_ONRETRACTED: u8 = 5;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Front Start (anim_level_flower_phase_two_front_vinehand_start)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 0 }, Ev { t: 0.0f32, id: 1 }, Ev { t: 0.29166666f32, id: 2 }] },
        // Front First Hold (anim_level_flower_phase_two_front_vinehand_first_hold)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 2, v: 0.0f32 }] }], events: &[] },
        // Front Grow (anim_level_flower_phase_two_front_vinehand_grow)
        State { len: 0.29166666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 3 }, Ev { t: 0.25f32, id: 2 }] },
        // Front Second Hold (anim_level_flower_phase_two_front_vinehand_second_hold)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 2, v: 0.0f32 }] }], events: &[] },
        // Front Retract (anim_level_flower_phase_two_front_vinehand_retract)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.0f32, id: 0 }, Ev { t: 0.0f32, id: 4 }, Ev { t: 0.45833334f32, id: 5 }] },
    ],
};

pub static TABLE_L1: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Back First Hold (anim_level_flower_phase_two_back_vinehand_first_hold)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 2, v: 0.0f32 }] }], events: &[] },
        // Back Grow (anim_level_flower_phase_two_back_vinehand_grow)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Back Second Hold (anim_level_flower_phase_two_back_vinehand_second_hold)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Back Retract (anim_level_flower_phase_two_back_vinehand_restract)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Back Start (anim_level_flower_phase_two_back_vinehand_start)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
    ],
};

