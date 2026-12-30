//! `BaronessLevelCupcake`: salta, se enrosca arriba, cae de plano y (en Regular y Expert) levanta salpicaduras.
use super::boxes::{BoxList, rect};
use super::cupcake_boxes::{self, CURL_FRAMES, FALL_FRAMES, FLAT_FRAMES, START_FRAMES, UP_FRAMES};
use super::shots::{self, Shots};
use super::*;

const UP: f32 = 1800.0;
const DOWN: f32 = 2500.0;
/// `360 - offset` y `Level.Ground + 120`.
const TOP_Y: f32 = 110.0;
const LAND_Y: f32 = FLOOR + 120.0;
const WALL: f32 = 540.0;
/// Evento `FireBullets` de `slam_flat` (cuadro del clip).
const SPLASH_FRAME: u32 = 5;
/// `LaunchOffset` del prefab: a donde salta el transform antes de despegar.
const LAUNCH: (f32, f32) = (-190.0, -111.0);
/// `DeathRoot`: el del clip de muerte y el que usan las salpicaduras (212544 f1590).
pub const DEATH_ROOT: (f32, f32) = (-169.0, 248.0);
const SPLASH_ROOT: f32 = -155.0;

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
        // Steam: sale agachado, ya desplazado por `LaunchOffset` (212544 f1530)
        let (x, y) = (EMERGE.0 + 200.0 + LAUNCH.0, EMERGE.1 + LAUNCH.1);
        let mut c = Cupcake { x, y, mode: Mode::Start, t: 0.0, right: false, speed: 0.0, index: 0 };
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

    /// Cuadro (60 por segundo) dentro de la pose.
    fn frame(&self) -> u32 {
        (self.t * 60.0 + 0.5) as u32
    }

    fn set(&mut self, mode: Mode) {
        self.mode = mode;
        self.t = 0.0;
    }

    /// `held`: con un golpe de super se para su dibujo y no avanza ni cae, pero si venia subiendo sigue subiendo.
    pub fn step(&mut self, p: &props::Cupcake, shots: &mut Shots, held: bool, dt: f32) {
        // en el aplastado `hold` es un `WaitForSeconds`: corre igual
        if !held || self.mode == Mode::Hold {
            self.t += dt;
        }
        let n = self.frame();
        match self.mode {
            Mode::Up => {
                if self.y < TOP_Y {
                    let run = if held { 0.0 } else { self.speed * dt };
                    self.x += if self.right { run } else { -run };
                    self.y += UP * dt;
                    if (self.x < -WALL && !self.right) || (self.x > WALL && self.right) {
                        self.right = !self.right;
                    }
                } else if n >= UP_FRAMES {
                    self.set(Mode::Curl);
                }
            }
            Mode::Curl if n >= CURL_FRAMES => self.set(Mode::Down),
            Mode::Down => {
                if !held {
                    self.y = (self.y - DOWN * dt).max(LAND_Y);
                }
                if n >= FALL_FRAMES && self.y <= LAND_Y {
                    self.set(Mode::Flat);
                }
            }
            Mode::Flat => {
                if p.splashes && n == SPLASH_FRAME && !held {
                    shots::splashes(shots, self.x + SPLASH_ROOT * self.scale());
                }
                if n >= FLAT_FRAMES {
                    self.next_speed(p);
                    self.set(Mode::Hold);
                }
            }
            // `hold` cuenta desde que cae: incluye el aplastado
            Mode::Hold if n + FLAT_FRAMES >= (p.hold * 60.0 + 0.5) as u32 => self.set(Mode::Start),
            Mode::Start if n >= START_FRAMES => {
                self.set(Mode::Up);
            }
            _ => {}
        }
        if self.mode == Mode::Start && self.t == 0.0 {
            self.x += LAUNCH.0 * self.scale();
            self.y += LAUNCH.1;
        }
    }

    /// El `BoxCollider` hijo cambia cuadro a cuadro en cada clip (curvas `m_Size`/`m_Offset`, medidas en Steam).
    pub fn boxes(&self, out: &mut BoxList) {
        let n = self.frame() as usize;
        let at = |t: &[(f32, f32, f32, f32)]| t[n.min(t.len() - 1)];
        let (ox, oy, w, h) = match self.mode {
            Mode::Start => at(&cupcake_boxes::START),
            Mode::Up => at(&cupcake_boxes::UP),
            Mode::Curl => at(&cupcake_boxes::CURL),
            Mode::Down => at(&cupcake_boxes::FALL),
            Mode::Flat => at(&cupcake_boxes::FLAT),
            Mode::Hold => cupcake_boxes::HOLD,
        };
        out.push(rect(self.x + ox * self.scale(), self.y + oy, w, h, HitRole::Both));
    }
}
