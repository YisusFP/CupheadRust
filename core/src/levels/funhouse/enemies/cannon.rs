//! FunhousePlatformingLevelStarCannon (PlatformingLevelPathMovementEnemy, killable = false) y sus estrellas.

use super::*;
use crate::levels::funhouse::game::game;
use crate::math::{cosf, sinf};

pub const POS: [(f32, f32); 5] =
    [(6784.0, 148.0), (8592.8, 305.97), (10425.8, 195.0), (11666.8, -27.03), (13036.8, 144.97)];
pub const RADIUS: f32 = 79.27;
pub const SHOT_R: f32 = 30.0;
const SHOT_SPEED: f32 = 605.0;
const SHOT_LIFE: f32 = 1.0;
const SHOT_DELAY: f32 = 0.85;
/// isShooting hasta el evento Shoot* y resto hasta volver a contar SHOT_DELAY, medidos en StarCannon (5) de tres
/// trazas: entre disparos 121/113 (220056), 115 (220305) y 110 (220413) cuadros, media ~1.92 s.
const ANTI: f32 = 0.65;
const AFTER: f32 = 0.42;
/// Path (0, 15) -> (0, -15) a 10 px/s, pingpong lineal, empezando en el centro hacia abajo (Steam 220056 f2184).
const HALF_PERIOD: f32 = 3.0;
/// Raices rectas (arriba, abajo, izquierda, derecha) y diagonales, respecto al canon, con su angulo en grados.
const STRAIGHT: [(f32, f32, f32); 4] =
    [(-2.7, 96.9, 90.0), (-2.7, -106.8, 270.0), (-102.7, -8.3, 180.0), (98.7, -8.3, 0.0)];
const DIAG: [(f32, f32, f32); 4] =
    [(-65.0, 62.0, 135.0), (59.7, 61.1, 45.0), (-68.5, -70.7, 225.0), (65.3, -71.2, 315.0)];
pub const N_SHOTS: usize = 32;

#[derive(Clone, Copy)]
pub struct Cannon {
    pub started: bool,
    /// 0 cannonShotDelay, 1 anticipacion, 2 tras disparar.
    pub st: u8,
    pub diag: bool,
    pub t: f32,
    pub osc: f32,
}

#[derive(Clone, Copy)]
pub struct Star {
    pub on: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub t: f32,
}

#[derive(Clone, Copy)]
pub struct Cannons {
    pub list: [Cannon; 5],
    pub stars: [Star; N_SHOTS],
}

pub fn init() -> Cannons {
    Cannons {
        list: [Cannon { started: false, st: 0, diag: false, t: 0.0, osc: 0.5 }; 5],
        stars: [Star { on: false, x: 0.0, y: 0.0, vx: 0.0, vy: 0.0, t: 0.0 }; N_SHOTS],
    }
}

pub fn pos(c: &Cannon, k: usize) -> (f32, f32) {
    // osc recorre [0, 2): 0..1 baja de +15 a -15, 1..2 vuelve
    let v = if c.osc < 1.0 { c.osc } else { 2.0 - c.osc };
    (POS[k].0, POS[k].1 + 15.0 - 30.0 * v)
}

pub fn update(state: &mut GameState, dt: f32) {
    let v = view_of(state);
    let en = &mut game(state).en;
    let Cannons { list, stars } = &mut en.cannons;
    for (k, c) in list.iter_mut().enumerate() {
        let x = POS[k].0;
        if !c.started {
            if x > v.xmax + 50.0 {
                continue;
            }
            c.started = true;
        }
        c.osc += dt / HALF_PERIOD;
        if c.osc >= 2.0 {
            c.osc -= 2.0;
        }
        if c.st == 0 && c.t == 0.0 && (x > v.xmax + 50.0 || x < v.xmin - 50.0) {
            continue;
        }
        c.t += dt;
        if c.st == 0 && c.t >= SHOT_DELAY {
            (c.st, c.t) = (1, 0.0);
        } else if c.st == 1 && c.t >= ANTI {
            (c.st, c.t) = (2, 0.0);
            let (cx, cy) = pos(c, k);
            for &(ox, oy, a) in if c.diag { &DIAG } else { &STRAIGHT } {
                if let Some(s) = stars.iter_mut().find(|s| !s.on) {
                    let r = a.to_radians();
                    let (vx, vy) = (cosf(r) * SHOT_SPEED, sinf(r) * SHOT_SPEED);
                    *s = Star { on: true, x: cx + ox, y: cy + oy, vx, vy, t: 0.0 };
                }
            }
            c.diag = !c.diag;
            en.sfx |= SFX_CANNON_SHOOT;
        } else if c.st == 2 && c.t >= AFTER {
            (c.st, c.t) = (0, 0.0);
        }
    }
    for s in stars.iter_mut().filter(|s| s.on) {
        s.x += s.vx * dt;
        s.y += s.vy * dt;
        s.t += dt;
        if s.t >= SHOT_LIFE {
            s.on = false;
        }
    }
}
