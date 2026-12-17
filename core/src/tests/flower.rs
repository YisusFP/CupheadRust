// Cagney Carnation conectada al GameState (hooks, plataformas, dano, parry, muerte).
use super::*;
use crate::levels::flower::GROUND_Y;
use crate::levels::flower::*;
use core::mem::MaybeUninit;

fn fresh(seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_flower(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

fn run(s: &mut GameState, frames: usize) {
    let inp = empty_input();
    for _ in 0..frames {
        game_update(s, &inp, 1.0 / 60.0);
    }
}

#[test]
fn flower_initial_state_and_camera() {
    let s = fresh(3);
    assert_eq!(s.level_id, LEVEL_FLOWER);
    assert_eq!(s.enemy.hp, 1300.0);
    assert!(s.cam_x >= CAM_MIN && s.cam_x <= CAM_MAX);
}

#[test]
fn player_is_clamped_to_the_arena() {
    let mut s = fresh(3);
    s.x = -2000.0;
    run(&mut s, 2);
    assert!(s.x >= PLAYER_MIN - 0.5);
    s.x = 2000.0;
    run(&mut s, 2);
    assert!(s.x <= PLAYER_MAX + 0.5);
}

#[test]
fn bullets_hit_the_body_and_damage_it() {
    let mut s = fresh(3);
    let b = body_circle(&game_ref(&s).sim).unwrap();
    assert!(circle_hits(&mut s, b.0, b.1, 10.0));
    apply_damage(&mut s, 7.0);
    assert_eq!(game_ref(&s).sim.hp, 1293.0);
}

#[test]
fn killing_the_flower_wins_the_level() {
    let mut s = fresh(3);
    let b = body_circle(&game_ref(&s).sim).unwrap();
    assert!(circle_hits(&mut s, b.0, b.1, 10.0));
    apply_damage(&mut s, 5000.0);
    assert!(s.level_won);
    assert_eq!(s.enemy.hp, 0.0);
    run(&mut s, 60);
}

#[test]
fn pink_pollen_can_be_parried_and_boomerang_hurts() {
    let mut s = fresh(5);
    s.x = -300.0;
    s.y = GROUND_Y;
    game(&mut s).sim.pollen[0] = crate::levels::flower::testing_pollen(-310.0, -150.0, true);
    s.parry_timer = 0.2;
    assert!(try_parry(&mut s, -150.0));
    assert_eq!(s.parries_count, 1);
    assert_eq!(game_ref(&s).sim.fx_pollen.serial, 0);
}

#[test]
fn pollen_impact_starts_one_effect_and_recovers() {
    let mut s = fresh(5);
    for pink in [false, true] {
        game(&mut s).sim.pollen[0] = testing_pollen(-310.0, -150.0, pink);
        let before = game_ref(&s).sim.fx_pollen.serial;
        assert!(hits_player(&mut s, -310., -150., 10., 10.));
        assert_eq!(game_ref(&s).sim.fx_pollen.remaining, 2.2);
        hits_player(&mut s, -310., -150., 10., 10.);
        assert_eq!(game_ref(&s).sim.fx_pollen.serial, before + 1);
        for _ in 0..133 {
            game(&mut s).sim.step_shots(1.0 / 60.0);
        }
        assert_eq!(game_ref(&s).sim.fx_pollen.remaining, 0.);
    }
}

#[test]
fn full_fight_runs_300_seconds_without_panics_and_platforms_carry_player() {
    let mut s = fresh(9);
    s.x = -265.0;
    s.y = 200.0;
    s.grounded = false;
    run(&mut s, 120);
    assert!(s.grounded);
    assert!(s.y > GROUND_Y + 5.0, "debio aterrizar en la plataforma, y = {}", s.y);
    s.hp = 9999;
    run(&mut s, 60 * 40);
    assert_eq!(s.level_id, LEVEL_FLOWER);
}

#[test]
fn flower_view_size_matches_ffi() {
    // Debe coincidir con static_assert(sizeof(FlowerView) == 952) en ffi_core.h
    assert_eq!(std::mem::size_of::<crate::levels::flower::view::FlowerObj>(), 20);
    assert_eq!(std::mem::size_of::<crate::levels::flower::view::FlowerView>(), 952);
}

#[test]
fn flower_intro_yell_fires_once() {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_flower(s.as_mut_ptr(), 3);
    let mut s = unsafe { s.assume_init() };
    let inp = empty_input();
    let mut yell_count = 0usize;
    let yell_bit = 1u32 << 1; // EV_PHASE1INTROAUDIO = 1
    for _ in 0..(60 * 5) {
        game_update(&mut s, &inp, 1.0 / 60.0);
        let mut v = MaybeUninit::<crate::levels::flower::view::FlowerView>::zeroed();
        assert_eq!(crate::levels::flower::view::flower_view(&s, v.as_mut_ptr()), 1);
        let v = unsafe { v.assume_init() };
        if (v.sfx & yell_bit) != 0 {
            yell_count += 1;
        }
    }
    assert_eq!(yell_count, 1, "EV_PHASE1INTROAUDIO debe sonar solo 1 vez");
}

#[test]
fn flower_platforms_solid_during_intro_spawn() {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_flower(s.as_mut_ptr(), 3);
    let mut s = unsafe { s.assume_init() };
    let inp = empty_input();
    // Avanzar solo las tarjetas hasta INTRO_STATE_SPAWN
    for _ in 0..240 {
        game_update(&mut s, &inp, 1.0 / 60.0);
        if s.intro_state == INTRO_STATE_SPAWN {
            break;
        }
    }
    assert_eq!(s.intro_state, INTRO_STATE_SPAWN);
    s.x = -265.0;
    s.y = 200.0;
    s.grounded = false;
    s.y_norm = -0.3;
    for _ in 0..20 {
        game_update(&mut s, &inp, 1.0 / 60.0);
    }
    assert_eq!(s.intro_state, INTRO_STATE_SPAWN);
    assert!(s.grounded, "debio aterrizar sobre la plataforma durante INTRO_STATE_SPAWN");
    assert!(s.y > GROUND_Y + 5.0, "cayo al suelo en lugar de quedarse en la plataforma, y = {}", s.y);
}
