//! Charge (WeaponCharge + chargeFireWeapon_cr). Maquina de carga y disparo basico.
//! WeaponProperties.LevelWeaponCharge.Basic: fireRate 0.25, baseDamage 6, speed 1050,
//! speedStateTwo 1300, timeStateThree 1, damageStateThree 46.
use super::Shot;
use crate::math::{cosf, sinf};

pub const FIRE_RATE: f32 = 0.25;
pub const BASE_DAMAGE: f32 = 6.0;
pub const SPEED: f32 = 1050.0;
pub const SPEED_FULL: f32 = 1300.0;
pub const TIME_FULL: f32 = 1.0;
pub const DAMAGE_FULL: f32 = 46.0;

#[derive(Clone, Copy, Debug)]
pub struct ChargeState {
    pub t: f32,
    pub charging: bool,
    pub already_held: bool,
    pub already_released: bool,
    pub effect_on: bool, // chargeEffect != null
    pub time_charged: f32,
    pub fully_charged: bool,
}

impl ChargeState {
    pub const fn new() -> Self {
        ChargeState {
            t: 1000.0,
            charging: false,
            already_held: false,
            already_released: false,
            effect_on: false,
            time_charged: 0.0,
            fully_charged: false,
        }
    }

    fn start_charging(&mut self) {
        self.effect_on = true;
        self.time_charged = 0.0;
    }

    fn stop_charging(&mut self) {
        if self.effect_on {
            self.effect_on = false;
            self.time_charged = 0.0;
        }
    }

    /// WeaponCharge.FixedUpdate (se corre antes de la coroutine en el mismo cuadro).
    fn tick_effect(&mut self, dt: f32) {
        if !self.effect_on {
            self.fully_charged = false;
            return;
        }
        self.time_charged += dt;
        self.fully_charged = self.time_charged > TIME_FULL;
    }

    /// Un cuadro. `firing` = boton sostenido; `blocked` = dash, golpe o EX/Super.
    /// Devuelve Some(full) si dispara este cuadro.
    pub fn step(&mut self, firing: bool, blocked: bool, dt: f32) -> Option<bool> {
        self.tick_effect(dt);
        if firing {
            self.already_held = true;
        } else if self.already_held {
            self.already_released = true;
        }
        if self.t < FIRE_RATE {
            self.t += dt;
            self.charging = false;
            None
        } else if firing && !blocked && !self.already_released {
            if !self.charging {
                self.start_charging();
            }
            self.charging = true;
            None
        } else if self.charging || self.already_released {
            self.charging = false;
            self.already_released = false;
            self.already_held = false;
            let full = self.fully_charged;
            self.effect_on = false;
            self.time_charged = 0.0;
            self.t = 0.0;
            Some(full)
        } else {
            self.stop_charging();
            None
        }
    }
}

/// WeaponCharge.fireBasic: bala recta; cargada = 46 de dano a 1300.
pub fn fire_basic(x: f32, y: f32, aim_deg: f32, full: bool) -> Shot {
    let r = aim_deg.to_radians();
    let sp = if full { SPEED_FULL } else { SPEED };
    Shot {
        active: true,
        x,
        y,
        vx: cosf(r) * sp,
        vy: sinf(r) * sp,
        destroy_distance: 3000.0,
        damage: if full { DAMAGE_FULL } else { BASE_DAMAGE },
        large: full,
        // Level_Weapon_Charge_Basic.prefab: BoxCollider2D 62.4 x 19 (se aproxima con un circulo de media altura)
        radius: 9.5,
        ..Shot::default()
    }
}
