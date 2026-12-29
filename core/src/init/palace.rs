//! El palacio del Rey Dado: arranque de sus niveles y lo que se conserva entre ellos (`levels::dice_palace::Hub`).
use super::*;
use crate::levels::dice_palace::{self, Hub, booze, chips, cigar, court, domino, eightball, rabbit, roulette};

/// Un nivel del palacio (`LEVEL_KING_DICE` o `LEVEL_DICE_*`). Despues van dificultad, armas y amuleto, y al final
/// `dice_hub_enter`. Devuelve `0` si ese minijefe todavia no esta portado (el estado no se toca).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_dice(state: *mut GameState, level: u8, seed: u32) -> i32 {
    if state.is_null() || !dice_palace::ported(level) {
        return 0;
    }
    game_init(state, seed);
    dice_palace::init(unsafe { &mut *state }, level) as i32
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_DICE_BOOZE`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_booze_view(state: *const GameState, out: *mut booze::BoozeView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_DICE_BOOZE {
        return 0;
    }
    unsafe { out.write(booze::BoozeView::of(s)) };
    1
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_DICE_CHIPS`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_chips_view(state: *const GameState, out: *mut chips::ChipsView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_DICE_CHIPS {
        return 0;
    }
    unsafe { out.write(chips::ChipsView::of(s)) };
    1
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_DICE_EIGHT_BALL`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_eightball_view(state: *const GameState, out: *mut eightball::EightBallView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_DICE_EIGHT_BALL {
        return 0;
    }
    unsafe { out.write(eightball::EightBallView::of(s)) };
    1
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_DICE_DOMINO`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_domino_view(state: *const GameState, out: *mut domino::DominoView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_DICE_DOMINO {
        return 0;
    }
    unsafe { out.write(domino::DominoView::of(s)) };
    1
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_DICE_CIGAR`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_cigar_view(state: *const GameState, out: *mut cigar::CigarView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_DICE_CIGAR {
        return 0;
    }
    unsafe { out.write(cigar::CigarView::of(s)) };
    1
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_DICE_ROULETTE`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_roulette_view(state: *const GameState, out: *mut roulette::RouletteView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_DICE_ROULETTE {
        return 0;
    }
    unsafe { out.write(roulette::RouletteView::of(s)) };
    1
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_DICE_HORSE`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_horse_view(state: *const GameState, out: *mut dice_palace::horse::HorseView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_DICE_HORSE {
        return 0;
    }
    unsafe { out.write(dice_palace::horse::HorseView::of(s)) };
    1
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_DICE_MEMORY`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_memory_view(state: *const GameState, out: *mut dice_palace::memory::MemoryView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_DICE_MEMORY {
        return 0;
    }
    unsafe { out.write(dice_palace::memory::MemoryView::of(s)) };
    1
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_DICE_RABBIT`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_rabbit_view(state: *const GameState, out: *mut rabbit::RabbitView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_DICE_RABBIT {
        return 0;
    }
    unsafe { out.write(rabbit::RabbitView::of(s)) };
    1
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_KING_DICE`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn king_dice_view(state: *const GameState, out: *mut court::CourtView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_KING_DICE {
        return 0;
    }
    unsafe { out.write(court::CourtView::of(s)) };
    1
}

/// `DicePalaceMainLevelGameInfo.CleanUpRetry`: al entrar desde el mapa y en cada reintento.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_hub_reset(hub: *mut Hub, seed: u32) {
    if !hub.is_null() {
        let mut rng = seed | 1;
        unsafe { hub.write(Hub::new(&mut rng)) };
    }
}

/// Pone en un nivel recien iniciado la vida, la barra y las casillas con las que se llega.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_hub_enter(state: *mut GameState, hub: *const Hub) {
    if !state.is_null() && !hub.is_null() {
        unsafe { &*hub }.enter(unsafe { &mut *state });
    }
}

/// `SetPlayersStats`: al salir del tablero hacia un minijefe y al ganarle.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_hub_leave(state: *const GameState, hub: *mut Hub) {
    if !state.is_null() && !hub.is_null() {
        unsafe { &mut *hub }.leave(unsafe { &*state });
    }
}

/// Minijefe que toca cargar (`LEVEL_DICE_*`) cuando el Rey Dado se trago la pantalla; 0 = todavia ninguno.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_hub_next(state: *const GameState) -> u8 {
    match unsafe { state.as_ref() } {
        Some(s) if s.level_id == LEVEL_KING_DICE => dice_palace::court::next_level(s),
        _ => 0,
    }
}
