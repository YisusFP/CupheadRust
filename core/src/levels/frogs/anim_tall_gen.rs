// Generado por tools/gen_animator.py desde animator_level_frogs_tall.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_INTRO_START: u8 = 0;
pub const S_IDLE: u8 = 1;
pub const S_FAN: u8 = 2;
pub const S_SPIT: u8 = 3;
pub const S_INTRO: u8 = 4;
pub const S_FAN_ATTACK: u8 = 5;
pub const S_FAN_END: u8 = 6;
pub const S_SPIT_DELAY: u8 = 7;
pub const S_SPIT_SHOOT: u8 = 8;
pub const S_SPIT_BUILDUP: u8 = 9;
pub const S_SPIT_DELAY_END: u8 = 10;
pub const S_SPIT_SHOOT_REPEAT: u8 = 11;
pub const S_SPIT_SHOOT_END: u8 = 12;
pub const S_MORPH: u8 = 13;
pub const S_MORPH_LOOP: u8 = 14;
pub const S_MORPH_END: u8 = 15;
pub const S_DEATH: u8 = 16;

pub const P_ONFANEND: u8 = 0; // trigger
pub const P_ONFANSTART: u8 = 1; // trigger
pub const P_ONFIREFLYSTART: u8 = 2; // trigger
pub const P_FIREFLYCOUNT: u8 = 3; // int
pub const P_ENDFIREFLY: u8 = 4; // bool
pub const P_ONFIREFLY: u8 = 5; // trigger
pub const P_ONMORPHCONTINUE: u8 = 6; // trigger
pub const P_ONDEATH: u8 = 7; // trigger

pub const EV_SHOOTFIREFLY: u8 = 0;
pub const EV_MORPHSFX: u8 = 1;
pub const EV_ONMORPHANIMATIONCOMPLETE: u8 = 2;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[Tr { to: 16, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 7, mode: 1, v: 0.0f32 }] }],
    states: &[
        // Intro_Start (anim_level_frogs_tall_intro_start)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Idle (anim_level_frogs_tall_idle)
        State { len: 1.4999996f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }, Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[Cond { p: 5, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Fan (anim_level_frogs_tall_fan_start)
        State { len: 2.1666665f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Spit (anim_level_frogs_tall_spit_start)
        State { len: 0.5833334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 9, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Intro (anim_level_frogs_tall_intro_full)
        State { len: 0.9166667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Fan_Attack (anim_level_frogs_tall_fan_attack)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: false, exit: 0.9f32, self_ok: false, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Fan_End (anim_level_frogs_tall_fan_end)
        State { len: 1.6666662f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Spit_Delay (anim_level_frogs_tall_spit_delay)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 10, has_exit: false, exit: 0.9f32, self_ok: false, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Spit_Shoot (anim_level_frogs_tall_spit_shoot)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 11, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[Cond { p: 3, mode: 6, v: 0.0f32 }, Cond { p: 4, mode: 2, v: 0.0f32 }] }, Tr { to: 12, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[Cond { p: 3, mode: 6, v: 0.0f32 }, Cond { p: 4, mode: 1, v: 0.0f32 }] }], events: &[Ev { t: 0.083333336f32, id: 0 }] },
        // Spit_Buildup (anim_level_frogs_tall_spit_start_buildup)
        State { len: 0.6666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 7, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Spit_Delay_End (anim_level_frogs_tall_spit_delay_end)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 8, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Spit_Shoot_Repeat (anim_level_frogs_tall_spit_shoot_repeat)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 9, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Spit_Shoot_End (anim_level_frogs_tall_spit_shoot_end)
        State { len: 0.5416666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Morph (anim_level_frogs_tall_morph_start)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 14, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
        // Morph_Loop (anim_level_frogs_tall_morph_wait_loop)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 15, has_exit: false, exit: 0.9f32, self_ok: false, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Morph_End (anim_level_frogs_tall_morph_end)
        State { len: 1.0416667f32, looped: true, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.0f32, id: 1 }, Ev { t: 1.0f32, id: 2 }] },
        // Death (anim_level_frogs_tall_death)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};
