//! `DicePalaceBoozeLevelOlive`: vuela de punto en punto, se para, y cada tantos vuelos escupe un pimiento.
use super::props::{BULLET_SPEED, OLIVE_HESITATE, OLIVE_HP, OLIVE_MOVES, OLIVE_STOP, PINKS};
use super::*;
use crate::math::sqrtf;

pub const MAX_OLIVES: usize = 3;
pub const RADIUS: f32 = 37.68;
pub const PIMENTO_R: f32 = 24.41;
/// `SpawnPoint` del martini.
const SPAWN: (f32, f32) = (217.93, 284.0);

pub const APPEAR: u8 = 0;
pub const FLY: u8 = 1;
pub const SPIT: u8 = 2;
pub const DEATH: u8 = 3;
/// Cuadros (24 por segundo) de cada clip.
const FRAMES: [f32; 4] = [3.0, 23.0, 28.0, 26.0];
/// Eventos `Shoot` y `Deactivate`.
const SHOOT_AT: f32 = 19.0 / 24.0;
const GONE_AT: f32 = 25.0 / 24.0;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug, Default)]
pub enum Step {
    #[default]
    Decide,
    Move,
    Stop,
    Spit,
    Hesitate,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Olive {
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    /// Segundos en el clip.
    pub t: f32,
    goal: (f32, f32),
    left: u16,
    pub step: Step,
    pub clip: u8,
    /// `gameObject.activeSelf`.
    pub active: bool,
    pub dead: bool,
    /// Trigger `OnAttack`: espera a que acabe de aparecer.
    spit: bool,
    /// Listas de puntos (`olivePosition*`) y su turno.
    lists: (u8, u8),
    turn: (u8, u8),
    moves: u8,
    max_moves: u8,
    shots: u8,
    max_shots: u8,
}

impl Olive {
    /// `InitOlive`: se crea apagada, pero su corrutina ya gasto el primer vuelo.
    pub fn new(p: &Props, rng: &mut u32, lists: (u8, u8)) -> Olive {
        let (xs, ys) = (p.olive_x[lists.0 as usize].len(), p.olive_y[lists.1 as usize].len());
        let max_moves = OLIVE_MOVES[rand_int(rng, 0, OLIVE_MOVES.len() as i32) as usize];
        let turn = (rand_int(rng, 0, xs as i32) as u8, rand_int(rng, 0, ys as i32) as u8);
        let mut o = Olive { lists, turn, max_moves, moves: 1, ..Olive::default() };
        o.next_goal(p);
        o
    }

    fn next_goal(&mut self, p: &Props) {
        let (xs, ys) = (p.olive_x[self.lists.0 as usize], p.olive_y[self.lists.1 as usize]);
        self.turn = ((self.turn.0 + 1) % xs.len() as u8, (self.turn.1 + 1) % ys.len() as u8);
        self.goal = (-640.0 + 50.0 + xs[self.turn.0 as usize], -313.0 + ys[self.turn.1 as usize]);
    }

    /// Turnos ya gastados y vuelos hechos, para repetir una aceituna de Steam.
    #[cfg(test)]
    pub fn replay(&mut self, turn: (u8, u8), moves: u8, max_moves: u8) {
        (self.turn, self.moves, self.max_moves) = (turn, moves, max_moves);
    }

    pub fn alive(&self) -> bool {
        self.active && !self.dead
    }

    /// Centro del collider (sube 5 px al aparecer y baja 6 en vuelo).
    pub fn center(&self) -> (f32, f32) {
        (self.x - 3.1, self.y + if self.clip == APPEAR { 5.11 } else { -6.09 })
    }

    /// `move_cr`: hasta quedar a 5 px o menos.
    fn fly(&mut self, speed: f32, dt: f32) -> bool {
        let (dx, dy) = (self.goal.0 - self.x, self.goal.1 - self.y);
        let far = sqrtf(dx * dx + dy * dy);
        if far <= 5.0 {
            return false;
        }
        self.x += dx / far * speed * dt;
        self.y += dy / far * speed * dt;
        true
    }

    /// `attack_cr` y `move_cr`.
    fn think(&mut self, p: &Props, dt: f32) {
        self.left = self.left.saturating_sub(1);
        match self.step {
            Step::Stop | Step::Hesitate if self.left == 0 => self.step = Step::Decide,
            Step::Spit if self.clip == FLY && !self.spit => {
                (self.step, self.left) = (Step::Hesitate, wait_frames(OLIVE_HESITATE));
            }
            _ => {}
        }
        if self.step == Step::Decide {
            if self.moves < self.max_moves {
                self.next_goal(p);
                self.moves += 1;
                self.step = Step::Move;
            } else {
                (self.step, self.spit) = (Step::Spit, true);
            }
        }
        if self.step == Step::Move && !self.fly(p.olive_speed, dt) {
            (self.step, self.left) = (Step::Stop, wait_frames(OLIVE_STOP));
        }
    }

    /// Un paso del Animator; `true` en el evento `Shoot`.
    fn animate(&mut self, dt: f32) -> bool {
        if self.clip == FLY && core::mem::take(&mut self.spit) {
            (self.clip, self.t) = (SPIT, 0.0);
            return false;
        }
        let before = self.t;
        let end = lap(&mut self.t, dt, FRAMES[self.clip as usize] / 24.0);
        match self.clip {
            APPEAR | SPIT if end.is_some() => (self.clip, self.t) = (FLY, end.unwrap_or(0.0)),
            SPIT => return before < SHOOT_AT && self.t >= SHOOT_AT,
            DEATH if self.t >= GONE_AT => self.active = false,
            _ => {}
        }
        false
    }

    pub fn die(&mut self) {
        (self.dead, self.clip, self.t) = (true, DEATH, 0.0);
    }
}

impl BoozeState {
    /// `ShootOlive`.
    pub(super) fn launch_olive(&mut self) {
        let n = self.props().olive_x.len() as u8;
        let i = self.drinks[MARTINI].index;
        self.drinks[MARTINI].index = (i + 1) % n;
        let max_shots = PINKS[self.pink as usize];
        self.pink = (self.pink + 1) % PINKS.len() as u8;
        let o = &mut self.olives[i as usize];
        *o = Olive {
            x: SPAWN.0,
            y: SPAWN.1,
            hp: OLIVE_HP,
            t: 0.0,
            left: 0,
            step: Step::Decide,
            clip: APPEAR,
            active: true,
            dead: false,
            spit: false,
            max_shots,
            ..*o
        };
    }

    pub(super) fn step_olives(&mut self, player: (f32, f32), dt: f32) {
        let p = self.props();
        for i in 0..p.olive_x.len() {
            let mut o = self.olives[i];
            if !o.active {
                continue;
            }
            if !o.dead {
                let spitting = o.step == Step::Spit;
                o.think(p, dt);
                if o.step == Step::Spit && !spitting {
                    self.cue(Cue::OliveAttack);
                }
            }
            if o.animate(dt) {
                o.moves = 0;
                o.shots += 1;
                let pink = o.shots > o.max_shots;
                if pink {
                    o.shots = 0;
                }
                let (ux, uy) = super::super::super::proj::unit_to(o.x, o.y, player.0, player.1);
                self.shots.add(Proj {
                    kind: if pink { PIMENTO_PINK } else { PIMENTO },
                    x: o.x,
                    y: o.y,
                    vx: ux * BULLET_SPEED,
                    vy: uy * BULLET_SPEED,
                    r: PIMENTO_R,
                    ttl: 10.0,
                    ..Proj::default()
                });
            }
            self.olives[i] = o;
        }
    }
}
