//! Pruebas del Dr. Kahl: `update.rs` aun no conecta el avion, asi que `frame` hace lo que hara al fusionar.
use super::*;
use std::boxed::Box;

pub const DT: f32 = 1.0 / 60.0;

pub fn idle_input() -> InputState {
    InputState {
        move_x: 0,
        jump_pressed: false,
        jump_held: false,
        dash_pressed: false,
        move_y: 0,
        lock_held: false,
        shoot_held: false,
        ex_pressed: false,
        dash_held: false,
    }
}

pub fn new_fight(difficulty: u8, seed: u32) -> Box<GameState> {
    let mut s = crate::levels::boss::test_state(seed);
    s.difficulty = difficulty;
    init(&mut s);
    s
}

/// Un cuadro completo en el orden de `game_update`.
pub fn frame(s: &mut GameState, input: &InputState) {
    begin_frame(s);
    if super_paused(s) {
        step_super_paused(s, DT);
    } else if s.hitstop_timer > 0.0 {
        s.hitstop_timer -= DT;
    } else {
        step_plane(s, input, DT);
        update(s, DT);
        update_bullets(s, DT);
        combat(s, DT);
    }
    end_frame(s, DT);
}

/// Un cuadro con el avion a salvo.
pub fn safe_frame(s: &mut GameState) {
    game(s).rig.plane.status.health = 3;
    frame(s, &idle_input());
}

/// Cuadros con el avion a salvo hasta que `done`; falla si pasan mas de `secs` segundos.
pub fn run_until(s: &mut GameState, secs: f32, what: &str, mut done: impl FnMut(&RobotState) -> bool) {
    for _ in 0..(secs / DT) as usize {
        safe_frame(s);
        if done(game_ref(s)) {
            return;
        }
    }
    panic!("no ocurrio en {secs} s: {what}");
}

mod calib;
mod fight;
mod golden;
mod replay;
mod steam;
mod steam_late;
mod trace;
