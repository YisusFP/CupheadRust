//! Modo speedrun: categorias de speedrun.com/cuphead, cronometro, parciales y mejor tiempo.
//!
//! No es del juego original: las reglas salen de speedrun.com (leidas el 28 dic 2026, ver `docs/MODO_SPEEDRUN.md`).
//! Solo observa: la plataforma le cuenta lo que pasa (`speedrun_event`, `speedrun_inventory`) y cuanto tiempo real
//! paso (`speedrun_tick`). Nunca toca `GameState`, asi que no puede cambiar la simulacion ni las trazas.
//!
//! El tiempo va en microsegundos enteros. No se cuenta en pasos de 60 Hz porque las reglas piden tiempo real: corre
//! en pausa, en menus y en cinematicas. `loadless` es el mismo reloj sin las pantallas de carga.
mod categories;
mod ffi;
mod record;
mod run;
mod stages;
#[cfg(test)]
mod tests;

pub use self::categories::*;
pub use self::ffi::*;
pub use self::record::*;
pub use self::run::*;
pub use self::stages::*;
