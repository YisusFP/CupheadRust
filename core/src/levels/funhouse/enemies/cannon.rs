//! FunhousePlatformingLevelStarCannon (PlatformingLevelPathMovementEnemy, killable = false) y sus estrellas. El
//! Animator tiene dos capas: la cara (estrella A o B) y los barriles, que giran 45 grados tras cada disparo.

use super::*;
use crate::levels::funhouse::game::game;
use crate::math::{cosf, sinf};

pub const POS: [(f32, f32); 5] =
    [(6784.0, 148.0), (8592.8, 305.97), (10425.8, 195.0), (11666.8, -27.03), (13036.8, 144.97)];
pub const RADIUS: f32 = 79.27;
pub const SHOT_R: f32 = 30.0;
const SHOT_SPEED: f32 = 605.0;
const SHOT_LIFE: f32 = 1.0;
/// cannonShotDelay, mas el cuadro que tarda la corrutina (Steam: 52 cuadros desde que entra en pantalla).
const DELAY: f32 = 0.85 + 1.0 / 60.0;
/// isShooting hasta el evento ShootDiag / ShootStraight (0.1667 s del clip, un cuadro despues).
const FIRE: f32 = 0.1667 + 0.0333;
/// 0.7 s de la corrutina. Steam da una vuelta de ~112.6 cuadros sin contar pausas (15 disparos de las 4 trazas).
const HOLD: f32 = 0.775;
/// Path (0, 15) -> (0, -15) a 10 px/s, pingpong lineal, empezando en el centro hacia abajo (Steam 220056 f2184).
const HALF_PERIOD: f32 = 3.0;
/// Raices rectas (arriba, abajo, izquierda, derecha) y diagonales, respecto al canon, con su angulo en grados.
const STRAIGHT: [(f32, f32, f32); 4] =
    [(-2.7, 96.9, 90.0), (-2.7, -106.8, 270.0), (-102.7, -8.3, 180.0), (98.7, -8.3, 0.0)];
const DIAG: [(f32, f32, f32); 4] =
    [(-65.0, 62.0, 135.0), (59.7, 61.1, 45.0), (-68.5, -70.7, 225.0), (65.3, -71.2, 315.0)];
pub const N_SHOTS: usize = 32;

/// Star_*_Idle (sale a un tercio de la vuelta), Shoot_Anti_* y Star_Shoot_*.
const IDLE_LEN: f32 = 0.375;
const IDLE_EXIT: f32 = IDLE_LEN / 3.0;
const ANTI_LEN: f32 = 0.0833;
const SHOOT_LEN: f32 = 0.0417;
pub const FACE_IDLE: u8 = 0;
pub const FACE_ANTI: u8 = 1;
pub const FACE_SHOOT: u8 = 2;

pub const ST_WAIT: u8 = 0;
pub const ST_FIRE: u8 = 1;
pub const ST_HOLD: u8 = 2;

#[derive(Clone, Copy)]
pub struct Cannon {
    pub started: bool,
    pub st: u8,
    /// Disparos hechos, modulo 4: los pares salen en diagonal (Rotation_1 -> Shoot_Diagonal -> Rotation_2...).
    pub turn: u8,
    /// Estrella A o B (IsA = Rand.Bool()).
    pub star_b: bool,
    pub face: u8,
    pub t: f32,
    pub face_t: f32,
    pub osc: f32,
}

#[derive(Clone, Copy)]
pub struct Star {
    pub on: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub t: f32,
}

#[derive(Clone, Copy)]
pub struct Cannons {
    pub list: [Cannon; 5],
    pub stars: [Star; N_SHOTS],
}

impl Cannon {
    fn shooting(&self) -> bool {
        self.st != ST_WAIT
    }

    pub fn diag(&self) -> bool {
        self.turn & 1 == 0
    }

    /// Tiempo dentro del giro (ST_WAIT) o del disparo de los barriles.
    pub fn barrel_t(&self) -> f32 {
        match self.st {
            ST_FIRE => (self.t - 0.0333).max(0.0),
            ST_HOLD => self.t + FIRE - 0.0333,
            _ => self.t,
        }
    }

    fn step_face(&mut self, dt: f32) {
        let was = self.face_t;
        self.face_t += dt;
        match self.face {
            FACE_IDLE => {
                let turns = |t: f32| ((t - IDLE_EXIT) / IDLE_LEN + 1.0) as u32;
                if self.shooting() && turns(self.face_t) != turns(was) {
                    (self.face, self.face_t) = (FACE_ANTI, 0.0);
                }
            }
            FACE_ANTI => {
                if self.face_t >= ANTI_LEN {
                    self.face_t -= ANTI_LEN;
                    if !self.shooting() {
                        (self.face, self.face_t) = (FACE_SHOOT, 0.0);
                    }
                }
            }
            _ => {
                if self.face_t >= SHOOT_LEN {
                    (self.face, self.face_t) = (FACE_IDLE, 0.0);
                }
            }
        }
    }
}

pub fn init(rng: &mut u32) -> Cannons {
    let mut list = [Cannon {
        started: false,
        st: ST_WAIT,
        turn: 0,
        star_b: false,
        face: FACE_IDLE,
        t: 0.0,
        face_t: 0.0,
        osc: 0.5,
    }; 5];
    for c in list.iter_mut() {
        c.star_b = coin(rng);
    }
    Cannons { list, stars: [Star { on: false, x: 0.0, y: 0.0, vx: 0.0, vy: 0.0, t: 0.0 }; N_SHOTS] }
}

pub fn pos(c: &Cannon, k: usize) -> (f32, f32) {
    // osc recorre [0, 2): 0..1 baja de +15 a -15, 1..2 vuelve
    let v = if c.osc < 1.0 { c.osc } else { 2.0 - c.osc };
    (POS[k].0, POS[k].1 + 15.0 - 30.0 * v)
}

fn shoot(stars: &mut [Star; N_SHOTS], (cx, cy): (f32, f32), diag: bool) {
    for &(ox, oy, a) in if diag { &DIAG } else { &STRAIGHT } {
        if let Some(s) = stars.iter_mut().find(|s| !s.on) {
            let r = a.to_radians();
            let (vx, vy) = (cosf(r) * SHOT_SPEED, sinf(r) * SHOT_SPEED);
            *s = Star { on: true, x: cx + ox, y: cy + oy, vx, vy, t: 0.0 };
        }
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    let v = view_of(state);
    let en = &mut game(state).en;
    let Cannons { list, stars } = &mut en.cannons;
    for (k, c) in list.iter_mut().enumerate() {
        let x = POS[k].0;
        c.step_face(dt);
        if !c.started {
            if x > v.xmax + 50.0 {
                continue;
            }
            c.started = true;
        }
        c.osc += dt / HALF_PERIOD;
        if c.osc >= 2.0 {
            c.osc -= 2.0;
        }
        if c.st == ST_WAIT && c.t == 0.0 && (x > v.xmax + 50.0 || x < v.xmin - 50.0) {
            continue;
        }
        c.t += dt;
        if c.st == ST_WAIT && c.t >= DELAY {
            (c.st, c.t) = (ST_FIRE, 0.0);
        } else if c.st == ST_FIRE && c.t >= FIRE {
            (c.st, c.t) = (ST_HOLD, 0.0);
            let at = pos(c, k);
            shoot(stars, at, c.diag());
            en.fx.cannon(at.0, at.1, c.diag());
            en.sfx |= SFX_CANNON_SHOOT;
        } else if c.st == ST_HOLD && c.t >= HOLD {
            (c.st, c.t) = (ST_WAIT, 0.0);
            c.turn = (c.turn + 1) & 3;
        }
    }
    for s in stars.iter_mut().filter(|s| s.on) {
        s.x += s.vx * dt;
        s.y += s.vy * dt;
        s.t += dt;
        if s.t >= SHOT_LIFE {
            s.on = false;
            en.fx.star_pop(s.x, s.y);
        }
    }
}
