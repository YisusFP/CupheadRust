//! Una prueba por fase.
use super::*;
use crate::levels::djimmi::anim::Clip;
use crate::levels::djimmi::fx::FxKind;
use crate::levels::djimmi::{DjimmiView, shots::*, treasure, view::*};

/// Algo que la vista tiene que enseñar.
type Seen = fn(&DjimmiView) -> bool;

fn has(v: &DjimmiView, kind: u8) -> bool {
    v.pieces[..v.n_pieces as usize].iter().any(|p| p.kind == kind)
}

/// Deja correr hasta ver cada cosa pedida.
fn see(state: &mut GameState, wanted: &[Seen], secs: f32) {
    let mut seen = [false; 16];
    for _ in 0..(secs / DT) as u32 {
        heal(state);
        frame(state, &IDLE);
        let v = DjimmiView::of(state);
        for (done, want) in seen.iter_mut().zip(wanted) {
            *done |= want(&v);
        }
    }
    for (k, done) in seen.iter().enumerate().take(wanted.len()) {
        assert!(done, "no aparecio lo pedido en el lugar {k}");
    }
}

#[test]
fn treasure_attacks_spawn_their_objects() {
    let wanted: [&[Seen]; 3] = [
        &[|v| has(v, P_SWORD)],
        &[|v| has(v, T_GEM), |v| has(v, T_GEM_BIG)],
        &[|v| has(v, P_SPHINX), |v| has(v, P_HALF), |v| has(v, T_MINI)],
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
    see(
        &mut st,
        &[
            |v| v.columns[0].on && v.columns[0].alive != 0,
            |v| v.columns[0].heads != 0,
            |v| v.columns.iter().any(|c| c.on && c.saw),
        ],
        8.0,
    );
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
    see(&mut st, &[|v| v.tomb != 0, |v| v.goop != 0, |v| has(v, T_HEART), |v| has(v, P_MUMMY)], 14.0);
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
    see(
        &mut st,
        &[
            |v| v.clip == Clip::PuppetIdle as u8,
            |v| v.hat_on,
            |v| has(v, T_PUPPET),
            |v| has(v, T_SPREAD),
            |v| has(v, FxKind::StreamTail as u8),
        ],
        14.0,
    );
    see(&mut st, &[|v| has(v, T_CHILD)], 14.0);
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
    see(&mut st, &[|v| v.tiny_on, |v| has(v, T_TINY)], 16.0);
}

#[test]
fn giant_uses_pyramids_beams_and_rings() {
    let mut st = fresh(DIFF_NORMAL);
    to_marionette(&mut st);
    hurt_to(&mut st, 0.25);
    until(&mut st, Stage::Giant, 30.0);
    see(
        &mut st,
        &[
            |v| v.clip == Clip::GiantIdle as u8,
            |v| v.orbit_t >= 0.0,
            |v| v.pyramids.iter().any(|p| p.beam_t >= 0.0),
            |v| has(v, P_RING),
        ],
        20.0,
    );
    let a = (g(&mut st).pyramids[0].x, g(&mut st).pyramids[0].y);
    run(&mut st, 0.5);
    assert!(a != (g(&mut st).pyramids[0].x, g(&mut st).pyramids[0].y), "las piramides orbitan");
}
