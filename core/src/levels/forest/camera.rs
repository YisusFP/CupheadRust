//! CupheadLevelCamera en modo Path (Forest Follies: moveX, sin moveY; Treetop Trouble: moveY y stabilizeY;
//! pathMovesOnlyForward = false en los dos),
//! sus colliders de pared (SetupCollider Left/Right, hijos de la camara) y LevelPit (hijo de la camara).
use super::geom::{Col, WALL};
use super::scene_gen::{
    CAMERA_MOVE_X, CAMERA_MOVE_Y, CAMERA_PAD_BOTTOM, CAMERA_PAD_TOP, CAMERA_PATH, CAMERA_STABILIZE_Y, CAMERA_ZOOM,
};
use crate::math::sqrtf;

/// AbstractCupheadGameCamera: orthographicSize = 360 / zoom.
pub const ORTHO: f32 = 360.0 / CAMERA_ZOOM;
/// Medio ancho visible (Bounds = orthographicSize * 1.7777778 * 2).
pub const HALF_W: f32 = ORTHO * 1.777_777_8;
/// LevelPit.PLATFORMING_LEVEL_CAMERA_OFFSET_Y.
pub const PIT_OFFSET_Y: f32 = -500.0;
/// BOUND_COLLIDER_SIZE: caja de 2000x400 girada 90 grados.
const WALL_HALF_LONG: f32 = 1000.0;
const WALL_HALF_SHORT: f32 = 200.0;

#[derive(Clone, Copy)]
pub struct Cam {
    pub x: f32,
    pub y: f32,
    pub speed_last: f32,
    /// y local de los colliders de pared: SetPosition(x, 0) en Init con la camara en path.Lerp(0).
    pub wall_local_y: f32,
    /// MoveRightCollider (+100) al empezar la salida.
    pub right_wall_extra: f32,
    /// CupheadLevelCamera.cameraLocked (LockCamera de PlatformingLevelBigEnemy): no sigue al jugador.
    pub locked: bool,
    /// `_shakeAdd` de la camara (lo mueven los hijos: paredes y LevelPit, no el seguimiento del path).
    pub shake: (f32, f32),
    /// y de la camara un cuadro antes: LevelPit ve la camara del cuadro anterior que las paredes
    /// (Steam 151004 f1373: knock-up en K(1372).y - 500; 144823 f8392: pared derecha en K(8392).x + 889.146).
    pub pit_cam_y: f32,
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
        locked: false,
        shake: (0.0, 0.0),
        pit_cam_y: y,
    }
}

/// VectorPath.GetClosestPoint(originalPosition, positionToCheck, moveX, moveY).
pub fn closest_point(orig: (f32, f32), p: (f32, f32), move_x: bool, move_y: bool) -> (f32, f32) {
    let mut result = orig;
    let mut best = f32::MAX;
    for i in 0..CAMERA_PATH.len() - 1 {
        let a = CAMERA_PATH[i];
        let b = CAMERA_PATH[i + 1];
        let d = (p.0 - a.0, p.1 - a.1);
        let seg = (b.0 - a.0, b.1 - a.1);
        let mut check = |t: f32| {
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
        };
        if move_x {
            check(d.0 / seg.0);
        }
        if move_y {
            check(d.1 / seg.1);
        }
    }
    result
}

/// UpdatePath() + Lerp final (Update). `target` = PlayerManager.Center.
pub fn update(c: &mut Cam, target: (f32, f32), dt: f32) {
    let position = (c.x, c.y);
    c.pit_cam_y = c.y;
    let mut target = target;
    if CAMERA_STABILIZE_Y {
        // stabilizeY: dentro de la franja [y - paddingBottom, y + paddingTop] la camara no sigue en y
        if target.1 > position.1 + CAMERA_PAD_TOP {
            target.1 -= CAMERA_PAD_TOP;
        } else if target.1 < position.1 - CAMERA_PAD_BOTTOM {
            target.1 += CAMERA_PAD_BOTTOM;
        } else {
            target.1 = position.1;
        }
    }
    let mut v4 = closest_point((c.x, c.y), target, CAMERA_MOVE_X, CAMERA_MOVE_Y);
    let (dx, dy) = (v4.0 - position.0, v4.1 - position.1);
    let mag = sqrtf(dx * dx + dy * dy);
    let num2 = mag / dt;
    let num3 = (c.speed_last + 5000.0 * dt).max(1000.0);
    if num2 > num3 && mag > 0.0 {
        v4 = (position.0 + dx / mag * num3 * dt, position.1 + dy / mag * num3 * dt);
    }
    c.speed_last = num2.min(num3);
    if c.locked {
        return;
    }
    // _position = Vector3.Lerp(_position, position, dt * 15)
    let t = (dt * 15.0).min(1.0);
    c.x += (v4.0 - c.x) * t;
    c.y += (v4.1 - c.y) * t;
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
