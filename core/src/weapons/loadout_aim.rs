//! Angulo de la pose de disparo (GetBulletRotation) y blancos del Homing (FindTarget).
use super::loadout::*;
use super::*;

/// UpdateAim (+ GetBulletRotation: agachado dispara al frente). Angulo de Unity en grados.
pub fn pose_angle(aim_x: i8, aim_y: i8, facing: i8, ducking: bool) -> f32 {
    let right = facing >= 0;
    if ducking {
        return if right { 0.0 } else { 180.0 };
    }
    match (aim_y.signum(), aim_x == 0) {
        (1, true) => 90.0,
        (1, false) => {
            if right {
                45.0
            } else {
                135.0
            }
        }
        (-1, true) => -90.0,
        (-1, false) => {
            if right {
                -45.0
            } else {
                -135.0
            }
        }
        _ => {
            if right {
                0.0
            } else {
                180.0
            }
        }
    }
}

pub const MAX_TARGETS: usize = 1 + MAX_ENEMY_BULLETS;

/// findBestTarget: centros de los colliders de DamageReceiver.Type.Enemy que la camara contiene con padding
/// bounds.size / 2. Id estable: 0 jefe, 1 + i la mini zanahoria del espacio i de enemy_bullets (CarrotHitbox).
pub(super) fn homing_targets(state: &GameState) -> ([(i8, f32, f32); MAX_TARGETS], usize) {
    let mut out = [(0i8, 0.0f32, 0.0f32); MAX_TARGETS];
    let mut n = 0;
    if boss_hitbox_active(state) {
        out[0] = (0, state.enemy.x, state.enemy.y);
        n = 1;
    }
    let (cx, cy) = ws_ref(state).cam_bounds;
    for (i, eb) in state.enemy_bullets.iter().enumerate() {
        if eb.active && crate::levels::veggies::carrot_minis::collider_on(eb) {
            // bounds de la caja 150x70 * escala / 2 rotada con el proyectil
            let sp = crate::math::sqrtf(eb.vx * eb.vx + eb.vy * eb.vy).max(1e-6);
            let (c, s) = ((eb.vx / sp).abs(), (eb.vy / sp).abs());
            let k = super::mini_scale(i) * 0.5;
            let (hw, hh) = ((150.0 * c + 70.0 * s) * k / 2.0, (150.0 * s + 70.0 * c) * k / 2.0);
            let inside = (eb.x - cx).abs() <= 640.0 + hw && (eb.y - cy).abs() <= 360.0 + hh;
            if inside {
                out[n] = (1 + i as i8, eb.x, eb.y);
                n += 1;
            }
        }
    }
    if state.veggies.radish.active && !state.veggies.radish.dead && n < MAX_TARGETS {
        let (rcx, rcy, rhw, rhh) = radish_hurtbox(&state.veggies.radish);
        if (rcx - cx).abs() <= 640.0 + rhw && (rcy - cy).abs() <= 360.0 + rhh {
            out[n] = (100, rcx, rcy);
            n += 1;
        }
    }
    (out, n)
}
