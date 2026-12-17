// Jugador: dano, super, EX, VFX y enfriamiento del dash
// Extraido de tests/player.rs (sin cambios).
use super::*;

#[test]
fn damage_triggers_camera_shake_and_spawns_vfx() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    // 1. Daño al jugador -> Camera Shake (20, 0.6s)
    s.enemy_bullets[0] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: false,
        x: s.x,
        y: s.y + 40.0,
        vx: 0.0,
        vy: 0.0,
        kind: 0,
        hp: 0.0,
        anim_time: 0.0,
        death_delay: 0.0,
    };
    game_update(&mut s, &empty_input(), dt);
    assert!(s.shake_duration > 0.59);
    assert!(s.shake_x != 0.0 || s.shake_y != 0.0);

    // 2. Potato spit -> VFX_POTATO_SPIT en (180, -184)
    let mut sp = fresh_state(42);
    sp.enemy.anim_id = 1;
    sp.enemy.anim_time = 0.37;
    sp.enemy.shot_fired = false;
    game_update(&mut sp, &empty_input(), dt);
    assert!(sp.vfx.iter().any(|v| v.active && v.kind == VFX_POTATO_SPIT && v.x == 180.0));

    // 3. Parry -> VFX_PARRY
    let mut pr = fresh_state(42);
    pr.grounded = false;
    pr.y = -180.0;
    pr.enemy_bullets[0] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: true,
        x: pr.x,
        y: pr.y + 60.0,
        vx: 0.0,
        vy: 0.0,
        kind: 0,
        hp: 0.0,
        anim_time: 0.0,
        death_delay: 0.0,
    };
    let mut jp = empty_input();
    jp.jump_pressed = true;
    game_update(&mut pr, &jp, dt);
    assert!(pr.vfx.iter().any(|v| v.active && v.kind == VFX_PARRY));
}

#[test]
fn parry_and_damage_charge_super_meter_up_to_fifty() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    s.enemy.anim_id = 0;
    s.bullets[0] = Bullet { active: true, x: s.enemy.x, y: s.enemy.y, vx: 0.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), dt);
    assert!((s.super_meter - 0.25).abs() < 1e-4);

    // Parry suma +10 (PlayerStatsManager.OnParry) con tope 50
    s.super_meter = 45.0;
    s.grounded = false;
    s.y = -180.0;
    s.enemy_bullets[0] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: true,
        x: s.x,
        y: s.y + 60.0,
        vx: 0.0,
        vy: 0.0,
        kind: 0,
        hp: 0.0,
        anim_time: 0.0,
        death_delay: 0.0,
    };
    let mut jp = empty_input();
    jp.jump_pressed = true;
    game_update(&mut s, &jp, dt);
    assert_eq!(s.super_meter, SUPER_METER_MAX);
    assert!((s.sfx_flags & SFX_PARRY_FULL) != 0);
}

#[test]
fn peashot_ex_costs_card_fires_at_250ms_and_deals_capped_multi_hit() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    s.enemy.anim_id = 0;
    s.enemy.hp = 100.0;
    s.enemy_fire_timer = 10.0;
    s.super_meter = 15.0;

    let mut ex_in = empty_input();
    ex_in.ex_pressed = true;
    game_update(&mut s, &ex_in, dt);
    // El WeaponManager cobra en el cuadro de la pulsacion; el motor empieza el EX en el siguiente
    // (Steam 122534: ex=1 en 1031, la barra ya bajo en la fila 1032 y el jugador aun camino en 1031).
    assert!((s.super_meter - 5.0).abs() < 1e-4);
    assert_eq!(s.ex_timer, 0.0);
    game_update(&mut s, &empty_input(), dt);
    assert!(s.ex_timer > 0.0);
    assert!(!s.ex_fired);

    // Avanzar hasta después de 0.25s (_WeaponFireEx) y dejar que el EX atraviese a la Papa
    for _ in 0..65 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert!(s.ex_fired);
    // 3 golpes de 8.334 = 25.002 dmg (> maxDamage 25.0)
    assert!((s.enemy.hp - (100.0 - 3.0 * EX_DAMAGE)).abs() < 0.01);
    assert!(s.vfx.iter().any(|v| v.kind == VFX_EX_HIT));
}

#[test]
fn ducking_ex_fires_horizontally_and_parry_vfx_animates_during_hitstop() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    s.super_meter = 20.0;
    let mut duck_ex = empty_input();
    duck_ex.move_y = -1;
    duck_ex.ex_pressed = true;
    game_update(&mut s, &duck_ex, dt);
    game_update(&mut s, &duck_ex, dt);
    assert!(s.ex_timer > 0.0);
    assert_eq!(s.ex_aim_y, 0);
    assert_eq!(s.ex_aim_x, s.facing);
    // Steam 002757 (EX agachado en 515): Ducking y su caja siguen durante el EX y no hay retroceso.
    assert!(s.ducking);
    let x0 = s.x;
    for _ in 0..30 {
        game_update(&mut s, &duck_ex, dt);
    }
    assert!(s.ex_fired && s.ducking);
    assert_eq!(s.x, x0);

    // Parry VFX avanza su anim_time incluso mientras hitstop_timer > 0
    let mut pr = fresh_state(42);
    pr.grounded = false;
    pr.y = -180.0;
    pr.enemy_bullets[0] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: true,
        x: pr.x,
        y: pr.y + 60.0,
        vx: 0.0,
        vy: 0.0,
        kind: 0,
        hp: 0.0,
        anim_time: 0.0,
        death_delay: 0.0,
    };
    let mut jp = empty_input();
    jp.jump_pressed = true;
    game_update(&mut pr, &jp, dt);
    assert!(pr.hitstop_timer > 0.15);
    game_update(&mut pr, &empty_input(), dt);
    let parry_vfx = pr.vfx.iter().find(|v| v.active && v.kind == VFX_PARRY).unwrap();
    assert!(parry_vfx.anim_time > 0.0);
}

#[test]
fn landing_dash_shoot_emit_vfx_and_camera_lerps_and_pauses_in_hitstop() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    s.grounded = false;
    s.y = GROUND_Y + 2.0;
    s.y_norm = 0.5;
    game_update(&mut s, &empty_input(), dt);
    assert!(s.grounded);
    assert_ne!(s.sfx_flags & SFX_LAND, 0);
    assert!(s.vfx.iter().any(|v| v.active && v.kind == VFX_GROUND_DUST));

    // Dash y disparo emiten polvo de dash, muzzle y chispa de impacto
    let mut act = empty_input();
    act.dash_pressed = true;
    game_update(&mut s, &act, dt);
    assert!(s.vfx.iter().any(|v| v.active && v.kind == VFX_DASH_DUST));

    let mut sh = empty_input();
    sh.shoot_held = true;
    s.dash_timer = 0.0;
    game_update(&mut s, &sh, dt);
    game_update(&mut s, &sh, dt);
    assert!(s.vfx.iter().any(|v| v.active && v.kind == VFX_PEASHOT_MUZZLE));

    // Cámara hace Lerp hacia target y se congela durante hitstop
    let cam_before = s.cam_x;
    s.x = 500.0;
    game_update(&mut s, &empty_input(), dt);
    assert!(s.cam_x > cam_before && s.cam_x < 30.0);

    let cam_frozen = s.cam_x;
    s.hitstop_timer = 0.1;
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.cam_x, cam_frozen);
}

#[test]
fn dash_cooldown_does_not_buffer_and_landing_resets_dash_cooldown() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(7);
    let mut inp = empty_input();
    inp.dash_pressed = true;
    game_update(&mut s, &inp, dt);
    assert!(s.dash_timer > 0.0);

    // Esperar a que termine el dash y entre en cooldown
    for _ in 0..30 {
        game_update(&mut s, &empty_input(), dt);
        if s.dash_timer <= 0.0 && s.dash_cooldown > 0.0 {
            break;
        }
    }
    assert!(s.dash_timer <= 0.0 && s.dash_cooldown > 0.0);

    // Pulsar dash durante cooldown no se guarda en buffer
    game_update(&mut s, &inp, dt);
    assert!(s.dash_timer <= 0.0);
    for _ in 0..10 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert!(s.dash_timer <= 0.0);

    // En el aire con dash_cooldown > 0, aterrizar resetea dash_cooldown a 0 ("saltito")
    s.grounded = false;
    s.y = GROUND_Y + 1.0;
    s.y_norm = 0.5;
    s.dash_cooldown = 0.10;
    game_update(&mut s, &empty_input(), dt);
    assert!(s.grounded);
    assert_eq!(s.dash_cooldown, 0.0);
    game_update(&mut s, &inp, dt);
    assert!(s.dash_timer > 0.0);
}

#[test]
fn chaining_ex_on_end_frame_keeps_recoil_during_windup() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(9);
    s.super_meter = 30.0;
    let mut ex_in = empty_input();
    ex_in.ex_pressed = true;
    game_update(&mut s, &ex_in, dt);
    game_update(&mut s, &empty_input(), dt);
    assert!(s.ex_timer > 0.0);

    // Esperar hasta el cuadro exacto en que termina el primer EX (ex_timer pasa a < 0)
    for _ in 0..40 {
        if s.ex_timer <= dt {
            game_update(&mut s, &ex_in, dt);
            break;
        }
        game_update(&mut s, &empty_input(), dt);
    }
    assert!(s.ex_timer < 0.0);
    let x_before = s.x;
    game_update(&mut s, &empty_input(), dt);
    assert!(s.ex_timer > 0.0 && !s.ex_fired && s.ex_recoil != 0);
    assert!((s.x - (x_before - EX_KNOCKBACK * dt)).abs() < 1e-4);
}

#[test]
fn hit_after_ex_fired_clears_hit_jump_velocity() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(9);
    s.super_meter = 10.0;
    let mut ex_in = empty_input();
    ex_in.ex_pressed = true;
    game_update(&mut s, &ex_in, dt);
    for _ in 0..30 {
        if s.ex_fired {
            break;
        }
        game_update(&mut s, &empty_input(), dt);
    }
    assert!(s.ex_timer > 0.0 && s.ex_fired);

    crate::combat::apply_player_hit(&mut s, -1);
    assert_eq!(s.y_norm, 0.0);
    assert_eq!(s.ex_timer, 0.0);
    assert!(!s.ex_fired);
    assert!(!s.grounded);
}

#[test]
fn hit_prevents_air_dash_until_landing() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(9);
    s.grounded = false;
    s.y = -150.0;
    s.air_dash_used = false;

    crate::combat::apply_player_hit(&mut s, -1);
    s.hit_stun_timer = HIT_STUN_TIME;
    assert!(s.air_dash_used);

    for _ in 0..30 {
        if s.hit_stun_timer <= 0.0 {
            break;
        }
        game_update(&mut s, &empty_input(), dt);
    }
    assert!(!s.grounded);
    let mut dash_in = empty_input();
    dash_in.dash_pressed = true;
    dash_in.dash_held = true;
    game_update(&mut s, &dash_in, dt);
    assert_eq!(s.dash_timer, 0.0);
}
