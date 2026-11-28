#![allow(dead_code)] // aun no esta conectado al juego (ver PLAN_AVION.md)
//! Avion de Cuphead (PlanePlayer*.cs). Etapa 1: movimiento. El resto (disparo, bomba,
//! parry, encogerse) se agrega por etapas; ver PLAN_AVION.md.
//! Aun no esta conectado a GameState: es logica pura con pruebas.
#[allow(unused_imports)]
pub use self::motor::*;
pub use self::peashot::*;

mod motor;
mod peashot;
