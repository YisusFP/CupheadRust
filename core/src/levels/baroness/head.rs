//! `BaronessLevelCastle::shoot_cr` y `shoot_easy_cr`: la Baronesa se asoma arriba del castillo, lanza un racimo y se
//! esconde. La corrutina pone los tiempos y su `Animator` los cumple al acabar la vuelta del clip en curso.
use super::shots::{self, Shots};
use super::*;

/// Clips `baroness_pop_up`, una vuelta de `baroness_idle`, `baroness_shoot`, `baroness_leave` y la rabieta.
const POP_SECS: f32 = 0.75;
const IDLE_LAP: f32 = 20.0 / 60.0;
pub const SHOOT_SECS: f32 = 25.0 / 60.0;
const LEAVE_SECS: f32 = 25.0 / 60.0;
pub const MAD_SECS: f32 = 168.0 / 60.0;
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
    /// Segundos del clip en curso (en `Ready`, de la vuelta de `baroness_idle` o de `baroness_shoot`).
    pub t: f32,
    /// En `Ready`: esta en `baroness_shoot`.
    pub shooting: bool,
    /// `baronessPoppedUp`: asomada, con el collider encendido, desde que empieza a salir hasta que decide irse.
    pub out: bool,
    /// Triggers `ToShoot` y `Leave`, que esperan a que acabe la vuelta.
    to_shoot: bool,
    to_leave: bool,
    /// Ya empezo su ciclo (`miniBossStart`), y segundos para asomarse.
    pub active: bool,
    wait: f32,
    /// Segundos desde que se asomo (o desde el ultimo `ToShoot` en Simple) y los que se queda.
    out_t: f32,
    delay: f32,
    /// Simple: se queda asomada disparando hasta que la vencen.
    pub last_stand: bool,
    /// `HitFlash` de `BaronessShootPoint`.
    pub flash: f32,
    times: Cue,
}

impl Baroness {
    pub fn new(p: &props::VonBonbon, rng: &mut u32) -> Self {
        Baroness {
            pose: Pose::Hidden,
            t: 0.0,
            shooting: false,
            out: false,
            to_shoot: false,
            to_leave: false,
            active: false,
            wait: 0.0,
            out_t: 0.0,
            delay: 0.0,
            last_stand: false,
            flash: 0.0,
            times: Cue::start(p.time_strings, rng),
        }
    }

    pub fn start(&mut self, p: &props::VonBonbon) {
        self.active = true;
        self.wait = self.times.next_num(p.time_strings);
    }

    /// Se le ve en la torre.
    pub fn popped(&self) -> bool {
        matches!(self.pose, Pose::Popping | Pose::Ready | Pose::Leaving)
    }

    /// El collider: se le pega tambien mientras sale (212818: danada desde el cuadro en que se asoma).
    pub fn hittable(&self) -> bool {
        self.out
    }

    fn set(&mut self, pose: Pose) {
        (self.pose, self.t, self.shooting) = (pose, 0.0, false);
    }

    fn pop_up(&mut self) {
        self.set(Pose::Popping);
        (self.out, self.to_shoot, self.to_leave, self.out_t) = (true, true, false, 0.0);
    }

    /// Trigger `Leave`: se va cuando acabe la vuelta del clip.
    pub fn leave(&mut self) {
        if self.out {
            (self.out, self.to_leave) = (false, true);
        }
    }

    /// Un `Play` de otro clip la quita de la torre.
    pub fn hide(&mut self) {
        self.set(Pose::Hidden);
        (self.out, self.to_shoot, self.to_leave) = (false, false, false);
    }

    pub fn mad(&mut self) {
        self.set(Pose::Mad);
    }

    pub fn last_stand(&mut self) {
        self.last_stand = true;
        self.pop_up();
    }

    /// `aim` es `transform.position` del jugador: sus pies.
    pub fn step(&mut self, p: &props::VonBonbon, shots: &mut Shots, aim: (f32, f32), rng: &mut u32, dt: f32) {
        self.flash = (self.flash - dt).max(0.0);
        self.clock(p, rng, dt);
        self.animate(p, shots, aim, dt);
    }

    fn clock(&mut self, p: &props::VonBonbon, rng: &mut u32, dt: f32) {
        self.out_t += dt;
        if self.last_stand {
            // `while (t < (float)p.attackDelay)`: el `MinMax` se vuelve a sortear en cada cuadro
            if self.out_t >= p.attack_delay.0 && self.out_t >= rand_range(rng, p.attack_delay.0, p.attack_delay.1) {
                (self.to_shoot, self.out_t) = (true, 0.0);
            }
        } else if self.out {
            if self.out_t >= self.delay {
                self.leave();
                // la espera corre desde que decide irse, no desde que se esconde (213136 f3687 -> f4000)
                self.wait = self.times.next_num(p.time_strings);
            }
        } else if self.active {
            self.wait -= dt;
            if self.wait <= 0.0 {
                self.pop_up();
                self.delay = rand_range(rng, p.attack_delay.0, p.attack_delay.1);
            }
        }
    }

    fn animate(&mut self, p: &props::VonBonbon, shots: &mut Shots, aim: (f32, f32), dt: f32) {
        self.t += dt;
        let over = |t: f32, len: f32| t >= len - 1e-4;
        match self.pose {
            Pose::Popping if over(self.t, POP_SECS) => self.set(Pose::Ready),
            Pose::Ready if self.shooting && over(self.t, SHOOT_SECS) => {
                self.set(if self.to_leave { Pose::Leaving } else { Pose::Ready });
            }
            Pose::Ready if !self.shooting && over(self.t, IDLE_LAP) => {
                if core::mem::take(&mut self.to_shoot) {
                    (self.t, self.shooting) = (0.0, true);
                    shots::bunch(shots, SHOOT_AT, aim, AIM_FROM, p.speed);
                } else if self.to_leave {
                    self.set(Pose::Leaving);
                } else {
                    self.t -= IDLE_LAP;
                }
            }
            Pose::Leaving if over(self.t, LEAVE_SECS) => self.set(Pose::Hidden),
            Pose::Mad if over(self.t, MAD_SECS) => self.set(Pose::Hidden),
            _ => {}
        }
        if self.pose == Pose::Leaving {
            self.to_leave = false;
        }
    }
}
