//! El barril (`PirateLevelBarrel`): se mece arriba y cae cuando el jugador pasa por debajo.
//!
//! `move_cr` avanza un paso cada dos cuadros (la corrutina anidada `waitForMove_cr` gasta uno), por eso cruza en
//! el doble de `moveTime`: Steam 223312 f112 x = -52, f119 x = -66.97.
use super::*;

const MIN_X: f32 = -570.0;
const MAX_X: f32 = 235.0;
const UP_Y: f32 = 250.0;
const DOWN_Y: f32 = -225.0;
const RANGE: f32 = 60.0;
pub(super) const HALF: (f32, f32) = (60.0, 25.0);

pub const BARREL_MOVE: u8 = 0;
pub const BARREL_FALL: u8 = 1;
pub const BARREL_HOLD: u8 = 2;
pub const BARREL_UP: u8 = 3;
pub const BARREL_SAFE: u8 = 4;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub(super) struct BarrelState {
    pub x: f32,
    pub y: f32,
    pub stage: u8,
    /// El collider se enciende con la primera caida.
    pub armed: bool,
    right: bool,
    tick: bool,
    /// Reloj de `move_cr` y de la caida.
    move_t: f32,
    pub t: u16,
}

impl BarrelState {
    pub fn new(move_time: f32) -> Self {
        let mut b = BarrelState { x: 153.0, y: UP_Y, ..BarrelState::default() };
        b.restart(move_time);
        b
    }

    /// `move_cr` desde donde este (tambien al cambiar de estado de vida).
    pub fn restart(&mut self, move_time: f32) {
        let p = (self.x - MIN_X) / (MAX_X - MIN_X);
        self.move_t = move_time * if self.right { p } else { 1.0 - p };
        self.tick = false;
    }

    fn to(&mut self, stage: u8) {
        (self.stage, self.t) = (stage, 0);
    }

    /// Acaba de estrellarse contra la cubierta (polvo y astillas).
    pub fn smashed(&self) -> bool {
        self.stage == BARREL_HOLD && self.t == 0
    }

    pub fn step(&mut self, props: &super::defs::Barrel, player_x: f32, dt: f32) {
        if self.stage == BARREL_MOVE && player_x > self.x - RANGE && player_x < self.x + RANGE {
            self.to(BARREL_FALL);
            self.armed = true;
        }
        self.t = self.t.saturating_add(1);
        match self.stage {
            BARREL_FALL => {
                let n = frames(props.fall_time);
                let v = ((self.t - 1) as f32 / n as f32).min(1.0);
                self.y = UP_Y + (DOWN_Y - UP_Y) * v * v * v * v;
                if self.t > n {
                    self.to(BARREL_HOLD);
                }
            }
            BARREL_HOLD if self.t >= frames(props.hold) => self.to(BARREL_UP),
            BARREL_UP => {
                let n = frames(props.rise_time);
                self.y = DOWN_Y + (UP_Y - DOWN_Y) * (self.t as f32 / n as f32).min(1.0);
                if self.t >= n {
                    self.to(BARREL_SAFE);
                }
            }
            BARREL_SAFE if self.t >= frames(props.safe_time) => self.to(BARREL_MOVE),
            _ => {}
        }
        if matches!(self.stage, BARREL_MOVE | BARREL_SAFE) {
            if !self.tick {
                let v = self.move_t / props.move_time;
                let (from, to) = if self.right { (MIN_X, MAX_X) } else { (MAX_X, MIN_X) };
                self.x = from + (to - from) * v.min(1.0);
                self.move_t += dt;
            } else if self.move_t >= props.move_time {
                (self.move_t, self.right) = (0.0, !self.right);
            }
            self.tick = !self.tick;
        }
    }
}
