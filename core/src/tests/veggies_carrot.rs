// The Root Pack: pruebas de la zanahoria
// Extraido de tests/veggies.rs (sin cambios).
use super::*;

#[test]
fn carrot_knockout_freezes_mini_carrots_and_keeps_rings() {
    let mut s = fresh_state(42);
    s.enemy.phase = 2;
    s.enemy.anim_id = 0;
    s.enemy.hp = 4.0;
    s.bullets[0] = Bullet { active: true, x: s.enemy.x, y: s.enemy.y, vx: 0.0, vy: 0.0 };
    s.enemy_bullets[0] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: false,
        x: 10.0,
        y: 10.0,
        vx: 0.0,
        vy: -250.0,
        kind: 2,
        hp: 4.0,
        anim_time: 1.0,
        death_delay: 0.0,
    };
    s.enemy_bullets[1] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: false,
        x: s.x,
        y: s.y + 50.0,
        vx: 0.0,
        vy: 0.0,
        kind: 3,
        hp: 0.0,
        anim_time: 0.2,
        death_delay: 0.0,
    };
    let inp = empty_input();
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert!(s.level_won);
    assert_ne!(s.sfx_flags & SFX_KNOCKOUT, 0);
    // OnDeath(): collider apagado + parentDied_cr Random(0, 0.5); el anillo (BasicProjectile) sigue
    assert_eq!(s.enemy_bullets[0].hp, crate::levels::veggies::carrot_minis::PARENT_DIED_HP);
    assert!(s.enemy_bullets[0].death_delay <= 0.5);
    assert!(s.enemy_bullets[1].active);
    assert_eq!(s.hp, 3);
    s.win_timer = WIN_KO_LEN; // saltar la tarjeta de KO (1.125s de pausa)
    for _ in 0..35 {
        game_update(&mut s, &inp, 1.0 / 60.0);
    }
    // Steam 203456/215912: queda congelada y sigue visible, sin explotar
    let frozen = s.enemy_bullets[0];
    assert!(frozen.active && frozen.kind == 2);
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert_eq!((s.enemy_bullets[0].x, s.enemy_bullets[0].y), (frozen.x, frozen.y));
}

#[test]
fn carrot_knockout_kills_secret_radish() {
    let mut s = fresh_state(42);
    s.enemy.phase = 2;
    s.enemy.anim_id = 0;
    s.enemy.hp = 4.0;
    s.veggies.radish.active = true;
    s.veggies.radish.dead = false;
    s.veggies.radish.hp = 200.0;
    s.bullets[0] = Bullet { active: true, x: s.enemy.x, y: s.enemy.y, vx: 0.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), 1.0 / 60.0);
    assert!(s.level_won);
    assert!(s.veggies.radish.dead);
    s.win_timer = WIN_KO_LEN; // saltar la tarjeta de KO (1.125s de pausa)
    for _ in 0..165 {
        game_update(&mut s, &empty_input(), 1.0 / 60.0);
    }
    assert!(!s.veggies.radish.active);
}

#[test]
fn carrot_rings_die_on_ground_and_play_attack_end() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    s.enemy_bullets[0] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: false,
        x: 0.0,
        y: GROUND_Y + 2.0,
        vx: 0.0,
        vy: -800.0,
        kind: 3,
        hp: 0.0,
        anim_time: 0.3,
        death_delay: 0.0,
    };
    game_update(&mut s, &empty_input(), dt);
    assert!(!s.enemy_bullets[0].active);

    s.enemy.phase = 2;
    s.enemy.anim_id = 1;
    s.veggies.carrot_beam_state = 4;
    s.veggies.carrot_beam_timer = 0.01;
    s.enemy_shot_count = 15;
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.enemy.anim_id, 6);
    // rings_cr vuelve al inicio sin esperar Attack_End: carrot_cr (mindmeld) + idleRange ya corren
    assert_eq!(s.veggies.carrot_beam_state, 0);
    assert_ne!(s.sfx_flags & SFX_CARROT_MIND, 0);
}

#[test]
fn mini_carrot_slerps_gradually_and_explodes_on_ground() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    s.enemy_bullets[0] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: false,
        x: 300.0,
        y: 100.0,
        vx: 0.0,
        vy: -250.0,
        kind: 2,
        hp: 4.0,
        anim_time: 0.0,
        death_delay: 0.0,
    };
    game_update(&mut s, &empty_input(), dt);
    assert!(s.enemy_bullets[0].vx < 0.0);
    assert!(s.enemy_bullets[0].vy < -230.0);

    s.enemy_bullets[0].y = GROUND_Y + 2.0;
    s.enemy_bullets[0].vx = 0.0;
    s.enemy_bullets[0].vy = -250.0;
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.enemy_bullets[0].kind, 4);
}

#[test]
fn carrot_bg_spawns_mini_carrots_and_spark_telegraphs_beam() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    s.hp = 99;
    s.enemy.phase = 2;
    s.enemy.anim_id = 4;
    s.enemy.anim_time = 1.95; // anim_level_veggies_carrot_in dura 1.9583s
    for _ in 0..10 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert!(s.veggies.bg_carrots.iter().any(|b| b.active));
    let mut saw_spark = false;
    let mut saw_mini = false;
    let mut saw_ring = false;
    for _ in 0..700 {
        game_update(&mut s, &empty_input(), dt);
        if s.veggies.carrot_spark_timer > 0.0 {
            saw_spark = true;
        }
        if s.enemy_bullets.iter().any(|b| b.active && b.kind == 2) {
            saw_mini = true;
        }
        if s.enemy_bullets.iter().any(|b| b.active && b.kind == 3) {
            saw_ring = true;
        }
    }
    assert!(saw_mini);
    assert!(saw_spark);
    assert!(saw_ring);
}

#[test]
fn carrot_intro_lasts_until_the_second_yank() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(3);
    s.enemy.phase = 1;
    s.enemy.anim_id = 7;
    s.enemy.anim_time = 3.70;
    for _ in 0..30 {
        game_update(&mut s, &empty_input(), dt);
        if s.enemy.phase == 2 {
            break;
        }
    }
    assert_eq!(s.enemy.phase, 2);
    assert_eq!(s.enemy.anim_id, 4);

    // Antes de OnInAnimComplete (0.9583s): sigue en intro sin hitbox ni zanahorias de fondo
    for _ in 0..50 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.enemy.anim_id, 4);
    assert!(!s.veggies.bg_carrots.iter().any(|b| b.active));

    // Tras OnInAnimComplete (0.9583s) pero antes de 1.9583s: sigue visualmente en anim_id=4,
    // pero ya arrancaron las zanahorias de fondo y la hitbox esta activa
    for _ in 0..30 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.enemy.anim_id, 4);
    assert!(s.veggies.bg_carrots.iter().any(|b| b.active));

    // Al terminar anim_level_veggies_carrot_in (1.9583s) pasa a Idle (anim_id=0)
    for _ in 0..50 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.enemy.anim_id, 0);
}

// ---- Simple/Experto, rings_cr/carrot_cr contra Steam y mini-zanahorias (VeggiesLevelCarrot*.cs) ----

const DT: f32 = 1.0 / 60.0;

fn carrot_state(difficulty: u8) -> GameState {
    let mut s = fresh_state(7);
    game_set_difficulty(&mut s, difficulty);
    // Papa -> (Cebolla) -> Zanahoria por la ruta real de enter_carrot_phase
    s.enemy.phase = if difficulty == DIFF_EASY { 0 } else { 1 };
    s.enemy.anim_id = 5;
    s.enemy.anim_time = if difficulty == DIFF_EASY { 4.55 } else { 3.42 };
    game_update(&mut s, &empty_input(), DT);
    assert_eq!((s.enemy.phase, s.enemy.anim_id), (2, 4));
    s
}

fn tick(s: &mut GameState) {
    s.invuln_timer = 10.0;
    game_update(s, &empty_input(), DT);
}

#[test]
fn carrot_easy_and_hard_use_official_values() {
    for (d, hp, rings, speed, gap, bg_delay, start_idle, minis) in [
        (DIFF_EASY, 450.0, 10, 700.0, 156, 90, 0, 3..=4),
        (DIFF_NORMAL, 475.0, 15, 800.0, 126, 72, 0, 4..=5),
        (DIFF_HARD, 475.0, 10, 850.0, 126, 48, 90, 5..=6),
    ] {
        let mut s = carrot_state(d);
        assert_eq!((s.enemy.hp, s.enemy.max_hp), (hp, hp));
        let (mut f, mut mind, mut bgs, mut rings_t) = (0i32, Vec::new(), Vec::new(), Vec::new());
        let mut ring_v = 0.0;
        let mut mini_vy = 0.0f32;
        while mind.len() < 2 && f < 1500 {
            let (bg_before, shots_before) = (s.veggies.carrot_bg_count, s.enemy_shot_count);
            tick(&mut s);
            f += 1;
            if s.sfx_flags & SFX_CARROT_MIND != 0 {
                mind.push(f);
            }
            if s.veggies.carrot_bg_count > bg_before && mind.len() == 1 {
                bgs.push(f);
            }
            if s.enemy_shot_count > shots_before {
                rings_t.push(f);
                let r = s.enemy_bullets.iter().find(|b| b.active && b.kind == 3).unwrap();
                ring_v = (r.vx * r.vx + r.vy * r.vy).sqrt();
            }
            if let Some(m) = s.enemy_bullets.iter().find(|b| b.active && b.kind == 2 && b.anim_time < 0.02) {
                assert!((-10..=10).contains(&m.scale_pct));
                assert_eq!(m.hp, 4.0); // homingHP
                mini_vy = (m.vx * m.vx + m.vy * m.vy).sqrt();
            }
        }
        assert_eq!(rings_t.len(), rings, "bulletCount * 5");
        assert!((ring_v - speed).abs() < 0.5, "bulletSpeed {ring_v}");
        // grupo -> grupo: 4 * 0.1 + 0.1 + bulletDelay (half delay + ringEffect + half delay) mas la
        // latencia de cada espera (Steam Regular: 125-126 frames en vez de 120)
        assert!((0..=6).contains(&(rings_t[5] - rings_t[0] - gap)), "{} vs {gap}", rings_t[5] - rings_t[0]);
        assert!(minis.contains(&(bgs.len() as i32)), "homingNumOfCarrots: {}", bgs.len());
        assert!((bgs[0] - mind[0] - start_idle).abs() <= 1, "startIdleTime");
        assert!((bgs[1] - bgs[0] - bg_delay).abs() <= 1, "homingDelay");
        let homing_speed = crate::levels::veggies::carrot::props(d).homing_speed;
        assert!((mini_vy - homing_speed).abs() < 0.5, "homingSpeed {mini_vy}");
    }
}

#[test]
fn carrot_attack_waits_idle_loop_end_and_attack_end_restarts_cycle_at_once() {
    let mut s = carrot_state(DIFF_NORMAL);
    let (mut f, mut idle_start, mut attack_start, mut last_ring) = (0i32, -1, -1, -1);
    let mut first_ring = -1;
    let mut mind_after_attack = -1;
    while mind_after_attack < 0 && f < 1500 {
        let (anim_before, shots_before) = (s.enemy.anim_id, s.enemy_shot_count);
        tick(&mut s);
        f += 1;
        if anim_before == 4 && s.enemy.anim_id == 0 {
            idle_start = f;
        }
        if anim_before == 0 && s.enemy.anim_id == 3 {
            attack_start = f;
        }
        if s.enemy_shot_count > shots_before {
            first_ring = if first_ring < 0 { f } else { first_ring };
            last_ring = f;
        }
        if last_ring > 0 && s.sfx_flags & SFX_CARROT_MIND != 0 {
            mind_after_attack = f;
        }
    }
    // AnyState -> Attack_Start (HasExitTime=1): al final de una vuelta de Idle (22 frames @24fps)
    let into_idle = (attack_start - idle_start) as f32 / 55.0;
    assert!((into_idle - into_idle.round()).abs() * 55.0 <= 1.0, "{}", attack_start - idle_start);
    // Attack_Start (0.4167) + 2 x bulletDelay * 0.5 hasta el primer anillo (Steam: ~117 frames)
    assert!((115..=118).contains(&(first_ring - attack_start)), "{}", first_ring - attack_start);
    // Steam: ultimo beam -> mindmeld_start 6-7 frames (AttackEnd y carrot_cr en paralelo)
    assert!((6..=7).contains(&(mind_after_attack - last_ring)), "{}", mind_after_attack - last_ring);
    assert_eq!(s.enemy.anim_id, 6);
    for _ in 0..23 {
        tick(&mut s);
    }
    assert_eq!(s.enemy.anim_id, 0); // Attack_End -> Idle a los 0.375s
}
