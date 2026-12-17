//! Spread (WeaponSpread.fireBasic). Cinco balas: central + dos pares a +-15 y +-30 grados.
//! WeaponProperties.LevelWeaponSpreadshot.Basic: damage 1.24, speed 2250, distance 375.
use super::{Shot, ShotPool};
use crate::math::{cosf, sinf};

pub const DAMAGE: f32 = 1.24;
pub const SPEED: f32 = 2250.0;
pub const DISTANCE: f32 = 375.0;
const SPEED_MUL: [f32; 2] = [0.5, 0.75];

fn shot(x: f32, y: f32, ang_deg: f32, speed: f32, dist: f32, large: bool) -> Shot {
    let a = ang_deg.to_radians();
    Shot {
        active: true,
        x,
        y,
        vx: cosf(a) * speed,
        vy: sinf(a) * speed,
        destroy_distance: dist,
        damage: DAMAGE,
        large,
        radius: 24.0,
        ..Shot::default()
    }
}

/// `aim_deg`: rotacion de weaponManager.GetBulletRotation() (0 = derecha).
/// Mismo orden de creacion que el C#: (+15,-15) chicas, (+30,-30) grandes; la central mantiene Large = true por defecto en animator_spread_basic.
pub fn fire_basic(pool: &mut ShotPool, x: f32, y: f32, aim_deg: f32) {
    for i in 0..2 {
        let off = 15.0 * (i + 1) as f32;
        let speed = SPEED * SPEED_MUL[i];
        let dist = DISTANCE - 20.0 * (i + 1) as f32;
        pool.spawn(shot(x, y, aim_deg + off, speed, dist, i == 1));
        pool.spawn(shot(x, y, aim_deg - off, speed, dist, i == 1));
    }
    pool.spawn(shot(x, y, aim_deg, SPEED, DISTANCE, true));
}
