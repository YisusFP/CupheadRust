// Ribby & Croaks conectadas al GameState.
use super::*;
use crate::levels::frogs::*;
use core::mem::MaybeUninit;

fn fresh(seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_frogs(s.as_mut_ptr(), seed);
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
fn frogs_initial_state() {
    let s = fresh(3);
    assert_eq!(s.level_id, LEVEL_FROGS);
    assert_eq!(s.enemy.hp, 1700.0);
    assert!(game_ref(&s).sim.state == State::Main);
}

#[test]
fn player_shot_hurts_the_short_frog_and_not_the_tall_one_in_main() {
    let mut s = fresh(3);
    let sb = short_box(&game_ref(&s).sim);
    assert!(circle_hits(&mut s, sb.0, sb.1, 10.0));
    apply_damage(&mut s, 5.0);
    assert_eq!(game_ref(&s).sim.hp, 1695.0);
    assert!(circle_hits(&mut s, 560.0, 200.0, 5.0)); // zona solo de la rana alta
    apply_damage(&mut s, 5.0);
    assert_eq!(game_ref(&s).sim.hp, 1695.0); // la alta no recibe dano en Main
}

#[test]
fn fireball_hits_player_and_pink_one_can_be_parried() {
    let mut s = fresh(5);
    s.x = -300.0;
    s.y = FROGS_GROUND_Y;
    game(&mut s).sim.fireballs[0] = Fireball { alive: true, parry: true, x: -335.0, y: -150.0, vx: -900.0 };
    s.parry_timer = 0.2;
    assert!(try_parry(&mut s, -150.0));
    assert!(!game_ref(&s).sim.fireballs[0].alive);
    assert_eq!(s.parries_count, 1);
    game(&mut s).sim.fireballs[1] = Fireball { alive: true, parry: false, x: -300.0, y: -150.0, vx: -900.0 };
    let hp0 = s.hp;
    run(&mut s, 30);
    assert!(s.hp < hp0 || s.invuln_timer > 0.0);
}

#[test]
fn fan_pushes_player_during_roll_phase() {
    let mut s = fresh(11);
    game(&mut s).sim.damage_short(1700.0 * 0.25);
    s.x = 300.0;
    let mut min_x: f32 = 300.0;
    for _ in 0..(60 * 40) {
        run(&mut s, 1);
        min_x = min_x.min(s.x);
        if s.hp <= 0 {
            break;
        }
    }
    assert!(min_x < 300.0 || s.hp <= 0);
}

#[test]
fn machine_dies_into_knockout() {
    let mut s = fresh(9);
    {
        let g = game(&mut s);
        g.sim.hp = 3.0;
        g.sim.state = State::Morph;
        g.sim.final_form = true;
        g.sim.morphed.active = true;
        g.sim.morphed.damageable = true;
    }
    let b = morph_box();
    assert!(circle_hits(&mut s, b.0, b.1, 10.0));
    apply_damage(&mut s, 5.0);
    assert!(s.level_won);
    assert_eq!(s.enemy.hp, 0.0);
    run(&mut s, 200);
    assert!(game_ref(&s).ko_burst > 0);
}

#[test]
fn full_fight_runs_two_minutes_without_panics() {
    let mut s = fresh(77);
    s.hp = 100;
    run(&mut s, 60 * 120);
    assert!(game_ref(&s).sim.time > 100.0);
}
