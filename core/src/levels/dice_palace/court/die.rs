//! `DicePalaceMainLevelDice`: el dado flota en un ocho sobre la mesa; el parry elige el numero que se este viendo.
use super::props::DICE_SPEED;
use crate::math::{cosf, sinf};

pub const HALF: (f32, f32) = (45.5, 47.0);
/// `loopSize`.
const LOOP: f32 = 20.0;
/// Centro de la primera vuelta: `GameSetup` mueve el pivote (54, -147) a donde quedo el dado en su primer cuadro.
const PIVOT: (f32, f32) = (34.0, -146.5);

pub const HIDDEN: u8 = 0;
pub const SPIN: u8 = 1;
/// Muestra el numero elegido.
pub const CHOICE: u8 = 2;
/// Se deshace.
pub const GONE: u8 = 3;

/// Segundos que se ve cada numero mientras gira (8 cuadros a 30 fps).
const FACE: f32 = 8.0 / 30.0;
const CHOICE_LEN: f32 = 35.0 / 24.0;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Die {
    pub x: f32,
    pub y: f32,
    angle: f32,
    /// Segundos en el clip.
    pub t: f32,
    /// Vuelta del ocho.
    second: bool,
    pub clip: u8,
    /// Gira 1, 3, 2 en vez de 1, 2, 3.
    pub reverse: bool,
    /// Collider encendido: se puede parrear.
    pub on: bool,
    hit: bool,
    /// `waitingToRoll`.
    pub waiting: bool,
    /// Numero elegido (1..=3).
    pub roll: u8,
}

impl Die {
    /// `t` = segundos que ya lleva la escena.
    pub fn new(t: f32) -> Die {
        let mut d = Die {
            x: 0.0,
            y: 0.0,
            angle: 0.0,
            t: 0.0,
            second: false,
            clip: HIDDEN,
            reverse: false,
            on: false,
            hit: false,
            waiting: true,
            roll: 0,
        };
        d.float(t);
        d
    }

    /// `move_cr`.
    pub fn float(&mut self, dt: f32) {
        const TURN: f32 = core::f32::consts::TAU;
        self.angle += DICE_SPEED * dt;
        if self.angle > TURN {
            self.second = !self.second;
            self.angle -= TURN;
        }
        let (c, s) = (cosf(self.angle) * LOOP, sinf(self.angle) * LOOP);
        self.x = if self.second { PIVOT.0 - 2.0 * LOOP + c } else { PIVOT.0 - c };
        self.y = PIVOT.1 + s;
    }

    /// `StartRoll`. El Animator tarda tres cuadros en mostrar el 1: atiende el trigger, pasa por el estado vacio `StartRoll` y
    /// entra en `SpinOne` (Steam 000133 f1245 y 001052 f1257: ya con el 2 o el 3 a la vista la ficha caeria en otra casilla).
    pub fn start(&mut self, reverse: bool) {
        (self.clip, self.t) = (SPIN, -3.0 / 60.0);
        (self.reverse, self.waiting, self.on, self.hit) = (reverse, true, true, false);
    }

    /// Numero que se ve ahora (1..=3).
    pub fn face(&self) -> u8 {
        if self.clip != SPIN {
            return self.roll.max(1);
        }
        match (self.t / FACE) as u32 % 3 {
            0 => 1,
            1 if self.reverse => 3,
            1 => 2,
            _ if self.reverse => 2,
            _ => 3,
        }
    }

    /// `OnParryPostPause`: el trigger `Hit` se atiende en el siguiente paso del Animator.
    pub fn parry(&mut self) {
        (self.on, self.hit) = (false, true);
    }

    /// Un paso del Animator.
    pub fn animate(&mut self, dt: f32) {
        if self.clip == SPIN && core::mem::take(&mut self.hit) {
            self.roll = self.face();
            (self.clip, self.t, self.waiting) = (CHOICE, 0.0, false);
            return;
        }
        self.t += dt;
        if self.clip == CHOICE && self.t >= CHOICE_LEN {
            (self.clip, self.t) = (GONE, self.t - CHOICE_LEN);
        }
    }
}
