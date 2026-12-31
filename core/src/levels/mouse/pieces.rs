//! La lista unica de colliders de un cuadro: de aqui salen balas, dano, parry y contacto.
use super::attacks::Action;
use super::boxes::{self, Rel};
use super::broken::{Broken, FlameStep};
use super::can::CAN_Y;
use super::ghosts::BOX as GHOST_BOX;
use super::saws::{self, PER_SIDE};
use super::*;

/// Que es cada pieza.
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    Can,
    /// El canon o la carroceria levantada.
    CanTop,
    BrokenCan,
    Flame,
    Saw,
    CatHead,
    Paw,
    Ghost,
    Spring,
    Cherry,
    CherryBurst,
    CherryChild,
    CatapultBall,
    GhostBall,
    BallHalf,
    Debris,
}

#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Piece {
    pub kind: PieceKind,
    pub x: f32,
    pub y: f32,
    /// Semiejes; en un circulo los dos son el radio.
    pub half_w: f32,
    pub half_h: f32,
    pub circle: bool,
    /// Se puede parrear.
    pub pink: bool,
    /// Casilla dentro de su grupo.
    pub id: u8,
    /// `HURT` y `HAZARD`.
    pub roles: u8,
}

/// Recibe las balas del jugador.
pub const HURT: u8 = 1;
/// Lastima al tocarlo.
pub const HAZARD: u8 = 2;
const BOTH: u8 = HURT | HAZARD;

pub fn shape(p: &Piece) -> PlacedBox {
    let shape = if p.circle { Shape::Circle { r: p.half_w } } else { Shape::Box { hw: p.half_w, hh: p.half_h } };
    PlacedBox { x: p.x, y: p.y, shape, role: HitRole::Both }
}

fn boxed(kind: PieceKind, roles: u8, b: (f32, f32, f32, f32)) -> Piece {
    Piece { x: b.0, y: b.1, half_w: b.2, half_h: b.3, kind, roles, ..Piece::default() }
}

fn ball(kind: PieceKind, roles: u8, x: f32, y: f32, r: f32) -> Piece {
    Piece { x, y, half_w: r, half_h: r, kind, roles, circle: true, ..Piece::default() }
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

/// Caja relativa al raton de la lata rota, que puede ir en espejo.
fn on_rat(b: &Broken, r: Rel) -> (f32, f32, f32, f32) {
    (b.x + r.0 * b.scale, b.mouse_y() + r.1, r.2, r.3)
}

/// La caja principal del jefe de la fase (para `state.enemy`).
pub fn main_body(g: &MouseState) -> (f32, f32, f32, f32) {
    match g.stage {
        Stage::Can | Stage::Explode => on_can(g, can_body(g)),
        Stage::Broken | Stage::Transform => on_rat(&g.broken, boxes::MOUSE[0]),
        Stage::Cat => {
            let (x, y) = g.cat.head(g.props()).map_or((0.0, 200.0), |h| h.center());
            (x, y, 200.0, 200.0)
        }
    }
}

fn boss(g: &MouseState, f: &mut dyn FnMut(Piece)) {
    match g.stage {
        Stage::Can | Stage::Explode => {
            if !matches!(g.can.action, Action::Explode) {
                f(boxed(PieceKind::Can, BOTH, on_can(g, can_body(g))));
                if let Some(r) = can_extra(g) {
                    f(boxed(PieceKind::CanTop, BOTH, on_can(g, r)));
                }
            }
        }
        Stage::Broken => {
            for r in boxes::MOUSE {
                f(boxed(PieceKind::BrokenCan, BOTH, on_rat(&g.broken, r)));
            }
            if g.broken.flame.step == FlameStep::On {
                for (side, boxes) in boxes::FLAMES.iter().enumerate() {
                    let root = boxes::flame_root(side, g.broken.scale);
                    let (x, y) = (g.broken.x + root.0, g.broken.mouse_y() + root.1);
                    for r in boxes {
                        f(boxed(PieceKind::Flame, HAZARD, (x + r.0, y + r.1, r.2, r.3)));
                    }
                }
            }
        }
        // mientras espera a que se la coman ya no pega ni recibe
        Stage::Transform => {}
        Stage::Cat => {
            if let Some(h) = g.cat.head(g.props()) {
                let (x, y) = h.center();
                f(ball(PieceKind::CatHead, BOTH, x, y, 200.0));
            }
            if let Some(r) = g.cat.paw.hitbox() {
                f(boxed(PieceKind::Paw, HAZARD, r));
            }
        }
    }
}

/// Todo lo que se puede tocar. Tras el K.O. ya no hay nada: lo que queda en el aire solo se ve.
pub fn visit(g: &MouseState, f: &mut dyn FnMut(Piece)) {
    if g.life.dead {
        return;
    }
    let p = g.props();
    boss(g, f);
    for side in 0..2 {
        for i in 0..PER_SIDE {
            if let Some((x, y)) = g.saws.center(p, side, i) {
                f(ball(PieceKind::Saw, HAZARD, x, y, saws::RADIUS));
            }
        }
    }
    for (i, gh) in g.ghosts.list.iter().enumerate().filter(|(_, gh)| gh.hittable()) {
        let (dx, dy, hw, hh) = GHOST_BOX;
        let b = boxed(PieceKind::Ghost, BOTH, (gh.x + dx * gh.x.signum(), gh.y + dy, hw, hh));
        f(Piece { id: i as u8, ..b });
    }
    for (i, s) in g.springs.iter().enumerate().filter(|(_, s)| s.parryable()) {
        let (dx, dy, hw, hh) = shots::SPRING_BOX;
        let b = boxed(PieceKind::Spring, 0, (s.x + dx, s.y + dy, hw, hh));
        f(Piece { id: i as u8, pink: true, ..b });
    }
    for c in g.cherries.active() {
        match c.kind {
            shots::BOMB => f(ball(PieceKind::Cherry, HAZARD, c.x, c.y, shots::BOMB_RADIUS)),
            shots::BURST => {
                let (dx, dy, r) = shots::burst_circle(c.clock);
                f(ball(PieceKind::CherryBurst, HAZARD, c.x + dx, c.y + dy, r));
            }
            shots::CHILD => {
                let (dx, dy, hw, hh) = shots::child_box(c.clock);
                let dir = c.vx.signum();
                f(boxed(PieceKind::CherryChild, HAZARD, (c.x - dx * dir, c.y - dy * dir, hw, hh)));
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
        let x = if s.tag == shots::BALL_HALF { s.x + shots::BALL_HALF_OFFSET_X } else { s.x };
        f(Piece { id: i as u8, pink: s.kind == 2, ..ball(kind, HAZARD, x, s.y, s.r) });
    }
    for d in g.debris.active().iter().filter(|d| d.alive) {
        f(ball(PieceKind::Debris, HAZARD, d.x, d.y, claw::DEBRIS_RADIUS));
    }
}
