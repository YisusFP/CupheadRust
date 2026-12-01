#[allow(unused_imports)]
use crate::math::{atan2f, cosf, sinf, sqrtf};
#[allow(unused_imports)]
use crate::rng::next_rand;
#[allow(unused_imports)]
use crate::types::*;

mod contact;

mod consts;
mod init;
mod hitboxes;
mod colliders;
#[rustfmt::skip]
mod dragon_obb;
mod skeleton;
mod tables;
mod underground;
mod transition;
mod imps;
mod flames;
mod phase_start;
mod chips;
mod hands;
mod ai;
mod ai_throne;
mod ai_underground;
mod player_hits;
mod upcoming;

#[allow(unused_imports)]
pub use self::consts::*;
#[allow(unused_imports)]
pub use self::init::*;
#[allow(unused_imports)]
pub use self::hitboxes::*;
#[allow(unused_imports)]
pub use self::underground::*;
pub use self::transition::*;
#[allow(unused_imports)]
pub use self::imps::*;
#[allow(unused_imports)]
pub use self::flames::*;
#[allow(unused_imports)]
pub use self::phase_start::*;
#[allow(unused_imports)]
pub use self::chips::*;
#[allow(unused_imports)]
pub use self::hands::*;
#[allow(unused_imports)]
pub use self::ai::*;
#[allow(unused_imports)]
pub use self::ai_throne::*;
#[allow(unused_imports)]
pub use self::ai_underground::*;
#[allow(unused_imports)]
pub use self::player_hits::*;
#[allow(unused_imports)]
pub use self::upcoming::*;

#[cfg(test)]
mod collision_tests;
