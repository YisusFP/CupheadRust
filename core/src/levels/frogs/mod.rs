//! Ribby & Croaks (FrogsLevel*.cs): LevelProperties.Frogs en Simple / Normal / Experto (props.rs).
#![allow(dead_code)]
#[cfg(test)]
pub(crate) use self::assist::{
    ATTACK_ASSIST, FAN_ASSIST, MORPH_END_ASSIST, PATTERN_ASSIST, SLOT_ASSIST, SPAWN_ASSIST, SPAWN_EXHAUSTED, SPEED_ASSIST, TRACE_ASSIST,
};
#[allow(unused_imports)]
pub use self::assist::{FAN_END, FAN_NONE, FAN_START};
#[allow(unused_imports)]
pub use self::consts::*;
#[allow(unused_imports)]
pub use self::debug::frogs_debug_shapes;
#[allow(unused_imports)]
pub use self::firefly::*;
#[allow(unused_imports)]
pub use self::morph::*;
#[allow(unused_imports)]
pub use self::props::*;
#[allow(unused_imports)]
pub use self::rand::*;
#[allow(unused_imports)]
pub use self::short::*;
#[allow(unused_imports)]
pub use self::sim::*;
#[allow(unused_imports)]
pub use self::tall::*;

mod anim;
pub(crate) mod assist;
#[rustfmt::skip]
mod colliders;
mod consts;
mod debug;
pub(crate) mod ease;
mod firefly;
mod flash;
mod fx;
mod game;
mod hits;
mod morph;
mod props;
use crate::levels::rand;
#[cfg(test)]
mod anim_gen_tests;
mod sched;
mod short;
#[cfg(test)]
#[rustfmt::skip]
mod anim_short_gen;
#[cfg(test)]
#[rustfmt::skip]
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
pub use self::anim::*;
#[allow(unused_imports)]
pub use self::view::*;
