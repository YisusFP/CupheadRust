// The Root Pack: pruebas de la cebolla
// Extraido de tests/veggies.rs (sin cambios).
use super::*;

#[test]
fn onion_passive_first_shot_no_damage_and_secret_radish() {
    let dt = 1.0 / 60.0;
    let mut s1 = fresh_state(42);
    s1.enemy.phase = 1;
    s1.enemy.x = 0.0;
    s1.enemy.y = -115.0;
    s1.enemy.half_w = 220.0;
    s1.enemy.half_h = 220.0;
    s1.enemy.hp = 400.0;
    s1.enemy.max_hp = 400.0;
    s1.enemy.anim_id = 0;
    s1.veggies.onion_passive = true;
    s1.bullets[0] = Bullet { active: true, x: 0.0, y: -115.0, vx: 0.0, vy: 0.0 };
    game_update(&mut s1, &empty_input(), dt);
    assert_eq!(s1.enemy.hp, 400.0);
    assert_eq!(s1.enemy.anim_id, 6);
    assert!(!s1.veggies.onion_passive);

    let mut s2 = fresh_state(42);
    s2.enemy.phase = 1;
    s2.enemy.anim_id = 0;
    s2.veggies.onion_passive = true;
    for _ in 0..370 {
        game_update(&mut s2, &empty_input(), dt);
    }
    assert_eq!(s2.enemy.anim_id, 7);
    for _ in 0..240 {
        game_update(&mut s2, &empty_input(), dt);
    }
    assert!(s2.veggies.radish.active);
    assert_eq!(s2.veggies.radish.hp, 230.0);
    assert_eq!(s2.enemy.phase, 2);
}

#[test]
fn onion_tears_spawn_both_sides_and_fall_ease_in_quad() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(7);
    s.enemy.phase = 1;
    s.enemy.anim_id = 6;
    s.enemy.anim_time = 1.24;
    for _ in 0..75 {
        game_update(&mut s, &empty_input(), dt);
    }
    let has_left = s.enemy_bullets.iter().any(|b| b.active && b.kind == 1 && b.x < 0.0);
    let has_right = s.enemy_bullets.iter().any(|b| b.active && b.kind == 1 && b.x > 0.0);
    assert!(has_left && has_right);

    let mut s2 = fresh_state(7);
    s2.enemy_bullets[0] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: false,
        x: 350.0,
        y: 420.0,
        vx: 0.0,
        vy: 0.0,
        kind: 1,
        hp: 0.0,
        anim_time: 0.0,
        death_delay: 0.0,
    };
    for _ in 0..12 {
        game_update(&mut s2, &empty_input(), dt);
    }
    let drop_early = 420.0 - s2.enemy_bullets[0].y;
    for _ in 0..48 {
        game_update(&mut s2, &empty_input(), dt);
    }
    let drop_late = s2.enemy_bullets[0].y - GROUND_Y;
    assert!(drop_late > drop_early * 3.0);
}

#[test]
fn onion_in_idle_delays_sad_start_until_clip_ends() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(11);
    s.enemy.phase = 1;
    s.enemy.x = 0.0;
    s.enemy.y = -115.0;
    s.enemy.half_w = 220.0;
    s.enemy.half_h = 220.0;
    s.enemy.hp = 400.0;
    s.enemy.max_hp = 400.0;
    s.enemy.anim_id = 3; // In_Idle (1.5833s)
    s.veggies.onion_passive = true;
    s.hp = 3;

    // Primer golpe durante In_Idle: no resta HP, no corta el clip, queda pendiente
    s.bullets[0] = Bullet { active: true, x: 0.0, y: -115.0, vx: 0.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.enemy.hp, 400.0);
    assert_eq!(s.enemy.anim_id, 3);
    assert!(s.veggies.onion_sad_pending);
    assert!(!s.veggies.onion_passive);

    // ~1.5s despues sigue en In_Idle y no ha llorado
    for _ in 0..90 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.enemy.anim_id, 3);
    assert!(!s.enemy_bullets.iter().any(|b| b.active));

    // Al terminar In_Idle recien pasa a SadStart
    for _ in 0..15 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.enemy.anim_id, 6);
    assert!(!s.veggies.onion_sad_pending);

    // SadStart (StartCrying a los 1.25s) y aun sin lagrimas por tearAnticipate
    for _ in 0..80 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.enemy.anim_id, 1);
    assert!(!s.enemy_bullets.iter().any(|b| b.active));

    for _ in 0..60 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert!(s.enemy_bullets.iter().any(|b| b.active && b.kind == 1));
}

#[test]
fn onion_tear_ground_emits_drop_sfx_and_tear_die_vfx() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(11);
    s.enemy.phase = 1;
    s.enemy.anim_id = 1;
    s.enemy_bullets[0] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: false,
        hp: 0.0,
        x: -200.0,
        y: 0.0,
        vx: 0.0,
        vy: 0.0,
        anim_time: 1.095,
        death_delay: 0.0,
        kind: 1,
    };
    s.enemy_bullets[1] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: true,
        hp: 0.0,
        x: 100.0,
        y: 0.0,
        vx: 0.0,
        vy: 0.0,
        anim_time: 1.095,
        death_delay: 0.0,
        kind: 1,
    };
    game_update(&mut s, &empty_input(), dt);
    assert!(!s.enemy_bullets[0].active);
    assert!(!s.enemy_bullets[1].active);
    assert_ne!(s.sfx_flags & SFX_ONION_DROP, 0);
    assert!(s.vfx.iter().any(|v| v.active && v.kind == VFX_ONION_TEAR_DIE));
    assert!(s.vfx.iter().any(|v| v.active && v.kind == VFX_ONION_PINK_DIE));
}

#[test]
fn onion_pink_tear_gap_is_four_or_five() {
    let mut s = fresh_state(123);
    s.enemy.phase = 1;
    s.enemy.hp = 400.0;
    s.enemy.anim_id = 1;
    s.veggies.onion_passive = false;
    s.veggies.onion_left_pink = 1;
    s.veggies.onion_right_pink = 1;
    s.enemy_fire_timer = 0.01;
    s.veggies.onion_right_timer = 0.01;

    let mut saw_4 = false;
    let mut saw_5 = false;
    let dt = 1.0 / 60.0;
    for _ in 0..2000 {
        let prev_left = s.veggies.onion_left_pink;
        let prev_right = s.veggies.onion_right_pink;
        game_update(&mut s, &empty_input(), dt);
        // Al dispararse una lagrima rosa (countdown llega a 0), se reinicia a 4 o 5 (nunca 6)
        if prev_left == 1 && s.veggies.onion_left_pink > 1 {
            let g = s.veggies.onion_left_pink;
            assert!(g == 4 || g == 5, "gap izquierdo fuera de rango: {}", g);
            saw_4 |= g == 4;
            saw_5 |= g == 5;
        }
        if prev_right == 1 && s.veggies.onion_right_pink > 1 {
            let g = s.veggies.onion_right_pink;
            assert!(g == 4 || g == 5, "gap derecho fuera de rango: {}", g);
            saw_4 |= g == 4;
            saw_5 |= g == 5;
        }
        for b in &mut s.enemy_bullets {
            b.active = false;
        }
    }
    assert!(saw_4 && saw_5);
}

#[test]
fn onion_underground_and_bashful_disable_collider_and_radish_move_width() {
    let dt = 1.0 / 60.0;
    // Cebolla bajo tierra (anim_id=4, t < 0.9167s): sin dano de contacto ni impacto de bala
    let mut s = fresh_state(42);
    s.enemy.phase = 1;
    s.enemy.x = 0.0;
    s.enemy.y = -115.0;
    s.enemy.half_w = 220.0;
    s.enemy.half_h = 220.0;
    s.enemy.anim_id = 4;
    s.enemy.anim_time = 0.2;
    s.x = 0.0;
    s.bullets[0] = Bullet { active: true, x: 0.0, y: -115.0, vx: 100.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.hp, 3);
    assert!(s.bullets[0].active);

    // Cebolla en Bashful Exit (anim_id=7): collider desactivado, SFX en 0.375s, progreso = 760/1235
    s.enemy.anim_id = 7;
    s.enemy.anim_time = 0.36;
    s.bullets[0] = Bullet { active: true, x: 0.0, y: -115.0, vx: 100.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.hp, 3);
    assert!(s.bullets[0].active);
    assert_ne!(s.sfx_flags & SFX_ONION_BASHFUL, 0);

    // Rábano rodando (anim_id=1): semiancho 53.05 (106.1 / 2)
    s.veggies.radish.active = true;
    s.veggies.radish.anim_id = 1;
    let (_, _, rhw, _) = radish_hurtbox(&s.veggies.radish);
    assert!((rhw - 53.05).abs() < 0.01);
}

#[test]
fn onion_comma_delay_carrot_alternating_homing_ring_gap_and_radish_tilt() {
    let dt = 1.0 / 60.0;
    // 1. Cebolla: tras disparar lagrima, delay = tearDelay (0.3..0.7) + tearCommaDelay (0.2) = 0.5..0.9
    let mut s = fresh_state(77);
    s.enemy.phase = 1;
    s.enemy.anim_id = 1;
    s.enemy_fire_timer = 0.005;
    s.veggies.onion_right_timer = 5.0;
    game_update(&mut s, &empty_input(), dt);
    assert!(s.enemy_fire_timer >= 0.499 && s.enemy_fire_timer <= 0.901);

    // Dos gotas cayendo en el mismo tick cuentan onion_drops == 2
    s.enemy_bullets[0] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: false,
        x: -300.0,
        y: GROUND_Y + 5.0,
        vx: 0.0,
        vy: 0.0,
        kind: 1,
        hp: 0.0,
        anim_time: 1.095,
        death_delay: 0.0,
    };
    s.enemy_bullets[1] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: false,
        x: 300.0,
        y: GROUND_Y + 5.0,
        vx: 0.0,
        vy: 0.0,
        kind: 1,
        hp: 0.0,
        anim_time: 1.095,
        death_delay: 0.0,
    };
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.veggies.onion_drops, 2);

    // 2. Zanahoria: homing alterna izq -> der aunque ambas bg_carrots hayan salido del mismo lado
    let mut c = fresh_state(77);
    c.enemy.phase = 2;
    c.enemy.anim_id = 0;
    c.veggies.carrot_beam_timer = 10.0;
    c.veggies.carrot_bg_count = 4;
    c.veggies.carrot_bg_target = 4;
    c.veggies.bg_carrots[0] = BgCarrot { active: true, x: 200.0, y: 718.0 };
    c.veggies.bg_carrots[1] = BgCarrot { active: true, x: 250.0, y: 718.0 };
    game_update(&mut c, &empty_input(), dt);
    let xs: Vec<f32> = c.enemy_bullets.iter().filter(|b| b.active && b.kind == 2).map(|b| b.x).collect();
    assert_eq!(xs.len(), 2);
    assert!(xs[0] < 0.0 && xs[1] > 0.0);

    // Pausa tras el 5.º anillo = 0.10 + 0.75 = 0.85s
    c.veggies.carrot_beam_state = 4;
    c.veggies.carrot_beam_timer = 0.005;
    c.enemy_shot_count = 4;
    game_update(&mut c, &empty_input(), dt);
    assert_eq!(c.enemy_shot_count, 5);
    assert!((0.85..0.86).contains(&c.veggies.carrot_beam_timer)); // medio cuadro de mas tras los impares (ring_gap)

    // 3. Rabano inclina rot hacia +pi/60 cuando el jugador esta a su derecha
    let mut r = fresh_state(77);
    r.x = 200.0;
    r.veggies.radish.active = true;
    r.veggies.radish.anim_id = 1;
    r.veggies.radish.x = 0.0;
    r.veggies.radish.timer = 0.0;
    for _ in 0..10 {
        game_update(&mut r, &empty_input(), dt);
    }
    assert!(r.veggies.radish.rot > 0.05);
}
