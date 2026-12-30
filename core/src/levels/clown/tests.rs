//! Pruebas de Beppi. Los numeros con muchos decimales salen de colliders y cajas grabados en Steam
//! (`trace_clown_20261204_001142_av.jsonl`); entre parentesis, el cuadro.
use super::super::boss::test_state;
use super::props::PROPS;
use super::view::{ClownPiece, PieceKind};
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod balloon;
mod car;
mod carousel;
mod coaster;
mod fight;
mod golden;
mod horse;
mod seats;

const DT: f32 = 1.0 / 60.0;

/// Pelea recien empezada, ya sin tarjetas.
fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    let mut s = test_state(seed);
    crate::game_init_clown(&mut *s, seed);
    crate::game_set_difficulty(&mut *s, difficulty);
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

/// La pelea en la fase `stage`, sin nada volando y con la vida que le toca.
fn at_stage(difficulty: u8, stage: u8, seed: u32) -> Box<GameState> {
    let mut s = start(difficulty, seed);
    let mut rng = s.rng;
    let g = game(&mut s);
    g.ducks.clear();
    if stage > 0 {
        g.life.hp = g.life.max_hp * g.life.thresholds[stage as usize - 1];
        g.life.phase = stage;
    }
    g.enter(stage, &mut rng);
    s.rng = rng;
    s
}

fn pad(move_x: i8, move_y: i8, jump: bool) -> InputState {
    InputState {
        move_x,
        move_y,
        jump_pressed: jump,
        jump_held: jump,
        dash_pressed: false,
        dash_held: false,
        lock_held: false,
        shoot_held: false,
        ex_pressed: false,
    }
}

/// `n` cuadros del juego completo.
fn play(s: &mut GameState, n: usize, input: &InputState) {
    for _ in 0..n {
        crate::game_update(s, input, DT);
    }
}

fn close(a: f32, b: f32, tol: f32) -> bool {
    (a - b).abs() <= tol
}

fn view(s: &GameState) -> Box<ClownView> {
    Box::new(ClownView::of(s))
}

fn pieces(s: &GameState, kind: PieceKind) -> Vec<ClownPiece> {
    view(s).pieces().iter().filter(|p| p.kind == kind).copied().collect()
}

impl Horse {
    /// Como si acabara de bajar a `y`: en el proximo cuadro escribe su ataque.
    fn arrive(&mut self, y: f32) {
        self.act = super::horse::Move::Down;
        self.rest_y = y;
    }
    fn leaving(&self) -> bool {
        self.act == super::horse::Move::Up
    }
}

/// El jugador, chico, toca algo que lastima en ese punto.
fn hurts_at(s: &mut GameState, x: f32, y: f32) -> bool {
    hits_player(s, x, y, 1.0, 1.0)
}

/// Un parry con el jugador (su centro) en (`x`, `y`).
fn parry_at(s: &mut GameState, x: f32, y: f32) -> bool {
    (s.x, s.parry_timer) = (x, 0.1);
    try_parry(s, y)
}
