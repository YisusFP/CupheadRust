//! `MouseLevelCat`: la entrada, el reloj de la cabeza y los patrones. El zarpazo y lo que cae van en `claw.rs`.
//!
//! La capa de la cabeza del animator alterna `Idle_Right` 27.5, `Idle_Right_Back` 20, `Idle_Left` 27.5 e
//! `Idle_Left_Back` 20 cuadros, y cada patron solo puede empezar al final del suyo. Los parpadeos no se copian.
use super::claw::{self, Debris, Paw};
use super::*;

/// `intro_cr`: 1.5 s antes de aparecer; `Intro_Start` + `Intro` duran 210 cuadros (3087 -> 3177).
pub const APPEAR: u16 = 90;
const INTRO_END: u16 = APPEAR + 210;
/// `EndWallBreak` (cuadro 115 de `Intro`): se va la repisa (3315).
pub const WALL_GONE: u16 = APPEAR + 137;
/// `EatMouse` (cuadro 12.5 de `Intro`): la lata rota desaparece.
pub const EATEN: u16 = APPEAR + 35;
const CYCLE: u16 = 95;
const LEFT_CLAW_AT: u16 = 28;
const RIGHT_CLAW_AT: u16 = 75;
const JAIL_AT: [u16; 2] = [48, 0];
const LEFT_BACK_START: u16 = 48;
/// `SpawnGhostMice` (cuadro 22.5 de `Jail_Start`), fin de `Jail_Start` y lo que tarda `Jail_End` (3857 -> 4101).
const SPAWN_GHOSTS: u16 = 22;
const JAIL_LOOP_FROM: u16 = 30;
const JAIL_LOOP: u16 = 25;
const JAIL_END: u16 = 42;
const JAIL_SECS: f32 = 2.0;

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
        self.t = 0;
    }

    /// Centro del collider de la cabeza, que se asoma durante el zarpazo.
    pub fn head(&self, p: &Props) -> Option<(f32, f32)> {
        if !self.on || self.t < APPEAR {
            return None;
        }
        let k = match self.action {
            CatAction::Claw { left } => Some((left, claw::head_lean(p, self.a))),
            _ => None,
        };
        let Some((left, k)) = k else { return Some((0.0, 200.0)) };
        let (dx, dy) = if left { (-48.1, -46.3) } else { (79.7, -49.7) };
        Some((dx * k, 200.0 + dy * k))
    }

    fn cue_reached(&self, pattern: CatPattern) -> bool {
        match pattern {
            CatPattern::LeftClaw => self.head == LEFT_CLAW_AT,
            CatPattern::RightClaw => self.head == RIGHT_CLAW_AT,
            CatPattern::GhostMouse => JAIL_AT.contains(&self.head),
        }
    }

    pub fn step(&mut self, p: &Props, ghosts: &mut Ghosts, debris: &mut Pool<Debris, N_DEBRIS>, rng: &mut u32) {
        self.t = self.t.saturating_add(1);
        self.paw.step(debris, self.fall_list, p.debris_gravity);
        if self.t <= INTRO_END || p.cat.is_empty() {
            return;
        }
        match self.action {
            CatAction::Free | CatAction::Cued(_) => self.head = (self.head + 1) % CYCLE,
            _ => {}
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
                    self.done(if left { 0 } else { LEFT_BACK_START }, frames(1.0));
                }
            }
            CatAction::Jail => {
                self.a += 1;
                if self.a == SPAWN_GHOSTS {
                    ghosts.spawn(p, rng);
                }
                let loops = frames(JAIL_SECS).div_ceil(JAIL_LOOP) * JAIL_LOOP;
                if self.a >= JAIL_LOOP_FROM + loops + JAIL_END {
                    self.done(0, frames(1.0));
                }
            }
        }
    }

    fn done(&mut self, head: u16, hesitate: u16) {
        (self.action, self.head, self.hesitate) = (CatAction::Free, head, hesitate);
    }
}
