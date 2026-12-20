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

    /// AbstractLevelWeapon.cs:518-525: `t` sigue avanzando aunque el arma este bloqueada (dash, EX, golpe).
    pub fn tick_cooldown(&mut self, dt: f32) {
        if self.t < FIRE_RATE {
            self.t += dt;
            self.charging = false;
        }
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

// anim_charge_full_intro.anim (claves a 0, 1 y 2/24) y anim_charge_full_loop.anim.
// La caja se desplaza en el eje del disparo. La fisica usa la pose anterior
// al avance del Animator del cuadro actual.
pub(crate) fn full_circle_hit(s: &Shot, dt: f32, x: f32, y: f32, radius: f32) -> bool {
    let ux = s.vx / SPEED_FULL;
    let uy = s.vy / SPEED_FULL;
    let age = ((s.x - s.start_x) * ux + (s.y - s.start_y) * uy) / SPEED_FULL - dt;
    let (ox, oy, width, height) = if age >= 0.125 {
        (38.767235, 0.0, 152.40141, 80.0)
    } else {
        let k = (age * 24.0).clamp(0.0, 2.0);
        let smooth = |t: f32| t * t * (3.0 - 2.0 * t);
        let interp = |a: f32, b: f32, c: f32, slope: f32| {
            let m = slope / 24.0;
            if k < 1.0 {
                a + (b - a) * smooth(k) + m * k * k * (k - 1.0)
            } else {
                let t = k - 1.0;
                b + (c - b) * smooth(t) + m * t * (1.0 - t) * (1.0 - t)
            }
        };
        (interp(44.229324, 49.96382, 50.312843, 16.75306),
         interp(-0.0001068, -1.0391693, -2.0782318, -24.9375),
         interp(130.07523, 140.15878, 139.47139, 0.0),
         34.689682 + (69.32524 - 34.689682) * smooth(k * 0.5))
    };
    let (dx, dy) = (x - s.x, y - s.y);
    let a = ((dx * ux + dy * uy - ox).abs() - width * 0.5).max(0.0);
    let b = ((dy * ux - dx * uy - oy).abs() - height * 0.5).max(0.0);
    a * a + b * b <= radius * radius
}
