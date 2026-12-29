//! `DicePalaceFlyingMemoryMusicNote`: las seis notas de cada disparo. Atraviesan paredes, techo y suelo.
use super::props::{NOTE_LIFE, NOTE_SPEED, SPREAD, SPREAD_STEP};
use super::*;

/// Una rafaga por cada pareja hecha, todas a la vez, es mas de lo que llega a haber.
pub const N_NOTES: usize = SPREAD * 6;
pub const NOTE_R: f32 = 27.0;
/// `projectileRoot`, desde el centro del mono.
const ROOT: (f32, f32) = (-126.0, -13.0);
/// `Note_Death` y, en `Note_Explosion`, el evento `Kill` (cuadros de 60 Hz).
const FADE: u8 = 45;
const KILL: u8 = 20;
/// `DestroyedAfterLeavingScreen`: 150 px fuera de la camara.
const AWAY: (f32, f32) = (640.0 + 150.0, 360.0 + 150.0);
const _: () = assert!(NOTE_LIFE == 0.4);
/// Cuadro en el que se le acaba el tiempo: `Start` corre un cuadro despues de nacer y espera 24.
pub const WANE: u8 = 25;
/// Cuadro en el que estalla y deja de lastimar.
pub const BURST: u8 = WANE + FADE;

#[derive(Clone, Copy, Default)]
pub struct Note {
    pub x: f32,
    pub y: f32,
    vx: f32,
    vy: f32,
    /// Cuadros desde que nacio.
    pub age: u8,
    pub on: bool,
    /// El nivel ya acabo: ni avanza ni lastima.
    spent: bool,
}

impl Slot for Note {
    fn is_free(&self) -> bool {
        !self.on
    }
}

impl Note {
    /// `AbstractProjectile` ignora los choques de su primer cuadro (`SafeTime`); `Note_Explosion` apaga el collider.
    pub fn harmful(&self) -> bool {
        self.on && !self.spent && (2..=BURST).contains(&self.age)
    }

    fn step(&mut self, cam_x: f32, dt: f32) {
        self.age += 1;
        // `move = false` llega un cuadro despues de que acabe `Note_Death`
        if self.age <= BURST + 1 && !self.spent {
            (self.x, self.y) = (self.x + self.vx * dt, self.y + self.vy * dt);
        }
        self.on = self.age < BURST + KILL && (self.x - cam_x).abs() <= AWAY.0 && self.y.abs() <= AWAY.1;
    }
}

impl MemoryState {
    pub(super) fn fire(&mut self) {
        for i in 0..SPREAD {
            let (dx, dy) = super::super::super::proj::rotate(1.0, 0.0, i as f32 * SPREAD_STEP);
            self.notes.add(Note {
                x: self.toy.x + ROOT.0,
                y: self.toy.y + ROOT.1,
                vx: dx * NOTE_SPEED,
                vy: dy * NOTE_SPEED,
                on: true,
                ..Note::default()
            });
        }
    }

    pub(super) fn step_notes(&mut self, dt: f32) {
        for n in self.notes.active_mut().iter_mut().filter(|n| n.on) {
            n.step(self.cam_x, dt);
        }
        self.notes.trim();
    }

    /// `OnLevelEnd`: se apagan donde estan.
    pub(super) fn spend_notes(&mut self) {
        for n in self.notes.active_mut().iter_mut().filter(|n| n.on) {
            (n.spent, n.age) = (true, n.age.max(WANE));
        }
    }
}
