//! LevelPlayerWeaponManager con GravityReversalMultiplier: de cabeza, todo sale del mismo lado de Cuphead.

use super::*;
use crate::weapons::loadout::ws_ref;

const NONE: InputState = InputState {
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

/// Colgado del techo (o de pie) en el pasillo de los canones, listo para disparar.
fn ready(reversed: bool, weapon: u8) -> GameState {
    let mut s = new_level();
    s.intro_state = INTRO_STATE_FIGHT;
    crate::game_set_weapon(&mut s, weapon, weapon);
    place(&mut s, 3000.0, if reversed { 400.0 } else { -186.0 }, reversed);
    for _ in 0..30 {
        tick(&mut s, NONE);
    }
    assert!(s.grounded, "y {}", s.y);
    s
}

fn tick(s: &mut GameState, input: InputState) {
    s.invuln_timer = 1.0;
    crate::game_update(s, &input, 1.0 / 60.0);
}

/// Primer proyectil (x, y, vy) respecto a Cuphead disparando con `aim_y` hacia arriba de la pantalla.
fn first_shot(reversed: bool, weapon: u8, aim_y: i8) -> (f32, f32, f32) {
    let mut s = ready(reversed, weapon);
    for _ in 0..40 {
        tick(&mut s, InputState { shoot_held: true, move_y: aim_y, move_x: 0, lock_held: true, ..NONE });
        if let Some(b) = s.bullets.iter().find(|b| b.active) {
            return (b.x - s.x, b.y - s.y, b.vy);
        }
        let w = ws_ref(&s);
        if let Some(b) = w.pool.shots.iter().find(|b| b.active) {
            return (b.x - s.x, b.y - s.y, b.vy);
        }
        if let Some(b) = w.boomerangs.iter().find(|b| b.active) {
            return (b.x - s.x, b.y - s.y, b.fwd.1);
        }
        if let Some(b) = w.bouncers.iter().find(|b| b.active) {
            return (b.x - s.x, b.y - s.y, b.vy);
        }
    }
    panic!("no disparo");
}

#[test]
fn shots_come_out_of_the_hand_upside_down() {
    use crate::types::*;
    for weapon in [WEAPON_PEASHOT, WEAPON_SPREAD, WEAPON_BOOMERANG, WEAPON_BOUNCER] {
        for aim in [0, 1] {
            let (x, y, vy) = first_shot(false, weapon, aim);
            let (rx, ry, rvy) = first_shot(true, weapon, -aim);
            near(rx, x, 0.01);
            near(ry, -y, 0.01);
            near(rvy, -vy, 0.01);
        }
    }
}

#[test]
fn peashot_wave_always_goes_up() {
    let mut s = ready(true, crate::types::WEAPON_PEASHOT);
    let mut ys = std::vec::Vec::new();
    while ys.len() < 4 {
        let old = s.shot_wave_idx;
        tick(&mut s, InputState { shoot_held: true, ..NONE });
        if s.shot_wave_idx != old {
            let newest = s.bullets.iter().filter(|b| b.active).min_by(|a, b| a.x.total_cmp(&b.x)).unwrap();
            ys.push(newest.y - s.y);
        }
    }
    near(ys[1] - ys[0], 20.0, 0.01);
    near(ys[2] - ys[0], 40.0, 0.01);
    near(ys[3] - ys[0], 20.0, 0.01);
}

#[test]
fn ex_leaves_below_the_ceiling() {
    let shoot = |reversed: bool| {
        let mut s = ready(reversed, crate::types::WEAPON_PEASHOT);
        s.super_meter = 10.0;
        tick(&mut s, InputState { ex_pressed: true, ..NONE });
        for _ in 0..60 {
            tick(&mut s, NONE);
            if let Some(b) = s.ex_bullets.iter().find(|b| b.active) {
                return b.y - s.y;
            }
        }
        panic!("sin EX");
    };
    near(shoot(false), 70.0, 0.01);
    near(shoot(true), -70.0, 0.01);
}
