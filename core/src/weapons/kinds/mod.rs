//! Armas de tierra del juego base (sin DLC), solo logica Rust. Se conectan a GameState en weapons/loadout.rs
//! (arma primaria/secundaria en GameState.weapon_*; estado de proyectiles en GameState.weapons).
//! Referencia: AbstractLevelWeapon.cs (fireWeapon_cr) y WeaponProperties.cs.

pub mod boomerang;
pub mod boomerang_ex;
pub mod bouncer;
pub mod bouncer_ex;
pub mod charge;
pub mod charge_ex;
pub mod homing;
pub mod homing_ex;
pub mod spread;
pub mod spread_ex;
pub mod urandom;

/// Weapon.cs (solo armas de tierra del juego base).
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
#[repr(u8)]
pub enum WeaponId {
    Peashot = 0,
    Spread = 1,
    Homing = 2,  // Chaser
    Bouncer = 3, // Lobber
    Charge = 4,
    Boomerang = 5, // Roundabout
}

impl WeaponId {
    /// `rapidFireRate` de cada WeaponX.cs (WeaponProperties.LevelWeaponX.Basic).
    pub const fn fire_rate(self) -> f32 {
        match self {
            WeaponId::Peashot => 0.11,
            WeaponId::Spread => 0.13,
            WeaponId::Homing => 0.15,
            WeaponId::Bouncer => 0.33,
            WeaponId::Charge => 0.25,
            WeaponId::Boomerang => 0.25,
        }
    }
}

/// Proyectil basico generico (BasicProjectile.cs): se mueve en linea recta y muere al recorrer
/// `destroy_distance` desde donde nacio (AbstractProjectile.DestroyDistance, 3000 por defecto).
#[derive(Clone, Copy, Default, Debug)]
pub struct Shot {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub start_x: f32,
    pub start_y: f32,
    pub destroy_distance: f32,
    pub damage: f32,
    pub large: bool, // Animator "Large" (spread exterior)
    /// Radio del CircleCollider2D del prefab (choque con el jefe).
    pub radius: f32,
    /// DamageSource.Ex (no carga la barra de super).
    pub ex: bool,
    /// WeaponCharge (cargado y agachado): CollisionDeath.Ground = false.
    pub ignore_ground: bool,
}

pub const MAX_SHOTS: usize = 64;

pub struct ShotPool {
    pub shots: [Shot; MAX_SHOTS],
}

impl ShotPool {
    pub const fn new() -> Self {
        ShotPool {
            shots: [Shot {
                active: false,
                x: 0.0,
                y: 0.0,
                vx: 0.0,
                vy: 0.0,
                start_x: 0.0,
                start_y: 0.0,
                destroy_distance: 0.0,
                damage: 0.0,
                large: false,
                radius: 0.0,
                ex: false,
                ignore_ground: false,
            }; MAX_SHOTS],
        }
    }

    pub fn spawn(&mut self, s: Shot) -> bool {
        for slot in &mut self.shots {
            if !slot.active {
                *slot = Shot { active: true, start_x: s.x, start_y: s.y, ..s };
                return true;
            }
        }
        false
    }

    /// BasicProjectile.Move + chequeo de DestroyDistance de AbstractProjectile.FixedUpdate.
    /// Expired slots keep their final pose until effects are emitted.
    pub fn update(&mut self, dt: f32) -> [u32; 2] {
        const _: () = assert!(MAX_SHOTS <= 64);
        let mut expired = [0; 2];
        for (i, s) in self.shots.iter_mut().enumerate() {
            if !s.active {
                continue;
            }
            let dx = s.x - s.start_x;
            let dy = s.y - s.start_y;
            if s.destroy_distance > 0.0 && crate::math::sqrtf(dx * dx + dy * dy) >= s.destroy_distance {
                s.active = false;
                expired[i / 32] |= 1 << (i % 32);
                continue;
            }
            s.x += s.vx * dt;
            s.y += s.vy * dt;
        }
        expired
    }
}

/// Temporizador de fireWeapon_cr (modo Basic, armas no cargadas): `t` empieza en 1000, sube solo
/// mientras t < rapidFireRate; al disparar vuelve a 0. No avanza durante el dash.
#[derive(Clone, Copy, Debug)]
pub struct FireTimer {
    pub t: f32,
}

impl FireTimer {
    pub const fn new() -> Self {
        FireTimer { t: 1000.0 }
    }

    /// Parte de fireWeapon_cr que corre en todo cuadro sin pausa (aunque el jugador este en un EX, golpeado o
    /// en el aire): `t += FixedDelta` mientras t < rapidFireRate (salvo en dash). Devuelve true si ya puede
    /// disparar este cuadro.
    pub fn tick(&mut self, weapon: WeaponId, dashing: bool, dt: f32) -> bool {
        if dashing {
            return false;
        }
        if self.t < weapon.fire_rate() {
            self.t += dt;
            false
        } else {
            true
        }
    }

    /// Un FixedUpdate. Devuelve true si este cuadro dispara (solo pruebas).
    #[cfg(test)]
    pub fn step(&mut self, weapon: WeaponId, firing: bool, dashing: bool, dt: f32) -> bool {
        if dashing {
            return false;
        }
        if self.t < weapon.fire_rate() {
            self.t += dt;
            false
        } else if firing {
            self.t = 0.0;
            true
        } else {
            false
        }
    }
}

#[cfg(test)]
mod tests;
