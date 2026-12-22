//! Base declarativa de un creador de niveles estilo Geometry Dash: un jefe "de datos".
//!
//! Un `LevelSpec` (todo `#[repr(C)]` y `Copy`, sin punteros, listo para guardarse o leerse de un archivo) describe
//! la arena, el cuerpo y las fases del jefe, una linea de tiempo de disparadores (`TriggerSpec`), los movimientos
//! del jefe (`MoveSpec`, estilo Move Trigger de GD), sus cajas de golpe (`HitSpec`) y plataformas.
//! `step` lo simula con las piezas de la biblioteca (`BossLife`, `PatternDeck`, `MovingPlatform`, `Pool`,
//! `HitTable`): un nivel nuevo es un valor, no codigo.
//!
//! Dos mitades separadas: el nivel (`&'static LevelSpec`) es de solo lectura y vive fuera del juego (un `static`, o
//! memoria del editor de PC); `CustomState` es solo lo que cambia al jugar y vive en `GameState.level_data`, con una
//! referencia al nivel. Asi un nivel puede crecer (mas cajas, claves o disparadores) sin gastar el buffer.
//! - Se guarda y se carga como `.chlvl` (`encode_level`, `decode_level`), que lo entrega ya saneado. Un nivel editado
//!   en memoria pasa por `LevelSpec::sanitized` antes de `init`.
//! - El editor no modifica un nivel mientras se juega: reserva otro y vuelve a llamar a `init`.
//! - La referencia solo vale en este proceso: se guarda en disco el `LevelSpec`, nunca el `CustomState`.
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
//! y de ahi salen las cajas de golpe, `state.enemy`, el origen de los tiros y las explosiones del K.O.
//!
//! Cajas de golpe: un jefe simple no declara ninguna y recibe balas en el cuerpo de `BossSpec`. `with_box` y
//! `with_clip` suman cajas fijas o animadas con el reloj de la fase: las `Hurt` responden a `circle_hits` y las
//! `Hazard` a `hits_player` (reglas en `boxes.rs`).
//!
//! Ataques: cada `TriggerSpec` lanza proyectiles con un `Motion` (recto, gravedad con rebotes, perseguidor u onda) y
//! cada `BeamSpec` es un laser con aviso. Todos desaparecen al cambiar de fase y en el K.O.
//!
//! Un `GroupSpec` elige cada vez uno de sus disparadores `manual` con un `PatternDeck` (en orden, sin repetir o en
//! bolsa), para que el jefe alterne ataques.
//!
//! Dificultad: `init` juega el nivel como esta escrito (Regular). `init_with_difficulty` aplica los `DifficultySpec` de
//! Simple o Expert: vida, velocidad de los proyectiles y ultima fase.
//!
//! Dibujar: `CustomView::of(state)` da todo lo de un cuadro en listas de tamano fijo, sin exponer la simulacion.
//!
//! Esbirros (`MinionSpec`): aparecen en la linea de tiempo con vida propia. `circle_hits` anota a quien toco la bala y
//! `apply_damage` le resta la vida a ese; el jefe solo pierde si el esbirro tiene `shares_boss_hp`. Al cambiar de fase
//! explotan los que no son de la fase nueva.
//!
//! Interruptores (`SwitchSpec`): un parry manda una plataforma a un extremo o abre una caja `gated` del jefe. Una
//! plataforma con `phase_mask` solo existe en esas fases. `CueSpec` sacude la camara o suena para avisar de un ataque.
//!
//! Suelo de peligro (`ArenaSpec::hazard_floor`): `ground_y` pasa a ser un foso que golpea y lanza al jugador. Va dentro
//! de `platforms_before_player`; un nivel con suelo normal no entra nunca en ese camino.
//!
//! Orden esperado por cuadro, igual que flor/ranas: `platforms_before_player` -> movimiento del jugador -> `step`
//! (`step` detecta sobre que plataforma quedo el jugador, mueve plataformas y proyectiles y dispara la linea de
//! tiempo). El reloj de cada fase empieza en 0 al entrar a ella (`at_time` es tiempo local de la fase) y espera
//! durante la pausa de transicion. Cada cambio de fase tiene su duracion (`transition_secs`) y decide si en ella el
//! jefe es invulnerable (`transition_invuln_mask`).
//!
//! Solo `f32` (`crate::math`), sin `Vec`/`alloc`: el estado cabe en `LEVEL_WORDS` y lo verifica un `const assert`.
//!
//! Tamanos: `LevelSpec` 4676 B (fuera del buffer) y `CustomState` 3064 B de los 4224 B de `level_data` en 64 bits (en
//! PSP un poco menos: la referencia mide 4 B). Con el nivel dentro del estado no cabria.
//!
//! Archivos: `spec.rs` (`LevelSpec`) y `spec_parts.rs` (sus piezas `#[repr(C)]`); `codec.rs` (archivo `.chlvl`);
//! `state.rs` (estado y un cuadro de pelea), `timeline.rs` (reloj comun de las tablas), `fire.rs` (disparadores y
//! proyectiles), `groups.rs` (grupos de ataques), `difficulty.rs` (Simple y Expert), `view.rs` (lo que se dibuja),
//! `beams.rs` (laseres), `moves.rs` (movimiento del jefe), `boxes.rs` (sus cajas de golpe), `minions.rs` (esbirros y
//! reparto del dano), `switches.rs` (parry, interruptores y avisos), `platforms.rs` (jugador sobre las plataformas,
//! drop-through y foso) y `hooks.rs` (funciones con la forma de `LevelHooks`). Ejemplos: `sample.rs` (`SAMPLE_SPEC`),
//! `sample_hazard.rs` (`HAZARD_SPEC`) y `sample_train.rs` (`TRAIN_SPEC`). Pruebas de punta a punta en `tests.rs` +
//! `tests/`, con el motor real del jugador en `tests/engine.rs`, `tests/hazard.rs` y `tests/train.rs`.
#![allow(dead_code, unused_imports)] // biblioteca: todavia ningun nivel real la usa (ni sus reexportes)
mod beams;
mod boxes;
pub mod codec;
mod difficulty;
mod fire;
mod groups;
mod hooks;
mod minions;
mod moves;
mod platforms;
mod sample;
mod sample_hazard;
mod sample_train;
mod spec;
mod spec_parts;
mod state;
mod switches;
#[cfg(test)]
mod tests;
mod timeline;
pub mod view;

pub use codec::{CodecError, MAX_LEVEL_BYTES, decode_level, encode_level};
pub use difficulty::{Difficulty, DifficultySpec};
pub use groups::{GroupSpec, MAX_GROUP_MEMBERS};
pub use hooks::{
    apply_damage, apply_difficulty, boss_pos, can_drop_through, circle_hits, death_progress, drop_through, hits_player,
    init, init_with_difficulty, platforms_before_player, step, try_parry, vulnerable, x_bounds,
};
pub use sample::SAMPLE_SPEC;
pub use sample_hazard::HAZARD_SPEC;
pub use sample_train::TRAIN_SPEC;
pub use spec::{
    ArenaSpec, BossSpec, CueSpec, EmitterKind, HitSpec, LevelSpec, MoveSpec, PlatDir, PlatSpec, SwitchAction,
    SwitchAnchor, SwitchSpec, TriggerSpec,
};
pub use state::{CustomProj, CustomState};
pub use view::CustomView;

use super::LEVEL_WORDS;
use crate::types::GameState;

/// Disparadores maximos de un nivel.
pub const MAX_TRIGGERS: usize = 16;
/// Plataformas maximas de un nivel.
pub const MAX_CUSTOM_PLATS: usize = 6;
/// Movimientos del jefe maximos de un nivel.
pub const MAX_MOVES: usize = 8;
/// Haces maximos de un nivel (uno vivo a la vez por casilla).
pub const MAX_BEAMS: usize = 8;
/// Fichas de esbirros maximas de un nivel y cuantos caben vivos a la vez.
pub const MAX_MINION_SPECS: usize = 8;
pub const MAX_MINIONS: usize = 12;
/// Interruptores maximos de un nivel.
pub const MAX_SWITCHES: usize = 6;
/// Avisos (sacudida y sonido) maximos de un nivel.
pub const MAX_CUES: usize = 8;
/// Grupos de ataques maximos de un nivel.
pub const MAX_GROUPS: usize = 6;
/// Cajas de golpe maximas de un nivel y claves que se reparten.
pub const MAX_HITBOXES: usize = 12;
pub const MAX_HIT_KEYS: usize = 64;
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
// Tamano exacto en PC; si crece, que sea a proposito.
#[cfg(target_pointer_width = "64")]
const _: () = assert!(core::mem::size_of::<CustomState>() == 3064);

pub fn game(state: &mut GameState) -> &mut CustomState {
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut CustomState) }
}

pub fn game_ref(state: &GameState) -> &CustomState {
    unsafe { &*(state.level_data.as_ptr() as *const CustomState) }
}
