//! Colliders de los prefabs y de `scene_level_baroness.unity`: (desplazamiento, semiejes) respecto del transform.
use super::super::hitbox::{HitRole, PlacedBox, Shape};

/// Cajas de lo que hay en pantalla en un cuadro (el waffle abierto es lo que mas ocupa: centro, boca y 8 trozos).
#[derive(Clone, Copy)]
pub struct BoxList {
    b: [PlacedBox; 10],
    n: usize,
}

impl BoxList {
    pub fn new() -> Self {
        let none = PlacedBox { x: 0.0, y: 0.0, shape: Shape::Circle { r: 0.0 }, role: HitRole::Hurt };
        BoxList { b: [none; 10], n: 0 }
    }

    pub fn push(&mut self, b: PlacedBox) {
        if self.n < self.b.len() {
            self.b[self.n] = b;
            self.n += 1;
        }
    }

    pub fn as_slice(&self) -> &[PlacedBox] {
        &self.b[..self.n]
    }
}

pub fn rect(x: f32, y: f32, w: f32, h: f32, role: HitRole) -> PlacedBox {
    PlacedBox { x, y, shape: Shape::Box { hw: w * 0.5, hh: h * 0.5 }, role }
}

pub fn ball(x: f32, y: f32, r: f32, role: HitRole) -> PlacedBox {
    PlacedBox { x, y, shape: Shape::Circle { r }, role }
}

/// `BaronessShootPoint`: la cabeza asomada arriba del castillo.
pub fn head_box() -> PlacedBox {
    rect(474.0, 197.0, 177.6, 310.4, HitRole::Hurt)
}

/// `BaronessPhase2`: la Baronesa durante la persecucion.
pub fn chase_hurt_box() -> PlacedBox {
    rect(436.2, 168.47, 178.0, 215.6, HitRole::Hurt)
}

/// `CastleDamagePhase2`: el frente del castillo lastima.
pub fn castle_wall_box() -> PlacedBox {
    rect(543.64, 2.85, 230.48, 789.64, HitRole::Hazard)
}
