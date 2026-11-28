use super::*;
use core::mem::MaybeUninit;

fn empty_input() -> InputState {
    InputState {
        move_x: 0,
        jump_pressed: false,
        jump_held: false,
        dash_pressed: false,
        move_y: 0,
        lock_held: false,
        shoot_held: false,
        ex_pressed: false,
    }
}

fn fresh_state(seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    // Los tests saltan la secuencia de inicio de pelea (tarjetas READY?/WALLOP!)
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

#[test]
fn boss_invulnerable_during_intro() {
    let mut s = fresh_state(42);
    assert_eq!(s.enemy.anim_id, 4);
    s.bullets[0] = Bullet {
        active: true,
        x: s.enemy.x,
        y: s.enemy.y,
        vx: 0.0,
        vy: 0.0,
    };
    let inp = empty_input();
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert_eq!(s.enemy.hp, s.enemy.max_hp);
}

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
fn carrot_knockout_clears_rings_and_explodes_carrots() {
    let mut s = fresh_state(42);
    s.enemy.phase = 2;
    s.enemy.anim_id = 0;
    s.enemy.hp = 4.0;
    s.bullets[0] = Bullet {
        active: true,
        x: s.enemy.x,
        y: s.enemy.y,
        vx: 0.0,
        vy: 0.0,
    };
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
fn dead_player_halts_boss_transition_and_bashful_radish() {
    let mut s = fresh_state(42);
    s.hp = 0;
    s.enemy.phase = 1;
    s.enemy.anim_id = 7;
    s.enemy.anim_time = 3.70;
    game_update(&mut s, &empty_input(), 1.0 / 60.0);
    assert_eq!(s.enemy.phase, 1);
    assert!(!s.veggies.radish.active);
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
    s.bullets[0] = Bullet {
        active: true,
        x: s.enemy.x,
        y: s.enemy.y,
        vx: 0.0,
        vy: 0.0,
    };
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
fn potato_third_burst_interrupts_shoot_at_575ms() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    s.enemy.anim_id = 1;
    s.enemy.anim_time = 0.0;
    s.enemy.burst_index = 2; // Ronda rápida: delay = 0.20s -> interrumpe a 0.575s
    s.enemy_shot_count = 0;
    let mut ticks = 0;
    while s.enemy_shot_count < 2 && ticks < 100 {
        game_update(&mut s, &empty_input(), dt);
        ticks += 1;
    }
    // 1.º disparo @ 0.375s (~23 ticks), re-disparo 2.º @ 0.575+0.375 = 0.95s (~58 ticks < 65)
    assert_eq!(s.enemy_shot_count, 2);
    assert!(ticks < 65);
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
    s1.bullets[0] = Bullet {
        active: true,
        x: 0.0,
        y: -115.0,
        vx: 0.0,
        vy: 0.0,
    };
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
    s.bullets[0] = Bullet {
        active: true,
        x: 0.0,
        y: -115.0,
        vx: 0.0,
        vy: 0.0,
    };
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

#[test]
fn boss_death_explosion_vfx_is_centered_on_the_potato() {
    // LevelBossDeathExploder.GetRandomPoint(): raiz (245,-90) + offset (178.67,72.29)
    // => las explosiones deben caer sobre el cuerpo de la papa, no a su izquierda.
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(21);
    s.enemy.anim_id = 0;
    s.enemy.hp = 1.0;
    s.bullets[0] = Bullet {
        active: true,
        x: s.enemy.x,
        y: s.enemy.y,
        vx: 0.0,
        vy: 0.0,
    };
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.enemy.anim_id, 5);

    let mut sum = 0.0f32;
    let mut count = 0i32;
    for _ in 0..200 {
        game_update(&mut s, &empty_input(), dt);
        for v in s.vfx.iter() {
            if v.active && v.kind == VFX_BOSS_EXPLO {
                sum += v.x;
                count += 1;
            }
        }
    }
    assert!(count > 0);
    let mean_x = sum / count as f32;
    assert!(
        mean_x > 340.0 && mean_x < 520.0,
        "las explosiones deben centrarse en la papa (423.7), media obtenida: {}",
        mean_x
    );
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

#[test]
fn onion_tear_ground_emits_drop_sfx_and_tear_die_vfx() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(11);
    s.enemy.phase = 1;
    s.enemy.anim_id = 1;
    s.enemy_bullets[0] = EnemyBullet {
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
fn boss_death_spawns_explosions_and_phase_rise_sfx() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(21);
    game_update(&mut s, &empty_input(), dt);
    assert_ne!(s.sfx_flags & SFX_POTATO_GROUND, 0);

    // Matar a Papa tras el intro con una bala
    s.enemy.anim_id = 0;
    s.enemy.anim_time = 0.0;
    s.enemy.hp = 1.0;
    s.bullets[0] = Bullet {
        active: true,
        x: s.enemy.x,
        y: s.enemy.y,
        vx: 0.0,
        vy: 0.0,
    };
    let mut explo_sfx_count = 0;
    let mut saw_explo_vfx = false;
    let mut saw_onion_rise = false;
    for _ in 0..290 {
        game_update(&mut s, &empty_input(), dt);
        if (s.sfx_flags & SFX_BOSS_EXPLO) != 0 {
            explo_sfx_count += 1;
            if s.vfx.iter().any(|v| v.active && v.kind == VFX_BOSS_EXPLO) {
                saw_explo_vfx = true;
            }
        }
        if (s.sfx_flags & SFX_ONION_RISE) != 0 {
            saw_onion_rise = true;
            break;
        }
    }
    assert_eq!(explo_sfx_count, 1);
    assert!(saw_explo_vfx);
    assert!(saw_onion_rise);
    assert_eq!(s.enemy.phase, 1);
}

#[test]
fn radish_death_emits_end_voice_and_pop_sfx_and_carrot_ko_delays_explosion() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(11);
    s.enemy.phase = 2;
    s.enemy.anim_id = 0;
    s.enemy.hp = 100.0;
    s.veggies.radish = Radish {
        active: true,
        dead: false,
        anim_id: 1,
        facing: 1,
        x: 100.0,
        y: -186.0,
        vx: 0.0,
        hp: 2.0,
        max_hp: 230.0,
        timer: 0.0,
        anim_time: 0.0,
        hit_flash: 0.0,
        rot: 0.0,
    };
    let (rx, ry, _, _) = radish_hurtbox(&s.veggies.radish);
    s.bullets[0] = Bullet { active: true, x: rx, y: ry, vx: 0.0, vy: 0.0 };

    let mut saw_end = false;
    let mut saw_voice = false;
    let mut saw_die = false;
    for _ in 0..170 {
        game_update(&mut s, &empty_input(), dt);
        if (s.sfx_flags & SFX_RADISH_END) != 0 {
            saw_end = true;
        }
        if (s.sfx_flags & SFX_RADISH_VOICE_DIE) != 0 {
            saw_voice = true;
        }
        if (s.sfx_flags & SFX_RADISH_DIE) != 0 {
            saw_die = true;
        }
    }
    assert!(saw_end && saw_voice && saw_die);

    // En Knockout de la Zanahoria, la explosion espera koAnim (1.125s) y suena 1 sola vez
    let mut c = fresh_state(11);
    c.enemy.phase = 2;
    c.enemy.anim_id = 0;
    c.enemy.hp = 2.0;
    c.bullets[0] = Bullet { active: true, x: c.enemy.x, y: c.enemy.y, vx: 0.0, vy: 0.0 };
    game_update(&mut c, &empty_input(), dt);
    assert!(c.level_won);
    assert_eq!(c.sfx_flags & SFX_BOSS_EXPLO, 0);

    let mut early_explo = false;
    let mut late_explo_count = 0;
    for tick in 1..200 {
        game_update(&mut c, &empty_input(), dt);
        if (c.sfx_flags & SFX_BOSS_EXPLO) != 0 {
            if (tick as f32) * dt < 1.0 {
                early_explo = true;
            }
            late_explo_count += 1;
        }
    }
    assert!(!early_explo);
    assert_eq!(late_explo_count, 1);
}

// El header C++ duplica las constantes SFX_*/VFX_*; este test evita que se desincronicen.
#[test]
fn ffi_header_matches_rust_constants() {
    let header = include_str!("../../plataform_pc/ffi_core.h");
    let sfx: &[(&str, u32)] = &[
        ("SFX_JUMP", SFX_JUMP),
        ("SFX_DASH", SFX_DASH),
        ("SFX_SHOOT", SFX_SHOOT),
        ("SFX_PARRY", SFX_PARRY),
        ("SFX_HIT", SFX_HIT),
        ("SFX_POTATO_SPIT", SFX_POTATO_SPIT),
        ("SFX_CARROT_BEAM", SFX_CARROT_BEAM),
        ("SFX_KNOCKOUT", SFX_KNOCKOUT),
        ("SFX_EX_FIRE", SFX_EX_FIRE),
        ("SFX_EX_HIT", SFX_EX_HIT),
        ("SFX_PARRY_FULL", SFX_PARRY_FULL),
        ("SFX_LAND", SFX_LAND),
        ("SFX_PARRY_POWER", SFX_PARRY_POWER),
        ("SFX_DAMAGE_CRACK", SFX_DAMAGE_CRACK),
        ("SFX_POTATO_GROUND", SFX_POTATO_GROUND),
        ("SFX_POTATO_WORM", SFX_POTATO_WORM),
        ("SFX_ONION_RISE", SFX_ONION_RISE),
        ("SFX_ONION_CRY", SFX_ONION_CRY),
        ("SFX_ONION_DROP", SFX_ONION_DROP),
        ("SFX_ONION_DIE", SFX_ONION_DIE),
        ("SFX_ONION_BASHFUL", SFX_ONION_BASHFUL),
        ("SFX_RADISH_START", SFX_RADISH_START),
        ("SFX_RADISH_DIE", SFX_RADISH_DIE),
        ("SFX_CARROT_RISE", SFX_CARROT_RISE),
        ("SFX_CARROT_MIND", SFX_CARROT_MIND),
        ("SFX_CARROT_DIE", SFX_CARROT_DIE),
        ("SFX_BOSS_EXPLO", SFX_BOSS_EXPLO),
        ("SFX_WORM_EXPLODE", SFX_WORM_EXPLODE),
        ("SFX_CARROT_BOMB", SFX_CARROT_BOMB),
        ("SFX_RADISH_END", SFX_RADISH_END),
        ("SFX_RADISH_VOICE_DIE", SFX_RADISH_VOICE_DIE),
        ("SFX_PLAYER_DEATH", SFX_PLAYER_DEATH),
    ];
    for (name, value) in sfx {
        let line = header
            .lines()
            .find(|l| l.contains(&format!("const uint32_t {} ", name)))
            .unwrap_or_else(|| panic!("{} falta en ffi_core.h", name));
        let bit: u32 = line.split("1u << ").nth(1).unwrap().trim_end_matches(';').trim().parse().unwrap();
        assert_eq!(1u32 << bit, *value, "{} no coincide", name);
    }
    let vfx: &[(&str, u8)] = &[
        ("VFX_PARRY", VFX_PARRY),
        ("VFX_POTATO_SPIT", VFX_POTATO_SPIT),
        ("VFX_RADISH_POOF", VFX_RADISH_POOF),
        ("VFX_RADISH_BIT", VFX_RADISH_BIT),
        ("VFX_EX_HIT", VFX_EX_HIT),
        ("VFX_GROUND_DUST", VFX_GROUND_DUST),
        ("VFX_DASH_DUST", VFX_DASH_DUST),
        ("VFX_RUN_DUST", VFX_RUN_DUST),
        ("VFX_PEASHOT_MUZZLE", VFX_PEASHOT_MUZZLE),
        ("VFX_PEASHOT_DIE", VFX_PEASHOT_DIE),
        ("VFX_BOSS_EXPLO", VFX_BOSS_EXPLO),
        ("VFX_POTATO_SHOT_DIE", VFX_POTATO_SHOT_DIE),
        ("VFX_POTATO_PINK_DIE", VFX_POTATO_PINK_DIE),
        ("VFX_ONION_TEAR_DIE", VFX_ONION_TEAR_DIE),
        ("VFX_ONION_PINK_DIE", VFX_ONION_PINK_DIE),
        ("VFX_EX_CHARGE", VFX_EX_CHARGE),
        ("VFX_EX_DUST", VFX_EX_DUST),
        ("VFX_CARROT_RING_DIE", VFX_CARROT_RING_DIE),
        ("VFX_DEVIL_BOUNCE", VFX_DEVIL_BOUNCE),
        ("VFX_DEVIL_BOUNCE_PINK", VFX_DEVIL_BOUNCE_PINK),
        ("VFX_DEVIL_SPARKLE", VFX_DEVIL_SPARKLE),
        ("VFX_DEVIL_SPARKLE_PINK", VFX_DEVIL_SPARKLE_PINK),
    ];
    for (name, value) in vfx {
        let line = header
            .lines()
            .find(|l| l.contains(&format!("const uint8_t {} ", name)))
            .unwrap_or_else(|| panic!("{} falta en ffi_core.h", name));
        let v: u8 = line.split("= ").nth(1).unwrap().trim_end_matches(';').trim().parse().unwrap();
        assert_eq!(v, *value, "{} no coincide", name);
    }
}

#[test]
fn intro_sequence_unlocks_player_on_wallop_and_spawns_boss_after_delay() {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init(s.as_mut_ptr(), 7);
    let mut s = unsafe { s.assume_init() };
    let dt = 1.0 / 60.0;
    let mut inp = empty_input();
    inp.move_x = 1;

    // t < 0.4s: Cuphead en Idle (anim_id=0), jugador bloqueado
    for _ in 0..18 {
        game_update(&mut s, &inp, dt);
    }
    assert_eq!(s.intro_state, INTRO_STATE_BATTLE);
    assert_eq!(s.anim_id, 0);
    assert_eq!(s.x, -370.0);

    // En t = 0.4s tiembla la tierra de la Papa (SFX_POTATO_GROUND); a 0.65s Cuphead inicia intro
    let mut saw_potato_ground = false;
    for _ in 0..35 {
        game_update(&mut s, &inp, dt);
        if (s.sfx_flags & SFX_POTATO_GROUND) != 0 {
            saw_potato_ground = true;
        }
    }
    assert!(saw_potato_ground);
    assert_eq!(s.anim_id, 40);
    assert!(s.anim_time > 0.15);

    // Al llegar StartLevel (~2.8167s) pasa a INTRO_STATE_SPAWN y el jugador ya se mueve
    for _ in 0..120 {
        game_update(&mut s, &inp, dt);
    }
    assert_eq!(s.intro_state, INTRO_STATE_SPAWN);
    let x_before_fight = s.x;
    assert!(x_before_fight > -370.0);

    // Durante INTRO_STATE_SPAWN las balas impactan y parpadean en blanco sin bajar HP todavia
    let hp_before = s.enemy.hp;
    s.bullets[0] = Bullet { active: true, x: s.enemy.x, y: s.enemy.y, vx: 0.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), dt);
    assert!(!s.bullets[0].active);
    assert!(s.enemy.hit_flash > 0.0);
    assert_eq!(s.enemy.hp, hp_before);

    // 1.0s despues de WALLOP! arranca la pelea (INTRO_STATE_FIGHT)
    for _ in 0..65 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.intro_state, INTRO_STATE_FIGHT);
}

#[test]
fn boss_intro_hitbox_flashes_and_damages_player_except_carrot() {
    let dt = 1.0 / 60.0;
    // Papa saliendo de la tierra (anim_id=4, t >= 0.875s): parpadea y hace dano por contacto
    let mut p = fresh_state(11);
    assert_eq!(p.enemy.anim_id, 4);
    p.enemy.anim_time = 0.9;
    p.bullets[0] = Bullet { active: true, x: p.enemy.x, y: p.enemy.y, vx: 0.0, vy: 0.0 };
    p.x = p.enemy.x;
    game_update(&mut p, &empty_input(), dt);
    assert!(!p.bullets[0].active);
    assert!(p.enemy.hit_flash > 0.0);
    assert_eq!(p.hp, 2);

    // Zanahoria en Intro (phase=2, anim_id=4): sin hitbox ni parpadeo ni dano de contacto
    let mut c = fresh_state(11);
    c.enemy.phase = 2;
    c.enemy.x = -9.31;
    c.enemy.y = 207.69;
    c.enemy.half_w = 70.0;
    c.enemy.half_h = 70.0;
    c.enemy.anim_id = 4;
    c.bullets[0] = Bullet { active: true, x: c.enemy.x, y: c.enemy.y, vx: 400.0, vy: 0.0 };
    c.x = c.enemy.x;
    c.y = c.enemy.y;
    game_update(&mut c, &empty_input(), dt);
    assert!(c.bullets[0].active);
    assert_eq!(c.enemy.hit_flash, 0.0);
    assert_eq!(c.hp, 3);
}

#[test]
fn scoring_stats_and_death_telemetry() {
    let mut s = fresh_state(19);
    let dt = 1.0 / 60.0;
    s.parry_timer = 0.2;
    s.grounded = false;
    s.y = GROUND_Y + 60.0;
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
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.parries_count, 1);

    // Esperar a que termine el hitstop del parry antes de lanzar EX
    s.hitstop_timer = 0.0;
    s.grounded = true;
    s.y = GROUND_Y;
    s.y_norm = 0.0;
    s.super_meter = EX_COST;
    let mut inp = empty_input();
    inp.ex_pressed = true;
    game_update(&mut s, &inp, dt);
    for _ in 0..20 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.super_used, 1);
    assert!(s.fight_time > 0.25);
    assert!(s.vfx.iter().any(|v| v.active && (v.kind == VFX_EX_CHARGE || v.kind == VFX_EX_DUST)));

    // Muerte al recibir dano con 1 HP durante fase Cebolla (mitad de HP)
    s.hp = 1;
    s.invuln_timer = 0.0;
    s.enemy.phase = 1;
    s.enemy.hp = 200.0;
    s.enemy_bullets[1] = EnemyBullet {
        active: true,
        parryable: false,
        x: s.x,
        y: GROUND_Y + 40.0,
        vx: 0.0,
        vy: 0.0,
        kind: 0,
        hp: 0.0,
        anim_time: 0.0,
        death_delay: 0.0,
    };
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.hp, 0);
    assert_ne!(s.sfx_flags & SFX_PLAYER_DEATH, 0);
    assert_eq!(s.anim_id, 41);
    assert!((s.death_progress - (360.0 + 200.0) / 1235.0).abs() < 0.01);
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
    s.enemy_bullets[0] = EnemyBullet { active: true, parryable: false, x: -300.0, y: GROUND_Y + 5.0, vx: 0.0, vy: 0.0, kind: 1, hp: 0.0, anim_time: 1.095, death_delay: 0.0 };
    s.enemy_bullets[1] = EnemyBullet { active: true, parryable: false, x: 300.0, y: GROUND_Y + 5.0, vx: 0.0, vy: 0.0, kind: 1, hp: 0.0, anim_time: 1.095, death_delay: 0.0 };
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
    assert!((c.veggies.carrot_beam_timer - 0.85).abs() < 0.001);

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

#[test]
fn worldmap_movement_dust_collisions_camera_and_bridge_crossing() {
    use crate::worldmap::{
        map_init, map_update, world1_colliders::*, MapInput, MapState, MAP_CAM_HALF_H,
        MAP_CAM_HALF_W, MAP_MOVE_SPEED,
    };

    let dt = 1.0 / 60.0;
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init(ms.as_mut_ptr(), 12345);
    let mut ms = unsafe { ms.assume_init() };

    // 1. Spawn en Casa de Elder Kettle y camara dentro de los limites de Inkwell Isle 1
    assert!((ms.x - MAP_SPAWN_X).abs() < 1e-4);
    assert!((ms.y - MAP_SPAWN_Y).abs() < 1e-4);
    assert!(ms.cam_x >= MAP_LEFT + MAP_CAM_HALF_W && ms.cam_x <= MAP_RIGHT - MAP_CAM_HALF_W);
    assert!(ms.cam_y >= MAP_BOTTOM + MAP_CAM_HALF_H && ms.cam_y <= MAP_TOP - MAP_CAM_HALF_H);
    assert_eq!(ms.dir, 4);
    assert!(!ms.walking);

    // 2. Movimiento diagonal normalizado (velocidad total == MAP_MOVE_SPEED), pasos y polvo
    let diag_left_up = MapInput { move_x: -1, move_y: 1 };
    let mut saw_step = false;
    let mut saw_dust = false;
    for _ in 0..35 {
        map_update(&mut ms, &diag_left_up, dt);
        if ms.step_sfx != 0 {
            saw_step = true;
        }
        if ms.dust.iter().any(|d| d.active) {
            saw_dust = true;
        }
    }
    assert!(ms.walking);
    assert_eq!(ms.dir, 1); // DiagUp
    assert!(ms.flip_x);
    let speed = crate::math::sqrtf(ms.vx * ms.vx + ms.vy * ms.vy);
    assert!((speed - MAP_MOVE_SPEED).abs() < 0.05);
    assert!(saw_step && saw_dust);

    // 3. Colision contra la orilla oeste: no puede caer al oceano
    let west = MapInput { move_x: -1, move_y: 0 };
    for _ in 0..300 {
        map_update(&mut ms, &west, dt);
    }
    assert!(ms.x > -19.5, "Cuphead no debe atravesar la orilla oeste: x={}", ms.x);

    // 4. Cruce limpio del Puente 1 desde Island_01 (-6.8, -0.25) hasta Island_02 (> -4.0)
    ms.x = -6.8;
    ms.y = -0.25;
    ms.vx = 0.0;
    ms.vy = 0.0;
    let east = MapInput { move_x: 1, move_y: 0 };
    for _ in 0..100 {
        map_update(&mut ms, &east, dt);
    }
    assert!(ms.x > -4.0, "Bridge 1 debe estar abierto y transitable: x={}", ms.x);
    assert_eq!(ms.dir, 2); // Side
    assert!(!ms.flip_x);
}

#[test]
fn elder_kettle_house_dialogue_potion_prompts_and_transitions() {
    use crate::intro::*;

    let dt = 1.0 / 60.0;
    let mut hs = core::mem::MaybeUninit::<HouseState>::zeroed();
    house_init(hs.as_mut_ptr(), 77, 0);
    let mut hs = unsafe { hs.assume_init() };

    // Inicio de partida nueva: spawn (-400, -240), dialogo abierto, disparo bloqueado hasta pocion
    assert!((hs.player.x - (-400.0)).abs() < 1e-3);
    assert!(hs.dialogue_active);
    assert!(!hs.can_shoot);

    // Pagina 0 -> 1 desbloquea disparo con SFX de pocion
    house_update(&mut hs, &empty_input(), true, dt);
    assert_eq!(hs.dialogue_page, 1);
    assert!(hs.can_shoot);
    assert_ne!(hs.house_sfx & HOUSE_SFX_POTION, 0);

    // Pagina 1 -> 2 -> cierra dialogo
    house_update(&mut hs, &empty_input(), true, dt);
    assert_eq!(hs.dialogue_page, 2);
    house_update(&mut hs, &empty_input(), true, dt);
    assert!(!hs.dialogue_active);

    // Mesa del Tutorial (-60): prompt TUTORIAL y entrar con Z/Enter
    hs.player.x = -60.0;
    house_update(&mut hs, &empty_input(), false, dt);
    assert_eq!(hs.prompt, HOUSE_PROMPT_TUTORIAL);
    house_update(&mut hs, &empty_input(), true, dt);
    assert_eq!(hs.action, HOUSE_ACT_ENTER_TUTORIAL);

    // Puerta izquierda (-603.4): prompt EXIT y salir a Inkwell Isle 1
    hs.player.x = -580.0;
    house_update(&mut hs, &empty_input(), false, dt);
    assert_eq!(hs.prompt, HOUSE_PROMPT_EXIT);
    house_update(&mut hs, &empty_input(), true, dt);
    assert_eq!(hs.action, HOUSE_ACT_EXIT_WORLDMAP);
}

#[test]
fn tutorial_platforms_descend_target_parry_spheres_ghost_coin_and_exit() {
    use crate::intro::*;

    let dt = 1.0 / 60.0;
    let mut ts = core::mem::MaybeUninit::<TutorialState>::zeroed();
    tutorial_init(ts.as_mut_ptr(), 99);
    let mut ts = unsafe { ts.assume_init() };

    // 1. Descender por la plataforma one-way (y = 107.4) con Abajo + Z
    ts.player.x = 2020.0;
    ts.player.y = 107.4;
    ts.player.grounded = true;
    let mut down_jump = empty_input();
    down_jump.move_y = -1;
    down_jump.jump_pressed = true;
    tutorial_update(&mut ts, &down_jump, false, dt);
    assert!(!ts.player.grounded);
    for _ in 0..40 {
        tutorial_update(&mut ts, &empty_input(), false, dt);
    }
    assert!(ts.player.y < 0.0, "Cuphead debe descender bajo la plataforma: y={}", ts.player.y);

    // 2. Disparar al target de la piramide (20 HP) -> explota y libera el paso
    assert!(ts.pyramid_alive);
    ts.player.x = 3350.0;
    ts.player.y = TUT_GROUND_Y;
    ts.player.grounded = true;
    ts.player.facing = 1;
    let mut shoot_diag = empty_input();
    shoot_diag.move_x = 1;
    shoot_diag.move_y = 1;
    shoot_diag.lock_held = true;
    shoot_diag.shoot_held = true;
    let mut saw_explode = false;
    for _ in 0..90 {
        tutorial_update(&mut ts, &shoot_diag, false, dt);
        if (ts.tut_sfx & TUT_SFX_EXPLODE) != 0 {
            saw_explode = true;
        }
    }
    assert!(!ts.pyramid_alive && saw_explode, "La piramide debe destruirse tras 20 de dano");

    // 3. Parry Slap encadenado: esfera 0 -> 1 y carga super_meter
    ts.player.x = TUT_SPHERE_POS[0].0;
    ts.player.y = TUT_SPHERE_POS[0].1 - 50.0;
    ts.player.grounded = false;
    ts.player.parry_ready = true;
    ts.player.super_meter = 0.0;
    let mut parry_in = empty_input();
    parry_in.jump_pressed = true;
    tutorial_update(&mut ts, &parry_in, false, dt);
    assert_eq!(ts.active_sphere, 1);
    assert!((ts.player.super_meter - 10.0).abs() < 1e-3);
    assert!(ts.player.hitstop_timer > 0.15);

    // Esperar hitstop y probar Parry al fantasma de resurreccion
    for _ in 0..15 {
        tutorial_update(&mut ts, &empty_input(), false, dt);
    }
    ts.player.x = TUT_GHOST_X;
    ts.player.y = ts.ghost_y;
    ts.player.grounded = false;
    ts.player.parry_ready = true;
    tutorial_update(&mut ts, &parry_in, false, dt);
    assert!(ts.ghost_reviving);
    assert_ne!(ts.tut_sfx & TUT_SFX_REVIVE, 0);

    // 4. Recoger moneda y salir por la puerta final hacia la Casa de Elder Kettle
    for _ in 0..15 {
        tutorial_update(&mut ts, &empty_input(), false, dt);
    }
    ts.player.x = TUT_COIN_X;
    ts.player.y = TUT_COIN_Y - 50.0;
    tutorial_update(&mut ts, &empty_input(), false, dt);
    assert!(ts.coin_collected);
    assert_ne!(ts.tut_sfx & TUT_SFX_COIN, 0);

    ts.player.x = TUT_DOOR_X;
    ts.player.y = TUT_GROUND_Y;
    ts.player.grounded = true;
    tutorial_update(&mut ts, &empty_input(), false, dt);
    assert!(ts.prompt_exit);
    tutorial_update(&mut ts, &empty_input(), true, dt);
    assert_eq!(ts.action, TUT_ACT_EXIT_HOUSE);
}

#[test]
fn startup_menu_splash_title_slots_player_select_delete_and_options() {
    use crate::menu::*;

    let dt = 1.0 / 60.0;
    let empty = MenuInput {
        up: false, down: false, left: false, right: false,
        confirm: false, back: false, delete_pressed: false, any_key: false,
    };

    let mut ms = core::mem::MaybeUninit::<MenuState>::zeroed();
    menu_init(ms.as_mut_ptr(), false);
    let mut ms = unsafe { ms.assume_init() };

    // 1. Studio MDHR splash espera 1.0s para sting, no se salta y arranca BGM a los 6.167s
    assert_eq!(ms.screen, MENU_SCREEN_SPLASH);
    let mut press_any = empty;
    press_any.any_key = true;
    let mut confirm = empty;
    confirm.confirm = true;
    let mut saw_sting = false;
    let mut saw_bgm = false;
    for step in 0..410 {
        // Confirmar en mitad del splash no debe saltarlo
        let cur = if step == 30 { &confirm } else { &empty };
        menu_update(&mut ms, cur, dt);
        if (ms.sfx_flags & MENU_SFX_MDHR_STING) != 0 {
            assert!(ms.timer >= MDHR_PRE_WAIT);
            saw_sting = true;
        }
        if (ms.sfx_flags & MENU_SFX_START_BGM) != 0 {
            assert_eq!(ms.screen, MENU_SCREEN_SPLASH);
            saw_bgm = true;
        }
        if ms.screen == MENU_SCREEN_TITLE {
            break;
        }
    }
    assert!(saw_sting && saw_bgm);
    assert_eq!(ms.screen, MENU_SCREEN_TITLE);

    // 2. Title Screen: solo confirm inicia Iris de salida (0.667s) con ui_playerconfirm + level_select
    for _ in 0..10 {
        menu_update(&mut ms, &empty, dt);
    }
    menu_update(&mut ms, &press_any, dt); // tecla aleatoria no confirma
    assert!(!ms.title_fading);
    menu_update(&mut ms, &confirm, dt);
    assert!(ms.title_fading);
    assert_ne!(ms.sfx_flags & (MENU_SFX_CONFIRM | MENU_SFX_LEVEL_SELECT), 0);
    for _ in 0..42 {
        menu_update(&mut ms, &empty, dt);
    }
    assert_eq!(ms.screen, MENU_SCREEN_MAIN);
    // Gate inicial de 0.75s de SlotSelectScreen.cs
    for _ in 0..46 {
        menu_update(&mut ms, &empty, dt);
    }

    // 3. Main Menu -> Options (Audio/Visual/Language) -> ajustar y volver
    let mut down = empty; down.down = true;
    let mut left = empty; left.left = true;
    let mut back = empty; back.back = true;

    menu_update(&mut ms, &down, dt);
    assert_eq!(ms.main_cursor, 1);
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_OPTIONS);
    // Audio (cursor 0) -> MasterVol + Vintage
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_OPT_AUDIO);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.master_vol, 9);
    assert_eq!(ms.action, MENU_ACT_APPLY_OPTIONS);
    menu_update(&mut ms, &back, dt);
    // Visual (cursor 1) -> Resolution / Filter
    ms.opt_cursor = 1;
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_OPT_VISUAL);
    ms.sub_cursor = 6; // Filter
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.filter, FILTER_BW);
    menu_update(&mut ms, &back, dt);
    // Language (cursor 3) -> EN -> ES_EU -> ES_LA
    ms.opt_cursor = 3;
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_OPT_LANGUAGE);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.language, LANG_ES_EU);
    menu_update(&mut ms, &left, dt);
    assert_eq!(ms.language, LANG_ES_LA);
    menu_update(&mut ms, &back, dt);
    menu_update(&mut ms, &back, dt);
    assert_eq!(ms.screen, MENU_SCREEN_MAIN);

    // 3b. Probar Pause Menu en partida y salida a Options / Mapa
    menu_open_pause(&mut ms, true, true);
    assert_eq!(ms.screen, MENU_SCREEN_PAUSE);
    menu_update(&mut ms, &down, dt); // Retry
    menu_update(&mut ms, &down, dt); // Options
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_OPTIONS);
    menu_update(&mut ms, &back, dt);
    assert_eq!(ms.screen, MENU_SCREEN_PAUSE);
    menu_update(&mut ms, &down, dt); // Exit to Map
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.action, MENU_ACT_PAUSE_EXIT_MAP);
    ms.screen = MENU_SCREEN_MAIN;
    ms.main_cursor = 1;
    ms.timer = 1.0;

    // 4. Main Menu -> Slot Select -> Player Select (Zoom In + 45f confirm) -> Start New Game -> Re-enter used slot -> Delete
    let mut up = empty; up.up = true;
    menu_update(&mut ms, &up, dt);
    assert_eq!(ms.main_cursor, 0);
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_SLOTS);
    menu_update(&mut ms, &down, dt);
    assert_ne!(ms.sfx_flags & MENU_SFX_SLOT_MOVE, 0);
    menu_update(&mut ms, &up, dt);
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_PLAYER_SELECT);
    assert_eq!(ms.pselect_phase, PSEL_ZOOM_IN);
    for _ in 0..9 {
        menu_update(&mut ms, &empty, dt);
    }
    assert_eq!(ms.pselect_phase, PSEL_ACTIVE);
    menu_update(&mut ms, &left, dt); // Cuphead -> Mugman
    assert_eq!(ms.player_cursor, 1);
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.pselect_phase, PSEL_CONFIRM);
    assert_ne!(ms.sfx_flags & MENU_SFX_PLAYER_OK, 0);
    for _ in 0..46 {
        menu_update(&mut ms, &empty, dt);
    }
    assert_eq!(ms.action, MENU_ACT_START_NEW_GAME);
    assert!(ms.slots[0].used && ms.slots[0].is_mugman);
    assert_eq!(ms.slots[0].world, 0);
    assert_eq!(ms.pselect_phase, PSEL_LAUNCH);
    menu_update(&mut ms, &empty, dt);
    assert_eq!(ms.action, MENU_ACT_NONE);
    assert_eq!(ms.pselect_phase, PSEL_LAUNCH);
    assert_eq!(ms.pselect_timer, PSEL_CONFIRM_DUR);

    // Ranura usada tambien entra a Player Select preseleccionando Mugman y permite Zoom Out
    ms.slots[0].world = 1;
    ms.screen = MENU_SCREEN_SLOTS;
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_PLAYER_SELECT);
    assert_eq!(ms.player_cursor, 1);
    for _ in 0..9 { menu_update(&mut ms, &empty, dt); }
    menu_update(&mut ms, &back, dt);
    assert_eq!(ms.pselect_phase, PSEL_ZOOM_OUT);
    for _ in 0..9 { menu_update(&mut ms, &empty, dt); }
    assert_eq!(ms.screen, MENU_SCREEN_SLOTS);
    assert!(ms.slot_noise_timer > 0.0);

    // Probar borrado con confirmacion YES (0)
    let mut del = empty; del.delete_pressed = true;
    menu_update(&mut ms, &del, dt);
    assert_eq!(ms.screen, MENU_SCREEN_CONFIRM_DELETE);
    assert_eq!(ms.delete_cursor, 1); // NO por defecto
    menu_update(&mut ms, &up, dt);  // YES (0)
    menu_update(&mut ms, &confirm, dt);
    assert_eq!(ms.screen, MENU_SCREEN_SLOTS);
    assert!(!ms.slots[0].used);
    assert_eq!(ms.action, MENU_ACT_SAVE_SLOTS);
}

#[test]
fn devil_normal_all_four_phases_spider_bouncer_platforms_and_knockout() {
    use crate::levels::devil::*;

    let dt = 1.0 / 60.0;
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_devil(s.as_mut_ptr(), 42);
    let mut s = unsafe { s.assume_init() };

    assert_eq!(s.level_id, LEVEL_DEVIL);
    assert_eq!(s.ground_y, DEVIL_GROUND_Y);
    assert_eq!(s.enemy.hp, 1900.0);
    assert_eq!(s.enemy.max_hp, 1900.0);

    // 1. Intro del Diablo -> pasa a FIGHT y tras 3.0s aparece el primer diablillo (Peek o JumpOut -> frente)
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    let mut saw_imp_spawn = false;
    for _ in 0..200 {
        game_update(&mut s, &empty_input(), dt);
        if (s.devil.sfx_flags & DEVIL_SFX_IMP_SPAWN) != 0 {
            saw_imp_spawn = true;
        }
    }
    assert!(saw_imp_spawn);
    assert!(s.devil.imps.iter().any(|i| i.active));

    // 2. Diablillo en primer plano tiene 4.5 HP (resiste 1 Peashot de 4.0 y muere al 2.º)
    for _ in 0..260 {
        if s.devil.imps.iter().any(|i| i.active && i.foreground) {
            break;
        }
        game_update(&mut s, &empty_input(), dt);
    }
    let fg_idx = s.devil.imps.iter().position(|i| i.active && i.foreground).unwrap();
    let (icx, icy, _, _) = imp_hurtbox(&s.devil.imps[fg_idx]);
    s.bullets[0] = Bullet { active: true, x: icx, y: icy, vx: 0.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), dt);
    assert!(s.devil.imps[fg_idx].active);
    let (icx2, icy2, _, _) = imp_hurtbox(&s.devil.imps[fg_idx]);
    s.bullets[0] = Bullet { active: true, x: icx2, y: icy2, vx: 0.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), dt);
    assert!(!s.devil.imps[fg_idx].active);
    assert_ne!(s.devil.sfx_flags & DEVIL_SFX_IMP_DEATH, 0);

    // 3. Spider_Head recibe daño real y activa hit_flash incluso cuando la cabeza del trono esta oculta
    s.devil.boss_state = DEVIL_STATE_SPIDER;
    s.devil.sub_phase = 2;
    s.devil.body_anim = ANIM_SPIDER_LOOP;
    s.devil.spider_active = true;
    s.devil.spider_anim = ANIM_SPIDER_FALL;
    s.devil.spider_x = 180.0;
    s.devil.spider_y = 120.0;
    s.devil.spider_timer = 0.10;
    let mut debug_head = [0.0; 3];
    assert!(!unsafe { devil_debug_head_circle(&s, &mut debug_head) });
    let hp_before_spider = s.enemy.hp;
    s.bullets[0] = Bullet { active: true, x: 180.0, y: 183.7, vx: 0.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), dt);
    assert!(s.enemy.hp < hp_before_spider);
    assert!(s.enemy.hit_flash > 0.0);
    s.devil.spider_active = false;

    // 4. FourFlameBouncer (4 bolas que rebotan) se mantiene activo en phase == 2 y deja estela de chispas
    s.devil.boss_state = DEVIL_STATE_PITCHFORK;
    s.devil.sub_phase = 0;
    s.devil.state_timer = 1.12;
    s.devil.pitchfork_group = 0; // [4, 6, 5]
    s.devil.pitchfork_idx = 2;   // -> avanza a 0 ('4' FourFlameBouncer)
    game_update(&mut s, &empty_input(), dt);
    assert!(s.devil.flames[0].active && s.devil.flames[0].kind == 0);
    for _ in 0..170 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.devil.flames[0].phase, 2);
    assert!(s.devil.flames[0].active);
    assert!(s.vfx.iter().any(|v| v.active && (v.kind == VFX_DEVIL_SPARKLE || v.kind == VFX_DEVIL_SPARKLE_PINK)));

    // 5. Parry a la llama central rosa del Spinner (oculta centro sin romper los 4 orbitadores)
    s.hp = 3;
    s.hit_stun_timer = 0.0;
    s.invuln_timer = 0.0;
    s.devil.boss_state = DEVIL_STATE_PITCHFORK;
    s.devil.sub_phase = 0;
    s.devil.state_timer = 1.12;
    s.devil.pitchfork_group = 1; // [5, 4, 6, 4]
    s.devil.pitchfork_idx = 3;   // -> avanza a 0 ('5' FiveFlameSpinner)
    game_update(&mut s, &empty_input(), dt);
    assert!(s.devil.flames[0].active && s.devil.flames[0].kind == 1 && s.devil.flames[0].parryable);
    assert!(s.devil.flames[1].active && s.devil.flames[1].kind == 2);
    for _ in 0..65 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.devil.flames[0].phase, 2);
    s.hp = 3;
    s.hit_stun_timer = 0.0;
    s.invuln_timer = 0.0;
    s.y_norm = 0.0;
    s.x = s.devil.flames[0].x;
    s.y = s.devil.flames[0].y - 50.0;
    s.grounded = false;
    s.parry_ready = true;
    let mut jp = empty_input();
    jp.jump_pressed = true;
    game_update(&mut s, &jp, dt);
    assert_ne!(s.sfx_flags & SFX_PARRY, 0);
    assert!(s.devil.flames[0].parried_hidden);
    assert!(s.devil.flames[1].active);

    // 6. Al bajar de 1235 HP se abre el foso y saltar inicia el descenso subterraneo a Fase 2 (NO termina el nivel)
    s.hitstop_timer = 0.0;
    s.x = -260.0;
    s.y = DEVIL_GROUND_Y;
    s.y_norm = 0.0;
    s.grounded = true;
    s.devil.boss_state = DEVIL_STATE_IDLE;
    s.devil.body_anim = ANIM_IDLE;
    s.enemy.hp = 1237.0;
    for flame in &mut s.devil.flames {
        flame.active = false;
    }
    let (hx, hy, _) = devil_head_hurtbox(&s).unwrap();
    s.bullets[0] = Bullet { active: true, x: hx, y: hy, vx: 0.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.devil.boss_state, DEVIL_STATE_END_P1);
    assert!(s.enemy.hp < DEVIL_P1_END_HP);
    assert_ne!(s.devil.sfx_flags & DEVIL_SFX_P1_DEATH, 0);

    for _ in 0..240 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert!(s.devil.hole_open && s.devil.go_sign_on);
    assert!(s.devil.firewall_left_x > -980.0);

    let mut right = empty_input();
    right.move_x = 1;
    for _ in 0..120 {
        game_update(&mut s, &right, dt);
        if s.devil.boss_state == DEVIL_STATE_P2_TRANS {
            break;
        }
    }
    assert!(!s.level_won);
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P2_TRANS);

    // Completar transicion subterranea -> entra a Fase 2 (GiantHead, zoom 0.811, 5 plataformas)
    for _ in 0..150 {
        game_update(&mut s, &empty_input(), dt);
        if s.devil.underground {
            break;
        }
    }
    assert!(s.devil.underground);
    assert_eq!(s.devil.p3_head_anim, P3_HEAD_INTRO);
    assert!(s.enemy.anim_time <= 2.0 * dt);
    for _ in 0..120 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P2_TRANS);
    for _ in 0..300 {
        game_update(&mut s, &empty_input(), dt);
        if s.devil.boss_state == DEVIL_STATE_P2_GIANT {
            break;
        }
    }
    assert!(s.devil.underground);
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P2_GIANT);
    assert!((s.devil.cam_zoom - 0.811).abs() < 0.01);
    assert!(s.devil.bgm_p3_started);
    assert!(s.devil.plats.iter().all(|p| p.state_id < 4));

    // 7. Fase 2 -> Fase 3 (<= 665 HP: plataformas exteriores 0 y 4 se hunden, salen Manos y Swoopers)
    s.enemy.hp = 667.0;
    s.bullets[0] = Bullet { active: true, x: s.devil.p3_head_x - 166.0, y: 27.0, vx: 0.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P3_HANDS);
    assert!(s.devil.plats[0].state_id >= 4 && s.devil.plats[4].state_id >= 4);
    assert!(s.devil.plats[1].state_id < 4 && s.devil.plats[2].state_id < 4 && s.devil.plats[3].state_id < 4);

    // 8. Fase 3 -> Fase 4 (<= 190 HP: plataformas 1 y 3 se hunden, queda solo plataforma central 2 y llora lagrimas rosas)
    s.enemy.hp = 192.0;
    s.bullets[0] = Bullet { active: true, x: s.devil.p3_head_x - 166.0, y: 27.0, vx: 0.0, vy: 0.0 };
    game_update(&mut s, &empty_input(), dt);
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P3_HANDS);
    assert_eq!(s.devil.p3_head_anim, P3_HEAD_TRANS_A);
    for _ in 0..140 {
        game_update(&mut s, &empty_input(), dt);
        if s.devil.boss_state == DEVIL_STATE_P4_TEARS {
            break;
        }
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P4_TEARS);
    assert!(s.devil.plats[1].state_id >= 4 && s.devil.plats[3].state_id >= 4 && s.devil.plats[2].state_id < 4);
    s.x = 7.0;
    s.y = s.devil.plats[2].y + 33.2;
    s.grounded = true;
    s.devil.grounded_plat = 2;
    s.devil.chip_timer = 60.0;
    for _ in 0..135 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert!(!s.devil.hazards.iter().any(|h| h.active && h.kind == HAZ_TEAR));
    for _ in 0..150 {
        game_update(&mut s, &empty_input(), dt);
        if s.devil.hazards.iter().any(|h| h.active && h.kind == HAZ_TEAR) {
            break;
        }
    }
    assert!(s.devil.hazards.iter().any(|h| h.active && h.kind == HAZ_TEAR && h.parryable));

    // 9. Fase 4 -> 0 HP: verdadero KNOCKOUT!
    s.enemy.hp = 3.0;
    s.bullets[0] = Bullet { active: true, x: s.devil.p3_head_x - 166.0, y: 27.0, vx: 0.0, vy: 0.0 };
    for _ in 0..170 {
        game_update(&mut s, &empty_input(), dt);
        if s.level_won {
            break;
        }
    }
    assert!(s.level_won);
    assert_ne!(s.sfx_flags & SFX_KNOCKOUT, 0);
}

#[test]
fn devil_queues_phase_changes_during_windup_and_finishes_the_active_attack() {
    use crate::levels::devil::*;
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    game_init_devil(&mut s, 42);
    s.devil.boss_state = DEVIL_STATE_CLAP;
    s.devil.body_anim = ANIM_RAM_START;
    s.enemy.hp = DEVIL_P1_END_HP + 1.0;

    apply_devil_boss_damage(&mut s, 5.0);
    update_ai(&mut s, dt);
    assert_eq!(s.devil.boss_state, DEVIL_STATE_CLAP);
    assert_eq!(s.devil.body_anim, ANIM_RAM_START);
    assert_eq!(s.enemy.hp, DEVIL_P1_END_HP - 4.0);
    let mut clapped = false;
    for _ in 0..300 {
        s.devil.sfx_flags = 0;
        update_ai(&mut s, dt);
        clapped |= s.devil.sfx_flags & DEVIL_SFX_RAM_CLAP != 0;
        if s.devil.boss_state == DEVIL_STATE_END_P1 {
            break;
        }
    }
    assert!(clapped);
    assert_eq!(s.devil.boss_state, DEVIL_STATE_END_P1);
    assert_eq!(s.devil.arm_state, 0);
}

#[test]
fn devil_finishes_the_eye_attack_and_the_active_platform_before_advancing() {
    use crate::levels::devil::*;
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    game_init_devil(&mut s, 42);
    s.devil.underground = true;
    s.devil.boss_state = DEVIL_STATE_P2_GIANT;
    s.devil.sub_phase = 1;
    s.devil.p3_head_anim = P3_HEAD_BOMB_L;
    s.devil.bomb_on_left = true;
    s.devil.state_timer = 1.4;
    s.devil.hesitate_timer = 1.9;
    s.devil.plats[0].state_id = 1;
    s.devil.plat_timer = 0.0;
    s.devil.chip_timer = 60.0;
    s.enemy.hp = DEVIL_P2_END_HP + 1.0;

    // The burst crosses two thresholds; the next phase still has to play its entry.
    apply_devil_boss_damage(&mut s, DEVIL_P2_END_HP);
    for _ in 0..15 {
        step_devil_platforms(&mut s, dt);
        update_ai(&mut s, dt);
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P2_GIANT);
    assert!(s.devil.hazards.iter().any(|h| h.active && h.kind == HAZ_BOMB));
    assert!(s.devil.plats[1..].iter().all(|p| p.state_id == 0));
    for _ in 0..105 {
        step_devil_platforms(&mut s, dt);
        update_ai(&mut s, dt);
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P2_GIANT);
    assert_eq!(s.devil.sub_phase, 0);
    for _ in 0..40 {
        step_devil_platforms(&mut s, dt);
        update_ai(&mut s, dt);
        if s.devil.boss_state == DEVIL_STATE_P3_HANDS {
            break;
        }
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P3_HANDS);
    assert_eq!(s.devil.p3_head_anim, P3_HEAD_TRANS_A);
}

#[test]
fn devil_waits_for_the_minion_already_firing_and_blocks_new_attacks() {
    use crate::levels::devil::*;
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    game_init_devil(&mut s, 42);
    s.devil.underground = true;
    s.devil.boss_state = DEVIL_STATE_P3_HANDS;
    s.devil.p3_head_anim = P3_HEAD_GRIMACE;
    s.devil.hands[0].state_id = 3;
    s.devil.hands[0].demon_anim = P3_FAT_ATK;
    s.devil.hands[1].state_id = 5;
    s.devil.hands[1].timer = 0.0;
    s.devil.swoop_spawn_timer = 0.0;
    s.devil.chip_timer = 60.0;
    s.enemy.hp = DEVIL_P3_END_HP + 1.0;

    apply_devil_boss_damage(&mut s, 5.0);
    for _ in 0..20 {
        update_ai(&mut s, dt);
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P3_HANDS);
    assert!(s.devil.hazards.iter().any(|h| h.active && h.kind == HAZ_SKULL));
    assert_eq!(s.devil.hands[1].state_id, 5);
    assert!(s.devil.swoopers.iter().all(|sw| !sw.active));
    for _ in 0..120 {
        update_ai(&mut s, dt);
        if s.devil.boss_state == DEVIL_STATE_P4_TEARS {
            break;
        }
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P4_TEARS);
    assert_eq!(s.devil.p3_head_anim, P3_HEAD_TRANS_B);

    apply_devil_boss_damage(&mut s, DEVIL_P3_END_HP);
    update_ai(&mut s, dt);
    assert!(!s.level_won);
    for _ in 0..330 {
        update_ai(&mut s, dt);
        if s.level_won {
            break;
        }
    }
    assert!(s.level_won);
}

#[test]
fn devil_imp_only_takes_peashots_that_touch_its_collider_in_the_arena() {
    use crate::levels::devil::{check_devil_minion_peashot, imp_hurtbox};

    let mut state = fresh_state(71);
    state.level_id = LEVEL_DEVIL;
    let imp = &mut state.devil.imps[0];
    imp.active = true;
    imp.hp = 4.5;
    imp.dir = 1;
    let (x, y, hw, hh) = imp_hurtbox(imp);
    assert!(!check_devil_minion_peashot(&mut state, x, y));

    state.devil.imps[0].foreground = true;
    assert!(!check_devil_minion_peashot(&mut state, x + hw + 4.5, y + hh + 4.5));
    assert!(check_devil_minion_peashot(&mut state, x + hw + 4.5, y));
    assert_eq!(state.devil.imps[0].hp, 0.5);
}

#[test]
fn devil_spider_floor_collision_starts_on_the_visible_impact_frame() {
    use crate::levels::devil::*;

    let mut uninit = MaybeUninit::<GameState>::uninit();
    game_init_devil(uninit.as_mut_ptr(), 75);
    let mut state = unsafe { uninit.assume_init() };
    let dt = 1.0 / 60.0;
    state.intro_state = INTRO_STATE_FIGHT;
    state.devil.boss_state = DEVIL_STATE_SPIDER;
    state.devil.body_anim = ANIM_SPIDER_LOOP;
    state.devil.sub_phase = 2;
    state.devil.spider_active = true;
    state.devil.spider_anim = ANIM_SPIDER_FALL;
    state.devil.spider_x = state.x;
    state.devil.spider_y = -13.0;
    state.devil.spider_timer = 520.0 / 805.0 - dt * 0.5;

    game_update(&mut state, &empty_input(), dt);
    assert_eq!(state.devil.spider_anim, ANIM_SPIDER_SPLAT);
    assert_eq!(state.devil.spider_timer, 0.0);
    assert_eq!(state.hp, 3);

    let mut bounds = [0.0; 4];
    for _ in 0..4 {
        assert_eq!(unsafe { devil_debug_spider_collider(&state, &mut bounds) }, 1);
        assert!(!devil_boss_hit_circle(state.x, -273.0, PEASHOT_RADIUS, &state));
        game_update(&mut state, &empty_input(), dt);
        assert_eq!(state.hp, 3);
    }

    for _ in 0..2 {
        game_update(&mut state, &empty_input(), dt);
        if state.hp < 3 {
            break;
        }
    }
    assert_eq!(state.hp, 2);
    assert_eq!(unsafe { devil_debug_spider_collider(&state, &mut bounds) }, 2);
    assert!(devil_boss_hit_circle(state.devil.spider_x, -273.0, PEASHOT_RADIUS, &state));
}

#[test]
fn devil_minion_ex_damage_waits_between_overlapping_hits() {
    let mut state = fresh_state(72);
    let dt = 1.0 / 60.0;
    state.level_id = LEVEL_DEVIL;
    state.devil.underground = true;
    state.devil.hands[0].state_id = 3;
    state.devil.hands[0].hp = 42.0;
    state.devil.hands[0].x = 540.0;
    state.devil.hands[0].demon_y = 100.0;
    state.ex_bullets[0].active = true;
    state.ex_bullets[0].x = 540.0;
    state.ex_bullets[0].y = 75.0;

    crate::weapons::update_ex_bullets(&mut state, dt);
    let after_first_hit = state.devil.hands[0].hp;
    assert_eq!(after_first_hit, 42.0 - EX_DAMAGE);
    for _ in 0..5 {
        crate::weapons::update_ex_bullets(&mut state, dt);
        assert_eq!(state.devil.hands[0].hp, after_first_hit);
    }
    for _ in 0..2 {
        crate::weapons::update_ex_bullets(&mut state, dt);
    }
    assert_eq!(state.devil.hands[0].hp, after_first_hit - EX_DAMAGE);
}

#[test]
fn devil_sinks_a_raised_platform_without_snapping_down() {
    use crate::levels::devil::{step_devil_platforms, PLAT_BASE_Y};

    let mut state = fresh_state(42);
    let dt = 1.0 / 60.0;
    let raised_y = PLAT_BASE_Y[0] + 115.0;
    state.devil.plats[0].state_id = 4;
    state.devil.plats[0].y = raised_y;
    step_devil_platforms(&mut state, dt);
    assert!((raised_y - 1.0..raised_y).contains(&state.devil.plats[0].y));
    assert_eq!(state.devil.plats[0].prev_y, raised_y);

    for _ in 0..90 {
        step_devil_platforms(&mut state, dt);
    }
    assert_eq!(state.devil.plats[0].state_id, 5);
    assert_eq!(state.devil.plats[0].y, PLAT_BASE_Y[0] - 300.0);
}

#[test]
fn devil_lethal_pit_preserves_ghost_animation_on_the_damage_tick() {
    use crate::levels::devil::DEVIL_STATE_P4_TEARS;

    let mut state = fresh_state(42);
    state.level_id = LEVEL_DEVIL;
    state.devil.underground = true;
    state.devil.boss_state = DEVIL_STATE_P4_TEARS;
    state.hp = 1;
    state.grounded = false;
    state.y = -561.0;
    state.y_norm = 1.0;
    game_update(&mut state, &empty_input(), 1.0 / 60.0);
    assert_eq!(state.hp, 0);
    assert_eq!(state.anim_id, 41);
    assert_ne!(state.sfx_flags & SFX_PLAYER_DEATH, 0);
}

#[test]
fn devil_bomb_contact_grows_then_ends_before_the_outro_disappears() {
    use crate::levels::devil::*;
    let mut state = fresh_state(81);
    state.level_id = LEVEL_DEVIL;
    state.devil.underground = true;
    state.devil.boss_state = DEVIL_STATE_P2_GIANT;
    state.devil.chip_timer = 30.0;
    state.devil.hesitate_timer = 30.0;
    state.devil.hazards[0].active = true;
    state.devil.hazards[0].kind = HAZ_BOMB_EXPLO;
    let dt = 1.0 / 60.0;

    assert!(check_devil_hazards_hit_player(&state, 150.0, 0.0, 10.0, 10.0));
    assert!(!check_devil_hazards_hit_player(&state, 425.0, 0.0, 10.0, 10.0));
    for _ in 0..5 {
        update_ai(&mut state, dt);
    }
    assert!(check_devil_hazards_hit_player(&state, 425.0, 0.0, 10.0, 10.0));

    for _ in 0..120 {
        update_ai(&mut state, dt);
        if state.devil.hazards[0].sub_state == 2 {
            break;
        }
    }
    assert_eq!(state.devil.hazards[0].sub_state, 2);
    assert!(check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
    for _ in 0..6 {
        update_ai(&mut state, dt);
    }
    assert!(state.devil.hazards[0].active);
    assert!(!check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
}

#[test]
fn devil_underground_contact_is_independent_of_vulnerability() {
    use crate::levels::devil::*;
    let mut state = fresh_state(82);
    state.level_id = LEVEL_DEVIL;
    state.devil.underground = true;
    state.devil.boss_state = DEVIL_STATE_P2_GIANT;
    assert!(devil_boss_hit_circle(-166.0, 27.0, PEASHOT_RADIUS, &state));
    assert!(!check_devil_hazards_hit_player(&state, -166.0, 27.0, 10.0, 10.0));

    let h = &mut state.devil.hazards[0];
    h.active = true;
    h.kind = HAZ_CHIP_PIECE;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
    state.devil.hazards[0].kind = HAZ_CHIP;
    assert!(check_devil_hazards_hit_player(&state, 0.0, -65.0, 10.0, 10.0));
    state.devil.hazards[0].kind = HAZ_AXE;
    assert!(check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
    state.devil.hazards[0].active = false;

    state.devil.boss_state = DEVIL_STATE_P3_HANDS;
    state.devil.hands[0].state_id = 4;
    assert!(!check_devil_minion_peashot(&mut state, 0.0, -25.0));
    assert!(check_devil_hazards_hit_player(&state, 0.0, -25.0, 10.0, 10.0));
    state.devil.hands[0].state_id = 5;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, -25.0, 10.0, 10.0));

    state.devil.swoopers[0].active = true;
    state.devil.swoopers[0].state_id = 1;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
    state.devil.swoopers[0].state_id = 2;
    assert!(check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
    state.devil.swoopers[0].active = false;

    state.devil.hazards[0].active = true;
    state.devil.hazards[0].kind = HAZ_TEAR;
    state.devil.hazards[0].parryable = true;
    state.devil.boss_state = DEVIL_STATE_P4_TEARS;
    assert!(check_devil_hazards_hit_player(&state, 0.0, -13.0, 10.0, 10.0));
    state.x = 0.0;
    state.parry_timer = 0.15;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, -13.0, 10.0, 10.0));
    assert!(check_devil_parry(&mut state, -13.0));
    assert!(!state.devil.hazards[0].active);

    state.devil.hazards[0].active = true;
    state.devil.boss_state = DEVIL_STATE_P2_TRANS;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, -13.0, 10.0, 10.0));
    state.devil.boss_state = DEVIL_STATE_P4_TEARS;
    state.level_won = true;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, -13.0, 10.0, 10.0));
}

// ---------------------------------------------------------------------------
// 'Ruse of an Ooze' (Goopy Le Grande) — scene_level_slime.unity
// ---------------------------------------------------------------------------
use crate::levels::slime::*;

fn fresh_slime_state(seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

fn step_slime(s: &mut GameState, frames: usize) {
    let inp = empty_input();
    for _ in 0..frames {
        game_update(s, &inp, 1.0 / 60.0);
    }
}

#[test]
fn slime_level_initial_state() {
    let s = fresh_slime_state(7);
    assert_eq!(s.level_id, LEVEL_SLIME);
    assert_eq!(s.ground_y, SLIME_GROUND_Y);
    assert_eq!(s.enemy.hp, 1200.0); // LevelProperties.Slime Normal
    assert_eq!(s.slime.mode, MODE_SMALL);
    assert_eq!(s.slime.sub, SUB_INTRO);
    assert_eq!(s.slime.anim, A_SMALL_INTRO);
    assert_eq!(s.slime.jumps_before_punch, 3);
    assert_eq!(s.slime.tomb_attack_delay > 2.0, true);
}

#[test]
fn slime_jumps_after_the_hat_tip_intro() {
    let mut s = fresh_slime_state(11);
    // anim_level_slime_small_slime_intro dura 3.2083s: aun esta en Intro
    step_slime(&mut s, 60 * 3);
    assert_eq!(s.slime.sub, SUB_INTRO);
    // justo despues arranca el ciclo de saltos (squish en el suelo)
    step_slime(&mut s, 30);
    assert_ne!(s.slime.sub, SUB_INTRO);
    // en algun momento deja el suelo
    let mut left_ground = false;
    for _ in 0..(60 * 4) {
        step_slime(&mut s, 1);
        if s.slime.in_air {
            left_ground = true;
            break;
        }
    }
    assert!(left_ground, "el slime debe saltar tras la intro");
    assert!(s.enemy.y >= SLIME_GROUND_Y);
}

#[test]
fn slime_jump_apex_matches_level_properties() {
    // high jump Normal: v0 2350, g 6500 -> altura = v0^2 / (2g) = 424.8 px
    let mut s = fresh_slime_state(21);
    step_slime(&mut s, (60.0 * 3.25) as usize);
    let mut start_y = 0.0f32;
    let mut peak = f32::MIN;
    for _ in 0..(60 * 8) {
        step_slime(&mut s, 1);
        if s.slime.in_air {
            if start_y == 0.0 {
                start_y = s.enemy.y;
            }
            peak = peak.max(s.enemy.y);
        } else if start_y != 0.0 {
            break;
        }
    }
    assert!(start_y != 0.0, "no se detecto ningun salto");
    let rise = peak - start_y;
    assert!(rise > 150.0 && rise <= 430.0, "altura de salto fuera de rango: {rise}");
}

#[test]
fn slime_transforms_into_big_slime_below_76_percent() {
    let mut s = fresh_slime_state(3);
    crate::levels::slime::apply_damage(&mut s, 300.0); // hp 900 = 0.75
    assert_eq!(s.enemy.hp, 900.0);
    assert!(s.slime.wants_transform);
    for _ in 0..(60 * 30) {
        if s.slime.mode == MODE_BIG {
            break;
        }
        step_slime(&mut s, 1);
    }
    assert_eq!(s.slime.mode, MODE_BIG);
    assert_eq!(s.slime.jumps_before_punch, 2); // bigSlimeInitialJumpPunchCount
}

#[test]
fn slime_becomes_tombstone_below_31_percent() {
    let mut s = fresh_slime_state(5);
    crate::levels::slime::apply_damage(&mut s, 300.0);
    for _ in 0..(60 * 30) {
        if s.slime.mode == MODE_BIG {
            break;
        }
        step_slime(&mut s, 1);
    }
    assert_eq!(s.slime.mode, MODE_BIG);
    crate::levels::slime::apply_damage(&mut s, 600.0); // hp 300 = 0.25
    assert!(s.slime.sub == SUB_DYING);
    for _ in 0..(60 * 12) {
        if s.slime.mode == MODE_TOMB {
            break;
        }
        step_slime(&mut s, 1);
    }
    assert_eq!(s.slime.mode, MODE_TOMB);
    assert!(s.slime.tomb_y <= 550.0);
}

#[test]
fn slime_knockout_sets_level_won() {
    // AbstractLevelProperties.DealDamage: si la vida llega a 0 se llama WinInstantly()
    // antes de mirar los umbrales. En modo pequeno el controlador no tiene estados de
    // muerte, asi que el cuerpo conserva su animacion mientras corren las explosiones.
    let mut s = fresh_slime_state(9);
    let anim_before = s.slime.anim;
    crate::levels::slime::apply_damage(&mut s, 5000.0);
    assert_eq!(s.enemy.hp, 0.0);
    assert!(s.level_won);
    assert_eq!(s.slime.mode, MODE_SMALL);
    assert_eq!(s.slime.anim, anim_before);
    assert_ne!(s.slime.sub, SUB_DYING);
    // El KO en modo grande si reproduce GroundDeath/AirDeath y despues Death_Loop.
    let mut b = fresh_slime_state(10);
    b.slime.mode = MODE_BIG;
    b.slime.sub = SUB_SQUISH;
    crate::levels::slime::apply_damage(&mut b, 5000.0);
    assert!(b.level_won);
    assert_eq!(b.slime.anim, A_BIG_DEATH_GROUND);
    // LevelEnd.win_cr pausa el juego durante la tarjeta KO (1.125s) antes de seguir.
    step_slime(&mut b, 150);
    assert_eq!(b.slime.anim, A_BIG_DEATH_LOOP);
}

#[test]
fn slime_punch_has_no_extended_hitbox() {
    // ArmCollider de scene_level_slime.unity es un BoxCollider2D 1x1 con DamageReceiverChild:
    // es hurtbox, no DamageDealer. El punetazo no extiende el dano; solo el cuerpo.
    let mut s = fresh_slime_state(13);
    s.enemy.x = 0.0;
    s.enemy.y = SLIME_GROUND_Y;
    s.slime.mode = MODE_BIG;
    s.slime.sub = SUB_PUNCH;
    s.slime.punch_damage = true;
    s.slime.facing = -1;
    assert!(!crate::levels::slime::contact_hits_player(&s, -400.0, SLIME_GROUND_Y + 60.0, 25.0, 52.5));
    assert!(crate::levels::slime::contact_hits_player(&s, 0.0, SLIME_GROUND_Y + 120.0, 25.0, 52.5));
}

#[test]
fn slime_plays_intro_loop_during_ready_cards() {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), 23);
    let mut s = unsafe { s.assume_init() };
    assert_eq!(s.intro_state, INTRO_STATE_BATTLE);
    let inp = empty_input();
    // 2s de tarjetas: el Animator ya reproduce Intro (3.2083s)
    for _ in 0..(60 * 2) {
        game_update(&mut s, &inp, 1.0 / 60.0);
    }

    assert_eq!(s.intro_state, INTRO_STATE_BATTLE);
    assert_eq!(s.slime.sub, SUB_INTRO);
    assert_eq!(s.slime.anim, A_SMALL_INTRO);
    assert!(!s.slime.in_air);
    // Al terminar Intro pasa a Intro_Loop y el trigger Jump del nivel arranca el ciclo.
    for _ in 0..(60 * 2) {
        game_update(&mut s, &inp, 1.0 / 60.0);
    }
    assert_ne!(s.slime.anim, A_SMALL_INTRO);
    assert_ne!(s.slime.sub, SUB_INTRO);
    assert_eq!(s.enemy.y >= SLIME_GROUND_Y, true);
}

#[test]
fn slime_intro_audio_fires_once_when_the_clip_starts() {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), 29);
    let mut s = unsafe { s.assume_init() };
    let inp = empty_input();
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert!(s.slime.sfx_flags & SLIME_SFX_INTRO != 0);
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert!(s.slime.sfx_flags & SLIME_SFX_INTRO == 0);
}

#[test]
fn slime_question_mark_can_be_parried() {
    let mut s = fresh_slime_state(31);
    s.slime.sub = SUB_MORPH;
    s.slime.morph_timer = 3.0;
    s.slime.qmarks_on = true;
    s.slime.qmark_timer = 0.5;
    s.hit_stun_timer = 0.0;
    s.parry_timer = PARRY_DURATION;
    let (cx, cy) = crate::levels::slime::qmark_center(&s, 1);
    s.x = cx;
    let meter = s.super_meter;
    assert!(crate::levels::slime::try_parry_qmark(&mut s, cy));
    assert!(s.slime.qmark_gone & 0b0010 != 0);
    assert!(s.super_meter > meter);
    assert!(!crate::levels::slime::qmark_active(&s, 1));
}

#[test]
fn slime_tombstone_first_pass_uses_dust_start_then_landing_puff() {
    let mut s = fresh_slime_state(37);
    s.enemy.hp = 300.0;
    s.slime.mode = MODE_BIG;
    crate::levels::slime::body::begin_big_death(&mut s.slime);
    let mut saw_land_puff = false;
    for _ in 0..(60 * 10) {
        step_slime(&mut s, 1);
        if s.slime.land_puff_t > 0.0 {
            saw_land_puff = true;
        }
        if s.slime.mode == MODE_TOMB && s.slime.sub == TOMB_MOVE {
            break;
        }
    }
    assert_eq!(s.slime.mode, MODE_TOMB);
    assert_eq!(s.slime.sub, TOMB_MOVE);
    assert!(saw_land_puff, "el aterrizaje de la lapida debe crear la nube de polvo");
    assert!(!s.slime.tomb_first_move, "el primer barrido consume Dust_Start");
}

#[test]
fn slime_body_contact_uses_scene_colliders() {
    let mut s = fresh_slime_state(17);
    s.enemy.x = 0.0;
    s.enemy.y = SLIME_GROUND_Y;
    // slime pequeno: CircleCollider2D offset (0,75) radio 80
    let (cx, cy, r) = crate::levels::slime::hurtbox_circle(&s);
    assert_eq!((cx, cy, r), (0.0, SLIME_GROUND_Y + 75.0, 80.0));
    assert!(crate::levels::slime::contact_hits_player(&s, 0.0, SLIME_GROUND_Y + 60.0, 25.0, 52.5));
    assert!(!crate::levels::slime::contact_hits_player(&s, 0.0, SLIME_GROUND_Y + 400.0, 25.0, 52.5));
}
