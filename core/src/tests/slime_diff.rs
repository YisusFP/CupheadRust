// Goopy Le Grande: dificultades Simple (DIFF_EASY) y Experto (DIFF_HARD).
// Valores de LevelProperties.Slime.GetMode / CreateTimeline (cuphead-unity-pruebas/LevelProperties.cs).
use super::*;
use crate::levels::slime::*;
use core::mem::MaybeUninit;

fn slime_with(diff: u8, seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    game_set_difficulty(&mut s, diff); // main.cpp lo llama justo despues de game_init_*
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

fn step(s: &mut GameState, frames: usize) {
    let inp = empty_input();
    for _ in 0..frames {
        game_update(s, &inp, 1.0 / 60.0);
        s.hp = 3;
        s.invuln_timer = 99.0;
    }
}

fn step_until<F: Fn(&GameState) -> bool>(s: &mut GameState, max: usize, f: F) -> bool {
    for _ in 0..max {
        if f(s) {
            return true;
        }
        step(s, 1);
    }
    f(s)
}

/// Cuadros en el suelo entre dos saltos (patron forzado a "LJ").
fn ground_frames(s: &mut GameState) -> usize {
    s.slime.pattern_len = parse_pattern("LJ", &mut s.slime.pattern, &mut s.slime.pattern_delay);
    let (mut n, mut seen_air) = (0, false);
    for _ in 0..600 {
        step(s, 1);
        s.slime.jumps_left = 99;
        if s.slime.in_air {
            if n > 0 && seen_air {
                return n;
            }
            seen_air = true;
            n = 0;
        } else if seen_air {
            n += 1;
        }
    }
    n
}

#[test]
fn slime_normal_difficulty_keeps_init_state() {
    // game_set_difficulty(Regular) no consume RNG ni cambia nada respecto a init().
    let mut a = MaybeUninit::<GameState>::uninit();
    game_init_slime(a.as_mut_ptr(), 21);
    let a = unsafe { a.assume_init() };
    let b = slime_with(DIFF_NORMAL, 21);
    assert_eq!(a.rng, b.rng);
    assert_eq!(b.enemy.max_hp, SLIME_HP);
    assert_eq!(a.slime.ground_delay, b.slime.ground_delay);
    assert_eq!(a.slime.pattern_len, b.slime.pattern_len);
    assert_eq!(a.slime.pattern, b.slime.pattern);
    assert_eq!(b.slime.jump_state, JS_MAIN);
}

#[test]
fn slime_easy_uses_simple_properties_and_generic_state() {
    let mut s = slime_with(DIFF_EASY, 3);
    assert_eq!(s.enemy.hp, 1000.0); // timeline.health / hp de Simple
    assert_eq!(s.enemy.max_hp, 1000.0);
    assert!(step_until(&mut s, 60 * 6, |s| s.slime.sub == SUB_SQUISH));
    assert_eq!(s.slime.jump_state, JS_MAIN);
    assert_eq!(s.slime.ground_delay, 0.35);
    assert_eq!(s.slime.pattern_len, 10); // "LJ,LJ,HJ,LJ,RJ,HJ,LJ,HJ,LJ,HJ"
    // Generic (0.8): no para corrutinas; el siguiente ciclo de jump_cr captura las propiedades nuevas.
    apply_damage(&mut s, 210.0); // 790 / 1000 = 0.79
    assert!(!s.slime.wants_transform, "Generic no transforma");
    assert_eq!(current_jump_state(&s, &s.slime), JS_GENERIC);
    s.slime.jumps_left = 0;
    s.enemy.x = 0.0;
    s.x = 300.0;
    assert!(step_until(&mut s, 60 * 10, |s| s.slime.sub == SUB_PUNCH));
    assert_eq!(s.slime.punch_pre_hold, 0.85, "Punch(0.85, 0.4) en Simple");
    assert!(step_until(&mut s, 60 * 10, |s| s.slime.sub == SUB_SQUISH && s.slime.jump_state == JS_GENERIC));
    assert_eq!(s.slime.pattern_len, 11); // "HJ,HJ,LJ,HJ,LJ,RJ,HJ,LJ,LJ,HJ,LJ"
    // BigSlime en 0.56, no en 0.76.
    apply_damage(&mut s, 200.0); // 0.59
    assert!(!s.slime.wants_transform);
    apply_damage(&mut s, 40.0); // 0.55
    assert!(s.slime.wants_transform);
}

#[test]
fn slime_easy_has_no_tombstone_and_big_slime_takes_the_knockout() {
    let mut s = slime_with(DIFF_EASY, 5);
    apply_damage(&mut s, 450.0); // 0.55
    assert!(step_until(&mut s, 60 * 40, |s| s.slime.mode == MODE_BIG));
    assert_eq!(s.slime.jump_state, JS_BIG);
    assert_eq!(s.slime.ground_delay, 0.45);
    // Por debajo de 0.31 / 0.36 el grande sigue peleando: Simple no tiene estado Tombstone.
    apply_damage(&mut s, 450.0); // 100 / 1000
    assert_ne!(s.slime.sub, SUB_DYING);
    assert!(!s.slime.wants_transform);
    step(&mut s, 60 * 3);
    assert_eq!(s.slime.mode, MODE_BIG);
    // 0 HP -> OnBossDeath -> Die(false): GroundDeath/AirDeath y KO, nunca la lapida.
    apply_damage(&mut s, 200.0);
    assert!(s.level_won);
    assert!(s.slime.anim == A_BIG_DEATH_GROUND || s.slime.anim == A_BIG_DEATH_FALLING);
    step(&mut s, 60 * 8);
    assert_eq!(s.slime.mode, MODE_BIG);
}

#[test]
fn slime_hard_uses_expert_timeline_and_jumps() {
    let mut s = slime_with(DIFF_HARD, 7);
    assert_eq!(s.enemy.hp, 1400.0);
    assert!(step_until(&mut s, 60 * 6, |s| s.slime.sub == SUB_SQUISH));
    assert_eq!(s.slime.ground_delay, 0.001);
    // groundDelay 0.001 + espera de la corrutina: sale al terminar el ciclo de Jump_Squish_Loop siguiente,
    // bastante antes que en Regular (34 cuadros con 0.2 s).
    let small = ground_frames(&mut s);
    assert!(small > 0 && small < 34, "suelo chico en Experto: {small}");
    // BigSlime sigue en 0.76.
    apply_damage(&mut s, 330.0); // 1070 / 1400 = 0.764
    assert!(!s.slime.wants_transform);
    apply_damage(&mut s, 10.0); // 0.757
    assert!(s.slime.wants_transform);
    assert!(step_until(&mut s, 60 * 40, |s| s.slime.mode == MODE_BIG));
    assert_eq!(s.slime.ground_delay, 0.05);
    // Tombstone en 0.36 (no en 0.31).
    apply_damage(&mut s, 550.0); // 510 / 1400 = 0.364
    assert_ne!(s.slime.sub, SUB_DYING);
    assert!(!s.slime.wants_transform && !s.slime.die_on_land);
    apply_damage(&mut s, 10.0); // 0.357
    assert!(s.slime.sub == SUB_DYING || s.slime.die_on_land);
    assert!(step_until(&mut s, 60 * 15, |s| s.slime.mode == MODE_TOMB));
}

#[test]
fn slime_hard_tombstone_uses_expert_speed_and_offsets() {
    let mut s = slime_with(DIFF_HARD, 11);
    apply_damage(&mut s, 340.0);
    assert!(step_until(&mut s, 60 * 40, |s| s.slime.mode == MODE_BIG));
    apply_damage(&mut s, 560.0); // 500 / 1400
    assert!(step_until(&mut s, 60 * 15, |s| s.slime.mode == MODE_TOMB));
    // attackOffsetString de Experto: 11 offsets; moveSpeed 1050; attackDelay MinMax(1.5, 4).
    assert!(step_until(&mut s, 60 * 5, |s| s.slime.sub == TOMB_MOVE && s.slime.tomb_move_time > 0.0));
    assert!((s.slime.tomb_offset_idx as usize) < 11);
    let expected = (if s.slime.tomb_dir > 0 { 500.0f32 } else { -500.0 } - s.slime.tomb_from_x).abs() / 1050.0;
    assert!((s.slime.tomb_move_time - expected.max(0.0001)).abs() < 1.0e-5);
    assert!((1.5..4.0).contains(&s.slime.tomb_attack_delay));
}

/// Saltos (arcos en el aire) del grande desde TurnBig hasta su primer punetazo.
fn big_arcs_before_first_punch(diff: u8, seed: u32, dmg: f32) -> i32 {
    let mut s = slime_with(diff, seed);
    apply_damage(&mut s, dmg);
    assert!(step_until(&mut s, 60 * 40, |s| s.slime.mode == MODE_BIG));
    let (mut arcs, mut was_air) = (0, false);
    for _ in 0..(60 * 40) {
        step(&mut s, 1);
        if s.slime.in_air && !was_air {
            arcs += 1;
        }
        was_air = s.slime.in_air;
        if s.slime.sub == SUB_PUNCH {
            return arcs;
        }
    }
    panic!("el grande no llego a golpear");
}

#[test]
fn slime_big_first_punch_uses_main_initial_jump_count() {
    // LevelInit (estado Main): jumpsBeforeFirstPunch = bigSlimeInitialJumpPunchCount -> 4 Simple, 3 Regular/Experto.
    // Steam (av 002618, 002757, 122534, 155128, 155411): el grande salta 3 veces antes del primer golpe.
    assert_eq!(slime_with(DIFF_EASY, 1).slime.jumps_before_punch, 4);
    assert_eq!(slime_with(DIFF_NORMAL, 1).slime.jumps_before_punch, 3);
    assert_eq!(slime_with(DIFF_HARD, 1).slime.jumps_before_punch, 3);
    assert_eq!(big_arcs_before_first_punch(DIFF_NORMAL, 3, 300.0), 3);
    assert_eq!(big_arcs_before_first_punch(DIFF_HARD, 3, 340.0), 3);
    assert_eq!(big_arcs_before_first_punch(DIFF_EASY, 3, 450.0), 4);
}

#[test]
fn slime_easy_air_knockout_lands_directly_in_death_loop() {
    // SlimeLevelSlime.airDeath_cr + animator_level_slime_big_slime.controller:
    // Death_Falling --Continue (exitTime=0)--> Death_Loop (sin pasar por Death_Ground).
    let mut s = slime_with(DIFF_EASY, 5);
    apply_damage(&mut s, 450.0);
    assert!(step_until(&mut s, 60 * 40, |s| s.slime.mode == MODE_BIG && s.slime.in_air));
    apply_damage(&mut s, 600.0); // 0 HP en el aire -> AirDeath
    assert!(s.level_won);
    assert_eq!(s.slime.anim, A_BIG_DEATH_FALLING);
    assert!(step_until(&mut s, 60 * 5, |s| !s.slime.in_air));
    assert_eq!(s.slime.anim, A_BIG_DEATH_LOOP);
}
