//! EX de Charge (WeaponCharge.fireEx + WeaponChargeExBurst).
//! - Nace en ExRoot + 125 * AngleToDirection(rot) (WeaponChargeExBurst.Offset) y no se mueve.
//! - WeaponProperties.LevelWeaponCharge.Ex: damage 26 (radius 300 no se usa en el C#).
//! - Player_Weapon_Charge_Ex_Burst.prefab: CircleCollider2D radius 119.67706, offset (-14.05, 0).
//! - animator_weapon_charge_ex.anim: evento OnEffectComplete a 0.625 s -> Destroy. El Animator avanza ya
//!   en el cuadro en que nace (Steam veggies 180552: 37 filas por rafaga, f4644-4680 y f5511-5547).
use crate::math::{cosf, sinf};

pub const OFFSET: f32 = 125.0;
pub const DAMAGE: f32 = 26.0;
pub const RADIUS: f32 = 119.67706;
pub const COLLIDER_OFFSET_X: f32 = -14.047562;
pub const EFFECT_COMPLETE: f32 = 0.625;

#[derive(Clone, Copy, Default, Debug)]
pub struct ChargeExBurst {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    /// Tiempo del Animator.
    pub t: f32,
}

pub fn fire_ex(x: f32, y: f32, aim_deg: f32) -> ChargeExBurst {
    let r = aim_deg * core::f32::consts::PI * 2.0 / 360.0;
    ChargeExBurst { active: true, x: x + OFFSET * cosf(r), y: y + OFFSET * sinf(r), t: 0.0 }
}

/// Un Update del Animator; se llama tambien en el cuadro en que nace.
pub fn step(b: &mut ChargeExBurst, dt: f32) {
    if !b.active {
        return;
    }
    b.t += dt;
    if b.t >= EFFECT_COMPLETE {
        b.active = false;
    }
}
