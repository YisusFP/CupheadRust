//! La lista unica de colliders de un cuadro: de aqui salen balas, dano, parry y la vista.
use super::attacks::Action;
use super::boxes::{self, Rel};
use super::broken::Broken;
use super::can::CAN_Y;
use super::ghosts::BOX as GHOST_BOX;
use super::saws::{self, PER_SIDE};
use super::view::{MousePiece, PieceKind};
use super::*;

/// Recibe las balas del jugador.
pub const HURT: u8 = 1;
/// Lastima al tocarlo.
pub const HAZARD: u8 = 2;
const BOTH: u8 = HURT | HAZARD;

pub fn shape(p: &MousePiece) -> PlacedBox {
    let shape = if p.circle { Shape::Circle { r: p.half_w } } else { Shape::Box { hw: p.half_w, hh: p.half_h } };
    PlacedBox { x: p.x, y: p.y, shape, role: HitRole::Both }
}

fn boxed(kind: PieceKind, roles: u8, b: (f32, f32, f32, f32)) -> MousePiece {
    MousePiece { x: b.0, y: b.1, half_w: b.2, half_h: b.3, kind, roles, ..MousePiece::default() }
}

fn ball(kind: PieceKind, roles: u8, x: f32, y: f32, r: f32) -> MousePiece {
    MousePiece { x, y, half_w: r, half_h: r, kind, roles, circle: true, ..MousePiece::default() }
}

/// Caja relativa a la lata llevada al mundo (`scale.x` la refleja).
fn on_can(g: &MouseState, r: Rel) -> (f32, f32, f32, f32) {
    (g.can.x + r.0 * g.can.scale, CAN_Y + r.1, r.2, r.3)
}

fn can_body(g: &MouseState) -> Rel {
    if matches!(g.can.action, Action::DashRun) { boxes::CAN_BODY_DASH } else { boxes::CAN_BODY }
}

/// El hijo `Hitbox`: solo existe con el canon fuera o embistiendo.
fn can_extra(g: &MouseState) -> Option<Rel> {
    match g.can.action {
        Action::DashStart => boxes::sample(&boxes::DASH_START_BOX, g.can.t),
        Action::DashRun => Some(boxes::DASH_RUN_BOX),
        Action::DashEnd => boxes::sample(&boxes::DASH_END_BOX, g.can.t),
        Action::Cherry { .. } if g.can.t >= 40 => Some(boxes::CANNON_BOX),
        Action::CherryEnd if g.can.t < 65 => Some(boxes::CANNON_BOX),
        _ => None,
    }
}

fn mouse_boxes(b: &Broken) -> [(f32, f32, f32, f32); 2] {
    let (x, y) = (b.x + boxes::MOUSE_DX, b.mouse_y());
    let (dy, hw, hh) = boxes::MOUSE_HEAD;
    [(x, y, boxes::MOUSE_BIG.0, boxes::MOUSE_BIG.1), (x, y + dy, hw, hh)]
}

/// La caja principal del jefe de la fase (para `state.enemy`).
pub fn main_body(g: &MouseState) -> (f32, f32, f32, f32) {
    match g.stage {
        Stage::Can | Stage::Explode => on_can(g, can_body(g)),
        Stage::Broken | Stage::Transform => mouse_boxes(&g.broken)[0],
        Stage::Cat => {
            let (x, y) = g.cat.head(g.props()).unwrap_or((0.0, 200.0));
            (x, y, 200.0, 200.0)
        }
    }
}

fn boss(g: &MouseState, f: &mut dyn FnMut(MousePiece)) {
    let dead = g.life.dead;
    match g.stage {
        Stage::Can | Stage::Explode => {
            if !dead && !matches!(g.can.action, Action::Explode) {
                f(boxed(PieceKind::Can, BOTH, on_can(g, can_body(g))));
                if let Some(r) = can_extra(g) {
                    f(boxed(PieceKind::CanTop, BOTH, on_can(g, r)));
                }
            }
        }
        Stage::Broken | Stage::Transform => {
            let roles = if dead || g.stage == Stage::Transform { 0 } else { BOTH };
            for b in mouse_boxes(&g.broken) {
                f(boxed(PieceKind::BrokenCan, roles, b));
            }
            if g.broken.flame {
                let (x, y) = (g.broken.x, g.broken.mouse_y());
                for r in boxes::FLAMES {
                    f(boxed(PieceKind::Flame, HAZARD, (x + r.0, y + r.1, r.2, r.3)));
                }
            }
        }
        Stage::Cat => {
            // la lata rota sigue ahi hasta que el gato se la come
            if g.cat.t < cat::EATEN && !dead {
                for b in mouse_boxes(&g.broken) {
                    f(boxed(PieceKind::BrokenCan, 0, b));
                }
            }
            if let Some((x, y)) = g.cat.head(g.props()) {
                f(ball(PieceKind::CatHead, if dead { 0 } else { BOTH }, x, y, 200.0));
            }
            if let Some(r) = g.cat.paw.hitbox() {
                f(boxed(PieceKind::Paw, HAZARD, r));
            }
        }
    }
}

/// Todo lo que hay en la arena, de atras hacia adelante.
pub fn visit(g: &MouseState, f: &mut dyn FnMut(MousePiece)) {
    let p = g.props();
    boss(g, f);
    for side in 0..2 {
        for i in 0..PER_SIDE {
            if let Some((x, y)) = g.saws.center(p, side, i) {
                f(MousePiece { variant: side as u8, ..ball(PieceKind::Saw, HAZARD, x, y, saws::RADIUS) });
            }
        }
    }
    for (i, gh) in g.ghosts.list.iter().enumerate() {
        if gh.stage != ghosts::GhostStage::Unspawned {
            let (dx, dy, hw, hh) = GHOST_BOX;
            let roles = if gh.hittable() { BOTH } else { 0 };
            let b = boxed(PieceKind::Ghost, roles, (gh.x + dx * gh.x.signum(), gh.y + dy, hw, hh));
            f(MousePiece { id: i as u8, variant: gh.stage as u8, pink: gh.pink, t: gh.t as f32 * DT, ..b });
        }
    }
    for (i, s) in g.springs.iter().enumerate().filter(|(_, s)| s.on) {
        let (dx, dy, hw, hh) = shots::SPRING_BOX;
        let b = boxed(PieceKind::Spring, 0, (s.x + dx, s.y + dy, hw, hh));
        f(MousePiece { id: i as u8, pink: s.parryable(), variant: (s.dying > 0) as u8, ..b });
    }
    for (i, c) in g.cherries.active().iter().enumerate() {
        match c.kind {
            shots::BOMB => f(ball(PieceKind::Cherry, HAZARD, c.x, c.y, shots::BOMB_RADIUS)),
            shots::BURST => f(ball(PieceKind::CherryBurst, 0, c.x, c.y, shots::BOMB_RADIUS)),
            shots::CHILD => {
                let (dx, dy, hw, hh) = shots::CHILD_BOX;
                let dir = c.vx.signum();
                let b = boxed(PieceKind::CherryChild, HAZARD, (c.x + dx * dir, c.y + dy, hw, hh));
                f(MousePiece { id: i as u8, variant: (dir > 0.0) as u8, ..b });
            }
            _ => {}
        }
    }
    for (i, s) in g.shots.active().iter().enumerate().filter(|(_, s)| s.kind != 0) {
        let kind = match s.tag {
            shots::CATAPULT => PieceKind::CatapultBall,
            shots::GHOST_BALL => PieceKind::GhostBall,
            _ => PieceKind::BallHalf,
        };
        let b = ball(kind, HAZARD, s.x, s.y, s.r);
        f(MousePiece { id: i as u8, pink: s.kind == 2, variant: s.bounces, ..b });
    }
    for d in g.debris.active().iter().filter(|d| d.alive) {
        f(ball(PieceKind::Debris, HAZARD, d.x, d.y, claw::DEBRIS_RADIUS));
    }
}
