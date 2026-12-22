//! Tipos de los datos de escena de Perilous Piers (los rellena `data.rs`, generado) y formas de colision.
use crate::levels::common::obb_box;
use crate::math::{cosf, sinf};

/// HarbourPlatformingLevelFishSpawner: disparadores (x0, y0, x1, y1), spawnDelayString, spawnPositionString,
/// spawnSideString (true = 'L') y typeString (color 0..4, segunda letra 'A').
#[derive(Clone, Copy, Debug)]
pub struct FishSpawnerDef {
    pub start: (f32, f32, f32, f32),
    pub stop: (f32, f32, f32, f32),
    pub delays: &'static [f32],
    pub ys: &'static [f32],
    pub left: &'static [bool],
    pub types: &'static [(u8, bool)],
}

/// HarbourPlatformingLevelKrillSpawner: delayString, posString y typeString (color 0..3, animacion 0..1).
#[derive(Clone, Copy, Debug)]
pub struct KrillSpawnerDef {
    pub start: (f32, f32, f32, f32),
    pub stop: (f32, f32, f32, f32),
    pub delays: &'static [f32],
    pub xs: &'static [f32],
    pub types: &'static [(u8, u8)],
}

/// HarbourPlatformingLevelStarfishSpawner: initialSpawnTime, spawnTime, speedXString, typeString, speedYRange, xRange.
#[derive(Clone, Copy, Debug)]
pub struct StarSpawnerDef {
    pub x: f32,
    pub y: f32,
    pub initial: (f32, f32),
    pub delay: (f32, f32),
    pub speeds: &'static [f32],
    pub types: &'static [u8],
    pub rise: (f32, f32),
    pub range: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct Iceberg {
    pub x: f32,
    pub y: f32,
    pub poly: &'static [(f32, f32)],
}

/// Collider en mundo.
#[derive(Clone, Copy, Debug)]
pub enum Shape {
    /// x, y, medio ancho, medio alto.
    Box(f32, f32, f32, f32),
    /// x, y, radio.
    Circle(f32, f32, f32),
    /// x, y, medio ancho, medio alto, giro en radianes.
    Obb(f32, f32, f32, f32, f32),
}

impl Shape {
    /// Contra la caja alineada (x, y, hw, hh).
    pub fn hits_box(&self, b: (f32, f32, f32, f32)) -> bool {
        match *self {
            Shape::Box(x, y, hw, hh) => (x - b.0).abs() <= hw + b.2 && (y - b.1).abs() <= hh + b.3,
            Shape::Circle(x, y, r) => box_circle(b, (x, y, r)),
            Shape::Obb(x, y, hw, hh, a) => obb_box(x, y, hw, hh, a, b.0, b.1, b.2, b.3),
        }
    }

    /// Contra el circulo (x, y, r).
    pub fn hits_circle(&self, c: (f32, f32, f32)) -> bool {
        match *self {
            Shape::Box(x, y, hw, hh) => box_circle((x, y, hw, hh), c),
            Shape::Circle(x, y, r) => {
                let (dx, dy) = (x - c.0, y - c.1);
                dx * dx + dy * dy <= (r + c.2) * (r + c.2)
            }
            Shape::Obb(x, y, hw, hh, a) => {
                let (s, co) = (sinf(a), cosf(a));
                let (dx, dy) = (c.0 - x, c.1 - y);
                box_circle((0.0, 0.0, hw, hh), (dx * co + dy * s, dy * co - dx * s, c.2))
            }
        }
    }

    /// Centro y semiejes (para la vista y el modo de depuracion).
    pub fn bounds(&self) -> (f32, f32, f32, f32, f32) {
        match *self {
            Shape::Box(x, y, hw, hh) => (x, y, hw, hh, 0.0),
            Shape::Circle(x, y, r) => (x, y, r, r, 0.0),
            Shape::Obb(x, y, hw, hh, a) => (x, y, hw, hh, a),
        }
    }
}

fn box_circle(b: (f32, f32, f32, f32), c: (f32, f32, f32)) -> bool {
    let dx = ((c.0 - b.0).abs() - b.2).max(0.0);
    let dy = ((c.1 - b.1).abs() - b.3).max(0.0);
    dx * dx + dy * dy <= c.2 * c.2
}

impl Iceberg {
    fn edges(&self) -> impl Iterator<Item = ((f32, f32), (f32, f32))> + '_ {
        let n = self.poly.len();
        let at = move |i: usize| (self.x + self.poly[i % n].0, self.y + self.poly[i % n].1);
        (0..n).map(move |i| (at(i), at(i + 1)))
    }

    /// Punto dentro del PolygonCollider2D (concavo): regla par-impar.
    fn contains(&self, x: f32, y: f32) -> bool {
        let mut inside = false;
        for (a, b) in self.edges() {
            if (a.1 > y) != (b.1 > y) && x < (b.0 - a.0) * (y - a.1) / (b.1 - a.1) + a.0 {
                inside = !inside;
            }
        }
        inside
    }

    pub fn hits_circle(&self, c: (f32, f32, f32)) -> bool {
        if (c.0 - self.x).abs() > 400.0 + c.2 {
            return false;
        }
        self.contains(c.0, c.1)
            || self.edges().any(|(a, b)| {
                let (ex, ey) = (b.0 - a.0, b.1 - a.1);
                let t = (((c.0 - a.0) * ex + (c.1 - a.1) * ey) / (ex * ex + ey * ey)).clamp(0.0, 1.0);
                let (dx, dy) = (c.0 - a.0 - ex * t, c.1 - a.1 - ey * t);
                dx * dx + dy * dy <= c.2 * c.2
            })
    }

    pub fn hits_box(&self, b: (f32, f32, f32, f32)) -> bool {
        if (b.0 - self.x).abs() > 400.0 + b.2 {
            return false;
        }
        self.contains(b.0, b.1) || self.edges().any(|(p, q)| segment_hits_box(p, q, b))
    }
}

/// Segmento contra caja alineada (recorte de Liang-Barsky).
fn segment_hits_box(p: (f32, f32), q: (f32, f32), b: (f32, f32, f32, f32)) -> bool {
    let (mut t0, mut t1) = (0.0f32, 1.0f32);
    for (p, d, c, h) in [(p.0, q.0 - p.0, b.0, b.2), (p.1, q.1 - p.1, b.1, b.3)] {
        let (lo, hi) = (c - h - p, c + h - p);
        if d == 0.0 {
            if lo > 0.0 || hi < 0.0 {
                return false;
            }
            continue;
        }
        let (u, v) = if d > 0.0 { (lo / d, hi / d) } else { (hi / d, lo / d) };
        t0 = t0.max(u);
        t1 = t1.min(v);
    }
    t0 <= t1
}
