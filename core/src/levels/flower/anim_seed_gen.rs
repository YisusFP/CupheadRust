// Generado por tools/gen_animator.py desde animator_level_flower_enemy_seed.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_SEEDFALLING: u8 = 0;
pub const S_GROUND_BURST_END: u8 = 1;
pub const S_GROUND_BURST_START: u8 = 2;
pub const S_OFF: u8 = 3;
pub const S_VENUS_FALLING_ONE: u8 = 4;
pub const S_VENUS_FALLING_TWO: u8 = 5;
pub const S_VENUS_FALLING_THREE: u8 = 6;
pub const S_CHOMPER_FALLING_ONE: u8 = 7;
pub const S_CHOMPER_FALLING_TWO: u8 = 8;
pub const S_CHOMPER_FALLING_THREE: u8 = 9;
pub const S_MINIFLOWER_FALLING_ONE: u8 = 10;
pub const S_MINIFLOWER_FALLING_TWO: u8 = 11;
pub const S_MINIFLOWER_FALLING_THREE: u8 = 12;
pub const S_CHOMPER: u8 = 13;
pub const S_VENUS: u8 = 14;
pub const S_MINIFLOWER: u8 = 15;
pub const S_CHOMPER_LANDING: u8 = 16;
pub const S_VENUS_LANDING: u8 = 17;
pub const S_MINI_FLOWER_LAND: u8 = 18;
pub const S_FALLING_FINISHED: u8 = 19;
pub const S_L1_OFF: u8 = 0;
pub const S_L1_TRIGGER_VINE: u8 = 1;
pub const S_L1_VINE_SPROUT_A: u8 = 2;
pub const S_L1_VINE_SPROUT_B: u8 = 3;
pub const S_L1_VINE_SPROUT_C: u8 = 4;
pub const S_L1_GROUND_BURST: u8 = 5;

pub const P_VARIANT: u8 = 0; // int
pub const P_MAXVARIANTS: u8 = 1; // int
pub const P_PARRY: u8 = 2; // bool
pub const P_ONDEATH: u8 = 3; // trigger
pub const P_LANDED: u8 = 4; // trigger
pub const P_TYPE: u8 = 5; // int

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(a: &mut Animator) {
    a.set_int(1, 3);
    a.set_int(5, 4);
}

pub const EV_GROUNDPOPAUDIO: u8 = 0;
pub const EV_TRIGGERVINE: u8 = 1;
pub const EV_VINEGROWSMALLAUDIO: u8 = 2;
pub const EV_ONSPAWNPLANT: u8 = 3;
pub const EV_VINEGROWMEDIUMAUDIO: u8 = 4;
pub const EV_VINEGROWLARGEAUDIO: u8 = 5;
pub const EV_ONDEATH: u8 = 6;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // SeedFalling (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 13, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 0.0f32 }] }, Tr { to: 14, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 1.0f32 }] }, Tr { to: 15, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 5, mode: 6, v: 2.0f32 }] }], events: &[] },
        // Ground_Burst_End (anim_level_flower_plants_vine_groundburst_end)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Ground_Burst_Start (anim_level_flower_plants_vine_groundburst_start)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 0 }, Ev { t: 0.41666666f32, id: 1 }] },
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Venus_Falling_One (anim_level_flower_man_plants_venus_one)
        State { len: 1.8333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 17, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Venus_Falling_Two (anim_level_flower_man_plants_venus_two)
        State { len: 1.8333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 17, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Venus_Falling_Three (anim_level_flower_man_plants_venus_three)
        State { len: 1.8333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 17, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Chomper_Falling_One (anim_level_flower_man_plants_chomper_seed_one)
        State { len: 1.8333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 16, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Chomper_Falling_Two (anim_level_flower_man_plants_chomper_seed_two)
        State { len: 1.8333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 16, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Chomper_Falling_Three (anim_level_flower_man_plants_chomper_seed_three)
        State { len: 1.8333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 16, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // MiniFlower_Falling_One (anim_level_flower_man_plants_mini_flower_one)
        State { len: 1.8333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 18, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // MiniFlower_Falling_Two (anim_level_flower_man_plants_mini_flower_two)
        State { len: 1.8333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 18, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // MiniFlower_Falling_Three (anim_level_flower_man_plants_mini_flower_three)
        State { len: 1.8333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 18, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Chomper (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 7, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 0.0f32 }] }, Tr { to: 8, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 1.0f32 }] }, Tr { to: 9, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 2.0f32 }] }], events: &[] },
        // Venus (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 0.0f32 }] }, Tr { to: 5, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 1.0f32 }] }, Tr { to: 6, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 2.0f32 }] }], events: &[] },
        // MiniFlower (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 10, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 0.0f32 }] }, Tr { to: 11, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 1.0f32 }] }, Tr { to: 12, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 2.0f32 }] }], events: &[] },
        // Chomper_Landing (anim_level_flower_man_plants_chomper_landing)
        State { len: 0.8333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 19, has_exit: true, exit: 0.9552814f32, self_ok: true, conds: &[] }], events: &[] },
        // Venus_Landing (anim_level_flower_man_plants_venus_landing)
        State { len: 0.8333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 19, has_exit: true, exit: 0.95934665f32, self_ok: true, conds: &[] }], events: &[] },
        // Mini_Flower_Land (anim_level_flower_man_plants_mini_flower_landing)
        State { len: 0.8333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 19, has_exit: true, exit: 0.95934665f32, self_ok: true, conds: &[] }], events: &[] },
        // Falling Finished (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

pub static TABLE_L1: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Trigger_Vine (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 0.0f32 }] }, Tr { to: 3, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 1.0f32 }] }, Tr { to: 4, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 2.0f32 }] }], events: &[] },
        // Vine_Sprout_A (anim_level_flower_plants_venus_vine_a_sprout)
        State { len: 2.8333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 2 }, Ev { t: 0.8333333f32, id: 3 }] },
        // Vine_Sprout_B (anim_level_flower_plants_venus_vine_b_sprout)
        State { len: 2.8333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 4 }, Ev { t: 0.8333333f32, id: 3 }] },
        // Vine_Sprout_C (anim_level_flower_plants_venus_vine_c_sprout)
        State { len: 3.0f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 5 }, Ev { t: 1.0f32, id: 3 }] },
        // Ground_Burst (anim_level_flower_plants_vine_groundburst)
        State { len: 0.33333334f32, looped: true, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.25f32, id: 6 }] },
    ],
};

