//! Pruebas de Wally: `update.rs` aun no conecta el avion, asi que `frame` hace lo que hara al fusionar.
use super::house::{FEATHERING, IDLE, LASER, SPITTING, WHISTLING};
use super::props::*;
use super::shots::Kind;
use super::*;
use std::boxed::Box;

mod calib;
mod fight;
mod house;
mod plane;
mod son;
mod stretcher;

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

/// Cuadros con el avion a salvo hasta que `done`; falla si pasan mas de `secs` segundos.
pub fn run_until(s: &mut GameState, secs: f32, what: &str, mut done: impl FnMut(&GameState) -> bool) {
    for _ in 0..(secs / DT) as usize {
        game(s).rig.plane.status.health = 3;
        frame(s, &idle_input());
        if done(s) {
            return;
        }
    }
    panic!("no ocurrio en {secs} s: {what}");
}

pub fn set_life(s: &mut GameState, frac: f32) {
    let g = game(s);
    g.life.hp = g.life.max_hp * frac;
}

pub fn shots(s: &GameState, k: Kind) -> usize {
    game_ref(s).shots.active().iter().filter(|p| p.kind != 0 && p.tag == k as u8).count()
}
