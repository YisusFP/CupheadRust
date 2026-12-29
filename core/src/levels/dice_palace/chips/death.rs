//! La derrota: la cabeza cae al suelo, las otras siete fichas salen volando y el sombrero baja flotando.
use super::*;
use crate::math::{cosf, sinf};

/// Clips de la cabeza (capa `DeathHead`).
pub const FALL: u8 = 1;
pub const CRASH: u8 = 2;
pub const LAID: u8 = 3;
/// Clips del sombrero.
pub const FLOAT_START: u8 = 0;
pub const FLOAT: u8 = 1;
pub const FLOAT_END: u8 = 2;

/// Segundos de cada clip de la cabeza y del sombrero.
const HEAD_LEN: [f32; 4] = [1.0, 4.0 / 24.0, 15.0 / 24.0, 3.0 / 24.0];
const HAT_LEN: [f32; 3] = [32.0 / 24.0, 16.0 / 24.0, 3.0 / 12.0];

const HEAD_SPEED: f32 = 800.0;
/// Por cuadro: 2500 px/s con `FixedDelta`.
const CHIP_STEP: f32 = 2500.0 * UNITY_DT;
const HAT_SPEED: f32 = 30.0;
const HAT_FLOOR: f32 = -250.0;
/// `Level.Current.Ground`.
const GROUND: f32 = -274.0;
/// El sombrero cuelga de `Chip_1`.
pub const HAT_AT: (f32, f32) = (-10.8, 91.0);

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Death {
    /// 0 = sigue viva; despues `FALL`, `CRASH` y `LAID`.
    pub head: u8,
    pub hat: u8,
    /// Corrutinas `hat_fall_cr`: `SpawnHat` lanza otra en cada vuelta de `Death_Start`, y todas empujan a la vez.
    pub hats: u8,
    landed: bool,
    hat_go: bool,
    pub head_t: f32,
    pub hat_t: f32,
    /// Lo que ya bajo el sombrero respecto a la cabeza.
    pub hat_drop: f32,
    /// Altura a la que se para la cabeza.
    floor: f32,
    /// Rumbo de cada ficha (el de la cabeza no se usa).
    pub dirs: [(f32, f32); stack::N],
}

impl ChipsState {
    /// `Death`: `StopAllCoroutines` deja todo donde este.
    pub(super) fn fall_apart(&mut self, rng: &mut u32) {
        self.stack.stop();
        self.clock = anim::Clock { t: 0.0, clip: anim::OPEN };
        let head = self.stack.chips[0];
        let (_, _, hw, hh) = hits::BOXES[0];
        let mut d = Death { head: FALL, floor: GROUND + head.tall((2.0 * hw, 2.0 * hh)) / 1.2, ..Death::default() };
        for dir in &mut d.dirs[1..] {
            // AngleToDirection(-angle)
            let a = -rand_int(rng, 0, 360) as f32 * (core::f32::consts::PI / 180.0);
            *dir = (cosf(a), sinf(a));
        }
        self.death = d;
        self.cue(Cue::Death);
        self.toss_hat();
    }

    /// Eventos del principio de `Death_Start`: `SpawnHat` y el final del giro.
    fn toss_hat(&mut self) {
        self.spinning = false;
        self.death.hats += 1;
    }

    /// `head_fall_cr`, `chips_die` y `hat_fall_cr`.
    pub(super) fn step_death(&mut self) {
        let d = &mut self.death;
        let head = &mut self.stack.chips[0];
        if head.y > d.floor {
            head.y -= HEAD_SPEED * UNITY_DT;
        } else {
            d.landed = true;
        }
        let top = head.y + HAT_AT.1;
        for (c, (dx, dy)) in self.stack.chips.iter_mut().zip(d.dirs).skip(1) {
            // en 3 s ya estan a 7500 px: mas alla no hace falta seguirlas
            if c.x.abs() < 9000.0 && c.y.abs() < 9000.0 {
                (c.x, c.y) = (c.x + dx * CHIP_STEP, c.y + dy * CHIP_STEP);
            }
        }
        for _ in 0..d.hats {
            if top - d.hat_drop > HAT_FLOOR {
                d.hat_drop += HAT_SPEED * UNITY_DT;
            } else {
                d.hat_go = true;
            }
        }
    }

    /// Los Animator de la cabeza y del sombrero.
    pub(super) fn animate_death(&mut self, dt: f32) {
        let d = &mut self.death;
        if let Some(rest) = lap(&mut d.hat_t, dt, HAT_LEN[d.hat as usize]) {
            match d.hat {
                FLOAT_START if d.hat_go => (d.hat, d.hat_t) = (FLOAT, rest),
                FLOAT => (d.hat, d.hat_t) = (FLOAT_END, rest),
                _ => {}
            }
        }
        if d.head == FALL && d.landed {
            (d.head, d.head_t) = (CRASH, 0.0);
            return;
        }
        let end = lap(&mut d.head_t, dt, HEAD_LEN[d.head as usize]);
        match (d.head, end) {
            (CRASH, Some(rest)) => (d.head, d.head_t) = (LAID, rest),
            (FALL, Some(_)) => self.toss_hat(),
            _ => {}
        }
    }
}
