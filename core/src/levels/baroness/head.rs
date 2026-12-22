//! `BaronessLevelCastle::shoot_cr`: la Baronesa se asoma arriba del castillo, lanza un racimo y se esconde.
use super::shots::{self, Shots};
use super::*;

/// Clips `baroness_pop_up`, `baroness_leave` y la rabieta (`mad_start` + 4 vueltas + `mad_end`).
const POP_SECS: f32 = 0.75;
const LEAVE_SECS: f32 = 0.417;
pub const MAD_SECS: f32 = 0.542 + 4.0 * 0.333 + 0.27;
/// `BaronessShootPoint` del castillo y el transform desde el que apunta.
const SHOOT_AT: (f32, f32) = (286.0, 161.0);
const AIM_FROM: (f32, f32) = (186.0, 20.0);

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Pose {
    Hidden,
    Popping,
    Ready,
    Leaving,
    Mad,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Baroness {
    pub pose: Pose,
    pub t: f32,
    /// Ya empezo su ciclo (`miniBossStart`), y segundos para asomarse.
    pub active: bool,
    wait: f32,
    /// Disparos de esta asomada, cuanto falta para el siguiente y si la golpearon.
    fired: bool,
    delay: f32,
    pub hit: bool,
    /// Simple: se queda asomada disparando hasta que la vencen.
    pub last_stand: bool,
    times: Cue,
}

impl Baroness {
    pub fn new(p: &props::VonBonbon, rng: &mut u32) -> Self {
        Baroness {
            pose: Pose::Hidden,
            t: 0.0,
            active: false,
            wait: 0.0,
            fired: false,
            delay: 0.0,
            hit: false,
            last_stand: false,
            times: Cue::start(p.time_strings, rng),
        }
    }

    pub fn start(&mut self, p: &props::VonBonbon) {
        self.active = true;
        self.wait = self.times.next_num(p.time_strings);
    }

    pub fn popped(&self) -> bool {
        matches!(self.pose, Pose::Popping | Pose::Ready | Pose::Leaving)
    }

    /// Solo se le puede pegar mientras esta asomada.
    pub fn hittable(&self) -> bool {
        self.pose == Pose::Ready
    }

    fn set(&mut self, pose: Pose) {
        self.pose = pose;
        self.t = 0.0;
    }

    pub fn leave(&mut self) {
        if matches!(self.pose, Pose::Popping | Pose::Ready) {
            self.set(Pose::Leaving);
        }
    }

    pub fn mad(&mut self) {
        self.set(Pose::Mad);
    }

    pub fn last_stand(&mut self) {
        self.last_stand = true;
        self.set(Pose::Popping);
    }

    fn after_leaving(&mut self, p: &props::VonBonbon) {
        self.set(Pose::Hidden);
        if self.active {
            self.wait = self.times.next_num(p.time_strings);
        }
    }

    /// `castle_shut`: la puerta esta cerrada, asi que puede asomarse.
    pub fn step(
        &mut self,
        p: &props::VonBonbon,
        shots: &mut Shots,
        castle_shut: bool,
        player: (f32, f32),
        rng: &mut u32,
        dt: f32,
    ) {
        self.t += dt;
        match self.pose {
            Pose::Hidden => {
                if !self.active {
                    return;
                }
                self.wait -= dt;
                if self.wait <= 0.0 && castle_shut {
                    self.set(Pose::Popping);
                }
            }
            Pose::Popping if self.t >= POP_SECS => {
                self.set(Pose::Ready);
                (self.fired, self.hit, self.delay) = (false, false, 0.0);
            }
            Pose::Ready => {
                self.delay -= dt;
                if self.delay > 0.0 {
                    return;
                }
                if self.last_stand || (!self.fired && !self.hit) {
                    shots::bunch(shots, SHOOT_AT, player, AIM_FROM, p.speed);
                    self.fired = true;
                    self.delay = rand_range(rng, p.attack_delay.0, p.attack_delay.1);
                } else {
                    self.set(Pose::Leaving);
                }
            }
            Pose::Leaving if self.t >= LEAVE_SECS => self.after_leaving(p),
            Pose::Mad if self.t >= MAD_SECS => self.set(Pose::Hidden),
            _ => {}
        }
    }
}
