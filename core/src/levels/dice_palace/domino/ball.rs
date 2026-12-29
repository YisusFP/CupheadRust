//! `DicePalaceDominoLevelBouncyBall`: rebota en el techo y el suelo hasta que la rompe la pared del fondo.
use super::*;
use crate::math::{cosf, sinf};

pub const R: f32 = 27.0;
/// Color (`Variation`).
pub const BLUE: u8 = 1;
pub const ORANGE: u8 = 2;
pub const PINK: u8 = 3;
/// `RotationFactor`: grados por segundo del dibujo.
const SPIN: f32 = 180.0;
/// `WaitForSeconds` tras cada rebote.
const BLIND: f32 = 1.0;

/// Borde que mira `checkCollisions_cr`, en el orden del original.
const CEILING: u8 = 0;
const GROUND: u8 = 1;
const RIGHT: u8 = 2;
const LEFT: u8 = 3;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Ball {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    /// Segundos desde que nacio y desde el ultimo rebote.
    pub t: f32,
    pub since: f32,
    /// Cuadros que le faltan para volver a mirar los bordes.
    left: u16,
    /// Borde que sigue.
    next: u8,
    /// 0 = casilla libre.
    pub look: u8,
}

impl Slot for Ball {
    fn is_free(&self) -> bool {
        self.look == 0
    }
}

impl Ball {
    pub fn new((x, y): (f32, f32), angle: f32, up: bool, speed: f32, look: u8) -> Ball {
        let a = angle * (core::f32::consts::PI / 180.0);
        let (vx, vy) = (-cosf(a) * speed, if up { sinf(a) } else { -sinf(a) } * speed);
        Ball { x, y, vx, vy, since: 1.0, look, ..Ball::default() }
    }

    /// `move_cr` y `checkCollisions_cr`; en el cuadro en que nace ya corren una vez.
    pub fn fly(mut self, dt: f32) -> Ball {
        self.step(dt);
        self
    }

    /// Un cuadro; `true` si reboto en el techo o el suelo.
    fn step(&mut self, dt: f32) -> bool {
        self.t += dt;
        self.since += dt;
        self.x += self.vx * dt;
        self.y += self.vy * dt;
        self.left = self.left.saturating_sub(1);
        if self.left > 0 {
            return false;
        }
        // al despertar sigue con el borde siguiente, sin volver a empezar
        for edge in core::mem::take(&mut self.next)..=LEFT {
            let out = match edge {
                CEILING => self.y > CEILING_Y,
                GROUND => self.y < GROUND_Y,
                RIGHT => self.x > SIDE,
                _ => self.x < -SIDE,
            };
            if out {
                (self.left, self.next) = (wait_frames(BLIND), (edge + 1) % (LEFT + 1));
                if edge >= RIGHT {
                    self.vx = -self.vx;
                    return false;
                }
                self.vy = -self.vy;
                self.since = 0.0;
                return true;
            }
        }
        false
    }

    /// Grados que ha girado el dibujo.
    pub fn spin(&self) -> f32 {
        self.t * SPIN % 360.0
    }

    pub fn hits(&self, x: f32, y: f32, hw: f32, hh: f32) -> bool {
        self.look != 0 && circle_box(self.x, self.y, R, x, y, hw, hh)
    }
}

impl DominoState {
    pub(super) fn step_balls(&mut self, rng: &mut u32, dt: f32) {
        let wall = self.floor.wall_edge();
        for i in 0..self.balls.used() {
            let mut b = self.balls[i];
            if b.is_free() {
                continue;
            }
            // `OnCollisionWalls` llega con la fisica, antes de moverse
            if b.x - R <= wall + TOUCH {
                self.balls[i].look = 0;
                self.pop_ball(b.x, b.y, rng);
                continue;
            }
            if b.step(dt) {
                self.cue(Cue::Bounce);
                let top = b.y > 0.0;
                self.fx.add(Fx::hit(b.x, b.y, top, rng));
            }
            self.balls[i] = b;
        }
        self.balls.trim();
    }

    /// `Die`: tambien al hacerle parry.
    pub(super) fn pop_ball(&mut self, x: f32, y: f32, rng: &mut u32) {
        self.cue(Cue::Bounce);
        self.fx.add(Fx::blast(x, y, rng));
    }
}
