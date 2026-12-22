//! Pruebas de Sally: la pelea entera por las dos rutas con el juego real (`game_update`).
use super::super::boss::test_state;
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod fight;
mod steam;

const DT: f32 = 1.0 / 60.0;

/// Pelea recien empezada, ya sin tarjetas.
fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    let mut s = test_state(seed);
    crate::game_init_sally(&mut *s, seed);
    crate::game_set_difficulty(&mut *s, difficulty);
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

fn frame(s: &mut GameState) {
    let input = InputState {
        move_x: 0,
        move_y: 0,
        jump_pressed: false,
        jump_held: false,
        dash_pressed: false,
        dash_held: false,
        lock_held: false,
        shoot_held: false,
        ex_pressed: false,
    };
    crate::game_update(s, &input, DT);
}

/// Deja al jugador quieto en el aire en (`x`, `y`), sin que nada lo dane, y corre un cuadro.
fn float(s: &mut GameState, x: f32, y: f32) {
    (s.x, s.y, s.y_norm, s.grounded, s.hp, s.invuln_timer) = (x, y, 0.0, false, 3, 1.0);
    frame(s);
}

fn view(s: &GameState) -> Box<SallyView> {
    Box::new(SallyView::of(s))
}

fn pieces(s: &GameState, kind: PieceKind) -> Vec<SallyPiece> {
    view(s).pieces().iter().filter(|p| p.kind == kind).copied().collect()
}
