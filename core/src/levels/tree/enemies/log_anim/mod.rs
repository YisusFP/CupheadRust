//! Animator de los troncos Logstacker_A..F (GENERADOS por `tools/gen_animator.py <controller> log_anim/<x>.rs`, uno por
//! prefab). En la escena el estado Pick elige Idle o Idle_Legs con `hasLegs` antes de la primera fila de la traza; el
//! controller exportado de Logstacker_A perdio esas condiciones, asi que el tronco arranca directamente en su estado.
#![allow(dead_code)]
#[rustfmt::skip]
pub mod a;
#[rustfmt::skip]
pub mod b;
#[rustfmt::skip]
pub mod c;
#[rustfmt::skip]
pub mod d;
#[rustfmt::skip]
pub mod e;
#[rustfmt::skip]
pub mod f;

use crate::animctl::AnimTable;

/// Tabla de cada LOG_TYPES.
pub static TABLES: [&AnimTable; 6] = [&a::TABLE, &b::TABLE, &c::TABLE, &d::TABLE, &e::TABLE, &f::TABLE];

/// Estados de cada tipo: (Idle, Idle_Legs, Attack, Attack_Legs); los que no disparan repiten el idle.
pub const STATES: [(u8, u8, u8, u8); 6] = [
    (a::S_A_IDLE, a::S_A_IDLE_LEGS, a::S_A_ATTACK, a::S_A_ATTACK_LEGS),
    (b::S_B_IDLE, b::S_B_LEGS_IDLE, b::S_B_ATTACK, b::S_B_LEGS_ATTACK),
    (c::S_C_IDLE, c::S_C_LEGS_IDLE, c::S_C_ATTACK, c::S_C_LEGS_ATTACK),
    (
        d::S_ANIM_PLATFORMING_LOG_D_IDLE,
        d::S_ANIM_PLATFORMING_LOG_D_LEGSIDLE,
        d::S_ANIM_PLATFORMING_LOG_D_IDLE,
        d::S_ANIM_PLATFORMING_LOG_D_LEGSIDLE,
    ),
    (
        e::S_ANIM_PLATFORMING_LOG_E_IDLE,
        e::S_ANIM_PLATFORMING_LOG_E_LEGS_IDLE,
        e::S_ANIM_PLATFORMING_LOG_E_IDLE,
        e::S_ANIM_PLATFORMING_LOG_E_LEGS_IDLE,
    ),
    (
        f::S_ANIM_PLATFORMING_LOG_F_IDLE,
        f::S_ANIM_PLATFORMING_LOG_F_LEGS_IDLE,
        f::S_ANIM_PLATFORMING_LOG_F_IDLE,
        f::S_ANIM_PLATFORMING_LOG_F_LEGS_IDLE,
    ),
];

/// Parametros comunes a los tres que disparan (mismo indice en a, b y c).
pub const P_ONSHOOT: u8 = a::P_ONSHOOT;
pub const EV_SHOOT: u8 = a::EV_SHOOT;
const _: () = assert!(a::P_ONSHOOT == b::P_ONSHOOT && b::P_ONSHOOT == c::P_ONSHOOT);
const _: () = assert!(a::EV_SHOOT == b::EV_SHOOT && b::EV_SHOOT == c::EV_SHOOT);

/// Nombre del clip de un estado (para el arnes).
pub fn clip(ty: usize, st: u8) -> &'static str {
    const NAMES: [[&str; 2]; 6] = [
        ["anim_platforming_log_a_idle", "anim_platforming_log_a_attack"],
        ["anim_platforming_log_b_idle", "anim_platforming_log_b_attack"],
        ["anim_platforming_log_c_idle", "anim_platforming_log_c_attack"],
        ["anim_platforming_log_d_idle", "anim_platforming_log_d_idle"],
        ["anim_platforming_log_e_idle", "anim_platforming_log_e_idle"],
        ["anim_platforming_log_f_idle", "anim_platforming_log_f_idle"],
    ];
    let (i, il, a, al) = STATES[ty];
    match st {
        s if s == il && il != i => LEGS[ty][0],
        s if s == al && al != a => LEGS[ty][1],
        s if s == a && a != i => NAMES[ty][1],
        _ => NAMES[ty][0],
    }
}

const LEGS: [[&str; 2]; 6] = [
    ["anim_platforming_log_a_legs_idle", "anim_platforming_log_a_legs_attack"],
    ["anim_platforming_log_b_legs_idle", "anim_platforming_log_b_legs_attack"],
    ["anim_platforming_log_c_legs_idle", "anim_platforming_log_c_legs_attack"],
    ["anim_platforming_log_d_legs_idle", "anim_platforming_log_d_legs_idle"],
    ["anim_platforming_log_e_legs_idle", "anim_platforming_log_e_legs_idle"],
    ["anim_platforming_log_f_legs_idle", "anim_platforming_log_f_legs_idle"],
];

/// Estado del clip `name` del tipo `ty` (para alinear con la traza).
pub fn state_of(ty: usize, name: &str) -> Option<u8> {
    let (i, il, a, al) = STATES[ty];
    [i, il, a, al].into_iter().find(|&s| clip(ty, s) == name)
}

/// Duracion del clip `name` de cualquier tronco (para el deltaTime del arnes).
pub fn clip_len(name: &str) -> Option<f32> {
    (0..6).find_map(|ty| state_of(ty, name).map(|st| TABLES[ty].states[st as usize].len))
}
