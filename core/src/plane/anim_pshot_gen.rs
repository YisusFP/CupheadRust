// Generado por tools/gen_animator.py desde animator_player_plane_weapon_peashot_basic.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_ISCH: u8 = 0;
pub const S_B: u8 = 1;
pub const S_C: u8 = 2;
pub const S_DIE: u8 = 3;
pub const S_A_MM: u8 = 4;
pub const S_B_MM: u8 = 5;
pub const S_C_MM: u8 = 6;
pub const S_A: u8 = 7;

pub const P_VARIANT: u8 = 0; // int
pub const P_MAXVARIANTS: u8 = 1; // int
pub const P_ONDEATH: u8 = 2; // trigger
pub const P_ISCH: u8 = 3; // bool

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(a: &mut Animator) {
    a.set_int(1, 3);
}

pub const EV_ONDIEANIMATIONCOMPLETE: u8 = 0;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[Tr { to: 3, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }],
    states: &[
        // IsCH (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 0.01f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 0.0f32 }, Cond { p: 3, mode: 2, v: 0.0f32 }] }, Tr { to: 5, has_exit: true, exit: 0.01f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 1.0f32 }, Cond { p: 3, mode: 2, v: 0.0f32 }] }, Tr { to: 6, has_exit: true, exit: 0.01f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 2.0f32 }, Cond { p: 3, mode: 2, v: 0.0f32 }] }, Tr { to: 7, has_exit: true, exit: 0.01f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 0.0f32 }, Cond { p: 3, mode: 1, v: 0.0f32 }] }, Tr { to: 1, has_exit: true, exit: 0.01f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 1.0f32 }, Cond { p: 3, mode: 1, v: 0.0f32 }] }, Tr { to: 2, has_exit: true, exit: 0.01f32, self_ok: true, conds: &[Cond { p: 0, mode: 6, v: 2.0f32 }, Cond { p: 3, mode: 1, v: 0.0f32 }] }], events: &[] },
        // B (anim_player_plane_weapon_peashot_basic_b)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // C (anim_player_plane_weapon_peashot_basic_c)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Die (anim_player_plane_weapon_peashot_basic_die)
        State { len: 0.625f32, looped: true, speed: 1.0f32, trans: &[], events: &[Ev { t: 0.33333334f32, id: 0 }] },
        // A_MM (anim_player_plane_weapon_peashot_basic_a_mm)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // B_MM (anim_player_plane_weapon_peashot_basic_b_mm)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // C_MM (anim_player_plane_weapon_peashot_basic_c_mm)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // A (anim_player_plane_weapon_peashot_basic_a)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

