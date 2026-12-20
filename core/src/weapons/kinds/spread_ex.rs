//! EX de Spread (WeaponSpread.fireEx -> PlayerLevelSpreadEx.Init -> PlayerLevelSpreadExChild).
//! WeaponProperties.LevelWeaponSpreadshot.Ex: damage 4.3, speed 500, childCount 8, radius 100.
//!
//! - Init crea `childCount` BasicProjectile en ExRoot con rotacion `360 / childCount * i` (0, 45, ..., 315).
//!   `childPrefab.transform.AddPositionForward2D(radius)` mueve el *prefab*, no la instancia ya creada, asi que
//!   los hijos nacen todos en ExRoot (Steam veggies 180243 f2394: los 8 en (-206.67, -9.02)).
//! - BasicProjectile.Move (FixedUpdate): position += Direction * Speed * FixedDelta; el cuadro en que nacen
//!   (evento de animacion) no se mueven.
//! - AbstractProjectile.Update: Destroy si ya se renderizo y sale de CalculateContainsBounds(150, 150) de la
//!   camara (orthographicSize 360 -> 1280x720 + 300 de margen). DestroyDistance 3000 nunca llega antes.
use super::{Shot, ShotPool};
use crate::math::{cosf, sinf};

pub const DAMAGE: f32 = 4.3;
pub const SPEED: f32 = 500.0;
pub const CHILD_COUNT: usize = 8;
/// Level_Weapon_Spread_Ex_Child.prefab: CircleCollider2D radius 50.
pub const RADIUS: f32 = 50.0;
/// AbstractProjectile.DestroyDistance por defecto.
pub const DESTROY_DISTANCE: f32 = 3000.0;
/// ContainsPoint(position, new Vector2(150f, _setYPadding = 150f)).
#[cfg(test)]
pub const SCREEN_PADDING: f32 = 150.0;

/// Rotacion (grados) del hijo `i`: `num * i` con `num = 360 / childCount` (division entera en el C#).
pub fn child_rot(i: usize) -> f32 {
    (360 / CHILD_COUNT as i32) as f32 * i as f32
}

/// PlayerLevelSpreadEx.Init: los 8 hijos en orden de creacion (0, 45, ..., 315 grados).
pub fn fire_ex(pool: &mut ShotPool, x: f32, y: f32) {
    for i in 0..CHILD_COUNT {
        let a = child_rot(i).to_radians();
        pool.spawn(Shot {
            active: true,
            x,
            y,
            vx: cosf(a) * SPEED,
            vy: sinf(a) * SPEED,
            destroy_distance: DESTROY_DISTANCE,
            damage: DAMAGE,
            radius: RADIUS,
            ex: true,
            ..Shot::default()
        });
    }
}

/// CalculateContainsBounds(padding).Contains(point): Rect.Contains es [min, max) en ambos ejes.
#[cfg(test)]
pub fn on_screen(x: f32, y: f32, cam_x: f32, cam_y: f32, ortho: f32) -> bool {
    let hw = ortho * 1.777_777_8 + SCREEN_PADDING;
    let hh = ortho + SCREEN_PADDING;
    x >= cam_x - hw && x < cam_x + hw && y >= cam_y - hh && y < cam_y + hh
}

/// Un FixedUpdate (Move) seguido del Update (DestroyDistance y Destroy fuera de pantalla).
#[cfg(test)]
pub fn step_with_flags(pool: &mut ShotPool, dt: f32, cam_x: f32, cam_y: f32, ortho: f32, check_screen: bool) {
    pool.update(dt);
    for s in &mut pool.shots {
        if !s.active {
            continue;
        }
        let dx = s.x - s.start_x;
        let dy = s.y - s.start_y;
        if s.destroy_distance > 0.0 && crate::math::sqrtf(dx * dx + dy * dy) >= s.destroy_distance {
            s.active = false;
        } else if check_screen && !on_screen(s.x, s.y, cam_x, cam_y, ortho) {
            s.active = false;
        }
    }
}

/// Un FixedUpdate (Move) seguido del Update (Destroy fuera de pantalla) con la camara de ese cuadro (arnes).
#[cfg(test)]
#[allow(dead_code)]
pub fn step(pool: &mut ShotPool, dt: f32, cam_x: f32, cam_y: f32, ortho: f32) {
    step_with_flags(pool, dt, cam_x, cam_y, ortho, true);
}
