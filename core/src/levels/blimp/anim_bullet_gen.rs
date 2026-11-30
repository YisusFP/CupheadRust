// Generado por tools/gen_animator.py desde animator_level_flying_blimp_enemy_projectile.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_BULLET_1: u8 = 0;
pub const S_BULLET_2: u8 = 1;
pub const S_BULLET_3: u8 = 2;
pub const S_BULLET_1_DEATH: u8 = 3;
pub const S_BULLET_2_DEATH: u8 = 4;
pub const S_BULLET_3_DEATH: u8 = 5;

pub const P_DEAD: u8 = 0; // trigger
pub const P_MAXVARIANTS: u8 = 1; // int
pub const P_VARIANT: u8 = 2; // int
pub const P_PARRY: u8 = 3; // bool
pub const P_ONDEATH: u8 = 4; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}


pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Bullet_1 (anim_level_flying_blimp_enemy_bullet_1)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 3, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Bullet_2 (anim_level_flying_blimp_enemy_bullet_2)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Bullet_3 (anim_level_flying_blimp_enemy_bullet_3)
        State { len: 0.41666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: false, exit: 0.0f32, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Bullet_1_Death (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Bullet_2_Death (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Bullet_3_Death (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

