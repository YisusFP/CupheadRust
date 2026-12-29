//! `DicePalaceCigarLevelCigarSpit` (la espiral de humo) y `DicePalaceCigarLevelCigaretteGhost` (los fantasmas del centro).
use super::props::{GHOST_SPEED, Props};
use super::*;
use crate::math::{cosf, sinf};

pub const SPIT_R: f32 = 39.8;
/// `SpitSpawnPoint` respecto del jefe, hacia donde mira.
const SPIT_AT: (f32, f32) = (328.0, -126.0);
/// En Steam no mueren nunca; aqui se sueltan cuando ya ni la vuelta mas ancha puede volver a la pantalla.
const SPIT_GONE: f32 = 950.0;

/// `GhostSpawnPoint` y `ghostOffset`.
const GHOST_Y: f32 = -300.0;
const GHOST_REACH: f32 = 85.0;
const GHOST_TOP: f32 = 560.0;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Spit {
    /// `transform`, lo que se dibuja.
    pub x: f32,
    pub y: f32,
    /// Centro de la espiral.
    cx: f32,
    cy: f32,
    /// `time`.
    pub t: f32,
    /// Hacia donde avanza (-1 o 1) y de que lado del centro empieza (`onRight`).
    pub dir: f32,
    side: f32,
    /// `circleSpeed`, con el signo del giro.
    spin: f32,
    pub on: bool,
}

impl Slot for Spit {
    fn is_free(&self) -> bool {
        !self.on
    }
}

impl Spit {
    /// `SpitAttack` e `InitProjectile`: `move_cr` da su primer paso en el mismo cuadro.
    pub fn new(p: &Props, boss: &Smoker, dt: f32) -> Spit {
        let from_right = boss.on_right != boss.behind;
        let mut s = Spit {
            cx: boss.x + boss.dir() * SPIT_AT.0,
            cy: smoker::Y + SPIT_AT.1,
            dir: boss.dir(),
            side: if from_right { 1.0 } else { -1.0 },
            spin: if p.clockwise[boss.spin_turn as usize] { p.spin } else { -p.spin },
            on: true,
            ..Spit::default()
        };
        s.step(p, dt);
        s
    }

    pub fn step(&mut self, p: &Props, dt: f32) {
        self.cx += self.dir * p.drift * dt;
        let a = self.t * self.spin;
        self.x = self.cx + self.side * cosf(a) * p.radius;
        self.y = self.cy + sinf(a) * p.radius;
        self.t += dt;
        self.on = self.cx * self.dir < SPIT_GONE;
    }

    /// Centro del `CircleCollider2D`. `Create` le pone el angulo del jefe en Z: hacia la derecha va de cabeza, no en espejo.
    pub fn center(&self) -> (f32, f32) {
        (self.x + self.dir * 6.3, self.y + self.dir * 1.8)
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Ghost {
    pub x: f32,
    pub y: f32,
    /// Segundos en su clip.
    pub t: f32,
    pub on: bool,
}

impl Slot for Ghost {
    fn is_free(&self) -> bool {
        !self.on
    }
}

impl Ghost {
    pub fn new(x: f32, dt: f32) -> Ghost {
        let mut g = Ghost { x, y: GHOST_Y, t: 0.0, on: true };
        g.step(dt);
        g
    }

    pub fn step(&mut self, dt: f32) {
        self.on = self.y < GHOST_TOP;
        self.y += GHOST_SPEED * dt;
        self.t += dt;
    }

    /// Centro y semiejes de su `BoxCollider2D`.
    pub fn area(&self) -> (f32, f32, f32, f32) {
        let tick = (self.t * 60.0 + 0.5) as usize % areas::GHOST_X.len();
        (self.x + areas::GHOST_X[tick] as f32 * 0.1, self.y + 1.6, 17.1, 71.35)
    }
}

/// `ghostAttack_cr`.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct Haunt {
    /// Donde saldra el siguiente: se sortea antes de esperar.
    pub x: f32,
    left: u16,
    /// `ghostAttackDelayIndex`.
    pub turn: u8,
    on: bool,
}

impl Haunt {
    pub fn new(turn: u8) -> Haunt {
        Haunt { x: 0.0, left: 0, turn, on: false }
    }

    fn arm(&mut self, p: &Props, rng: &mut u32) {
        self.x = rand_range(rng, -GHOST_REACH, GHOST_REACH);
        self.left = wait_frames(p.ghost_delays[self.turn as usize]);
        self.on = true;
    }

    /// Un cuadro con el jefe ya despierto. Devuelve la x del fantasma que sale.
    pub fn think(&mut self, p: &Props, rng: &mut u32) -> Option<f32> {
        if !self.on {
            self.arm(p, rng);
            return None;
        }
        self.left -= 1;
        if self.left > 0 {
            return None;
        }
        let x = self.x;
        self.turn = (self.turn + 1) % p.ghost_delays.len() as u8;
        self.arm(p, rng);
        Some(x)
    }
}
