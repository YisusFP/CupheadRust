//! Pip and Dot: el balanceo (`DicePalaceDominoLevelDominoSwing`), el orden de los ataques (`dicepalacedominoPattern_cr`) y su
//! Animator (`animator_level_dice_palace_domino`).
use super::props::{PATTERN, SWING_REACH, SWING_SPEED};
use super::*;
use crate::math::sinf;

/// Mientras suena `intro_start_loop`.
pub const INTRO_START: u8 = 0;
pub const INTRO: u8 = 1;
pub const IDLE: u8 = 2;
pub const BIRD: u8 = 3;
pub const BALL: u8 = 4;
/// Suena `death_start_loop` hasta `EndDeathLoop` (0,5417 s).
pub const DEATH_START: u8 = 5;
/// Se repite hasta que se va la pantalla.
pub const DEATH: u8 = 6;

/// Cuadros (24 por segundo) de cada clip.
const FRAMES: [f32; 7] = [6.0, 24.0, 55.0, 51.0, 50.0, 14.0, 45.0];
/// `SpawnBall` y `SpawnBoomerang`.
const BALL_AT: f32 = 1.0;
const BIRD_AT: f32 = 1.5;
/// `SwingBackSFX`, `SwingForwardSFX` y `SwingBackSFX` de la espera (el primero de adelante es del cuadro 0).
const SWINGS: [(f32, Cue); 3] =
    [(14.0 / 24.0, Cue::SwingBack), (28.0 / 24.0, Cue::SwingForward), (42.0 / 24.0, Cue::SwingBack)];
/// `intro_cr`: segundos de escena hasta «Continue», y cuadros que tarda en empezar a contar. Calibrado con 000959, donde la
/// espera lleva 30 cuadros en `WALLOP!` (29 y 28 en las otras dos trazas: depende de lo que tardo en cargar la escena).
const INTRO_WAIT: f32 = 2.0;
const INTRO_LATE: u16 = 2;
/// `DamageReceiver.ENEMY_HIT_PAUSE_TIME`: lo que se queda quieta con cada golpe del super.
const HIT_PAUSE: f32 = 0.15;
/// `Domino` cuelga de `Domino_Swing`, que gira alrededor de `swingPosY` (440).
const HOME: (f32, f32) = (351.0, 440.0 - 186.0);
const BALL_ROOT: (f32, f32) = (50.0, -202.0);
const BIRD_ROOT: (f32, f32) = (74.0, 18.0);

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Step {
    /// `intro_cr`.
    Intro,
    /// Hasta `WALLOP!`.
    Asleep,
    /// Entre ataque y ataque.
    Rest,
    /// `initialAttackDelay`.
    Warn,
    /// Pidio el ataque: su clip empieza cuando acaba la vuelta de la espera.
    Asked,
    Attack,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Pair {
    /// Angulo del balanceo.
    angle: f32,
    /// Segundos en el clip.
    pub t: f32,
    /// `happyAttackDelay` y `sadAttackDelay`: se sortean una sola vez.
    pub ball_delay: f32,
    pub bird_delay: f32,
    left: u16,
    /// Cuadros que le quedan quieta por el super.
    pause: u16,
    pub clip: u8,
    pub step: Step,
    /// Turno en `PATTERN` y en las tres listas de la bola.
    pub pattern: u8,
    pub angle_i: u8,
    pub up_i: u8,
    pub pink_i: u8,
    /// Triggers «Continue» y «OnBird» u «OnProjectile».
    go_on: bool,
    attack: bool,
    /// Se balancea desde que acaba «Intro».
    swing: bool,
}

impl Pair {
    pub fn new(p: &Props, rng: &mut u32) -> Pair {
        let turn = |rng: &mut u32, n: usize| rand_int(rng, 0, n as i32) as u8;
        Pair {
            angle: 0.0,
            t: MINI_LEAD % (FRAMES[0] / 24.0),
            ball_delay: rand_range(rng, p.ball_delay.0, p.ball_delay.1),
            bird_delay: rand_range(rng, p.bird_delay.0, p.bird_delay.1),
            left: wait_frames(INTRO_WAIT - MINI_LEAD) + INTRO_LATE,
            pause: 0,
            clip: INTRO_START,
            step: Step::Intro,
            pattern: turn(rng, PATTERN.len()),
            angle_i: turn(rng, p.angles.len()),
            up_i: turn(rng, p.ups.len()),
            pink_i: turn(rng, p.pinks.len()),
            go_on: false,
            attack: false,
            swing: false,
        }
    }

    /// `transform` de `Domino`.
    pub fn at(&self) -> (f32, f32) {
        (HOME.0, HOME.1 + sinf(self.angle) * SWING_REACH)
    }

    /// Collider: centro y semiejes.
    pub fn area(&self) -> (f32, f32, f32, f32) {
        let (x, y) = self.at();
        (x + curves::body_x(self.clip, self.t), y - 227.86, 60.09, 99.0)
    }

    /// El ataque que toca es el pajaro.
    fn bird_next(&self) -> bool {
        PATTERN[self.pattern as usize]
    }

    fn go(&mut self, clip: u8, t: f32) {
        (self.clip, self.t) = (clip, t);
    }

    fn wait(&mut self, step: Step, frames: u16) {
        (self.step, self.left) = (step, frames);
    }

    /// Golpe del super: animacion y balanceo se paran.
    pub fn freeze(&mut self) {
        self.pause = wait_frames(HIT_PAUSE);
    }

    /// Trigger «OnDeath»: sale de cualquier estado.
    pub fn die(&mut self) {
        self.go(DEATH_START, 0.0);
    }

    fn dying(&self) -> bool {
        self.clip >= DEATH_START
    }

    /// La escena tardo `frames` cuadros mas en arrancar.
    #[cfg(test)]
    pub fn delay_start(&mut self, frames: u16) {
        self.left += frames;
    }
}

impl DominoState {
    /// `move_cr` del balanceo e `intro_cr`, `dicepalacedominoPattern_cr` y las corrutinas de cada ataque.
    pub(super) fn step_pair(&mut self, started: bool, dt: f32) {
        let mut d = self.pair;
        d.swing |= d.clip == IDLE;
        if d.swing && d.pause == 0 {
            d.angle += SWING_SPEED * dt;
            if d.angle > core::f32::consts::TAU {
                d.angle -= core::f32::consts::TAU;
            }
        }
        if !d.dying() {
            self.step_attack(&mut d, started);
        }
        self.pair = d;
    }

    fn step_attack(&mut self, d: &mut Pair, started: bool) {
        let p = self.props();
        d.left = d.left.saturating_sub(1);
        let ready = d.left == 0;
        match d.step {
            Step::Intro if ready => {
                (d.go_on, d.step) = (true, Step::Asleep);
                self.cue(Cue::Intro);
            }
            Step::Asleep if started => d.wait(Step::Rest, wait_frames(1.0) - 1),
            Step::Rest if ready => {
                d.pattern = (d.pattern + 1) % PATTERN.len() as u8;
                d.wait(Step::Warn, wait_frames(p.warning));
            }
            Step::Warn if ready => (d.step, d.attack) = (Step::Asked, true),
            Step::Asked if matches!(d.clip, BIRD | BALL) => {
                d.step = Step::Attack;
                if d.clip == BALL {
                    self.cue(Cue::BallAttack);
                }
            }
            Step::Attack if d.clip == IDLE => {
                let delay = if d.bird_next() { d.bird_delay } else { d.ball_delay };
                // el nivel ve el estado `Idle` un cuadro despues y gasta otro en `yield return null`
                d.wait(Step::Rest, wait_frames(delay) + 1);
            }
            _ => {}
        }
    }

    /// Un paso del Animator de la pareja, con los eventos de cada clip.
    pub(super) fn animate_pair(&mut self, rng: &mut u32, dt: f32) {
        let mut d = self.pair;
        if d.pause > 0 {
            self.pair.pause -= 1;
            return;
        }
        if core::mem::take(&mut d.go_on) {
            d.go(INTRO, 0.0);
            self.pair = d;
            return;
        }
        let before = d.t;
        let end = lap(&mut d.t, dt, FRAMES[d.clip as usize] / 24.0);
        let passed = |at: f32| before < at && d.t >= at;
        match d.clip {
            IDLE => {
                if let Some((_, cue)) = SWINGS.into_iter().find(|&(at, _)| passed(at)) {
                    self.cue(cue);
                }
            }
            BALL if passed(BALL_AT) => self.throw_ball(&mut d, rng, dt),
            BIRD if passed(BIRD_AT) => {
                let (x, y) = d.at();
                self.birds.add(Bird::new(x + BIRD_ROOT.0, y + BIRD_ROOT.1).fly(self.props(), dt));
            }
            _ => {}
        }
        if let Some(rest) = end {
            let next = match d.clip {
                IDLE if core::mem::take(&mut d.attack) => {
                    if d.bird_next() {
                        BIRD
                    } else {
                        BALL
                    }
                }
                INTRO | BIRD | BALL | IDLE => IDLE,
                DEATH_START | DEATH => DEATH,
                other => other,
            };
            d.go(next, rest);
            // eventos del cuadro 0
            match next {
                IDLE => self.cue(Cue::SwingForward),
                BIRD => {
                    self.cue(Cue::BirdAttack);
                    self.cue(Cue::SwingForward);
                }
                DEATH => self.cue(Cue::Death),
                _ => {}
            }
        }
        self.pair = d;
    }

    /// `spawn_ball_cr`: angulo, sentido y color salen de tres listas de distinto largo que avanzan juntas.
    fn throw_ball(&mut self, d: &mut Pair, rng: &mut u32, dt: f32) {
        let p = self.props();
        let (x, y) = d.at();
        let (angle, up) = (p.angles[d.angle_i as usize], p.ups[d.up_i as usize]);
        let pink = p.pinks[d.pink_i as usize];
        // `SetParryable`: las normales sortean azul o naranja
        let look = if pink { ball::PINK } else { ball::BLUE + rand_bool(rng) as u8 };
        self.balls.add(Ball::new((x + BALL_ROOT.0, y + BALL_ROOT.1), angle, up, p.ball_speed, look).fly(dt));
        d.angle_i = (d.angle_i + 1) % p.angles.len() as u8;
        d.up_i = (d.up_i + 1) % p.ups.len() as u8;
        d.pink_i = (d.pink_i + 1) % p.pinks.len() as u8;
    }
}
