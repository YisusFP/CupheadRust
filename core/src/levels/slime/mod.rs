//! 'Ruse of an Ooze' (Goopy Le Grande) — Inkwell Isle One.
//!
//! Referencias del codigo original:
//! - `SlimeLevel.cs` (fases y transiciones)
//! - `SlimeLevelSlime.cs` (saltos, punetazos, transformacion y muerte)
//! - `SlimeLevelTombstone.cs` (lapida que aplasta al slime grande)
//! - `LevelProperties.cs` -> `LevelProperties.Slime.GetMode(Level.Mode.Normal)`
//! - `scene_level_slime.unity` (posiciones, colliders y radios)
#![allow(dead_code)] // los ids A_* documentan el contrato con shared/slime_atlas.h
pub mod body;
pub mod tombstone;

#[allow(unused_imports)]
use crate::rng::next_rand;
#[allow(unused_imports)]
use crate::types::*;

mod consts;
mod diff;
mod hitboxes;
mod logic;
mod rand;
#[rustfmt::skip]
mod colliders;
mod anim_cols;
mod debug;
#[cfg(test)]
pub mod sync;

#[allow(unused_imports)]
pub use self::consts::*;
#[allow(unused_imports)]
pub use self::debug::slime_debug_shapes;
#[allow(unused_imports)]
pub use self::diff::*;
#[allow(unused_imports)]
pub use self::hitboxes::*;
#[allow(unused_imports)]
pub use self::logic::*;
#[allow(unused_imports)]
pub use self::rand::*;
