// Generado por tools/gen_animator.py desde animator_level_flying_blimp_enemyb.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_ENEMY_IDLE: u8 = 0;
pub const S_ENEMY_ATTACK: u8 = 1;
pub const S_ENEMY_TURN: u8 = 2;
pub const S_ENEMY_EXPLODE: u8 = 3;
pub const S_OFF: u8 = 4;


/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_FIRESPREADSHOT: u8 = 0;
pub const EV_FLIPENEMY: u8 = 1;
pub const EV_CREATEPIECES: u8 = 2;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Enemy_Idle (anim_level_flying_blimp_enemy_b_idle)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // Enemy_Attack (anim_level_flying_blimp_enemy_b_attack)
        State { len: 0.7083334f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.29166666f32, id: 0 }] },
        // Enemy_Turn (anim_level_flying_blimp_enemy_b_turn)
        State { len: 0.3333333f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.29166666f32, id: 1 }] },
        // Enemy_Explode (anim_level_flying_blimp_enemy_explode_2)
        State { len: 0.625f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.041666668f32, id: 2 }] },
        // OFF (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

