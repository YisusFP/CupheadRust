//! Arnes: un cuadro en el mismo orden en que `update.rs` llamara al nivel de avion.
mod clips;
mod fight;
mod phases;
mod rules;
mod steam;
mod steam_data;

use super::state::{DjimmiState, Stage};
use crate::types::*;

pub const DT: f32 = 1.0 / 60.0;

pub fn fresh(difficulty: u8) -> GameState {
    let mut state = core::mem::MaybeUninit::<GameState>::uninit();
    crate::game_init_djimmi(state.as_mut_ptr(), 0x1234_5678);
    let mut state = unsafe { state.assume_init() };
    crate::game_set_difficulty(&mut state, difficulty);
    state.intro_state = INTRO_STATE_FIGHT;
    state
}

pub fn frame(state: &mut GameState, input: &InputState) {
    super::begin_frame(state);
    state.sfx_flags = 0;
    if super::super_paused(state) {
        super::step_super_paused(state, DT);
    } else if state.hitstop_timer > 0.0 {
        state.hitstop_timer = (state.hitstop_timer - DT).max(0.0);
    } else {
        super::update_bullets(state, DT);
        super::step_plane(state, input, DT);
        super::update(state, DT);
        super::combat(state, DT);
    }
    super::end_frame(state, DT);
}

/// `n` segundos sin tocar el mando; el avion no puede morir.
pub fn run(state: &mut GameState, secs: f32) {
    for _ in 0..(secs / DT) as u32 {
        heal(state);
        frame(state, &IDLE);
    }
}

pub fn heal(state: &mut GameState) {
    state.hp = 3;
    super::game(state).rig.plane.status.health = 3;
}

pub fn g(state: &mut GameState) -> &mut DjimmiState {
    super::game(state)
}

/// Avanza hasta la etapa pedida; falla si no llega en `secs`.
pub fn until(state: &mut GameState, stage: Stage, secs: f32) {
    for _ in 0..(secs / DT) as u32 {
        if g(state).stage == stage {
            return;
        }
        heal(state);
        frame(state, &IDLE);
    }
    panic!("no llego a {:?}; sigue en {:?}", stage, g(state).stage);
}

/// Baja la vida del jefe hasta la fraccion `f`.
pub fn hurt_to(state: &mut GameState, f: f32) {
    let life = g(state).life;
    super::targets::damage_boss(state, life.hp - life.max_hp * f + 0.5);
}

/// Mando en reposo.
pub const IDLE: InputState = InputState {
    move_x: 0,
    jump_pressed: false,
    jump_held: false,
    dash_pressed: false,
    move_y: 0,
    lock_held: false,
    shoot_held: false,
    ex_pressed: false,
    dash_held: false,
};
