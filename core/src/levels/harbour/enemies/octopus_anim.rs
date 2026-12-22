// Generado por tools/gen_animator.py desde Octopus.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_IDLE: u8 = 0;
pub const S_SHOOT: u8 = 1;
pub const S_L1_SHINE_A1: u8 = 0;
pub const S_L1_SHINE_B1: u8 = 1;
pub const S_L1_SHINE_B2: u8 = 2;
pub const S_L1_SHINE_A2: u8 = 3;
pub const S_L2_TENTACLES_OFF: u8 = 0;
pub const S_L2_TENTACLES_FAST: u8 = 1;
pub const S_L2_TENTACLES_IDLE: u8 = 2;
pub const S_L3_SPLASH_OFF: u8 = 0;
pub const S_L3_SPLASH: u8 = 1;
pub const S_L4_OFF: u8 = 0;
pub const S_L4_SQUISH_START: u8 = 1;
pub const S_L4_SQUISH_END: u8 = 2;
pub const S_L4_SQUISH: u8 = 3;
pub const S_L5_WINCE_OFF: u8 = 0;
pub const S_L5_TUCK_WINCE: u8 = 1;
pub const S_L5_IDLE_WINCE: u8 = 2;
pub const S_L5_TUCK_WINCE_END: u8 = 3;

pub const P_SHOOT: u8 = 0; // trigger
pub const P_STARTOCTOPUS: u8 = 1; // trigger
pub const P_PLAYERON: u8 = 2; // bool
pub const P_PLAYERSHOOTING: u8 = 3; // trigger
pub const P_STARTTENTACLES: u8 = 4; // trigger
pub const P_ISHIT: u8 = 5; // bool
pub const P_ENDOCTOPUS: u8 = 6; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_SHOOT: u8 = 0;
pub const EV_TENTACLEBACKSWITCH: u8 = 1;
pub const EV_TENTACLEFRONTSWITCH: u8 = 2;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Idle (anim_platforming_level_octopus_idle)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }, Tr { to: 1, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Shoot (anim_platforming_level_octopus_shoot)
        State { len: 0.4583333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.125f32, id: 0 }] },
    ],
};
