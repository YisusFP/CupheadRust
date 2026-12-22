//! MountainPlatformingLevelFan (leon de roca) y FanBlow: mientras ruge empuja al jugador a -350 px/s en su caja de
//! viento (LevelPlayerMotor.VelocityManager.Force).
use super::data::FANS;
use super::types::*;
use super::util::{box_box, cam_bounds, rnd};
use super::{Ctx, SFX_LION_DEATH, SFX_LION_ROAR};

/// EnemyDatabase: fan.
pub const HP: f32 = 200.0;
const VELOCITY: f32 = -350.0;
const WAIT_TIME: (f32, f32) = (1.5, 2.5);
const PAD: f32 = 50.0;
const HALF_W: f32 = 167.385;

pub const A_NONE: u8 = 0;
pub const A_INTRO: u8 = 1;
pub const A_ROAR: u8 = 2;
pub const A_ROAR_END: u8 = 3;
pub const A_DEATH: u8 = 4;
const LEN: [f32; 5] = [1.0, 23.0 / 24.0, 4.0 / 24.0, 11.0 / 24.0, 22.0 / 24.0];
const EV_ON: f32 = 0.5;
const EV_OFF: f32 = 7.0 / 24.0;

/// Pasos de fan_cr.
const F_IDLE: u8 = 0;
const F_INTRO: u8 = 1;
const F_ROAR: u8 = 2;
const F_END: u8 = 3;

#[derive(Clone, Copy, Default)]
pub struct Fan {
    pub anim: Anim,
    pub hp: f32,
    pub wait: Delay,
    pub st: u8,
    /// Parametro "IsFan".
    pub is_fan: bool,
    pub fan_on: bool,
    pub dead: bool,
    /// check_to_start_cr termino.
    pub started: bool,
    /// El clip de este ciclo ya se vio (WaitForAnimationToEnd espera primero a que empiece).
    pub seen: bool,
}

pub fn init() -> Fan {
    Fan { hp: HP, ..Default::default() }
}

fn smooth(a: f32, b: f32, v: f32) -> f32 {
    let v = v.clamp(0.0, 1.0);
    a + (b - a) * v * v * (3.0 - 2.0 * v)
}

/// BoxCollider2D: los clips animan m_Offset.y y m_Size.y; en "Roar" vuelve a los valores de la escena.
pub fn bounds(f: &Fan, i: usize) -> (f32, f32, f32, f32) {
    let t = f.anim.t;
    let (oy, h) = match f.anim.st {
        A_INTRO => (smooth(-84.0, 0.7, t / (14.0 / 24.0)), smooth(261.73, 411.2, t / (14.0 / 24.0))),
        A_ROAR_END if t < 6.0 / 24.0 => {
            let v = (t - 4.0 / 24.0) / (2.0 / 24.0);
            (smooth(0.7, -51.0, v), smooth(411.2, 322.81, v))
        }
        A_ROAR_END => {
            let v = (t - 6.0 / 24.0) / (3.0 / 24.0);
            (smooth(-51.0, -88.5, v), smooth(322.81, 242.3, v))
        }
        _ => (-102.2, 214.1),
    };
    (FANS[i].x + 10.37, FANS[i].y + oy, HALF_W, h * 0.5)
}

pub fn update(f: &mut Fan, i: usize, c: &mut Ctx, dt: f32) {
    if f.dead {
        f.anim.t = (f.anim.t + dt).min(LEN[A_DEATH as usize]);
        return;
    }
    let (x0, x1, ..) = cam_bounds(c.cam);
    let x = FANS[i].x;
    if !f.started && x <= x1 + PAD {
        f.started = true;
    }
    if f.started {
        match f.st {
            F_IDLE => {
                if x <= x1 + PAD && x >= x0 - PAD {
                    f.is_fan = true;
                    f.seen = false;
                    f.st = F_INTRO;
                }
            }
            F_INTRO => {
                f.seen |= f.anim.st == A_INTRO;
                if f.seen && f.anim.st != A_INTRO {
                    f.wait = Delay::new(rnd(c.rng, WAIT_TIME) + dt); // `yield return null` tras WindOn
                    f.st = F_ROAR;
                }
            }
            F_ROAR => {
                if f.wait.poll(dt) {
                    f.is_fan = false;
                    f.seen = false;
                    f.st = F_END;
                }
            }
            _ => {
                f.seen |= f.anim.st == A_ROAR_END;
                if f.seen && f.anim.st != A_ROAR_END {
                    f.st = F_IDLE;
                }
            }
        }
    }
    if f.anim.st == A_ROAR && !f.is_fan {
        f.anim.play(A_ROAR_END); // sin exitTime
        return;
    }
    let end = f.anim.step(LEN[f.anim.st as usize], dt);
    match f.anim.st {
        A_INTRO if end => f.anim.st = A_ROAR,
        A_ROAR_END if end => f.anim.st = A_NONE,
        // estado sin clip: dura 1 s y su transicion (exitTime 0) solo se evalua en cada vuelta
        A_NONE if end && f.is_fan => f.anim.st = A_INTRO,
        A_INTRO if fires(EV_ON, f.anim.t, dt) => {
            f.fan_on = true;
            *c.sfx |= SFX_LION_ROAR;
        }
        A_ROAR_END if fires(EV_OFF, f.anim.t, dt) => f.fan_on = false,
        _ => {}
    }
}

/// FanBlow.OnCollisionPlayer (OnTriggerStay2D, tras el FixedUpdate): fuerza que ve el Move() siguiente.
pub fn force(f: &Fan, i: usize, p: (f32, f32, f32, f32)) -> f32 {
    let b = FANS[i].blow;
    if f.fan_on && !f.dead && box_box(b.0, b.1, b.2, b.3, p.0, p.1, p.2, p.3) { VELOCITY } else { 0.0 }
}

pub fn die(f: &mut Fan, sfx: &mut u32) {
    f.dead = true;
    f.fan_on = false;
    f.anim.play(A_DEATH);
    *sfx |= SFX_LION_DEATH;
}
