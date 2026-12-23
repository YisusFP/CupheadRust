//! FunhousePlatformingLevelDuckCarSpawner, ...Duck y ...Car: patos por un carril y autos por el otro, alternando.
//! Los autos de la boca de la primera pared (FunhousePlatformingLevelWall) comparten la lista.

use super::*;
use crate::levels::funhouse::game::{game, player_center};

/// transform del DuckCarSpawner (188, 303) + startTrigger / stopTrigger.
const START: (f32, f32, f32, f32) = (-12.0, 120.3, 50.0, 505.9);
const STOP: (f32, f32, f32, f32) = (3988.0, 121.0, 50.0, 505.5);
pub const TOP_Y: f32 = 541.0;
pub const BOTTOM_Y: f32 = -190.0;
const DUCK_SPEED: f32 = 300.0;
const CAR_SPEED: f32 = 400.0;
const CAR_SPACING: f32 = 480.0;
/// bounds.size.x de CarSprite1 (565 * 0.94).
const CAR_SPRITE_W: f32 = 531.1;
/// El primer SpriteRenderer de Big_Duck no tiene sprite (ancho 0); el del pato chico mide 236 (Steam 220413 f210:
/// pato chico - grande = 436 = 236 + duckSpacing).
const SMALL_W: f32 = 236.0;
const DUCK_SPACING: f32 = 200.0;
pub const DUCK_SCALE: f32 = 0.94;
/// Collider del auto: BoxCollider2D 367.4x119.6 offset (0, 14.47) con escala 0.94.
pub const CAR_HW: f32 = 172.7;
pub const CAR_HH: f32 = 56.2;
const CAR_OFF_Y: f32 = 13.6;
pub const BIG_HP: f32 = 13.0;
pub const SMALL_HP: f32 = 4.0;
/// anim_platforming_big_duck_death: DoneAnimation.
const BIG_DEATH: f32 = 0.5833;
pub const N_CARS: usize = 10;

pub const D_BIG: u8 = 0;
pub const D_SMALL: u8 = 1;
pub const D_PINK: u8 = 2;

#[derive(Clone, Copy)]
pub struct Duck {
    pub on: bool,
    pub kind: u8,
    pub top: bool,
    pub x: f32,
    pub hp: f32,
    /// Tiempo desde Die (pato grande); -1 vivo.
    pub dead_t: f32,
    pub t: f32,
}

#[derive(Clone, Copy)]
pub struct Car {
    pub on: bool,
    /// Volteado (SetScale y negativa): el offset del collider queda hacia arriba.
    pub flip: bool,
    pub idx: u8,
    pub x: f32,
    pub y: f32,
    pub speed: f32,
    pub t: f32,
}

impl Car {
    pub fn body(&self) -> (f32, f32, f32, f32) {
        (self.x, self.y + if self.flip { CAR_OFF_Y } else { -CAR_OFF_Y }, CAR_HW, CAR_HH)
    }
}

#[derive(Clone, Copy)]
pub struct DuckCars {
    /// 0 sin activar, 1 esperando, 2 oleada en curso, 3 apagado.
    pub st: u8,
    pub t: f32,
    pub top: bool,
    pub first: bool,
    pub pink_i: u8,
    pub ducks_out: bool,
    pub cars_out: bool,
    pub ducks: [Duck; 6],
    pub cars: [Car; N_CARS],
}

pub fn init(rng: &mut u32) -> DuckCars {
    let duck = Duck { on: false, kind: 0, top: false, x: 0.0, hp: 0.0, dead_t: -1.0, t: 0.0 };
    DuckCars {
        st: 0,
        t: 0.0,
        top: false,
        first: true,
        pink_i: (next(rng) & 1) as u8,
        ducks_out: false,
        cars_out: false,
        ducks: [duck; 6],
        cars: [Car { on: false, flip: false, idx: 0, x: 0.0, y: 0.0, speed: 0.0, t: 0.0 }; N_CARS],
    }
}

/// Centro del collider circular del pato.
pub fn circle(d: &Duck) -> (f32, f32, f32) {
    let (ox, oy, r) = if d.kind == D_BIG { (-89.7, 340.0, 92.5) } else { (5.3, 81.2, 84.32) };
    let (y, s) = if d.top { (TOP_Y, -DUCK_SCALE) } else { (BOTTOM_Y, DUCK_SCALE) };
    (d.x + ox * DUCK_SCALE, y + oy * s, r * DUCK_SCALE)
}

/// Caja del cuerpo (hijo "Body" del pato grande).
pub fn big_body(d: &Duck) -> (f32, f32, f32, f32) {
    let (y, s) = if d.top { (TOP_Y, -DUCK_SCALE) } else { (BOTTOM_Y, DUCK_SCALE) };
    (d.x - 8.1 * DUCK_SCALE, y + 140.3 * s, 99.5 * DUCK_SCALE, 41.7 * DUCK_SCALE)
}

pub fn spawn_car(cars: &mut [Car; N_CARS], x: f32, y: f32, flip: bool, idx: u8, speed: f32) {
    if let Some(c) = cars.iter_mut().find(|c| !c.on) {
        *c = Car { on: true, flip, idx, x, y, speed, t: 0.0 };
    }
}

fn spawn_wave(d: &mut DuckCars, v: View, ducks: bool) {
    if ducks {
        // ducksTop false: patos abajo, autos arriba
        for i in 0..3u8 {
            let x = v.xmax + DUCK_SPACING + (SMALL_W + DUCK_SPACING) * i as f32;
            let kind = if i == 0 {
                D_BIG
            } else {
                // duckPinkString "R,P"
                let k = if d.pink_i == 0 { D_PINK } else { D_SMALL };
                d.pink_i = (d.pink_i + 1) % 2;
                k
            };
            let hp = if kind == D_BIG { BIG_HP } else { SMALL_HP };
            if let Some(s) = d.ducks.iter_mut().find(|s| !s.on) {
                *s = Duck { on: true, kind, top: d.top, x, hp, dead_t: -1.0, t: 0.0 };
            }
        }
    } else {
        for i in 0..4u8 {
            let x = v.xmax + CAR_SPRITE_W + CAR_SPACING * i as f32;
            let (y, flip) = if d.top { (BOTTOM_Y, true) } else { (TOP_Y, false) };
            spawn_car(&mut d.cars, x, y, flip, i, CAR_SPEED);
        }
    }
}

fn step_spawner(state: &mut GameState, v: View, dt: f32) {
    let c = player_center(state);
    let pl = (c.0, c.1, 0.0, 0.0);
    let en = &mut game(state).en;
    let d = &mut en.ducks;
    if d.st == 0 && box_box(pl, START) {
        d.st = 1;
        d.t = range(&mut en.rng, 0.0, 0.3);
    }
    if d.st != 0 && d.st != 3 && box_box(pl, STOP) {
        d.st = 3;
    }
    if d.st == 1 {
        d.t -= dt;
        if d.t <= 0.0 {
            d.top = !d.first && !d.top;
            d.first = false;
            d.st = 2;
            d.t = 0.0;
            d.ducks_out = false;
            d.cars_out = false;
            en.sfx |= SFX_CAR_HONK;
            // SpawnHonk en el carril de los autos, 100 px hacia adentro
            let y = if d.top { BOTTOM_Y + 100.0 } else { TOP_Y - 100.0 };
            en.fx.honk(v.xmax - v.x, y - v.y, !d.top);
        }
    } else if d.st == 2 {
        d.t += dt;
        if !d.cars_out && d.t >= 0.1 {
            d.cars_out = true;
            spawn_wave(d, v, false);
        }
        if !d.ducks_out && d.t >= 2.0 {
            d.ducks_out = true;
            spawn_wave(d, v, true);
        }
        // la oleada acaba cuando el ultimo pato pasa la camara y el ultimo auto llega a ella
        if d.ducks_out
            && !d.ducks.iter().any(|k| k.on && k.x >= v.x)
            && !d.cars.iter().any(|k| k.on && k.speed == CAR_SPEED && k.x > v.x)
        {
            d.st = 1;
            d.t = 1.0; // spawnDelay
        }
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    let v = view_of(state);
    step_spawner(state, v, dt);
    let en = &mut game(state).en;
    for c in en.ducks.cars.iter_mut().filter(|c| c.on) {
        c.x -= c.speed * dt;
        c.t += dt;
        if c.x <= v.xmin - (CAR_HW * 2.0 + 50.0) {
            c.on = false;
        }
    }
    let cars = en.ducks.cars;
    for d in en.ducks.ducks.iter_mut().filter(|d| d.on) {
        d.t += dt;
        if d.dead_t >= 0.0 {
            d.dead_t += dt;
            if d.dead_t >= BIG_DEATH {
                d.on = false;
            }
            continue;
        }
        d.x -= DUCK_SPEED * dt;
        let c = circle(d);
        if d.x <= v.xmin - 2.0 * c.2 {
            d.on = false;
        } else if cars.iter().any(|k| k.on && circle_box(c, k.body())) {
            kill(d, &mut en.sfx, &mut en.fx);
        }
    }
}

/// Die(): el pato grande reproduce su animacion; los chicos revientan.
pub fn kill(d: &mut Duck, sfx: &mut u32, fx: &mut fx::Effects) {
    if d.kind == D_BIG {
        *sfx |= SFX_BIG_DUCK_DEATH;
        d.dead_t = 0.0;
    } else {
        *sfx |= SFX_DUCK_DEATH;
        d.on = false;
        let c = circle(d);
        fx.explosion(c.0, c.1);
    }
}
