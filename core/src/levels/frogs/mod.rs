//! Ribby & Croaks (FrogsLevel*.cs). Etapa 1: propiedades originales (LevelProperties.Frogs, Normal).
//! Aun no esta conectado al juego: ver PLAN_RANAS_FLOR.md.
#![allow(dead_code)]
#[allow(unused_imports)]
pub use self::consts::*;
#[allow(unused_imports)]
pub use self::short::*;
#[allow(unused_imports)]
pub use self::morph::*;
#[allow(unused_imports)]
pub use self::sim::*;
#[allow(unused_imports)]
pub use self::firefly::*;
#[allow(unused_imports)]
pub use self::tall::*;
#[allow(unused_imports)]
pub use self::rand::*;

mod anim;
mod colliders;
mod consts;
mod game;
mod hits;
mod ease;
mod morph;
mod firefly;
use crate::levels::rand;
mod sched;
mod short;
#[cfg(test)]
mod anim_gen_tests;
#[cfg(test)]
#[allow(dead_code)]
mod anim_short_gen;
#[cfg(test)]
#[allow(dead_code)]
mod anim_tall_gen;
mod sfx;
mod sim;
#[cfg(test)]
mod sim_tests;
mod tall;
mod view;

#[allow(unused_imports)]
pub use self::game::*;
#[allow(unused_imports)]
pub use self::hits::*;

#[allow(unused_imports)]
pub use self::view::*;
#[allow(unused_imports)]
pub use self::anim::*;
