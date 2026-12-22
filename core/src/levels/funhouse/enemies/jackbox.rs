//! FunhousePlatformingLevelJackinBox y su proyectil: el ojo elige direccion, asoma la cabeza y dispara. No muere.

use super::*;
use crate::levels::funhouse::game::{game, player_center};
use crate::math::sqrtf;

pub const POS: [(f32, f32); 2] = [(14421.0, 183.0), (21214.0, 339.0)];
/// jackinDirectionString "U,D,U,D,L,R": 0 arriba, 1 izquierda, 2 abajo, 3 derecha.
const DIRS: [u8; 6] = [0, 2, 0, 2, 1, 3];
/// Cabeza por direccion: centro y medio tamano del BoxCollider2D de JackPopOut (189.96x35, offset (21.2, 2.1)).
const HEAD: [(f32, f32, f32, f32); 4] =
    [(7.0, 143.8, 17.5, 95.0), (-139.8, -1.9, 95.0, 17.5), (2.8, -142.4, 17.5, 95.0), (150.9, -6.1, 95.0, 17.5)];
/// jackRoot respecto a la caja.
const ROOT: (f32, f32) = (-27.1, 168.0);
/// Eye_* mas los 0.3 s antes de OnHead.
const EYE: f32 = 0.35;
/// Jack_Head: ShootProjectile en 1.5416, SlideSprite en 1.6667, dura 1.7083; en Steam el collider sigue 111 cuadros.
const SHOOT_AT: f32 = 1.5416;
const HEAD_TIME: f32 = 1.85;
pub const HP: f32 = 4.0;
/// Projectile_*_Start por direccion (arriba, izquierda, abajo, derecha).
const SHOT_START: [f32; 4] = [0.625, 0.4583, 0.2917, 0.125];
const SHOT_DELAY: f32 = 0.3;
const SHOT_MOVE_START: f32 = 0.5417 + 0.1;
const SHOT_SPEED: f32 = 650.0;
pub const SHOT_R: f32 = 30.0;

#[derive(Clone, Copy)]
pub struct JackBox {
    pub started: bool,
    /// 0 espera, 1 ojo, 2 cabeza fuera.
    pub st: u8,
    pub t: f32,
    pub dir_i: u8,
    pub hp: f32,
    pub hit: bool,
    pub shot: bool,
}

#[derive(Clone, Copy)]
pub struct Shot {
    pub on: bool,
    pub dir: u8,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub t: f32,
}

#[derive(Clone, Copy)]
pub struct Boxes {
    pub list: [JackBox; 2],
    pub shots: [Shot; 3],
}

impl JackBox {
    pub fn dir(&self) -> u8 {
        DIRS[self.dir_i as usize % DIRS.len()]
    }
}

/// Caja de la cabeza mientras esta fuera.
pub fn head(b: &JackBox, k: usize) -> Option<(f32, f32, f32, f32)> {
    let h = HEAD[b.dir() as usize];
    (b.st == 2).then_some((POS[k].0 + h.0, POS[k].1 + h.1, h.2, h.3))
}

pub fn init(rng: &mut u32) -> Boxes {
    let mut mk =
        || JackBox { started: false, st: 0, t: 0.0, dir_i: (next(rng) % 6) as u8, hp: HP, hit: false, shot: false };
    let list = [mk(), mk()];
    Boxes { list, shots: [Shot { on: false, dir: 0, x: 0.0, y: 0.0, vx: 0.0, vy: 0.0, t: 0.0 }; 3] }
}

pub fn update(state: &mut GameState, dt: f32) {
    let v = view_of(state);
    let c = player_center(state);
    let en = &mut game(state).en;
    for (k, b) in en.boxes.list.iter_mut().enumerate() {
        let x = POS[k].0;
        if !b.started {
            if x > v.xmax + 50.0 {
                continue;
            }
            b.started = true;
        }
        match b.st {
            0 => {
                if b.t > 0.0 {
                    b.t -= dt;
                } else if x <= v.xmax + 50.0 && x >= v.xmin - 50.0 {
                    b.st = 1;
                    b.t = 0.0;
                    b.hit = false;
                    b.shot = false;
                }
            }
            1 => {
                b.t += dt;
                if b.t >= EYE {
                    b.st = 2;
                    b.t = 0.0;
                    en.sfx |= SFX_JACKBOX_HEAD;
                }
            }
            _ => {
                b.t += dt;
                if !b.shot && b.t >= SHOOT_AT {
                    b.shot = true;
                    if !b.hit
                        && let Some(s) = en.boxes.shots.iter_mut().find(|s| !s.on)
                    {
                        let (px, py) = (POS[k].0 + ROOT.0, POS[k].1 + ROOT.1);
                        *s = Shot { on: true, dir: b.dir(), x: px, y: py, vx: 0.0, vy: 0.0, t: 0.0 };
                        en.sfx |= SFX_JACKBOX_SHOOT;
                    }
                }
                if b.t >= HEAD_TIME {
                    b.st = 0;
                    b.t = if b.hit { range(&mut en.rng, 5.0, 6.0) } else { range(&mut en.rng, 3.0, 4.0) };
                    b.dir_i = (b.dir_i + 1) % 6;
                }
            }
        }
    }
    for s in en.boxes.shots.iter_mut().filter(|s| s.on) {
        let before = s.t;
        s.t += dt;
        let go = SHOT_START[s.dir as usize] + SHOT_DELAY + SHOT_MOVE_START;
        if before < go && s.t >= go {
            let (tx, ty) = (c.0 - s.x, c.1 - s.y);
            let d = sqrtf(tx * tx + ty * ty).max(1.0);
            (s.vx, s.vy) = (tx / d * SHOT_SPEED, ty / d * SHOT_SPEED);
        }
        s.x += s.vx * dt;
        s.y += s.vy * dt;
        if s.t > go && !v.contains(s.x, s.y, 150.0, 150.0) {
            s.on = false;
        }
    }
}
