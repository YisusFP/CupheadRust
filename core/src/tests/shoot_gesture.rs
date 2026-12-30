//! Gesto de disparo de Cuphead (player/animator.rs) y destellos que lo siguen en la casa y el tutorial.
use super::*;

const DT: f32 = 1.0 / 60.0;

fn is_fire(id: u8) -> bool {
    matches!(id, 5..=7 | 13..=15)
}

/// Quieto y disparando: cuadros de gesto y de espera en 420 cuadros, y cuadros con tiro.
fn stand(weapon: u8) -> (u32, u32, u32) {
    let mut s = fresh_state(42);
    crate::game_set_weapon(&mut s, weapon, WEAPON_NONE);
    let input = InputState { shoot_held: true, ..empty_input() };
    let (mut fire, mut hold, mut shots) = (0, 0, 0);
    for _ in 0..420 {
        s.hp = 3;
        s.enemy_bullets.iter_mut().for_each(|b| b.active = false);
        game_update(&mut s, &input, DT);
        fire += is_fire(s.anim_id) as u32;
        hold += (s.anim_id == 45) as u32;
        shots += (s.sfx_flags & SFX_SHOOT != 0) as u32;
    }
    (fire, hold, shots)
}

#[test]
fn slow_weapons_wait_in_the_hold_pose_between_shots() {
    for weapon in [WEAPON_BOUNCER, WEAPON_BOOMERANG] {
        let (fire, hold, shots) = stand(weapon);
        assert!(shots >= 10, "arma {weapon}: {shots} tiros");
        // 8 cuadros de gesto por tiro; el primero entra a la postura y no lo hace.
        assert!(fire.abs_diff((shots - 1) * 8) <= 8, "arma {weapon}: {fire} cuadros de gesto en {shots} tiros");
        assert!(hold > fire, "arma {weapon}: espera {hold}, gesto {fire}");
    }
}

#[test]
fn peashooter_gestures_every_other_shot() {
    let (fire, hold, shots) = stand(WEAPON_PEASHOT);
    assert!(shots > 40);
    assert!(fire.abs_diff(hold) <= 16, "gesto {fire}, espera {hold}");
}

#[test]
fn charge_waits_while_held_and_gestures_after_the_release() {
    let mut s = fresh_state(42);
    crate::game_set_weapon(&mut s, WEAPON_CHARGE, WEAPON_NONE);
    let held = InputState { shoot_held: true, ..empty_input() };
    for f in 0..90 {
        s.hp = 3;
        game_update(&mut s, &held, DT);
        assert!(f < 3 || s.anim_id == 45, "f{f}: {}", s.anim_id);
    }
    let after: Vec<u8> = (0..14)
        .map(|_| {
            game_update(&mut s, &empty_input(), DT);
            s.anim_id
        })
        .collect();
    assert_eq!(after.iter().filter(|&&id| id == 5).count(), 8, "{after:?}");
    assert_eq!(after.last(), Some(&0), "{after:?}");
}

#[test]
fn tutorial_sparks_run_with_the_player_and_stay_behind_in_a_jump() {
    let mut s: crate::intro::TutorialState = unsafe { core::mem::zeroed() };
    crate::intro::tutorial_init(&mut s, 7);
    let mut input = InputState { shoot_held: true, move_x: 1, ..empty_input() };
    let mut seen = 0;
    for f in 0..60 {
        crate::intro::tutorial_update(&mut s, &input, false, DT);
        for v in s.vfx.iter().filter(|v| v.active && v.kind == VFX_PEASHOT_MUZZLE && f > 20) {
            assert_eq!(((v.x - s.player.x).round(), (v.y - s.player.y).round()), (70.0, 46.0), "f{f}");
            seen += 1;
        }
    }
    assert!(seen > 20);
    (input.jump_pressed, input.jump_held) = (true, true);
    let mut left = 0.0f32;
    for _ in 0..12 {
        crate::intro::tutorial_update(&mut s, &input, false, DT);
        input.jump_pressed = false;
        for v in s.vfx.iter().filter(|v| v.active && v.kind == VFX_PEASHOT_MUZZLE) {
            left = left.max(s.player.y - v.y);
        }
    }
    assert!(left > 0.0, "en el aire el destello no sube con el jugador");
}
