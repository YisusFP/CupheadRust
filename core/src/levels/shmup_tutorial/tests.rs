use super::*;
use core::mem::MaybeUninit;

#[test]
fn shmup_tutorial_parry_switch_and_exit() {
    let dt = 1.0 / 60.0;
    let idle = InputState {
        move_x: 0,
        jump_pressed: false,
        jump_held: false,
        dash_pressed: false,
        move_y: 0,
        lock_held: false,
        shoot_held: false,
        ex_pressed: false,
        dash_held: false,
    };
    let mut s = Box::new(MaybeUninit::<GameState>::zeroed());
    crate::game_init_shmup_tutorial(s.as_mut_ptr(), 3);
    let s = unsafe { s.assume_init_mut() };
    assert_eq!(s.intro_state, INTRO_STATE_FIGHT);
    crate::game_set_plane_bomb(s, 1);

    // Switch weapon to bomb
    assert_eq!(crate::game_plane_weapon(s), 0);
    crate::game_switch_weapon(s);
    crate::game_update(s, &idle, dt);
    assert_eq!(game_ref(s).plane.weapons.current, 1);
    assert_eq!(crate::game_plane_weapon(s), 0x101, "un cambio, a bombas");

    // Parry ping-pong: starts with target 0 active and swaps 0 <-> 1
    assert!(game_ref(s).targets[0].active && !game_ref(s).targets[1].active);
    game(s).plane.spawn(PARRY_POS[0].0, PARRY_POS[0].1);
    let mut jp = idle;
    jp.jump_pressed = true;
    crate::game_update(s, &jp, dt);
    assert!((s.super_meter - EX_COST).abs() < 1e-3);
    assert!(!game_ref(s).targets[0].active && game_ref(s).targets[1].active);

    // Wait parry cooldown (0.3s -> ~25 frames), then parry target 1 back to target 0
    for _ in 0..25 {
        crate::game_update(s, &idle, dt);
    }
    game(s).plane.spawn(PARRY_POS[1].0, PARRY_POS[1].1);
    crate::game_update(s, &jp, dt);
    assert!(game_ref(s).targets[0].active && !game_ref(s).targets[1].active);

    // Trigger exit sign
    game(s).plane.spawn(EXIT_POS.0, EXIT_POS.1);
    crate::game_update(s, &jp, dt);
    assert!(game_ref(s).exit_triggered);
    for _ in 0..65 {
        crate::game_update(s, &idle, dt);
    }
    assert!(s.level_won);
}
