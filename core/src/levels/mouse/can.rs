//! `MouseLevelCanMouse`: la lata con ruedas. Aqui van su vaiven (`move_cr`), sus ruedas (`wheels_cr`) y el reloj de la
//! accion en curso.
use super::attacks::{self, Action};
use super::*;

pub const CAN_Y: f32 = -105.0;
const SPAWN_X: f32 = 407.0;
/// Borde del recorrido (`500 * scale.x`).
pub const EDGE: f32 = 500.0;
/// `wheels_cr`: un dibujo nuevo cada 6 px, de 12.
const WHEEL_STEP: f32 = 6.0;
const WHEEL_SPRITES: u8 = 12;
/// Todavia no ha disparado el canon.
pub const NOT_FIRED: u16 = u16::MAX;

/// Un trayecto `easeInOutSine` de ida (hacia dentro) o de vuelta al borde.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Sweep {
    pub on: bool,
    inward: bool,
    /// `moveBack_cr`: parar al volver al borde.
    pub stop: bool,
    /// Cuadros desde que arranco el vaiven (clip `Move`).
    pub frames: u16,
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
    /// Dibujo de las ruedas y lo recorrido desde el anterior.
    pub wheel: u8,
    wheel_px: f32,
    pub sweep: Sweep,
    pub action: Action,
    /// Cuadros desde que empezo la accion (o la fase de la accion).
    pub t: u16,
    /// Cuadros desde el ultimo cherry de esta accion.
    pub fired: u16,
}

impl Can {
    pub fn new() -> Self {
        Can {
            x: SPAWN_X,
            scale: 1.0,
            has_moved: false,
            wheel: 0,
            wheel_px: 0.0,
            sweep: Sweep::default(),
            action: Action::Idle,
            t: 0,
            fired: NOT_FIRED,
        }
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
            (self.sweep.stop, self.sweep.frames) = (false, 0);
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
        s.frames = s.frames.wrapping_add(1);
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

    fn turn_wheels(&mut self, moved: f32) {
        self.wheel_px += moved.abs();
        if self.wheel_px >= WHEEL_STEP {
            self.wheel_px = 0.0;
            // de frente (hacia donde mira) avanzan los dibujos; marcha atras, al reves
            let step = if moved * self.scale < 0.0 { 1 } else { WHEEL_SPRITES - 1 };
            self.wheel = (self.wheel + step) % WHEEL_SPRITES;
        }
    }

    pub fn start(&mut self, p: &Props, pattern: Pattern, springs: &mut [Spring; 2], rng: &mut u32) {
        (self.t, self.fired) = (0, NOT_FIRED);
        self.action = match pattern {
            Pattern::Catapult => {
                self.start_moving(p, rng);
                Action::Catapult { shot: 0 }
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
        fx: &mut Effects,
        rng: &mut u32,
    ) {
        let before = self.x;
        // la embestida mueve la lata ella sola
        if !matches!(self.action, Action::DashRun) {
            self.step_sweep(p, rng);
        }
        self.turn_wheels(self.x - before);
        self.t = self.t.saturating_add(1);
        self.fired = self.fired.saturating_add(1);
        attacks::step(self, p, shots, cherries, springs, fx, rng);
    }
}
