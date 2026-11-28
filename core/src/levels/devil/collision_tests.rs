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
    chip.y = top + 90.0;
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
    assert_eq!(x, state.devil.dragon_x + DRAGON_COLS[0].0);
    assert!(devil_boss_hit_circle(x, y, 1.0, &state));
    assert!(check_devil_hazards_hit_player(&state, x, y, 1.0, 1.0));

    update_ai(&mut state, 0.10);

    assert!(!unsafe { devil_debug_throne_box(&state, 4, &mut bounds) });
    assert_eq!(state.devil.body_anim, ANIM_DRAGON_END);
}
