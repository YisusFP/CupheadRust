//! `MouseLevelBrokenCanMouse`: la lata rota sobre la tijera. Sube y baja escupiendo llamas mientras se mece.
use super::boxes::{RISE_DOWN, RISE_UP};
use super::can::CAN_Y;
use super::*;

/// La primera subida empieza a los 159 cuadros de reventar (1700 -> 1859, 2017 -> 2176) y la lata rota sale a los 158.
const FIRST_DELAY: i16 = -2;
/// Desde que la tijera llega: `delayBeforeShot` (1 s) y un cuadro hasta la carga; la carga dura `chargeTime` y dos
/// cuadros (2206 -> 2267 -> 2347), la llama 45 y despues un remate de 14.
const CHARGE_AFTER: i16 = 61;
const CHARGE_EXTRA: u16 = 2;
const FLAME_ON: u16 = 45;
const AFTER_FLAME: u16 = 14;
/// `stopTime` de `BrokenCanMove`.
const SWAY_STOP: u16 = 15;

/// Que hace el lanzallamas (`FLAME_LAYER` y `scale_flames_cr`).
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum FlameStep {
    Off,
    /// El piloto crece.
    Charge,
    On,
    /// Se apaga y encoge.
    End,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Flame {
    pub step: FlameStep,
    /// Cuadros en el paso.
    pub t: u16,
    /// Tamano de 0 a 1 (en pantalla es el cuadrado: padre e hijo se escalan a la vez).
    pub scale: f32,
    /// Hacia donde va el tamano: 1, 0 o -1 por segundo.
    grow: i8,
}

impl Flame {
    const OFF: Flame = Flame { step: FlameStep::Off, t: 0, scale: 0.0, grow: 0 };

    fn go(&mut self, step: FlameStep, grow: i8) {
        (self.step, self.t, self.grow) = (step, 0, grow);
    }

    fn advance(&mut self) {
        self.t = self.t.saturating_add(1);
        self.scale = (self.scale + self.grow as f32 * DT).clamp(0.0, 1.0);
        if self.step == FlameStep::End && self.scale <= 0.0 {
            *self = Flame::OFF;
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Broken {
    pub x: f32,
    /// `scale.x` heredado de la lata: -1 si la ultima embestida la dejo mirando a la derecha.
    pub scale: f32,
    /// Sentido del ultimo movimiento de la tijera (false = abajo).
    pub up: bool,
    /// Cuadros desde que la tijera empezo a moverse.
    pub t: i16,
    pub started: bool,
    pub flame: Flame,
    from: f32,
    to: f32,
    sway_t: f32,
    sway_secs: f32,
    stop: u16,
    left: bool,
    /// `StartPattern` llama `move_cr()` antes de asignar `direction`: el primer vaiven siempre sale hacia la izquierda.
    first_sway: bool,
    /// `overrideMove`: el proximo trayecto es al centro; `home` = ya va o ya llego.
    leaving: bool,
    home: bool,
    /// Llego al centro y termino la espera (clip `Idle` del carrito).
    pub parked: bool,
}

impl Broken {
    pub fn new(scale: f32) -> Self {
        Broken {
            x: 0.0,
            scale,
            up: false,
            t: FIRST_DELAY,
            started: false,
            flame: Flame::OFF,
            from: 0.0,
            to: 0.0,
            sway_t: 0.0,
            sway_secs: 0.0,
            stop: 0,
            left: scale > 0.0,
            first_sway: true,
            leaving: false,
            home: false,
            parked: false,
        }
    }

    /// Lo que tarda la tijera en el sentido actual.
    pub fn move_frames(&self) -> i16 {
        if self.up { 30 } else { 37 }
    }

    fn arrived(&self) -> bool {
        !self.started || self.t >= self.move_frames()
    }

    /// Altura del raton (su transform).
    pub fn mouse_y(&self) -> f32 {
        let table: &[f32] = if self.up { &RISE_UP } else { &RISE_DOWN };
        if !self.started {
            return CAN_Y;
        }
        CAN_Y - RISE_UP[0] + table[(self.t.max(0) as usize).min(table.len() - 1)]
    }

    fn turn_scissor(&mut self, up: bool) {
        (self.started, self.up, self.t) = (true, up, 0);
    }

    fn step_cycle(&mut self, p: &Props) {
        self.t = self.t.saturating_add(1);
        self.flame.advance();
        if !self.started {
            if self.t >= 0 {
                self.turn_scissor(true);
            }
            return;
        }
        let charge = self.t == self.move_frames() + CHARGE_AFTER;
        let f = &mut self.flame;
        match f.step {
            FlameStep::Off | FlameStep::End if charge => {
                f.scale = 0.0;
                f.go(FlameStep::Charge, 1);
            }
            FlameStep::Charge if f.t >= frames(p.flame_charge) + CHARGE_EXTRA => f.go(FlameStep::On, 0),
            FlameStep::On if f.t >= FLAME_ON => f.go(FlameStep::End, -1),
            FlameStep::End if f.t == AFTER_FLAME => self.turn_scissor(!self.up),
            _ => {}
        }
    }

    fn step_sway(&mut self, p: &Props, rng: &mut u32) {
        if self.stop > 0 {
            self.stop -= 1;
            self.parked = self.home && self.stop == 0;
            return;
        }
        if self.parked {
            return;
        }
        if self.sway_secs <= 0.0 {
            let reach = rand_range(rng, p.broken_range.0, p.broken_range.1);
            self.from = self.x;
            let go_left = self.first_sway || self.left;
            self.first_sway = false;
            self.to = if go_left { -reach } else { reach };
            if self.leaving {
                (self.to, self.home) = (0.0, true);
            }
            self.sway_secs = ((self.to - self.from).abs() / p.broken_speed).max(DT);
            self.sway_t = 0.0;
        }
        self.sway_t += DT;
        self.x = in_out_sine(self.from, self.to, self.sway_t / self.sway_secs);
        if self.sway_t >= self.sway_secs {
            (self.sway_secs, self.stop, self.left) = (0.0, SWAY_STOP, !self.left);
        }
    }

    pub fn step(&mut self, p: &Props, rng: &mut u32) {
        self.step_cycle(p);
        self.step_sway(p, rng);
    }

    /// `Transform`: baja si estaba arriba, corta el ciclo de llamas y vuelve al centro.
    pub fn leave(&mut self) {
        self.leaving = true;
        self.cut_flames();
    }

    /// `death_cr`: sin `main_cr` nadie encoge las llamas; la encendida pasa al piloto y asi se queda.
    pub fn cut_flames(&mut self) {
        if self.flame.step == FlameStep::On {
            self.flame.go(FlameStep::End, 0);
        }
    }

    /// Tras `leave`: 3031 -> 3036 acaba el trayecto, espera, 3052 -> 3067 va al centro y espera otra vez.
    pub fn step_leave(&mut self, p: &Props, rng: &mut u32) {
        self.t = self.t.saturating_add(1);
        self.flame.advance();
        if self.up && self.arrived() {
            self.turn_scissor(false);
        }
        self.step_sway(p, rng);
    }

    /// K.O. en Simple (`CrazyScissor`): el carrito se queda y la tijera sube y baja sin parar.
    pub fn step_crazy(&mut self) {
        self.t = self.t.saturating_add(1);
        self.flame.t = self.flame.t.saturating_add(1);
        if self.arrived() {
            self.turn_scissor(!self.up);
        }
    }

    pub fn ready_to_be_eaten(&self) -> bool {
        self.parked && !self.up && self.arrived()
    }
}
