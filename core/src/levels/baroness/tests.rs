//! Pruebas de la Baronesa: cada minijefe, cada fase y la pelea entera con `game_update`.
use super::super::boss::test_state;
use super::candy_corn::mini_box;
use super::castle::{Gate, INTRO_SECS};
use super::props::PROPS;
use super::view::PieceKind;
use super::*;
use std::boxed::Box;
use std::vec::Vec;

mod anim;
mod bunch;
mod fight;
mod golden;
mod minis;
mod phases;
mod steam;
mod trace;

const DT: f32 = 1.0 / 60.0;

/// Pelea recien empezada, ya sin tarjetas.
fn start(difficulty: u8, seed: u32) -> Box<GameState> {
    let mut s = test_state(seed);
    crate::game_init_baroness(&mut *s, seed);
    crate::game_set_difficulty(&mut *s, difficulty);
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

/// El minijefe `id` solo en la arena, con la puerta cerrada.
fn alone(difficulty: u8, id: u8, seed: u32) -> Box<GameState> {
    let mut s = start(difficulty, seed);
    let mut rng = s.rng;
    let g = game(&mut s);
    (g.boss, g.boss_hp) = Mini::spawn(id, g.props(), &mut rng);
    g.castle.gate = Gate::Shut;
    s.rng = rng;
    s
}

fn pad(move_x: i8, jump: bool, shoot: bool) -> InputState {
    InputState {
        move_x,
        move_y: 0,
        jump_pressed: jump,
        jump_held: jump,
        dash_pressed: false,
        dash_held: false,
        lock_held: false,
        shoot_held: shoot,
        ex_pressed: false,
    }
}

/// `n` cuadros del juego completo, sin dejar que el jugador muera.
fn play(s: &mut GameState, n: usize) {
    for _ in 0..n {
        s.hp = 3;
        crate::game_update(s, &pad(0, false, false), DT);
    }
}

fn secs(s: &mut GameState, t: f32) {
    play(s, (t / DT) as usize + 1);
}

/// Una "bala" de `dmg` en (`x`, `y`), por los mismos hooks que usa el motor.
fn shoot_at(s: &mut GameState, x: f32, y: f32, dmg: f32) -> bool {
    let hit = circle_hits(s, x, y, 2.0) && vulnerable(s);
    if hit {
        apply_damage(s, dmg);
    }
    hit
}

/// Dano directo al jefe en turno (un super).
fn hit_main(s: &mut GameState, dmg: f32) {
    game(s).target = Target::Main;
    apply_damage(s, dmg);
}

fn parry_at(s: &mut GameState, x: f32, y: f32) -> bool {
    (s.x, s.parry_timer, s.hit_stun_timer) = (x, 0.1, 0.0);
    try_parry(s, y)
}

fn hurts_at(s: &mut GameState, x: f32, y: f32) -> bool {
    hits_player(s, x, y, 1.0, 1.0)
}

fn view(s: &GameState) -> Box<BaronessView> {
    Box::new(BaronessView::of(s))
}

fn count(s: &GameState, kind: PieceKind) -> usize {
    view(s).pieces().iter().filter(|p| p.kind == kind).count()
}

#[test]
fn las_marcas_de_la_tarjeta_caen_donde_muere_cada_minijefe() {
    for difficulty in 0..3 {
        let s = start(difficulty, 7);
        let g = game_ref(&s);
        let v = view::BaronessView::of(&s);
        let total = g.mini_total + g.life.max_hp;
        let mut before = 0.0;
        for (mark, id) in v.marks.iter().zip(g.castle.order) {
            assert!((mark - before - Mini::hp_of(id, g.props()) / total).abs() < 1e-4);
            before = *mark;
        }
        assert!((before - g.mini_total / total).abs() < 1e-4 && before < 1.0);
    }
}
