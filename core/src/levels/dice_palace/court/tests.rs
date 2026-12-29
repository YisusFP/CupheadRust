//! Pruebas del tablero y de la pelea final. Los numeros entre parentesis son cuadros de la traza.
use super::super::super::boss::test_state;
use super::super::trace::{self, Trace};
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod fight;
mod steam;

const IDLE_INPUT: InputState = unsafe { core::mem::zeroed() };

/// Palacio nuevo con el jugador ya suelto.
fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    let mut s = test_state(seed);
    crate::game_init_dice(&mut *s, LEVEL_KING_DICE, seed);
    crate::game_set_difficulty(&mut *s, difficulty);
    run_intro(&mut s);
    s
}

fn run_intro(s: &mut GameState) {
    while s.intro_state == INTRO_STATE_BATTLE {
        crate::game_update(s, &IDLE_INPUT, DT);
    }
}

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} (Steam {want})");
}
