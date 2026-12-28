//! Proyectiles de los objetos del puerto: BasicProjectile (percebe, almeja, langosta) y
//! HarbourPlatformingLevelOctoProjectile (la bala del pulpo, que solo rompe icebergs).
use super::super::camera::Cam;
use super::types::Shape;
use super::util::{angle_dir, cam_contains};

pub const SHOT_BARNACLE: u8 = 0;
pub const SHOT_CLAM: u8 = 1;
pub const SHOT_LOBSTER: u8 = 2;
/// BasicProjectile.DestroyLifetime.
const LIFETIME: f32 = 10.0;

#[derive(Clone, Copy, Default)]
pub struct Shot {
    pub active: bool,
    pub kind: u8,
    rendered: bool,
    pub x: f32,
    pub y: f32,
    /// Giro z en grados (Direction = transform.right).
    pub rot: f32,
    vx: f32,
    vy: f32,
    /// _accumulativeGravity y Gravity.
    acc: f32,
    gravity: f32,
    pub life: f32,
}

pub const SHOTS: usize = 18;

pub fn spawn(list: &mut [Shot; SHOTS], kind: u8, pos: (f32, f32), rot: f32, speed: f32, gravity: f32) {
    let d = angle_dir(rot);
    let shot = Shot {
        active: true,
        kind,
        x: pos.0,
        y: pos.1,
        rot,
        vx: d.0 * speed,
        vy: d.1 * speed,
        gravity,
        ..Default::default()
    };
    if let Some(s) = list.iter_mut().find(|s| !s.active) {
        *s = shot;
    }
}

/// Escala del transform: Lobster_Projectile 1.2; la perla crece de 0.25 a 1 en 0.2083 s (_projectile_start).
pub fn scale(s: &Shot) -> f32 {
    match s.kind {
        SHOT_LOBSTER => 1.2,
        SHOT_CLAM => super::curves::eval(&[(0.0, 0.25, 0.0, 0.0), (0.208_333_33, 1.0, 0.0, 0.0)], s.life),
        _ => 1.0,
    }
}

/// CircleCollider2D / BoxCollider2D de cada prefab.
pub fn shape(s: &Shot) -> Shape {
    let r = s.rot.to_radians();
    let at = |ox: f32, oy: f32| {
        let (c, n) = (crate::math::cosf(r), crate::math::sinf(r));
        (s.x + c * ox - n * oy, s.y + n * ox + c * oy)
    };
    match s.kind {
        SHOT_BARNACLE => {
            let p = at(2.89, -2.3); // m_Offset.y de anim_platforming_barnacle_shot_idle
            Shape::Circle(p.0, p.1, 26.8)
        }
        SHOT_CLAM => {
            // anim_platforming_clam_projectile(_start): m_Radius y m_Offset.x
            let k = scale(s);
            let p = at(3.97 * k, 0.0);
            Shape::Circle(p.0, p.1, 37.34 * k)
        }
        _ => {
            let k = scale(s);
            let p = at(50.0 * k, -8.871_582 * k);
            Shape::Obb(p.0, p.1, 95.0 * k, 17.5 * k, r)
        }
    }
}

/// FixedUpdate -> Move() y Update (10 s de vida, fuera de pantalla con margen de 150).
pub fn step(list: &mut [Shot; SHOTS], cam: &Cam, dt: f32) {
    for s in list.iter_mut().filter(|s| s.active) {
        s.x += s.vx * dt;
        s.y += (s.vy - s.acc) * dt;
        s.acc += s.gravity * dt;
        let on = cam_contains(cam, (s.x, s.y), (150.0, 150.0));
        if s.life >= LIFETIME || (s.rendered && !on) {
            s.active = false;
        }
        s.rendered |= on;
        s.life += dt;
    }
}

/// HarbourPlatformingLevelOctoProjectile: speedX, speedY y gravity del prefab. DamagesType apagado: no dana a nadie.
#[derive(Clone, Copy, Default)]
pub struct OctoShot {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    vx: f32,
    vy: f32,
    pub life: f32,
}

pub const OCTO_R: f32 = 54.45;
const OCTO_GRAVITY: f32 = 1000.0;

impl OctoShot {
    pub fn new(p: (f32, f32)) -> OctoShot {
        OctoShot { active: true, x: p.0, y: p.1, vx: 1000.0, vy: 500.0, life: 0.0 }
    }
    /// move_cr: Start da el primer paso en el cuadro siguiente a Create.
    pub fn step(&mut self, cam: &Cam, dt: f32) {
        if !self.active {
            return;
        }
        self.x += self.vx * dt;
        self.y += self.vy * dt;
        self.vy -= OCTO_GRAVITY * dt;
        self.life += dt;
        // Unity la conserva 20 s; por debajo del pozo ya no puede tocar ningun iceberg
        self.active = self.y > cam.y - 1200.0;
    }
}
