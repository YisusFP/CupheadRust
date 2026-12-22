//! HarbourPlatformingLevelUrchin y HarbourPlatformingLevelCrab (PlatformingLevelGroundMovementEnemy): caminan por el
//! suelo y dan la vuelta al acabarse. Los cangrejos tambien al chocar entre si, llevan una LevelPlatform encima y no
//! reciben dano (Awake apaga su DamageReceiver).
use super::super::game::Terrain;
use super::super::geom::{Dir, GROUND};
use super::types::Shape;
use super::util::cast;
use super::{crab_anim as ca, urchin_anim as ua};
use crate::animctl::MiniAnimator;

const GRAVITY: f32 = 1200.0;
const CRAB_SPEED: f32 = 300.0;
const URCHIN_SPEED: f32 = 500.0;
pub const URCHIN_HP: f32 = 5.0;
/// turnaroundDistance.
const CRAB_AHEAD: f32 = 300.0;
const URCHIN_AHEAD: f32 = 30.0;
/// FixedUpdate sin Move() que siguen al cuadro del giro (turn_cr espera el clip: 0.375 s mas el paso por "Turn" en el
/// cangrejo, 0.2917 s en el erizo). Steam 234727: Crab filas 536-560, Urchin filas 53-71.
pub const CRAB_TURN: u8 = 24;
pub const URCHIN_TURN: u8 = 18;
/// BoxCollider2D con la escala del transform: 0.79 en el cangrejo; en el erizo 0.9 solo en y (CalculateDirection pone la
/// x en +-1).
const CRAB_BOX: (f32, f32, f32, f32) = (-3.6 * 0.79, 119.1 * 0.79, 710.24 * 0.395, 199.4 * 0.395);
const URCHIN_BOX: (f32, f32, f32, f32) = (-4.4, 46.9 * 0.9, 71.84 * 0.5, 85.37 * 0.45);

#[derive(Clone, Copy)]
pub struct Walker {
    pub alive: bool,
    crab: bool,
    pub right: bool,
    pub grounded: bool,
    able_to_land: bool,
    /// Cuadros de giro que faltan (0 = camina).
    pub turn: u8,
    /// Cangrejo: walkingBack.
    back: bool,
    pub hp: f32,
    pub x: f32,
    pub y: f32,
    /// Avance en x del ultimo FixedUpdate.
    pub dx: f32,
    vy: f32,
    since_turn: f32,
    pub anim: MiniAnimator,
    /// Cuadros hasta que el clip del giro avanza: Play() se ve en 0 un cuadro, y el cangrejo pasa otro por "Turn".
    hold: u8,
}

pub fn init(p: (f32, f32), crab: bool) -> Walker {
    Walker {
        alive: true,
        crab,
        right: true,
        grounded: false,
        able_to_land: false,
        turn: 0,
        back: false,
        hp: URCHIN_HP,
        x: p.0,
        y: p.1,
        dx: 0.0,
        vy: 0.0,
        since_turn: 10000.0,
        anim: MiniAnimator::new(if crab { &ca::TABLE } else { &ua::TABLE }, false),
        hold: 0,
    }
}

pub fn shape(w: &Walker) -> Shape {
    if w.crab {
        let b = CRAB_BOX;
        Shape::Box(w.x + b.0, w.y + b.1, b.2, b.3)
    } else {
        // CalculateDirection: escala x -1 al ir a la derecha
        let b = URCHIN_BOX;
        Shape::Box(w.x + if w.right { -b.0 } else { b.0 }, w.y + b.1, b.2, b.3)
    }
}

/// Turn(): el sentido cambia al terminar el clip.
pub fn turn(w: &mut Walker) {
    if w.turn > 0 {
        return;
    }
    w.since_turn = 0.0;
    if w.crab {
        w.turn = CRAB_TURN;
        w.back = !w.back;
        w.anim.set_bool(ca::P_WALKINGBACK, w.back);
        w.anim.play(ca::S_TURN);
        w.hold = 2;
    } else {
        w.turn = URCHIN_TURN;
        w.anim.play(ua::S_TURN);
        w.hold = 1;
    }
}

/// FixedUpdate: HandleRaycasts, HandleFalling y Move. Devuelve true si empezo a dar la vuelta.
pub fn fixed(w: &mut Walker, g: &Terrain, dt: f32) -> bool {
    w.dx = 0.0;
    if !w.alive {
        return false;
    }
    let (speed, ahead, half) =
        if w.crab { (CRAB_SPEED, CRAB_AHEAD, CRAB_BOX.2) } else { (URCHIN_SPEED, URCHIN_AHEAD, URCHIN_BOX.2) };
    let dir = if w.right { 1.0 } else { -1.0 };
    let down = cast(g, GROUND, Dir::Down, (w.x, w.y + 30.0), half, 2000.0);
    if !w.grounded && w.able_to_land && down.is_some_and(|h| (w.y + 30.0 - h.point).abs() < 30.0) {
        w.grounded = true;
        w.vy = 0.0;
    }
    if w.grounded && w.turn == 0 && w.since_turn > 0.1 {
        let o = (w.x + dir * ahead, w.y + ahead * 0.5);
        if cast(g, GROUND, Dir::Down, o, 0.0, 30.0 + ahead).is_none() {
            turn(w);
            // Este FixedUpdate tampoco se mueve
            return true;
        }
    }
    if !w.grounded {
        w.vy -= GRAVITY * dt;
        w.able_to_land = w.vy < 0.0;
    }
    if w.turn > 0 {
        w.turn -= 1;
        if w.turn == 0 {
            w.right = !w.right;
        }
        return false;
    }
    w.since_turn += dt;
    w.dx = speed * dir * dt;
    w.x += w.dx;
    w.y += w.vy * dt;
    if let Some(h) = down
        && w.grounded
        && w.y - h.point < 30.0
    {
        w.y = h.point;
    }
    false
}

pub fn animate(w: &mut Walker, dt: f32) {
    if !w.alive {
        return;
    }
    if w.hold == 0 {
        w.anim.step(if w.crab { &ca::TABLE } else { &ua::TABLE }, dt);
        return;
    }
    w.hold -= 1;
    if w.crab && w.hold == 0 {
        w.anim.play(if w.right { ca::S_TURN_LEFT } else { ca::S_TURN_RIGHT });
    }
}
