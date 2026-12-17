//! Piezas para las pruebas y el Golden Master: quitar los enemigos y correrlos antes/despues de Level.Started.
use super::super::game::{game, game_ref, player_center};
use super::util::Wait;
use super::*;
use crate::types::*;

/// Cuadro de los enemigos antes de Level.Started (sin OnLevelStart).
pub fn update_pre_start(state: &mut GameState, dt: f32) {
    let pc = player_center(state);
    let (px, py) = (state.x, state.y);
    let mut en = game_ref(state).en;
    {
        let g = game_ref(state);
        step(&mut en, g, pc, px, py, true, false, dt);
    }
    game(state).en = en;
}

/// Cuadro de los enemigos con el nivel ya empezado (Golden Master).
pub fn update_started(state: &mut GameState, dt: f32) {
    let pc = player_center(state);
    let (px, py) = (state.x, state.y);
    let mut en = game_ref(state).en;
    {
        let g = game_ref(state);
        step(&mut en, g, pc, px, py, true, true, dt);
    }
    game(state).en = en;
}

/// Quita todos los enemigos (pruebas de geometria del nivel).
pub fn clear(en: &mut Enemies) {
    let rng = en.rng;
    *en = init(rng);
    for e in en.ground.iter_mut() {
        e.active = false;
    }
    en.maker.dying = true;
    en.maker.dead = true;
    en.acorn_sp.ended = true;
    en.grunt_sp.iter_mut().for_each(|s| s.ended = true);
    en.float_sp.iter_mut().for_each(|s| {
        s.begun = true;
        s.wait = Wait { t: 0.0, time: f32::MAX, fin: false };
    });
    en.chompers.iter_mut().for_each(|c| c.alive = false);
    en.lobbers.iter_mut().for_each(|c| c.alive = false);
    en.mushrooms.iter_mut().for_each(|c| c.alive = false);
    en.spikers.iter_mut().for_each(|c| c.alive = false);
    en.butterfly_sp.begun = true;
    en.butterfly_sp.wait = Wait { t: 0.0, time: f32::MAX, fin: false };
}
