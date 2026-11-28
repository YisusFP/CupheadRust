// Generado por tools/gen_animator.py desde animator_level_flower_plants_venus_spawn.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_SPAWN: u8 = 0;
pub const S_PATH_A_START: u8 = 1;
pub const S_PATH_B_START: u8 = 2;
pub const S_PATH_A_CHOMP_1: u8 = 3;
pub const S_PATH_B_CHOMP_1: u8 = 4;
pub const S_DEATH: u8 = 5;
pub const S_OFF: u8 = 6;
pub const S_PATH_A_CHOMP_2: u8 = 7;
pub const S_PATH_A_CHOMP_3: u8 = 8;
pub const S_PATH_B_CHOMP_2: u8 = 9;
pub const S_PATH_B_CHOMP_3: u8 = 10;

pub const P_VARIANT: u8 = 0; // int
pub const P_MAXVARIANTS: u8 = 1; // int
pub const P_PARRY: u8 = 2; // bool
pub const P_ONDEATH: u8 = 3; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(a: &mut Animator) {
    a.set_int(0, 1);
    a.set_int(1, 3);
}

pub const EV_RANDOMISEVARIANT: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[Tr { to: 5, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }],
    states: &[
        // Spawn (anim_level_flower_plants_venus_grow_start)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 0.0f32 }] }, Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 1.0f32 }] }], events: &[] },
        // Path_A_Start (anim_level_flower_plants_venus_a_grow_end)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 0.0f32 }] }, Tr { to: 7, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 1.0f32 }] }, Tr { to: 8, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 2.0f32 }] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // Path_B_Start (anim_level_flower_plants_venus_b_grow_end)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 0.0f32 }] }, Tr { to: 9, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 1.0f32 }] }, Tr { to: 10, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 2.0f32 }] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // Path_A_Chomp_1 (anim_level_flower_plants_venus_a_chomp_1)
        State { len: 0.20833334f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Path_B_Chomp_1 (anim_level_flower_plants_venus_b_chomp_1)
        State { len: 0.4166667f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Death (anim_level_flower_plants_venus_death)
        State { len: 1.0f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: true, exit: 0.9f32, self_ok: true, conds: &[] }], events: &[] },
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Path_A_Chomp_2 (anim_level_flower_plants_venus_a_chomp_2)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Path_A_Chomp_3 (anim_level_flower_plants_venus_a_chomp_3)
        State { len: 0.5833333f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Path_B_Chomp_2 (anim_level_flower_plants_venus_b_chomp_2)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Path_B_Chomp_3 (anim_level_flower_plants_venus_b_chomp_3)
        State { len: 0.5833333f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

