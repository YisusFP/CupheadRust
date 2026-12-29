//! `KingDice.controller`: el Animator del Rey Dado. Las transiciones con `exitTime = 1` esperan el final de la vuelta en
//! curso y el sobrante pasa al clip siguiente.
use super::arms;
use crate::math::floorf;

pub const INTRO: u8 = 0;
pub const IDLE: u8 = 1;
pub const REVEAL: u8 = 2;
pub const REVEAL_2: u8 = 3;
pub const EAGER_START: u8 = 4;
pub const EAGER_LEFT: u8 = 5;
pub const TO_RIGHT: u8 = 6;
pub const EAGER_RIGHT: u8 = 7;
pub const TO_LEFT: u8 = 8;
pub const EAGER_TO_REVEAL: u8 = 9;
pub const EAT: u8 = 10;
pub const EAT_END: u8 = 11;
pub const ATTACK: u8 = 12;
pub const ATTACK_LOOP: u8 = 13;
pub const ATTACK_END: u8 = 14;
pub const DEATH: u8 = 15;

/// Cuadros (24 por segundo) de cada clip.
const FRAMES: [f32; 16] = [50.0, 32.0, 21.0, 58.0, 6.0, 19.0, 4.0, 18.0, 7.0, 6.0, 40.0, 1.0, 24.0, 32.0, 9.0, 15.0];

#[repr(C)]
#[derive(Clone, Copy)]
pub struct King {
    /// Segundos en el clip.
    pub t: f32,
    pub clip: u8,
    /// Lado del ataque en curso (`Attack_Left`).
    pub left: bool,
    // triggers
    pub reveal: bool,
    pub eager: bool,
    pub eat: bool,
    // parametros
    pub safe: bool,
    pub attacking: bool,
    pub battling: bool,
    pub on_left: bool,
}

impl King {
    /// `t` = segundos que ya lleva la escena.
    pub fn new(t: f32) -> King {
        King {
            t,
            clip: INTRO,
            left: false,
            reveal: false,
            eager: false,
            eat: false,
            safe: false,
            attacking: false,
            battling: false,
            on_left: false,
        }
    }

    pub fn length(&self) -> f32 {
        FRAMES[self.clip as usize] / 24.0
    }

    fn go(&mut self, clip: u8, t: f32) {
        (self.clip, self.t) = (clip, t);
    }

    /// Un cuadro. Devuelve `true` cuando `Dice_Reveal_2` empieza (evento `RevealDice`).
    pub fn step(&mut self, dt: f32) -> bool {
        let before = self.t;
        self.t += dt;
        if self.clip == EAGER_LEFT && self.eat && !self.safe {
            self.eat = false;
            self.go(EAT, 0.0);
            return false;
        }
        let len = self.length();
        let turns = floorf(self.t / len);
        if turns <= floorf(before / len) {
            return false;
        }
        let rest = self.t - turns * len;
        match self.clip {
            INTRO | REVEAL_2 | ATTACK_END => self.go(IDLE, rest),
            IDLE => self.leave_idle(rest),
            REVEAL => {
                self.go(REVEAL_2, rest);
                return true;
            }
            EAGER_START => self.go(EAGER_LEFT, rest),
            EAGER_LEFT => self.go(TO_RIGHT, rest),
            TO_RIGHT => self.go(EAGER_RIGHT, rest),
            EAGER_RIGHT => self.go(TO_LEFT, rest),
            TO_LEFT => self.go(if self.safe { EAGER_TO_REVEAL } else { EAGER_LEFT }, rest),
            EAGER_TO_REVEAL => self.go(REVEAL, rest),
            EAT => self.go(EAT_END, rest),
            ATTACK => self.go(ATTACK_LOOP, rest),
            ATTACK_LOOP if !self.attacking => self.go(ATTACK_END, rest),
            _ => {}
        }
        false
    }

    fn leave_idle(&mut self, rest: f32) {
        if self.reveal && !self.battling {
            self.reveal = false;
            self.go(REVEAL, rest);
        } else if self.eager && !self.battling {
            self.eager = false;
            self.go(EAGER_START, rest);
        } else if self.attacking {
            self.left = self.on_left;
            self.go(ATTACK, rest);
        }
    }

    pub fn die(&mut self) {
        self.go(DEATH, 0.0);
    }

    /// Brazo que barre: (x, y, semiancho, semialto, giro en radianes). `None` si su collider esta apagado.
    pub fn arm(&self) -> Option<(f32, f32, f32, f32, f32)> {
        let frame = self.t * 24.0;
        let table: &[arms::Pose] = match (self.clip, self.left) {
            (ATTACK, _) if frame < arms::ON_AT => return None,
            (ATTACK, true) => &arms::LEFT,
            (ATTACK, false) => &arms::RIGHT,
            (ATTACK_LOOP, true) => &arms::LEFT_LOOP,
            (ATTACK_LOOP, false) => &arms::RIGHT_LOOP,
            _ => return None,
        };
        let frame = frame - floorf(frame / FRAMES[self.clip as usize]) * FRAMES[self.clip as usize];
        Some(arms::at(table, frame))
    }
}
