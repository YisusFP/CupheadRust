//! `animator_level_dice_palace_chips.controller`: la capa de la pila (`Clock`) con sus eventos. Las transiciones con
//! `exitTime = 1` esperan el final de la vuelta en curso y el sobrante pasa al clip siguiente.
use super::*;

pub const INTRO: u8 = 0;
pub const IDLE: u8 = 1;
pub const IDLE_2: u8 = 2;
pub const OPEN: u8 = 3;
pub const CLOSE: u8 = 4;

/// Cuadros (24 por segundo) de cada clip.
const FRAMES: [f32; 5] = [53.0, 7.0, 12.0, 24.0, 22.0];
/// Eventos de `Spread_Open` (abrirse y girar) y de `Spread_Close` (recogerse y `FlipSprite`), en segundos.
const EXPAND_AT: f32 = 0.125;
const SPIN_AT: f32 = 1.0 / 3.0;
const RETRACT_AT: f32 = 10.0 / 24.0;
const FLIP_AT: f32 = 0.875;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Clock {
    /// Segundos en el clip (no vuelve a cero en los que se repiten).
    pub t: f32,
    pub clip: u8,
}

impl Clock {
    pub fn length(&self) -> f32 {
        FRAMES[self.clip as usize] / 24.0
    }

    /// Paso por el segundo `at` de la vuelta en curso entre `before` y ahora.
    fn passed(&self, before: f32, at: f32) -> bool {
        let turn = |t: f32| crate::math::floorf((t - at) / self.length());
        turn(self.t) > turn(before)
    }
}

impl ChipsState {
    /// Un paso del Animator.
    pub(super) fn animate(&mut self, dt: f32) {
        let before = self.clock.t;
        let len = self.clock.length();
        let end = lap(&mut self.clock.t, dt, len);
        match self.clock.clip {
            OPEN => {
                if self.clock.passed(before, EXPAND_AT) && !self.expanded {
                    self.expanded = true;
                    self.cue(Cue::Expand);
                }
                if self.clock.passed(before, SPIN_AT) {
                    self.spinning = true;
                }
            }
            CLOSE => {
                if self.clock.passed(before, RETRACT_AT) {
                    (self.expanded, self.spinning) = (false, false);
                    self.cue(Cue::Retract);
                }
                if self.clock.passed(before, FLIP_AT) {
                    self.flipped = !self.flipped;
                    self.stack.settle();
                }
            }
            _ => {}
        }
        let Some(rest) = end else { return };
        let next = match self.clock.clip {
            IDLE if self.stack.spread => OPEN,
            IDLE => IDLE_2,
            OPEN if self.stack.spread => return,
            OPEN => CLOSE,
            _ => IDLE,
        };
        self.clock = Clock { t: rest, clip: next };
        if next == IDLE_2 {
            self.cue(Cue::Bounce);
        }
    }
}
