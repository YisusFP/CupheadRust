//! Colliders animados del avion (`MidLayer/Collider` y `SawColliderA/B/C` de los `.anim` de `saw_*`).
use super::airplane::{Flight, SAW_CONTINUE};
use super::*;

/// Clave: cuadro (a 60 Hz), x, y respecto del transform (con sierras a la derecha) y giro en grados.
type Key = (u16, f32, f32, f32);

const A_OUT: &[Key] = &[
    (0, 136.0, 306.0, 0.0),
    (15, 539.0, 42.0, 0.0),
    (20, 423.0, 243.0, 0.0),
    (25, 380.0, 282.0, 0.0),
    (28, 228.0, 323.0, 0.0),
];
const B_OUT: &[Key] = &[
    (0, 303.0, 129.0, 43.8),
    (12, 461.0, -165.0, -54.1),
    (15, 475.0, -54.0, -33.0),
    (20, 411.0, 81.0, -6.2),
    (25, 388.0, 150.0, 1.9),
    (28, 335.0, 130.0, 28.4),
];
const C_OUT: &[Key] = &[
    (0, 269.0, -81.0, -38.2),
    (12, 192.0, -269.0, -81.2),
    (15, 198.0, -262.0, -69.8),
    (20, 196.0, -221.0, -57.3),
    (25, 233.0, -179.0, -51.8),
    (28, 238.0, -147.0, -43.0),
];
const A_IN: &[Key] = &[(0, 136.0, 306.0, 0.0), (5, 305.0, 311.0, 0.0), (10, 431.0, 241.0, 0.0), (18, 542.0, 44.0, 0.0)];
const B_IN: &[Key] = &[(0, 295.0, 137.0, 44.1), (5, 366.0, 84.0, 13.8), (10, 448.0, 4.0, -18.3)];
const C_IN: &[Key] =
    &[(0, 269.0, -81.0, -38.2), (8, 263.0, -151.0, -50.5), (13, 220.0, -229.0, -63.3), (18, 226.0, -247.0, -72.9)];
/// Radio de A: valor del `.anim` por la escala 1.064.
const A_RADIUS_OUT: &[(u16, f32)] = &[(0, 190.2), (18, 114.7), (20, 150.6), (25, 168.6), (28, 189.2)];
/// Semiejes locales de B y C.
const B_HALF: (f32, f32) = (65.65, 150.65);
const C_HALF: (f32, f32) = (56.3, 221.5);
/// Borde de arriba del collider del cuerpo (poligono del domo) y su fondo.
const DOME: [(f32, f32); 7] = [
    (-569.0, -350.0),
    (-486.0, -263.0),
    (-302.0, -230.0),
    (2.0, -213.0),
    (340.0, -233.0),
    (500.0, -272.0),
    (570.0, -321.0),
];
const DOME_BOTTOM: f32 = -385.0;

fn key(keys: &[Key], t: u16) -> (f32, f32, f32) {
    let i = keys.iter().position(|k| k.0 >= t).unwrap_or(keys.len() - 1);
    let (a, b) = (keys[i.saturating_sub(1)], keys[i]);
    let k = if b.0 > a.0 { f32::from(t.clamp(a.0, b.0) - a.0) / f32::from(b.0 - a.0) } else { 1.0 };
    (a.1 + (b.1 - a.1) * k, a.2 + (b.2 - a.2) * k, a.3 + (b.3 - a.3) * k)
}

/// Una sierra: circulo (`hh == 0`, radio `hw`) o caja girada.
#[derive(Clone, Copy)]
pub struct Saw {
    pub x: f32,
    pub y: f32,
    pub hw: f32,
    pub hh: f32,
    /// Radianes.
    pub angle: f32,
}

impl Saw {
    pub fn touches_box(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        if self.hh == 0.0 {
            circle_box(self.x, self.y, self.hw, px, py, hw, hh)
        } else {
            obb_box(self.x, self.y, self.hw, self.hh, self.angle, px, py, hw, hh)
        }
    }
}

impl BeeState {
    /// Las sierras activas en este cuadro (A, B y C).
    pub fn saws(&self) -> [Option<Saw>; 3] {
        let p = &self.plane;
        let flip = if p.right { 1.0 } else { -1.0 };
        let place = |(x, y, deg): (f32, f32, f32), half: (f32, f32)| Saw {
            x: p.x + x * flip,
            y: p.y + y,
            hw: half.0,
            hh: half.1,
            angle: deg * flip * (core::f32::consts::PI / 180.0),
        };
        let radius = |t: u16| {
            let r = A_RADIUS_OUT.iter().rev().find(|k| k.0 <= t).map_or(190.2, |k| k.1);
            (r, 0.0)
        };
        match p.flight {
            Flight::Swipe | Flight::SwipeHold if p.swipe_t < SAW_CONTINUE => {
                let t = p.swipe_t;
                [
                    (t >= 15).then(|| place(key(A_OUT, t), radius(t))),
                    (t >= 12).then(|| place(key(B_OUT, t), B_HALF)),
                    (t >= 12).then(|| place(key(C_OUT, t), C_HALF)),
                ]
            }
            Flight::Swipe | Flight::SwipeHold => {
                // `saw_loop`: solo A se mece (137,303 ↔ 152,323 cada 20 cuadros)
                let k = f32::from((p.swipe_t - SAW_CONTINUE) % 20) / 20.0;
                let k = if k < 0.25 { k * 4.0 } else { (1.0 - k) / 0.75 };
                [
                    Some(place((137.0 + 15.0 * k, 303.0 + 20.0 * k, 0.0), radius(28))),
                    Some(place(key(B_OUT, 28), B_HALF)),
                    Some(place(key(C_OUT, 28), C_HALF)),
                ]
            }
            Flight::SawEnd => {
                let t = p.t;
                [
                    (t < 18).then(|| place(key(A_IN, t), (if t < 10 { 190.2 } else { 145.3 }, 0.0))),
                    (t < 10).then(|| place(key(B_IN, t), B_HALF)),
                    (t < 18).then(|| place(key(C_IN, t), C_HALF)),
                ]
            }
            _ => [None; 3],
        }
    }

    /// El domo del avion toca la caja del jugador.
    pub fn dome_touches(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let p = &self.plane;
        if matches!(p.flight, Flight::Away | Flight::Dead) {
            return false;
        }
        // desplazamiento y ancho segun el clip
        let (dx, dy, sx) = match p.flight {
            Flight::SawStart | Flight::SawMove | Flight::SawWarn => (111.0, -11.0, 1.0),
            Flight::Swipe | Flight::SwipeHold => {
                let k = f32::from(p.swipe_t.min(SAW_CONTINUE)) / f32::from(SAW_CONTINUE);
                (123.0 - 397.0 * k, -18.0 - 15.0 * k, 1.0 - 0.425 * k)
            }
            _ => (0.0, 0.0, 1.0),
        };
        let flip = if p.right { 1.0 } else { -1.0 };
        // caja del jugador en las coordenadas del domo
        let local = (px - p.x - dx * flip) * flip / sx;
        let half = hw / sx;
        let (left, right) = (local - half, local + half);
        let (first, last) = (DOME[0].0, DOME[DOME.len() - 1].0);
        if right < first || left > last || py + hh < p.y + DOME_BOTTOM + dy {
            return false;
        }
        // el punto mas alto del borde bajo la caja
        let at = |x: f32| {
            let i = DOME.iter().position(|d| d.0 >= x).unwrap_or(DOME.len() - 1).max(1);
            let (a, b) = (DOME[i - 1], DOME[i]);
            a.1 + (b.1 - a.1) * ((x - a.0) / (b.0 - a.0)).clamp(0.0, 1.0)
        };
        let top = at(2.0f32.clamp(left.max(first), right.min(last)));
        py - hh < p.y + top + dy
    }
}
