//! `MouseLevelCanMouse`: la lata con ruedas. Aqui van su vaiven (`move_cr`) y el reloj de la accion en curso.
use super::attacks::{self, Action};
use super::*;

pub const CAN_Y: f32 = -105.0;
const SPAWN_X: f32 = 407.0;
/// Borde del recorrido (`500 * scale.x`).
pub const EDGE: f32 = 500.0;

/// Un trayecto `easeInOutSine` de ida (hacia dentro) o de vuelta al borde.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Sweep {
    pub on: bool,
    inward: bool,
    /// `moveBack_cr`: parar al volver al borde.
    pub stop: bool,
    from: f32,
    to: f32,
    t: f32,
    secs: f32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Can {
    pub x: f32,
    /// `scale.x`: 1 mira a la izquierda (a la derecha de la arena), -1 al reves.
    pub scale: f32,
    pub has_moved: bool,
    pub sweep: Sweep,
    pub action: Action,
    /// Cuadros desde que empezo la accion (o la fase de la accion).
    pub t: u16,
}

impl Can {
    pub fn new() -> Self {
        Can { x: SPAWN_X, scale: 1.0, has_moved: false, sweep: Sweep::default(), action: Action::Idle, t: 0 }
    }

    pub fn idle(&self) -> bool {
        matches!(self.action, Action::Idle)
    }

    fn aim(&mut self, p: &Props, inward: bool, rng: &mut u32) {
        let home = EDGE * self.scale;
        let to = if inward { home - rand_range(rng, p.can_range.0, p.can_range.1) * self.scale } else { home };
        self.travel(to, p.can_speed);
        self.sweep.inward = inward;
    }

    fn travel(&mut self, to: f32, speed: f32) {
        let secs = ((to - self.x).abs() / speed).max(DT);
        self.sweep = Sweep { on: true, from: self.x, to, t: 0.0, secs, ..self.sweep };
    }

    /// Arranca el vaiven si estaba quieta.
    pub fn start_moving(&mut self, p: &Props, rng: &mut u32) {
        self.has_moved = true;
        if !self.sweep.on {
            self.sweep.stop = false;
            self.aim(p, true, rng);
        }
    }

    /// Ida y vuelta hasta que le pidan parar.
    fn step_sweep(&mut self, p: &Props, rng: &mut u32) {
        if !self.sweep.on {
            return;
        }
        let s = &mut self.sweep;
        s.t += DT;
        self.x = in_out_sine(s.from, s.to, s.t / s.secs);
        if s.t + 0.001 < s.secs {
            return;
        }
        self.x = s.to;
        let inward = s.inward;
        if !inward && s.stop {
            s.on = false;
        } else {
            self.aim(p, !inward, rng);
        }
    }

    pub fn start(&mut self, p: &Props, pattern: Pattern, springs: &mut [Spring; 2], rng: &mut u32) {
        self.t = 0;
        self.action = match pattern {
            Pattern::Catapult => {
                self.start_moving(p, rng);
                attacks::catapult(p, rng)
            }
            Pattern::CherryBomb => {
                self.start_moving(p, rng);
                attacks::cherry(p, rng)
            }
            Pattern::Dash => {
                attacks::launch_springs(self, p, springs, rng);
                self.sweep.stop = true;
                Action::DashHome
            }
        };
    }

    /// Fase 2: vuelve al borde, va al centro y revienta.
    pub fn leave(&mut self) {
        self.sweep.stop = true;
        self.action = Action::Leave;
        self.t = 0;
    }

    /// `moveToX(0)`: un solo trayecto y se queda.
    pub fn center(&mut self, speed: f32) {
        self.travel(0.0, speed);
        (self.sweep.inward, self.sweep.stop) = (false, true);
    }

    /// `SpawnBrokenCan` (cuadro 157.5 del clip `Explode`).
    pub fn exploded(&self) -> bool {
        matches!(self.action, Action::Explode) && self.t >= 157
    }

    pub fn step(
        &mut self,
        p: &Props,
        shots: &mut Pool<Proj, N_SHOTS>,
        cherries: &mut Pool<Cherry, N_CHERRIES>,
        springs: &mut [Spring; 2],
        rng: &mut u32,
    ) {
        // la embestida mueve la lata ella sola
        if !matches!(self.action, Action::DashRun) {
            self.step_sweep(p, rng);
        }
        self.t = self.t.saturating_add(1);
        attacks::step(self, p, shots, cherries, springs, rng);
    }
}
