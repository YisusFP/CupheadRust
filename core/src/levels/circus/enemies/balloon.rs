//! CircusPlatformingLevelBalloonSpawner y CircusPlatformingLevelBalloon: cruzan la pantalla de derecha a izquierda y al
//! reventar sueltan ocho balas. El rosa se puede usar para el parry (sin romperse).
use super::super::camera::Cam;
use super::super::scene_gen::LEVEL_LEFT;
use super::*;

/// Balloon_Spawner: posicion, x de startTrigger/stopTrigger y su caja (100 x 1000).
const SPAWNER: (f32, f32) = (3264.0, 483.3);
const START_X: f32 = -338.0;
const STOP_X: f32 = 3100.0;
const DELAYS: [f32; 7] = [2.8, 2.6, 2.7, 2.4, 2.8, 2.5, 2.4];
const HEIGHTS: [f32; 11] = [100.0, 40.0, -100.0, 50.0, -125.0, 130.0, 70.0, -70.0, 110.0, -90.0, 0.0];
/// pinkString: B = nino, G = nina, P = rosa.
const COLORS: [u8; 7] = [C_BOY, C_GIRL, C_BOY, C_PINK, C_GIRL, C_BOY, C_PINK];
pub const C_BOY: u8 = 0;
pub const C_GIRL: u8 = 1;
pub const C_PINK: u8 = 2;

/// flyingFishVelocity, flyingFishSinVelocity y flyingFishSinSize.
const SPEED: f32 = 400.0;
const SIN_SPEED: f32 = 3.3;
const SIN_SIZE: f32 = 5.0;
const SHOT_SPEED: f32 = 850.0;
/// CircleCollider2D.
pub const COL: (f32, f32, f32) = (-7.531_952, 30.044_846, 65.483_08);
/// Clip de muerte: ExplodeBalloon y OnEndDeathAnim.
const EXPLODE: f32 = 0.916_67;
const END: f32 = 1.25;
const PARRY_COOLDOWN: f32 = 0.4;

/// 19.6 s de vuelo como mucho entre 2.4 s: 9 a la vez.
pub const MAX: usize = 10;

#[derive(Clone, Copy, Default)]
pub struct Balloon {
    pub x: f32,
    pub y: f32,
    angle: f32,
    /// Tiempo del clip de muerte (< 0 = Idle).
    pub death_t: f32,
    /// parryCooldown_cr (<= 0: se puede).
    cooldown: f32,
    pub color: u8,
    pub active: bool,
}

impl Balloon {
    pub fn circle(&self) -> (f32, f32, f32) {
        (self.x + COL.0, self.y + COL.1, COL.2)
    }
    /// Tiempo desde que salio.
    pub fn age(&self) -> f32 {
        self.angle / SIN_SPEED
    }
    pub fn can_parry(&self) -> bool {
        self.active && self.color == C_PINK && self.cooldown <= 0.0
    }
    pub fn parried(&mut self) {
        self.cooldown = PARRY_COOLDOWN;
    }
    /// OnDamageTaken: Health 1. Los golpes siguientes repiten Die() sin efecto.
    pub fn hit(&mut self) -> bool {
        let first = self.death_t < 0.0;
        if first {
            self.death_t = 0.0;
        }
        first
    }
}

#[derive(Clone, Copy)]
pub struct Spawner {
    started: bool,
    ended: bool,
    wait: UWait,
    delay: u8,
    height: u8,
    color: u8,
}

pub fn init(rng: &mut u32) -> Spawner {
    Spawner {
        started: false,
        ended: false,
        wait: UWait::default(),
        delay: util::rnd_int(rng, 0, DELAYS.len() as i32) as u8,
        height: util::rnd_int(rng, 0, HEIGHTS.len() as i32) as u8,
        color: util::rnd_int(rng, 0, COLORS.len() as i32) as u8,
    }
}

fn next(i: &mut u8, n: usize) -> usize {
    let k = *i as usize;
    *i = ((k + 1) % n) as u8;
    k
}

pub fn update(en: &mut Enemies, cam: &Cam, pc: (f32, f32), dt: f32) {
    // globos primero: los recien creados corren su Start en el cuadro siguiente
    for i in 0..MAX {
        fly(en, i, dt);
    }
    let s = &mut en.spawner;
    let inside = |x: f32| util::rect_contains(SPAWNER.0 + x, SPAWNER.1, 100.0, 1000.0, pc);
    if !s.started && inside(START_X) {
        s.started = true;
        s.wait = UWait::start(0.0, dt); // initalSpawnDelay 0
        return;
    }
    if s.started && inside(STOP_X) {
        s.ended = true;
    }
    if !s.started || s.ended || !s.wait.poll(dt) {
        return;
    }
    s.wait = UWait::start(DELAYS[next(&mut s.delay, DELAYS.len())], dt);
    let y = cam.y + cam.shake.1 + HEIGHTS[next(&mut s.height, HEIGHTS.len())];
    let color = COLORS[next(&mut s.color, COLORS.len())];
    // spawnSideString "R": siempre por la derecha
    let x = util::cam_bounds(cam).1 + 50.0;
    if let Some(b) = en.balloons.iter_mut().find(|b| !b.active) {
        *b = Balloon { x, y, angle: 0.0, death_t: -1.0, cooldown: 0.0, color, active: true };
    }
}

fn fly(en: &mut Enemies, i: usize, dt: f32) {
    let b = &mut en.balloons[i];
    if !b.active {
        return;
    }
    // movement_cr
    b.angle += SIN_SPEED * dt;
    b.y += crate::math::sinf(b.angle) * dt * 60.0 * SIN_SIZE;
    b.x -= SPEED * dt;
    b.cooldown -= dt;
    if b.x < LEVEL_LEFT - 150.0 {
        b.active = false;
        return;
    }
    if b.death_t < 0.0 {
        return;
    }
    let t0 = b.death_t;
    b.death_t += dt;
    let (t1, pos) = (b.death_t, (b.x, b.y));
    if t0 == 0.0 {
        en.sfx |= SFX_BALLOON_DEATH;
    }
    if t1 >= END - EPS {
        b.active = false;
    }
    if crossed(t0, t1, EXPLODE) {
        for k in 0..8 {
            let (c, s) = util::angle_dir(45.0 * k as f32);
            shots::spawn(&mut en.shots, shots::K_BALLOON, 0, false, pos, (c * SHOT_SPEED, s * SHOT_SPEED));
        }
    }
}
