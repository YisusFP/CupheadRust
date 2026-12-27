//! `TrainLevelPlatform`: el vagon salta entre tres posiciones al parrear una de sus valvulas (o al caerle encima un
//! bloque o una calavera). `TrainLevelTrackBumper` le da un bote de 3 px cada 45 cuadros.
use super::*;

pub const HALF_W: f32 = 242.5;
/// `transform.y` de `HandCar`; la tapa queda 15 px abajo y el collider (485 x 50) centrado 40 px abajo.
const CART_Y: f32 = -238.0;
pub const VALVE_R: f32 = 20.0;
/// Valvulas respecto del vagon (mundo: -623/-148 con el vagon a la izquierda; y = -198).
const VALVE_LEFT: f32 = -233.0;
const VALVE_RIGHT: f32 = 242.0;
const VALVE_DY: f32 = 40.0;
const SPACING: f32 = 390.0;
/// Segundos del viaje (easeOutCubic).
const MOVE_TIME: f32 = 1.5;
/// Fase del bache: `d = (x + 3160 + 6000 t) % 4500` (235541: -236.94 en f18 con el vagon en -390).
const BUMP_PHASE: f32 = 3160.0;

pub const LEFT: u8 = 0;
pub const RIGHT: u8 = 1;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Cart {
    /// 0 izquierda, 1 centro, 2 derecha.
    pub pos: u8,
    pub moving: bool,
    pub x: f32,
    pub y: f32,
    from: f32,
    t: f32,
    dx: f32,
    dy: f32,
}

impl Cart {
    pub fn new() -> Self {
        Cart { pos: 0, moving: false, x: -SPACING, y: CART_Y, from: -SPACING, t: 0.0, dx: 0.0, dy: 0.0 }
    }

    pub fn top(&self) -> f32 {
        self.y - 15.0
    }

    pub fn surface(&self) -> MovingPlatform {
        MovingPlatform::with_delta(self.x, self.top(), HALF_W, self.dx, self.dy)
    }

    /// Segundos del viaje en curso (0 = quieto).
    pub fn trip(&self) -> f32 {
        if self.moving { self.t } else { 0.0 }
    }

    /// Centro de una valvula (`LEFT` / `RIGHT`).
    pub fn valve(&self, side: u8) -> (f32, f32) {
        let off = if side == LEFT { VALVE_LEFT } else { VALVE_RIGHT };
        (self.x + off, self.y + VALVE_DY)
    }

    /// El circulo toca el cuerpo del vagon.
    pub fn touches(&self, x: f32, y: f32, r: f32) -> bool {
        circle_box(x, y, r, self.x, self.y - 40.0, HALF_W, 25.0)
    }

    /// La valvula que toca el circulo, si estan encendidas.
    pub fn valve_at(&self, x: f32, y: f32, r: f32) -> Option<u8> {
        if self.moving {
            return None;
        }
        [LEFT, RIGHT].into_iter().find(|&s| {
            let (vx, vy) = self.valve(s);
            let (dx, dy) = (x - vx, y - vy);
            dx * dx + dy * dy <= (r + VALVE_R) * (r + VALVE_R)
        })
    }

    /// `OnLeft` / `OnRight`.
    pub fn activate(&mut self, side: u8) {
        if self.moving {
            return;
        }
        self.pos = match (side, self.pos) {
            (LEFT, 2) => 1,
            (LEFT, _) => 0,
            (_, 0) => 1,
            _ => 2,
        };
        (self.moving, self.from, self.t) = (true, self.x, 0.0);
    }

    pub fn step(&mut self, clock: f32, dt: f32) {
        let (old_x, old_y) = (self.x, self.y);
        if self.moving {
            self.t += dt;
            let to = (self.pos as f32 - 1.0) * SPACING;
            self.x = self.from + (to - self.from) * ease_out_cubic(self.t / MOVE_TIME);
            if reached(self.t, MOVE_TIME * 60.0) {
                (self.x, self.moving) = (to, false);
            }
        }
        let d = fmod(self.x + BUMP_PHASE + 6000.0 * clock, 4500.0);
        let bump = if (0.0..600.0).contains(&d) { sinf(d / 600.0 * core::f32::consts::PI) * 3.0 } else { 0.0 };
        self.y = CART_Y + bump;
        (self.dx, self.dy) = (self.x - old_x, self.y - old_y);
    }
}
