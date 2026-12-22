//! Trayectorias reutilizables para jefes voladores y ataques: posicion en funcion del tiempo, sin estado que guardar.
//!
//! - `Orbit`: circulo o elipse alrededor de un centro (los globos de Wally, los cofres de Djimmi);
//! - `Figure8`: el ocho y cualquier otra curva de Lissajous;
//! - `Arc`: parabola de un punto a otro, para saltos y objetos lanzados;
//! - `Waypoints<N>`: linea quebrada, a velocidad constante o con la duracion de cada tramo.
//!
//! Todas cumplen `Path`, dependen solo de `t` y se pueden volver a evaluar en cualquier orden. El reloj lo lleva el jefe:
//! si se detiene (aturdido, en pausa) basta con no avanzarlo. Con `t` negativo las curvas que se repiten siguen hacia
//! atras y las que terminan esperan en su inicio.
//!
//! ```text
//! let vuelo = Figure8::new(0.0, 120.0, 400.0, 90.0, 6.0);
//! self.t += dt;
//! (self.x, self.y) = vuelo.at(self.t);
//! ```
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use crate::math::{cosf, floorf, sinf, sqrtf};
use core::f32::consts::TAU;

/// Una curva en el plano recorrida por un reloj en segundos.
pub trait Path {
    /// Donde esta en el segundo `t`.
    fn at(&self, t: f32) -> (f32, f32);
    /// Segundos de una vuelta completa o de todo el recorrido (0 = no se mueve).
    fn duration(&self) -> f32;
    /// Ya llego a su final. Las curvas que se repiten nunca terminan.
    fn done(&self, _t: f32) -> bool {
        false
    }
}

fn mix(a: f32, b: f32, k: f32) -> f32 {
    a + (b - a) * k
}

/// `t` dentro de 0..len, repitiendo (`len` > 0).
fn wrap(t: f32, len: f32) -> f32 {
    let r = t - len * floorf(t / len);
    // el redondeo puede dejarlo justo en `len`, que es el inicio de la vuelta siguiente; un `t` que no es finito da 0
    if r >= 0.0 && r < len { r } else { 0.0 }
}

/// Fraccion de vuelta (0..1) en el segundo `t`; `phase` en grados. Un `period` negativo gira al reves y 0 no gira.
fn turn(t: f32, period: f32, phase: f32) -> f32 {
    wrap(wrap(t / period, 1.0) + wrap(phase / 360.0, 1.0), 1.0)
}

/// Circulo o elipse. Con `phase` se reparten varios objetos en la misma orbita (el `i` de `n`: `360 * i / n`).
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Orbit {
    pub cx: f32,
    pub cy: f32,
    pub rx: f32,
    pub ry: f32,
    /// Segundos por vuelta, contra reloj (negativo = a favor del reloj, 0 = quieto).
    pub period: f32,
    /// Grados donde empieza (0 = a la derecha del centro, 90 = arriba).
    pub phase: f32,
}

impl Orbit {
    pub const fn circle(cx: f32, cy: f32, r: f32, period: f32) -> Self {
        Orbit { cx, cy, rx: r, ry: r, period, phase: 0.0 }
    }

    pub const fn ellipse(cx: f32, cy: f32, rx: f32, ry: f32, period: f32) -> Self {
        Orbit { cx, cy, rx, ry, period, phase: 0.0 }
    }

    pub const fn with_phase(mut self, degrees: f32) -> Self {
        self.phase = degrees;
        self
    }

    /// La misma orbita con otro centro, para girar alrededor de algo que se mueve.
    pub const fn around(mut self, cx: f32, cy: f32) -> Self {
        (self.cx, self.cy) = (cx, cy);
        self
    }
}

impl Path for Orbit {
    fn at(&self, t: f32) -> (f32, f32) {
        let a = turn(t, self.period, self.phase) * TAU;
        (self.cx + self.rx * cosf(a), self.cy + self.ry * sinf(a))
    }

    fn duration(&self) -> f32 {
        self.period.abs()
    }
}

/// Curva de Lissajous: `x` oscila `waves_x` veces por vuelta e `y`, `waves_y`. Con 1 y 2 es un ocho acostado, y pasa por
/// el centro al empezar.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Figure8 {
    pub cx: f32,
    pub cy: f32,
    /// Medio ancho y medio alto.
    pub rx: f32,
    pub ry: f32,
    /// Segundos por vuelta (negativo = al reves, 0 = quieto).
    pub period: f32,
    /// Grados de la vuelta donde empieza (0 = en el centro, hacia arriba a la derecha).
    pub phase: f32,
    pub waves_x: u8,
    pub waves_y: u8,
}

impl Figure8 {
    /// Ocho acostado (infinito).
    pub const fn new(cx: f32, cy: f32, rx: f32, ry: f32, period: f32) -> Self {
        Figure8 { cx, cy, rx, ry, period, phase: 0.0, waves_x: 1, waves_y: 2 }
    }

    /// Ocho de pie.
    pub const fn upright(self) -> Self {
        self.waves(2, 1)
    }

    /// Cualquier otra figura cerrada (3 y 2, 3 y 4...).
    pub const fn waves(mut self, x: u8, y: u8) -> Self {
        (self.waves_x, self.waves_y) = (x, y);
        self
    }

    pub const fn with_phase(mut self, degrees: f32) -> Self {
        self.phase = degrees;
        self
    }

    pub const fn around(mut self, cx: f32, cy: f32) -> Self {
        (self.cx, self.cy) = (cx, cy);
        self
    }
}

impl Path for Figure8 {
    fn at(&self, t: f32) -> (f32, f32) {
        let u = turn(t, self.period, self.phase);
        let wave = |n: u8| sinf(wrap(u * n as f32, 1.0) * TAU);
        (self.cx + self.rx * wave(self.waves_x), self.cy + self.ry * wave(self.waves_y))
    }

    fn duration(&self) -> f32 {
        self.period.abs()
    }
}

/// Parabola de A a B en `secs`, con velocidad horizontal y gravedad constantes. Al terminar se queda exactamente en B.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Arc {
    pub x0: f32,
    pub y0: f32,
    pub x1: f32,
    pub y1: f32,
    /// Altura a mitad del recorrido, medida desde la recta AB (negativa = cuelga por debajo, 0 = recta).
    pub peak: f32,
    pub secs: f32,
}

impl Arc {
    pub const fn new(from: (f32, f32), to: (f32, f32), peak: f32, secs: f32) -> Self {
        Arc { x0: from.0, y0: from.1, x1: to.0, y1: to.1, peak, secs }
    }

    /// Velocidad en el segundo `t`, para girar el sprite o seguir cayendo despues de B.
    pub fn velocity(&self, t: f32) -> (f32, f32) {
        if self.secs <= 0.0 {
            return (0.0, 0.0);
        }
        let p = (t / self.secs).clamp(0.0, 1.0);
        ((self.x1 - self.x0) / self.secs, (self.y1 - self.y0 + 4.0 * self.peak * (1.0 - 2.0 * p)) / self.secs)
    }
}

impl Path for Arc {
    fn at(&self, t: f32) -> (f32, f32) {
        if self.done(t) {
            return (self.x1, self.y1);
        }
        let p = (t / self.secs).max(0.0);
        (mix(self.x0, self.x1, p), mix(self.y0, self.y1, p) + 4.0 * self.peak * p * (1.0 - p))
    }

    fn duration(&self) -> f32 {
        self.secs.max(0.0)
    }

    fn done(&self, t: f32) -> bool {
        t >= self.duration()
    }
}

/// Que hace un recorrido al llegar a su ultimo punto.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum PathMode {
    /// Vuelve del ultimo punto al primero y sigue.
    Loop,
    /// Regresa por el mismo camino, ida y vuelta.
    PingPong,
    /// Se queda en el ultimo punto.
    Clamp,
}

/// Linea quebrada de hasta `N` puntos (los que sobren se descartan).
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Waypoints<const N: usize> {
    xs: [f32; N],
    ys: [f32; N],
    /// Segundo en el que llega a cada punto en la primera pasada.
    reach: [f32; N],
    /// Segundos de una pasada (en `Loop` incluye el tramo de regreso al primer punto).
    total: f32,
    n: u8,
    mode: PathMode,
}

impl<const N: usize> Waypoints<N> {
    /// Todos los tramos a `speed` px/s. Con `speed` <= 0 se queda en el primer punto.
    pub fn constant(points: &[(f32, f32)], speed: f32, mode: PathMode) -> Self {
        Self::build(points, mode, |_, d| if speed > 0.0 { d / speed } else { 0.0 }, speed > 0.0)
    }

    /// `secs[i]` es lo que tarda del punto `i` al siguiente (en `Loop`, el ultimo es el regreso al primero; los que
    /// falten valen 0). Un tramo de 0 s es un salto, y repetir un punto es una espera.
    pub fn timed(points: &[(f32, f32)], secs: &[f32], mode: PathMode) -> Self {
        Self::build(points, mode, |i, _| secs.get(i).map_or(0.0, |s| s.max(0.0)), true)
    }

    fn build(points: &[(f32, f32)], mode: PathMode, secs: impl Fn(usize, f32) -> f32, moves: bool) -> Self {
        const { assert!(N >= 1 && N <= u8::MAX as usize) };
        let n = if moves { points.len().min(N) } else { points.len().min(1) };
        let mut w = Waypoints { xs: [0.0; N], ys: [0.0; N], reach: [0.0; N], total: 0.0, n: n as u8, mode };
        for (i, p) in points.iter().take(n).enumerate() {
            (w.xs[i], w.ys[i]) = *p;
        }
        for i in 0..n {
            w.reach[i] = w.total;
            if i + 1 < n || mode == PathMode::Loop {
                let (a, b) = (points[i], points[(i + 1) % n]);
                let (dx, dy) = (b.0 - a.0, b.1 - a.1);
                let leg = secs(i, sqrtf(dx * dx + dy * dy));
                w.total += if leg.is_finite() { leg } else { 0.0 }; // un punto danado no detiene el recorrido
            }
        }
        w
    }

    /// Cuantos puntos tiene.
    pub fn len(&self) -> usize {
        self.n as usize
    }

    pub fn is_empty(&self) -> bool {
        self.n == 0
    }

    /// El reloj de la pasada: 0..=total.
    fn local(&self, t: f32) -> f32 {
        let len = self.total;
        if len <= 0.0 {
            return 0.0;
        }
        match self.mode {
            PathMode::Clamp => t.clamp(0.0, len),
            PathMode::Loop => wrap(t, len),
            PathMode::PingPong => {
                let u = wrap(t, 2.0 * len);
                if u > len { 2.0 * len - u } else { u }
            }
        }
    }

    /// El ultimo punto alcanzado de los que hay hasta `u`.
    fn leg(&self, u: f32) -> usize {
        self.reach[..self.len()].iter().rposition(|r| *r <= u).unwrap_or(0)
    }
}

impl<const N: usize> Path for Waypoints<N> {
    fn at(&self, t: f32) -> (f32, f32) {
        if self.is_empty() {
            return (0.0, 0.0);
        }
        let u = self.local(t);
        let i = self.leg(u);
        let next = (i + 1) % self.len();
        let end = if next > i { self.reach[next] } else { self.total };
        let secs = end - self.reach[i];
        let k = if secs > 0.0 { (u - self.reach[i]) / secs } else { 0.0 };
        (mix(self.xs[i], self.xs[next], k), mix(self.ys[i], self.ys[next], k))
    }

    fn duration(&self) -> f32 {
        if self.mode == PathMode::PingPong { 2.0 * self.total } else { self.total }
    }

    fn done(&self, t: f32) -> bool {
        self.mode == PathMode::Clamp && t >= self.total
    }
}

#[cfg(test)]
mod tests;
