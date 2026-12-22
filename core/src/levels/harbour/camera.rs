//! CupheadLevelCamera en modo Path para Perilous Piers: moveX sin moveY ni stabilizeY, y lo que controla el pulpo
//! (SetAutoScroll, SetAutoscrollSpeedMultiplier y OffsetCamera). Misma interfaz que `forest/camera.rs`, que es la que
//! piden el motor y el cuadro del nivel.
use super::geom::{Col, WALL};
use super::scene_gen::{CAMERA_MOVE_X, CAMERA_MOVE_Y, CAMERA_PATH, CAMERA_ZOOM};
use crate::math::sqrtf;

/// AbstractCupheadGameCamera: orthographicSize = 360 / zoom.
pub const ORTHO: f32 = 360.0 / CAMERA_ZOOM;
/// Medio ancho visible (Bounds = orthographicSize * 1.7777778 * 2).
pub const HALF_W: f32 = ORTHO * 1.777_777_8;
/// LevelPit.PLATFORMING_LEVEL_CAMERA_OFFSET_Y.
pub const PIT_OFFSET_Y: f32 = -500.0;
/// AUTOSCROLL_SPEED, AUTOSCROLL_CHECK y OFFSET_AMOUNT.
pub const AUTOSCROLL_SPEED: f32 = 200.0;
const AUTOSCROLL_CHECK: f32 = 500.0;
const OFFSET_AMOUNT: f32 = 500.0;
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
    /// cameraLocked (sin uso en este nivel: el pulpo tiene checkToLock = false).
    pub locked: bool,
    /// `_shakeAdd` de la camara (lo mueven los hijos: paredes, LevelPit, pulpo y almeja).
    pub shake: (f32, f32),
    /// y de la camara un cuadro antes (la ve LevelPit; ver forest/camera.rs).
    pub pit_cam_y: f32,
    /// SetAutoScroll y SetAutoscrollSpeedMultiplier.
    pub auto: bool,
    pub auto_mult: f32,
    /// OffsetCamera(true, true): el blanco va 500 px por delante del jugador.
    pub offset: bool,
    /// _position antes del ultimo UpdatePath.
    prev: (f32, f32),
}

impl Cam {
    /// transform.position: _position + _shakeAdd.
    pub fn pos(&self) -> (f32, f32) {
        (self.x + self.shake.0, self.y + self.shake.1)
    }
}

pub fn init() -> Cam {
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
        auto: false,
        auto_mult: 1.0,
        offset: false,
        prev: (x, y),
    }
}

/// VectorPath.GetClosestPoint(originalPosition, positionToCheck, moveX, moveY).
pub fn closest_point(orig: (f32, f32), p: (f32, f32), move_x: bool, move_y: bool) -> (f32, f32) {
    let mut result = orig;
    let mut best = f32::MAX;
    for w in CAMERA_PATH.windows(2) {
        let (a, b) = (w[0], w[1]);
        let seg = (b.0 - a.0, b.1 - a.1);
        let mut check = |t: f32| {
            let t = t.clamp(0.0, 1.0);
            let z = (a.0 + seg.0 * t, a.1 + seg.1 * t);
            let dist = sqrtf((p.0 - z.0) * (p.0 - z.0) + (p.1 - z.1) * (p.1 - z.1));
            if dist <= best {
                best = dist;
                result = z;
            }
        };
        if move_x {
            check((p.0 - a.0) / seg.0);
        }
        if move_y && seg.1 != 0.0 {
            check((p.1 - a.1) / seg.1);
        }
    }
    result
}

/// UpdatePath(). `target` = PlayerManager.Center.
pub fn update(c: &mut Cam, target: (f32, f32), dt: f32) {
    let pos = (c.x, c.y);
    c.prev = pos;
    c.pit_cam_y = c.y;
    let target = if c.offset { (target.0 + OFFSET_AMOUNT, target.1) } else { target };
    let mut v4 = closest_point(pos, target, CAMERA_MOVE_X, CAMERA_MOVE_Y);
    let (dx, dy) = (v4.0 - pos.0, v4.1 - pos.1);
    let mag = sqrtf(dx * dx + dy * dy);
    let speed = mag / dt;
    let max = (c.speed_last + 5000.0 * dt).max(1000.0);
    if speed > max && mag > 0.0 {
        v4 = (pos.0 + dx / mag * max * dt, pos.1 + dy / mag * max * dt);
    }
    c.speed_last = speed.min(max);
    if c.locked {
        return;
    }
    if c.auto {
        auto_step(c, dt);
    } else {
        // _position = Vector3.Lerp(_position, position, dt * 15)
        let t = (dt * 15.0).min(1.0);
        c.x += (v4.0 - c.x) * t;
        c.y += (v4.1 - c.y) * t;
    }
}

/// Rama autoScrolling de UpdatePath: Vector3.MoveTowards hacia el punto del path a 500 px de la camara.
fn auto_step(c: &mut Cam, dt: f32) {
    let pos = (c.x, c.y);
    let (tx, ty) = c.pos();
    let to = closest_point(pos, (tx + AUTOSCROLL_CHECK, ty), CAMERA_MOVE_X, CAMERA_MOVE_Y);
    let (dx, dy) = (to.0 - pos.0, to.1 - pos.1);
    let mag = sqrtf(dx * dx + dy * dy);
    let step = AUTOSCROLL_SPEED * c.auto_mult * dt;
    (c.x, c.y) = if mag <= step || mag == 0.0 { to } else { (pos.0 + dx / mag * step, pos.1 + dy / mag * step) };
}

/// SetAutoScroll(true) desde el parry de la gema. En Unity el Update del cuadro del parry ya corre en pausa y el que se
/// recupera es el del ultimo cuadro de la pausa, con el autoscroll puesto (Steam 234727 filas 3391-3403); aqui ese
/// Update ya corrio siguiendo al jugador, asi que se rehace.
pub fn start_auto(c: &mut Cam, dt: f32) {
    c.locked = false;
    c.auto = true;
    (c.x, c.y) = c.prev;
    auto_step(c, dt);
}

/// Colliders Level_Wall_Left / Level_Wall_Right de la camara (capa Bounds_Walls).
pub fn walls(c: &Cam) -> [Col; 2] {
    let (x, cy) = c.pos();
    let mk = |cx: f32| Col {
        kind: WALL,
        platform: false,
        fall_through: false,
        cx,
        cy: cy + c.wall_local_y,
        hw: WALL_HALF_SHORT,
        hh: WALL_HALF_LONG,
        rot: 0.0,
        sx: 1.0,
        mover: -1,
        sag: 0.0,
    };
    [mk(x - HALF_W - WALL_HALF_SHORT), mk(x + HALF_W + WALL_HALF_SHORT + c.right_wall_extra)]
}

/// Altura del LevelPit (localPosition (0, -500) bajo la camara).
pub fn pit_y(c: &Cam) -> f32 {
    c.pit_cam_y + c.shake.1 + PIT_OFFSET_Y
}
