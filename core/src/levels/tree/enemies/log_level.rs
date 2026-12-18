//! Paso de los LogHandler y sus proyectiles dentro del cuadro de los enemigos del arbol.

use super::Enemies;
use super::data::*;
use super::log_shot::{self, LOG_SHOTS, LogShot, SHOT_R};
use super::logs::{self, Handler};
use super::util::cam_bounds;
use crate::levels::tree::game::ForestGame;

pub fn init(rng: &mut u32) -> [Handler; LOG_HANDLERS.len()] {
    core::array::from_fn(|i| logs::init(&LOG_HANDLERS[i], rng))
}

/// Tras el FixedUpdate: drop_logs_cr (WaitForFixedUpdate) y BasicProjectile.Move, con CupheadTime.FixedDelta.
pub fn fixed(en: &mut Enemies, g: &ForestGame, fdt: f32) {
    let ymax = cam_bounds(&g.cam).3;
    for (h, d) in en.handlers.iter_mut().zip(LOG_HANDLERS.iter()) {
        logs::drop_step(h, d, ymax, fdt);
    }
    log_shot::fixed(&mut en.log_shots, fdt);
}

/// Update: shoot_cr de cada handler, Animator de los troncos (evento Shoot) y AbstractProjectile.Update.
pub fn update(en: &mut Enemies, g: &ForestGame, dt: f32) {
    let shots: &mut [LogShot; LOG_SHOTS] = &mut en.log_shots;
    for (i, (h, d)) in en.handlers.iter_mut().zip(LOG_HANDLERS.iter()).enumerate() {
        logs::shoot_step(h, i, &mut en.rng, dt);
        logs::anim_step(h, d, dt, &mut |x, y, vx, pink| log_shot::spawn(shots, x, y, vx, pink));
    }
    log_shot::update(shots, &g.cam, dt);
}

/// Cuadro en pausa: solo corrutinas (shoot_cr con Delta 0).
pub fn paused(en: &mut Enemies) {
    for (i, h) in en.handlers.iter_mut().enumerate() {
        logs::shoot_step(h, i, &mut en.rng, 0.0);
    }
}

/// OnLevelEnd.
pub fn stop(en: &mut Enemies) {
    for h in en.handlers.iter_mut() {
        logs::stop(h);
    }
}

// Includes the handler and every reflected log offset. Only y changes on drop.
const STACK_X: f32 = {
    let mut i = 0;
    let mut width = 0.5_f32;
    while i < LOG_TYPES.len() {
        let t = &LOG_TYPES[i];
        width = width.max(t.off.0.abs() + t.size.0 * 0.5);
        i += 1;
    }
    width + 1.0
};

fn circle_box(c: (f32, f32, f32), b: (f32, f32, f32, f32)) -> bool {
    let (nx, ny) = (c.0.clamp(b.0 - b.2, b.0 + b.2), c.1.clamp(b.1 - b.3, b.1 + b.3));
    (c.0 - nx) * (c.0 - nx) + (c.1 - ny) * (c.1 - ny) <= c.2 * c.2
}

fn box_box(a: (f32, f32, f32, f32), b: (f32, f32, f32, f32)) -> bool {
    (a.0 - b.0).abs() <= a.2 + b.2 && (a.1 - b.1).abs() <= a.3 + b.3
}

/// Bala del jugador: handler que recibe el dano (su BoxCollider2D) o, si solo toca un tronco, None con `true` (la bala
/// muere contra el tronco, cuyo Die() no hace nada).
pub fn bullet(en: &Enemies, c: (f32, f32, f32)) -> (bool, Option<usize>) {
    let mut touched = false;
    for (i, (h, d)) in en.handlers.iter().zip(LOG_HANDLERS.iter()).enumerate() {
        if !h.alive || (c.0 - d.x).abs() > STACK_X + c.2 {
            continue;
        }
        if circle_box(c, logs::handler_box(h, d)) {
            return (true, Some(i));
        }
        touched = touched || (0..h.n as usize).any(|k| circle_box(c, logs::log_box(h, d, k)));
    }
    (touched, None)
}

/// Contacto con el jugador: DamageDealer de cada tronco y proyectiles.
pub fn hits_player(en: &Enemies, p: (f32, f32, f32, f32)) -> bool {
    let logs_hit = en
        .handlers
        .iter()
        .zip(LOG_HANDLERS.iter())
        .any(|(h, d)| h.alive && (p.0 - d.x).abs() <= STACK_X + p.2 && (0..h.n as usize).any(|k| box_box(p, logs::log_box(h, d, k))));
    logs_hit
        || en
            .log_shots
            .iter()
            .any(|s| s.active && circle_box((log_shot::center(s).0, log_shot::center(s).1, SHOT_R), p))
}

/// Proyectil rosa al alcance del parry (circulo del parry contra el del proyectil): lo destruye.
pub fn parry(en: &mut Enemies, px: f32, py: f32, r: f32) -> Option<(f32, f32)> {
    for s in en.log_shots.iter_mut().filter(|s| s.active && s.pink) {
        let (cx, cy) = log_shot::center(s);
        let (dx, dy) = (cx - px, cy - py);
        if dx * dx + dy * dy <= (r + SHOT_R) * (r + SHOT_R) {
            s.active = false;
            return Some((cx, cy));
        }
    }
    None
}
