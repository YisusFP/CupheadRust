use super::*;
use crate::weapons::{
    self,
    loadout::{ws, ws_ref},
};
const DT: f32 = 1.0 / 60.0;

#[test]
fn steam_180133_locked_turn_frame_155() {
    let mut s = fresh_state(42);
    s.weapon_primary = WEAPON_SPREAD;
    s.x = -180.66672;
    s.y = -249.99686;
    s.facing = 1;
    s.aim_x = 1;
    s.aim_y = 1;
    s.locked = true;
    s.grounded = true;
    ws(&mut s).prev_facing = -1;
    weapons::update_loadout(&mut s, DT);
    ws(&mut s).fire_ready = true;
    ws(&mut s).firing_latched = true;
    let mut input = empty_input();
    input.shoot_held = true;
    weapons::try_shoot(&mut s, &input, DT);
    let b = ws_ref(&s).pool.shots.iter().find(|b| b.active && b.destroy_distance == 375.).unwrap();
    assert!((b.x + b.vx * DT + 136.18323).abs() < 0.01);
    assert!((b.y + b.vy * DT + 116.48035).abs() < 0.01);
}

#[test]
fn spread_pose_and_flash() {
    for side in [-1i8, 1] {
        for (running, grounded, crouch, lock, ax, ay, dx, dy) in [
            (true, true, false, false, side, 0, 70., 46.),
            (true, true, false, false, side, 1, 73., 107.),
            (false, true, false, false, side, 0, 78., 64.),
            (true, true, false, true, 0, 1, 27., 158.),
            (true, true, true, false, side, 0, 102., 24.),
            (true, false, false, false, side, 0, 78., 64.),
            (true, false, false, false, side, 1, 71., 107.),
            (true, false, false, false, side, -1, 71., 20.),
            (true, false, false, false, 0, -1, 0., -11.),
        ] {
            let mut s = fresh_state(42);
            s.weapon_primary = WEAPON_SPREAD;
            s.x = 100.;
            s.y = 50.;
            s.facing = side;
            s.aim_x = ax;
            s.aim_y = ay;
            s.ducking = crouch;
            s.locked = lock;
            s.grounded = grounded;
            ws(&mut s).cur_running = running;
            ws(&mut s).prev_facing = side;
            weapons::update_loadout(&mut s, DT);
            ws(&mut s).fire_ready = true;
            ws(&mut s).firing_latched = true;
            let mut inp = empty_input();
            inp.move_x = if running { side } else { 0 };
            inp.shoot_held = true;
            weapons::try_shoot(&mut s, &inp, DT);
            let w = ws_ref(&s);
            let flash = w.fx.iter().find(|v| v.kind == weapons::fx::FX_MUZZLE_SPREAD).unwrap();
            assert_eq!((flash.x, flash.y), (100. + dx * side as f32, 50. + dy));
            let shots: Vec<_> = w.pool.shots.iter().filter(|b| b.active).collect();
            assert_eq!(shots.len(), 5);
            assert!(shots.iter().all(|b| (b.x, b.y) == (flash.x, flash.y)));
        }
    }
}

#[test]
fn running_turns_use_current_muzzle_and_latched_aim() {
    for side in [-1, 1] {
        for weapon in [WEAPON_SPREAD, WEAPON_PEASHOT] {
            let mut checked = 0;
            for turn in 4..26 {
                let mut s = fresh_state(42);
                s.weapon_primary = weapon;
                let mut i = empty_input();
                i.shoot_held = true;
                for n in 0..30 {
                    i.move_x = if n < turn { side } else { -side };
                    // Steam 180758 f6129: mano a la derecha, proyectil a 180 grados.
                    let aim = ws_ref(&s).prev_facing as f32;
                    let wave = s.shot_wave_idx;
                    game_update(&mut s, &i, DT);
                    let w = ws_ref(&s);
                    for b in w.pool.shots.iter().filter(|b| b.active && b.start_x == b.x && b.start_y == b.y) {
                        let offset = if w.prev_running { 70. } else { 78. };
                        assert_eq!(b.x, w.frame_start.0 + w.prev_facing as f32 * offset);
                        assert!(b.vx * aim > 0.);
                        checked += 1;
                    }
                    if weapon == WEAPON_PEASHOT && wave != s.shot_wave_idx {
                        let x = w.frame_start.0 + w.prev_facing as f32 * if w.prev_running { 70. } else { 78. };
                        assert!(s.bullets.iter().any(|b| b.active && b.x == x && b.vx * aim > 0.));
                        checked += 1;
                    }
                }
            }
            assert!(checked > 22);
        }
    }
}

#[test]
fn flashes_follow_running_then_detach_on_turn_or_jump() {
    use crate::weapons::fx::*;
    for weapon in [WEAPON_SPREAD, WEAPON_PEASHOT, WEAPON_BOUNCER, WEAPON_HOMING, WEAPON_BOOMERANG] {
        for side in [-1, 1] {
            let mut s = fresh_state(42);
            s.weapon_primary = weapon;
            let mut input = empty_input();
            input.move_x = side;
            input.shoot_held = true;
            let pos = |s: &GameState| {
                if weapon == WEAPON_PEASHOT {
                    s.vfx.iter().find(|f| f.active && f.kind == VFX_PEASHOT_MUZZLE).map(|f| (f.x, f.y))
                } else {
                    ws_ref(s).fx.iter().find(|f| f.kind == muzzle_kind(weapon)).map(|f| (f.x, f.y))
                }
            };
            for _ in 0..30 {
                game_update(&mut s, &input, DT);
                if pos(&s).is_some() {
                    break;
                }
            }
            let (x, y) = pos(&s).unwrap();
            let before = (s.x, s.y);
            game_update(&mut s, &input, DT);
            let (x2, y2) = pos(&s).unwrap();
            assert!((x2 - x - (s.x - before.0)).abs() < 0.001);
            assert!((y2 - y - (s.y - before.1)).abs() < 0.001);
            let from = (s.x, s.y);
            if side < 0 {
                s.grounded = false;
            } else {
                s.facing = -s.facing;
            }
            follow_sparks(&mut s, from);
            let anchor = pos(&s).unwrap();
            s.x += 20.;
            s.y += 6.;
            s.grounded = true;
            follow_sparks(&mut s, from);
            assert_eq!(pos(&s).unwrap(), anchor);
        }
    }
}

#[test]
fn straight_down_flash_is_in_front_and_detached() {
    use crate::weapons::fx::*;
    let mut s = fresh_state(42);
    let w = ws(&mut s);
    w.prev_aim_x = 0;
    w.prev_aim_y = -1;
    w.prev_ducking = false;
    w.prev_grounded = true;
    assert_ne!(spark_flags(w) & FRONT, 0);
    for kind in FX_MUZZLE_SPREAD..=FX_MUZZLE_BOOMERANG {
        push(&mut s, kind, 10., 20., -90.);
    }
    let from = (s.x, s.y);
    s.x += 40.;
    follow_sparks(&mut s, from);
    for f in &ws_ref(&s).fx[..5] {
        assert_eq!((f.x, f.y), (10., 20.));
        assert_ne!(f.spark & FRONT, 0);
    }
}
