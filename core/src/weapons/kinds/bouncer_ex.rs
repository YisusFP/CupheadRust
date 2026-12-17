//! EX de Lobber (WeaponBouncer.fireEx + WeaponBouncerProjectile con isEx).
//! - fireEx usa la fisica del basico: velocity = Basic.launchSpeed (1200) * AngleToDirection(getAdjustedAngle(rot)),
//!   gravity = Basic.gravity (3600). Ex.launchSpeed/gravity (1600/2750) no se leen en el C#.
//! - Ex.damage 28: el impacto lo hace WeaponArcProjectileExplosion, que nace en Die() (objeto aparte).
//! - HitGround con isEx siempre llama Die(): no rebota, explota y Destroy en el mismo cuadro.
//! - Level_Weapon_Bouncer_Ex.prefab: CircleCollider2D radius 40 (toca el suelo con y - 40).
//! - Sin el Destroy fuera de pantalla del basico (`!isEx && ...`).
use super::bouncer::{self, BouncerShot, GRAVITY};

pub const DAMAGE: f32 = 28.0;
pub const RADIUS: f32 = 40.0;

/// Misma salida que el basico (getAdjustedAngle incluido).
pub fn fire_ex(x: f32, y: f32, aim_deg: f32) -> BouncerShot {
    bouncer::fire_basic(x, y, aim_deg)
}

/// FixedUpdate (firstUpdateNew + UpdateInAir) y OnCollisionGround contra el suelo plano `ground_y`.
/// Devuelve true si toco el suelo y explota este cuadro.
pub fn update(s: &mut BouncerShot, ground_y: f32, dt: f32) -> bool {
    if !s.active {
        return false;
    }
    if s.first_update {
        s.first_update = false;
        if s.vy < 0.0 {
            return false;
        }
    }
    s.vy -= GRAVITY * dt;
    s.x += s.vx * dt;
    s.y += s.vy * dt;
    if s.y - RADIUS <= ground_y && s.vy < 0.0 {
        s.active = false;
        return true;
    }
    false
}
