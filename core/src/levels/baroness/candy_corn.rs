//! `BaronessLevelCandyCorn`: va de pared a pared, cambia de altura y va soltando maices que suben.
use super::boxes::{BoxList, rect};
use super::*;

/// `Turn_A` → `Turn_Between` → `Turn_B` → `Turn_End`, en bucle; suelta maices durante `Turn_A` y `Turn_B`.
const TURN_A: f32 = 1.333;
const TURN_B_AT: f32 = TURN_A + 0.292;
const TURN_B_END: f32 = TURN_B_AT + 0.167;
const CYCLE: f32 = TURN_B_END + 0.292;
const CENTER_X: f32 = -150.0;
/// `-640 + 50` y `Level.Right - 50`.
const WALL_L: f32 = -590.0;
const WALL_R: f32 = RIGHT - 50.0;
/// `360 - 125`.
const TOP_Y: f32 = 235.0;
pub const MINI_HP: f32 = 10.0;
/// El maiz chico desaparece al llegar arriba.
const MINI_TOP: f32 = 722.0;
pub const N_CORN: usize = 6;

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Candy {
    pub x: f32,
    pub y: f32,
    pub t: f32,
    bottom: f32,
    top: bool,
    climbing: bool,
    right: bool,
    switched: bool,
    /// Por donde va `changeLevelString` (-1 = todavia no eligio donde empezar).
    pub(super) index: i8,
    next_mini: f32,
}

impl Candy {
    pub fn new() -> Self {
        let y = EMERGE.1 + 40.0;
        Candy {
            x: EMERGE.0,
            y,
            t: 0.0,
            bottom: y,
            top: false,
            climbing: false,
            right: false,
            switched: false,
            index: -1,
            next_mini: 0.0,
        }
    }

    /// `held`: un golpe de super lo tiene parado, dibujo incluido.
    pub fn step(&mut self, p: &props::CandyCorn, minis: &mut Pool<Minion, N_CORN>, held: bool, rng: &mut u32, dt: f32) {
        self.next_mini -= dt;
        let born = (self.t == 0.0).then_some((self.x, self.y));
        if !held {
            self.t += dt;
            self.fly(p, rng, dt);
        }
        let phase = self.t - CYCLE * floorf(self.t / CYCLE);
        let turning = phase < TURN_A || (TURN_B_AT..TURN_B_END).contains(&phase);
        if p.minis && turning && self.next_mini <= 0.0 {
            // `flipX = Rand.Bool()`, sin gastar azar de la pelea, y la capa del grande en ese momento: `Default` al nacer,
            // `Background` los primeros 3 s y luego `Enemies`
            let layer = if born.is_some() { 1 } else { 2 * (self.t < 3.0) as u8 };
            let tag = ((self.x.to_bits() >> 4) as u8 & 1) | (layer << 1);
            // el primero sale en cuanto nace el grande, antes de que se mueva (213136 f2880)
            let (x, y) = born.unwrap_or((self.x, self.y));
            minis.add(Minion { alive: true, tag, x, y, hp: MINI_HP, ..Minion::default() });
            self.next_mini = rand_range(rng, p.mini_delay.0, p.mini_delay.1);
        }
    }

    fn fly(&mut self, p: &props::CandyCorn, rng: &mut u32, dt: f32) {
        let step = p.speed * dt;
        if self.climbing {
            self.step_y(step);
        } else {
            let inside = if self.right { self.x < WALL_R } else { self.x > WALL_L };
            if inside {
                // `MoveAlongX` mide la distancia al centro antes de moverse
                let near = (self.x - CENTER_X).abs() < 10.0;
                self.x += if self.right { step } else { -step };
                if near && !self.switched {
                    self.choose(p, rng);
                }
            } else {
                self.climbing = true;
                self.switched = false;
                self.right = !self.right;
            }
        }
    }

    fn step_y(&mut self, step: f32) {
        if !self.top {
            if self.y < TOP_Y {
                self.y += step;
                return;
            }
            self.top = true;
        // Steam baja los mismos pasos que subio (212724 f310 -> f357); sin holgura, el redondeo daba uno de mas
        } else if self.y > self.bottom + 0.01 {
            self.y -= step;
            return;
        } else {
            self.top = false;
        }
        self.climbing = false;
    }

    /// `switch_cr`: una lista al azar cada vez, pero el indice sigue en orden.
    fn choose(&mut self, p: &props::CandyCorn, rng: &mut u32) {
        let line = p.change[rand_int(rng, 0, p.change.len() as i32) as usize];
        let n = line.split(',').count() as i32;
        if self.index < 0 {
            self.index = rand_int(rng, 0, n) as i8;
        }
        self.climbing = line.split(',').nth(self.index as usize % n as usize) == Some("Y");
        self.switched = true;
        self.index = ((self.index as i32 + 1) % n) as i8;
    }

    pub fn boxes(&self, out: &mut BoxList) {
        out.push(rect(self.x - 2.62, self.y - 26.0, 144.4, 221.9, HitRole::Both));
    }
}

pub fn mini_box(m: &Minion) -> super::super::hitbox::PlacedBox {
    rect(m.x, m.y - 6.2, 60.47, 59.6, HitRole::Both)
}

pub fn step_minis(minis: &mut Pool<Minion, N_CORN>, speed: f32, dt: f32) {
    for m in minis.active_mut().iter_mut().filter(|m| m.alive) {
        m.tick(dt);
        m.y += speed * dt;
        m.alive = m.y < MINI_TOP;
    }
    minis.trim();
}
