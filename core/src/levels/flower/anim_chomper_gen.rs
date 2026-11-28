// Generado por tools/gen_animator.py desde animator_level_flower_plants_chomper.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_SPROUT_START: u8 = 0;
pub const S_SPROUT_END: u8 = 1;
pub const S_OFF: u8 = 2;
pub const S_L1_OFF: u8 = 0;
pub const S_L1_TRIGGER_PLANT: u8 = 1;
pub const S_L1_IDLE_1: u8 = 2;
pub const S_L1_IDLE_2: u8 = 3;
pub const S_L1_IDLE_3: u8 = 4;
pub const S_L1_DEATH: u8 = 5;

pub const P_VARIANT: u8 = 0; // int
pub const P_MAXVARIANTS: u8 = 1; // int
pub const P_PARRY: u8 = 2; // bool
pub const P_ONDEATH: u8 = 3; // trigger
pub const P_LANDED: u8 = 4; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(a: &mut Animator) {
    a.set_int(1, 3);
}

pub const EV_SPAWNCHOMPER: u8 = 0;
pub const EV_ONDEATH: u8 = 1;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Sprout_Start (anim_level_flower_plants_chomper_start)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.20833333f32, id: 0 }] },
        // Sprout_End (anim_level_flower_plants_vine_groundburst)
        State { len: 0.33333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 0.25f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.25f32, id: 1 }] },
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

pub static TABLE_L1: AnimTable = AnimTable {
    default: 0,
    any: &[Tr { to: 5, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Trigger_Plant (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 0.0f32 }] }, Tr { to: 3, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 1.0f32 }] }, Tr { to: 4, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 2.0f32 }] }], events: &[] },
        // idle_1 (anim_level_flower_plants_chomper_idle_1)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // idle_2 (anim_level_flower_plants_chomper_idle_2)
        State { len: 0.41666666f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // idle_3 (anim_level_flower_plants_chomper_idle_3)
        State { len: 0.4583333f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Death (anim_level_flower_plants_chomper_death)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
    ],
};

