//! `DicePalaceEightBallLevelPoolBall`: cae, espera y cruza la pantalla a saltos. Cada salto la voltea.
//!
//! No se mueve mientras corre su animacion de despegar ni la de girar en lo alto (`WaitForAnimationToEnd` dentro de `jump_cr`).
//! De pie (`flipped` falso) despega con `Jump` y gira con `JumpTurn`; de cabeza, con `UpsideDownJump` y `RightSideUpSmash_start`.
use super::props::BallProps;
use super::*;

pub const SMASH_START: u8 = 0;
pub const SMASH_LOOP: u8 = 1;
pub const SMASH_END: u8 = 2;
pub const IDLE: u8 = 3;
pub const JUMP: u8 = 4;
pub const JUMP_BOIL: u8 = 5;
pub const TURN: u8 = 6;
/// `JumpUpsideDownBoil`.
pub const FLIP_BOIL: u8 = 7;
pub const FLIP_SMASH: u8 = 8;
/// `UpsideDownSmashBoil`: solo despega al acabar una vuelta.
pub const FLIP_IDLE: u8 = 9;
pub const FLIP_JUMP: u8 = 10;
pub const FLIP_JUMP_BOIL: u8 = 11;

/// Duracion de cada clip en cuadros de 24 fps (los `Boil` van a 12).
const FRAMES: [f32; 12] = [8.0, 1.0, 7.0, 6.0, 5.0, 6.0, 7.0, 6.0, 6.0, 6.0, 5.0, 8.0];
/// `Level.Ground` (entero) + `OffsetY`.
pub const GROUND: f32 = -263.0 + 55.0;
/// Borde de la pantalla y, encima, medio dibujo del jefe (`Renderer.bounds.size.x / 2`, medido una vez en `Right_Idle`).
const FROM: (f32, f32) = (640.0, 360.0 + 271.5);
pub const HALF: f32 = 45.0;
/// `check_dying_cr`: ya cruzo la pantalla.
const GONE_X: f32 = 840.0;
const FLY_SPEED: f32 = 2500.0;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug, Default)]
pub enum Step {
    /// Entra por arriba, con media gravedad.
    #[default]
    Drop,
    Wait,
    /// Quieta en el suelo mientras despega.
    Leap,
    Air,
    /// Quieta en lo alto mientras gira.
    Turn,
    /// El jefe cayo: sale volando (`eight_ball_death_cr`).
    Flung,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Ball {
    pub x: f32,
    pub y: f32,
    vx: f32,
    vy: f32,
    /// Segundos en el clip.
    pub t: f32,
    /// Sombra (en el suelo, bajo la bola) y polvo (donde cayo): sitio y segundos encendidos; negativo = apagados.
    pub shadow: (f32, f32),
    pub dust: (f32, f32),
    left: u16,
    /// Tipo, que tambien es su dibujo (`SetVariation`).
    pub kind: u8,
    pub clip: u8,
    pub step: Step,
    pub on: bool,
    pub flipped: bool,
    rising: bool,
    /// Triggers `Jump`, `Turn` y `Smash`.
    jump: bool,
    turn: bool,
    smash: bool,
}

impl Slot for Ball {
    fn is_free(&self) -> bool {
        !self.on
    }
}

impl Ball {
    pub fn new(p: &BallProps, kind: u8, from_left: bool) -> Ball {
        let side = if from_left { 1.0 } else { -1.0 };
        Ball {
            x: -side * FROM.0,
            y: FROM.1,
            vx: side * p.across,
            vy: p.up,
            kind,
            on: true,
            shadow: (0.0, -1.0),
            dust: (0.0, -1.0),
            ..Ball::default()
        }
    }

    pub fn solid(&self) -> bool {
        self.on && self.step != Step::Flung
    }

    fn land(&mut self) {
        (self.y, self.smash) = (GROUND, true);
        self.dust = (self.x, 0.0);
    }

    /// `jump_cr` y `check_dying_cr` en `Update`.
    pub fn think(&mut self, p: &BallProps, dt: f32) {
        match self.step {
            Step::Drop if self.y > GROUND => {
                self.vy -= p.gravity / 2.0 * dt;
                self.y += self.vy * dt;
            }
            Step::Drop => {
                self.land();
                (self.step, self.left) = (Step::Wait, wait_frames(p.delay));
            }
            Step::Wait => {
                self.left -= 1;
                if self.left == 0 {
                    (self.step, self.jump) = (Step::Leap, true);
                    (self.vy, self.rising) = (p.up, true);
                    self.shadow.1 = -1.0;
                }
            }
            Step::Air => self.fly(p, dt),
            Step::Flung => {
                self.x += self.vx * dt;
                self.y += self.vy * dt;
                self.on = self.x.abs() < 900.0 && self.y.abs() < 700.0;
            }
            Step::Leap | Step::Turn => {}
        }
        if self.solid() && self.x * self.vx > 0.0 && self.x.abs() > GONE_X {
            self.on = false;
        }
    }

    /// Una vuelta del `while (jumping)`.
    fn fly(&mut self, p: &BallProps, dt: f32) {
        self.shadow.0 = self.x;
        self.vy -= p.gravity * dt;
        self.x += self.vx * dt;
        self.y += self.vy * dt;
        if self.vy < 0.0 && self.rising {
            (self.rising, self.turn, self.step) = (false, true, Step::Turn);
        } else {
            self.touch_down(p);
        }
    }

    fn touch_down(&mut self, p: &BallProps) {
        if self.vy < 0.0 && self.y <= GROUND {
            self.land();
            self.flipped = !self.flipped;
            // `yield return null` antes de volver a esperar
            (self.step, self.left) = (Step::Wait, wait_frames(p.delay) + 1);
        }
    }

    /// Un paso del Animator.
    pub fn animate(&mut self, dt: f32) {
        for fx in [&mut self.shadow.1, &mut self.dust.1] {
            if *fx >= 0.0 {
                *fx += dt;
            }
        }
        let now = match self.clip {
            SMASH_LOOP if core::mem::take(&mut self.smash) => Some(SMASH_END),
            FLIP_BOIL if core::mem::take(&mut self.smash) => Some(FLIP_SMASH),
            IDLE if core::mem::take(&mut self.jump) => Some(JUMP),
            JUMP_BOIL if core::mem::take(&mut self.turn) => Some(TURN),
            FLIP_JUMP_BOIL if core::mem::take(&mut self.turn) => Some(SMASH_START),
            _ => None,
        };
        if let Some(clip) = now {
            (self.clip, self.t) = (clip, 0.0);
            return;
        }
        let Some(rest) = lap(&mut self.t, dt, FRAMES[self.clip as usize] / 24.0) else { return };
        self.clip = match self.clip {
            SMASH_START => SMASH_LOOP,
            SMASH_END => IDLE,
            JUMP => JUMP_BOIL,
            TURN => FLIP_BOIL,
            FLIP_SMASH => FLIP_IDLE,
            FLIP_IDLE if core::mem::take(&mut self.jump) => FLIP_JUMP,
            FLIP_JUMP => FLIP_JUMP_BOIL,
            same => same,
        };
        self.t = rest;
    }

    /// Las esperas de animacion usan `WaitForEndOfFrame`: siguen en el mismo cuadro en que el Animator cambia de clip.
    pub fn end_of_frame(&mut self, p: &BallProps, dt: f32) {
        match (self.step, self.clip) {
            (Step::Leap, JUMP_BOIL | FLIP_JUMP_BOIL) => {
                self.step = Step::Air;
                (self.shadow.1, self.dust.1) = (0.0, -1.0);
                self.fly(p, dt);
            }
            (Step::Turn, FLIP_BOIL | SMASH_LOOP) => {
                self.step = Step::Air;
                self.touch_down(p);
            }
            _ => {}
        }
    }

    /// `EightBallDead`: `degrees` es `Random.Range(0, 360)`, entero.
    pub fn fling(&mut self, degrees: i32) {
        let a = degrees as f32 * (core::f32::consts::PI / 180.0);
        (self.vx, self.vy) = (crate::math::cosf(a) * FLY_SPEED, crate::math::sinf(a) * FLY_SPEED);
        self.step = Step::Flung;
    }
}
