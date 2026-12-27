//! Hilda Berg (FlyingBlimpLevel*.cs), solo modo Normal (Stats Normales de LevelProperties).
//! Tablas generadas: props.rs (gen_properties.py) y anim_*_gen.rs (gen_animator.py).
#![allow(dead_code)]

#[rustfmt::skip]
mod anim_arrow_gen;
#[rustfmt::skip]
mod anim_bullet_gen;
#[rustfmt::skip]
mod anim_const_gen;
#[rustfmt::skip]
mod anim_dashexp_gen;
#[rustfmt::skip]
mod anim_enemy_gen;
#[rustfmt::skip]
mod anim_enemyfx_gen;
#[rustfmt::skip]
mod anim_gemini_gen;
#[rustfmt::skip]
mod anim_gemini_shot_gen;
#[rustfmt::skip]
pub(crate) mod anim_lady_gen;
#[rustfmt::skip]
mod anim_moon_gen;
#[rustfmt::skip]
mod anim_shoot_gen;
#[rustfmt::skip]
mod anim_smallfx_gen;
#[rustfmt::skip]
mod anim_star_a_gen;
#[rustfmt::skip]
mod anim_star_gen;
#[rustfmt::skip]
mod anim_starfx_gen;
#[rustfmt::skip]
mod anim_tornado_gen;
#[rustfmt::skip]
mod anim_trail_gen;
#[rustfmt::skip]
mod anim_ufo_a_gen;
#[rustfmt::skip]
mod anim_ufo_b_gen;

mod attacks;
pub(crate) mod colliders;
#[rustfmt::skip]
pub(crate) mod colliders_gen;
pub(crate) mod consts;
pub(crate) mod debug;
mod enemies;
mod flash;
mod game;
pub(crate) mod hits;
mod lady;
mod moon;
mod objects;
mod plane_intro;
mod psfx;
#[rustfmt::skip]
mod props;
pub(crate) mod pweapons;
mod shots;
mod sim;
mod state;
#[cfg(test)]
pub mod sync;
pub(crate) mod view;

pub use self::consts::*;
pub use self::game::*;
pub use self::psfx::{begin_frame, clear_sfx, end_frame};

#[cfg(test)]
mod bug_tests;
#[cfg(test)]
mod sim_tests;
#[cfg(test)]
mod super_tests;
