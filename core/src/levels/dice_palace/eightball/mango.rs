//! `DicePalaceEightBallLevelEightBall`: se mece entre los dos lados y el centro, y desde el centro dispara. `shoot` y `spawn` son
//! sus corrutinas; `animate`, su Animator con los eventos `LoopCounter`, `HitLeftIdle` y `HitRightIdle`.
use super::props::{ATTACK_DURATION, IDLE_LOOPS, SHOOT_DELAY, SHOOT_SPEED};
use super::*;

pub const INTRO_START: u8 = 0;
pub const INTRO: u8 = 1;
pub const RIGHT_IDLE: u8 = 2;
pub const RIGHT_TO_MIDDLE: u8 = 3;
pub const MIDDLE_IDLE: u8 = 4;
pub const MIDDLE_TO_LEFT: u8 = 5;
pub const LEFT_IDLE: u8 = 6;
pub const LEFT_TO_MIDDLE: u8 = 7;
pub const MIDDLE_TO_RIGHT: u8 = 8;
pub const ATTACK_START: u8 = 9;
pub const ATTACK: u8 = 10;
pub const ATTACK_END: u8 = 11;
pub const DEATH: u8 = 12;

/// Cuadros (24 por segundo) de cada clip.
const FRAMES: [f32; 13] = [6.0, 13.0, 20.0, 7.0, 8.0, 7.0, 20.0, 7.0, 7.0, 7.0, 3.0, 6.0, 8.0];
/// Clip `Projectile` del efecto que se carga en `root` (luego pasa 10 cuadros apagado) y destello del disparo.
const CHARGE_LEN: f32 = 14.0 / 24.0;
const FLASH_LEN: f32 = 8.0 / 24.0;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Step {
    /// `intro_cr`: hasta que empieza `Right_Idle`.
    Asleep,
    Wait,
    /// Pidio atacar: solo sale del centro, al acabar una vuelta.
    Asked,
    /// `Attack_Start`.
    WindUp,
    /// El efecto se carga en `root`.
    Charge,
    /// Ya disparo; sigue abierta `attackDuration`.
    Hold,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Mango {
    /// Segundos en el clip (en `DEATH`, desde el K.O.).
    pub t: f32,
    /// Segundos del efecto que se carga y del destello; negativo = apagado.
    pub charge: f32,
    pub flash: f32,
    left: u16,
    spawn_left: u16,
    pub clip: u8,
    pub step: Step,
    /// `currentLoops`.
    loops: u8,
    /// `MovingLeft`.
    moving_left: bool,
    /// Triggers `Continue`, `OnAttack` y `OnEnd`.
    go_on: bool,
    attack: bool,
    end: bool,
    pub flash_flip: bool,
}

impl Mango {
    pub fn new() -> Mango {
        Mango {
            t: MINI_LEAD,
            charge: -1.0,
            flash: -1.0,
            // `Intro_Start` da vueltas de 0,25 s: el trigger llega justo despues de la sexta y sale en la septima (en las dos
            // trazas `Right_Idle` empieza 2,29 s despues de cargar la escena: 1,75 + 0,54)
            left: wait_frames(INTRO_WAIT - MINI_LEAD) + 1,
            spawn_left: 0,
            clip: INTRO_START,
            step: Step::Asleep,
            loops: 0,
            moving_left: true,
            go_on: false,
            attack: false,
            end: false,
            flash_flip: false,
        }
    }

    fn go(&mut self, clip: u8, t: f32) {
        (self.clip, self.t) = (clip, t);
    }

    /// Evento `LoopCounter`: a la tercera vuelta pide cambiar de sitio.
    fn count_loop(&mut self) {
        if self.loops < IDLE_LOOPS {
            self.loops += 1;
        } else {
            (self.go_on, self.loops) = (true, 0);
        }
    }

    /// Un paso del Animator.
    pub fn animate(&mut self, dt: f32) {
        for (t, len) in [(&mut self.charge, CHARGE_LEN), (&mut self.flash, FLASH_LEN)] {
            if *t >= 0.0 {
                *t += dt;
                if *t >= len {
                    *t = -1.0;
                }
            }
        }
        if self.clip == ATTACK && core::mem::take(&mut self.end) {
            self.go(ATTACK_END, 0.0);
            return;
        }
        if self.clip == DEATH {
            self.t += dt;
            return;
        }
        let before = self.t;
        let len = FRAMES[self.clip as usize] / 24.0;
        let end = lap(&mut self.t, dt, len);
        // los tres eventos caen un cuadro (de 24 fps) antes de acabar
        let event = len - 1.0 / 24.0;
        if before < event && self.t >= event {
            match self.clip {
                RIGHT_IDLE | MIDDLE_IDLE | LEFT_IDLE => self.count_loop(),
                MIDDLE_TO_LEFT => self.moving_left = false,
                MIDDLE_TO_RIGHT => self.moving_left = true,
                _ => {}
            }
        }
        let Some(rest) = end else { return };
        let next = match self.clip {
            INTRO_START if core::mem::take(&mut self.go_on) => INTRO,
            INTRO | MIDDLE_TO_RIGHT => RIGHT_IDLE,
            RIGHT_IDLE if self.moving_left && core::mem::take(&mut self.go_on) => RIGHT_TO_MIDDLE,
            LEFT_IDLE if !self.moving_left && core::mem::take(&mut self.go_on) => LEFT_TO_MIDDLE,
            MIDDLE_IDLE if core::mem::take(&mut self.go_on) => {
                [MIDDLE_TO_RIGHT, MIDDLE_TO_LEFT][self.moving_left as usize]
            }
            MIDDLE_IDLE if core::mem::take(&mut self.attack) => ATTACK_START,
            MIDDLE_TO_LEFT => LEFT_IDLE,
            RIGHT_TO_MIDDLE | LEFT_TO_MIDDLE | ATTACK_END => MIDDLE_IDLE,
            ATTACK_START => ATTACK,
            same => same,
        };
        self.go(next, rest);
    }

    pub fn die(&mut self) {
        self.go(DEATH, 0.0);
        (self.charge, self.flash) = (-1.0, -1.0);
    }
}

impl EightBallState {
    /// `intro_cr` y `shoot_bullet_cr`.
    pub(super) fn shoot(&mut self, state: &mut GameState) {
        let mut m = self.mango;
        m.left = m.left.saturating_sub(1);
        let ready = m.left == 0;
        match m.step {
            Step::Asleep if m.clip == RIGHT_IDLE => {
                self.cue(Cue::Awake);
                (m.step, m.left) = (Step::Wait, wait_frames(SHOOT_DELAY));
                m.spawn_left = wait_frames(self.props().spawn_delay);
            }
            Step::Asleep if ready && m.clip == INTRO_START => m.go_on = true,
            Step::Wait if ready => (m.step, m.attack) = (Step::Asked, true),
            Step::Asked if m.clip == ATTACK_START => {
                m.step = Step::WindUp;
                self.cue(Cue::AttackStart);
            }
            Step::WindUp if m.clip != ATTACK_START => (m.step, m.charge) = (Step::Charge, 0.0),
            Step::Charge if m.charge < 0.0 => {
                self.fire(state.x, state.y);
                (m.flash, m.flash_flip) = (0.0, rand_bool(&mut state.vfx_rng));
                (m.step, m.left) = (Step::Hold, wait_frames(ATTACK_DURATION));
            }
            Step::Hold if ready => {
                self.cue(Cue::AttackEnd);
                // `yield return null` al final de la vuelta
                (m.step, m.end, m.left) = (Step::Wait, true, wait_frames(SHOOT_DELAY) + 1);
            }
            _ => {}
        }
        self.mango = m;
    }

    /// Apunta desde el centro del jefe al `transform` del jugador (sus pies), pero la bala nace en `root`.
    pub(super) fn fire(&mut self, px: f32, py: f32) {
        self.cue(Cue::Fire);
        let (ux, uy) = super::super::super::proj::unit_to(AT.0, AT.1, px, py);
        self.shots.add(Proj {
            kind: 1,
            x: ROOT.0,
            y: ROOT.1,
            vx: ux * SHOOT_SPEED,
            vy: uy * SHOOT_SPEED,
            r: SHOT_R,
            ttl: 10.0,
            ..Proj::default()
        });
    }

    /// `spawn_balls_cr`: una bola por lado, siempre en el mismo orden de tipos.
    pub(super) fn spawn(&mut self) {
        if self.mango.step == Step::Asleep || self.mango.spawn_left == 0 {
            return;
        }
        self.mango.spawn_left -= 1;
        if self.mango.spawn_left > 0 {
            return;
        }
        let p = self.props();
        self.mango.spawn_left = wait_frames(p.spawn_delay);
        let kind = self.order[self.turn as usize];
        self.balls.add(Ball::new(&p.balls[kind as usize], kind, self.from_left));
        self.turn = (self.turn + 1) % props::N_KINDS as u8;
        self.from_left = !self.from_left;
    }
}
