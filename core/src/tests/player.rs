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
        scale_pct: 0,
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
        scale_pct: 0,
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
        scale_pct: 0,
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
fn jump_hold_lasts_exact_nine_frames_and_air_presses_are_not_buffered() {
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

    // Con el parry gastado, pulsar salto justo antes de aterrizar no hace nada: LevelPlayerMotor.HandleInput solo guarda
    // pulsaciones durante el dash o sin control (Steam mausoleum 221426: pulsa en f2563, aterriza en f2569 y no salta).
    let mut s2 = fresh_state(42);
    s2.grounded = false;
    s2.parry_ready = false;
    s2.y = GROUND_Y + 2.0;
    s2.y_norm = 0.5;
    let mut pre_land = empty_input();
    pre_land.jump_pressed = true;
    game_update(&mut s2, &pre_land, dt);
    assert!(s2.grounded);
    assert_eq!(s2.buffered_input, 0);

    game_update(&mut s2, &empty_input(), dt);
    assert!(s2.grounded);
    assert_eq!(s2.sfx_flags & SFX_JUMP, 0);
}

#[test]
fn dash_keeps_its_direction_when_player_looks_back() {
    let mut s = fresh_state(42);
    let dt = 1.0 / 60.0;
    let mut input = empty_input();
    input.move_x = 1;
    input.dash_pressed = true;
    game_update(&mut s, &input, dt);

    // Steam 002757, frame 135: mira a la izquierda mientras el dash avanza a la derecha.
    let x = s.x;
    input.move_x = -1;
    input.dash_pressed = false;
    game_update(&mut s, &input, dt);

    assert_eq!(s.facing, -1);
    assert_eq!(s.dash_dir, 1);
    assert!(s.x > x);
}

#[test]
fn air_and_dash_shrink_player_hurtbox() {
    assert_eq!(player_hurtbox(-300.0, true, false, false), (-238.0, 25.0, 52.5));
    assert_eq!(player_hurtbox(-300.0, false, false, false), (-243.0, 25.0, 25.0));
    assert_eq!(player_hurtbox(-300.0, true, true, false), (-275.0, 25.0, 17.5));
    assert_eq!(player_hurtbox(-200.0, false, false, true), (-175.0, 25.0, 17.5));
}

#[test]
fn combat_box_lags_motor_one_tick_like_collider_manager() {
    // LevelPlayerColliderManager (executionOrder -80) elige la caja con el estado del motor anterior a
    // LevelPlayerMotor (-20). trace_slime_20261130_002618: dash en f299 con caja de pie, caja de dash
    // en f300..f317 y caja de pie otra vez en f318, siempre sobre la `y` ya movida.
    let mut s = fresh_state(42);
    let dt = 1.0 / 60.0;
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(player_combat_box(&s), (s.y + 62.0, 25.0, 52.5));

    let mut dash_inp = empty_input();
    dash_inp.dash_pressed = true;
    game_update(&mut s, &dash_inp, dt);
    assert!(s.dash_timer > 0.0);
    assert_eq!(player_combat_box(&s), (s.y + 62.0, 25.0, 52.5), "cuadro de la pulsacion: caja de pie");

    game_update(&mut s, &empty_input(), dt);
    assert_eq!(player_combat_box(&s), (s.y + 25.0, 25.0, 17.5), "cuadro siguiente: caja de dash");

    let mut ticks = 0;
    while s.dash_timer > 0.0 && ticks < 60 {
        game_update(&mut s, &empty_input(), dt);
        ticks += 1;
    }
    assert!(s.dash_timer <= 0.0);
    assert_eq!(player_combat_box(&s), (s.y + 25.0, 25.0, 17.5), "cuadro en que termina el dash: sigue la de dash");
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(player_combat_box(&s), (s.y + 62.0, 25.0, 52.5), "cuadro siguiente: caja de pie");
}

#[test]
fn collider_state_follows_collider_manager_priority() {
    // LevelPlayerColliderManager.UpdateColliders: Dashing > !Grounded > Ducking > Default.
    assert_eq!(player_collider_state(true, false, false), PCOL_DEFAULT);
    assert_eq!(player_collider_state(false, false, false), PCOL_AIR);
    assert_eq!(player_collider_state(true, true, false), PCOL_DUCKING);
    assert_eq!(player_collider_state(false, true, false), PCOL_AIR);
    assert_eq!(player_collider_state(false, false, true), PCOL_DASHING);
    assert_eq!(player_collider_box(-300.0, PCOL_DASHING), player_collider_box(-300.0, PCOL_DUCKING));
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
fn jump_while_ducking_walks_on_the_jump_frame() {
    // LevelPlayerMotor.HandleInput: HandleJumping deja Grounded = false antes de HandleWalking
    // (Steam frogs 232809 f617: abajo+izquierda+salto se mueve -8.17 en el mismo cuadro).
    let mut s = fresh_state(1);
    let mut inp = empty_input();
    inp.move_y = -1;
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert!(s.ducking);
    let x0 = s.x;
    inp.move_x = -1;
    inp.jump_pressed = true;
    inp.jump_held = true;
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert!(!s.grounded);
    assert!((s.x - (x0 - MOVE_SPEED / 60.0)).abs() < 1e-3, "x={} x0={x0}", s.x);
}
