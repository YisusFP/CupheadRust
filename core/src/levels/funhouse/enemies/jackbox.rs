//! FunhousePlatformingLevelJackinBox y su proyectil: el ojo elige direccion, asoma la cabeza y dispara. No muere.

use super::*;
use crate::levels::funhouse::game::{game, player_center};
use crate::math::{atan2f, cosf, sinf};

pub const POS: [(f32, f32); 2] = [(14421.0, 183.0), (21214.0, 339.0)];
/// jackinDirectionString "U,D,U,D,L,R": 0 arriba, 1 izquierda, 2 abajo, 3 derecha.
const DIRS: [u8; 6] = [0, 2, 0, 2, 1, 3];
/// Cabeza por direccion: centro y medio tamano del BoxCollider2D de JackPopOut (189.96x35, offset (21.2, 2.1)).
const HEAD: [(f32, f32, f32, f32); 4] =
    [(7.0, 143.8, 17.5, 95.0), (-139.8, -1.9, 95.0, 17.5), (2.8, -142.4, 17.5, 95.0), (150.9, -6.1, 95.0, 17.5)];
/// jackRoot por direccion respecto a la caja: es hijo de JackPopOut (-32, 3) y gira con el.
const ROOT: [(f32, f32); 4] = [(7.9, 197.0), (-193.0, -1.0), (1.9, -195.6), (211.1, -7.0)];
/// Eye_Spin: solo elige direccion al cerrar una vuelta (Steam: los 5 ojos medidos arrancan en la misma fase).
const SPIN: f32 = 0.6667;
/// Eye_Up, Eye_Left, Eye_Down y Eye_Right.
const EYE_LEN: [f32; 4] = [1.2917, 1.2917, 1.2917, 1.4167];
/// Inicio de Eye_* hasta OnHead: 0.3 s y dos cuadros (Steam: 20 cuadros).
const EYE: f32 = 0.36;
/// Jack_Head: ShootProjectile, SlideSprite (y collider apagado, 100 cuadros en Steam) y fin.
const SHOOT_AT: f32 = 1.5416;
const HEAD_OUT: f32 = 1.6667;
const HEAD_TIME: f32 = 1.7083;
/// slide_in: el sombrero vuelve desde 100 px adentro en 1 s con easeInOutBounce.
const SLIDE_TIME: f32 = 1.0;
const SLIDE_FROM: f32 = 100.0;
pub const HP: f32 = 4.0;
/// Projectile_*_Start por direccion (arriba, izquierda, abajo, derecha).
pub const SHOT_START: [f32; 4] = [0.625, 0.4583, 0.2917, 0.125];
/// Projectile: jackinShootDelay (0.3) cabe en una vuelta, y Move solo sale al cerrarla.
pub const SHOT_IDLE: f32 = 0.6667;
/// Projectile_Move_Start y los 0.1 s en que gira hacia el jugador.
pub const SHOT_AIM: f32 = 0.5417;
pub const SHOT_TURN: f32 = 0.1;
const SHOT_SPEED: f32 = 650.0;
pub const SHOT_R: f32 = 30.0;

pub const ST_WAIT: u8 = 0;
/// OnDirection puesto: falta que el ojo cierre su vuelta.
pub const ST_PICK: u8 = 1;
pub const ST_EYE: u8 = 2;
pub const ST_HEAD: u8 = 3;

#[derive(Clone, Copy)]
pub struct JackBox {
    pub started: bool,
    pub st: u8,
    pub t: f32,
    pub dir_i: u8,
    pub hp: f32,
    pub hit: bool,
    pub shot: bool,
    /// Capa Eye: 0 Eye_Spin, 1 + direccion en Eye_*.
    pub eye: u8,
    pub eye_t: f32,
    /// Sombrero que vuelve a su sitio y desde cuando.
    pub slide: u8,
    pub slide_t: f32,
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
    /// Hacia donde sale, en grados.
    pub angle: f32,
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

    /// Cuanto queda metido el sombrero `dir` hacia el centro de la caja; None = escondido tras la cabeza.
    pub fn hat_inset(&self, dir: u8) -> Option<f32> {
        if self.st == ST_HEAD && self.dir() == dir && self.t < HEAD_OUT {
            return None;
        }
        let back = self.slide == dir && self.slide_t < SLIDE_TIME;
        Some(if back { SLIDE_FROM * (1.0 - ease_in_out_bounce(self.slide_t / SLIDE_TIME)) } else { 0.0 })
    }
}

fn ease_out_bounce(t: f32) -> f32 {
    let u = |c: f32| (t - c) * (t - c) * 7.5625;
    if t < 1.0 / 2.75 {
        u(0.0)
    } else if t < 2.0 / 2.75 {
        u(1.5 / 2.75) + 0.75
    } else if t < 2.5 / 2.75 {
        u(2.25 / 2.75) + 0.9375
    } else {
        u(2.625 / 2.75) + 0.984375
    }
}

fn ease_in_out_bounce(t: f32) -> f32 {
    if t < 0.5 { 0.5 - 0.5 * ease_out_bounce(1.0 - 2.0 * t) } else { 0.5 + 0.5 * ease_out_bounce(2.0 * t - 1.0) }
}

/// Caja de la cabeza mientras esta fuera.
pub fn head(b: &JackBox, k: usize) -> Option<(f32, f32, f32, f32)> {
    let h = HEAD[b.dir() as usize];
    (b.st == ST_HEAD && b.t < HEAD_OUT).then_some((POS[k].0 + h.0, POS[k].1 + h.1, h.2, h.3))
}

pub fn init(rng: &mut u32) -> Boxes {
    let mut mk = || JackBox {
        started: false,
        st: ST_WAIT,
        t: 0.0,
        dir_i: (next(rng) % 6) as u8,
        hp: HP,
        hit: false,
        shot: false,
        eye: 0,
        eye_t: 0.0,
        slide: 0,
        slide_t: SLIDE_TIME,
    };
    let list = [mk(), mk()];
    Boxes { list, shots: [Shot { on: false, dir: 0, x: 0.0, y: 0.0, vx: 0.0, vy: 0.0, t: 0.0, angle: 0.0 }; 3] }
}

/// Capa Eye del Animator.
fn step_eye(b: &mut JackBox, dt: f32) {
    b.eye_t += dt;
    let len = if b.eye == 0 { SPIN } else { EYE_LEN[b.eye as usize - 1] };
    if b.eye_t < len {
        return;
    }
    b.eye_t -= len;
    if b.eye != 0 {
        b.eye = 0;
    } else if b.st == ST_PICK {
        b.eye = 1 + b.dir();
        (b.st, b.t) = (ST_EYE, b.eye_t);
    }
}

fn step_box(b: &mut JackBox, k: usize, v: View, rng: &mut u32, shots: &mut [Shot; 3], dt: f32) -> u32 {
    let mut sfx = 0;
    let x = POS[k].0;
    match b.st {
        ST_WAIT => {
            if b.t > 0.0 {
                b.t -= dt;
            } else if x <= v.xmax + 50.0 && x >= v.xmin - 50.0 {
                (b.st, b.hit, b.shot) = (ST_PICK, false, false);
            }
        }
        ST_EYE => {
            b.t += dt;
            if b.t >= EYE {
                (b.st, b.t) = (ST_HEAD, 0.0);
                sfx |= SFX_JACKBOX_HEAD;
            }
        }
        ST_HEAD => {
            let was = b.t;
            b.t += dt;
            if !b.shot && b.t >= SHOOT_AT {
                b.shot = true;
                if !b.hit
                    && let Some(s) = shots.iter_mut().find(|s| !s.on)
                {
                    let (x, y) = (POS[k].0 + ROOT[b.dir() as usize].0, POS[k].1 + ROOT[b.dir() as usize].1);
                    *s = Shot { on: true, dir: b.dir(), x, y, vx: 0.0, vy: 0.0, t: 0.0, angle: 0.0 };
                    sfx |= SFX_JACKBOX_SHOOT;
                }
            }
            if was < HEAD_OUT && b.t >= HEAD_OUT {
                (b.slide, b.slide_t) = (b.dir(), 0.0);
            }
            if b.t >= HEAD_TIME {
                b.st = ST_WAIT;
                b.t = if b.hit { range(rng, 5.0, 6.0) } else { range(rng, 3.0, 4.0) };
                b.dir_i = (b.dir_i + 1) % 6;
            }
        }
        _ => {}
    }
    sfx
}

pub fn update(state: &mut GameState, dt: f32) {
    let v = view_of(state);
    let c = player_center(state);
    let en = &mut game(state).en;
    let Boxes { list, shots } = &mut en.boxes;
    for (k, b) in list.iter_mut().enumerate() {
        b.slide_t = (b.slide_t + dt).min(SLIDE_TIME);
        step_eye(b, dt);
        b.started |= POS[k].0 <= v.xmax + 50.0;
        if b.started {
            en.sfx |= step_box(b, k, v, &mut en.rng, shots, dt);
        }
    }
    for s in shots.iter_mut().filter(|s| s.on) {
        let before = s.t;
        s.t += dt;
        let aim = SHOT_START[s.dir as usize] + SHOT_IDLE + SHOT_AIM;
        let go = aim + SHOT_TURN;
        if before < aim && s.t >= aim {
            s.angle = atan2f(c.1 - s.y, c.0 - s.x).to_degrees();
        }
        if before < go && s.t >= go {
            let a = s.angle.to_radians();
            (s.vx, s.vy) = (cosf(a) * SHOT_SPEED, sinf(a) * SHOT_SPEED);
        }
        s.x += s.vx * dt;
        s.y += s.vy * dt;
        if s.t > go && !v.contains(s.x, s.y, 150.0, 150.0) {
            s.on = false;
        }
    }
}
