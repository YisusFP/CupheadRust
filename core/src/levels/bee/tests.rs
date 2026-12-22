//! Pruebas de Rumor: la pelea entera con el juego real (`game_update`) y la calibracion contra las trazas
//! `trace_bee_20261221_*` (los valores van copiados aqui: no se abre ningun archivo).
use super::super::boss::test_state;
use super::*;
use std::boxed::Box;

mod fight;
mod steam;

const DT: f32 = 1.0 / 60.0;

/// Pelea recien empezada, ya sin tarjetas.
fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    let mut s = test_state(seed);
    crate::game_init_bee(&mut *s, seed);
    crate::game_set_difficulty(&mut *s, difficulty);
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

fn pad(shoot: bool) -> InputState {
    InputState {
        move_x: 0,
        move_y: 0,
        jump_pressed: false,
        jump_held: false,
        dash_pressed: false,
        dash_held: false,
        lock_held: false,
        shoot_held: shoot,
        ex_pressed: false,
    }
}

fn play(s: &mut GameState, shoot: bool) {
    crate::game_update(s, &pad(shoot), DT);
}

/// Un cuadro con el jugador quieto en el aire en (`x`, `y`), sin que nada lo dane.
fn hover(s: &mut GameState, x: f32, y: f32) {
    (s.x, s.y, s.y_norm, s.grounded, s.hp, s.invuln_timer) = (x, y, 0.0, false, 3, 1.0);
    play(s, false);
}

fn close(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} y Steam {want}");
}
