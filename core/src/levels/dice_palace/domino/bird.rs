//! `DicePalaceDominoLevelBoomerang`: cruza hacia la izquierda, baja en picada y regresa pegado al piso.
use super::props::BIRD_HP;
use super::*;

pub const LEFT: u8 = 0;
pub const DROP_START: u8 = 1;
pub const DROP: u8 = 2;
pub const DROP_END: u8 = 3;
pub const RIGHT: u8 = 4;
/// Solo se ve el hijo `Death`.
pub const DEATH: u8 = 5;
/// Cuadros (24 por segundo) de cada clip.
const FRAMES: [f32; 6] = [7.0, 1.0, 12.0, 1.0, 7.0, 5.0];
/// `SpawnEffect`.
const POOF_AT: f32 = 4.0 / 24.0;

const TURN_X: f32 = -440.0;
const GONE_X: f32 = 840.0;
/// `BoxCollider2D`: desplazamiento y semiejes.
const AREA: (f32, f32, f32, f32) = (-7.0, -36.0, 34.35, 61.625);
/// `dropPoint`: el suelo mas el alto del collider.
const LOW_Y: f32 = GROUND_Y + 2.0 * AREA.3;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug, Default)]
pub enum Step {
    #[default]
    Left,
    /// Espera a que acabe la vuelta del aleteo.
    Turn,
    Drop,
    /// Pidio «OnStop».
    Stop,
    Right,
    Dead,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Bird {
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    /// Segundos en el clip.
    pub t: f32,
    /// Cuadros quieta la animacion por el super.
    pause: u16,
    pub clip: u8,
    pub step: Step,
    pub on: bool,
    /// Aun no pasa por el Animator: el evento del cuadro 0 sale en su primer paso.
    fresh: bool,
    /// Lo mataron las balas (`Killed`): el dibujo desaparece al momento.
    pub shot: bool,
}

impl Slot for Bird {
    fn is_free(&self) -> bool {
        !self.on
    }
}

/// Lo que paso en un paso del Animator.
#[derive(Clone, Copy, PartialEq)]
enum Ev {
    None,
    Flap,
    Poof,
}

impl Bird {
    pub fn new(x: f32, y: f32) -> Bird {
        Bird { x, y, hp: BIRD_HP, on: true, fresh: true, ..Bird::default() }
    }

    /// `Start` corre en el mismo cuadro en que nace y ya avanza un paso.
    pub fn fly(mut self, p: &Props, dt: f32) -> Bird {
        self.travel(p, dt);
        self
    }

    pub fn alive(&self) -> bool {
        self.on && self.step != Step::Dead
    }

    /// Collider: centro y semiejes.
    pub fn area(&self) -> (f32, f32, f32, f32) {
        (self.x + AREA.0, self.y + AREA.1, AREA.2, AREA.3)
    }

    pub fn freeze(&mut self) {
        self.pause = wait_frames(0.15);
    }

    /// `Die`: se apaga el collider y el clip «Death» espera a que acabe la vuelta.
    pub fn die(&mut self, shot: bool) {
        (self.step, self.shot) = (Step::Dead, shot);
    }

    /// `move_cr` y `fly_right_cr`. Devuelve `true` en el cuadro en que empieza la picada.
    fn travel(&mut self, p: &Props, dt: f32) -> bool {
        let far = p.bird_speed * dt;
        match self.step {
            Step::Left if self.x > TURN_X => self.x -= far,
            Step::Left => self.step = Step::Turn,
            Step::Turn if self.clip == DROP_START => {
                self.step = Step::Drop;
                self.y -= far;
                return true;
            }
            Step::Drop if self.y > LOW_Y => self.y -= far,
            Step::Drop => self.step = Step::Stop,
            Step::Right if self.x < GONE_X => self.x += far,
            Step::Right => self.die(false),
            _ => {}
        }
        false
    }

    fn go(&mut self, clip: u8, t: f32) {
        (self.clip, self.t) = (clip, t);
    }

    fn animate(&mut self, p: &Props, dt: f32) -> Ev {
        if self.pause > 0 {
            self.pause -= 1;
            return Ev::None;
        }
        if self.clip == DROP && self.step == Step::Stop {
            // `ChangeDirection` es el evento del cuadro 0 y `fly_right_cr` avanza en el mismo cuadro
            self.go(DROP_END, 0.0);
            self.step = Step::Right;
            self.travel(p, dt);
            return Ev::None;
        }
        let first = core::mem::take(&mut self.fresh);
        let before = self.t;
        let end = lap(&mut self.t, dt, FRAMES[self.clip as usize] / 24.0);
        if self.clip == DEATH {
            if end.is_some() {
                self.on = false;
            }
            return if before < POOF_AT && self.t >= POOF_AT { Ev::Poof } else { Ev::None };
        }
        let Some(rest) = end else { return if first { Ev::Flap } else { Ev::None } };
        let next = match self.clip {
            _ if self.step == Step::Dead => DEATH,
            LEFT if self.step == Step::Turn => DROP_START,
            DROP_START => DROP,
            DROP_END => RIGHT,
            other => other,
        };
        self.go(next, rest);
        if matches!(next, LEFT | RIGHT) { Ev::Flap } else { Ev::None }
    }
}

impl DominoState {
    pub(super) fn step_birds(&mut self, dt: f32) {
        let p = self.props();
        for i in 0..self.birds.used() {
            let mut b = self.birds[i];
            if b.on && b.travel(p, dt) {
                self.cue(Cue::BirdDive);
            }
            self.birds[i] = b;
        }
    }

    /// Antes que la pareja: el que nace en este cuadro empieza a animarse en el siguiente.
    pub(super) fn animate_birds(&mut self, rng: &mut u32, dt: f32) {
        let p = self.props();
        for i in 0..self.birds.used() {
            let mut b = self.birds[i];
            if !b.on {
                continue;
            }
            match b.animate(p, dt) {
                Ev::Flap => self.cue(Cue::BirdFlap),
                Ev::Poof => {
                    self.fx.add(Fx::poof(b.x, b.y, rng));
                }
                Ev::None => {}
            }
            self.birds[i] = b;
        }
        self.birds.trim();
    }
}
