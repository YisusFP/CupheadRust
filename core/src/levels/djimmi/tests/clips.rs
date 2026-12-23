//! Los clips que se dibujan: salen de los relojes de la pelea, asi que su ritmo es el del animador de Steam.
use super::*;
use crate::levels::djimmi::anim::{self, Clip, F};
use crate::levels::djimmi::anim_props::{self, Goop, Tomb};
use crate::levels::djimmi::consts::*;
use crate::levels::djimmi::fx::FxKind;
use crate::levels::djimmi::{DjimmiView, player, targets, treasure};
use std::vec::Vec;

/// (cuadro, clip) cada vez que cambia el clip del cuerpo, contando desde ahora.
fn clip_changes(st: &mut GameState, frames: u32) -> Vec<(u32, Clip)> {
    let mut out: Vec<(u32, Clip)> = Vec::new();
    for f in 0..frames {
        heal(st);
        let clip = anim::body(g(st), None).clip;
        if out.last().is_none_or(|&(_, last)| last != clip) {
            out.push((f, clip));
        }
        frame(st, &IDLE);
    }
    out
}

fn when(changes: &[(u32, Clip)], clip: Clip, nth: usize) -> u32 {
    changes.iter().filter(|c| c.1 == clip).nth(nth).unwrap_or_else(|| panic!("falta {clip:?}: {changes:?}")).0
}

fn near(got: u32, want: u32, tol: u32) {
    assert!(got.abs_diff(want) <= tol, "cuadro {got}, Steam {want}");
}

fn to_marionette(st: &mut GameState) {
    until(st, Stage::Treasure, 10.0);
    hurt_to(st, 0.85);
    until(st, Stage::Coffin, 60.0);
    hurt_to(st, 0.6);
    until(st, Stage::Marionette, 40.0);
}

/// La entrada empieza en las tarjetas: al salir WALLOP! ya esta soplando el humo.
#[test]
fn intro_runs_during_the_cards() {
    let mut st = fresh(DIFF_NORMAL);
    assert_eq!(anim::body(g(&mut st), Some(0.0)).clip, Clip::Wait);
    assert_eq!(anim::body(g(&mut st), Some(1.0)).clip, Clip::Appear);
    assert_eq!(anim::body(g(&mut st), None).clip, Clip::AppearEnd);
    let seen = clip_changes(&mut st, 220);
    near(when(&seen, Clip::Idle, 0), 29, 2);
    near(when(&seen, Clip::ChestIn, 0), 109, 2);
}

/// El reloj de la pelea ya corre mientras sale el cartel de WALLOP!.
#[test]
fn the_fight_clock_starts_with_wallop() {
    let mut st = fresh(DIFF_NORMAL);
    st.intro_state = INTRO_STATE_SPAWN;
    super::super::update_intro(&mut st, DT);
    assert!(g(&mut st).st > 0.0);
}

/// Con la vida bajo el umbral a mitad de una calavera, primero termina el clip y luego cierra el cofre.
#[test]
fn the_chest_waits_for_the_skull() {
    let mut st = fresh(DIFF_NORMAL);
    until(&mut st, Stage::Treasure, 10.0);
    treasure::start(g(&mut st), 0);
    while g(&mut st).treasure.skull_t < 0.0 {
        heal(&mut st);
        frame(&mut st, &IDLE);
    }
    hurt_to(&mut st, 0.8);
    let seen = clip_changes(&mut st, 400);
    let out = when(&seen, Clip::ChestOut, 0);
    assert!(out as f32 * DT >= SKULL_ANIM && out as f32 * DT <= SKULL_ANIM + CHEST_LOOP + 0.05, "salio en {out}");
    near(when(&seen, Clip::Meditate, 0) - out, 160, 2);
}

/// 213639: techo y suelo llegan a 340 y -320 antes de la primera columna y empujan al avion.
#[test]
fn walls_close_for_the_columns() {
    let mut st = fresh(DIFF_NORMAL);
    until(&mut st, Stage::Treasure, 10.0);
    let open = player::bounds(g(&mut st));
    hurt_to(&mut st, 0.8);
    until(&mut st, Stage::Pillars, 20.0);
    assert_eq!(anim_props::walls(g(&mut st)), (340.0, -320.0));
    let shut = player::bounds(g(&mut st));
    assert!((shut.ceiling - 339.3).abs() < 0.01 && (shut.ground + 289.0).abs() < 0.01);
    assert!(open.ceiling > shut.ceiling && open.ground < shut.ground);
    until(&mut st, Stage::Coffin, 60.0);
    run(&mut st, 1.5);
    assert_eq!(player::bounds(g(&mut st)).ceiling, open.ceiling);
}

/// 213639: aterriza en f2517, se abre en f2582, goop en f2656 y, al morir (f3726), la tapa llora desde f3828.
#[test]
fn tomb_and_goop_follow_steam() {
    let mut st = fresh(DIFF_NORMAL);
    until(&mut st, Stage::Treasure, 10.0);
    hurt_to(&mut st, 0.8);
    until(&mut st, Stage::Coffin, 60.0);
    while anim_props::tomb(g(&mut st)).0 != Tomb::Land {
        frame(&mut st, &IDLE);
    }
    let first = |st: &mut GameState, done: fn(&DjimmiState) -> bool| {
        (0..600).find(|_| {
            heal(st);
            frame(st, &IDLE);
            done(g(st))
        })
    };
    near(first(&mut st, |g| anim_props::tomb(g).0 == Tomb::Open).unwrap(), 65, 2);
    near(first(&mut st, |g| anim_props::goop(g).0 == Goop::In).unwrap(), 139 - 65, 2);
    run(&mut st, 2.0);
    hurt_to(&mut st, 0.6);
    until(&mut st, Stage::CoffinExit, 1.0);
    assert_eq!(anim_props::goop(g(&mut st)).0, Goop::Death);
    near(first(&mut st, |g| anim_props::tomb(g).0 == Tomb::Cry).unwrap(), 101, 2);
    assert_eq!(anim_props::goop(g(&mut st)).0, Goop::Off);
}

/// 213639 y 214623: 240 cuadros de reposo antes de la primera rafaga y 160 antes de la segunda.
#[test]
fn marionette_attacks_on_the_steam_beat() {
    let mut st = fresh(DIFF_NORMAL);
    to_marionette(&mut st);
    let seen = clip_changes(&mut st, 1200);
    near(when(&seen, Clip::AimIn, 0), 240, 2);
    near(when(&seen, Clip::Aim, 0), 295, 2);
    let end = when(&seen, Clip::AimOut, 0);
    let idle = when(&seen, Clip::PuppetIdle, 1);
    near(idle - end, 10, 1);
    near(when(&seen, Clip::AimIn, 1) - idle, 160, 2);
}

/// 213639: la marioneta tarda 194 cuadros en irse, el gigante 111 en llegar a su reposo y ataca al cerrar una vuelta.
#[test]
fn giant_enters_and_attacks_on_the_steam_beat() {
    let mut st = fresh(DIFF_NORMAL);
    to_marionette(&mut st);
    hurt_to(&mut st, 0.2);
    until(&mut st, Stage::GiantIntro, 2.0);
    let seen = clip_changes(&mut st, 1500);
    let enters = when(&seen, Clip::GiantIn, 0);
    near(enters, 194, 3);
    let idle = when(&seen, Clip::GiantIdle, 0);
    near(idle - enters, 111, 2);
    let off = (when(&seen, Clip::GiantAttack, 0) - idle) % 60;
    assert!(off <= 1 || off >= 59, "ataca a media vuelta ({off})");
}

/// 213900 f8027: el titere pequeño rebota 100 px al soltarse, y al morir se hunde y sale por arriba.
#[test]
fn tiny_puppet_bounces_in_and_leaves_upwards() {
    let mut st = fresh(DIFF_NORMAL);
    until(&mut st, Stage::Treasure, 10.0);
    hurt_to(&mut st, 0.85);
    until(&mut st, Stage::Coffin, 60.0);
    hurt_to(&mut st, 0.6);
    until(&mut st, Stage::Morph, 40.0);
    let small = InputState { dash_held: true, ..IDLE };
    while !g(&mut st).tiny.on {
        heal(&mut st);
        frame(&mut st, &small);
    }
    let from = g(&mut st).tiny.y;
    run(&mut st, 0.6);
    assert!((g(&mut st).tiny.y - from - 100.0).abs() < 1.0);
    until(&mut st, Stage::Giant, 20.0);
    let top = g(&mut st).tiny.y;
    targets::damage(&mut st, targets::ID_TINY, 1e6);
    run(&mut st, 1.45);
    let low = g(&mut st).tiny.y;
    assert!(low < top - 40.0, "se hunde: {low} desde {top}");
    run(&mut st, 0.7);
    assert!(!g(&mut st).tiny.on);
}

/// Una momia sin vida se va y deja su confeti; una cabeza rota, su humo.
#[test]
fn broken_things_leave_their_effect() {
    let mut st = fresh(DIFF_NORMAL);
    until(&mut st, Stage::Treasure, 10.0);
    hurt_to(&mut st, 0.85);
    until(&mut st, Stage::Coffin, 60.0);
    let mummy = |g: &DjimmiState| (targets::ID_MUMMY..targets::ID_TINY).find(|&i| targets::target(g, i).is_some());
    while mummy(g(&mut st)).is_none() {
        heal(&mut st);
        frame(&mut st, &IDLE);
    }
    let id = mummy(g(&mut st)).unwrap();
    targets::damage(&mut st, id, 1e3);
    assert!(targets::target(g(&mut st), id).is_none());
    let v = DjimmiView::of(&st);
    assert!(v.pieces[..v.n_pieces as usize].iter().any(|p| p.kind == FxKind::MummyPop as u8));
    run(&mut st, 40.0 * F);
    let v = DjimmiView::of(&st);
    assert!(v.pieces[..v.n_pieces as usize].iter().all(|p| p.kind != FxKind::MummyPop as u8));
}
