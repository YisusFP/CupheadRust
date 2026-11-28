// Jugador: salto, dash, parry, super (EX), camara y VFX.
use super::*;

#[test]
fn dash_cancels_parry_and_shoot() {
    let mut s = fresh_state(42);
    s.grounded = false;
    s.y = GROUND_Y + 50.0;
    s.parry_timer = 0.15;
    s.is_shooting = true;
    let mut inp = empty_input();
    inp.dash_pressed = true;
    inp.shoot_held = true;
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert_eq!(s.parry_timer, 0.0);
    assert!(!s.is_shooting);
    assert!(!s.ducking);
}

#[test]
fn dead_player_cannot_parry_or_shoot() {
    let mut s = fresh_state(42);
    s.hp = 0;
    s.grounded = false;
    s.y = GROUND_Y + 60.0;
    s.parry_timer = 0.2;
    s.enemy_bullets[0].active = true;
    s.enemy_bullets[0].parryable = true;
    s.enemy_bullets[0].x = s.x;
    s.enemy_bullets[0].y = s.y + 60.0;
    let mut inp = empty_input();
    inp.shoot_held = true;
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert_eq!(s.parry_timer, 0.0);
    assert!(!s.is_shooting);
    assert_eq!(s.sfx_flags & SFX_PARRY, 0);
}

#[test]
fn parry_triggers_hitstop_freeze_and_buffers_input() {
    let mut s = fresh_state(42);
    s.grounded = false;
    s.y = GROUND_Y + 120.0;
    s.parry_ready = true;
    s.enemy_bullets[0] = EnemyBullet {
        active: true,
        parryable: true,
        x: s.x + 110.0,
        y: s.y + 57.0,
        vx: 0.0,
        vy: 0.0,
        kind: 0,
        hp: 0.0,
        anim_time: 0.0,
        death_delay: 0.0,
    };
    let dt = 1.0 / 60.0;
    let mut inp = empty_input();
    inp.jump_pressed = true;
    game_update(&mut s, &inp, dt);

    assert_eq!(s.hitstop_timer, HITSTOP_TIME);
    assert_ne!(s.sfx_flags & SFX_PARRY, 0);
    assert!(!s.enemy_bullets[0].active);

    let frozen_world = s.world_time;
    let frozen_y = s.y;
    for _ in 0..5 {
        game_update(&mut s, &empty_input(), dt);
        assert_eq!(s.world_time, frozen_world);
        assert_eq!(s.y, frozen_y);
    }
    let mut dash_inp = empty_input();
    dash_inp.dash_pressed = true;
    game_update(&mut s, &dash_inp, dt);

    assert_eq!(s.world_time, frozen_world);
    assert_eq!(s.y, frozen_y);
    assert!(s.hitstop_timer < INPUT_BUFFER_TIME);
    assert_eq!(s.buffered_input, 2);
    assert_eq!(s.buffer_timer, 0.0);

    while s.hitstop_timer > 0.0 {
        game_update(&mut s, &empty_input(), dt);
    }
    game_update(&mut s, &empty_input(), dt);
    assert!(s.dash_timer > 0.0);
    assert_eq!(s.buffered_input, 0);
}

#[test]
fn parry_grants_hitstop_immunity_against_overlapping_bullet() {
    let mut s = fresh_state(42);
    s.grounded = false;
    s.y = GROUND_Y + 120.0;
    s.parry_ready = true;
    // Bala normal en índice 0 solapando al jugador y bala rosa en índice 1: parry debe ganar primero
    s.enemy_bullets[0] = EnemyBullet {
        active: true,
        parryable: false,
        x: s.x,
        y: s.y + 57.0,
        vx: 0.0,
        vy: 0.0,
        kind: 0,
        hp: 0.0,
        anim_time: 0.0,
        death_delay: 0.0,
    };
    s.enemy_bullets[1] = EnemyBullet {
        active: true,
        parryable: true,
        x: s.x + 80.0,
        y: s.y + 57.0,
        vx: 0.0,
        vy: 0.0,
        kind: 0,
        hp: 0.0,
        anim_time: 0.0,
        death_delay: 0.0,
    };
    let mut inp = empty_input();
    inp.jump_pressed = true;
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert_eq!(s.hp, 3);
    assert_eq!(s.hitstop_timer, HITSTOP_TIME);
    assert!(!s.enemy_bullets[1].active);
}

#[test]
fn jump_hold_lasts_exact_nine_frames_and_buffers_before_landing() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    let mut hold = empty_input();
    hold.jump_pressed = true;
    hold.jump_held = true;
    let mut hold_frames = 0;
    let mut impulse_frames = 0;
    for _ in 0..15 {
        game_update(&mut s, &hold, dt);
        hold.jump_pressed = false;
        if s.jump_holding {
            hold_frames += 1;
        }
        if (s.y_norm - (JUMP_POWER + GRAVITY_RATE * dt)).abs() < 1e-4 {
            impulse_frames += 1;
        }
    }
    assert_eq!(hold_frames, 9);
    assert_eq!(impulse_frames, 10);

    // Con parry gastado, pulsar salto justo antes de aterrizar activa buffer de suelo
    let mut s2 = fresh_state(42);
    s2.grounded = false;
    s2.parry_ready = false;
    s2.y = GROUND_Y + 2.0;
    s2.y_norm = 0.5;
    let mut pre_land = empty_input();
    pre_land.jump_pressed = true;
    game_update(&mut s2, &pre_land, dt);
    assert!(s2.grounded);
    assert_eq!(s2.buffered_input, 1);

    game_update(&mut s2, &empty_input(), dt);
    assert!(!s2.grounded);
    assert_ne!(s2.sfx_flags & SFX_JUMP, 0);
}

#[test]
fn air_and_dash_shrink_player_hurtbox() {
    assert_eq!(player_hurtbox(-300.0, true, false, false), (-238.0, 25.0, 52.5));
    assert_eq!(player_hurtbox(-300.0, false, false, false), (-243.0, 25.0, 25.0));
    assert_eq!(player_hurtbox(-300.0, true, true, false), (-275.0, 25.0, 17.5));
    assert_eq!(player_hurtbox(-200.0, false, false, true), (-175.0, 25.0, 17.5));
}

#[test]
fn dash_has_one_frame_startup_and_cancels_ducking() {
    let mut s = fresh_state(42);
    let dt = 1.0 / 60.0;
    let mut duck_inp = empty_input();
    duck_inp.move_y = -1;
    game_update(&mut s, &duck_inp, dt);
    assert!(s.ducking);

    let x0 = s.x;
    let mut dash_inp = duck_inp;
    dash_inp.dash_pressed = true;
    game_update(&mut s, &dash_inp, dt);
    assert!(!s.ducking);
    assert!(s.dash_timer > 0.0);
    assert_eq!(s.x, x0);

    game_update(&mut s, &empty_input(), dt);
    assert!(s.x > x0);
}

#[test]
fn jump_applies_gravity_while_holding_and_buffers_across_dash() {
    let mut s = fresh_state(42);
    let dt = 1.0 / 60.0;
    let mut jump_inp = empty_input();
    jump_inp.jump_pressed = true;
    jump_inp.jump_held = true;
    game_update(&mut s, &jump_inp, dt);
    assert!(s.jump_holding);
    assert!(s.y_norm > JUMP_POWER);

    let mut s2 = fresh_state(42);
    let mut dash_inp = empty_input();
    dash_inp.dash_pressed = true;
    game_update(&mut s2, &dash_inp, dt);
    while s2.dash_timer > dt {
        game_update(&mut s2, &empty_input(), dt);
    }
    let mut buf_jump = empty_input();
    buf_jump.jump_pressed = true;
    game_update(&mut s2, &buf_jump, dt);
    assert!(s2.dash_timer <= 0.0);
    assert_eq!(s2.buffered_input, 1);

    game_update(&mut s2, &empty_input(), dt);
    assert!(!s2.grounded);
    assert_ne!(s2.sfx_flags & SFX_JUMP, 0);
}

#[test]
fn damage_triggers_camera_shake_and_spawns_vfx() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    // 1. Daño al jugador -> Camera Shake (20, 0.6s)
    s.enemy_bullets[0] = EnemyBullet {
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
    s.bullets[0] = Bullet {
        active: true,
        x: s.enemy.x,
        y: s.enemy.y,
        vx: 0.0,
        vy: 0.0,
    };
    game_update(&mut s, &empty_input(), dt);
    assert!((s.super_meter - 0.25).abs() < 1e-4);

    // Parry suma +10 (PlayerStatsManager.OnParry) con tope 50
    s.super_meter = 45.0;
    s.grounded = false;
    s.y = -180.0;
    s.enemy_bullets[0] = EnemyBullet {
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
    assert!((s.super_meter - 5.0).abs() < 1e-4);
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
    assert_eq!(s.ex_aim_y, 0);
    assert_eq!(s.ex_aim_x, s.facing);

    // Parry VFX avanza su anim_time incluso mientras hitstop_timer > 0
    let mut pr = fresh_state(42);
    pr.grounded = false;
    pr.y = -180.0;
    pr.enemy_bullets[0] = EnemyBullet {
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
