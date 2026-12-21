//! Proyectiles de un jefe y como se mueven: recto, con gravedad y rebotes, persiguiendo al jugador u ondulando.
//!
//! `Proj` es la bala (`Copy`, `Slot` de un `Pool`) y `Motion` su comportamiento, que se guarda aparte: la bala solo
//! lleva lo que cambia, y `tag` deja al dueno recordar cual le toca. Cada cuadro el jefe llama a
//! `proj.step(&motion, jugador, suelo, dt)`; descartarla por `ttl` o por salir de la arena es cosa suya.
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use super::pool::Slot;
use crate::math::{atan2f, cosf, sinf, sqrtf, wrap_degrees};
use core::f32::consts::PI;

/// Vector unitario de (`ax`, `ay`) a (`bx`, `by`); hacia abajo si coinciden.
pub fn unit_to(ax: f32, ay: f32, bx: f32, by: f32) -> (f32, f32) {
    let (dx, dy) = (bx - ax, by - ay);
    let len = sqrtf(dx * dx + dy * dy);
    if len < 1.0 { (0.0, -1.0) } else { (dx / len, dy / len) }
}

/// Gira (`ux`, `uy`) `deg` grados contra reloj.
pub fn rotate(ux: f32, uy: f32, deg: f32) -> (f32, f32) {
    let rad = deg * (PI / 180.0);
    let (s, c) = (sinf(rad), cosf(rad));
    (ux * c - uy * s, ux * s + uy * c)
}

/// Grados del vector (`dx`, `dy`): 0 = derecha, contra reloj.
pub fn angle_of(dx: f32, dy: f32) -> f32 {
    atan2f(dy, dx) * (180.0 / PI)
}

/// Como se mueve un proyectil.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Motion {
    /// Recto a velocidad constante.
    Linear,
    /// Cae a `gravity` px/s^2. Al tocar el suelo rebota `bounces` veces, y conserva la fraccion `restitution` (0..=1)
    /// de su velocidad vertical; sin rebotes que gastar, lo atraviesa.
    Gravity { gravity: f32, restitution: f32, bounces: u8 },
    /// Durante `homing_secs` gira hacia el jugador a lo mas `turn_deg_s` grados por segundo, sin cambiar de rapidez;
    /// despues sigue recto.
    Homing { turn_deg_s: f32, homing_secs: f32 },
    /// Avanza recto y oscila a los lados `amplitude` px, `freq` veces por segundo (empieza hacia su izquierda).
    Wave { amplitude: f32, freq: f32 },
}

// Formato estable: forma parte del archivo de un `LevelSpec`.
const _: () = assert!(core::mem::size_of::<Motion>() == 16);

impl Motion {
    /// Rebotes con los que nace una bala.
    pub fn bounces(&self) -> u8 {
        if let Motion::Gravity { bounces, .. } = *self { bounces } else { 0 }
    }

    /// Deja valores seguros (nunca gana energia al rebotar ni gira al reves).
    pub fn sanitized(self) -> Self {
        match self {
            Motion::Gravity { gravity, restitution, bounces } => {
                // `clamp` dejaria pasar un NaN
                let restitution = if restitution > 0.0 { restitution.min(1.0) } else { 0.0 };
                Motion::Gravity { gravity, restitution, bounces }
            }
            Motion::Homing { turn_deg_s, homing_secs } => {
                Motion::Homing { turn_deg_s: turn_deg_s.max(0.0), homing_secs: homing_secs.max(0.0) }
            }
            m => m,
        }
    }
}

/// Un proyectil. `kind`: 0 = casilla libre, 1 = normal, 2 = rosa (se parrea).
#[repr(C)]
#[derive(Clone, Copy, Default, Debug)]
pub struct Proj {
    pub kind: u8,
    /// Marca libre del dueno (en `custom/`, el disparador que lo lanzo).
    pub tag: u8,
    /// Rebotes que le quedan.
    pub bounces: u8,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub r: f32,
    /// Segundos de vida que le quedan (los descuenta `step`).
    pub ttl: f32,
    /// Segundos desde que salio.
    pub t: f32,
}

const _: () = assert!(core::mem::size_of::<Proj>() == 32);

impl Slot for Proj {
    fn is_free(&self) -> bool {
        self.kind == 0
    }
}

impl Proj {
    /// Un cuadro de movimiento. `target` es el centro del jugador y `floor` la altura donde rebota.
    pub fn step(&mut self, motion: &Motion, target: (f32, f32), floor: f32, dt: f32) {
        let t0 = self.t;
        self.t += dt;
        self.ttl -= dt;
        match *motion {
            Motion::Linear => {}
            Motion::Gravity { gravity, restitution, .. } => {
                self.fall(gravity, restitution, floor, dt);
                return;
            }
            Motion::Homing { turn_deg_s, homing_secs } => {
                if t0 < homing_secs {
                    self.turn_to(target, turn_deg_s * dt);
                }
            }
            Motion::Wave { amplitude, freq } => {
                // el desvio se suma como diferencia: el centro de la onda sigue siendo la recta
                let side = |t: f32| amplitude * sinf(wrap_degrees(360.0 * freq * t) * (PI / 180.0));
                let speed = sqrtf(self.vx * self.vx + self.vy * self.vy);
                if speed > 0.0 {
                    let d = (side(self.t) - side(t0)) / speed;
                    self.x -= self.vy * d;
                    self.y += self.vx * d;
                }
            }
        }
        self.x += self.vx * dt;
        self.y += self.vy * dt;
    }

    /// Parabola exacta (no depende de `dt`) y rebote contra el suelo.
    fn fall(&mut self, gravity: f32, restitution: f32, floor: f32, dt: f32) {
        self.x += self.vx * dt;
        self.y += self.vy * dt - 0.5 * gravity * dt * dt;
        self.vy -= gravity * dt;
        let depth = floor + self.r - self.y;
        if depth >= 0.0 && self.vy < 0.0 && self.bounces > 0 {
            self.bounces -= 1;
            self.y = floor + self.r;
            // velocidad que llevaba justo al tocar el suelo: sin esto cada rebote ganaria altura
            self.vy = sqrtf((self.vy * self.vy - 2.0 * gravity * depth).max(0.0)) * restitution;
        }
    }

    /// Gira la velocidad hacia `target`, `max_deg` grados como mucho y por el lado corto.
    fn turn_to(&mut self, target: (f32, f32), max_deg: f32) {
        let (dx, dy) = (target.0 - self.x, target.1 - self.y);
        if dx * dx + dy * dy < 1.0 {
            return;
        }
        let mut diff = wrap_degrees(angle_of(dx, dy) - angle_of(self.vx, self.vy));
        if diff > 180.0 {
            diff -= 360.0;
        }
        (self.vx, self.vy) = rotate(self.vx, self.vy, diff.max(-max_deg).min(max_deg));
    }
}

#[cfg(test)]
mod tests;
