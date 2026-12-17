//! Chaser (WeaponHoming + WeaponHomingProjectile, estado Homing). Solo disparo basico.
//! WeaponProperties.LevelWeaponHoming.Basic: speed 1000 (+-100), damage 2.85, angleVariation 5,
//! rotationSpeed 0..500 en 0.4 s, maxHomingTime 2.5, fireRate 0.15.
use super::urandom;
use crate::math::{atan2f, cosf, sinf};

pub const DAMAGE: f32 = 2.85;
pub const SPEED: f32 = 1000.0;
pub const SPEED_VAR: f32 = 100.0;
pub const ANGLE_VAR: f32 = 5.0;
pub const ROT_MIN: f32 = 0.0;
pub const ROT_MAX: f32 = 500.0;
pub const TIME_BEFORE_EASE: f32 = 0.0;
pub const ROT_EASE_TIME: f32 = 0.4;
pub const MAX_HOMING_TIME: f32 = 2.5;

#[derive(Clone, Copy, Default, Debug)]
pub struct HomingShot {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    pub rotation: f32, // grados
    pub speed: f32,
    pub t: f32,
    pub target: i8, // indice en el arreglo de objetivos del cuadro, -1 = ninguno
    /// transform.SetScale(0.8, 0.8) (Random.Range(0, 4) == 0): el collider tambien se encoge.
    pub small: bool,
}

/// findBestTarget: el objetivo mas cercano al punto que la bala alcanzaria tras
/// speed * (timeBeforeEase + easeTime * 0.75) en su direccion inicial.
/// `targets`: (id estable, x, y) de los colliders enemigos visibles; devuelve el id elegido (-1 = ninguno).
fn best_target(x: f32, y: f32, rot: f32, speed: f32, targets: &[(i8, f32, f32)]) -> i8 {
    let lead = speed * (TIME_BEFORE_EASE + ROT_EASE_TIME * 0.75);
    let r = rot.to_radians();
    let (px, py) = (x + cosf(r) * lead, y + sinf(r) * lead);
    let mut best = -1i8;
    let mut bd = f32::MAX;
    for &(id, tx, ty) in targets {
        let d = (px - tx) * (px - tx) + (py - ty) * (py - ty);
        if d < bd {
            bd = d;
            best = id;
        }
    }
    best
}

/// WeaponHoming.fireBasic. `targets`: centros de los colliders enemigos visibles en este cuadro.
/// Orden de UnityEngine.Random: Create (2 RandomBool del trail), angulo, velocidad, Range(0, 4) de la escala y
/// RandomBool del flip (solo visual, pero gasta su valor).
pub fn fire_basic(x: f32, y: f32, aim_deg: f32, targets: &[(i8, f32, f32)], rng: &mut [u32; 4]) -> HomingShot {
    urandom::random_bool(rng);
    urandom::random_bool(rng);
    let rotation = aim_deg + urandom::range_f(rng, -ANGLE_VAR, ANGLE_VAR);
    let speed = SPEED + urandom::range_f(rng, -SPEED_VAR, SPEED_VAR);
    let small = urandom::range_i(rng, 0, 4) == 0;
    urandom::random_bool(rng);
    let target = best_target(x, y, rotation, speed, targets);
    HomingShot { active: true, x, y, rotation, speed, t: 0.0, target, small }
}

/// UpdateHoming. Si el objetivo (por id) ya no esta activo, la bala sigue recta.
pub fn update(s: &mut HomingShot, targets: &[(i8, f32, f32)], dt: f32) {
    if !s.active {
        return;
    }
    s.t += dt;
    let tgt = if s.target >= 0 { targets.iter().find(|t| t.0 == s.target) } else { None };
    if let Some(&(_, tx, ty)) = tgt
        && s.t < MAX_HOMING_TIME
    {
        let mut want = atan2f(ty - s.y, tx - s.x).to_degrees();
        while want > s.rotation + 180.0 {
            want -= 360.0;
        }
        while want < s.rotation - 180.0 {
            want += 360.0;
        }
        let rs = if s.t > TIME_BEFORE_EASE + ROT_EASE_TIME {
            ROT_MAX
        } else if s.t > TIME_BEFORE_EASE {
            ROT_MIN + (ROT_MAX - ROT_MIN) * ((s.t - TIME_BEFORE_EASE) / ROT_EASE_TIME)
        } else {
            ROT_MIN
        };
        if (want - s.rotation).abs() < rs * dt {
            s.rotation = want;
        } else if want > s.rotation {
            s.rotation += rs * dt;
        } else {
            s.rotation -= rs * dt;
        }
    }
    let r = s.rotation.to_radians();
    s.x += cosf(r) * s.speed * dt;
    s.y += sinf(r) * s.speed * dt;
}
