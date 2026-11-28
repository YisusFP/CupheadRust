// Generado por tools/gen_animator.py desde animator_level_flower_plants_mini_flower.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_SPROUT: u8 = 0;
pub const S_FLY_LOOP_RED: u8 = 1;
pub const S_FLY_LOOP_BLUE: u8 = 2;
pub const S_SHOOTING_LOOP_RED: u8 = 3;
pub const S_SHOOTING_LOOP_BLUE: u8 = 4;
pub const S_TRANSITION_RED_TO_BLUE: u8 = 5;
pub const S_DEATH: u8 = 6;
pub const S_OFF: u8 = 7;

pub const P_VARIANT: u8 = 0; // int
pub const P_MAXVARIANTS: u8 = 1; // int
pub const P_PARRY: u8 = 2; // bool
pub const P_ONDEATH: u8 = 3; // trigger
pub const P_ONATTACK: u8 = 4; // trigger
pub const P_ONFRIENDLY: u8 = 5; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(a: &mut Animator) {
    a.set_int(1, 1);
}

pub const EV_ONINTROEND: u8 = 0;
pub const EV_STARTEDSHOOTING: u8 = 1;
pub const EV_ENDEDSHOOTING: u8 = 2;
pub const EV_SPAWNPETALS: u8 = 3;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[Tr { to: 5, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 5, mode: 1, v: 0.0f32 }] }, Tr { to: 6, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }],
    states: &[
        // Sprout (anim_level_flower_plants_mini_flower_intro)
        State { len: 0.20833334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.16666667f32, id: 0 }] },
        // Fly_Loop_Red (anim_level_flower_plants_mini_flower_fly_loop)
        State { len: 0.6666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Fly_Loop_Blue (anim_level_flower_plants_mini_flower_fly_blue)
        State { len: 0.6666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Shooting_Loop_Red (anim_level_flower_plants_mini_flower_shooting)
        State { len: 2.6666665f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.6666667f32, id: 1 }, Ev { t: 2.4166667f32, id: 2 }] },
        // Shooting_Loop_Blue (anim_level_flower_plants_mini_flower_shooting_blue)
        State { len: 2.6666665f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.6666667f32, id: 1 }, Ev { t: 2.5f32, id: 2 }] },
        // Transition_Red_To_Blue (anim_level_flower_plants_mini_flower_transition)
        State { len: 1.6666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 1.5833334f32, id: 2 }] },
        // Death (anim_level_flower_plants_mini_flower_death)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 7, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.16666667f32, id: 3 }] },
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

