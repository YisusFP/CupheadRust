//! `DicePalaceRouletteLevelRoulette`: cruza la pantalla girando (`twirl_cr`) y luego se queda en un lado mientras caen
//! canicas (`marble_drop_cr`). `think` son sus corrutinas y la del nivel (`dicepalaceroulettePattern_cr`); `animate`, su
//! Animator.
//!
//! El error del original que hay que conservar: `StopCoroutine(twirl_vary_speed_cr())` crea una corrutina nueva en vez de
//! parar la que corre. Cada serie de giros deja la suya viva y todas cambian la misma `speed`: 16 por cuadro en la primera,
//! 32 en la segunda, 48 en la tercera... Tampoco esperan a nadie: siguen durante las canicas y en la pausa de un parry.
use super::props::drops;
use super::*;

pub const INTRO: u8 = 0;
pub const TRAVEL: u8 = 1;
pub const START: u8 = 2;
pub const LOOP: u8 = 3;
pub const END: u8 = 4;
pub const DEATH: u8 = 5;
const NONE: u8 = u8::MAX;
/// Cuadros (24 por segundo) de cada clip.
const FRAMES: [f32; 6] = [11.0, 22.0, 15.0, 6.0, 16.0, 35.0];
/// `Roulette_Intro` empieza 2 s despues de cargar la escena.
const INTRO_AT: f32 = 2.0;

/// `maxPoint` de cada lado.
pub const LEFT: f32 = -630.0;
pub const RIGHT: f32 = 490.0;
/// `stopDist`: a esta distancia del final empieza a frenar.
const STOP_DIST: f32 = 200.0;
const CRAWL: f32 = 50.0;
/// Eventos `TwirlStart` y `TwirlStop` de `Roulette_Travel`; el ultimo es el del segundo 0 de la vuelta siguiente.
const BRAKES: [(f32, bool); 4] = [(2.0 / 24.0, false), (11.0 / 24.0, true), (13.0 / 24.0, false), (22.0 / 24.0, true)];
/// Los eventos caen justo en un cuadro de 60 Hz: margen para el redondeo de la suma.
const EPS: f32 = 2e-5;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Step {
    /// `dicepalaceroulettePattern_cr` espera 1 s.
    Wait,
    /// `State.Idle`: el patron siguiente sale en el proximo cuadro.
    Next,
    Twirl,
    /// `Roulette_Attack_Start`, hasta que empieza el bucle.
    Rise,
    /// Espera para la canica `next`.
    Drop,
    Hold,
    /// 0,5 s despues de `Continue`.
    End,
    Dead,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Wheel {
    pub x: f32,
    /// Donde estaba al empezar el cuadro: la fisica de Unity va antes que `Update`.
    pub was_x: f32,
    /// Segundos en el clip (negativo: aun no empieza la introduccion).
    pub t: f32,
    pub speed: f32,
    left: u16,
    /// `IsHitPaused`: cuadros que le quedan parada por el golpe de una super.
    frozen: u16,
    pub step: Step,
    pub clip: u8,
    /// `animator.Play` pendiente para el Animator de este cuadro.
    play: u8,
    pub on_right: bool,
    /// `slowDown`.
    slow: bool,
    /// `stopTwirl`.
    pub stopped: bool,
    /// Corrutinas `twirl_vary_speed_cr` vivas.
    pub varying: u8,
    /// Cruces que faltan.
    pub crosses: u8,
    /// `NextPattern`: el ultimo patron fueron las canicas.
    pub marbles: bool,
    /// Lista de canicas y paso que sigue.
    pub list: u8,
    next: u8,
    /// Trigger `Continue`.
    go_on: bool,
    /// `stopMarbles`.
    pub spent: bool,
    /// `firstLaunch`.
    first: bool,
}

impl Wheel {
    pub fn new(marbles: bool) -> Wheel {
        Wheel {
            x: 362.0,
            was_x: 362.0,
            t: MINI_LEAD - uwait(INTRO_AT),
            speed: 0.0,
            left: wait_frames(1.0),
            frozen: 0,
            step: Step::Wait,
            clip: INTRO,
            play: NONE,
            on_right: true,
            slow: false,
            stopped: false,
            varying: 0,
            crosses: 0,
            marbles,
            list: 0,
            next: 0,
            go_on: false,
            spent: false,
            first: true,
        }
    }

    fn wait(&mut self, step: Step, secs: f32) {
        (self.step, self.left) = (step, wait_frames(secs));
    }

    /// Fija lo que falta de la espera en curso.
    #[cfg(test)]
    pub fn left_for(&mut self, frames: u16) {
        self.left = frames;
    }

    /// Una vuelta de una `twirl_vary_speed_cr`. Es por cuadro, no por segundo.
    fn vary(&mut self, top: f32) {
        let by = top / 50.0;
        if self.slow {
            if self.speed <= CRAWL {
                self.slow = false;
            } else {
                self.speed -= by;
            }
        } else if self.speed < top {
            self.speed += by;
        }
    }

    /// Una vuelta de `twirl_cr`.
    fn twirl(&mut self, dt: f32) {
        if self.x == self.goal() {
            self.on_right = !self.on_right;
            self.crosses -= 1;
            if self.crosses == 0 {
                self.step = Step::Next;
                return;
            }
            self.slow = false;
        }
        if self.stopped {
            return;
        }
        let far = self.goal() - self.x;
        let reach = if self.frozen > 0 { 0.0 } else { self.speed * dt };
        self.x = match far {
            _ if far.abs() <= reach => self.goal(),
            _ if far < 0.0 => self.x - reach,
            _ => self.x + reach,
        };
        if far.abs() < STOP_DIST {
            self.slow = true;
        }
    }

    fn goal(&self) -> f32 {
        if self.on_right { LEFT } else { RIGHT }
    }

    /// `DamageReceiver.pauseAnim_cr`: la super la deja quieta 0,15 s.
    pub fn freeze(&mut self) {
        if self.frozen == 0 {
            self.frozen = wait_frames(0.15);
        }
    }

    /// `StartDeath`: `StopAllCoroutines`.
    pub fn die(&mut self) {
        (self.step, self.varying, self.frozen) = (Step::Dead, 0, 0);
        (self.clip, self.t, self.play) = (DEATH, 0.0, NONE);
    }

    /// Reloj de `Roulette_Travel`. Devuelve `true` si empezo otra vuelta.
    fn travel(&mut self, dt: f32) -> bool {
        let before = self.t;
        self.t += dt;
        for (at, stop) in BRAKES {
            if before + EPS < at && at <= self.t + EPS {
                self.stopped = stop;
            }
        }
        let len = FRAMES[TRAVEL as usize] / 24.0;
        let lapped = self.t + EPS >= len;
        if lapped {
            self.t = (self.t - len).max(0.0);
        }
        lapped
    }
}

impl RouletteState {
    /// Las corrutinas de un cuadro. En la pausa de un parry (`dt` = 0) tambien corren, pero sus `WaitForSeconds` no avanzan.
    pub(super) fn think(&mut self, rng: &mut u32, looks: &mut u32, dt: f32) {
        let p = self.props();
        let w = &mut self.wheel;
        if w.step == Step::Dead {
            return;
        }
        if dt > 0.0 {
            w.left = w.left.saturating_sub(1);
            w.frozen = w.frozen.saturating_sub(1);
        }
        (0..w.varying).for_each(|_| w.vary(p.speed));
        let due = dt > 0.0 && w.left == 0;
        match w.step {
            Step::Wait if due => self.next_pattern(rng, dt),
            Step::Next => self.next_pattern(rng, dt),
            Step::Twirl => w.twirl(dt),
            Step::Rise if w.clip == LOOP => {
                w.wait(Step::Drop, p.first);
                self.cue(Cue::BallsStart);
            }
            Step::Drop if due => match drops(p.lists[w.list as usize], w.next as usize) {
                Some((a, b)) => {
                    w.next += 1;
                    w.wait(Step::Drop, p.delay);
                    self.drop_marble(looks, a);
                    if let Some(b) = b {
                        self.drop_marble(looks, b);
                    }
                }
                None => {
                    w.spent = true;
                    w.wait(Step::Hold, p.hesitate);
                    self.cue(Cue::BallsEnd);
                }
            },
            Step::Hold if due => {
                w.go_on = true;
                w.wait(Step::End, 0.5);
                self.cue(Cue::AttackEnd);
            }
            Step::End if due => w.step = Step::Next,
            _ => {}
        }
    }

    fn next_pattern(&mut self, rng: &mut u32, dt: f32) {
        let p = self.props();
        let w = &mut self.wheel;
        w.marbles = !w.marbles;
        if w.marbles {
            (w.step, w.play) = (Step::Rise, START);
            w.list = rand_int(rng, 0, p.lists.len() as i32) as u8;
            (w.next, w.first, w.spent) = (0, true, false);
            self.cue(Cue::AttackStart);
        } else {
            (w.step, w.play) = (Step::Twirl, TRAVEL);
            w.crosses = p.crosses[rand_int(rng, 0, p.crosses.len() as i32) as usize];
            w.varying = w.varying.saturating_add(1);
            w.vary(p.speed);
            w.slow = false;
            w.twirl(dt);
        }
    }

    /// Un paso del Animator.
    pub(super) fn animate(&mut self, dt: f32) {
        let w = &mut self.wheel;
        if w.frozen > 0 {
            return;
        }
        if w.play != NONE {
            // el clip que se corta todavia da los eventos de este cuadro (f1173: `TwirlStop` cae ahi y la ruleta sigue
            // frenada al empezar los giros de f1640)
            if w.clip == TRAVEL {
                w.travel(dt);
            }
            (w.clip, w.t, w.play) = (w.play, 0.0, NONE);
            if w.clip == TRAVEL {
                w.stopped = true;
                self.cue(Cue::Travel);
            }
            return;
        }
        if w.clip == TRAVEL {
            if w.travel(dt) {
                self.cue(Cue::Travel);
            }
            return;
        }
        let asleep = w.t < 0.0;
        if w.clip == INTRO {
            w.t += dt;
            if asleep && w.t >= 0.0 {
                self.cue(Cue::Intro);
            }
            return;
        }
        let Some(rest) = lap(&mut w.t, dt, FRAMES[w.clip as usize] / 24.0) else { return };
        match w.clip {
            START => (w.clip, w.t) = (LOOP, rest),
            LOOP if core::mem::take(&mut w.go_on) => (w.clip, w.t) = (END, rest),
            END => (w.clip, w.t) = (TRAVEL, rest),
            _ => {}
        }
        if w.clip == LOOP {
            self.launch();
        }
    }

    /// `SpawnMarbleAnimation`: cada vuelta del bucle sale un chorro de canicas hacia arriba. El primero no se ve: su
    /// Animator pide `!IsFirstTime` para salir del estado vacio.
    fn launch(&mut self) {
        let w = &mut self.wheel;
        if w.spent || core::mem::take(&mut w.first) {
            return;
        }
        if let Some(t) = self.launches.iter_mut().find(|t| **t < 0.0) {
            *t = 0.0;
        }
    }
}
