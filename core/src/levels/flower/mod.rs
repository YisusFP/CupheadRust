//! Cagney Carnation (FlowerLevel*.cs), solo modo Normal. Datos generados: props_gen, anim_*_gen, colliders*.
#![allow(dead_code)]
mod anim_boomerang_gen;
mod anim_bullet_gen;
mod anim_chomper_gen;
mod anim_cloud_gen;
mod anim_explosion_gen;
mod anim_man_gen;
mod anim_mini_gen;
mod anim_minibullet_gen;
mod anim_pollen_gen;
mod anim_seed_gen;
mod anim_venus_gen;
mod anim_vine_gen;
mod body;
mod colliders;
mod debug;
mod colliders_plants;
mod consts;
mod game;
mod hits;
mod plants;
mod plats;
mod props_gen;
mod shots;
mod sim;
mod state;
pub(crate) mod view;

pub use self::consts::*;
pub use self::debug::*;
pub use self::game::*;
pub use self::hits::{body_circle, circle_hits, hits_player, platforms_before_player, testing_pollen, try_parry};
pub use self::view::*;
#[cfg(test)]
mod sim_tests;
