//! MountainPlatformingLevelDragon (centro y costado), su spawner del elevador y la bola de fuego.
use super::Ctx;
use super::data::{DRAGON_DELAY, DRAGON_ORDER, DRAGON_POINTS, DRAGON_SPAWNER};
use super::types::*;
use super::util::{cam_contains, rnd_int};
use super::{SFX_DRAGON_ATTACK, SFX_DRAGON_DEATH, SFX_DRAGON_SPAWN};
use crate::math::{atan2f, cosf, sinf};

/// EnemyDatabase: dragon.
pub const HP: f32 = 10.0;
const TIME_IN: f32 = 1.5;
const TIME_OUT: f32 = 1.5;
const LEAVE_DELAY: f32 = 0.5;
const SHOT_SPEED: f32 = 550.0;
const SHOT_GRAVITY: f32 = 15.0;
const RISE: f32 = 500.0;
/// BabyDragon(Side).prefab: CircleCollider2D y ProjectileRoot.
const OFF: (f32, f32) = (12.3, 22.77);
pub const R: f32 = 61.6;
const ROOT: [(f32, f32); 2] = [(12.0, -27.0), (78.5, -55.4)];
/// BabyDragonProjectile.prefab: radio 27.5 con escala 1.25.
pub const FIRE_R: f32 = 34.375;

pub const A_IDLE: u8 = 0;
pub const A_SHOOT: u8 = 1;
pub const A_FLY_UP: u8 = 2;
const LEN: [[f32; 3]; 2] = [[19.0 / 24.0, 27.0 / 24.0, 5.0 / 24.0], [10.0 / 24.0, 20.0 / 24.0, 5.0 / 24.0]];
const EV_SHOOT: [f32; 2] = [18.0 / 24.0, 10.0 / 24.0];

pub const P_IN: u8 = 0;
pub const P_WAIT: u8 = 1;
pub const P_DELAY: u8 = 2;
pub const P_OUT: u8 = 3;

#[derive(Clone, Copy, Default)]
pub struct Dragon {
    pub y: f32,
    pub t: f32,
    pub hp: f32,
    pub anim: Anim,
    pub wait: Delay,
    pub active: bool,
    /// Indice de DRAGON_POINTS: 1 usa el prefab del centro; el 2 (tercero) va reflejado.
    pub point: u8,
    pub phase: u8,
    pub trig: bool,
}

/// Uno cada 2.75 s con ~5.3 s de vida.
pub const DRAGONS: usize = 4;
pub const FIRES: usize = 6;

#[derive(Clone, Copy, Default)]
pub struct Fire {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub grav: f32,
    pub active: bool,
    pub pink: bool,
    pub seen: bool,
}

#[derive(Clone, Copy, Default)]
pub struct DragonSpawner {
    pub i: u8,
    pub wait: Delay,
    /// MountainPlatformingLevelDragonProjectile.numUntilPink (estatico: el primero sale rosa).
    pub until_pink: i8,
}

pub fn init(rng: &mut u32) -> DragonSpawner {
    DragonSpawner { i: rnd_int(rng, 0, DRAGON_ORDER.len() as i32) as u8, ..Default::default() }
}

impl Dragon {
    pub fn side(&self) -> usize {
        (self.point != 1) as usize
    }
    pub fn sx(&self) -> f32 {
        if self.point == 2 { -1.0 } else { 1.0 }
    }
    pub fn x(&self) -> f32 {
        DRAGON_POINTS[self.point as usize].0
    }
    pub fn circle(&self) -> (f32, f32, f32) {
        (self.x() + OFF.0 * self.sx(), self.y + OFF.1, R)
    }
}

pub fn spawner(s: &mut DragonSpawner, pool: &mut [Dragon; DRAGONS], moving: bool, c: &mut Ctx, dt: f32) {
    if !s.wait.poll(dt) || !moving || !cam_contains(c.cam, DRAGON_SPAWNER, (0.0, 1000.0)) {
        return;
    }
    let point = DRAGON_ORDER[s.i as usize] - 1;
    if let Some(d) = pool.iter_mut().find(|d| !d.active) {
        let y = DRAGON_POINTS[point as usize].1 + RISE;
        *d = Dragon { y, hp: HP, active: true, point, ..Default::default() };
        *c.sfx |= SFX_DRAGON_SPAWN;
    }
    s.i = (s.i + 1) % DRAGON_ORDER.len() as u8;
    s.wait = Delay::new(DRAGON_DELAY + dt); // `yield return null` del final del bucle
}

pub fn update(d: &mut Dragon, s: &mut DragonSpawner, fires_: &mut [Fire; FIRES], moving: bool, c: &mut Ctx, dt: f32) {
    // check_cr: muere cuando el elevador se detiene
    if !moving {
        die(d, c.sfx);
        return;
    }
    let end = DRAGON_POINTS[d.point as usize].1;
    match d.phase {
        P_IN => {
            if d.t < TIME_IN - 1e-4 {
                d.y = lerp(end + RISE, end, in_out_sine(d.t / TIME_IN));
                d.t += dt;
            } else {
                d.trig = true;
                d.phase = P_WAIT;
            }
        }
        P_DELAY => {
            if d.wait.poll(dt) {
                d.phase = P_OUT;
                d.t = 0.0;
                leave(d, end, dt);
            }
        }
        P_OUT => {
            if d.t < TIME_OUT - 1e-4 {
                leave(d, end, dt);
            } else {
                die(d, c.sfx);
                return;
            }
        }
        _ => {}
    }
    let k = d.side();
    if d.anim.step(LEN[k][d.anim.st as usize], dt) {
        d.anim.st = match d.anim.st {
            A_IDLE if d.trig => A_SHOOT,
            A_IDLE => A_IDLE,
            _ => A_FLY_UP,
        };
    } else if d.anim.st == A_SHOOT && fires(EV_SHOOT[k], d.anim.t, dt) {
        shoot(d, s, fires_, c);
        // leave_cr arranca en el evento: transform = endPos y dragonLeaveDelay
        d.y = end;
        d.wait = Delay::new(LEAVE_DELAY);
        d.wait.poll(dt);
        d.phase = P_DELAY;
    }
}

fn leave(d: &mut Dragon, end: f32, dt: f32) {
    d.y = lerp(end, end + RISE, in_out_sine(d.t / TIME_OUT));
    d.t += dt;
}

fn shoot(d: &Dragon, s: &mut DragonSpawner, pool: &mut [Fire; FIRES], c: &mut Ctx) {
    let r = ROOT[d.side()];
    let (x, y) = (d.x() + r.0 * d.sx(), d.y + r.1);
    let a = atan2f(c.center.1 - y, c.center.0 - x);
    s.until_pink -= 1;
    let pink = s.until_pink <= 0;
    if pink {
        s.until_pink = rnd_int(c.rng, 2, 4) as i8; // MushroomPinkNumber.RandomInt (2-3)
    }
    if let Some(f) = pool.iter_mut().find(|f| !f.active) {
        *f =
            Fire { x, y, vx: cosf(a) * SHOT_SPEED, vy: sinf(a) * SHOT_SPEED, active: true, pink, ..Default::default() };
    }
    *c.sfx |= SFX_DRAGON_ATTACK;
}

/// BasicProjectile.FixedUpdate -> Move().
pub fn fire_fixed(f: &mut Fire, dt: f32) {
    f.x += f.vx * dt;
    f.y += f.vy * dt - f.grav * dt;
    f.grav += SHOT_GRAVITY * dt;
}

/// DestroyedAfterLeavingScreen con padding 150 (DestroyLifetime y DestroyDistance en -1).
pub fn fire_update(f: &mut Fire, c: &Ctx) {
    let on = cam_contains(c.cam, (f.x, f.y), (150.0, 150.0));
    if f.seen && !on {
        f.active = false;
    }
    f.seen |= on;
}

pub fn die(d: &mut Dragon, sfx: &mut u32) {
    d.active = false;
    *sfx |= SFX_DRAGON_DEATH;
}
