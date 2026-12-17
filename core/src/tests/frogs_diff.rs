// Ribby & Croaks en Simple / Experto (LevelProperties.Frogs.GetMode) y bugs de tiempo corregidos con las
// trazas de Steam (trace_frogs_*).
use super::*;
use crate::levels::frogs::*;
use core::mem::MaybeUninit;

fn fresh(seed: u32, diff: u8) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_frogs(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    game_set_difficulty(&mut s, diff);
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
fn difficulty_sets_timeline_health() {
    assert_eq!(fresh(1, DIFF_EASY).enemy.hp, 1400.0);
    assert_eq!(fresh(1, DIFF_NORMAL).enemy.hp, 1700.0);
    let h = fresh(1, DIFF_HARD);
    assert_eq!((h.enemy.hp, h.enemy.max_hp), (1900.0, 1900.0));
}

#[test]
fn regular_is_unchanged_by_game_set_difficulty() {
    let mut a = MaybeUninit::<GameState>::uninit();
    game_init_frogs(a.as_mut_ptr(), 77);
    let a = unsafe { a.assume_init() };
    let b = fresh(77, DIFF_NORMAL);
    let (sa, sb) = (game_ref(&a).sim, game_ref(&b).sim);
    assert_eq!((sa.rng, sa.hp, sa.mode), (sb.rng, sb.hp, sb.mode));
}

#[test]
fn mode_props_match_level_properties() {
    let e = mode_props(DIFF_EASY);
    assert!(e.morph_trigger.is_none() && e.roll_trigger == 0.61);
    assert_eq!(e.main_patterns, &[Pattern::TallFireflies, Pattern::ShortRage]);
    assert_eq!((e.main.rage.shot_count, e.roll.rage.shot_count), (5, 3));
    assert_eq!((e.main.fan.power, e.main.clap.bullet_speed), (-225.0, 850.0));
    let h = mode_props(DIFF_HARD);
    assert_eq!((h.roll_trigger, h.morph_trigger), (0.74, Some(0.35)));
    assert_eq!(h.main_patterns, &[Pattern::RagePlusFireflies]);
    assert_eq!(h.roll_patterns.len(), 9);
    assert_eq!((h.main.fan.power, h.main.fireflies.patterns.len()), (-410.0, 7));
    assert_eq!((h.roll.clap.patterns.len(), h.roll.clap.angles.len(), h.roll.clap.bullet_speed), (6, 12, 1030.0));
    assert_eq!((h.main.rage.shot_speed, h.roll.rage.shot_speed), (900.0, 850.0));
    assert_eq!((h.demon.strings.len(), demon_len(h.demon.strings[3])), (8, 13));
    assert_eq!((h.morph.coin_speed, h.morph.tiger_speed), ((800.0, 1000.0), 488.0));
}

#[test]
fn easy_has_no_morph_and_frogs_die_in_roll() {
    let mut s = fresh(5, DIFF_EASY);
    set_boss_hp(&mut s, 1400.0 * 0.5); // por debajo de 0.61 -> Roll
    run(&mut s, 2);
    assert!(game_ref(&s).sim.state == State::Roll);
    set_boss_hp(&mut s, 1400.0 * 0.2); // por debajo de 0.34 de Normal: Simple no tiene Morph
    run(&mut s, 60 * 20);
    assert!(game_ref(&s).sim.state == State::Roll && !game_ref(&s).sim.final_form);
    set_boss_hp(&mut s, 0.0);
    assert!(s.level_won);
}

#[test]
fn hard_main_runs_rage_and_fireflies_together() {
    let mut s = fresh(9, DIFF_HARD);
    run(&mut s, 60 * 4);
    let sim = game_ref(&s).sim;
    assert!(!sim.short_ready() && !sim.tall_ready(), "ragePlusFireflies arranca las dos ranas a la vez");
    run(&mut s, 60 * 20);
    let sim = game_ref(&s).sim;
    assert!(sim.fireballs.iter().any(|f| f.alive) || sim.fireflies.iter().any(|f| f.alive) || !sim.short_ready());
}

#[test]
fn hard_roll_alternates_rage_and_clap() {
    let mut s = fresh(4, DIFF_HARD);
    set_boss_hp(&mut s, 1900.0 * 0.7);
    let (mut rage, mut clap) = (false, false);
    for _ in 0..60 * 60 {
        run(&mut s, 1);
        let g = game_ref(&s);
        rage |= g.sim.state == State::Roll && g.sim.fireballs.iter().any(|f| f.alive);
        clap |= g.sim.claps.iter().any(|c| c.alive);
    }
    assert!(game_ref(&s).sim.state == State::Roll);
    assert!(rage && clap, "Roll de Experto usa ShortRage y ShortClap");
}

#[test]
fn player_is_clamped_to_scene_bounds() {
    // scene_level_frogs.unity bounds.left/right = 640 menos el semiancho de Cuphead (25): Steam topa en -615
    let mut s = fresh(2, DIFF_NORMAL);
    let mut inp = empty_input();
    inp.move_x = -1;
    for _ in 0..120 {
        game_update(&mut s, &inp, 1.0 / 60.0);
    }
    assert_eq!(s.x, -615.0);
}

#[test]
fn shoot_firefly_event_is_at_one_twelfth_of_the_clip() {
    // m_Events de anim_level_frogs_tall_spit_shoot: ShootFirefly a 0.0833 s (antes 0.2917)
    assert!((D_SPIT_SHOOT_EVENT - 0.083_333_336).abs() < 1e-6);
}

#[test]
fn fan_wind_does_not_push_during_ex() {
    // LevelPlayerMotor.Move solo suma fuerzas con superManager en Ready (Steam 232809 f2065)
    let mut s = fresh(3, DIFF_NORMAL);
    let g = game(&mut s);
    g.sim.tall.fan_on = true;
    g.sim.tall.fan_power = -300.0;
    g.sim.tall.fan_t_end = 100.0;
    g.sim.tall.sched.t = 5.0;
    s.ex_timer = 0.3;
    s.ex_fired = true;
    s.ex_aim_x = 0;
    s.ex_aim_y = 1; // EX hacia arriba: sin retroceso
    let x0 = s.x;
    run(&mut s, 1);
    assert_eq!(s.x, x0);
}
