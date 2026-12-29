//! Funhouse Frazzle (Platforming_Level_2_2, scene_level_platforming_2_2F): run and gun de la casa de la risa.
//! Geometria (BoxCast), camara Path y eventos de enemigo se compilan desde `levels/forest/`; motor propio porque
//! aqui la gravedad se invierte (PlatformingLevelReverseGravitySwitch) y el suelo empuja (MovingFloor).
//!
//! Gravedad invertida sin tocar `player/`: player.rs corre en un marco reflejado (y -> -y). `before_player`
//! refleja `state.y` y la entrada vertical, el motor ve la escena reflejada (suelos <-> techos) y `after_player`
//! devuelve `state.y`, las balas y los VFX nuevos a mundo. Fuera de esas dos funciones todo esta en mundo.
// Igual que tree/: los modulos compartidos con forest (#[path]) no se usan enteros aqui.
#![allow(dead_code)]
#[path = "../forest/camera.rs"]
mod camera;
pub mod enemies;
mod game;
#[path = "../forest/geom.rs"]
mod geom;
mod gravity;
mod motor;
mod pieces;
mod projectiles;
#[rustfmt::skip]
#[allow(dead_code, clippy::excessive_precision)]
mod scene_gen;
#[cfg(test)]
mod tests;
pub mod view;

pub use self::game::{
    camera_pos, camera_target, clear_sfx, death_progress, exit_elapsed, gravity_reversed, init, is_pacifist, parent_scale,
    projectile_hits_solid, projectile_on_screen, update,
};
pub use self::gravity::flush_ex;
pub use self::motor::{after_player, before_player};
pub use self::scene_gen::{LEVEL_LEFT, LEVEL_RIGHT};
use crate::types::*;

/// Id del nivel en GameState.level_id.
pub const LEVEL_ID: u8 = LEVEL_FUNHOUSE;
pub const X_BOUNDS: (f32, f32) = (LEVEL_LEFT + 25.0, LEVEL_RIGHT - 25.0);

pub fn always_vulnerable(_: &GameState) -> bool {
    true
}
