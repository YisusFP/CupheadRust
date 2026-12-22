//! `MouseLevelBrokenCanMouse`: la lata rota sobre la tijera. Sube y baja escupiendo llamas mientras se mece.
use super::boxes::{RISE_DOWN, RISE_UP};
use super::can::CAN_Y;
use super::*;

/// La primera subida empieza 4 cuadros despues de aparecer (2172 -> 2176).
const FIRST_DELAY: i16 = -4;
/// Desde que la tijera llega: `delayBeforeShot` (1 s), `chargeTime` y 3 cuadros (2206 -> 2347); llama 45 y remate 14.
const AFTER_CHARGE: i16 = 3;
const FLAME_ON: i16 = 45;
const AFTER_FLAME: i16 = 14;
/// `stopTime` de `BrokenCanMove`.
const SWAY_STOP: u16 = 15;
/// Del cambio de fase a que el gato la tenga delante (3031 -> 3087).
const EATEN_AFTER: u16 = 56;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Broken {
    pub x: f32,
    /// Sentido del ultimo movimiento de la tijera (false = abajo).
    pub up: bool,
    /// Cuadros desde que la tijera empezo a moverse.
    pub t: i16,
    started: bool,
    pub flame: bool,
    from: f32,
    to: f32,
    sway_t: f32,
    sway_secs: f32,
    stop: u16,
    left: bool,
    leaving: u16,
}

impl Broken {
    pub fn new() -> Self {
        Broken {
            x: 0.0,
            up: false,
            t: FIRST_DELAY,
            started: false,
            flame: false,
            from: 0.0,
            to: 0.0,
            sway_t: 0.0,
            sway_secs: 0.0,
            stop: 0,
            left: true,
            leaving: 0,
        }
    }

    pub fn spawn() -> Self {
        Broken::new()
    }

    fn move_frames(&self) -> i16 {
        if self.up { 30 } else { 37 }
    }

    /// Altura del centro de la caja grande del raton.
    pub fn mouse_y(&self) -> f32 {
        let table: &[f32] = if self.up { &RISE_UP } else { &RISE_DOWN };
        let rest = CAN_Y + 20.0;
        if !self.started {
            return rest;
        }
        CAN_Y + table[(self.t.max(0) as usize).min(table.len() - 1)]
    }

    fn step_cycle(&mut self, p: &Props, cycle: bool) {
        self.t += 1;
        if !self.started {
            if self.t >= 0 && cycle {
                (self.started, self.up, self.t) = (true, true, 0);
            }
            return;
        }
        let on = self.move_frames() + 60 + frames(p.flame_charge) as i16 + AFTER_CHARGE;
        self.flame = cycle && self.t >= on && self.t < on + FLAME_ON;
        // al transformarse solo falta bajar la tijera
        let over = if cycle { self.t >= on + FLAME_ON + AFTER_FLAME } else { self.up && self.t >= self.move_frames() };
        if over {
            (self.up, self.t) = (!self.up, 0);
        }
    }

    fn step_sway(&mut self, p: &Props, rng: &mut u32) {
        if self.stop > 0 {
            self.stop -= 1;
            return;
        }
        if self.sway_secs <= 0.0 {
            let reach = rand_range(rng, p.broken_range.0, p.broken_range.1);
            self.from = self.x;
            self.to = if self.left { -reach } else { reach };
            self.sway_secs = ((self.to - self.from).abs() / p.broken_speed).max(DT);
            self.sway_t = 0.0;
        }
        self.sway_t += DT;
        self.x = in_out_sine(self.from, self.to, self.sway_t / self.sway_secs);
        if self.sway_t >= self.sway_secs {
            (self.sway_secs, self.stop, self.left) = (0.0, SWAY_STOP, !self.left);
        }
    }

    /// `fighting` = sigue en fase 2; en falso termina de bajar y va al centro.
    pub fn step(&mut self, p: &Props, rng: &mut u32, fighting: bool) {
        self.step_cycle(p, fighting);
        if fighting {
            self.step_sway(p, rng);
        } else {
            self.leaving = self.leaving.saturating_add(1);
            self.x -= self.x.clamp(-p.broken_speed * DT, p.broken_speed * DT);
        }
    }

    pub fn ready_to_be_eaten(&self) -> bool {
        let down = !self.started || (!self.up && self.t >= self.move_frames());
        self.leaving >= EATEN_AFTER && down && self.x.abs() < 0.5
    }
}
