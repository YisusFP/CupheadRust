//! PlatformingLevelGroundMovementEnemy (satiros y hombres de barro): FixedUpdate = HandleRaycasts + HandleFalling +
//! Move. Misma logica que forest/enemies/ground.rs, sin los casos del BlobRunner y del FlowerGrunt; las corrutinas de
//! giro y salto viven en cada enemigo porque aqui todos los clips son distintos.
use super::super::game::Terrain;
use super::super::geom::{Dir, GROUND};
use super::util::{DT, cast};

/// Propiedades de EnemyDatabase que usa el movimiento.
pub struct GroundProps {
    pub speed: f32,
    pub gravity: f32,
    pub turn_dist: f32,
}

#[derive(Clone, Copy, Default)]
pub struct Body {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub down_y: f32,
    pub since_turn: f32,
    pub dir: i8,
    pub grounded: bool,
    pub able_to_land: bool,
    /// jumpManager.state == Ready.
    pub ready: bool,
    pub jumping: bool,
    pub turning: bool,
    pub landing: bool,
}

impl Body {
    pub fn new(x: f32, y: f32, dir: i8) -> Body {
        Body { x, y, dir, ready: true, since_turn: 10000.0, ..Default::default() }
    }
    /// jump_cr sin animacion de salto: LeaveGround y velocidad inicial.
    pub fn jump(&mut self, height: f32, length: f32, gravity: f32) {
        let apex = crate::math::sqrtf(2.0 * height / gravity);
        self.grounded = false;
        self.able_to_land = false;
        self.ready = false;
        self.jumping = true;
        self.vy = gravity * apex;
        self.vx = self.dir as f32 * length / (2.0 * apex);
    }
}

/// FixedUpdate(). `hw` = medio ancho de collider.bounds (0 con el collider apagado). True = llamar a Turn().
pub fn fixed(b: &mut Body, p: &GroundProps, g: &Terrain, hw: f32) -> bool {
    // HandleRaycasts
    b.down_y = 0.0;
    let mut down_able = true;
    if let Some(h) = cast(g, GROUND, Dir::Down, (b.x, b.y + 30.0), hw, 2000.0) {
        b.down_y = h.point;
        down_able = b.y + 30.0 - h.point >= 30.0;
    }
    let d = p.turn_dist;
    let ahead = cast(g, GROUND, Dir::Down, (b.x + d * b.dir as f32, b.y + d * 0.5), 0.0, 30.0 + d);
    if !b.grounded && !down_able && b.able_to_land {
        b.ready = true;
        b.vy = 0.0;
        b.grounded = true;
        b.jumping = false;
    }
    let turn = b.grounded && ahead.is_none() && b.since_turn > 0.1 && !b.jumping;
    if turn {
        return true;
    }
    // HandleFalling
    if !b.grounded {
        b.vy -= p.gravity * DT;
        b.able_to_land = b.vy < 0.0;
    }
    // Move
    if b.turning || b.landing {
        return false;
    }
    b.since_turn += DT;
    if b.ready {
        b.vx = p.speed * b.dir as f32;
    }
    b.x += b.vx * DT;
    b.y += b.vy * DT;
    if b.grounded && b.y - b.down_y < 30.0 {
        b.y = b.down_y;
    }
    false
}
