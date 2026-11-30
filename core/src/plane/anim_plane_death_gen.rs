// Generado por tools/gen_animator.py desde animator_player_plane_death.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_START: u8 = 0;
pub const S_PLANE_START: u8 = 1;
pub const S_PLANE_IDLE: u8 = 2;
pub const S_PLANE_REVIVE_PARRY: u8 = 3;
pub const S_PLANE_REVIVE_STEAL: u8 = 4;
pub const S_PLANE_IDLE_NO_PARRY: u8 = 5;

pub const P_ONIDLE: u8 = 0; // trigger
pub const P_ONPARRY: u8 = 1; // trigger
pub const P_ONSTEAL: u8 = 2; // trigger
pub const P_MODE: u8 = 3; // int
pub const P_CANPARRY: u8 = 4; // bool
pub const P_ONPARRYTUTORIAL: u8 = 5; // trigger
pub const P_ONSTARTTUTORIAL: u8 = 6; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_ONANIMATIONCOMPLETEPLANE: u8 = 0;
pub const EV_ONREVIVEPARRYANIMCOMPLETE: u8 = 1;
pub const EV_ONREVIVESTEALANIMCOMPLETE: u8 = 2;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Start (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 3, v: 0.0f32 }] }], events: &[] },
        // Plane_Start (anim_player_death_plane_start)
        State { len: 0.29166666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }, Cond { p: 4, mode: 1, v: 0.0f32 }] }, Tr { to: 0, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 4, v: 1.0f32 }] }, Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }, Cond { p: 4, mode: 2, v: 0.0f32 }] }], events: &[Ev { t: 0.20833333f32, id: 0 }] },
        // Plane_Idle (anim_player_death_plane_idle)
        State { len: 1.0f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }, Tr { to: 3, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Plane_Revive_Parry (anim_player_death_plane_revive_parry)
        State { len: 1.75f32, looped: true, speed: 1.0f32, trans: &[], events: &[Ev { t: 1.7083334f32, id: 1 }] },
        // Plane_Revive_Steal (anim_player_death_plane_revive_steal)
        State { len: 0.6666667f32, looped: true, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.625f32, id: 2 }] },
        // Plane_Idle_No_Parry (anim_player_death_plane_idle_no_parry)
        State { len: 1.0f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

