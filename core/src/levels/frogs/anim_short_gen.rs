// Generado por tools/gen_animator.py desde animator_level_frogs_short.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_INTRO_START: u8 = 0;
pub const S_INTRO: u8 = 1;
pub const S_INTRO_LOOP: u8 = 2;
pub const S_INTRO_END: u8 = 3;
pub const S_IDLE: u8 = 4;
pub const S_RAGE: u8 = 5;
pub const S_RAGE_ANTICIPATE_LOOP: u8 = 6;
pub const S_RAGE_ANTICIPATE_END: u8 = 7;
pub const S_RAGE_ATTACK_LOOP: u8 = 8;
pub const S_RAGE_ATTACK_END: u8 = 9;
pub const S_ROLL: u8 = 10;
pub const S_ROLL_DELAY: u8 = 11;
pub const S_ROLL_START: u8 = 12;
pub const S_ROLL_LOOP: u8 = 13;
pub const S_ROLL_END: u8 = 14;
pub const S_CLAP: u8 = 15;
pub const S_CLAP_DELAY: u8 = 16;
pub const S_CLAP_SHOOT: u8 = 17;
pub const S_CLAP_END: u8 = 18;
pub const S_DEATH: u8 = 19;

pub const P_ONRAGE: u8 = 0; // trigger
pub const P_ONRAGEATTACK: u8 = 1; // trigger
pub const P_ONRAGEEND: u8 = 2; // trigger
pub const P_ONROLL: u8 = 3; // trigger
pub const P_ONROLLCONTINUE: u8 = 4; // trigger
pub const P_ONCLAP: u8 = 5; // trigger
pub const P_ONCLAPCONTINUE: u8 = 6; // trigger
pub const P_CLAPPING: u8 = 7; // bool
pub const P_ONDEATH: u8 = 8; // trigger

pub const EV_PLAYINTROEFFECT: u8 = 0;
pub const EV_SFXENDINTRO: u8 = 1;
pub const EV_PLAYROLLSFX: u8 = 2;
pub const EV_SHOOTCLAP: u8 = 3;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[Tr { to: 19, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 8, mode: 1, v: 0.0f32 }] }],
    states: &[
        // Intro_Start (anim_level_frogs_short_intro_init)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Intro (anim_level_frogs_short_intro_start)
        State { len: 0.37499997f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[Ev { t: 0.25f32, id: 0 }] },
        // Intro_Loop (anim_level_frogs_short_intro_loop)
        State { len: 1.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Intro_End (anim_level_frogs_short_intro_end)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[Ev { t: 0.0f32, id: 1 }] },
        // Idle (anim_level_frogs_short_idle)
        State { len: 1.4999996f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 10, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }, Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }, Tr { to: 15, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[Cond { p: 5, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Rage (anim_level_frogs_short_ragefist_start)
        State { len: 0.875f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Rage_Anticipate_Loop (anim_level_frogs_short_ragefist_anticipate_loop)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 7, has_exit: false, exit: 0.9f32, self_ok: false, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Rage_Anticipate_End (anim_level_frogs_short_ragefist_anticipate_end)
        State { len: 0.29166666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 8, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Rage_Attack_Loop (anim_level_frogs_short_ragefist_attack_loop)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 9, has_exit: false, exit: 0.9f32, self_ok: false, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Rage_Attack_End (anim_level_frogs_short_ragefist_attack_end)
        State { len: 1.1666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Roll (anim_level_frogs_short_roll_start)
        State { len: 1.2499998f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 11, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Roll_Delay (anim_level_frogs_short_roll_delay)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 12, has_exit: false, exit: 0.9f32, self_ok: false, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Roll_Start (anim_level_frogs_short_rolling_start)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 13, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[Ev { t: 0.0f32, id: 2 }] },
        // Roll_Loop (anim_level_frogs_short_rolling_loop)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 14, has_exit: false, exit: 0.9f32, self_ok: false, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Roll_End (anim_level_frogs_short_rolling_end)
        State { len: 0.9166668f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Clap (anim_level_frogs_short_clap_start)
        State { len: 1.0833333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 16, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Clap_Delay (anim_level_frogs_short_clap_delay_loop)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Clap_Shoot (anim_level_frogs_short_clap_shoot)
        State { len: 0.45833328f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 16, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }, Tr { to: 18, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 7, mode: 2, v: 0.0f32 }] }], events: &[Ev { t: 0.125f32, id: 3 }] },
        // Clap_End (anim_level_frogs_short_clap_end)
        State { len: 1.2083333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[Ev { t: 0.125f32, id: 3 }] },
        // Death (anim_level_frogs_short_death)
        State { len: 0.37499997f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};
