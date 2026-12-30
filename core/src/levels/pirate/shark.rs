//! El tiburon (`PirateLevelShark`): aleta, mordida y retirada. Sin vida propia: las balas solo lo apuran.
//!
//! Steam 223312 f2122: el centro de la caja es `x + -1141 + 621 * (k - 1) / 37.5` (curvas de `shark_attack`), y
//! desde k = 46 se va a `exitSpeed`.
use super::*;

pub(super) const HALF: (f32, f32) = (400.0, 150.0);
pub(super) const Y: f32 = -105.0;

pub const SHARK_NONE: u8 = 0;
pub const SHARK_FIN: u8 = 1;
pub const SHARK_ATTACK: u8 = 2;
pub const SHARK_EXIT: u8 = 3;

const EXIT_AT: u16 = 46;
/// `OnBiteShake` (0.458 s de `shark_attack`).
const BITE_AT: u16 = 28;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub(super) struct Shark {
    pub stage: u8,
    pub t: u16,
    /// `transform.position.x` de la raiz.
    pub root: f32,
    /// Cuadros que dura el apuro por recibir balas (`SHOT_DELAY`).
    hurry: u16,
    /// `HitFlash`: destella con cada bala aunque no tenga vida.
    pub flash: f32,
}

impl Shark {
    pub fn spawn(props: &super::defs::Shark) -> Self {
        Shark { stage: SHARK_FIN, t: 0, root: props.x, hurry: 0, flash: 0.0 }
    }

    pub fn hurrying(&self) -> bool {
        self.hurry > 0
    }

    /// Cierra las fauces en este cuadro: tiembla la camara.
    pub fn bites(&self) -> bool {
        self.stage == SHARK_ATTACK && self.t == BITE_AT
    }

    pub fn gone(&self) -> bool {
        self.stage == SHARK_NONE
    }

    /// Centro x de la caja de la mordida, si el collider esta puesto (cuadro 1 de la animacion).
    pub fn body_x(&self) -> Option<f32> {
        if self.stage < SHARK_ATTACK || (self.stage == SHARK_ATTACK && self.t < 3) {
            return None;
        }
        let u = (self.t.saturating_sub(1) as f32 / 37.5).min(1.0);
        let u = if self.stage == SHARK_EXIT { 1.0 } else { u };
        Some(self.root - 1141.0 + 621.0 * u)
    }

    /// Aleta: cruza de 640 a -740 en `finTime`.
    pub fn fin_x(&self, props: &super::defs::Shark) -> f32 {
        640.0 - 1380.0 * (self.t as f32 / frames(props.fin_time) as f32).min(1.0)
    }

    pub fn shot(&mut self) {
        self.flash = super::super::boss::flash_again(self.flash);
        if self.stage == SHARK_EXIT {
            self.hurry = 60;
        }
    }

    pub fn step(&mut self, props: &super::defs::Shark, dt: f32) {
        if self.stage == SHARK_NONE {
            return;
        }
        self.t = self.t.saturating_add(1);
        self.flash = (self.flash - dt).max(0.0);
        if self.stage == SHARK_FIN && self.t >= frames(props.fin_time) + frames(props.attack_delay) {
            (self.stage, self.t) = (SHARK_ATTACK, 0);
        } else if self.stage == SHARK_ATTACK && self.t >= EXIT_AT {
            self.stage = SHARK_EXIT;
        }
        if self.stage == SHARK_EXIT {
            let speed = if self.hurry > 0 { props.shot_speed } else { props.exit_speed };
            self.hurry = self.hurry.saturating_sub(1);
            self.root -= speed * dt;
            // `shark.transform.position.x` (raiz - 420) < -950
            if self.root - 420.0 < -950.0 {
                self.stage = SHARK_NONE;
            }
        }
    }
}
