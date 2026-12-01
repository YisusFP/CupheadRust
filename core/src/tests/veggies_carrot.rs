// The Root Pack: pruebas de la zanahoria
// Extraido de tests/veggies.rs (sin cambios).
use super::*;

#[test]
fn carrot_knockout_clears_rings_and_explodes_carrots() {
    let mut s = fresh_state(42);
    s.enemy.phase = 2;
    s.enemy.anim_id = 0;
    s.enemy.hp = 4.0;
    s.bullets[0] = Bullet { active: true, x: s.enemy.x, y: s.enemy.y, vx: 0.0, vy: 0.0 };
    s.enemy_bullets[0] = EnemyBullet {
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
    assert!(s.enemy_bullets[0].death_delay > 0.0);
    assert!(!s.enemy_bullets[1].active);
    assert_eq!(s.hp, 3);
    s.win_timer = WIN_KO_LEN; // saltar la tarjeta de KO (1.125s de pausa)
    for _ in 0..35 {
        game_update(&mut s, &inp, 1.0 / 60.0);
    }
    assert!(s.enemy_bullets[0].kind == 4 || !s.enemy_bullets[0].active);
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
    assert_eq!(s.veggies.carrot_beam_state, 5);
}

#[test]
fn mini_carrot_slerps_gradually_and_explodes_on_ground() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    s.enemy_bullets[0] = EnemyBullet {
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
