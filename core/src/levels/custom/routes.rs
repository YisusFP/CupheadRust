//! Rutas de vuelo de un nivel de datos: por donde pasa una formacion de esbirros (`WaveSpec`) o el jefe (`RideSpec`).
//!
//! Una ruta es solo lectura y depende del reloj de quien la recorre (`at`), asi que muchos pueden usar la misma a la vez.
//! - `Line` y `Curve` pasan por todos sus puntos; el tiempo de cada tramo es proporcional a su largo, para que la
//!   rapidez sea pareja. `Curve` los une con una curva suave (Hermite con las tangentes de Catmull-Rom).
//! - `Orbit` y `Eight` usan dos puntos: el centro y los semiejes. Son las de `levels::path`.
use super::super::path::{Figure8, Orbit, Path, PathMode};
use crate::math::{floorf, sqrtf};

/// Puntos que caben en una ruta.
pub const MAX_ROUTE_POINTS: usize = 12;

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum RouteShape {
    Line = 0,
    Curve = 1,
    Orbit = 2,
    Eight = 3,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct RouteSpec {
    /// Puntos en la arena, o medidos desde donde aparece quien la recorre si es `relative`.
    pub points: [[f32; 2]; MAX_ROUTE_POINTS],
    /// Segundos de una pasada completa (una vuelta en `Orbit` y `Eight`; negativo gira al reves).
    pub secs: f32,
    /// Grados donde empiezan `Orbit` y `Eight`.
    pub start: f32,
    pub n_points: u8,
    pub shape: RouteShape,
    /// Que pasa al llegar al ultimo punto (solo `Line` y `Curve`).
    pub mode: PathMode,
    pub relative: bool,
}

const _: () = assert!(core::mem::size_of::<RouteSpec>() == 108);

fn dist(a: [f32; 2], b: [f32; 2]) -> f32 {
    let (dx, dy) = (b[0] - a[0], b[1] - a[1]);
    sqrtf(dx * dx + dy * dy)
}

impl RouteSpec {
    pub const NONE: RouteSpec = RouteSpec {
        points: [[0.0; 2]; MAX_ROUTE_POINTS],
        secs: 0.0,
        start: 0.0,
        n_points: 0,
        shape: RouteShape::Line,
        mode: PathMode::Clamp,
        relative: false,
    };

    /// Ruta por esos puntos (los que sobren de 12 se descartan), de una sola pasada.
    pub const fn new(shape: RouteShape, points: &[[f32; 2]], secs: f32) -> Self {
        let (points, n_points) = super::spec::fill([[0.0; 2]; MAX_ROUTE_POINTS], points);
        RouteSpec { points, n_points, shape, secs, ..RouteSpec::NONE }
    }

    pub const fn with_mode(mut self, mode: PathMode) -> Self {
        self.mode = mode;
        self
    }

    pub const fn from_spawn(mut self) -> Self {
        self.relative = true;
        self
    }

    pub fn active_points(&self) -> &[[f32; 2]] {
        &self.points[..(self.n_points as usize).min(MAX_ROUTE_POINTS)]
    }

    /// Ya termino su unica pasada.
    pub fn done(&self, t: f32) -> bool {
        matches!(self.shape, RouteShape::Line | RouteShape::Curve) && self.mode == PathMode::Clamp && t >= self.secs
    }

    /// Donde esta quien la empezo hace `t` segundos desde (`x0`, `y0`).
    pub fn at(&self, t: f32, (x0, y0): (f32, f32)) -> (f32, f32) {
        let (ox, oy) = if self.relative { (x0, y0) } else { (0.0, 0.0) };
        let p = self.active_points();
        let (x, y) = match (self.shape, p) {
            (_, []) => return (x0, y0),
            (RouteShape::Orbit, [c, r, ..]) => {
                Orbit::ellipse(c[0], c[1], r[0], r[1], self.secs).with_phase(self.start).at(t)
            }
            (RouteShape::Eight, [c, r, ..]) => {
                Figure8::new(c[0], c[1], r[0], r[1], self.secs).with_phase(self.start).at(t)
            }
            (_, [one]) => (one[0], one[1]),
            _ => self.along(p, t),
        };
        (ox + x, oy + y)
    }

    /// `Line` y `Curve`, con dos puntos o mas.
    fn along(&self, p: &[[f32; 2]], t: f32) -> (f32, f32) {
        let looping = self.mode == PathMode::Loop;
        let legs = if looping { p.len() } else { p.len() - 1 };
        let at = |i: usize| p[i % p.len()];
        let leg = |i: usize| dist(at(i), at(i + 1));
        let whole: f32 = (0..legs).map(leg).sum();
        if whole <= 0.0 || self.secs <= 0.0 {
            let end = at(if looping { 0 } else { legs });
            return (end[0], end[1]);
        }
        let u = t / self.secs;
        let u = match self.mode {
            PathMode::Clamp => u.clamp(0.0, 1.0),
            PathMode::Loop => u - floorf(u),
            PathMode::PingPong => {
                let w = u - 2.0 * floorf(u * 0.5);
                if w > 1.0 { 2.0 - w } else { w }
            }
        };
        // el tramo en el que va, y cuanto lleva de el
        let (mut left, mut i) = (u * whole, 0);
        while i + 1 < legs && left > leg(i) {
            left -= leg(i);
            i += 1;
        }
        let d = leg(i);
        let k = if d > 0.0 { (left / d).min(1.0) } else { 1.0 };
        let (a, b) = (at(i), at(i + 1));
        if self.shape == RouteShape::Line {
            return (a[0] + (b[0] - a[0]) * k, a[1] + (b[1] - a[1]) * k);
        }
        // tangente (px por px de recorrido) en el punto `j`: la de la recta entre sus dos vecinos
        let slope = |j: usize| -> [f32; 2] {
            let (q, r) = if looping {
                (j % p.len() + p.len() - 1, j % p.len() + 1)
            } else {
                (j.saturating_sub(1), (j + 1).min(p.len() - 1))
            };
            let (q, m, r) = (at(q), at(j), at(r));
            let len = dist(q, m) + dist(m, r);
            if len > 0.0 { [(r[0] - q[0]) / len, (r[1] - q[1]) / len] } else { [0.0; 2] }
        };
        let (ma, mb) = (slope(i), slope(i + 1));
        let c = |n: usize| crate::rig::hermite(k, a[n], ma[n] * d, b[n], mb[n] * d);
        (c(0), c(1))
    }

    /// Deja valores seguros.
    pub fn sanitized(mut self) -> Self {
        self.n_points = self.n_points.min(MAX_ROUTE_POINTS as u8);
        if matches!(self.shape, RouteShape::Line | RouteShape::Curve) {
            self.secs = self.secs.max(0.0);
        }
        self
    }
}
