//! TreePlatformingLevelLogProjectile (BasicProjectile): recto a ProjectileSpeed con rotacion 180, rosa segun el
//! pinkString del tronco. Se mueve en FixedUpdate; AbstractProjectile.Update lo destruye a los 10 s o al salir de la
//! camara (padding 150) despues de haberse visto.

use super::super::camera::Cam;
use super::util::cam_contains;
use super::logs::LOG_PROJECTILE_SPEED;

/// All five handlers run offscreen too. Each can fire at 0, 3, 6 and 9 s
/// before AbstractProjectile expires the first unseen shot at 10 s.
pub const LOG_SHOTS: usize = super::data::LOG_HANDLERS.len() * 4;
/// CircleCollider2D del prefab Projectile_Log (offset 1.3623 girado 180).
pub const SHOT_R: f32 = 27.331055;
const SHOT_OFF: f32 = -1.3623047;
/// DestroyLifetime de BasicProjectile.
const LIFETIME: f32 = 10.0;

#[derive(Clone, Copy, Default)]
pub struct LogShot {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    // The speed is fixed. Store only its sign to keep the FFI buffer unchanged.
    pub left: bool,
    pub pink: bool,
    pub life: f32,
    pub rendered: bool,
}

/// Crea un proyectil en el primer hueco libre.
pub fn spawn(shots: &mut [LogShot; LOG_SHOTS], x: f32, y: f32, vx: f32, pink: bool) {
    if let Some(s) = shots.iter_mut().find(|s| !s.active) {
        *s = LogShot { active: true, x, y, left: vx < 0.0, pink, life: 0.0, rendered: false };
    }
}

/// BasicProjectile.FixedUpdate -> Move() con CupheadTime.FixedDelta.
pub fn fixed(shots: &mut [LogShot; LOG_SHOTS], fdt: f32) {
    for s in shots.iter_mut().filter(|s| s.active) {
        let vx = if s.left { -LOG_PROJECTILE_SPEED } else { LOG_PROJECTILE_SPEED };
        s.x += vx * fdt;
    }
}

/// AbstractProjectile.Update: vida y salida de pantalla.
pub fn update(shots: &mut [LogShot; LOG_SHOTS], cam: &Cam, dt: f32) {
    for s in shots.iter_mut().filter(|s| s.active) {
        if s.life >= LIFETIME {
            s.active = false;
            continue;
        }
        s.life += dt;
        let on = cam_contains(cam, (s.x, s.y), (150.0, 150.0));
        if s.rendered && !on {
            s.active = false;
        }
        s.rendered |= on;
    }
}

/// Centro del collider en mundo.
pub fn center(s: &LogShot) -> (f32, f32) {
    (s.x + SHOT_OFF, s.y)
}
