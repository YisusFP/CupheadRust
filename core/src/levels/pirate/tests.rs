//! Pruebas del Capitan Brineybeard con el juego real (`game_update`): la pelea entera y la calibracion.
use super::super::boss::test_state;
use super::*;
use std::boxed::Box;

mod fight;
mod golden;
mod parts;
mod steam;
mod trace;

const DT: f32 = 1.0 / 60.0;

/// Pelea recien empezada, ya sin tarjetas.
fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    let mut s = test_state(seed);
    crate::game_init_pirate(&mut *s, seed);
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

fn play(s: &mut GameState) {
    crate::game_update(s, &pad(false), DT);
}

/// Deja al jugador en el aire en (`x`, `y`), sin que nada lo dane.
fn float_at(s: &mut GameState, x: f32, y: f32) {
    (s.x, s.y, s.y_norm, s.grounded, s.hp, s.invuln_timer) = (x, y, 0.0, false, 3, 1.0);
}

/// `n` cuadros con el jugador lejos de todo (no activa el barril).
fn idle(s: &mut GameState, n: u32) {
    for _ in 0..n {
        float_at(s, -610.0, 300.0);
        play(s);
    }
}

fn view(s: &GameState) -> PirateView {
    PirateView::of(s)
}
