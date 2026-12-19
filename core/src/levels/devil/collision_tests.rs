use super::*;
use core::mem::MaybeUninit;

fn boss_state() -> GameState {
    let mut state = MaybeUninit::uninit();
    crate::game_init_devil(state.as_mut_ptr(), 42);
    unsafe { state.assume_init() }
}

#[test]
fn pending_tears_finishes_swooper_wave_without_starting_new_attacks() {
    for elapsed in [0, 65, 90, 140] {
        let mut s = boss_state();
        s.devil.underground = true;
        start_phase3_hands(&mut s);
        super::phase_start::begin_hands(&mut s);
        s.devil.p3_head_anim = P3_HEAD_GRIMACE;
        s.devil.swoop_spawn_timer = 0.0;
        let dt = 1.0 / 60.0;
        for _ in 0..=elapsed {
            update_ai(&mut s, dt);
        }
        assert!(s.devil.whince_active);
        s.enemy.hp = DEVIL_P3_END_HP;
        s.devil.hand_shot_timer = 0.0;
        s.devil.swoop_spawn_timer = 0.0;
        for _ in 0..360 {
            update_ai(&mut s, dt);
            if s.devil.boss_state == DEVIL_STATE_P4_TEARS {
                break;
            }
            assert_eq!(s.devil.hand_shot_timer, 0.0);
            assert_eq!(s.devil.swoop_spawn_timer, 0.0);
        }
        assert_eq!(s.devil.boss_state, DEVIL_STATE_P4_TEARS, "wave tick {elapsed}");
    }
}

#[test]
fn falling_chip_breaks_when_its_damage_box_reaches_the_deck() {
    let mut state = boss_state();
    state.devil.underground = true;
    state.devil.boss_state = DEVIL_STATE_P2_GIANT;
    state.devil.chip_timer = 10.0;
    let top = state.devil.plats[2].y + PLAT_TOP_OFF;
    let chip = &mut state.devil.hazards[0];
    chip.active = true;
    chip.kind = HAZ_CHIP;
    chip.origin_x = 2.0;
    chip.x = PLAT_X[2];
    chip.y = top + 88.0; // el fondo de la caja (offset -64.1, medio alto 21.8) queda 2 px sobre la cubierta
    chip.vy = -215.0;

    update_p3_chips_and_hazards(&mut state, 1.0 / 60.0);

    assert!(state.devil.hazards.iter().all(|h| !h.active || h.kind != HAZ_CHIP));
    assert_eq!(state.devil.hazards.iter().filter(|h| h.active && h.kind == HAZ_CHIP_PIECE).count(), 4);
}

#[test]
fn dragon_boxes_keep_the_render_origin_until_the_attack_clip_ends() {
    let mut state = boss_state();
    state.devil.boss_state = DEVIL_STATE_DRAGON;
    state.devil.body_anim = ANIM_DRAGON_MID_L;
    state.devil.sub_phase = 2;
    state.devil.dragon_left = true;
    state.devil.dragon_state = 2;
    state.devil.dragon_timer = 3.90;
    state.devil.dragon_x = -150.0;
    state.devil.dragon_y = -113.0;

    update_ai(&mut state, 0.13);

    // Cabeza (ultima caja) del fotograma que se dibuja, relativa a dragon_x/y.
    let frame = ((state.devil.dragon_timer * 24.0) as usize).min(97);
    let (hx, hy, _, _, _) = super::dragon_obb::DRAGON_OBB[frame][DRAGON_BOX_COUNT - 1];
    let mut corners = [0.0; 8];
    assert!(unsafe { devil_debug_dragon_obb(&state, (DRAGON_BOX_COUNT - 1) as u32, &mut corners) });
    let cx = (corners[0] + corners[4]) * 0.5;
    let cy = (corners[1] + corners[5]) * 0.5;
    assert!((cx - (state.devil.dragon_x + hx)).abs() < 0.01);
    assert!((cy - (state.devil.dragon_y + hy)).abs() < 0.01);
    assert!(devil_boss_hit_circle(cx, cy, 1.0, &state));
    assert!(check_devil_hazards_hit_player(&state, cx, cy, 1.0, 1.0));

    update_ai(&mut state, 0.13);

    assert!(!unsafe { devil_debug_dragon_obb(&state, (DRAGON_BOX_COUNT - 1) as u32, &mut corners) });
    assert_eq!(state.devil.body_anim, ANIM_DRAGON_END);
}

#[test]
fn dragon_boxes_follow_the_body_from_frame_to_frame() {
    // En el original las cajas son hijas animadas: cambian de lugar y giro con cada fotograma del cuerpo.
    let mut state = boss_state();
    state.devil.dragon_state = 1;
    state.devil.dragon_left = true;
    state.devil.dragon_x = 0.0;
    state.devil.dragon_y = -113.0;
    state.devil.dragon_timer = 0.0;
    let a = super::tables::dragon_obb(&state.devil, 3).unwrap();
    state.devil.dragon_timer = 30.0 / 24.0;
    let b = super::tables::dragon_obb(&state.devil, 3).unwrap();
    assert!((a.x - b.x).abs() + (a.y - b.y).abs() > 20.0 || (a.s - b.s).abs() > 0.2);
    assert!(DRAGON_BOX_COUNT == super::dragon_obb::DRAGON_OBB[0].len());

    // Entrando por la derecha, el sprite se voltea y las cajas son su espejo.
    state.devil.dragon_left = false;
    let m = super::tables::dragon_obb(&state.devil, 3).unwrap();
    assert!((m.x + b.x).abs() < 0.01 && (m.y - b.y).abs() < 0.01 && (m.s + b.s).abs() < 0.001);
}

#[test]
fn rotated_dragon_box_misses_a_player_inside_its_aabb_corner() {
    let b = super::tables::Obb { x: 0.0, y: 0.0, hw: 200.0, hh: 30.0, c: 0.7071, s: 0.7071 };
    assert!(b.hits_aabb(0.0, 0.0, 10.0, 10.0));
    assert!(b.hits_aabb(100.0, 100.0, 10.0, 10.0));
    // Esquina de la caja alineada que la contiene, lejos de la diagonal: antes contaba como golpe.
    assert!(!b.hits_aabb(120.0, -120.0, 10.0, 10.0));
    assert!(!b.hits_circle(120.0, -120.0, 10.0));
    assert!(b.hits_circle(-100.0, -100.0, 5.0));
}

#[test]
fn death_skeleton_hurts_the_player_but_takes_no_shots() {
    let mut state = boss_state();
    state.enemy.hp = DEVIL_P1_END_HP;
    start_phase1_defeat(&mut state);
    state.devil.death_timer = 72.0 / 24.0; // agachado frente al trono
    let (x, y, _, _) = super::skeleton::skeleton_box(&state.devil).expect("esqueleto activo");
    assert!(check_devil_hazards_hit_player(&state, x, y, 20.0, 40.0));
    assert!(!devil_boss_hit_circle(x, y, 10.0, &state));
    assert!(!devil_boss_vuln(&state));
    let mut b = [0.0; 4];
    assert!(unsafe { devil_debug_throne_box(&state, THRONE_SKELETON_BOX as u32, &mut b) });

    // Antes de caer al piso y una vez abierto el foso, no hay caja.
    state.devil.death_timer = 2.0;
    assert!(super::skeleton::skeleton_box(&state.devil).is_none());
    state.devil.death_timer = 3.7;
    state.devil.hole_open = true;
    assert!(super::skeleton::skeleton_box(&state.devil).is_none());
}

#[test]
fn next_attack_waits_for_the_end_of_the_idle_loop() {
    // Idle -> ataque tiene Has Exit Time: aunque el codigo ya este listo, el clip arranca a los 1.5 s de Idle
    let mut s = boss_state();
    s.devil.boss_state = DEVIL_STATE_IDLE;
    s.devil.hesitate_timer = 0.0;
    s.enemy.anim_time = 0.0;
    let dt = 1.0 / 60.0;
    let mut started_at = -1.0;
    for i in 0..200 {
        update_ai(&mut s, dt);
        if s.devil.boss_state != DEVIL_STATE_IDLE {
            started_at = (i + 1) as f32 * dt;
            break;
        }
    }
    assert!((started_at - 1.5).abs() < 0.03, "empezo a {}", started_at);
}

#[test]
fn intro_plays_the_pupils_then_intro_and_reaches_idle_after_about_3_5_seconds() {
    let mut s = boss_state();
    assert_eq!(s.devil.boss_state, DEVIL_STATE_INTRO);
    let dt = 1.0 / 60.0;
    let mut saw_pupils = false;
    let mut idle_at = -1.0;
    for i in 0..400 {
        step_devil_intro(&mut s, 0.0, 0.0, dt);
        saw_pupils |= s.devil.body_anim == ANIM_INTRO_PUPILS;
        if s.devil.boss_state == DEVIL_STATE_IDLE {
            idle_at = (i + 1) as f32 * dt;
            break;
        }
    }
    assert!(saw_pupils);
    assert!((idle_at - 3.458).abs() < 0.03, "idle a {}", idle_at);
}

#[test]
fn bomb_always_exits_outward_from_active_ear_regardless_of_rng() {
    for &on_left in &[true, false] {
        for seed in [1u32, 2, 3, 7, 42, 99, 1337, 0xCAFEBABE] {
            let mut s = boss_state();
            s.rng = seed;
            s.devil.underground = true;
            s.devil.boss_state = DEVIL_STATE_P2_GIANT;
            s.devil.sub_phase = 1;
            s.devil.bomb_on_left = on_left;
            s.devil.p3_head_anim = if on_left { P3_HEAD_BOMB_L } else { P3_HEAD_BOMB_R };
            s.devil.hesitate_timer = 10.0;
            let expected_start_x = if on_left { -25.0 } else { -45.0 };
            let expected_end_x = if on_left { expected_start_x + 300.0 } else { expected_start_x - 300.0 };

            let dt = 1.0 / 60.0;
            for _ in 0..160 {
                update_ai(&mut s, dt);
                if let Some(h) = s.devil.hazards.iter().find(|h| h.active && h.kind == HAZ_BOMB)
                    && (h.sub_state & 0x01) != 0
                {
                    assert!(
                        (h.origin_x - expected_end_x).abs() < 1e-3,
                        "on_left={on_left} seed={seed}: origin_x={} expected={expected_end_x}",
                        h.origin_x
                    );
                    break;
                }
            }
        }
    }
}

#[test]
fn hands_release_positions_fat_demon_collider_and_bullet_root_1_to_1() {
    let mut s = boss_state();
    s.devil.underground = true;
    start_phase3_hands(&mut s);
    super::phase_start::begin_hands(&mut s); // hands_cr ya termino de esperar (waitingForTransform)
    s.devil.p3_head_anim = P3_HEAD_GRIMACE;
    s.devil.hands[0].timer = 0.01;
    s.devil.hands[1].timer = 0.01;

    let dt = 1.0 / 60.0;
    // Step 1.0s move_in_cr + 0.05s into release
    for _ in 0..64 {
        update_ai(&mut s, dt);
    }
    let h0 = s.devil.hands[0];
    let h1 = s.devil.hands[1];
    assert_eq!(h0.state_id, 2);
    assert_eq!(h0.demon_anim, P3_FAT_TRANS);
    assert!((hands::hand_demon_x(0, h0.x) - (-693.0)).abs() < 1e-2);
    assert!((hands::hand_demon_x(1, h1.x) - 693.0).abs() < 1e-2);
    let (c0x, c0y) = hands::hand_collider_center(0, &h0);
    let (c1x, c1y) = hands::hand_collider_center(1, &h1);
    assert!((c0x - (-669.9)).abs() < 1e-2);
    assert!((c1x - 669.9).abs() < 1e-2);
    assert!((c0y - (h0.demon_y - 42.03)).abs() < 1e-2);
    assert!((c1y - (h1.demon_y - 42.03)).abs() < 1e-2);

    // Step until sliding in state 3 and firing skull
    for _ in 0..120 {
        update_ai(&mut s, dt);
    }
    let h0 = s.devil.hands[0];
    assert_eq!(h0.state_id, 3);
    assert!(h0.demon_y >= hands::DEMON_BOTTOM_Y - 6.5 && h0.demon_y <= hands::DEMON_TOP_Y + 0.5);

    s.devil.hands[0].demon_anim = P3_FAT_ATK;
    s.devil.hands[0].anim_time = 0.24;
    update_ai(&mut s, dt);
    let skull = s.devil.hazards.iter().find(|h| h.active && h.kind == HAZ_SKULL).unwrap();
    assert!((skull.x - (-389.0)).abs() < 1e-2, "skull.x={}", skull.x);
    assert!((skull.y - (s.devil.hands[0].demon_y + 28.0)).abs() < 5.0);
}

#[test]
fn cry_loops_sfx_and_tears_keep_falling_after_final_knockout() {
    let mut s = boss_state();
    s.devil.underground = true;
    start_phase4_tears(&mut s);
    s.devil.p3_head_anim = P3_HEAD_CRY;
    s.enemy.anim_time = 64.0 / 24.0;
    s.devil.tear_timer = 0.0;
    s.devil.sfx_p3_flags = 0;

    let dt = 1.0 / 60.0;
    update_ai(&mut s, dt); // spawns tear
    assert!(s.devil.hazards.iter().any(|h| h.active && h.kind == HAZ_TEAR));

    // Advance past 65/24 loop boundary
    s.devil.sfx_p3_flags = 0;
    for _ in 0..4 {
        update_ai(&mut s, dt);
    }
    assert_ne!(s.devil.sfx_p3_flags & DEVIL_P3_SFX_CRY, 0);

    let y_before = s.devil.hazards.iter().find(|h| h.active && h.kind == HAZ_TEAR).unwrap().y;
    on_final_knockout(&mut s);
    assert!(s.level_won);
    let tear_after_ko = s.devil.hazards.iter().find(|h| h.active && h.kind == HAZ_TEAR).unwrap();
    assert!((tear_after_ko.y - y_before).abs() < 1e-3);

    step_devil_win_explosions(&mut s, 0.5);
    let y_falling = s.devil.hazards.iter().find(|h| h.active && h.kind == HAZ_TEAR).unwrap().y;
    assert!(y_falling < y_before - 200.0);
}

#[test]
fn devil_camera_uses_level_and_camera_bounds_separately() {
    let mut s = boss_state();
    s.devil.underground = true;
    s.devil.cam_zoom = 0.811;
    for x in [-932.0, 0.0, 932.0] {
        s.x = x;
        crate::vfx::update_camera(&mut s, 0.2);
        assert!((s.cam_x - x / 932.0 * 180.96).abs() < 0.001);
    }
}

#[test]
fn tear_cadence_starts_four_ticks_after_cry_then_alternates_each_second() {
    let mut s = boss_state();
    s.devil.underground = true;
    start_phase4_tears(&mut s);
    s.devil.p3_head_anim = P3_HEAD_CRY_START;
    s.enemy.anim_time = 65.0 / 24.0;
    let mut drops = Vec::new();
    for tick in 0..126 {
        update_ai(&mut s, 1.0 / 60.0);
        for h in &mut s.devil.hazards {
            if h.active && h.kind == HAZ_TEAR {
                drops.push((tick, h.x < 0.0));
                h.active = false;
            }
        }
    }
    assert_eq!(drops, [(4,true),(64,false),(124,true)]);
}
