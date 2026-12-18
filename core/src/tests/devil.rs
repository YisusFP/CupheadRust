// The Devil (Normal, cuatro fases).
use super::*;
use core::mem::MaybeUninit;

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
    s.devil.pitchfork_idx = 2; // -> avanza a 0 ('4' FourFlameBouncer)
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
    s.devil.pitchfork_idx = 3; // -> avanza a 0 ('5' FiveFlameSpinner)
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
    assert!(s.enemy.hp < DEVIL_P1_END_HP);
    // Death_Start empieza al terminar la vuelta de Idle (Has Exit Time), como mucho 1.5 s despues
    let mut death_sfx = false;
    for _ in 0..100 {
        if s.devil.boss_state == DEVIL_STATE_END_P1 {
            break;
        }
        game_update(&mut s, &empty_input(), dt);
        death_sfx |= s.devil.sfx_flags & DEVIL_SFX_P1_DEATH != 0;
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_END_P1);
    assert!(death_sfx || s.devil.sfx_flags & DEVIL_SFX_P1_DEATH != 0);

    for _ in 0..250 {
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

    // Transicion (phase_1_end_trans): la cabeza sube en Idle; a t=3 ZoomOut deja al jugador en
    // Phase2P1Spawn con Intro_Scared; a t=4.3 la cabeza empieza (Fase 2).
    assert_eq!(s.devil.p3_head_anim, P3_HEAD_IDLE);
    for _ in 0..200 {
        game_update(&mut s, &empty_input(), dt);
        if s.devil.underground {
            break;
        }
    }
    assert!(s.devil.underground);
    assert!((s.devil.trans_timer - TR_ZOOM_AT).abs() <= dt);
    assert_eq!((s.x, s.anim_id), (-363.0, PLAYER_ANIM_SCARED));
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P2_TRANS);
    let mut right = empty_input();
    right.move_x = 1;
    for _ in 0..60 {
        game_update(&mut s, &right, dt); // sin control durante Intro_Scared
    }
    assert_eq!(s.x, -363.0);
    assert!(s.devil.cam_zoom < 0.82);
    for _ in 0..30 {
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
    let mut eye = [0.0; 4];
    assert!(unsafe { crate::levels::devil::devil_debug_giant_box(&s, 0, &mut eye) });
    s.bullets[0] = Bullet { active: true, x: eye[0], y: eye[1], vx: 0.0, vy: 0.0 };
    // OnTransA sale de Idle al final de su vuelta (20/24 s); hands_cr espera el hesitate de eye_cr (<= 8 s) y
    // a que no suba ninguna plataforma antes de HandsPhaseExit.Lower.
    for _ in 0..60 {
        game_update(&mut s, &empty_input(), dt);
        if s.devil.boss_state == DEVIL_STATE_P3_HANDS {
            break;
        }
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P3_HANDS);
    for _ in 0..600 {
        if s.devil.plats[0].state_id >= 4 {
            break;
        }
        game_update(&mut s, &empty_input(), dt);
    }
    assert!(s.devil.plats[0].state_id >= 4 && s.devil.plats[4].state_id >= 4);
    assert!(s.devil.plats[1].state_id < 4 && s.devil.plats[2].state_id < 4 && s.devil.plats[3].state_id < 4);

    // 8. Fase 3 -> Fase 4 (<= 190 HP: plataformas 1 y 3 se hunden, queda solo plataforma central 2 y llora lagrimas rosas)
    s.enemy.hp = 192.0;
    let mut eye = [0.0; 4];
    assert!(unsafe { crate::levels::devil::devil_debug_giant_box(&s, 0, &mut eye) });
    s.bullets[0] = Bullet { active: true, x: eye[0], y: eye[1], vx: 0.0, vy: 0.0 };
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
    let mut eye = [0.0; 4];
    assert!(unsafe { crate::levels::devil::devil_debug_giant_box(&s, 0, &mut eye) });
    s.bullets[0] = Bullet { active: true, x: eye[0], y: eye[1], vx: 0.0, vy: 0.0 };
    for _ in 0..170 {
        game_update(&mut s, &empty_input(), dt);
        if s.level_won {
            break;
        }
    }
    assert!(s.level_won);
    assert_ne!(s.sfx_flags & SFX_KNOCKOUT, 0);
}
