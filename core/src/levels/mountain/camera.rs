//! CupheadLevelCamera en modo Path de Rugged Ridge (moveX, sin moveY ni stabilizeY) con lo que solo usa este nivel:
//! LockCamera (elevador y ciclope), OffsetCamera (+-500) y el autoscroll a 200 * autoScrollSpeedMultiplier.
//! Mantiene los nombres de forest/camera.rs porque el motor compartido usa `walls` y `pit_y`.
use super::geom::{Col, WALL};
use super::scene_gen::{CAMERA_MOVE_X, CAMERA_MOVE_Y, CAMERA_PATH, CAMERA_ZOOM};
use crate::math::sqrtf;

/// AbstractCupheadGameCamera: orthographicSize = 360 / zoom.
pub const ORTHO: f32 = 360.0 / CAMERA_ZOOM;
/// Medio ancho visible (Bounds = orthographicSize * 1.7777778 * 2).
pub const HALF_W: f32 = ORTHO * 1.777_777_8;
/// LevelPit.PLATFORMING_LEVEL_CAMERA_OFFSET_Y.
pub const PIT_OFFSET_Y: f32 = -500.0;
/// CupheadLevelCamera.AUTOSCROLL_SPEED / AUTOSCROLL_CHECK / OFFSET_AMOUNT.
const AUTOSCROLL_SPEED: f32 = 200.0;
const AUTOSCROLL_CHECK: f32 = 500.0;
const OFFSET_AMOUNT: f32 = 500.0;
/// BOUND_COLLIDER_SIZE: caja de 2000x400 girada 90 grados.
const WALL_HALF_LONG: f32 = 1000.0;
const WALL_HALF_SHORT: f32 = 200.0;

/// OffsetCamera(cameraOffset, leftOffset).
pub const OFFSET_NONE: i8 = 0;
pub const OFFSET_LEFT: i8 = 1;
pub const OFFSET_RIGHT: i8 = -1;

#[derive(Clone, Copy)]
pub struct Cam {
    pub x: f32,
    pub y: f32,
    pub speed_last: f32,
    /// y local de los colliders de pared: SetPosition(x, 0) en Init con la camara en path.Lerp(0).
    pub wall_local_y: f32,
    /// MoveRightCollider (+100) al empezar la salida.
    pub right_wall_extra: f32,
    /// `_shakeAdd` de la camara (mueve a sus hijos: paredes y LevelPit).
    pub shake: (f32, f32),
    /// y de la camara un cuadro antes (la que ve LevelPit, ver forest/camera.rs).
    pub pit_cam_y: f32,
    /// autoScrollSpeedMultiplier.
    pub scroll_mult: f32,
    /// cameraLocked.
    pub locked: bool,
    /// autoScrolling.
    pub scrolling: bool,
    /// OFFSET_*.
    pub offset: i8,
}

pub fn init() -> Cam {
    // Init(): mode Path -> transform.position = path.Lerp(0)
    let (x, y) = CAMERA_PATH[0];
    Cam {
        x,
        y,
        speed_last: 0.0,
        wall_local_y: -y,
        right_wall_extra: 0.0,
        shake: (0.0, 0.0),
        pit_cam_y: y,
        scroll_mult: 1.0,
        locked: false,
        scrolling: false,
        offset: OFFSET_NONE,
    }
}

/// VectorPath.GetClosestPoint(originalPosition, positionToCheck, moveX, moveY).
pub fn closest_point(orig: (f32, f32), p: (f32, f32)) -> (f32, f32) {
    let mut result = orig;
    let mut best = f32::MAX;
    for w in CAMERA_PATH.windows(2) {
        let (a, b) = (w[0], w[1]);
        let seg = (b.0 - a.0, b.1 - a.1);
        for (on, d, len) in [(CAMERA_MOVE_X, p.0 - a.0, seg.0), (CAMERA_MOVE_Y, p.1 - a.1, seg.1)] {
            if !on || len == 0.0 {
                continue;
            }
            let t = d / len;
            let z = if t < 0.0 {
                a
            } else if t > 1.0 {
                b
            } else {
                (a.0 + seg.0 * t, a.1 + seg.1 * t)
            };
            let (ex, ey) = (p.0 - z.0, p.1 - z.1);
            let dist = sqrtf(ex * ex + ey * ey);
            if dist <= best {
                best = dist;
                result = z;
            }
        }
    }
    result
}

/// UpdatePath(). `target` = PlayerManager.Center.
pub fn update(c: &mut Cam, target: (f32, f32), dt: f32) {
    let position = (c.x, c.y);
    c.pit_cam_y = c.y;
    let target = (target.0 + OFFSET_AMOUNT * c.offset as f32, target.1);
    let mut want = closest_point(position, target);
    let (dx, dy) = (want.0 - position.0, want.1 - position.1);
    let mag = sqrtf(dx * dx + dy * dy);
    let speed = mag / dt;
    let max = (c.speed_last + 5000.0 * dt).max(1000.0);
    if speed > max && mag > 0.0 {
        want = (position.0 + dx / mag * max * dt, position.1 + dy / mag * max * dt);
    }
    c.speed_last = speed.min(max);
    if c.locked {
        return;
    }
    if !c.scrolling {
        // _position = Vector3.Lerp(_position, position, dt * 15)
        let t = (dt * 15.0).min(1.0);
        c.x += (want.0 - c.x) * t;
        c.y += (want.1 - c.y) * t;
        return;
    }
    // autoscroll: MoveTowards hacia el punto del path 500 px por delante de transform.position (con temblor)
    let ahead = closest_point(position, (c.x + c.shake.0 + AUTOSCROLL_CHECK, c.y + c.shake.1));
    let (dx, dy) = (ahead.0 - c.x, ahead.1 - c.y);
    let dist = sqrtf(dx * dx + dy * dy);
    let step = dt * AUTOSCROLL_SPEED * c.scroll_mult;
    if dist <= step || dist == 0.0 {
        (c.x, c.y) = ahead;
    } else {
        c.x += dx / dist * step;
        c.y += dy / dist * step;
    }
}

/// Colliders Level_Wall_Left / Level_Wall_Right de la camara (capa Bounds_Walls).
pub fn walls(c: &Cam) -> [Col; 2] {
    let y = c.y + c.shake.1 + c.wall_local_y;
    let mk = |cx: f32| Col {
        kind: WALL,
        platform: false,
        fall_through: false,
        cx,
        cy: y,
        hw: WALL_HALF_SHORT,
        hh: WALL_HALF_LONG,
        rot: 0.0,
        sx: 1.0,
        mover: -1,
        sag: 0.0,
    };
    let x = c.x + c.shake.0;
    [mk(x - HALF_W - WALL_HALF_SHORT), mk(x + HALF_W + WALL_HALF_SHORT + c.right_wall_extra)]
}

/// Altura del LevelPit (localPosition (0, -500) bajo la camara).
pub fn pit_y(c: &Cam) -> f32 {
    c.pit_cam_y + c.shake.1 + PIT_OFFSET_Y
}
