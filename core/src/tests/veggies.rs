// The Root Pack: Papa, Cebolla, Rabano, Zanahoria, intro y puntuacion.
use super::*;
use core::mem::MaybeUninit;

#[test]
fn boss_invulnerable_during_intro() {
    let mut s = fresh_state(42);
    assert_eq!(s.enemy.anim_id, 4);
    s.bullets[0] = Bullet { active: true, x: s.enemy.x, y: s.enemy.y, vx: 0.0, vy: 0.0 };
    let inp = empty_input();
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert_eq!(s.enemy.hp, s.enemy.max_hp);
}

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
fn boss_death_explosion_vfx_is_centered_on_the_potato() {
    // LevelBossDeathExploder.GetRandomPoint(): raiz (245,-90) + offset (178.67,72.29)
    // => las explosiones deben caer sobre el cuerpo de la papa, no a su izquierda.
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(21);
    s.enemy.anim_id = 0;
    s.enemy.hp = 1.0;
    s.bullets[0] = Bullet { active: true, x: s.enemy.x, y: s.enemy.y, vx: 0.0, vy: 0.0 };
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
    s.bullets[0] = Bullet { active: true, x: s.enemy.x, y: s.enemy.y, vx: 0.0, vy: 0.0 };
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
    s.enemy_bullets[0] = EnemyBullet {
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

fn kill_potato_and_wait_next_phase(s: &mut GameState) {
    let dt = 1.0 / 60.0;
    game_update(s, &empty_input(), dt);
    s.enemy.anim_id = 0;
    s.enemy.anim_time = 0.0;
    s.enemy.hp = 1.0;
    s.bullets[0] = Bullet { active: true, x: s.enemy.x, y: s.enemy.y, vx: 0.0, vy: 0.0 };
    for _ in 0..400 {
        game_update(s, &empty_input(), dt);
        if s.enemy.phase != 0 {
            break;
        }
    }
}

#[test]
fn difficulty_defaults_to_regular_and_is_clamped() {
    let mut s = fresh_state(5);
    assert_eq!(s.difficulty, DIFF_NORMAL);
    game_set_difficulty(&mut s, 7);
    assert_eq!(s.difficulty, DIFF_HARD);
    game_set_difficulty(&mut s, DIFF_EASY);
    assert_eq!(s.difficulty, DIFF_EASY);
}

#[test]
fn simple_skips_onion_and_goes_from_potato_to_carrot() {
    let mut s = fresh_state(21);
    game_set_difficulty(&mut s, DIFF_EASY);
    kill_potato_and_wait_next_phase(&mut s);
    assert_eq!(s.enemy.phase, 2);
    assert_eq!(s.enemy.anim_id, 4);
    assert!(!s.veggies.radish.active);
}

#[test]
fn regular_still_goes_from_potato_to_onion() {
    let mut s = fresh_state(21);
    kill_potato_and_wait_next_phase(&mut s);
    assert_eq!(s.enemy.phase, 1);
}
