//! EX de Chaser (WeaponHoming.fireEx + WeaponHomingProjectile con isEx).
//! WeaponProperties.LevelWeaponHoming.Ex: speed 1500, damage 7, spread 90, bulletCount 4, swirlDistance 100,
//! swirlEaseTime 0.75; del basico: rotationSpeed (0, 500), timeBeforeEaseRotationSpeed 0,
//! rotationSpeedEaseTime 0.4, maxHomingTime 2.5. Level_Weapon_Homing_Ex.prefab: destroyPadding 400.
//!
//! - StartSwirling(i): swirlLaunchRotation = rot + (i / 3 - 0.5) * 90, swirlRotation = rot + (i / 3 - 0.5) * 3/4 * 360.
//! - UpdateSwirling: durante swirlEaseTime interpola (easeInOutSine) entre la recta de salida y la orbita de radio
//!   100 alrededor de player.center; luego queda en la orbita (360 * speed / (2 pi 100) grados por segundo).
//! - El EX siguiente llama StopSwirling: pasa a Homing, FindTarget y t = 0.
//! - UpdateHoming: gira hacia el centro del objetivo a rotationSpeed (0 -> 500 en 0.4 s), avanza speed y se
//!   destruye fuera de CalculateContainsBounds(400, 400).
use crate::math::{atan2f, cosf, sinf};

pub const SPEED: f32 = 1500.0;
pub const DAMAGE: f32 = 7.0;
pub const SPREAD: f32 = 90.0;
pub const BULLET_COUNT: usize = 4;
pub const SWIRL_DISTANCE: f32 = 100.0;
pub const SWIRL_EASE_TIME: f32 = 0.75;
pub const ROT_SPEED_MAX: f32 = 500.0;
pub const ROT_SPEED_EASE: f32 = 0.4;
pub const MAX_HOMING_TIME: f32 = 2.5;
pub const DESTROY_PADDING: f32 = 400.0;

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub enum HomingState {
    #[default]
    Swirling,
    Homing,
}

#[derive(Clone, Copy, Default, Debug)]
pub struct HomingEx {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    pub rotation: f32,
    pub state: HomingState,
    pub t: f32,
    pub launch: (f32, f32),
    pub launch_rot: f32,
    pub swirl_rot: f32,
    /// Objetivo elegido por FindTarget (indice en la lista que paso el llamador).
    pub target: Option<usize>,
}

pub fn angle_to_dir(angle: f32) -> (f32, f32) {
    let f = angle * core::f32::consts::PI * 2.0 / 360.0;
    (cosf(f), sinf(f))
}

pub fn dir_to_angle(x: f32, y: f32) -> f32 {
    atan2f(y, x) * 360.0 / (core::f32::consts::PI * 2.0)
}

fn ease_in_out_sine(v: f32) -> f32 {
    -1.0 / 2.0 * (cosf(core::f32::consts::PI * v) - 1.0)
}

/// fireEx: los 4 proyectiles en ExRoot con la rotacion del disparo `aim_deg` (0..360).
pub fn fire_ex(x: f32, y: f32, aim_deg: f32) -> [HomingEx; BULLET_COUNT] {
    let mut out = [HomingEx::default(); BULLET_COUNT];
    for (i, h) in out.iter_mut().enumerate() {
        let k = i as f32 / (BULLET_COUNT as f32 - 1.0) - 0.5;
        let launch_rot = aim_deg + k * SPREAD;
        let swirl_rot = aim_deg + k * ((BULLET_COUNT as f32 - 1.0) / BULLET_COUNT as f32) * 360.0;
        *h = HomingEx {
            active: true,
            x,
            y,
            rotation: launch_rot,
            launch: (x, y),
            launch_rot,
            swirl_rot,
            ..HomingEx::default()
        };
    }
    out
}

/// UpdateSwirling. `center` = player.center.
pub fn step_swirl(h: &mut HomingEx, center: (f32, f32), dt: f32) {
    h.t += dt;
    let d = angle_to_dir(h.launch_rot);
    let a = (h.launch.0 + d.0 * h.t * SPEED, h.launch.1 + d.1 * h.t * SPEED);
    let num = 360.0 * SPEED / (SWIRL_DISTANCE * 2.0 * core::f32::consts::PI);
    h.swirl_rot += num * dt;
    let o = angle_to_dir(h.swirl_rot);
    let v = (center.0 + o.0 * SWIRL_DISTANCE, center.1 + o.1 * SWIRL_DISTANCE);
    if h.t < SWIRL_EASE_TIME {
        let prev = (h.x, h.y);
        let e = ease_in_out_sine(h.t / SWIRL_EASE_TIME);
        h.x = a.0 + (v.0 - a.0) * e;
        h.y = a.1 + (v.1 - a.1) * e;
        h.rotation = dir_to_angle(h.x - prev.0, h.y - prev.1);
    } else {
        h.x = v.0;
        h.y = v.1;
        h.rotation = h.swirl_rot + 90.0;
    }
}

/// StopSwirling + FindTarget/findBestTarget. `targets`: (cx, cy, half_w, half_h) de cada collider enemigo
/// activo; solo cuentan los que la camara contiene con padding = size / 2.
pub fn stop_swirling(h: &mut HomingEx, targets: &[(f32, f32, f32, f32)], cam: (f32, f32, f32)) {
    h.state = HomingState::Homing;
    h.t = 0.0;
    let d = angle_to_dir(h.rotation);
    let k = SPEED * (0.0 + ROT_SPEED_EASE * 0.75);
    let p = (h.x + k * d.0, h.y + k * d.1);
    let mut best = f32::MAX;
    h.target = None;
    for (i, &(cx, cy, hw, hh)) in targets.iter().enumerate() {
        let w = cam.2 * 1.777_777_8 + hw;
        let ht = cam.2 + hh;
        if !(cx >= cam.0 - w && cx < cam.0 + w && cy >= cam.1 - ht && cy < cam.1 + ht) {
            continue;
        }
        let sq = (p.0 - cx) * (p.0 - cx) + (p.1 - cy) * (p.1 - cy);
        if sq < best {
            best = sq;
            h.target = Some(i);
        }
    }
}

/// UpdateHoming. `target_center` = centro actual del objetivo (None si ya no esta activo).
pub fn step_homing(h: &mut HomingEx, target_center: Option<(f32, f32)>, cam: (f32, f32, f32), dt: f32) {
    h.t += dt;
    if let Some((tx, ty)) = target_center
        && h.t < MAX_HOMING_TIME
    {
        let mut num = dir_to_angle(tx - h.x, ty - h.y);
        while num > h.rotation + 180.0 {
            num -= 360.0;
        }
        while num < h.rotation - 180.0 {
            num += 360.0;
        }
        let rs = if h.t > ROT_SPEED_EASE { ROT_SPEED_MAX } else { ROT_SPEED_MAX * (h.t / ROT_SPEED_EASE) };
        if (num - h.rotation).abs() < rs * dt {
            h.rotation = num;
        } else if num > h.rotation {
            h.rotation += rs * dt;
        } else {
            h.rotation -= rs * dt;
        }
    }
    let d = angle_to_dir(h.rotation);
    h.x += d.0 * SPEED * dt;
    h.y += d.1 * SPEED * dt;
    let w = cam.2 * 1.777_777_8 + DESTROY_PADDING;
    let ht = cam.2 + DESTROY_PADDING;
    if !(h.x >= cam.0 - w && h.x < cam.0 + w && h.y >= cam.1 - ht && h.y < cam.1 + ht) {
        h.active = false;
    }
}
