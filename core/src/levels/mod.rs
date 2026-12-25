pub mod common;
pub mod mermaid;
pub mod pool;
pub mod seq;
pub mod flower;
pub mod forest;
mod hooks;
pub mod rand;
pub use hooks::{LEVEL_WORDS, hooks};
pub mod blimp;
pub mod devil;
pub mod dice_gate;
pub mod djimmi;
pub mod frogs;
pub mod funhouse;
pub mod grim;
pub mod harbour;
pub mod mountain;
pub mod sally;
pub mod mausoleum;
pub mod shmup_tutorial;
pub mod slime;
pub mod train;
pub mod tree;
pub mod anim;
pub mod baroness;
pub mod bee;
pub mod beam;
pub mod boss;
pub mod chain;
pub mod circus;
pub mod clown;
pub mod custom;
pub mod hitbox;
pub mod minion;
pub mod mouse;
pub mod path;
pub mod pattern;
pub mod pirate;
pub mod pit;
pub mod platform;
pub mod proj;
pub mod rider;
pub mod script;

use crate::types::*;

/// Niveles de plataformas (run and gun): motor de LevelPlayerMotor con raycasts y camara Path.
pub fn is_platforming(level_id: u8) -> bool {
    matches!(
        level_id,
        LEVEL_FOREST | LEVEL_TREE | LEVEL_CIRCUS | LEVEL_FUNHOUSE | LEVEL_MOUNTAIN | LEVEL_HARBOUR
    )
}

/// AbstractCupheadCamera.CalculateContainsBounds(pad).Contains(p) en un nivel de plataformas.
pub fn platforming_on_screen(state: &GameState, x: f32, y: f32, pad: (f32, f32, f32)) -> bool {
    match state.level_id {
        LEVEL_TREE => tree::projectile_on_screen(state, x, y, pad),
        LEVEL_CIRCUS if crate::types::ISLAS_2_3 => circus::projectile_on_screen(state, x, y, pad),
        LEVEL_FUNHOUSE if crate::types::ISLAS_2_3 => funhouse::projectile_on_screen(state, x, y, pad),
        LEVEL_MOUNTAIN if crate::types::ISLAS_2_3 => mountain::projectile_on_screen(state, x, y, pad),
        LEVEL_HARBOUR if crate::types::ISLAS_2_3 => harbour::projectile_on_screen(state, x, y, pad),
        _ => forest::projectile_on_screen(state, x, y, pad),
    }
}

/// CollisionDeath.PlayerProjectileDefault contra Walls/Ceiling/Ground de un nivel de plataformas.
pub fn platforming_hits_solid(state: &GameState, x: f32, y: f32, r: f32) -> bool {
    match state.level_id {
        LEVEL_TREE => tree::projectile_hits_solid(state, x, y, r),
        LEVEL_CIRCUS if crate::types::ISLAS_2_3 => circus::projectile_hits_solid(state, x, y, r),
        LEVEL_FUNHOUSE if crate::types::ISLAS_2_3 => funhouse::projectile_hits_solid(state, x, y, r),
        LEVEL_MOUNTAIN if crate::types::ISLAS_2_3 => mountain::projectile_hits_solid(state, x, y, r),
        LEVEL_HARBOUR if crate::types::ISLAS_2_3 => harbour::projectile_hits_solid(state, x, y, r),
        _ => forest::projectile_hits_solid(state, x, y, r),
    }
}

/// Escala de la plataforma padre del jugador (1 si no hay o no es un nivel de plataformas).
pub fn platforming_parent_scale(state: &GameState) -> (f32, f32) {
    match state.level_id {
        LEVEL_TREE => tree::parent_scale(state),
        LEVEL_FOREST => forest::parent_scale(state),
        LEVEL_CIRCUS if crate::types::ISLAS_2_3 => circus::parent_scale(state),
        LEVEL_FUNHOUSE if crate::types::ISLAS_2_3 => funhouse::parent_scale(state),
        LEVEL_MOUNTAIN if crate::types::ISLAS_2_3 => mountain::parent_scale(state),
        LEVEL_HARBOUR if crate::types::ISLAS_2_3 => harbour::parent_scale(state),
        _ => (1.0, 1.0),
    }
}

/// Posicion de la camara de un nivel de plataformas.
pub fn platforming_camera(state: &GameState) -> (f32, f32) {
    match state.level_id {
        LEVEL_TREE => tree::camera_pos(state),
        LEVEL_CIRCUS if crate::types::ISLAS_2_3 => circus::camera_pos(state),
        LEVEL_FUNHOUSE if crate::types::ISLAS_2_3 => funhouse::camera_pos(state),
        LEVEL_MOUNTAIN if crate::types::ISLAS_2_3 => mountain::camera_pos(state),
        LEVEL_HARBOUR if crate::types::ISLAS_2_3 => harbour::camera_pos(state),
        _ => forest::camera_pos(state),
    }
}
pub mod robot;
pub mod veggies;
pub mod wally;
