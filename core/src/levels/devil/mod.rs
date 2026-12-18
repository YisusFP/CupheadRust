#[allow(unused_imports)]
use crate::math::{atan2f, cosf, sinf, sqrtf};
#[allow(unused_imports)]
use crate::rng::next_rand;
#[allow(unused_imports)]
use crate::types::*;

mod contact;

#[rustfmt::skip]
mod colliders;
mod consts;
mod hitboxes;
mod init;
#[rustfmt::skip]
mod dragon_obb;
mod ai;
mod ai_throne;
mod ai_underground;
mod chips;
mod flames;
mod hands;
mod imps;
mod phase_start;
mod player_hits;
mod skeleton;
mod tables;
mod transition;
mod underground;
mod upcoming;

#[allow(unused_imports)]
pub use self::ai::*;
#[allow(unused_imports)]
pub use self::ai_throne::*;
#[allow(unused_imports)]
pub use self::ai_underground::*;
#[allow(unused_imports)]
pub use self::chips::*;
#[allow(unused_imports)]
pub use self::consts::*;
#[allow(unused_imports)]
pub use self::flames::*;
#[allow(unused_imports)]
pub use self::hands::*;
#[allow(unused_imports)]
pub use self::hitboxes::*;
#[allow(unused_imports)]
pub use self::imps::*;
#[allow(unused_imports)]
pub use self::init::*;
#[allow(unused_imports)]
pub use self::phase_start::*;
#[allow(unused_imports)]
pub use self::player_hits::*;
pub use self::transition::*;
#[allow(unused_imports)]
pub use self::underground::*;
#[allow(unused_imports)]
pub use self::upcoming::*;

#[cfg(test)]
pub mod collision_tests;

#[cfg(test)]
#[cfg(test)]
pub mod sync;
pub(crate) mod trace_assist {
    use core::cell::Cell;
    std::thread_local! {
        static ON: Cell<bool> = const { Cell::new(false) };
    }
    pub fn set(v: bool) {
        ON.with(|c| c.set(v));
    }
    pub fn is_on() -> bool {
        ON.with(|c| c.get())
    }
}
