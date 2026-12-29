#![cfg_attr(target_os = "psp", no_std)]
// Las tablas generadas desde el original traen valores que casualmente se parecen a PI/LN_2.
#![allow(clippy::approx_constant)]
// Sin let-chains (`if let .. && let ..`) para no exigir un Rust muy nuevo.
#![allow(clippy::collapsible_if)]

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
#[cfg(any(not(target_os = "psp"), feature = "psp_randomizer"))]
pub mod randomizer;
mod rig;
mod rng;
pub mod rush;
pub mod shop;
#[cfg(any(not(target_os = "psp"), feature = "psp_speedrun"))]
pub mod speedrun;
mod types;
mod update;
mod vfx;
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

// Verificador A/V (tools/avcheck): solo con `cargo build --features avcheck`.
#[cfg(all(feature = "avcheck", not(test)))]
mod avcheck;

pub use self::init::*;
pub use self::update::*;
