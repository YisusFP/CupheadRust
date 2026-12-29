//! `animator_level_dice_palace_flying_memory_stuffedtoy`.
use super::toy::Toy;
use super::*;

pub const INTRO_LOOP: u8 = 0;
pub const INTRO: u8 = 1;
pub const CLOSED: u8 = 2;
pub const SHAKE: u8 = 3;
/// `Open_Attack_A` y `_B`: se abre a disparar, desde cerrado y ya abierto.
pub const ATTACK_A: u8 = 4;
pub const ATTACK_B: u8 = 5;
/// `Open_Attack_Anti` y `_Anti_B`: el mismo clip, pero el primero acaba su vuelta antes de soltar.
pub const BRACE_A: u8 = 6;
pub const BRACE_B: u8 = 7;
/// `Open_Attack_End` e `Idle_Open_Start`; el controlador los repite para cada ataque.
pub const RELEASE: u8 = 8;
pub const OPENING: u8 = 9;
pub const OPEN: u8 = 10;
pub const CLOSING: u8 = 11;
pub const DEATH: u8 = 12;

/// Cuadros (24 por segundo) de cada clip.
pub(super) const FRAMES: [f32; 13] = [14.0, 34.0, 47.0, 70.0, 7.0, 6.0, 2.0, 2.0, 3.0, 6.0, 24.0, 47.0, 50.0];
/// `DisableDamageReceiver`, en `Open_to_Close`.
const DEAF_AT: f32 = 0.375;

impl Toy {
    fn enter(&mut self, clip: u8, t: f32) {
        (self.clip, self.t) = (clip, t);
    }

    /// Un paso del Animator. Devuelve `true` si el clip empezo o dio otra vuelta.
    pub fn animate(&mut self, dt: f32) -> bool {
        use core::mem::take;
        // transiciones sin `exitTime`, en el orden del controlador
        let now = match self.clip {
            INTRO_LOOP if take(&mut self.go) => Some(INTRO),
            CLOSED if take(&mut self.no_match) => Some(SHAKE),
            CLOSED if take(&mut self.matched) => Some(ATTACK_A),
            SHAKE if take(&mut self.go) => Some(CLOSED),
            BRACE_B if take(&mut self.go) => Some(RELEASE),
            OPEN if self.closing => Some(CLOSING),
            _ => None,
        };
        if let Some(clip) = now {
            self.enter(clip, 0.0);
            return true;
        }
        let before = self.t;
        let end = lap(&mut self.t, dt, FRAMES[self.clip as usize] / 24.0);
        if self.clip == CLOSING && before < DEAF_AT && self.t >= DEAF_AT {
            self.hurts = false;
        }
        let Some(rest) = end else { return false };
        match self.clip {
            INTRO | CLOSING => self.enter(CLOSED, rest),
            ATTACK_A => self.enter(BRACE_A, rest),
            ATTACK_B => self.enter(BRACE_B, rest),
            BRACE_A if take(&mut self.go) => self.enter(RELEASE, rest),
            RELEASE => self.enter(OPENING, rest),
            OPENING => self.enter(OPEN, rest),
            OPEN if take(&mut self.attack) => self.enter(ATTACK_B, rest),
            _ => {}
        }
        true
    }
}
