//! Pruebas de Hopus Pocus. `A` = traza 20261221_235938 (Normal, hasta el K.O.; con ella se calibro) y `B` = 20261222_000657
//! (comprobacion); entre parentesis, el cuadro.
use super::super::super::boss::test_state;
use super::super::trace::{self, Trace};
use super::boss::Step;
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod fight;
mod steam;

const DT: f32 = 1.0 / 60.0;
const IDLE_INPUT: InputState = unsafe { core::mem::zeroed() };
const A: &str = "dicepalacerabbit_20261221_235938";
const B: &str = "dicepalacerabbit_20261222_000657";

/// Pelea nueva, ya en `WALLOP!`. `setup` corre antes de la introduccion.
fn start_with(difficulty: u8, seed: u32, setup: impl Fn(&mut RabbitState)) -> Box<GameState> {
    let mut s = test_state(seed);
    assert_eq!(crate::game_init_dice(&mut *s, LEVEL_DICE_RABBIT, seed), 1);
    crate::game_set_difficulty(&mut *s, difficulty);
    setup(game(&mut s));
    while s.intro_state == INTRO_STATE_BATTLE {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    s
}

fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    start_with(difficulty, seed, |_| {})
}

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} (Steam {want})");
}

fn clip_of(name: &str) -> u8 {
    match name.rsplit_once("rabbit_").unwrap().1 {
        "intro" => boss::INTRO,
        "intro_continue" => boss::INTRO_CONTINUE,
        "idle_start" => boss::IDLE_START,
        "idle" => boss::IDLE,
        "attack_start" => boss::ATTACK_START,
        "attack" => boss::ATTACK,
        "attack_end" => boss::ATTACK_END,
        "death" => boss::DEATH,
        other => panic!("{other}"),
    }
}
