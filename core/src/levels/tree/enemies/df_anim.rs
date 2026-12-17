// Generado por tools/gen_animator.py desde Dragonfly.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_IDLE: u8 = 0;
pub const S_WARNING_START: u8 = 1;
pub const S_WARNING_LOOP: u8 = 2;
pub const S_WARNING_END: u8 = 3;
pub const S_ATTACK_START: u8 = 4;
pub const S_ATTACK_LOOP: u8 = 5;
pub const S_ATTACK_END: u8 = 6;
pub const S_ATTACK_TO_IDLE: u8 = 7;
pub const S_DEATH: u8 = 8;

pub const P_SHOOT: u8 = 0; // trigger
pub const P_CONTINUE: u8 = 1; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_SOUNDDRAGONFLYATTACKWARNING: u8 = 0;
pub const EV_SOUNDDRAGONFLYATTACKSTART: u8 = 1;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Idle (anim_platforming_dragonfly_idle)
        State { len: 0.8333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Warning_Start (anim_platforming_dragonfly_attack_warning_start)
        State { len: 0.375f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 0 }] },
        // Warning_Loop (anim_platforming_dragonfly_attack_warning_loop)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Warning_End (anim_platforming_dragonfly_attack_warning_end)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Attack_Start (anim_platforming_dragonfly_attack_start)
        State { len: 0.20833334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 1 }] },
        // Attack_Loop (anim_platforming_dragonfly_attack_loop)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Attack_End (anim_platforming_dragonfly_attack_end)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 7, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Attack_To_Idle (anim_platforming_dragonfly_attack_to_idle)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // Death (anim_platforming_dragonfly_death)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

