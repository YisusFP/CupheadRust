use super::*;
use core::mem::MaybeUninit;

fn boss_state() -> GameState {
    let mut state = MaybeUninit::uninit();
    crate::game_init_devil(state.as_mut_ptr(), 42);
    unsafe { state.assume_init() }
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
    assert_eq!(
        state.devil.hazards.iter().filter(|h| h.active && h.kind == HAZ_CHIP_PIECE).count(),
        2,
    );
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

    update_ai(&mut state, 0.10);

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

    update_ai(&mut state, 0.10);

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
