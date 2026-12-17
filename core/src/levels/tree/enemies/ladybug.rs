//! TreePlatformingLevelLadyBug (PlatformingLevelGroundMovementEnemy): Setup por tipo (GoToGround o rebote con
//! y_cr), FixedUpdate = HandleRaycasts + HandleFalling + Move, Jump (jump_cr sin animacion de salto), CalculateRender.
//! Prefab Lady_Bug: CircleCollider2D r 45.41 offset (0, 42.6), escala 0.94 (la x pasa a +-1 con CalculateDirection),
//! turnaroundDistance 0, noTurn, sin animaciones de salto ni giro; EnemyDatabase "LadyBug" (id 1485842900).

use super::super::camera::Cam;
use super::super::game::ForestGame;
use super::super::geom::{CEIL, Dir, GROUND};
use super::super::scene_gen::{LEVEL_BOTTOM, LEVEL_LEFT, LEVEL_RIGHT};
use super::util::{Hit, cam_contains, cast, cast_all_down, fall_through, mover_of};

pub const HP: f32 = 8.0;
const GRAVITY: f32 = 2000.0;
const JUMP_HEIGHT: f32 = 400.0;
const FAST: f32 = 525.0;
const SLOW: f32 = 405.0;
const R: f32 = 45.41;
const OFF_Y: f32 = 42.6;
const SCALE: f32 = 0.94;

/// TreePlatformingLevelLadyBug.Type.
pub const T_GROUND_FAST: u8 = 0;
pub const T_GROUND_SLOW: u8 = 1;
pub const T_BOUNCE_FAST: u8 = 2;
pub const T_BOUNCE_SLOW: u8 = 3;
pub const T_BOUNCE_PINK: u8 = 4;

#[derive(Clone, Copy, Default)]
pub struct LadyBug {
    pub active: bool,
    pub ty: u8,
    /// Direction (-1 izquierda).
    pub dir: i8,
    pub grounded: bool,
    pub able_to_land: bool,
    /// jumpManager.state == Ready.
    pub ready: bool,
    pub jumping: bool,
    pub fall_in_pit: bool,
    pub entered: bool,
    pub up_able: bool,
    /// Ya corrio CalculateDirection (escala x = +-1: el radio del collider pasa de 42.69 a 45.41).
    pub scaled: bool,
    /// Start pendiente (Setup en el cuadro siguiente al Instantiate); y_cr: 1 = tras su primer `yield return null`.
    pub fresh: bool,
    pub ycr: u8,
    /// LevelPlatform padre (mover) y su ultima posicion.
    pub parent: i8,
    /// Golden Master: indice de la vida en la traza y camara (transform) de Steam en su Spawn.
    pub id: u8,
    pub cam_set: bool,
    pub spawn_cam: (f32, f32),
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub down_y: f32,
    pub time_since_turn: f32,
    pub hp: f32,
    pub pp: (f32, f32),
}

fn speed(ty: u8) -> f32 {
    if ty == T_GROUND_FAST || ty == T_BOUNCE_FAST { FAST } else { SLOW }
}

pub fn bounces(ty: u8) -> bool {
    ty >= T_BOUNCE_FAST
}

/// collider.bounds del circulo: centro y radio.
pub fn circle(b: &LadyBug) -> (f32, f32, f32) {
    let r = if b.scaled { R } else { R * SCALE };
    (b.x, b.y + OFF_Y * SCALE, r)
}

/// PlatformingLevelGroundMovementEnemy.Spawn mirando a `dir`; Start (Setup) llega en el cuadro siguiente, antes de su
/// primer FixedUpdate, y ahi se coloca a la derecha de la camara (spawner con sideString L).
pub fn spawn(dir: i8, ty: u8, id: u8) -> LadyBug {
    LadyBug {
        active: true,
        ty,
        dir,
        ready: true,
        up_able: true,
        fresh: true,
        parent: -1,
        id,
        time_since_turn: 10000.0,
        hp: HP,
        ..Default::default()
    }
}

fn on_grounded(b: &mut LadyBug, col: i16, g: &ForestGame) {
    if !b.grounded && b.able_to_land {
        let m = mover_of(col);
        if m >= 0 {
            b.parent = m;
            b.pp = (g.movers[m as usize].x, g.movers[m as usize].y);
        }
        b.ready = true;
        b.vy = 0.0;
        b.grounded = true;
        b.jumping = false;
    }
}

fn leave_ground(b: &mut LadyBug) {
    b.grounded = false;
    b.able_to_land = false;
    b.vy = 0.0;
    b.parent = -1;
    b.ready = false;
}

/// HandleRaycasts (noTurn: sin suelo delante deja el suelo).
fn raycasts(b: &mut LadyBug, g: &ForestGame) {
    if b.fall_in_pit {
        return;
    }
    let flag = b.up_able;
    let (cx, cy, r) = circle(b);
    b.up_able = true;
    let mut down_able = true;
    b.down_y = 0.0;
    if let Some(h) = cast(g, CEIL, Dir::Up, (cx, cy), r, 2000.0)
        && (cy - h.point).abs() < r
    {
        b.up_able = false;
    }
    let oy = b.y + 30.0;
    let mut col = -1;
    if let Some(h) = cast(g, GROUND, Dir::Down, (b.x, oy), r, 2000.0) {
        b.down_y = h.point;
        col = h.col;
        if (oy - h.point).abs() < 30.0 {
            down_able = false;
        }
    }
    let ahead = cast(g, GROUND, Dir::Down, (b.x, b.y), 0.0, 30.0);
    if !b.grounded {
        if !down_able {
            on_grounded(b, col, g);
        }
        if !b.up_able && b.up_able != flag && !b.able_to_land {
            b.vy = 0.0; // OnHitCeiling
        }
    }
    if b.grounded && ahead.is_none() && b.time_since_turn > 0.1 && !b.jumping {
        leave_ground(b);
    }
}

/// GoToGround(despawnOnPit = true): al primer suelo bajo el collider que no sea plataforma atravesable; se destruye si
/// no lo hay o si no hay suelo bajo su mitad trasera.
fn go_to_ground(b: &mut LadyBug, g: &ForestGame) {
    let (cx, cy, r) = circle(b);
    let mut hits = [Hit { point: 0.0, dist: 0.0, col: -1 }; 8];
    let n = cast_all_down(g, GROUND, (cx, cy - r * 2.0 / 4.0), r, 2000.0, &mut hits);
    let Some(h) = hits[..n].iter().find(|h| !fall_through(h.col)) else {
        b.active = false;
        return;
    };
    b.y = h.point;
    raycasts(b, g);
    b.able_to_land = true;
    let col = cast(g, GROUND, Dir::Down, (b.x, b.y + 30.0), r, 2000.0).map_or(-1, |h| h.col);
    on_grounded(b, col, g);
    let (cx, cy, r) = circle(b);
    let side = if b.dir != -1 { -r } else { r };
    for j in 0..=10 {
        let t = j as f32 / 10.0;
        let p = (cx + side * (1.0 - t), cy - r);
        if cast(g, GROUND, Dir::Down, p, 0.0, 30.0).is_none() {
            b.active = false;
            break;
        }
    }
}

/// Start -> Setup: los de suelo bajan al suelo (no_y_cr); los que rebotan arrancan y_cr (floating = false).
fn setup(b: &mut LadyBug, g: &ForestGame) {
    if !bounces(b.ty) {
        go_to_ground(b, g);
    } else {
        b.ycr = 1;
    }
}

/// Spawn + Start. Spawn corre en la corrutina del spawner, despues de que la camara se movio en ese cuadro (Steam
/// 144823 f180: x = Bounds.xMax + 50 con la camara de la fila siguiente), que es la camara que queda para el tick
/// siguiente; Start (Setup) va antes de su primer FixedUpdate (150445 f990-f991: la fila del cuadro del Spawn aun
/// tiene el estado por defecto del Animator, Fast_Ground, y la siguiente ya el del tipo).
fn start(b: &mut LadyBug, g: &ForestGame) {
    let (x, y) = spawn_pos(b, g);
    b.x = x;
    b.y = y;
    b.fresh = false;
    setup(b, g);
}

/// Donde la deja Spawn: Bounds.xMax + 50 y la altura de la camara.
pub fn spawn_pos(b: &LadyBug, g: &ForestGame) -> (f32, f32) {
    let (cx, cy) = if b.cam_set { b.spawn_cam } else { (g.cam.x + g.cam.shake.0, g.cam.y + g.cam.shake.1) };
    (cx + super::super::camera::HALF_W + 50.0, cy)
}

/// FixedUpdate (y el arrastre de su LevelPlatform).
pub fn fixed(b: &mut LadyBug, g: &ForestGame, fdt: f32) {
    if !b.active {
        return;
    }
    if b.fresh {
        start(b, g);
        if !b.active {
            return;
        }
    }
    if b.parent >= 0 {
        let m = &g.movers[b.parent as usize];
        b.x += m.x - b.pp.0;
        b.y += m.y - b.pp.1;
        b.pp = (m.x, m.y);
    }
    raycasts(b, g);
    falling(b, fdt);
    // Move
    if b.jumping && b.grounded {
        return;
    }
    b.time_since_turn += fdt;
    if b.ready {
        b.vx = speed(b.ty) * b.dir as f32;
    }
    b.x += b.vx * fdt;
    b.y += b.vy * fdt;
    if b.grounded && b.y - b.down_y < 30.0 {
        b.y = b.down_y;
    }
}

/// HandleFalling.
pub fn falling(b: &mut LadyBug, fdt: f32) {
    if !b.grounded {
        b.vy -= GRAVITY * fdt;
        b.able_to_land = b.vy < 0.0;
    }
}

/// Jump(): jump_cr corre hasta su primer yield con `jumping` aun en false, asi que llega de una vez a su final
/// (landing y SetPosition(y = directionManager.down.pos.y)); luego Jump pone jumping = true.
fn jump(b: &mut LadyBug) {
    if !b.ready {
        return;
    }
    b.ready = false;
    let tta = crate::math::sqrtf(2.0 * JUMP_HEIGHT / GRAVITY);
    leave_ground(b);
    b.vy = GRAVITY * tta;
    b.vx = b.dir as f32 * speed(b.ty) / (2.0 * tta);
    b.y = b.down_y;
    b.jumping = true;
}

/// Update: corrutinas (y_cr / no_y_cr), CalculateDirection y CalculateRender.
pub fn update(b: &mut LadyBug, cam: &Cam) {
    if !b.active || b.fresh {
        return;
    }
    coroutines(b);
    b.scaled = true;
    let p = (b.x, b.y);
    if cam_contains(cam, p, (0.0, 0.0)) {
        b.entered = true;
    }
    if b.entered && !cam_contains(cam, p, (100.0, 100.0)) {
        b.active = false;
    }
    if b.x < LEVEL_LEFT - 100.0 || b.x > LEVEL_RIGHT + 100.0 || b.y < LEVEL_BOTTOM - 100.0 {
        b.active = false;
    }
}

/// Cuanto sale `b` del rectangulo de la camara (lo que mas sobresale de los cuatro bordes; <= 0 dentro).
pub fn screen_margin(b: &LadyBug, cam: &Cam) -> f32 {
    let (cx, cy) = (cam.x + cam.shake.0, cam.y + cam.shake.1);
    let (hw, hh) = (super::super::camera::HALF_W, super::super::camera::ORTHO);
    (cx - hw - b.x).max(b.x - cx - hw).max(cy - hh - b.y).max(b.y - cy - hh)
}

/// y_cr / no_y_cr hasta su siguiente `yield return null` (tambien en la pausa del parry, con Delta 0).
pub fn coroutines(b: &mut LadyBug) {
    if !b.active || b.fresh {
        return;
    }
    if bounces(b.ty) {
        if b.ycr == 1 {
            b.ycr = 2;
            return;
        }
        if b.grounded {
            jump(b);
        }
    } else if !b.grounded {
        b.fall_in_pit = true;
    }
}

/// Contacto del circulo con una caja alineada (jugador).
pub fn touches_box(b: &LadyBug, x: f32, y: f32, hw: f32, hh: f32) -> bool {
    let (cx, cy, r) = circle(b);
    let (nx, ny) = (cx.clamp(x - hw, x + hw), cy.clamp(y - hh, y + hh));
    (cx - nx) * (cx - nx) + (cy - ny) * (cy - ny) <= r * r
}
