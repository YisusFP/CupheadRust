//! Cagney Carnation (FlowerLevel*.cs), solo modo Normal. Datos generados: props_gen, anim_*_gen, colliders*.
#![allow(dead_code)]
#[rustfmt::skip]
mod anim_boomerang_gen;
#[rustfmt::skip]
mod anim_bullet_gen;
#[rustfmt::skip]
mod anim_chomper_gen;
#[rustfmt::skip]
mod anim_cloud_gen;
#[rustfmt::skip]
mod anim_explosion_gen;
#[rustfmt::skip]
mod anim_man_gen;
#[rustfmt::skip]
mod anim_mini_gen;
#[rustfmt::skip]
mod anim_minibullet_gen;
#[rustfmt::skip]
mod anim_pollen_gen;
#[rustfmt::skip]
mod anim_seed_gen;
#[rustfmt::skip]
mod anim_venus_gen;
#[rustfmt::skip]
mod anim_vine_gen;
mod body;
#[rustfmt::skip]
mod colliders;
#[rustfmt::skip]
mod colliders_hands;
mod debug;
#[rustfmt::skip]
mod colliders_plants;
mod consts;
mod game;
mod hits;
mod plants;
mod plats;
#[rustfmt::skip]
mod props_gen;
#[rustfmt::skip]
mod props_modes;
mod shots;
mod sim;
mod state;
#[cfg(test)]
pub mod sync;
pub(crate) mod view;

pub use self::consts::*;
pub use self::game::*;
#[cfg(test)]
pub use self::hits::{body_circle, testing_pollen};
pub use self::hits::{circle_hits, hits_player, platforms_before_player, try_parry};
#[cfg(test)]
pub use self::plats::{init as plats_init, step as plats_step};
/// `FlowerLevelPlatform` suelta, para los niveles que la reutilizan.
pub(crate) use self::plats::{start as plat_start, step_one as plat_step};
pub(crate) use self::state::Plat;
#[cfg(test)]
mod sim_tests;
