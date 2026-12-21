//! Base declarativa de un creador de niveles estilo Geometry Dash: un jefe "de datos".
//!
//! Un `LevelSpec` (todo `#[repr(C)]` y `Copy`, sin punteros, listo para guardarse o leerse de un archivo) describe
//! la arena, el cuerpo y las fases del jefe, una linea de tiempo de disparadores (`TriggerSpec`), los movimientos
//! del jefe (`MoveSpec`, estilo Move Trigger de GD) y plataformas.
//! `init` lo copia al `GameState.level_data` y `step` lo simula con las piezas de la biblioteca (`BossLife`,
//! `PatternDeck`, `MovingPlatform`, `Pool`): un nivel nuevo es un valor, no codigo.
//!
//! Las funciones libres (`circle_hits`, `apply_damage`, `try_parry`, `hits_player`, `platforms_before_player`,
//! `vulnerable`, `death_progress`) tienen la forma de los campos de `LevelHooks`: sumar un `LEVEL_CUSTOM`
//! es solo llenar la tabla. Todavia NO esta cableado en `hooks` (no hay id de nivel ni cambio de FFI).
//!
//! Para cablearlo, ademas de la tabla de `LevelHooks`, `player/update.rs` tiene que hacer con `LEVEL_CUSTOM` lo que
//! hoy hace solo con `LEVEL_FLOWER`: si `can_drop_through(state)` y el jugador pulsa abajo + salto, llamar a
//! `drop_through(state)` en lugar de saltar (`drop_plat`, `ignore_current_platform`). `tests/engine.rs` ya corre el
//! `update_player` real con esa misma secuencia.
//!
//! Movimiento del jefe: cada `MoveSpec` viaja a un punto absoluto en `secs` con una `Ease`; `boss_pos` da donde esta
//! y de ahi salen la caja de dano (`circle_hits`), `state.enemy`, el origen de los tiros y las explosiones del K.O.
//!
//! Orden esperado por cuadro, igual que flor/ranas: `platforms_before_player` -> movimiento del jugador -> `step`
//! (`step` detecta sobre que plataforma quedo el jugador, mueve plataformas y proyectiles y dispara la linea de
//! tiempo). El reloj de cada fase empieza en 0 al entrar a ella (`at_time` es tiempo local de la fase) y se detiene
//! durante la pausa de transicion, en la que el jefe es invulnerable.
//!
//! Solo `f32` (`crate::math`), sin `Vec`/`alloc`: el estado cabe en `LEVEL_WORDS` y lo verifica un `const assert`.
//!
//! Tamanos: `LevelSpec` 1152 B (`MoveSpec` 24 B x 8 incluido) y `CustomState` 3156 B de los 4224 B del buffer.
//!
//! Archivos: `spec.rs` (tipos `#[repr(C)]` del nivel), `state.rs` (estado, disparadores y proyectiles), `moves.rs`
//! (movimiento del jefe), `platforms.rs` (jugador sobre las plataformas y drop-through), `hooks.rs` (funciones con la
//! forma de `LevelHooks`), `sample.rs` (`SAMPLE_SPEC`) y `tests.rs` + `tests/` (pruebas de punta a punta, con el
//! motor real del jugador en `tests/engine.rs`).
#![allow(dead_code, unused_imports)] // biblioteca: todavia ningun nivel real la usa (ni sus reexportes)
mod hooks;
mod moves;
mod platforms;
mod sample;
mod spec;
mod state;
#[cfg(test)]
mod tests;

pub use hooks::{
    apply_damage, boss_pos, can_drop_through, circle_hits, death_progress, drop_through, hits_player, init,
    platforms_before_player, step, try_parry, vulnerable, x_bounds,
};
pub use sample::SAMPLE_SPEC;
pub use spec::{ArenaSpec, BossSpec, EmitterKind, LevelSpec, MoveSpec, PlatSpec, TriggerSpec};
pub use state::{CustomProj, CustomState};

use super::LEVEL_WORDS;
use crate::types::GameState;

/// Disparadores maximos de un nivel.
pub const MAX_TRIGGERS: usize = 16;
/// Plataformas maximas de un nivel.
pub const MAX_CUSTOM_PLATS: usize = 6;
/// Movimientos del jefe maximos de un nivel.
pub const MAX_MOVES: usize = 8;
/// Proyectiles simultaneos del jefe.
pub const MAX_PROJS: usize = 48;
/// Carriles de la lluvia (`Rain`).
pub const RAIN_LANES: u8 = 8;
/// Tiempo de vida maximo de un proyectil (s): ninguno se queda para siempre en el pool.
pub const PROJ_TTL: f32 = 12.0;
/// Margen (px) fuera de la arena antes de descartar un proyectil.
pub const CULL_MARGIN: f32 = 400.0;
/// Intervalo minimo de un disparador repetido: un cuadro a 60 Hz.
pub const MIN_REPEAT: f32 = 1.0 / 60.0;
/// Velocidad (px/s) con la que una plataforma se hunde y se recupera.
pub const PLAT_SAG_SPEED: f32 = 60.0;

// El estado debe caber en el buffer del nivel (4224 bytes) y respetar su alineacion.
const _: () = assert!(core::mem::size_of::<CustomState>() <= LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<CustomState>() <= 8);

pub fn game(state: &mut GameState) -> &mut CustomState {
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut CustomState) }
}

pub fn game_ref(state: &GameState) -> &CustomState {
    unsafe { &*(state.level_data.as_ptr() as *const CustomState) }
}
