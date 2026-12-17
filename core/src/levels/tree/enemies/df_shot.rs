//! TreePlatformingLevelDragonflyProjectile (BasicProjectile, prefab DragonflyProjectile): lo disparan la libelula (a
//! un mosquito, 750 px/s) y los mosquitos de Gameplay al pisarlos (hacia arriba desde 500 px por debajo). Se mueve en
//! FixedUpdate; AbstractProjectile.Update lo destruye a los 10 s, a 3000 px de donde empezo (DestroyDistance) o al
//! salir de la camara (padding 150) despues de haberse visto. CircleCollider2D trigger r 45 con escala 1.25; dana al
//! jugador sin morir (CollisionDeath todo apagado) y apaga al mosquito que toca (Mosquito.OnCollisionEnemyProjectile).

use super::super::camera::Cam;
use super::util::cam_contains;

/// Proyectiles vivos a la vez (uno cada ~3 s de la libelula, uno por mosquito pisado).
pub const DF_SHOTS: usize = 4;
pub const SHOT_R: f32 = 45.0 * 1.25;
const LIFETIME: f32 = 10.0;
const DESTROY_DISTANCE: f32 = 3000.0;

const S_ACTIVE: u8 = 1;
const S_RENDERED: u8 = 2;
/// Ya paso su primer Update (startPosition fijado).
const S_STARTED: u8 = 4;

#[derive(Clone, Copy, Default)]
pub struct DfShot {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub life: f32,
    /// Pasos de FixedUpdate desde startPosition (su distancia es steps * velocidad * FixedDelta).
    pub steps: u16,
    pub flags: u8,
}

impl DfShot {
    pub fn active(&self) -> bool {
        self.flags & S_ACTIVE != 0
    }
}

/// BasicProjectile.Create(pos, angulo en grados, velocidad) en el primer hueco libre.
pub fn spawn(shots: &mut [DfShot; DF_SHOTS], x: f32, y: f32, angle: f32, speed: f32) {
    let a = angle * (core::f32::consts::PI / 180.0);
    if let Some(s) = shots.iter_mut().find(|s| !s.active()) {
        *s = DfShot {
            x,
            y,
            vx: crate::math::cosf(a) * speed,
            vy: crate::math::sinf(a) * speed,
            life: 0.0,
            steps: 0,
            flags: S_ACTIVE,
        };
    }
}

/// FixedUpdate -> Move().
pub fn fixed(shots: &mut [DfShot; DF_SHOTS], fdt: f32) {
    for s in shots.iter_mut().filter(|s| s.active()) {
        s.x += s.vx * fdt;
        s.y += s.vy * fdt;
        if s.flags & S_STARTED != 0 {
            s.steps = s.steps.saturating_add(1);
        }
    }
}

/// AbstractProjectile.Update: distancia, vida y salida de pantalla.
pub fn update(shots: &mut [DfShot; DF_SHOTS], cam: &Cam, dt: f32) {
    for s in shots.iter_mut().filter(|s| s.active()) {
        s.flags |= S_STARTED;
        let moved = s.steps as f32 * crate::math::sqrtf(s.vx * s.vx + s.vy * s.vy) / 60.0;
        if moved >= DESTROY_DISTANCE || s.life >= LIFETIME {
            s.flags = 0;
            continue;
        }
        s.life += dt;
        let on = cam_contains(cam, (s.x, s.y), (150.0, 150.0));
        if s.flags & S_RENDERED != 0 && !on {
            s.flags = 0;
            continue;
        }
        if on {
            s.flags |= S_RENDERED;
        }
    }
}

/// El circulo del proyectil `s` toca la caja (centro x, y, medio ancho, medio alto).
pub fn touches(s: &DfShot, b: (f32, f32, f32, f32)) -> bool {
    let (nx, ny) = (s.x.clamp(b.0 - b.2, b.0 + b.2), s.y.clamp(b.1 - b.3, b.1 + b.3));
    (s.x - nx) * (s.x - nx) + (s.y - ny) * (s.y - ny) <= SHOT_R * SHOT_R
}
