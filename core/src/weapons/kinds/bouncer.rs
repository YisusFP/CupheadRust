//! Lobber (WeaponBouncer + WeaponBouncerProjectile), disparo basico.
//! WeaponProperties.LevelWeaponBouncer.Basic: launchSpeed 1200, gravity 3600, bounceRatio 1.3,
//! bounceSpeedDampening 800, straightExtraAngle 22.5, diagonalUp 0, diagonalDown 10,
//! damage 11.6, fireRate 0.33, numBounces 2.
use crate::math::{cosf, sinf, sqrtf};

pub const LAUNCH_SPEED: f32 = 1200.0;
pub const GRAVITY: f32 = 3600.0;
pub const BOUNCE_RATIO: f32 = 1.3;
pub const BOUNCE_DAMPENING: f32 = 800.0;
pub const STRAIGHT_EXTRA: f32 = 22.5;
pub const DIAG_UP_EXTRA: f32 = 0.0;
pub const DIAG_DOWN_EXTRA: f32 = 10.0;
pub const DAMAGE: f32 = 11.6;
pub const NUM_BOUNCES: u8 = 2;
const BOUNCE_FREEZE: f32 = 1.0 / 24.0;

#[derive(Clone, Copy, Default, Debug)]
pub struct BouncerShot {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub freeze: f32,
    pub bounces: u8,
    pub first_update: bool,
}

/// getAdjustedAngle (angulo en grados de Unity, 0..360).
pub fn adjusted_angle(angle: f32) -> f32 {
    let a = crate::math::wrap_degrees(angle);
    // a esta normalizado y es no negativo. Evita redondear dos veces cerca de 0.5.
    let base = crate::math::floorf(a);
    match base as i32 + (a - base >= 0.5) as i32 {
        0 => a + STRAIGHT_EXTRA,
        45 => a + DIAG_UP_EXTRA,
        135 => a - DIAG_UP_EXTRA,
        180 => a - STRAIGHT_EXTRA,
        225 => a - DIAG_DOWN_EXTRA,
        315 => a + DIAG_DOWN_EXTRA,
        _ => a,
    }
}

pub fn fire_basic(x: f32, y: f32, aim_deg: f32) -> BouncerShot {
    let r = adjusted_angle(aim_deg).to_radians();
    BouncerShot {
        active: true,
        x,
        y,
        vx: cosf(r) * LAUNCH_SPEED,
        vy: sinf(r) * LAUNCH_SPEED,
        freeze: 0.0,
        bounces: 0,
        first_update: true,
    }
}

/// FixedUpdate + UpdateInAir + HitGround contra un suelo plano en `ground_y`.
/// En el primer cuadro, si sale hacia abajo no se mueve (firstUpdateNew).
pub fn update(s: &mut BouncerShot, ground_y: f32, dt: f32) {
    if !s.active {
        return;
    }
    if s.first_update {
        s.first_update = false;
        if s.vy < 0.0 {
            // No se mueve, pero si nace tocando el suelo el choque llega igual (Steam 180552 f1867: nace en y -242.28
            // hacia abajo y se queda quieto el congelamiento del rebote).
            // Estricto: el suelo de Rust es -250 exacto y Steam -249.9969 (180552 f2089 nace a ras sin chocar).
            if s.y < ground_y {
                hit_ground(s);
            }
            return;
        }
    }
    if s.freeze > 0.0 {
        s.freeze -= dt;
        s.x += s.vx * dt;
    } else {
        s.vy -= GRAVITY * dt;
        s.x += s.vx * dt;
        s.y += s.vy * dt;
    }
    if s.y <= ground_y && s.vy < 0.0 {
        hit_ground(s);
    }
}

pub fn hit_ground(s: &mut BouncerShot) {
    let mag = sqrtf(s.vx * s.vx + s.vy * s.vy);
    let n = mag * BOUNCE_RATIO - BOUNCE_DAMPENING;
    if n <= 0.0 || s.bounces >= NUM_BOUNCES {
        s.active = false;
        return;
    }
    s.vx = s.vx / mag * n;
    s.vy = -(s.vy / mag * n);
    s.bounces += 1;
    s.freeze = BOUNCE_FREEZE;
}
