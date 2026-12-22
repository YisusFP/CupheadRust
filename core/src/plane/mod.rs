#![allow(dead_code)] // el tutorial de avion todavia no esta conectado (ver PLAN_AVION.md)
//! Avion de Cuphead (PlanePlayer*.cs): motor, estado, parry, encogerse y armas
//! (peashot, EX, bomba y super PlaneSuperBomb). Lo usan los niveles de avion; ver PLAN_AVION.md.
#[allow(unused_imports)]
pub use self::motor::*;

#[rustfmt::skip]
pub(crate) mod anim_plane_death_gen;
#[rustfmt::skip]
pub(crate) mod anim_plane_gen;
pub mod bomb;
pub mod fight;
mod motor;
pub mod peashot;
pub mod projectiles;
pub mod sfx;
pub mod super_bomb;
pub mod view;
#[cfg(test)]
mod super_tests;
pub mod weapons;
#[cfg(test)]
mod weapons_tests;
pub use self::player::*;
mod player;
pub mod status;
