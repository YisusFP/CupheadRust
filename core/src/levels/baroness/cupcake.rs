//! `BaronessLevelCupcake`: salta, se enrosca arriba, cae de plano y (en Regular y Expert) levanta salpicaduras.
use super::boxes::{BoxList, rect};
use super::shots::{self, Shots};
use super::*;

const UP: f32 = 1800.0;
const DOWN: f32 = 2500.0;
/// `360 - offset` y `Level.Ground + 120`.
const TOP_Y: f32 = 110.0;
const LAND_Y: f32 = FLOOR + 120.0;
const WALL: f32 = 540.0;
/// Clips `cupcake_slam_*`.
const CURL: f32 = 0.667;
const FLAT: f32 = 0.25;
const START: f32 = 0.125;
/// Evento `FireBullets` de `slam_flat`.
const SPLASH_AT: f32 = 0.083;
/// `LaunchOffset` del prefab: a donde salta el transform antes de despegar.
const LAUNCH: (f32, f32) = (-190.0, -111.0);
/// `DeathRoot`.
pub const DEATH_ROOT: (f32, f32) = (-169.0, 248.0);

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Mode {
    Up,
    Curl,
    Down,
    Flat,
    Hold,
    Start,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Cupcake {
    pub x: f32,
    pub y: f32,
    pub mode: Mode,
    /// Reloj de la pose.
    pub t: f32,
    pub right: bool,
    speed: f32,
    index: u8,
}

impl Cupcake {
    pub fn new(p: &props::Cupcake) -> Self {
        let mut c =
            Cupcake { x: EMERGE.0 + 200.0, y: EMERGE.1, mode: Mode::Up, t: 0.0, right: false, speed: 0.0, index: 0 };
        c.next_speed(p);
        c
    }

    /// `select_x_speed_cr`: solo usa `XSpeedString[0]`, en orden.
    fn next_speed(&mut self, p: &props::Cupcake) {
        let line = p.x_speed[0];
        let n = line.split(',').count() as u8;
        self.speed = script::num(line.split(',').nth(self.index as usize).unwrap_or("0"));
        self.index = (self.index + 1) % n;
    }

    /// 1 mirando a la izquierda, -1 a la derecha.
    pub fn scale(&self) -> f32 {
        if self.right { -1.0 } else { 1.0 }
    }

    fn set(&mut self, mode: Mode) {
        self.mode = mode;
        self.t = 0.0;
    }

    pub fn step(&mut self, p: &props::Cupcake, shots: &mut Shots, dt: f32) {
        let t0 = self.t;
        self.t += dt;
        match self.mode {
            Mode::Up => {
                if self.y < TOP_Y {
                    self.x += if self.right { self.speed * dt } else { -self.speed * dt };
                    self.y += UP * dt;
                    if (self.x < -WALL && !self.right) || (self.x > WALL && self.right) {
                        self.right = !self.right;
                    }
                } else {
                    self.set(Mode::Curl);
                }
            }
            Mode::Curl if self.t >= CURL => self.set(Mode::Down),
            Mode::Down => {
                self.y -= DOWN * dt;
                if self.y <= LAND_Y {
                    self.y = LAND_Y;
                    self.set(Mode::Flat);
                }
            }
            Mode::Flat => {
                if p.splashes && t0 < SPLASH_AT && self.t >= SPLASH_AT {
                    shots::splashes(shots, self.x + DEATH_ROOT.0 * self.scale());
                }
                if self.t >= FLAT {
                    self.next_speed(p);
                    self.set(Mode::Hold);
                }
            }
            Mode::Hold if self.t >= p.hold => self.set(Mode::Start),
            Mode::Start if self.t >= START => {
                self.x += LAUNCH.0 * self.scale();
                self.y += LAUNCH.1;
                self.set(Mode::Up);
            }
            _ => {}
        }
    }

    /// El `BoxCollider` hijo cambia con cada clip (curvas `m_Size`/`m_Offset`).
    pub fn boxes(&self, out: &mut BoxList) {
        let (ox, oy, w, h) = match self.mode {
            Mode::Up if self.t < 0.2 => (0.0, 0.0, 89.0, 351.2),
            Mode::Up => (0.0, 83.3, 89.0, 167.4),
            Mode::Curl => (-13.2, -24.2, 133.1, 109.4),
            Mode::Down => (4.2, -59.5, 70.8, 178.3),
            Mode::Flat | Mode::Hold => (-153.6, -70.0, 250.0, 110.0),
            Mode::Start => (0.0, 0.0, 78.7, 314.0),
        };
        out.push(rect(self.x + ox * self.scale(), self.y + oy, w, h, HitRole::Both));
    }
}
