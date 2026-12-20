// The Root Pack: intro, muerte del jefe y puntuacion
// Extraido de tests/veggies.rs (sin cambios).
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
    // MeterScoreTracker.cs: super_used sube al conectar dano, no al disparar el EX.
    assert_eq!(s.super_used, 0);
    assert!(s.fight_time > 0.25);
    assert!(s.vfx.iter().any(|v| v.active && (v.kind == VFX_EX_CHARGE || v.kind == VFX_EX_DUST)));
    // Ahora el EX conectado al jefe incrementa super_used en 1.
    s.enemy.alive = true;
    s.enemy.phase = 0;
    s.enemy.anim_id = 0;
    s.enemy.x = s.x + 120.0;
    s.enemy.y = GROUND_Y;
    s.enemy.hp = 360.0;
    s.super_meter = EX_COST;
    game_update(&mut s, &inp, dt);
    for _ in 0..30 {
        game_update(&mut s, &empty_input(), dt);
    }
    assert_eq!(s.super_used, 1);

    // Muerte al recibir dano con 1 HP durante fase Cebolla (mitad de HP)
    s.hp = 1;
    s.invuln_timer = 0.0;
    s.enemy.phase = 1;
    s.enemy.hp = 200.0;
    s.enemy_bullets[1] = EnemyBullet {
        scale_pct: 0,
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
