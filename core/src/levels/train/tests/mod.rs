//! Pruebas autocontenidas y lectura directa de las cuatro trazas de Steam (`trace_train_20261221_*`).
mod calibration;
mod fights;
mod steam;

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
