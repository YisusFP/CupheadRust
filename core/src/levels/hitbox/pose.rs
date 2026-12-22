//! Las cajas de una `HitTable` evaluadas en un instante y un punto, y sus choques.
use super::super::common::{box_box, circle_box, obb_box};
use super::{HitKey, HitRole, Hitbox, Shape};
use crate::math::{cosf, sinf};

/// Caja activa, ya en coordenadas del mundo.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct PlacedBox {
    pub x: f32,
    pub y: f32,
    pub shape: Shape,
    pub role: HitRole,
}

impl PlacedBox {
    pub fn touches_circle(&self, cx: f32, cy: f32, r: f32) -> bool {
        match self.shape {
            Shape::Box { hw, hh } => circle_box(cx, cy, r, self.x, self.y, hw, hh),
            Shape::Circle { r: own } => {
                let (dx, dy, reach) = (cx - self.x, cy - self.y, r + own);
                dx * dx + dy * dy <= reach * reach
            }
        }
    }

    /// Contra una caja de centro (`px`, `py`) y semiejes (`phw`, `phh`).
    pub fn touches_box(&self, px: f32, py: f32, phw: f32, phh: f32) -> bool {
        match self.shape {
            Shape::Box { hw, hh } => box_box(self.x, self.y, hw, hh, px, py, phw, phh),
            Shape::Circle { r } => circle_box(self.x, self.y, r, px, py, phw, phh),
        }
    }
}

/// Las cajas de una tabla en un instante, con el jefe en un punto.
#[derive(Clone, Copy, Debug)]
pub struct HitPose<'a> {
    pub(super) boxes: &'a [Hitbox],
    pub(super) keys: &'a [HitKey],
    pub(super) x: f32,
    pub(super) y: f32,
    pub(super) phase: u8,
    pub(super) t: f32,
    pub(super) open: u32,
    pub(super) flip: bool,
}

impl<'a> HitPose<'a> {
    /// Abre las cajas `gated` cuyo bit (su indice en la tabla) este encendido.
    pub fn with_open(mut self, mask: u32) -> Self {
        self.open = mask;
        self
    }

    /// Refleja las cajas alrededor de la `x` del jefe. Las tablas se escriben mirando hacia un lado y el jefe dice cuando
    /// mira al otro: `flipped(self.scale < 0.0)`, o `flipped(self.facing != lado_de_la_tabla)`.
    pub fn flipped(mut self, flip: bool) -> Self {
        self.flip = flip;
        self
    }

    /// Cajas activas con su indice en la tabla (para la vista de depuracion o el editor).
    pub fn iter(self) -> impl Iterator<Item = (usize, PlacedBox)> + 'a {
        let open = move |i: usize| i < 32 && (self.open >> i) & 1 == 1;
        let boxes = self.boxes.iter().enumerate().filter(move |(i, b)| !b.gated || open(*i));
        boxes.filter_map(move |(i, b)| {
            let mut b = b.place(self.keys, self.x, self.y, self.phase, self.t)?;
            if self.flip {
                b.x = self.x - (b.x - self.x);
            }
            Some((i, b))
        })
    }

    /// Primera caja `Hurt` que toca el circulo: su indice distingue objetivos con vida propia (el Tren, los ojos del
    /// Diablo).
    pub fn hurtbox_hit(self, cx: f32, cy: f32, r: f32) -> Option<usize> {
        self.iter().find(|(_, b)| b.role.is_hurt() && b.touches_circle(cx, cy, r)).map(|(i, _)| i)
    }

    /// Primera caja `Hazard` que toca al jugador (centro `px`, `py`, semiejes `phw`, `phh`).
    pub fn hazard_hit(self, px: f32, py: f32, phw: f32, phh: f32) -> Option<usize> {
        self.iter().find(|(_, b)| b.role.is_hazard() && b.touches_box(px, py, phw, phh)).map(|(i, _)| i)
    }

    /// Una bala del jugador (circulo) da en alguna caja `Hurt` activa.
    pub fn circle_hits_hurtbox(self, cx: f32, cy: f32, r: f32) -> bool {
        self.hurtbox_hit(cx, cy, r).is_some()
    }

    /// El jugador toca alguna caja `Hazard` activa.
    pub fn box_hits_hazard(self, px: f32, py: f32, phw: f32, phh: f32) -> bool {
        self.hazard_hit(px, py, phw, phh).is_some()
    }
}

/// Collider de una parte de jefe en el mundo: circulo (`round`, radio en `hw`) o caja girada `ang` radianes.
#[derive(Clone, Copy, Debug, PartialEq)]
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

    pub fn tilted(x: f32, y: f32, degrees: f32, hw: f32, hh: f32) -> Self {
        Part { ang: degrees * (core::f32::consts::PI / 180.0), ..Part::boxed(HitRole::Both, x, y, hw, hh) }
    }

    pub const fn circle(x: f32, y: f32, r: f32) -> Self {
        Part { round: true, ..Part::boxed(HitRole::Both, x, y, r, r) }
    }

    /// Semiejes de la caja alineada que envuelve la forma (como `Collider2D.bounds`).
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

/// Interpola linealmente entre claves `[cuadro, valores...]`; fuera de rango se queda en el extremo.
pub fn sample_keys<const N: usize>(keys: &[[f32; N]], frame: f32) -> [f32; N] {
    let next = keys.iter().position(|k| k[0] >= frame).unwrap_or(keys.len() - 1);
    let (a, b) = (keys[next.saturating_sub(1)], keys[next]);
    let p = if b[0] > a[0] { ((frame - a[0]) / (b[0] - a[0])).clamp(0.0, 1.0) } else { 1.0 };
    let mut out = a;
    for (o, to) in out.iter_mut().zip(b) {
        *o += (to - *o) * p;
    }
    out
}

/// Lista de tamano fijo de `PlacedBox` para jefes cuyo numero de cajas cambia en cada cuadro.
#[derive(Clone, Copy)]
pub struct BoxList<const N: usize> {
    b: [PlacedBox; N],
    n: usize,
}

impl<const N: usize> Default for BoxList<N> {
    fn default() -> Self {
        Self::new()
    }
}

impl<const N: usize> BoxList<N> {
    pub const fn new() -> Self {
        let none = PlacedBox { x: 0.0, y: 0.0, shape: Shape::Circle { r: 0.0 }, role: HitRole::Hurt };
        BoxList { b: [none; N], n: 0 }
    }

    pub fn push(&mut self, b: PlacedBox) {
        if self.n < N {
            self.b[self.n] = b;
            self.n += 1;
        }
    }

    pub fn len(&self) -> usize {
        self.n
    }

    pub fn is_empty(&self) -> bool {
        self.n == 0
    }

    pub fn as_slice(&self) -> &[PlacedBox] {
        &self.b[..self.n]
    }
}
