//! Las cajas de una `HitTable` evaluadas en un instante y un punto, y sus choques.
use super::super::common::{box_box, circle_box};
use super::{HitKey, HitRole, Hitbox, Shape};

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
