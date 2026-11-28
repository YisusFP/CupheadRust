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

    let mut bounds = [0.0; 4];
    assert!(unsafe { devil_debug_throne_box(&state, 4, &mut bounds) });
    let [x, y, _, _] = bounds;
    assert_eq!(x, state.devil.dragon_x + super::colliders::DRAGON_OFFSETS[0].0);
    assert!(devil_boss_hit_circle(x, y, 1.0, &state));
    assert!(check_devil_hazards_hit_player(&state, x, y, 1.0, 1.0));

    update_ai(&mut state, 0.10);

    assert!(!unsafe { devil_debug_throne_box(&state, 4, &mut bounds) });
    assert_eq!(state.devil.body_anim, ANIM_DRAGON_END);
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
