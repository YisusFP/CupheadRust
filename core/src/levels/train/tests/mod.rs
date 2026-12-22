//! Pruebas autocontenidas: las cifras de Steam van escritas aqui con su traza y cuadro (`trace_train_20261221_*`).
mod calibration;
mod fights;

use super::super::boss::test_state;
use super::*;

const DT: f32 = 1.0 / 60.0;

fn arena(seed: u32, difficulty: u8) -> std::boxed::Box<GameState> {
    let mut s = test_state(seed);
    s.difficulty = difficulty;
    init(&mut s);
    s
}

fn near(got: f32, want: f32, tol: f32, what: &str) {
    assert!((got - want).abs() <= tol, "{what}: {got} (Steam {want})");
}
