//! El palacio del Rey Dado (Isla 3): el tablero con su pelea final y los minijefes de las casillas.
//!
//! En Unity cada pelea es una escena y lo que se conserva entre ellas vive en `DicePalaceMainLevelGameInfo`. Aqui cada una
//! es un nivel (`LEVEL_KING_DICE` y los que siguen) y eso mismo es [`Hub`], que guarda la plataforma:
//!
//! ```text
//! dice_hub_reset(&hub, semilla)                  // al entrar desde el mapa y en cada reintento (CleanUpRetry)
//! game_init_dice(&s, LEVEL_KING_DICE, semilla); game_set_difficulty(..); game_set_weapon(..); game_set_charm(..)
//! dice_hub_enter(&s, &hub)                       // siempre al final: pone la vida, el super y las casillas
//! .. jugar ..                                    // `dice_hub_next(&s)` da el nivel que toca cargar (0 = ninguno)
//! dice_hub_leave(&s, &hub)                       // al salir del tablero y al ganar un minijefe (SetPlayersStats)
//! ```
//!
//! Fuentes: `DicePalace*.cs`, `scene_level_dice_palace_*.unity`, prefabs, controladores y `.anim`. Calibrado contra las trazas
//! `trace_dicepalace*_2026122{1,2}_*` (Normal). Simple y Experto salen del C#, sin medir en Steam.
#![allow(dead_code)] // los minijefes van entrando uno por uno
use super::common::*;
use super::seq::{UNITY_DT, uwait};
use crate::types::*;

pub mod booze;
pub mod chips;
pub mod cigar;
pub mod court;
pub mod domino;
pub mod eightball;
#[cfg(test)]
mod ffi;
pub mod horse;
mod hub;
pub mod memory;
pub mod rabbit;
pub mod roulette;
#[cfg(test)]
pub(crate) mod run;
mod shapes;
#[cfg(test)]
mod trace;
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use hub::{Hub, SPACES, Space, level_of};
use shapes::Shapes;

/// `Level.startBattle_cr` en el tablero: sin `READY? WALLOP!`, espera 1,5 s fijos. Segundos desde que termina el fundido
/// hasta que el jugador se puede mover (0,4 + 0,25 + 0,25 + `LevelIntroTime` 1 + 1,5).
pub const COURT_INTRO: f32 = 3.4;

/// Es uno de los niveles del palacio: el tablero con su pelea final y los nueve minijefes. En PSP ya estan todos, asi que
/// ninguno lleva la guarda `ISLAS_2_3`.
pub fn is_palace(level_id: u8) -> bool {
    matches!(
        level_id,
        LEVEL_KING_DICE
            | LEVEL_DICE_BOOZE
            | LEVEL_DICE_CHIPS
            | LEVEL_DICE_CIGAR
            | LEVEL_DICE_DOMINO
            | LEVEL_DICE_RABBIT
            | LEVEL_DICE_HORSE
            | LEVEL_DICE_MEMORY
            | LEVEL_DICE_ROULETTE
            | LEVEL_DICE_EIGHT_BALL
    )
}

/// Ya esta portado (su fila va en `levels/hooks.rs`).
pub fn ported(level_id: u8) -> bool {
    is_palace(level_id)
        && matches!(
            level_id,
            LEVEL_KING_DICE
                | LEVEL_DICE_BOOZE
                | LEVEL_DICE_RABBIT
                | LEVEL_DICE_HORSE
                | LEVEL_DICE_MEMORY
                | LEVEL_DICE_CIGAR
                | LEVEL_DICE_DOMINO
                | LEVEL_DICE_CHIPS
                | LEVEL_DICE_EIGHT_BALL
                | LEVEL_DICE_ROULETTE
        )
}

/// Arranca uno de los niveles del palacio sobre un `GameState` recien iniciado. `false` si todavia no esta portado.
pub fn init(state: &mut GameState, level_id: u8) -> bool {
    match level_id {
        LEVEL_KING_DICE => court::init(state),
        LEVEL_DICE_BOOZE => booze::init(state),
        LEVEL_DICE_HORSE => horse::init(state),
        LEVEL_DICE_MEMORY => memory::init(state),
        LEVEL_DICE_CIGAR => cigar::init(state),
        LEVEL_DICE_DOMINO => domino::init(state),
        LEVEL_DICE_CHIPS => chips::init(state),
        LEVEL_DICE_EIGHT_BALL => eightball::init(state),
        LEVEL_DICE_ROULETTE => roulette::init(state),
        LEVEL_DICE_RABBIT => rabbit::init(state),
        _ => return false,
    }
    true
}

/// `game_set_difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    match state.level_id {
        LEVEL_KING_DICE => court::apply_difficulty(state),
        LEVEL_DICE_BOOZE => booze::apply_difficulty(state),
        LEVEL_DICE_HORSE => horse::apply_difficulty(state),
        LEVEL_DICE_MEMORY => memory::apply_difficulty(state),
        LEVEL_DICE_CIGAR => cigar::apply_difficulty(state),
        LEVEL_DICE_DOMINO => domino::apply_difficulty(state),
        LEVEL_DICE_CHIPS => chips::apply_difficulty(state),
        LEVEL_DICE_EIGHT_BALL => eightball::apply_difficulty(state),
        LEVEL_DICE_ROULETTE => roulette::apply_difficulty(state),
        LEVEL_DICE_RABBIT => rabbit::apply_difficulty(state),
        _ => {}
    }
}

/// Altura del suelo para las balas del jugador.
pub fn floor(level_id: u8) -> f32 {
    match level_id {
        LEVEL_DICE_BOOZE => booze::FLOOR,
        LEVEL_DICE_HORSE => horse::FLOOR,
        LEVEL_DICE_MEMORY => memory::FLOOR,
        LEVEL_DICE_CIGAR => cigar::FLOOR,
        LEVEL_DICE_DOMINO => domino::FLOOR,
        LEVEL_DICE_CHIPS => chips::FLOOR,
        LEVEL_DICE_EIGHT_BALL => eightball::FLOOR,
        LEVEL_DICE_ROULETTE => roulette::FLOOR,
        LEVEL_DICE_RABBIT => rabbit::FLOOR,
        _ => court::FLOOR,
    }
}

/// El jugador esta sobre una plataforma del palacio que se atraviesa con abajo + salto.
pub fn can_drop_through(state: &GameState) -> bool {
    match state.level_id {
        LEVEL_DICE_ROULETTE => roulette::can_drop_through(state),
        LEVEL_DICE_RABBIT => rabbit::can_drop_through(state),
        _ => false,
    }
}

/// Abajo + salto sobre ella.
pub fn drop_through(state: &mut GameState) {
    match state.level_id {
        LEVEL_DICE_ROULETTE => roulette::drop_through(state),
        LEVEL_DICE_RABBIT => rabbit::drop_through(state),
        _ => {}
    }
}

/// `player.center`: el centro de su collider.
fn player_center(state: &GameState) -> (f32, f32) {
    (state.x, player_combat_box(state).0)
}

/// Cuadros de `CupheadTime.WaitForSeconds(time)`.
fn wait_frames(time: f32) -> u16 {
    crate::math::floorf(uwait(time) / UNITY_DT + 0.5) as u16
}

/// Segundos que ya lleva la escena de un minijefe cuando empieza la introduccion del port. Sus animaciones corren desde que
/// carga: en Steam, 3,525 s antes de `WALLOP!` (medido en las trazas de los nueve).
const MINI_LEAD: f32 = 3.525 - INTRO_CARD_START - INTRO_READY_LEN;
/// `OnIntroEvent` en ese mismo reloj (0,4 + `EndTransitionDelay` 0,6 + 0,25 + 0,25 desde que carga la escena).
const MINI_ON_INTRO: f32 = 1.5;

/// Avanza el reloj de un clip que dura `len` segundos. Si en este paso acaba una vuelta devuelve lo que sobra, que es donde
/// empieza el clip siguiente en una transicion con `exitTime = 1`.
fn lap(t: &mut f32, dt: f32, len: f32) -> Option<f32> {
    let before = crate::math::floorf(*t / len);
    *t += dt;
    let after = crate::math::floorf(*t / len);
    (after > before).then(|| (*t - after * len).max(0.0))
}

/// Parry de un `ParrySwitch` (el dado): salto y pausa, pero la barra de cartas no se mueve.
fn switch_parry(state: &mut GameState, x: f32, y: f32) {
    let meter = state.super_meter;
    do_parry(state, x, y);
    state.super_meter = meter;
    state.sfx_flags &= !(SFX_PARRY_FULL | SFX_PARRY_POWER);
}

/// Un nivel del palacio cuyo jugador entra sin su animacion de saludo (`IS_FIRST_ENTRY` ya es falso).
pub fn skips_player_intro(state: &GameState) -> bool {
    is_palace(state.level_id) && (state.level_id != LEVEL_KING_DICE || court::entered(state))
}
