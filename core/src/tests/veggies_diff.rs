// The Root Pack: Simple/Experto de Papa, Cebolla y Rabano, golpe en el intro de la Cebolla,
// In_Idle/llanto contra Steam y death_progress por dificultad. Extraido de tests/veggies.rs.
use super::veggies::kill_potato_and_wait_next_phase;
use super::*;

const DT: f32 = 1.0 / 60.0;

fn step(s: &mut GameState) {
    s.invuln_timer = 10.0; // el jugador no debe morir ni cortar la IA durante las mediciones
    game_update(s, &empty_input(), DT);
}

// Tiempos (s) de cada escupitajo de la Papa (Shoot @0.375 del clip) y bala creada
fn potato_shots(difficulty: u8, n: usize) -> Vec<(f32, bool, f32)> {
    let mut s = fresh_state(3);
    game_set_difficulty(&mut s, difficulty);
    s.enemy.anim_id = 0;
    s.enemy_fire_timer = 0.0;
    let mut out = Vec::new();
    let mut t = 0.0f32;
    while out.len() < n && t < 60.0 {
        let before = s.enemy_shot_count;
        step(&mut s);
        t += DT;
        if s.enemy_shot_count != before && s.enemy_shot_count != 0 {
            // la recien creada es la mas cercana al gunRoot (x = 180, avanza hacia la izquierda)
            let b = s
                .enemy_bullets
                .iter()
                .filter(|b| b.active && b.kind == 0)
                .max_by(|a, b| a.x.total_cmp(&b.x))
                .copied()
                .unwrap();
            out.push((t, b.parryable, b.vx));
        }
    }
    out
}

// Modelo de potato_cr en frames (Steam Regular 203456/215735, descontando la pausa de parry):
// entre tiros 1 + ceil(delay*60) + 23 (evento Shoot @0.375 = 22.5 frames) y entre series se
// suman ceil(seriesDelay*60) + ceil(0.6*60); al final ceil(idleTime*60).
fn check_intervals(shots: &[(f32, bool, f32)], expected_frames: &[i32]) {
    for (i, e) in expected_frames.iter().enumerate() {
        let got = ((shots[i + 1].0 - shots[i].0) / DT).round() as i32;
        assert!((got - e).abs() <= 1, "intervalo {i}: {got} vs {e} frames");
    }
}

#[test]
fn potato_easy_and_hard_follow_potato_cr_and_hp_by_difficulty() {
    for (d, hp) in [(DIFF_EASY, 450.0), (DIFF_NORMAL, 360.0), (DIFF_HARD, 400.0)] {
        let mut s = fresh_state(1);
        game_set_difficulty(&mut s, d);
        assert_eq!((s.enemy.hp, s.enemy.max_hp), (hp, hp));
    }
    // Easy: 3 series de 3, delays GetFloatAt(1 - g/2) de MinMax(0.4, 0.7) = 0.7/0.55/0.4,
    // entre series seriesDelay 1.2 + 0.6, al final idleTime 3.
    let e = potato_shots(DIFF_EASY, 10);
    assert!(e.iter().all(|b| b.2 == -600.0));
    let parry: Vec<bool> = e.iter().map(|b| b.1).collect();
    assert_eq!(parry, [false, false, true, false, false, true, false, false, true, false]);
    check_intervals(&e, &[66, 66, 174, 57, 57, 165, 48, 48, 228]);
    // Hard: 3 series de 4, delays 0.4/0.25/0.1 (todos interrumpen el clip), idleTime 2.5
    let h = potato_shots(DIFF_HARD, 13);
    assert!(h.iter().all(|b| b.2 == -1000.0));
    assert!(h.iter().enumerate().all(|(i, b)| b.1 == (i % 4 == 3)));
    check_intervals(&h, &[48, 48, 48, 144, 39, 39, 39, 135, 30, 30, 30, 180]);
    // Regular: 0.6/0.4/0.2, -700, 4.o parryable. Steam: 60-61 | 156 | 48-49 | (144) | 36-37
    let n = potato_shots(DIFF_NORMAL, 12);
    assert!(n.iter().all(|b| b.2 == -700.0) && n[3].1 && !n[2].1);
    check_intervals(&n, &[60, 60, 60, 156, 48, 48, 48, 144, 36, 36, 36]);
}

fn onion_state(difficulty: u8) -> GameState {
    let mut s = fresh_state(9);
    game_set_difficulty(&mut s, difficulty);
    kill_potato_and_wait_next_phase(&mut s);
    assert_eq!((s.enemy.phase, s.enemy.anim_id), (1, 4));
    s
}

fn shoot_onion(s: &mut GameState) {
    s.bullets[0] = Bullet { active: true, x: 0.0, y: -115.0, vx: 0.0, vy: 0.0 };
    step(s);
}

#[test]
fn onion_shot_during_end_of_intro_triggers_sad_start_then_takes_damage() {
    let mut s = onion_state(DIFF_NORMAL);
    assert_eq!(s.enemy.hp, 400.0);
    // < 0.9167s: CircleCollider2D apagado, el tiro no cuenta
    s.enemy.anim_time = 0.5;
    shoot_onion(&mut s);
    assert!(s.veggies.onion_passive && !s.veggies.onion_sad_pending);
    // 1.er golpe en el tramo final del In: SadStart pendiente, sin dano (state Idle -> Crying)
    s.enemy.anim_time = 2.0;
    shoot_onion(&mut s);
    assert_eq!((s.enemy.hp, s.enemy.anim_id), (400.0, 4));
    assert!(!s.veggies.onion_passive && s.veggies.onion_sad_pending);
    // Siguientes golpes ya restan vida aunque siga en In (Steam: boss_hp baja durante intro_*)
    shoot_onion(&mut s);
    assert_eq!(s.enemy.hp, 400.0 - BULLET_DAMAGE);
    // In termina (2.7917s) -> In_Idle completo (1.5833s) -> Sad_Start
    let mut frames = 0;
    while s.enemy.anim_id != 6 && frames < 300 {
        step(&mut s);
        frames += 1;
    }
    assert_eq!(s.enemy.anim_id, 6);
    let expected = (2.7916667 - 2.0 - DT + 1.5833333) / DT;
    assert!((frames as f32 - expected).abs() <= 2.0, "{frames} vs {expected}");
}

#[test]
fn onion_in_idle_loops_and_happy_exit_waits_for_loop_end_like_steam() {
    // Steam 215912: level_veggies_onion_rise@1110, OnionVoiceExisBashfulSFX@1585 (t=0.375 del clip)
    // -> Happy_Exit a 452.5 frames = 2.7917 + 3 * 1.5833s
    let mut s = onion_state(DIFF_NORMAL); // frame del cambio de fase = Start() (rise SFX)
    assert!(s.sfx_flags & SFX_ONION_RISE != 0);
    let mut frames = 0;
    let mut progress_before_exit = 0.0;
    while s.sfx_flags & SFX_ONION_BASHFUL == 0 && frames < 600 {
        step(&mut s);
        frames += 1;
        if s.enemy.anim_id == 3 {
            progress_before_exit = crate::levels::veggies::death_progress(&s);
        }
    }
    assert_eq!(s.enemy.anim_id, 7);
    assert!((474..=476).contains(&frames), "rise -> bashful SFX: {frames} (Steam 475)");
    // OnionHappyLeave suma los 400 HP al cumplir happyTime (6s), antes de Happy_Exit
    assert!((progress_before_exit - 760.0 / 1235.0).abs() < 1e-4);
}

#[test]
fn onion_cry_break_waits_for_last_attack_loop_like_steam() {
    // Steam 203456: StartCrying@1471 -> StopCrying@1554 (83) | StartCrying@1606 -> @1988 (382)
    let mut s = onion_state(DIFF_NORMAL);
    s.enemy.anim_id = 6;
    s.enemy.anim_time = 0.0;
    s.veggies.onion_passive = false;
    let until = |s: &mut GameState, id: u8| {
        let mut n = 0;
        while s.enemy.anim_id != id && n < 900 {
            step(s);
            n += 1;
        }
        n
    };
    until(&mut s, 1);
    let first = until(&mut s, 2);
    assert!((82..=84).contains(&first), "{first}");
    until(&mut s, 1);
    let second = until(&mut s, 2);
    assert!((381..=384).contains(&second), "{second}");
}

#[test]
fn onion_and_radish_hard_use_official_values() {
    let hard_rows: [[f32; 11]; 7] = [
        [280.0, 500.0, 330.0, 630.0, 280.0, 400.0, 350.0, 550.0, 280.0, 630.0, 300.0],
        [630.0, 280.0, 400.0, 500.0, 320.0, 450.0, 280.0, 630.0, 505.0, 330.0, 630.0],
        [280.0, 630.0, 350.0, 550.0, 405.0, 460.0, 280.0, 635.0, 535.0, 280.0, 600.0],
        [330.0, 480.0, 630.0, 280.0, 520.0, 630.0, 280.0, 350.0, 450.0, 280.0, 570.0],
        [450.0, 630.0, 350.0, 280.0, 400.0, 560.0, 460.0, 325.0, 630.0, 280.0, 420.0],
        [630.0, 450.0, 280.0, 330.0, 550.0, 415.0, 630.0, 580.0, 280.0, 500.0, 330.0],
        [330.0, 280.0, 505.0, 630.0, 450.0, 630.0, 280.0, 580.0, 330.0, 400.0, 550.0],
    ];
    let mut s = onion_state(DIFF_HARD);
    assert_eq!((s.enemy.hp, s.enemy.max_hp), (425.0, 425.0));
    s.enemy.anim_id = 6;
    s.enemy.anim_time = 1.25 - DT / 2.0;
    s.veggies.onion_passive = false;
    step(&mut s); // StartCrying
    assert_eq!(s.enemy.anim_id, 1);
    s.veggies.onion_cry_target = 100; // que no llegue Sad_Cry_Break (StopCrying elige otro patron)
    // lado derecho: posiciones, tiempos (tearAnticipate 0.1 + Random(0.3,0.7), luego +0.005) y rosas
    let (mut t, mut right) = (0.0f32, Vec::<(f32, f32, bool)>::new());
    let mut seen = [false; MAX_ENEMY_BULLETS];
    let mut fall_frames = None;
    while right.len() < 13 && t < 12.0 {
        step(&mut s);
        t += DT;
        for (i, b) in s.enemy_bullets.iter().enumerate() {
            if b.active && b.kind == 1 && !seen[i] {
                seen[i] = true;
                if b.x > 0.0 {
                    right.push((t, b.x, b.parryable));
                }
            } else if !b.active && seen[i] {
                seen[i] = false;
                fall_frames.get_or_insert(i);
            }
        }
    }
    let row =
        hard_rows.iter().find(|r| r.iter().zip(&right).all(|(x, b)| *x == b.1)).unwrap_or_else(|| panic!("{right:?}"));
    assert_eq!(right[11].1, row[0]); // Mathf.Repeat: vuelve al inicio del patron
    assert!(right[0].0 >= 0.1 + 0.3 - DT && right[0].0 <= 0.1 + 0.7 + DT);
    for w in right.windows(2) {
        let gap = w[1].0 - w[0].0;
        assert!(gap >= 0.305 - DT && gap <= 0.705 + DT, "gap {gap}");
    }
    let first_pink = right.iter().position(|b| b.2).unwrap() + 1;
    assert!(first_pink == 5 || first_pink == 6, "pinkTearRange(5,7): {first_pink}");
    // tearTime 0.9: la lagrima llega al suelo en 54 frames
    let mut eb = s.enemy_bullets[0];
    eb.active = true;
    eb.kind = 1;
    eb.anim_time = 0.0;
    eb.x = 700.0; // lejos del jugador (x = -370) y dentro de los limites (760)
    let mut s2 = fresh_state(1);
    game_set_difficulty(&mut s2, DIFF_HARD);
    s2.enemy_bullets[0] = eb;
    let mut n = 0;
    while s2.enemy_bullets[0].active && n < 100 {
        step(&mut s2);
        n += 1;
    }
    assert!((54..=55).contains(&n), "{n}");

    // Rabano Hard: hp 260, maxSpeed 775, acceleration 915
    let mut r = onion_state(DIFF_HARD);
    r.enemy.anim_id = 7;
    r.enemy.anim_time = 3.70;
    step(&mut r);
    assert_eq!((r.veggies.radish.hp, r.veggies.radish.max_hp), (260.0, 260.0));
    r.veggies.radish.timer = 0.0;
    r.veggies.radish.anim_id = 1;
    r.veggies.radish.x = 0.0;
    r.x = 500.0;
    step(&mut r);
    assert!((r.veggies.radish.vx - 915.0 * DT).abs() < 1e-3);
    let mut max_vx = 0.0f32;
    for _ in 0..60 {
        r.x = r.veggies.radish.x + 300.0;
        step(&mut r);
        max_vx = max_vx.max(r.veggies.radish.vx);
    }
    assert!((max_vx - 775.0).abs() < 1e-3, "maxSpeed: {max_vx}");
}

#[test]
fn radish_dies_only_below_zero_health() {
    let mut s = fresh_state(4);
    s.enemy.phase = 2;
    s.enemy.anim_id = 0;
    s.veggies.radish = Radish { active: true, anim_id: 1, facing: 1, x: 100.0, y: -186.0, hp: 8.0, ..s.veggies.radish };
    for (expect_dead, hp_after) in [(false, 4.0), (false, 0.0), (true, 0.0)] {
        let (rx, ry, _, _) = radish_hurtbox(&s.veggies.radish);
        s.bullets[0] = Bullet { active: true, x: rx, y: ry, vx: 0.0, vy: 0.0 };
        step(&mut s);
        assert_eq!((s.veggies.radish.dead, s.veggies.radish.hp), (expect_dead, hp_after));
    }
}

#[test]
fn death_progress_uses_timeline_total_per_difficulty() {
    use crate::levels::veggies::death_progress;
    let mut s = fresh_state(2);
    game_set_difficulty(&mut s, DIFF_EASY);
    s.enemy.hp = 360.0;
    assert!((death_progress(&s) - 90.0 / 900.0).abs() < 1e-5);
    // Easy no tiene Cebolla: Papa (450) + Zanahoria (450)
    s.enemy.phase = 2;
    s.enemy.max_hp = 450.0;
    s.enemy.hp = 225.0;
    assert!((death_progress(&s) - 675.0 / 900.0).abs() < 1e-5);
    s.difficulty = DIFF_NORMAL;
    s.enemy.phase = 1;
    s.enemy.hp = 200.0;
    assert!((death_progress(&s) - 560.0 / 1235.0).abs() < 1e-5);
    s.difficulty = DIFF_HARD;
    s.enemy.phase = 2;
    s.enemy.max_hp = 475.0;
    s.enemy.hp = 175.0;
    assert!((death_progress(&s) - 1125.0 / 1300.0).abs() < 1e-5);
    // Por la ruta real de muerte del jugador (Hard, Papa a 300/400)
    let mut d = fresh_state(2);
    game_set_difficulty(&mut d, DIFF_HARD);
    d.enemy.hp = 300.0;
    d.hp = 1;
    d.enemy_bullets[0] =
        EnemyBullet { active: true, kind: 0, x: d.x, y: d.y + 40.0, vx: 0.0, vy: 0.0, ..d.enemy_bullets[0] };
    game_update(&mut d, &empty_input(), DT);
    assert_eq!(d.hp, 0);
    assert!((d.death_progress - 100.0 / 1300.0).abs() < 1e-5);
}

#[test]
fn charge_full_onion_contact_matches_steam_180552() {
    // _shots.csv -224444 nace en f3767. _boss.csv B: centro (0,-115), radio 220.
    // El primer impacto H de este disparo (46) llega en f3771, no en f3770.
    use crate::weapons::kinds::charge;
    let mut pool = crate::weapons::kinds::ShotPool::new();
    assert!(pool.spawn(charge::fire_basic(-395.666443, -203.996857, 0.0, true)));
    for frame in 3768..=3771 {
        pool.update(DT);
        assert_eq!(charge::full_circle_hit(&pool.shots[0], DT, 0.0, -115.0, 220.0), frame == 3771);
    }
}

#[test]
fn spread_after_switch_during_lobber_ex_uses_ex_origin() {
    let mut s = fresh_state(42);
    crate::init::game_set_weapon(&mut s, WEAPON_BOUNCER, WEAPON_SPREAD);
    s.ex_timer = 0.2;
    s.ex_fired = true;
    s.ex_aim_x = 1;
    crate::init::game_switch_weapon(&mut s);
    let mut input = empty_input();
    input.shoot_held = true;
    let (x, y) = (s.x, s.y);
    game_update(&mut s, &input, DT);
    let pool = &crate::weapons::loadout::ws_ref(&s).pool;
    assert_eq!(pool.shots.iter().filter(|b| b.active && b.x == x && b.y == y + 54.0).count(), 5);
}
