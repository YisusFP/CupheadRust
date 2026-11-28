#![cfg_attr(target_os = "psp", no_std)]

pub mod animctl;
pub mod coltab;
mod combat;
mod init;
pub mod intro;
mod levels;
mod math;
pub mod menu;
mod overworld;
mod plane;
mod player;
mod rng;
mod types;
mod vfx;
mod update;
mod weapons;
pub mod worldmap;
pub use types::*;

#[cfg(all(not(test), target_os = "psp"))]
#[panic_handler]
fn panic(_info: &core::panic::PanicInfo) -> ! {
    loop {}
}

#[cfg(test)]
mod tests;

#[allow(unused_imports)]
pub use self::init::*;
#[allow(unused_imports)]
pub use self::update::*;
