//! Inversion de gravedad (LevelPlayerMotor.SetGravityReversed) y marco reflejado.

use super::game::game;
use super::scene_gen::{FLOORS, SWITCHES};
use crate::types::*;
use crate::weapons::loadout::{ws, ws_ref};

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

/// Huecos de proyectiles y VFX del jugador antes de player.rs: lo que aparezca despues nacio en el marco reflejado.
#[derive(Clone, Copy, Default)]
pub struct Spawned {
    bullets: u64,
    pool: u64,
    vfx: u64,
    bouncers: u32,
    boomerangs: u32,
    homings: u32,
    fx: u32,
}

fn bits<T>(list: &[T], on: impl Fn(&T) -> bool) -> u64 {
    list.iter().take(64).enumerate().fold(0, |m, (i, v)| m | (on(v) as u64) << i)
}

pub fn snapshot(state: &GameState) -> Spawned {
    let w = ws_ref(state);
    Spawned {
        bullets: bits(&state.bullets, |b| b.active),
        pool: bits(&w.pool.shots, |s| s.active),
        vfx: bits(&state.vfx, |v| v.active),
        bouncers: bits(&w.bouncers, |s| s.active) as u32,
        boomerangs: bits(&w.boomerangs, |s| s.active) as u32,
        homings: bits(&w.homings, |s| s.active) as u32,
        fx: bits(&w.fx, |f| f.kind != 0) as u32,
    }
}

/// GetBulletPosition sale de la posicion al empezar el cuadro: tambien al marco reflejado.
pub fn mirror_muzzle(state: &mut GameState) {
    let start = &mut ws(state).frame_start;
    start.1 = -start.1;
}

/// WeaponPeashot.yPositions: AddPosition(0, y) es siempre hacia arriba, tambien colgado del techo.
const WAVE_Y: [f32; 4] = [0.0, 20.0, 40.0, 20.0];

/// Devuelve a mundo lo que player.rs creo este cuadro (LevelPlayerWeaponManager: angulo y offset y * multiplier).
pub fn mirror_spawned(state: &mut GameState, before: Spawned) {
    let wave = WAVE_Y[(state.shot_wave_idx.wrapping_sub(1) % 4) as usize];
    for (_, b) in state.bullets.iter_mut().enumerate().filter(|(i, b)| b.active && before.bullets >> i & 1 == 0) {
        b.y = 2.0 * wave - b.y;
        b.vy = -b.vy;
    }
    for (_, v) in state.vfx.iter_mut().enumerate().filter(|(i, v)| v.active && before.vfx >> i & 1 == 0) {
        v.y = -v.y;
        v.vy = -v.vy;
        v.gravity = -v.gravity;
    }
    let world_y = state.y;
    let w = ws(state);
    for (_, s) in w.pool.shots.iter_mut().enumerate().filter(|(i, s)| s.active && before.pool >> i & 1 == 0) {
        s.y = -s.y;
        s.vy = -s.vy;
        s.start_y = -s.start_y;
    }
    for (_, s) in w.bouncers.iter_mut().enumerate().filter(|(i, s)| s.active && before.bouncers >> i & 1 == 0) {
        s.y = -s.y;
        s.vy = -s.vy;
    }
    for (_, s) in w.boomerangs.iter_mut().enumerate().filter(|(i, s)| s.active && before.boomerangs >> i & 1 == 0) {
        s.y = -s.y;
        s.seg_start.1 = -s.seg_start.1;
        s.origin.1 = -s.origin.1;
        s.fwd.1 = -s.fwd.1;
        // transform.up gira con el angulo nuevo, no se refleja
        s.lat.0 = -s.lat.0;
    }
    for (_, s) in w.homings.iter_mut().enumerate().filter(|(i, s)| s.active && before.homings >> i & 1 == 0) {
        s.y = -s.y;
        s.rotation = -s.rotation;
    }
    for (_, f) in w.fx.iter_mut().enumerate().filter(|(i, f)| f.kind != 0 && before.fx >> i & 1 == 0) {
        f.y = -f.y;
        f.rot = -f.rot;
    }
    if w.super_state == 1 && w.super_t == 0.0 {
        // AbstractPlayerSuper copia localScale.y: el centro del rayo queda por debajo. `hits.rs` lo pone por encima.
        w.super_y = world_y - 2.0 * SUPER_BEAM_BOX_OFF_Y;
    }
}

/// FireEx sale de ExRoot (0, 70), que cuelga hacia abajo con la gravedad invertida.
pub fn flush_ex(state: &mut GameState) {
    const EX_ROOT: f32 = 70.0;
    let hanging = super::game::gravity_reversed(state);
    let aim = |state: &mut GameState| {
        state.ex_aim_y = -state.ex_aim_y;
        let w = ws(state);
        w.ex_aim_rot = -w.ex_aim_rot;
    };
    let y = state.y;
    if hanging {
        state.y -= 2.0 * EX_ROOT;
        aim(state);
    }
    crate::weapons::loadout::flush_pending_ex(state);
    if hanging {
        state.y = y;
        aim(state);
    }
}

/// ParrySwitch de gravedad bajo el circulo del parry: indice en SWITCHES. `since`: segundos desde su ultimo parry.
pub fn switch_at(since: &[f32], x: f32, y: f32, r: f32) -> Option<usize> {
    SWITCHES.iter().enumerate().position(|(i, &(cx, cy, hw, hh, cooldown))| {
        let (nx, ny) = (x.clamp(cx - hw, cx + hw), y.clamp(cy - hh, cy + hh));
        since[i] >= cooldown && (x - nx) * (x - nx) + (y - ny) * (y - ny) <= r * r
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
