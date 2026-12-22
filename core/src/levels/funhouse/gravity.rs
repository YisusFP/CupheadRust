//! Inversion de gravedad (LevelPlayerMotor.SetGravityReversed) y marco reflejado.

use super::game::game;
use super::scene_gen::{FLOORS, SWITCHES};
use crate::types::*;

/// Centro del collider en el aire respecto a los pies: el salto de SetGravityReversed es el doble (Steam
/// platforming_level_2_2 220413 f408: y 13.68 -> 102.35 con 25.33 px de avance ya en la gravedad nueva).
pub const FLIP_CENTER: f32 = 57.0;

/// SetGravityReversed(!GravityReversed), en mundo: transform.AddPosition(0, -(center.y - y) * 2).
pub fn flip(state: &mut GameState) {
    let g = game(state);
    let off = if g.reversed { -FLIP_CENTER } else { FLIP_CENTER };
    g.reversed = !g.reversed;
    state.y += 2.0 * off;
    state.grounded = false;
}

/// Huecos de balas y VFX del jugador antes de player.rs: lo que aparezca despues nacio en el marco reflejado.
#[derive(Clone, Copy, Default)]
pub struct Spawned {
    bullets: u64,
    ex: u64,
    vfx: u64,
}

pub fn snapshot(state: &GameState) -> Spawned {
    let mut s = Spawned::default();
    for (i, b) in state.bullets.iter().enumerate().take(64) {
        s.bullets |= (b.active as u64) << i;
    }
    for (i, b) in state.ex_bullets.iter().enumerate().take(64) {
        s.ex |= (b.active as u64) << i;
    }
    for (i, v) in state.vfx.iter().enumerate().take(64) {
        s.vfx |= (v.active as u64) << i;
    }
    s
}

/// Devuelve a mundo lo que player.rs creo este cuadro (PlayerWeaponManager: angulo y offset y * multiplier).
pub fn mirror_spawned(state: &mut GameState, before: Spawned) {
    for (i, b) in state.bullets.iter_mut().enumerate().take(64) {
        if b.active && before.bullets & (1 << i) == 0 {
            b.y = -b.y;
            b.vy = -b.vy;
        }
    }
    for (i, b) in state.ex_bullets.iter_mut().enumerate().take(64) {
        if b.active && before.ex & (1 << i) == 0 {
            b.y = -b.y;
            b.vy = -b.vy;
        }
    }
    for (i, v) in state.vfx.iter_mut().enumerate().take(64) {
        if v.active && before.vfx & (1 << i) == 0 {
            v.y = -v.y;
            v.vy = -v.vy;
            v.gravity = -v.gravity;
        }
    }
}

/// ParrySwitch de gravedad bajo el circulo del parry: indice en SWITCHES.
pub fn switch_at(cooldown: &[f32], x: f32, y: f32, r: f32) -> Option<usize> {
    SWITCHES.iter().enumerate().position(|(i, &(cx, cy, hw, hh, _))| {
        let (nx, ny) = (x.clamp(cx - hw, cx + hw), y.clamp(cy - hh, cy + hh));
        cooldown[i] <= 0.0 && (x - nx) * (x - nx) + (y - ny) * (y - ny) <= r * r
    })
}

/// Fuerza Ground de los MovingFloor que tocan la caja del jugador (centro en mundo, 50x105).
pub fn floor_force(x: f32, cy: f32) -> f32 {
    let mut v = 0.0;
    for &(c, speed) in FLOORS.iter() {
        let (s, co) = super::projectiles::axes(0, c.rot.to_radians());
        let (rx, ry) = (x - c.cx, cy - c.cy);
        let (lx, ly) = (rx * co + ry * s, -rx * s + ry * co);
        if lx.abs() < c.hw + 25.0 && ly.abs() < c.hh + 52.5 {
            v += speed;
        }
    }
    v
}
