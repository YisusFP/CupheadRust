//! Dificultades, parry, daño al avion, K.O. y FFI.
use super::*;
use crate::levels::djimmi::{DjimmiView, apply_damage, circle_hits, shots};
use crate::levels::{LEVEL_WORDS, hooks};

#[test]
fn state_fits_and_view_is_filled() {
    assert!(core::mem::size_of::<DjimmiState>() <= LEVEL_WORDS * 8);
    assert!(core::mem::align_of::<DjimmiState>() <= 8);
    let st = fresh(DIFF_NORMAL);
    let mut v = core::mem::MaybeUninit::<DjimmiView>::uninit();
    assert_eq!(crate::djimmi_view(&st, v.as_mut_ptr()), 1);
    assert_eq!(unsafe { v.assume_init() }.boss_max_hp, 2600.0);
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
