//! Colliders que se mueven con la animacion: cabeza, cuello y cuerpo de la fase 1 (`boxes.rs`), el `DamageBox` de
//! la izquierda, la llamarada y las bolas de fuego. Medidos en `trace_dragon_20261221_{215715,215844}`.
//!
//! Candidato a subir a LevelKit: caja girada (`Part::tilted`), que `hitbox::Shape` no tiene.
use super::super::common::{box_box, obb_box};
use super::boxes::{CLIPS, Key};
use super::*;
use crate::math::{cosf, floorf, sinf};

/// Un collider del jefe: circulo (`round`, radio en `hw`) o caja girada `ang` radianes.
#[derive(Clone, Copy, Debug)]
pub struct Part {
    pub x: f32,
    pub y: f32,
    pub hw: f32,
    pub hh: f32,
    pub ang: f32,
    pub round: bool,
    pub role: HitRole,
}

impl Part {
    pub const fn boxed(role: HitRole, x: f32, y: f32, hw: f32, hh: f32) -> Self {
        Part { x, y, hw, hh, ang: 0.0, round: false, role }
    }

    fn tilted(x: f32, y: f32, degrees: f32, hw: f32, hh: f32) -> Self {
        Part { ang: degrees * (core::f32::consts::PI / 180.0), ..Part::boxed(HitRole::Both, x, y, hw, hh) }
    }

    fn circle(x: f32, y: f32, r: f32) -> Self {
        Part { round: true, ..Part::boxed(HitRole::Both, x, y, r, r) }
    }

    /// Semiejes de la caja alineada que la envuelve (lo que reporta `Collider2D.bounds`).
    pub fn extents(&self) -> (f32, f32) {
        if self.round {
            return (self.hw, self.hw);
        }
        let (s, c) = (sinf(self.ang).abs(), cosf(self.ang).abs());
        (self.hw * c + self.hh * s, self.hw * s + self.hh * c)
    }

    pub fn touches_circle(&self, x: f32, y: f32, r: f32) -> bool {
        let (dx, dy) = (x - self.x, y - self.y);
        if self.round {
            let reach = r + self.hw;
            return dx * dx + dy * dy < reach * reach;
        }
        let (s, c) = (sinf(self.ang), cosf(self.ang));
        let (u, v) = (dx * c + dy * s, dy * c - dx * s);
        let (du, dv) = ((u.abs() - self.hw).max(0.0), (v.abs() - self.hh).max(0.0));
        du * du + dv * dv < r * r
    }

    pub fn touches_box(&self, px: f32, py: f32, phw: f32, phh: f32) -> bool {
        if self.round {
            let (dx, dy) = (((self.x - px).abs() - phw).max(0.0), ((self.y - py).abs() - phh).max(0.0));
            dx * dx + dy * dy < self.hw * self.hw
        } else if self.ang == 0.0 {
            box_box(self.x, self.y, self.hw, self.hh, px, py, phw, phh)
        } else {
            obb_box(self.x, self.y, self.hw, self.hh, self.ang, px, py, phw, phh)
        }
    }
}

/// Interpola entre claves `[cuadro, valores...]`; fuera de rango se queda en la punta.
fn sample<const N: usize>(keys: &[[f32; N]], frame: f32) -> [f32; N] {
    let next = keys.iter().position(|k| k[0] >= frame).unwrap_or(keys.len() - 1);
    let (a, b) = (keys[next.saturating_sub(1)], keys[next]);
    let p = if b[0] > a[0] { ((frame - a[0]) / (b[0] - a[0])).clamp(0.0, 1.0) } else { 1.0 };
    let mut out = a;
    for (o, to) in out.iter_mut().zip(b) {
        *o += (to - *o) * p;
    }
    out
}

/// Head, Neck y Body de la fase 1 en el cuadro que toca del clip (todos repiten).
pub fn dragon_parts(clip: u8, t: f32, base: (f32, f32)) -> [Part; 3] {
    let (keys, len): (&[Key], f32) = CLIPS[clip as usize % CLIPS.len()];
    let f = floorf(t * 60.0 + 0.5);
    let k = sample(keys, f - floorf(f / len) * len);
    let (x, y) = base;
    [
        Part::tilted(x + k[1], y + k[2], k[3], k[4], k[5]),
        Part::tilted(x + k[6], y + k[7], k[8], k[9], k[10]),
        Part::circle(x + k[11], y + k[12], k[13]),
    ]
}

// --- LeftSideDragon (posiciones en el mundo con el dragon en x = -350) ---

/// Fin de `intro_loop` -> pose baja del aterrizaje: `[cuadro, x, y, medio w, medio h, y del Hazard]`.
const LANDING: [[f32; 6]; 3] = [
    [0.0, -609.9, 123.5, 200.7, 109.1, -145.2],
    [23.0, -731.0, -81.4, 200.8, 243.6, -213.2],
    [38.0, -731.0, -81.4, 200.8, 243.6, -213.2],
];

fn side(body: (f32, f32, f32, f32), head: (f32, f32)) -> [Option<Part>; 2] {
    let (x, y, hw, hh) = body;
    [Some(Part::boxed(HitRole::Both, x, y, hw, hh)), Some(hazard(head))]
}

fn hazard(head: (f32, f32)) -> Part {
    Part::boxed(HitRole::Hazard, head.0, head.1, 20.0, 132.55)
}

/// Entrando: viaja con el `transform` (`x`) y al aterrizar se estira `landing` segundos.
pub fn side_entering(x: f32, travel: bool, landing: f32) -> [Option<Part>; 2] {
    if travel {
        return side((x - 306.7, 103.3, 205.8, 145.0), (x + 98.2, -145.2));
    }
    let k = sample(&LANDING, floorf(landing * 60.0 + 0.5));
    side((k[1], k[2], k[3], k[4]), (-251.8, k[5]))
}

/// Desfile de fuegos.
pub fn side_marching() -> [Option<Part>; 2] {
    side((-694.9, -105.5, 147.6, 202.1), (-381.5, -195.2))
}

/// Cambiando a tres cabezas: primero sin `DamageBox`, luego la del clip `three_dragon_intro`.
pub fn side_folding(intro: bool) -> [Option<Part>; 2] {
    if intro { side((-565.2, -55.5, 147.6, 202.1), (-251.8, -145.2)) } else { [None, Some(hazard((-251.8, -145.2)))] }
}

pub fn side_heads() -> [Option<Part>; 2] {
    side((-565.2, -105.3, 147.6, 294.9), (-251.8, -242.2))
}

// --- Llamarada (`Torch`) ---

/// Desde que empieza a danar: `[cuadro, izquierda, derecha, y, medio alto]`.
const TORCH_GROW: [[f32; 5]; 6] = [
    [2.0, -123.95, 49.75, 23.8, 25.32],
    [6.0, -116.53, 573.15, 22.31, 37.59],
    [7.0, -115.02, 678.8, 22.01, 40.06],
    [8.0, -114.07, 745.59, 21.83, 41.63],
    [12.0, -76.75, 800.35, 19.0, 47.71],
    [60.0, -76.75, 800.35, 19.0, 47.71],
];
/// Se retira durante el aviso que sigue: `(x, y, medio w, medio h)`.
pub const TORCH_TAIL: (f32, f32, f32, f32) = (421.0, 19.0, 379.8, 35.52);
pub const TORCH_TAIL_SECS: f32 = 10.0 / 60.0;

/// `(x, y, medio w, medio h)` de la llama `t` segundos despues de empezar a danar.
pub fn torch_box(t: f32) -> (f32, f32, f32, f32) {
    let k = sample(&TORCH_GROW, floorf(t * 60.0 + 0.5));
    ((k[1] + k[2]) * 0.5, k[3], (k[2] - k[1]) * 0.5, k[4])
}

// --- Bolas de fuego (`Dragon_Potion_Both`) ---

/// `potionScale` de Normal y Hard.
const ORB_SCALE: f32 = 0.7;
/// Claves a 24 Hz de `fireorb_start` y `fireorb_loop`: `[x, y, radio]` del collider.
#[rustfmt::skip]
const ORB_START: [[f32; 3]; 18] = [
    [-1.7, 14.32, 9.87], [4.08, 20.44, 23.77], [1.9, 21.5, 37.0], [2.62, 19.26, 43.4], [3.0, 18.46, 49.4],
    [3.1, 12.98, 51.6], [6.83, 6.0, 54.5], [8.8, 2.11, 50.51], [12.21, -2.38, 51.95], [7.2, -6.5, 53.75],
    [5.2, -7.07, 56.45], [0.3, -4.1, 55.99], [-3.1, 0.42, 50.16], [-3.4, 5.61, 51.46], [-1.6, 11.34, 52.23],
    [1.7, 13.11, 50.5], [2.8, 13.05, 50.9], [2.6, 16.7, 51.9],
];
#[rustfmt::skip]
const ORB_LOOP: [[f32; 3]; 14] = [
    [2.3, 20.52, 52.02], [2.1, 19.7, 51.6], [2.93, 12.7, 52.1], [6.3, 6.02, 54.3], [11.31, 2.85, 51.5],
    [13.52, -5.5, 50.0], [5.91, -3.2, 54.3], [1.94, -6.9, 57.44], [-1.8, -3.67, 55.5], [-3.3, 2.43, 53.64],
    [-1.0, 3.65, 52.64], [0.4, 9.18, 50.96], [0.2, 11.82, 51.63], [0.3, 13.23, 50.85],
];

/// Collider de una bola de `age` segundos que vuela hacia (`vx`, `vy`): desvio desde su posicion y radio.
pub fn orb(age: f32, vx: f32, vy: f32) -> (f32, f32, f32) {
    let start = ORB_START.len() as f32 / 24.0;
    let (keys, at): (&[[f32; 3]], f32) = if age < start {
        (&ORB_START, age * 24.0)
    } else {
        let f = (age - start) * 24.0;
        let n = ORB_LOOP.len() as f32;
        (&ORB_LOOP, f - floorf(f / n) * n)
    };
    let i = (at as usize).min(keys.len() - 1);
    let (a, b) = (keys[i], keys[(i + 1) % keys.len()]);
    let p = (at - i as f32).clamp(0.0, 1.0);
    let lerp = |j: usize| (a[j] + (b[j] - a[j]) * p) * ORB_SCALE;
    // el `transform` va girado hacia donde vuela
    let speed = crate::math::sqrtf(vx * vx + vy * vy);
    let (c, s) = if speed > 0.0 { (vx / speed, vy / speed) } else { (1.0, 0.0) };
    let (ox, oy) = (lerp(0), lerp(1));
    (ox * c - oy * s, ox * s + oy * c, lerp(2))
}
