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

    // A los 1.5s sigue en el intro (sprite nulo + primer estiron) y no ataca
    for _ in 0..90 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.enemy.anim_id, 4);
    assert!(!s.veggies.bg_carrots.iter().any(|b| b.active));

    // Recien al terminar anim_level_veggies_carrot_in (1.9583s) arranca la pelea
    for _ in 0..40 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.enemy.anim_id, 0);
    assert!(s.veggies.bg_carrots.iter().any(|b| b.active));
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
