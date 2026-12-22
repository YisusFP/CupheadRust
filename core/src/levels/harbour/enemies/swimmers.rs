//! Enemigos que aparecen cerca de la camara: HarbourPlatformingLevelFish, HarbourPlatformingLevelKrill y
//! HarbourPlatformingLevelStarfish, con sus spawners. Start corre en el cuadro siguiente al Spawn y ya
//! da el primer paso de sus corrutinas.
use super::super::camera::{Cam, ORTHO};
use super::cr::{Trigger, Wait, view_bounds};
use super::types::{FishSpawnerDef, KrillSpawnerDef, Shape, StarSpawnerDef};
use super::util::{cam_contains, rnd, rnd_int};
use crate::math::{cosf, sinf};

/// EnemyDatabase "FlyingFish": vida, flyingFishVelocity, flyingFishSinVelocity y flyingFishSinSize.
const FISH_HP: f32 = 6.0;
const FISH_SPEED: f32 = 350.0;
const FISH_SIN: f32 = 3.3;
const FISH_SIN_SIZE: f32 = 5.0;
/// EnemyDatabase "Krill": vida, krillVelocityX/Y, krillLaunchDelay y krillGravity.
const KRILL_HP: f32 = 4.0;
const KRILL_VX: (f32, f32) = (-250.0, -405.0);
const KRILL_VY: (f32, f32) = (1500.0, 1600.0);
const KRILL_LAUNCH: f32 = 0.75;
const KRILL_GRAVITY: f32 = 1600.0;
/// EnemyDatabase "Starfish" y loopSize de los spawners.
const STAR_HP: f32 = 1.0;
const STAR_LOOP: f32 = 70.0;
const TAU: f32 = 2.0 * core::f32::consts::PI;

pub const MAX_FISH: usize = 8;
pub const MAX_KRILL: usize = 10;
pub const MAX_STARS: usize = 12;

#[derive(Clone, Copy, Default)]
pub struct Fish {
    pub active: bool,
    /// true = va a la derecha (rotation 0).
    pub right: bool,
    /// Letra A..D de typeString (la D es rosa) e Is1.
    pub color: u8,
    pub one: bool,
    pub x: f32,
    pub y: f32,
    angle: f32,
    pub hp: f32,
    pub t: f32,
}

#[derive(Clone, Copy, Default)]
pub struct FishSpawner {
    tr: Trigger,
    delay: u8,
    pos: u8,
    side: u8,
    ty: u8,
}

/// Indice inicial de una cadena: Random.Range(0, Length).
fn pick(rng: &mut u32, n: usize) -> u8 {
    rnd_int(rng, 0, n as i32) as u8
}

/// Elemento actual y avance del indice.
fn take<T: Copy>(list: &[T], i: &mut u8) -> T {
    let v = list[*i as usize];
    *i = ((*i as usize + 1) % list.len()) as u8;
    v
}

impl FishSpawner {
    pub fn new(d: &FishSpawnerDef, rng: &mut u32) -> Self {
        FishSpawner {
            tr: Trigger::default(),
            delay: pick(rng, d.delays.len()),
            pos: pick(rng, d.ys.len()),
            side: pick(rng, d.left.len()),
            ty: pick(rng, d.types.len()),
        }
    }

    pub fn step(&mut self, d: &FishSpawnerDef, list: &mut [Fish; MAX_FISH], cam: &Cam, pc: (f32, f32), dt: f32) {
        if !self.tr.step(d.start, d.stop, pc, dt) {
            return;
        }
        self.tr.next(take(d.delays, &mut self.delay), dt);
        let right = take(d.left, &mut self.side);
        let b = view_bounds(cam);
        let (color, one) = take(d.types, &mut self.ty);
        let fish = Fish {
            active: true,
            right,
            color,
            one,
            x: if right { b.0 - 50.0 } else { b.1 + 50.0 },
            y: cam.pos().1 + take(d.ys, &mut self.pos),
            hp: FISH_HP,
            ..Default::default()
        };
        if let Some(f) = list.iter_mut().find(|f| !f.active) {
            *f = fish;
        }
    }
}

impl Fish {
    pub fn pink(&self) -> bool {
        self.color == 3
    }
    /// BoxCollider2D (147.1 x 39.91, centro x -11.5) con escala 0.93.
    pub fn shape(&self) -> Shape {
        let ox = if self.right { 11.5 } else { -11.5 } * 0.93;
        Shape::Box(self.x + ox, self.y, 147.1 * 0.465, 39.91 * 0.465)
    }
    /// movement_cr.
    pub fn step(&mut self, cam: &Cam, dt: f32) {
        if !self.active {
            return;
        }
        self.t += dt;
        self.angle += FISH_SIN * dt;
        self.x += if self.right { FISH_SPEED } else { -FISH_SPEED } * dt;
        self.y += sinf(self.angle) * dt * 60.0 * FISH_SIN_SIZE;
        self.active = cam_contains(cam, (self.x, self.y), (100.0, 100.0));
    }
}

#[derive(Clone, Copy, Default)]
pub struct Krill {
    pub active: bool,
    /// Start pendiente.
    fresh: bool,
    /// Letra A..D (la A es rosa) y animacion (0 = lenta, 1 = rapida).
    pub color: u8,
    pub anim: u8,
    pub x: f32,
    pub y: f32,
    vx: f32,
    vy: f32,
    wait: Wait,
    launched: bool,
    pub hp: f32,
    pub t: f32,
}

#[derive(Clone, Copy, Default)]
pub struct KrillSpawner {
    tr: Trigger,
    delay: u8,
    pos: u8,
    ty: u8,
}

impl KrillSpawner {
    pub fn new(d: &KrillSpawnerDef, rng: &mut u32) -> Self {
        KrillSpawner {
            tr: Trigger::default(),
            pos: pick(rng, d.xs.len()),
            ty: pick(rng, d.types.len()),
            delay: pick(rng, d.delays.len()),
        }
    }

    pub fn step(&mut self, d: &KrillSpawnerDef, list: &mut [Krill; MAX_KRILL], cam: &Cam, pc: (f32, f32), dt: f32) {
        if !self.tr.step(d.start, d.stop, pc, dt) {
            return;
        }
        self.tr.next(take(d.delays, &mut self.delay), dt);
        let (color, anim) = take(d.types, &mut self.ty);
        let krill = Krill {
            active: true,
            fresh: true,
            color,
            anim,
            x: cam.pos().0 + take(d.xs, &mut self.pos),
            y: view_bounds(cam).2 - 50.0,
            hp: KRILL_HP,
            ..Default::default()
        };
        if let Some(k) = list.iter_mut().find(|k| !k.active) {
            *k = krill;
        }
    }
}

impl Krill {
    pub fn pink(&self) -> bool {
        self.color == 0
    }
    pub fn shape(&self) -> Shape {
        Shape::Circle(self.x, self.y, 51.89 * 0.85)
    }
    /// Start y move_cr. Devuelve true al saltar (JumpSFX).
    pub fn step(&mut self, cam: &Cam, rng: &mut u32, dt: f32) -> bool {
        if !self.active {
            return false;
        }
        self.t += dt;
        if core::mem::take(&mut self.fresh) {
            self.vx = rnd(rng, KRILL_VX);
            self.vy = rnd(rng, KRILL_VY);
            self.wait = Wait::start(KRILL_LAUNCH, dt);
            return false;
        }
        if !self.wait.poll(dt) {
            return false;
        }
        let jumped = !core::mem::replace(&mut self.launched, true);
        self.x += self.vx * dt;
        self.y += self.vy * dt;
        self.vy -= KRILL_GRAVITY * dt;
        // Unity no lo destruye nunca: sigue cayendo. Aqui deja de contar cuando ya no puede volver.
        self.active = self.y > cam.y - ORTHO - 600.0;
        jumped
    }
}

#[derive(Clone, Copy, Default)]
pub struct Star {
    pub active: bool,
    invert: bool,
    /// Letra A..D (la A es rosa).
    pub color: u8,
    pub x: f32,
    pub y: f32,
    /// pivotPoint.
    px: f32,
    py: f32,
    angle: f32,
    /// figureEightSpeed y movementSpeed.
    spin: f32,
    rise: f32,
    pub t: f32,
}

#[derive(Clone, Copy, Default)]
pub struct StarSpawner {
    wait: Wait,
    speed: u8,
    ty: u8,
    /// hashadSuccessfulSpawn.
    spawned: bool,
    idle: bool,
}

impl StarSpawner {
    /// Start(): spawn_cr arranca con el nivel, no con un disparador.
    pub fn new(d: &StarSpawnerDef, rng: &mut u32, dt: f32) -> Self {
        let speed = pick(rng, d.speeds.len());
        let ty = pick(rng, d.types.len());
        StarSpawner { wait: Wait::start(rnd(rng, d.initial), dt), speed, ty, spawned: false, idle: false }
    }

    pub fn step(&mut self, d: &StarSpawnerDef, list: &mut [Star; MAX_STARS], cam: &Cam, rng: &mut u32, dt: f32) {
        if core::mem::take(&mut self.idle) {
            self.wait = Wait::start(rnd(rng, if self.spawned { d.delay } else { d.initial }), dt);
            return;
        }
        if !self.wait.poll(dt) {
            return;
        }
        self.idle = true;
        let (x, y) = (d.x + rnd(rng, (-d.range, d.range)), d.y);
        if !cam_contains(cam, (x, y), (0.0, 1000.0)) {
            return;
        }
        self.spawned = true;
        let star = Star {
            active: true,
            x,
            y,
            px: x,
            py: y,
            spin: take(d.speeds, &mut self.speed),
            rise: rnd(rng, d.rise),
            color: take(d.types, &mut self.ty),
            ..Default::default()
        };
        if let Some(s) = list.iter_mut().find(|s| !s.active) {
            *s = star;
        }
    }
}

impl Star {
    pub fn pink(&self) -> bool {
        self.color == 0
    }
    pub fn hp(&self) -> f32 {
        STAR_HP
    }
    pub fn shape(&self) -> Shape {
        let c = super::curves::star_circle(self.t);
        Shape::Circle(self.x + c.0 * 0.93, self.y + c.1 * 0.93, c.2 * 0.93)
    }
    /// move_cr y figure_eight_cr.
    pub fn step(&mut self, cam: &Cam, dt: f32) {
        if !self.active {
            return;
        }
        self.t += dt;
        self.py += self.rise * dt;
        if self.y > view_bounds(cam).3 + 200.0 {
            self.active = false;
            return;
        }
        self.angle += self.spin * dt;
        if self.angle > TAU {
            self.invert = !self.invert;
            self.angle -= TAU;
        }
        let (up, side) = if self.invert { (2.0 * STAR_LOOP, -1.0) } else { (0.0, 1.0) };
        self.x = self.px - sinf(self.angle) * STAR_LOOP;
        self.y = self.py + up + cosf(self.angle) * side * STAR_LOOP;
    }
}
