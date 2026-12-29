//! Dificultades, parry, daño al avion, K.O. y FFI.
use super::*;
use crate::levels::djimmi::objects::{Column, Sphinx};
use crate::levels::djimmi::{DjimmiView, apply_damage, circle_hits, pillars, shots, targets};
use crate::levels::{LEVEL_WORDS, hooks};
use crate::plane::projectiles::{BombExShot, BombShot};

#[test]
fn state_fits_and_view_is_filled() {
    assert!(core::mem::size_of::<DjimmiState>() <= LEVEL_WORDS * 8);
    assert!(core::mem::align_of::<DjimmiState>() <= 8);
    let st = fresh(DIFF_NORMAL);
    let mut v = core::mem::MaybeUninit::<DjimmiView>::uninit();
    assert_eq!(crate::djimmi_view(&st, v.as_mut_ptr()), 1);
    assert_eq!(unsafe { v.assume_init() }.max_hp, 2600.0);
    assert_eq!(crate::djimmi_view(&st, core::ptr::null_mut()), 0);
    assert!(hooks(LEVEL_DJIMMI).is_some());
}

#[test]
fn difficulty_sets_health() {
    for (d, hp) in [(DIFF_EASY, 2200.0), (DIFF_NORMAL, 2600.0), (DIFF_HARD, 3000.0)] {
        let mut st = fresh(d);
        assert_eq!(g(&mut st).life.max_hp, hp);
        assert_eq!(st.enemy.hp, hp);
    }
}

fn pink_shot_on_plane(st: &mut GameState) {
    let at = (g(st).rig.plane.motor.x, g(st).rig.plane.motor.y);
    shots::add(g(st), shots::T_PUPPET, true, at, (0.0, 0.0), 17.0);
}

#[test]
fn parry_removes_the_pink_object_and_fills_the_meter() {
    let mut st = fresh(DIFF_NORMAL);
    run(&mut st, 2.0);
    pink_shot_on_plane(&mut st);
    frame(&mut st, &InputState { jump_pressed: true, ..IDLE });
    for _ in 0..6 {
        if st.parries_count > 0 {
            break;
        }
        frame(&mut st, &IDLE);
    }
    assert_eq!(st.parries_count, 1);
    assert_eq!(st.hp, 3);
    assert!(st.super_meter >= EX_COST);
    assert!(g(&mut st).shots.active().iter().all(|s| s.kind != 2));
}

#[test]
fn touching_a_shot_without_parry_hurts() {
    let mut st = fresh(DIFF_NORMAL);
    run(&mut st, 2.0);
    pink_shot_on_plane(&mut st);
    frame(&mut st, &IDLE);
    assert_eq!(st.hp, 2);
}

#[test]
fn knockout_clears_the_hazards() {
    let mut st = fresh(DIFF_NORMAL);
    run(&mut st, 6.0);
    hurt_to(&mut st, 0.0);
    assert_eq!(g(&mut st).stage, Stage::Dead);
    run(&mut st, 1.0);
    assert!(st.level_won);
    assert!(g(&mut st).shots.active().iter().all(|s| s.kind == 0));
    assert!(!crate::levels::djimmi::vulnerable(&st));
}

#[test]
fn generic_hooks_damage_the_target_they_touched() {
    let mut st = fresh(DIFF_NORMAL);
    let (x, y, _, _) = crate::levels::djimmi::hits::boss_box(g(&mut st)).unwrap();
    assert!(circle_hits(&mut st, x, y, 10.0));
    apply_damage(&mut st, 40.0);
    assert_eq!(g(&mut st).life.hp, 2560.0);
}

/// Columna quieta en x = 200 con la cabeza arriba (bloque 0) y lo demas macizo.
fn one_column(st: &mut GameState) -> Column {
    until(st, Stage::Treasure, 10.0);
    let hp = g(st).props.head_hp;
    let c = Column { on: true, heads: 1, x: 200.0, hp: [hp; 5], ..Default::default() };
    g(st).stage = Stage::Pillars;
    g(st).columns.add(c);
    c
}

/// Steam 213900 f5528, f5568 y f5831: la bomba explota al tocar un bloque macizo, sin dañar al jefe.
#[test]
fn bombs_explode_on_solid_blocks() {
    let mut st = fresh(DIFF_NORMAL);
    let c = one_column(&mut st);
    let hp = g(&mut st).life.hp;
    let (x, y) = pillars::block_at(&c, 3);
    g(&mut st).rig.arsenal.bombs[0] = BombShot::spawn(x - 180.0, y + 20.0);
    let mut ex = BombExShot::spawn(x - 180.0, y, 0.0);
    ex.needs_target = false;
    g(&mut st).rig.arsenal.bex[0] = ex;
    for _ in 0..15 {
        crate::levels::djimmi::update_bullets(&mut st, DT);
    }
    let ars = &g(&mut st).rig.arsenal;
    assert!(!ars.bombs[0].active && !ars.bex[0].active);
    let boom = ars.booms.iter().find(|b| b.active).expect("explota");
    // en Steam mueren de 86 a 108 px antes del centro del bloque
    assert!((85.0..=116.0).contains(&(x - boom.x)), "{}", x - boom.x);
    assert_eq!(g(&mut st).life.hp, hp);
}

/// Por el hueco de una cabeza rota las bombas pasan.
#[test]
fn bombs_fly_through_a_broken_head() {
    let mut st = fresh(DIFF_NORMAL);
    let c = one_column(&mut st);
    let (x, y) = pillars::block_at(&c, 0);
    let hp = g(&mut st).props.head_hp;
    targets::damage(&mut st, targets::ID_HEAD, hp + 1.0);
    let mut ex = BombExShot::spawn(x - 180.0, y, 0.0);
    ex.needs_target = false;
    g(&mut st).rig.arsenal.bex[0] = ex;
    for _ in 0..20 {
        crate::levels::djimmi::update_bullets(&mut st, DT);
    }
    let b = g(&mut st).rig.arsenal.bex[0];
    assert!(b.active && b.x > x, "{} {}", b.active, b.x);
}

/// `anim_level_flying_genie_pillar_explode`: 23 cuadros a 24 por segundo. El efecto se va antes de repetir el primero.
#[test]
fn head_pop_never_restarts_its_clip() {
    let mut st = fresh(DIFF_NORMAL);
    one_column(&mut st);
    let hp = g(&mut st).props.head_hp;
    targets::damage(&mut st, targets::ID_HEAD, hp + 1.0);
    let mut seen = 0;
    for _ in 0..90 {
        heal(&mut st);
        frame(&mut st, &IDLE);
        if let Some(f) = g(&mut st).fx.active().next() {
            assert!(((f.t * 24.0) as u32) < 23, "vuelve a empezar en t = {}", f.t);
            seen += 1;
        }
    }
    assert!((53..=56).contains(&seen), "{seen} cuadros");
}

/// El dibujo pasa `angle` a grados en todas las piezas: tiene que caber en un `f32`.
#[test]
fn piece_angles_survive_the_change_to_degrees() {
    let mut st = fresh(DIFF_NORMAL);
    g(&mut st).sphinxes.add(Sphinx { on: true, ..Default::default() });
    let v = DjimmiView::of(&st);
    assert!(v.n_pieces > 0);
    for p in &v.pieces[..v.n_pieces as usize] {
        assert!((p.angle * 57.29578).is_finite(), "tipo {}: {}", p.kind, p.angle);
    }
}
