//! Pruebas de Werner Werman. Los numeros con decimales salen de `trace_mouse_20261221_222917` (Regular); entre
//! parentesis, el cuadro. No abren archivos.
use super::super::boss::test_state;
use super::pieces::{Piece, PieceKind};
use super::props::PROPS;
use super::view::{MouseSprite, SpriteKind};
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod clips;
mod fight;
mod steam;

const IDLE_INPUT: InputState = InputState {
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

/// Pelea recien empezada, ya sin tarjetas.
fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    let mut s = test_state(seed);
    crate::game_init_mouse(&mut *s, seed);
    crate::game_set_difficulty(&mut *s, difficulty);
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

/// Un cuadro del juego entero con el jugador quieto e invulnerable.
fn tick(s: &mut GameState) {
    s.invuln_timer = 10.0;
    s.hitstop_timer = 0.0;
    crate::game_update(s, &IDLE_INPUT, DT);
}

/// Un cuadro solo del nivel.
fn level_tick(s: &mut GameState) {
    update(s, DT);
}

fn near(a: f32, b: f32, tol: f32) {
    assert!((a - b).abs() <= tol, "{a} != {b} (+-{tol})");
}

fn pieces(s: &GameState, kind: PieceKind) -> Vec<Piece> {
    let mut out = Vec::new();
    super::pieces::visit(game_ref(s), &mut |p| out.push(p));
    out.retain(|p| p.kind == kind);
    out
}

fn sprites(s: &GameState, kind: SpriteKind) -> Vec<MouseSprite> {
    let v = MouseView::of(s);
    v.sprites[..v.n_sprites as usize].iter().filter(|p| p.kind == kind).copied().collect()
}

#[test]
fn state_and_view_fit_and_difficulties_set_their_health() {
    assert!(core::mem::size_of::<MouseState>() <= super::super::LEVEL_WORDS * 8);
    for (d, hp) in [(DIFF_EASY, 1500.0), (DIFF_NORMAL, 2000.0), (DIFF_HARD, 2100.0)] {
        let s = start(d, 7);
        let v = MouseView::of(&s);
        assert_eq!((v.hp, v.max_hp, v.difficulty, v.stage), (hp, hp, d, 0));
        assert_eq!((s.ground_y, s.x, s.level_id), (FLOOR, -410.0, LEVEL_MOUSE));
        near(s.cam_x, -18.92, 0.01); // (0)
    }
    let mut s = start(DIFF_NORMAL, 1);
    let mut out = MouseView::of(&s);
    assert_eq!(crate::mouse_view(&*s, &mut out), 1);
    s.level_id = LEVEL_FROGS;
    assert_eq!(crate::mouse_view(&*s, &mut out), 0);
}
