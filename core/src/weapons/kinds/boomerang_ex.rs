//! EX de Roundabout (WeaponBoomerang.fireEx + WeaponBoomerangProjectile.ex_cr con isEx).
//! WeaponProperties.LevelWeaponBoomerang.Ex: speed 1000, damage 5, damageRate 0.2, maxDamage 35,
//! xDistance 400, yDistance 110, hitFreezeTime 0.1. Level_Weapon_Boomerang_Ex.prefab: CircleCollider2D radius 60.
//!
//! - Start: forwardDir = AngleToDirection(rot), lateralDir = (-f.y, f.x) * TrueLookDirection.x.
//!   turnPos = start + forward * 400 + lateral * 110 * 0.5; la ida dura 400 / 1000 con easeOutSine.
//! - Al llegar (move_cr pega la posicion al destino) ex_cr vuelve a apuntar al jugador:
//!   turnPos = player.transform.position + normalizado(player - pos) * 400, tramo de 800 / 1000 con
//!   easeInOutSine, y asi para siempre. move_cr descompone el tramo en forward/lateral fijos.
//! - FixedUpdate: si ya giro y |pos - player.center| < player.colliderManager.Width / 2 + 60 queda atrapado y
//!   muere (Die) en el FixedUpdate siguiente. No sale de pantalla (headedOffscreen solo en el basico).
//! - Cada impacto con dano congela move_cr `hitFreezeTime` (timeUntilUnfreeze).
use crate::math::{cosf, sinf, sqrtf};

pub const SPEED: f32 = 1000.0;
pub const DAMAGE: f32 = 5.0;
pub const DAMAGE_RATE: f32 = 0.2;
pub const MAX_DAMAGE: f32 = 35.0;
pub const X_DISTANCE: f32 = 400.0;
pub const Y_DISTANCE: f32 = 110.0;
pub const HIT_FREEZE: f32 = 0.1;
pub const RADIUS: f32 = 60.0;

#[derive(Clone, Copy, Default, Debug)]
pub struct BoomerangEx {
    pub active: bool,
    /// Die(): sigue en escena con la animacion de muerte, ya sin moverse.
    pub dead: bool,
    pub x: f32,
    pub y: f32,
    pub fwd: (f32, f32),
    pub lat: (f32, f32),
    pub turned: bool,
    pub caught: bool,
    pub seg_start: (f32, f32),
    pub turn_pos: (f32, f32),
    pub t: f32,
    pub freeze: f32,
}

fn dir(angle: f32) -> (f32, f32) {
    let f = angle * core::f32::consts::PI * 2.0 / 360.0;
    (cosf(f), sinf(f))
}

fn ease_out_sine(end: f32, v: f32) -> f32 {
    end * sinf(v * core::f32::consts::FRAC_PI_2)
}

fn ease_in_out_sine(end: f32, v: f32) -> f32 {
    -end / 2.0 * (cosf(core::f32::consts::PI * v) - 1.0)
}

fn seg_time(b: &BoomerangEx) -> f32 {
    if b.turned { X_DISTANCE * 2.0 / SPEED } else { X_DISTANCE / SPEED }
}

/// Primera vuelta de move_cr (en Start): pone la posicion en el inicio del tramo y suma t.
fn begin_segment(b: &mut BoomerangEx, dt: f32) {
    b.seg_start = (b.x, b.y);
    b.t = dt;
}

/// fireEx + Start. `look_x` = TrueLookDirection.x del jugador.
pub fn fire_ex(x: f32, y: f32, aim_deg: f32, look_x: f32, dt: f32) -> BoomerangEx {
    let fwd = dir(aim_deg);
    let lat = (-fwd.1 * look_x, fwd.0 * look_x);
    let mut b = BoomerangEx { active: true, x, y, fwd, lat, ..BoomerangEx::default() };
    b.turn_pos = (x + fwd.0 * X_DISTANCE + lat.0 * Y_DISTANCE * 0.5, y + fwd.1 * X_DISTANCE + lat.1 * Y_DISTANCE * 0.5);
    begin_segment(&mut b, dt);
    b
}

/// FixedUpdate del proyectil: muerte por atrapado y chequeo de atrapado.
/// `center`/`half_w`: player.center y colliderManager.Width / 2.
pub fn fixed_update(b: &mut BoomerangEx, center: (f32, f32), half_w: f32) {
    if !b.active || b.dead {
        return;
    }
    if b.caught {
        b.dead = true;
        return;
    }
    let (dx, dy) = (b.x - center.0, b.y - center.1);
    if b.turned && sqrtf(dx * dx + dy * dy) < half_w + RADIUS {
        b.caught = true;
    }
}

/// Reanudacion de ex_cr/move_cr tras el FixedUpdate. `player` = player.transform.position.
pub fn step_move(b: &mut BoomerangEx, player: (f32, f32), dt: f32) {
    if !b.active || b.dead {
        return;
    }
    let time = seg_time(b);
    if b.t < time {
        // `while (timeUntilUnfreeze > 0f)` va dentro de `while (t < time)`: si t >= time en el cuadro del golpe,
        // C# sale del bucle y pega la posicion a endPos ignorando el freeze.
        // En Steam cada congelado dura 6 cuadros exactos (18 de 18 en 180758).
        if b.freeze > 1e-5 {
            b.freeze -= dt;
            return;
        }
        let (rx, ry) = (b.turn_pos.0 - b.seg_start.0, b.turn_pos.1 - b.seg_start.1);
        let fm = b.fwd.0 * rx + b.fwd.1 * ry;
        let lm = b.lat.0 * rx + b.lat.1 * ry;
        let v = b.t / time;
        let (fe, le) = if b.turned {
            (ease_in_out_sine(fm, v), ease_in_out_sine(lm, v))
        } else {
            (ease_out_sine(fm, v), ease_out_sine(lm, v))
        };
        b.x = b.seg_start.0 + b.fwd.0 * fe + b.lat.0 * le;
        b.y = b.seg_start.1 + b.fwd.1 * fe + b.lat.1 * le;
        b.t += dt;
        return;
    }
    // move_cr: transform.position = endPos; ex_cr apunta al jugador y arranca el tramo siguiente.
    b.x = b.turn_pos.0;
    b.y = b.turn_pos.1;
    b.turned = true;
    let (px, py) = (player.0 - b.x, player.1 - b.y);
    let m = sqrtf(px * px + py * py);
    let n = if m > 1e-5 { (px / m, py / m) } else { (0.0, 0.0) };
    b.turn_pos = (player.0 + n.0 * X_DISTANCE, player.1 + n.1 * X_DISTANCE);
    begin_segment(b, dt);
}

/// OnCollisionEnemy con dano > 0: timeUntilUnfreeze = hitFreezeTime.
pub fn on_hit(b: &mut BoomerangEx) {
    b.freeze = HIT_FREEZE;
}
