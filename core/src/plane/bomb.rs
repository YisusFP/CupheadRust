//! Bomba del avion: PlaneWeaponBombProjectile, PlaneWeaponBombExplosion y PlaneWeaponBombExProjectile
//! (WeaponProperties.PlaneWeaponBomb). Solo movimiento y vida; las colisiones las resuelve el nivel.
use super::peashot::{DESTROY_DISTANCE, DESTROY_LIFETIME};
use crate::math::{atan2f, cosf, sinf};

const DEG: f32 = core::f32::consts::PI / 180.0;

// WeaponProperties.PlaneWeaponBomb.Basic
pub const BOMB_DAMAGE: f32 = 11.5;
pub const BOMB_SPEED: f32 = 1200.0;
pub const BOMB_GRAVITY: f32 = 4500.0;
pub const BOMB_RATE: f32 = 0.6;
pub const BOMB_SIZE_EXPLOSION: f32 = 1.0;
/// Plane_Weapon_Bomb_Basic.prefab: BoxCollider2D 44.15x23.9 sin offset.
pub const BOMB_BOX: (f32, f32) = (22.075, 11.95);
/// Plane_Weapon_Bomb_Explosion.prefab: CircleCollider2D radio 60; anim_weapon_bomb_explosion
/// apaga el collider en 0.41666666 s y OnEffectComplete llega en 0.5416667 s.
pub const BOOM_RADIUS: f32 = 60.0;
pub const BOOM_COLLIDER_TIME: f32 = 0.416_666_66;
pub const BOOM_LIFE: f32 = 0.541_666_7;
/// Radio real en cada cuadro desde que estalla: el clip lo agranda. Medido en `trace_robot_20261221_{232745,232817}_av`
/// (72.4 al 2, 96.7 al 5, 117.6 al 11 y 130 desde el 22); los cuadros que faltaban, interpolados.
#[rustfmt::skip]
const BOOM_GROWN: [u8; 26] = [
    60, 64, 72, 82, 90, 97, 102, 106, 109, 112, 115, 118, 120, 122, 124, 125, 127, 128, 129, 129, 130, 130, 130, 130,
    130, 130,
];

// WeaponProperties.PlaneWeaponBomb.Ex
pub const BEX_DAMAGE: f32 = 6.0;
pub const BEX_SPEED: f32 = 700.0;
pub const BEX_ANGLES: [f32; 2] = [180.0, 170.0];
pub const BEX_COUNTS: [usize; 2] = [6, 3];
pub const BEX_ROT_SPEED: (f32, f32) = (0.0, 250.0);
pub const BEX_TIME_BEFORE_EASE: f32 = 0.0;
pub const BEX_EASE_TIME: f32 = 1.0;
/// PlaneWeaponBombExProjectile usa WeaponProperties.LevelWeaponHoming.Basic.maxHomingTime.
pub const BEX_MAX_HOMING_TIME: f32 = 2.5;
/// Espera entre oleadas en PlaneWeaponBomb.ex_cr.
pub const BEX_WAVE_DELAY: f32 = 0.1;
/// Plane_Weapon_Bomb_Ex.prefab: BoxCollider2D 43.04x38.97 con offset (0.70, -0.60); destroyPadding 100.
pub const BEX_BOX: (f32, f32, f32, f32) = (0.698_478_7, -0.602_844_24, 21.521_065, 19.486_084);
pub const BEX_DESTROY_PADDING: f32 = 100.0;

#[derive(Clone, Copy, Debug, Default)]
pub struct BombShot {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub start_x: f32,
    pub start_y: f32,
    pub life: f32,
    pub active: bool,
}

impl BombShot {
    /// PlaneWeaponBomb.fireBasic: velocidad speed * AngleToDirection(0) (no dispara hacia arriba).
    pub fn spawn(x: f32, y: f32) -> Self {
        BombShot { x, y, vx: BOMB_SPEED, vy: 0.0, start_x: x, start_y: y, life: 0.0, active: true }
    }

    /// PlaneWeaponBombProjectile.FixedUpdate (shootsUp = false) + AbstractProjectile.Update.
    pub fn step(&mut self, dt: f32) {
        self.vy -= BOMB_GRAVITY * dt;
        self.x += self.vx * dt;
        self.y += self.vy * dt;
        let (dx, dy) = (self.x - self.start_x, self.y - self.start_y);
        if dx * dx + dy * dy >= DESTROY_DISTANCE * DESTROY_DISTANCE || self.life >= DESTROY_LIFETIME {
            self.active = false;
        }
        self.life += dt;
    }
}

/// PlaneWeaponBombExplosion: daña a cada receptor una vez al entrar (fase Enter).
#[derive(Clone, Copy, Debug, Default)]
pub struct Boom {
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// Receptores ya golpeados (bit = id).
    pub hit: u64,
    pub active: bool,
}

impl Boom {
    pub fn collider_on(&self) -> bool {
        self.active && self.t < BOOM_COLLIDER_TIME
    }

    /// Radio con el crecimiento del clip. El primer contacto se mira un cuadro despues de estallar.
    pub fn grown_radius(&self) -> f32 {
        BOOM_GROWN[((self.t * 60.0 + 1.5) as usize).min(BOOM_GROWN.len() - 1)] as f32
    }

    pub fn step(&mut self, dt: f32) {
        self.t += dt;
        if self.t >= BOOM_LIFE {
            self.active = false;
        }
    }
}

#[derive(Clone, Copy, Debug, Default)]
pub struct BombExShot {
    pub x: f32,
    pub y: f32,
    /// Grados (transform.eulerAngles.z).
    pub rotation: f32,
    pub t: f32,
    /// Id del objetivo elegido por FindTarget (None = sin objetivo).
    pub target: Option<u8>,
    /// Recien creado: el nivel debe llamar a FindTarget.
    pub needs_target: bool,
    pub active: bool,
}

/// MathUtils.AngleToDirection (grados).
pub fn angle_dir(deg: f32) -> (f32, f32) {
    (cosf(deg * DEG), sinf(deg * DEG))
}

impl BombExShot {
    pub fn spawn(x: f32, y: f32, rotation: f32) -> Self {
        BombExShot { x, y, rotation, t: 0.0, target: None, needs_target: true, active: true }
    }

    /// Punto que usa FindTarget: pos + speed * (timeBeforeEase + easeTime * 0.75) * dir.
    pub fn aim_point(&self) -> (f32, f32) {
        let (dx, dy) = angle_dir(self.rotation);
        let k = BEX_SPEED * (BEX_TIME_BEFORE_EASE + BEX_EASE_TIME * 0.75);
        (self.x + k * dx, self.y + k * dy)
    }

    /// FixedUpdate: gira hacia el centro del objetivo (si sigue activo y t < maxHomingTime),
    /// avanza y muere fuera de la camara + destroyPadding. `target_pos` = bounds.center actual.
    pub fn step(&mut self, target_pos: Option<(f32, f32)>, dt: f32) {
        self.t += dt;
        if let Some((tx, ty)) = target_pos
            && self.t < BEX_MAX_HOMING_TIME
        {
            let mut a = atan2f(ty - self.y, tx - self.x) / DEG;
            while a > self.rotation + 180.0 {
                a -= 360.0;
            }
            while a < self.rotation - 180.0 {
                a += 360.0;
            }
            let (lo, hi) = BEX_ROT_SPEED;
            let speed = if self.t > BEX_TIME_BEFORE_EASE + BEX_EASE_TIME {
                hi
            } else if self.t > BEX_TIME_BEFORE_EASE {
                lo + (hi - lo) * ((self.t - BEX_TIME_BEFORE_EASE) / BEX_EASE_TIME)
            } else {
                lo
            };
            if (a - self.rotation).abs() < speed * dt {
                self.rotation = a;
            } else if a > self.rotation {
                self.rotation += speed * dt;
            } else {
                self.rotation -= speed * dt;
            }
        }
        let (dx, dy) = angle_dir(self.rotation);
        self.x += dx * BEX_SPEED * dt;
        self.y += dy * BEX_SPEED * dt;
        let (cam, pad) = (super::motor::SCREEN_BOUNDS, BEX_DESTROY_PADDING);
        if self.x < cam.left - pad
            || self.x > cam.right + pad
            || self.y < cam.ground - pad
            || self.y > cam.ceiling + pad
        {
            self.active = false;
        }
    }

    /// Caja girada del collider: (centro x, centro y, semiancho, semialto, angulo en radianes).
    pub fn obb(&self) -> (f32, f32, f32, f32, f32) {
        let a = self.rotation * DEG;
        let (c, s) = (cosf(a), sinf(a));
        let (ox, oy, hw, hh) = BEX_BOX;
        (self.x + ox * c - oy * s, self.y + ox * s + oy * c, hw, hh, a)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    const DT: f32 = 1.0 / 60.0;

    #[test]
    fn bomb_falls_with_gravity_and_explosion_collider_window() {
        let mut b = BombShot::spawn(0.0, 0.0);
        b.step(DT);
        assert!((b.vy + BOMB_GRAVITY * DT).abs() < 1e-3);
        assert!((b.x - BOMB_SPEED * DT).abs() < 1e-3 && b.y < 0.0);
        let mut boom = Boom { active: true, ..Default::default() };
        let mut on = 0;
        while boom.active {
            if boom.collider_on() {
                on += 1;
            }
            boom.step(DT);
        }
        assert_eq!(on, 25, "0.4167 s de collider a 60 Hz");
    }

    #[test]
    fn bomb_ex_homes_with_eased_rotation_speed_and_dies_off_camera() {
        // Recto hacia abajo (-90), objetivo a la derecha: gira poco al principio (rotationSpeed 0 -> 250).
        let mut b = BombExShot::spawn(0.0, 0.0, -90.0);
        b.step(Some((500.0, 0.0)), DT);
        assert!(b.rotation > -90.0 && b.rotation < -89.9, "rot={}", b.rotation);
        for _ in 0..120 {
            b.step(Some((5000.0, b.y)), DT);
        }
        assert!(b.rotation.abs() < 1.0, "acaba mirando al objetivo: {}", b.rotation);
        let mut far = BombExShot::spawn(735.0, 0.0, 0.0);
        far.step(None, DT);
        assert!(!far.active);
        let (ax, ay) = BombExShot::spawn(0.0, 0.0, 0.0).aim_point();
        assert!((ax - 525.0).abs() < 1e-3 && ay.abs() < 1e-3);
    }
}
