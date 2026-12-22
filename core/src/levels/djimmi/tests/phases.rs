//! Una prueba por fase.
use super::*;
use crate::levels::djimmi::{DjimmiView, PieceKind, treasure};

fn has(state: &GameState, kind: PieceKind) -> bool {
    let v = DjimmiView::of(state);
    v.pieces[..v.n_pieces as usize].iter().any(|p| p.kind == kind)
}

/// Deja correr hasta ver cada tipo de pieza pedido.
fn see(state: &mut GameState, kinds: &[PieceKind], secs: f32) {
    let mut seen = [false; 32];
    for _ in 0..(secs / DT) as u32 {
        heal(state);
        frame(state, &IDLE);
        for &k in kinds {
            seen[k as usize] |= has(state, k);
        }
    }
    for &k in kinds {
        assert!(seen[k as usize], "no aparecio {:?}", k);
    }
}

#[test]
fn treasure_attacks_spawn_their_objects() {
    let wanted: [&[PieceKind]; 3] = [
        &[PieceKind::Sword],
        &[PieceKind::Gem, PieceKind::GemBig],
        &[PieceKind::Sphinx, PieceKind::SphinxHalf, PieceKind::MiniCat],
    ];
    for (attack, kinds) in wanted.iter().enumerate() {
        let mut st = fresh(DIFF_NORMAL);
        until(&mut st, Stage::Treasure, 10.0);
        g(&mut st).enter(Stage::Treasure);
        treasure::start(g(&mut st), attack as u8);
        see(&mut st, kinds, 14.0);
    }
}

#[test]
fn pillars_heads_take_health_from_the_boss() {
    let mut st = fresh(DIFF_NORMAL);
    until(&mut st, Stage::Treasure, 10.0);
    hurt_to(&mut st, 0.85);
    until(&mut st, Stage::Pillars, 20.0);
    see(&mut st, &[PieceKind::Block, PieceKind::Head, PieceKind::Bouncer], 8.0);
    let id = (crate::levels::djimmi::targets::ID_HEAD..crate::levels::djimmi::targets::ID_MUMMY)
        .find(|&id| crate::levels::djimmi::targets::target(g(&mut st), id).is_some())
        .expect("hay una cabeza");
    let before = g(&mut st).life.hp;
    crate::levels::djimmi::targets::damage(&mut st, id, 25.0);
    assert_eq!(g(&mut st).life.hp, before - 25.0);
    assert!(crate::levels::djimmi::targets::target(g(&mut st), id).is_none(), "la cabeza se rompe");
    until(&mut st, Stage::Coffin, 40.0);
}

fn to_coffin(st: &mut GameState) {
    until(st, Stage::Treasure, 10.0);
    hurt_to(st, 0.85);
    until(st, Stage::Coffin, 60.0);
}

#[test]
fn coffin_opens_shoots_and_sends_mummies() {
    let mut st = fresh(DIFF_NORMAL);
    to_coffin(&mut st);
    assert!(crate::levels::djimmi::hits::boss_box(g(&mut st)).is_none(), "cerrado no recibe daño");
    see(&mut st, &[PieceKind::Coffin, PieceKind::Heart, PieceKind::HeartShot, PieceKind::Mummy], 14.0);
    assert!(crate::levels::djimmi::vulnerable(&st));
}

fn to_marionette(st: &mut GameState) {
    to_coffin(st);
    hurt_to(st, 0.6);
    until(st, Stage::Marionette, 30.0);
}

#[test]
fn marionette_shoots_and_throws_the_hat() {
    let mut st = fresh(DIFF_NORMAL);
    to_marionette(&mut st);
    assert!(!g(&mut st).skipped);
    see(&mut st, &[PieceKind::Marionette, PieceKind::Hat, PieceKind::PuppetShot, PieceKind::SpreadShot], 14.0);
    see(&mut st, &[PieceKind::HatShot], 14.0);
}

#[test]
fn shrinking_during_hypnosis_skips_the_marionette() {
    let mut st = fresh(DIFF_NORMAL);
    to_coffin(&mut st);
    hurt_to(&mut st, 0.6);
    until(&mut st, Stage::Morph, 30.0);
    let small = InputState { dash_held: true, ..IDLE };
    for _ in 0..(3.0 / DT) as u32 {
        heal(&mut st);
        frame(&mut st, &small);
    }
    assert!(g(&mut st).skipped);
    until(&mut st, Stage::GiantIntro, 20.0);
    assert_eq!(g(&mut st).life.phase, 3);
    see(&mut st, &[PieceKind::Tiny, PieceKind::TinyShot], 16.0);
}

#[test]
fn giant_uses_pyramids_beams_and_rings() {
    let mut st = fresh(DIFF_NORMAL);
    to_marionette(&mut st);
    hurt_to(&mut st, 0.25);
    until(&mut st, Stage::Giant, 30.0);
    see(&mut st, &[PieceKind::Giant, PieceKind::Pyramid, PieceKind::Beam, PieceKind::Ring], 20.0);
    let a = (g(&mut st).pyramids[0].x, g(&mut st).pyramids[0].y);
    run(&mut st, 0.5);
    assert!(a != (g(&mut st).pyramids[0].x, g(&mut st).pyramids[0].y), "las piramides orbitan");
}
