//! Pruebas de Mr. Chimes. `A` = traza 20261222_001724 (Normal, K.O. en 7466), con la que se calibro, y `B` =
//! 20261222_001122 (Normal, sin K.O.), con la que se comprobo. Entre parentesis, el cuadro.
use super::super::super::boss::test_state;
use super::super::trace::{self, Trace};
use super::toy::Entry;
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod replay;
mod rules;
mod steam;

const DT: f32 = 1.0 / 60.0;
const IDLE_INPUT: InputState = unsafe { core::mem::zeroed() };

/// Pelea nueva, ya en `WALLOP!`.
fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    let mut s = test_state(seed);
    assert_eq!(crate::game_init_dice(&mut *s, LEVEL_DICE_MEMORY, seed), 1);
    crate::game_set_difficulty(&mut *s, difficulty);
    while s.intro_state == INTRO_STATE_BATTLE {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    s
}

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} (Steam {want})");
}
