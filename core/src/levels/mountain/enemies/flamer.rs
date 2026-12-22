//! MountainPlatformingLevelFlamer: llama que gira alrededor de un pivote 200 px sobre su lugar. Start() y OnStart()
//! arrancan cada uno su check_dist_cr: con StartCondition.Instant quedan dos move_cr vivos y la llama avanza el doble
//! (1.3 rad/s dos veces por FixedUpdate); con LevelStart el segundo espera para siempre un "Flame_Appear" que ya paso.
use super::data::FLAMERS;
use super::types::*;
use super::util::{DT, rnd};
use crate::math::{cosf, sinf};

/// EnemyDatabase: flamer.
pub const HP: f32 = 9999.0;
const CIR_SPEED: f32 = 1.3;
const PIVOT_Y: f32 = 200.0;
/// anim_platforming_level_flame_appear / flame_face; CircleCollider2D.
const APPEAR: f32 = 0.25;
const FACE_LEN: f32 = 1.25;
pub const R: f32 = 32.44;

/// Pasos de cada check_dist_cr / move_cr.
const R_OFF: u8 = 0;
const R_CHECK: u8 = 1;
const R_APPEAR: u8 = 2;
const R_DELAY: u8 = 3;
const R_MOVE: u8 = 4;
/// Espera eterna (ver arriba).
const R_STUCK: u8 = 5;

#[derive(Clone, Copy, Default)]
pub struct Run {
    pub st: u8,
    pub accel: bool,
    pub wait: Delay,
}

#[derive(Clone, Copy, Default)]
pub struct Flamer {
    pub x: f32,
    pub y: f32,
    pub angle: f32,
    pub speed: f32,
    /// Tiempo del Animator: "Flame_Appear" y luego "Flame_Face" (< 0 = Flame_Appear_Loop).
    pub t: f32,
    pub runs: [Run; 2],
    pub hp: f32,
    pub started: bool,
    pub col_on: bool,
    pub off: bool,
}

pub fn init(i: usize) -> Flamer {
    let d = &FLAMERS[i];
    Flamer {
        x: d.x,
        y: d.y,
        angle: core::f32::consts::PI,
        t: -1.0,
        hp: HP,
        col_on: d.col_on,
        runs: [Run { st: R_CHECK, accel: false, wait: Delay::new(0.2) }, Run::default()],
        ..Default::default()
    }
}

impl Flamer {
    /// CircleCollider2D: "Flame_Face" anima m_Offset (-11.3, -17.3) <-> (9.19, -11.2).
    pub fn circle(&self) -> (f32, f32, f32) {
        if self.t < APPEAR {
            return (self.x - 16.65, self.y - 25.74, R);
        }
        let t = self.face_t();
        let v = if t < 0.625 { t / 0.625 } else { 1.0 - (t - 0.625) / (FACE_LEN - 0.625) };
        let v = v * v * (3.0 - 2.0 * v);
        (self.x - 11.3 + 20.49 * v, self.y - 17.3 + 6.1 * v, R)
    }
    pub fn face_t(&self) -> f32 {
        let t = (self.t - 2.0 / 24.0).max(0.0);
        t - (t / FACE_LEN) as i32 as f32 * FACE_LEN
    }
}

/// FixedUpdate: cada move_cr vivo hace PathMovement().
pub fn fixed(f: &mut Flamer, i: usize) {
    let d = &FLAMERS[i];
    for _ in 0..f.runs.iter().filter(|r| r.st == R_MOVE).count() {
        f.angle += f.speed * DT;
        f.x = d.x - sinf(f.angle) * d.loop_size;
        f.y = d.y + PIVOT_Y + cosf(f.angle) * d.loop_size;
    }
    if f.angle > 4.0 * core::f32::consts::PI {
        f.angle -= core::f32::consts::TAU; // sin perder precision en partidas largas
    }
}

/// `level_t` = segundos desde OnLevelStart (-1 = aun no).
pub fn update(f: &mut Flamer, i: usize, rng: &mut u32, level_t: f32, dt: f32) {
    if f.off {
        return;
    }
    let d = &FLAMERS[i];
    let instant = d.delay < 0.0;
    if !f.started && (instant || (level_t >= 0.0 && level_t >= d.delay - 1e-4)) {
        // OnStart(): vuelve al inicio y lanza el segundo check_dist_cr
        f.started = true;
        f.angle = core::f32::consts::PI;
        (f.x, f.y) = (d.x, d.y);
        f.runs[1] = Run { st: R_CHECK, accel: false, wait: Delay::new(0.2) };
    }
    if f.t >= 0.0 {
        f.t += dt;
    }
    for k in 0..2 {
        let r = &mut f.runs[k];
        match r.st {
            R_CHECK => {
                if r.wait.poll(dt) {
                    if f.t < 0.0 {
                        f.t = 0.0;
                        r.st = R_APPEAR;
                    } else {
                        r.st = if f.t < APPEAR { R_APPEAR } else { R_STUCK };
                    }
                }
            }
            R_APPEAR => {
                if f.t >= APPEAR - 1e-4 {
                    f.col_on = true;
                    r.wait = Delay::new(rnd(rng, d.start));
                    r.st = R_DELAY;
                }
            }
            R_DELAY => {
                if r.wait.poll(dt) {
                    r.st = R_MOVE;
                    r.accel = true;
                }
            }
            _ => {}
        }
        // accelerate_speed_cr
        if r.accel {
            if f.speed < CIR_SPEED {
                f.speed += dt;
            } else {
                r.accel = false;
            }
        }
    }
}

/// Deactivate(): solo la usa OnLevelEnd (respawnRange ~2.7 h, 9999 de vida).
pub fn deactivate(f: &mut Flamer) {
    f.off = true;
    f.col_on = false;
}
