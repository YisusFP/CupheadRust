//! `MouseLevelCat`: la entrada, el reloj de la cabeza y los patrones. El zarpazo y lo que cae van en `claw.rs`.
//!
//! La capa de la cabeza del Animator alterna `Idle_Right` 27.5, `Idle_Right_Back` 20, `Idle_Left` 27.5 e
//! `Idle_Left_Back` 20 cuadros. Cada patron solo puede empezar al final del suyo, y no mientras parpadea: entonces
//! espera a la vuelta siguiente.
use super::claw::{self, CLAW_CLIP, Debris, Paw};
use super::*;

/// `intro_cr`: 1.5 s antes de aparecer; `Intro_Start` (22.5) + `Intro` (187.5) duran 210 cuadros (3087 -> 3177).
pub const APPEAR: u16 = 90;
const INTRO_END: u16 = APPEAR + 210;
/// `EndWallBreak` (cuadro 115 de `Intro`): se va la repisa (3315).
pub const WALL_GONE: u16 = APPEAR + 137;
const CYCLE: u16 = 95;
/// Donde empieza cada tramo del ciclo.
const RIGHT_BACK: u16 = 28;
const LEFT: u16 = 48;
const LEFT_BACK: u16 = 75;
const JAIL_AT: [u16; 2] = [LEFT, 0];
/// `BlinkMaybe`: evento a los 17.5 cuadros de cada `Idle` y a los 12.5 de cada `Idle_Back`.
const BLINK_AT: [u16; 4] = [18, 40, 65, 88];
/// `SpawnGhostMice` (cuadro 22.5 de `Jail_Start`), fin de `Jail_Start`, vuelta de `Jail_Loop` y `Jail_End`.
const SPAWN_GHOSTS: u16 = 22;
const JAIL_LOOP_FROM: u16 = 30;
const JAIL_LOOP: u16 = 25;
const JAIL_END: u16 = 30;
/// `jailDuration`, igual en todas.
const JAIL_SECS: f32 = 2.0;
const JAIL_LOOPS: u16 = ((JAIL_SECS * 60.0) as u16).div_ceil(JAIL_LOOP) * JAIL_LOOP;
/// `HeadRoot/Head`: donde esta en reposo, `HeadMoveTransform`, su giro y el centro del collider.
const HEAD_REST: (f32, f32) = (14.0, 70.0);
const HEAD_OUT: (f32, f32) = (-50.0, 23.0);
const HEAD_TURN: f32 = -7.0;
const HEAD_BALL: (f32, f32) = (-14.0, 130.0);

#[repr(C, u8)]
#[derive(Clone, Copy, PartialEq)]
pub enum CatAction {
    /// Esperando el patron siguiente.
    Free,
    /// Patron elegido, esperando su momento en el ciclo de la cabeza.
    Cued(CatPattern),
    Claw {
        left: bool,
    },
    Jail,
}

/// Clip de la capa de la cabeza.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum HeadClip {
    /// La entrada (con `Cat::t`) o la muerte (con el reloj del K.O.) llevan su propio clip.
    Scripted,
    Idle,
    IdleBack,
    ClawStart,
    Claw,
    ClawEnd,
    JailStart,
    Jail,
    JailEnd,
}

/// La cabeza dentro de `HeadRoot`: posicion y giro (grados) antes de reflejar.
#[derive(Clone, Copy)]
pub struct HeadPose {
    pub clip: HeadClip,
    pub t: u16,
    /// `HeadRoot.scale.x`.
    pub flip: f32,
    pub x: f32,
    pub y: f32,
    pub angle: f32,
}

impl HeadPose {
    /// Centro del collider en el mundo.
    pub fn center(&self) -> (f32, f32) {
        let a = self.angle * (core::f32::consts::PI / 180.0);
        let (c, s) = (cosf(a), sinf(a));
        let (bx, by) = HEAD_BALL;
        ((self.x + bx * c - by * s) * self.flip, self.y + bx * s + by * c)
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Cat {
    /// Cuadros desde que empezo el gato.
    pub t: u16,
    pub on: bool,
    pub action: CatAction,
    /// Cuadros de la accion.
    pub a: u16,
    head: u16,
    hesitate: u16,
    index: u8,
    /// `BlinkMaybe`: vueltas desde el ultimo parpadeo, cuantas faltan y si esta parpadeando.
    blinks: u8,
    max_blinks: u8,
    pub blinking: bool,
    /// Lista de `fallingObjectStrings` en curso.
    pub fall_list: u8,
    pub paw: Paw,
}

impl Cat {
    pub fn new(p: &Props, rng: &mut u32) -> Self {
        Cat {
            t: 0,
            on: false,
            action: CatAction::Free,
            a: 0,
            head: 0,
            hesitate: 0,
            index: rand_int(rng, 0, p.cat.len().max(1) as i32) as u8,
            blinks: 0,
            max_blinks: 8,
            blinking: false,
            fall_list: rand_int(rng, 0, 2) as u8,
            paw: Paw::default(),
        }
    }

    pub fn start(&mut self) {
        (self.on, self.t) = (true, 0);
    }

    pub fn stop(&mut self) {
        self.action = CatAction::Free;
        self.paw = Paw::default();
        self.blinking = false;
    }

    /// Clip, postura y collider de la cabeza; se asoma y gira durante el zarpazo.
    pub fn head(&self, p: &Props) -> Option<HeadPose> {
        if !self.on || self.t < APPEAR {
            return None;
        }
        let rest = |clip, t, flip| HeadPose { clip, t, flip, x: HEAD_REST.0, y: HEAD_REST.1, angle: 0.0 };
        if self.t <= INTRO_END {
            return Some(rest(HeadClip::Scripted, self.t - APPEAR, 1.0));
        }
        Some(match self.action {
            CatAction::Free | CatAction::Cued(_) => match self.head {
                0..RIGHT_BACK => rest(HeadClip::Idle, self.head, -1.0),
                RIGHT_BACK..LEFT => rest(HeadClip::IdleBack, self.head - RIGHT_BACK, -1.0),
                LEFT..LEFT_BACK => rest(HeadClip::Idle, self.head - LEFT, 1.0),
                _ => rest(HeadClip::IdleBack, self.head - LEFT_BACK, 1.0),
            },
            CatAction::Claw { left } => {
                let end = claw::claw_frames(p) - CLAW_CLIP;
                let (clip, t) = match self.a {
                    0..CLAW_CLIP => (HeadClip::ClawStart, self.a),
                    a if a < end => (HeadClip::Claw, a - CLAW_CLIP),
                    a => (HeadClip::ClawEnd, a - end),
                };
                let k = claw::head_lean(p, self.a);
                // el giro se da en el mundo, asi que visto desde el lado reflejado va al reves
                let flip = if left { 1.0 } else { -1.0 };
                HeadPose {
                    x: HEAD_REST.0 + (HEAD_OUT.0 - HEAD_REST.0) * k,
                    y: HEAD_REST.1 + (HEAD_OUT.1 - HEAD_REST.1) * k,
                    angle: HEAD_TURN * k * flip,
                    ..rest(clip, t, flip)
                }
            }
            CatAction::Jail => {
                let end = JAIL_LOOP_FROM + JAIL_LOOPS;
                let (clip, t) = match self.a {
                    0..JAIL_LOOP_FROM => (HeadClip::JailStart, self.a),
                    a if a < end => (HeadClip::Jail, a - JAIL_LOOP_FROM),
                    a => (HeadClip::JailEnd, a - end),
                };
                rest(clip, t, 1.0)
            }
        })
    }

    fn cue_reached(&self, pattern: CatPattern) -> bool {
        !self.blinking
            && match pattern {
                CatPattern::LeftClaw => self.head == RIGHT_BACK,
                CatPattern::RightClaw => self.head == LEFT_BACK,
                CatPattern::GhostMouse => JAIL_AT.contains(&self.head),
            }
    }

    fn blink_maybe(&mut self, rng: &mut u32) {
        self.blinks += 1;
        self.blinking = self.blinks >= self.max_blinks;
        if self.blinking {
            (self.blinks, self.max_blinks) = (0, rand_int(rng, 8, 16) as u8);
        }
    }

    /// Un cuadro. Devuelve si la zarpa acaba de golpear el suelo.
    pub fn step(&mut self, p: &Props, ghosts: &mut Ghosts, debris: &mut Pool<Debris, N_DEBRIS>, rng: &mut u32) -> bool {
        self.t = self.t.saturating_add(1);
        let slam = self.paw.step(p, debris, self.fall_list, rng);
        if self.t <= INTRO_END || p.cat.is_empty() {
            return slam;
        }
        if let CatAction::Free | CatAction::Cued(_) = self.action {
            self.head = (self.head + 1) % CYCLE;
            if BLINK_AT.contains(&self.head) {
                self.blink_maybe(rng);
            }
        }
        match self.action {
            CatAction::Free if self.hesitate > 0 => self.hesitate -= 1,
            CatAction::Free => {
                let pattern = p.cat[self.index as usize % p.cat.len()];
                self.index = ((self.index as usize + 1) % p.cat.len()) as u8;
                if pattern != CatPattern::GhostMouse || ghosts.any_unspawned(p) {
                    self.action = CatAction::Cued(pattern);
                }
            }
            CatAction::Cued(pattern) if self.cue_reached(pattern) => {
                self.a = 0;
                self.action = match pattern {
                    CatPattern::GhostMouse => CatAction::Jail,
                    side => CatAction::Claw { left: side == CatPattern::LeftClaw },
                };
            }
            CatAction::Cued(_) => {}
            CatAction::Claw { left } => {
                self.a += 1;
                if self.a == frames(p.claw_delay) {
                    self.paw.attack(left);
                    self.fall_list = (self.fall_list + 1) % 2;
                }
                if self.a >= claw::claw_frames(p) {
                    self.done(if left { 0 } else { LEFT });
                }
            }
            CatAction::Jail => {
                self.a += 1;
                if self.a == SPAWN_GHOSTS {
                    ghosts.spawn(p, rng);
                }
                if self.a >= JAIL_LOOP_FROM + JAIL_LOOPS + JAIL_END {
                    self.done(0);
                }
            }
        }
        slam
    }

    /// Vuelve al ciclo en `head` y espera `hesitateAfterAttack` (1 s).
    fn done(&mut self, head: u16) {
        (self.action, self.head, self.hesitate) = (CatAction::Free, head, 60);
    }
}
