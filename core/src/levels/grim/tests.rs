//! Pruebas de Grim: cada fase con el juego real (`game_update`) y la pelea entera.
use super::super::boss::test_state;
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod clouds;
mod fight;
mod phases;
mod steam;
mod steam_anim;
mod steam_boss;

const DT: f32 = 1.0 / 60.0;

/// Pelea recien empezada, ya sin tarjetas.
fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    let mut s = test_state(seed);
    crate::game_init_grim(&mut *s, seed);
    crate::game_set_difficulty(&mut *s, difficulty);
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

fn pad(move_x: i8, move_y: i8, jump: bool, shoot: bool) -> InputState {
    InputState {
        move_x,
        move_y,
        jump_pressed: jump,
        jump_held: jump,
        dash_pressed: false,
        dash_held: false,
        lock_held: false,
        shoot_held: shoot,
        ex_pressed: false,
    }
}

fn play(s: &mut GameState, input: &InputState) {
    crate::game_update(s, input, DT);
}

/// Deja al jugador quieto en el aire en (`x`, `y`), sin que nada lo dane.
fn float_at(s: &mut GameState, x: f32, y: f32) {
    (s.x, s.y, s.y_norm, s.grounded, s.hp, s.invuln_timer) = (x, y, 0.0, false, 3, 1.0);
}

fn view(s: &GameState) -> Box<GrimView> {
    Box::new(GrimView::of(s))
}

fn pieces(s: &GameState, kind: PieceKind) -> Vec<GrimPiece> {
    view(s).pieces().iter().filter(|p| p.kind == kind).copied().collect()
}

/// Lleva la pelea a la fase `stage` con danos reales a traves de `apply_damage`.
fn reach(s: &mut GameState, stage: u8) {
    for _ in 0..3600 {
        let g = game_ref(s);
        if g.stage == stage && !g.leaving && !g.entering {
            return;
        }
        if g.life.phase < stage {
            apply_damage(s, 25.0);
        }
        float_at(s, 0.0, 0.0);
        play(s, &pad(0, 0, false, false));
    }
    panic!("no llego a la fase {stage}");
}
