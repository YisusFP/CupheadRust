//! Fase 2, `TrainLevelSkeleton`: la cabeza asoma en uno de tres sitios y las manos aplastan en los otros dos.
use super::props;
use super::*;

pub const HEAD_R: f32 = 120.0;
pub const HEAD_Y: f32 = 156.0;
pub const HAND_Y: f32 = -144.0;
pub const HAND_HALF: (f32, f32) = (125.0, 250.0);
/// `m_Offset.x` del collider de la palmada (la mano derecha va espejada).
pub const HAND_DX: f32 = 25.0;
/// La raiz del esqueleto ya en su sitio; la primera vez todo sale respecto de ella.
const ROOT_X: f32 = -14.0;
const INTRO: f32 = 155.0; // 235541: `idle` norm 0 en f1671
const IDLE_LOOP: f32 = 75.0;
const OUT: f32 = 35.0;
const DEATH: f32 = 188.0;

pub const HIDDEN: u8 = 0;
pub const COMING: u8 = 1;
pub const WAITING: u8 = 2;
pub const LEAVING: u8 = 3;
pub const DYING: u8 = 4;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Skeleton {
    pub hp: f32,
    pub clip: u8,
    /// Sitio de la cabeza: 0 izquierda, 1 centro, 2 derecha.
    pub spot: u8,
    first: bool,
    /// Las manos ya recibieron `Out()` (salen al instante desde `Slap_Hold`, aunque la cabeza espere su vuelta).
    hand_out: bool,
    pub t: f32,
    /// Segundos desde que las manos empezaron a salir.
    pub hand_t: f32,
    /// Desde `In()`: marca la palmada y la salida.
    pub cycle: f32,
    delay: f32,
    appear: f32,
}

impl Skeleton {
    pub fn new(hp: f32) -> Self {
        Skeleton {
            hp,
            clip: HIDDEN,
            spot: 1,
            first: true,
            hand_out: false,
            t: 0.0,
            hand_t: 0.0,
            cycle: 0.0,
            delay: 0.0,
            appear: 0.0,
        }
    }

    fn set(&mut self, clip: u8) {
        (self.clip, self.t) = (clip, 0.0);
    }

    pub fn start(&mut self) {
        self.set(COMING);
        (self.hand_out, self.hand_t, self.cycle, self.delay) = (false, 0.0, 0.0, -1.0);
    }

    pub fn kill(&mut self) {
        self.hp = 0.0;
        self.hand_out = false;
        self.set(DYING);
    }

    pub fn head_x(&self) -> f32 {
        if self.first { ROOT_X } else { (self.spot as f32 - 1.0) * 470.0 }
    }

    /// Centros de las dos manos: los dos sitios que deja libres la cabeza.
    pub fn hands_x(&self) -> (f32, f32) {
        if self.first {
            return (ROOT_X - 470.0 + HAND_DX, ROOT_X + 470.0 - HAND_DX);
        }
        let (l, r) = match self.spot {
            0 => (0.0, 470.0),
            1 => (-470.0, 470.0),
            _ => (-470.0, 0.0),
        };
        (l + HAND_DX, r - HAND_DX)
    }

    /// Centro del circulo de la cabeza, si esta puesto.
    pub fn head(&self) -> Option<(f32, f32)> {
        if self.hp <= 0.0 {
            return None;
        }
        let off = match self.clip {
            COMING => pose::head_intro(self.t)?,
            WAITING => pose::head_idle(self.t),
            LEAVING => (-10.0, 40.0),
            _ => return None,
        };
        Some((self.head_x() + off.0, HEAD_Y + off.1))
    }

    /// `slap_at`: cuadros desde `In()` hasta que las manos caen.
    fn slap_at(&self) -> f32 {
        29.0 + self.delay
    }

    /// Segundos desde que las manos empezaron a caer; negativo mientras esperan.
    pub fn slap_time(&self) -> f32 {
        if self.delay < 0.0 { -1.0 } else { self.cycle - self.slap_at() / 60.0 }
    }

    /// Estado y tiempo de animacion de las manos (`LEAVING` en cuanto `Out()` dispara, antes que la cabeza).
    pub fn hand_view(&self) -> (u8, f32) {
        if self.hand_out && self.clip != DYING && self.clip != HIDDEN {
            (LEAVING, self.hand_t)
        } else {
            (self.clip, self.t)
        }
    }

    /// Las cajas de las manos estan puestas (desde el cuadro 11/24 de la palmada hasta que reciben `Out()`).
    pub fn slapping(&self) -> bool {
        let up = self.clip == COMING || self.clip == WAITING || (self.clip == LEAVING && !reached(self.t, 4.0));
        self.hp > 0.0 && self.delay >= 0.0 && up && !self.hand_out && reached(self.cycle, self.slap_at() + 27.0)
    }

    pub fn step(&mut self, p: &props::Skeleton, state: &mut GameState, dt: f32) {
        self.t += dt;
        self.cycle += dt;
        if self.hand_out {
            self.hand_t += dt;
        }
        if self.clip == DYING {
            if reached(self.t, DEATH) {
                self.set(HIDDEN);
            }
            return;
        }
        if self.hp <= 0.0 {
            return; // muerto y fuera de la vista: `Die` corta su ciclo
        }
        if self.delay < 0.0 {
            // `Mathf.Lerp(delay.max, delay.min, vida)` sobre un `MinMax(largo, corto)`
            let frac = self.hp / p.hp;
            self.delay = (p.delay_low + (p.delay_full - p.delay_low) * frac.clamp(0.0, 1.0)) * 60.0;
        }
        let out_at = self.slap_at() + p.hold * 60.0;
        if !self.hand_out && (self.clip == COMING || self.clip == WAITING) && reached(self.cycle, out_at) {
            (self.hand_out, self.hand_t) = (true, 0.0);
        }
        let before = self.slapping();
        match self.clip {
            COMING if reached(self.t, INTRO) => self.set(WAITING),
            WAITING => {
                // `head.Out` espera a que termine la vuelta de `idle` en curso (`hasExitTime = 1`)
                let trigger = out_at + 3.0 - INTRO;
                let loops = crate::math::ceilf(trigger / IDLE_LOOP).max(1.0);
                if reached(self.t, loops * IDLE_LOOP) {
                    self.set(LEAVING);
                }
            }
            LEAVING if reached(self.t, OUT) => {
                self.hand_out = false;
                self.set(HIDDEN);
                self.appear = p.appear * 60.0 + 2.0;
            }
            HIDDEN if reached(self.t, self.appear) => {
                let mut spot = rand_int(&mut state.rng, 0, 2) as u8;
                if spot >= self.spot {
                    spot += 1;
                }
                (self.spot, self.first) = (spot, false);
                self.start();
            }
            _ => {}
        }
        // `PlaySlapFX` sacude la camara
        if !before && self.slapping() {
            crate::vfx::trigger_shake(state, 20.0, 0.6);
        }
    }
}
