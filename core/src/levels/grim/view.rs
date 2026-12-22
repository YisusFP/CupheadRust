//! Lo que hace falta para dibujar un cuadro de Grim, sin tocar la simulacion.
//!
//! `GrimView` es `#[repr(C)]`, `Copy` y sin punteros: en C++ es un `struct` con una lista de tamano fijo.
use super::marchers::{BREATH_BOX, BREATH_FIRE, BREATH_WARN};
use super::*;

/// Nubes + meteoros + anillos + fuegos + bolas + balas + dragon, cola, aliento y lanzallamas.
pub const MAX_PIECES: usize =
    clouds::N_CLOUDS + dragon::N_METEORS + dragon::N_RINGS + marchers::N_MARCHERS + heads::N_BALLS + heads::N_SPITS + 4;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    /// Grim: `action` de la vista dice cual de sus tres formas es.
    Dragon = 1,
    /// `y` es el centro de su collider.
    Cloud = 2,
    Meteor = 3,
    Ring = 4,
    Tail = 5,
    /// `state`: 0 camina, 1 va a saltar, 2 agachado (aviso), 3 en el aire.
    Marcher = 6,
    /// `warning` mientras no lastima.
    Breath = 7,
    Fireball = 8,
    Spit = 9,
    Torch = 10,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct GrimPiece {
    pub x: f32,
    pub y: f32,
    /// Semiejes; en un circulo los dos son el radio.
    pub half_w: f32,
    pub half_h: f32,
    pub vx: f32,
    pub vy: f32,
    pub t: f32,
    pub kind: PieceKind,
    pub state: u8,
    /// Se puede parrear.
    pub pink: bool,
    /// Todavia no lastima.
    pub warning: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct GrimView {
    /// `transform` del dragon.
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    pub phase_t: f32,
    /// Segundos dentro del cambio de fase (0 = se esta peleando).
    pub transition: f32,
    pub difficulty: u8,
    /// 0 derecha, 1 desfile, 2 tres cabezas.
    pub stage: u8,
    pub vulnerable: bool,
    pub dead: bool,
    /// Cabeza que prepara una bola: 0 ninguna, 1 arriba, 2 abajo.
    pub head_windup: u8,
    pub n_pieces: u16,
    pub pieces: [GrimPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<GrimPiece>() == 32);
const _: () = assert!(MAX_PIECES == 86);
const _: () = assert!(core::mem::size_of::<GrimView>() == 2788);

fn round(kind: PieceKind, p: &Proj) -> GrimPiece {
    let pink = p.kind == 2;
    GrimPiece { x: p.x, y: p.y, half_w: p.r, half_h: p.r, vx: p.vx, vy: p.vy, t: p.t, kind, pink, ..Default::default() }
}

fn rect(kind: PieceKind, (x, y, half_w, half_h): (f32, f32, f32, f32)) -> GrimPiece {
    GrimPiece { x, y, half_w, half_h, kind, ..Default::default() }
}

impl GrimView {
    pub fn pieces(&self) -> &[GrimPiece] {
        &self.pieces[..(self.n_pieces as usize).min(MAX_PIECES)]
    }

    fn put(&mut self, piece: GrimPiece) {
        if let Some(slot) = self.pieces.get_mut(self.n_pieces as usize) {
            *slot = piece;
            self.n_pieces += 1;
        }
    }

    /// La vista de lo que hay ahora en `state`, de atras hacia adelante.
    pub fn of(state: &GameState) -> Self {
        let g = game_ref(state);
        let mut v = GrimView {
            x: g.x,
            y: g.y,
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            phase_t: g.t,
            transition: if g.leaving || g.entering { g.exit_t } else { 0.0 },
            difficulty: g.difficulty,
            stage: g.stage,
            vulnerable: g.boss_present(),
            dead: g.life.dead,
            head_windup: if g.heads.windup > 0.0 { 1 + u8::from(g.heads.low) } else { 0 },
            n_pieces: 0,
            pieces: [GrimPiece::default(); MAX_PIECES],
        };
        v.put(GrimPiece { x: g.x, y: g.y, t: g.t, kind: PieceKind::Dragon, state: g.stage, ..Default::default() });
        for c in g.clouds.pool.active().iter().filter(|c| c.alive) {
            let mut p = rect(PieceKind::Cloud, (c.center_x(), c.top() - 20.0, clouds::CLOUD_HALF_W, 20.0));
            p.vx = c.dx * 60.0;
            v.put(p);
        }
        if g.tail.on {
            let mut p = rect(PieceKind::Tail, hits::tail_box(&g.tail));
            (p.t, p.warning) = (g.tail.t, g.tail.warning());
            v.put(p);
        }
        for m in g.meteors.active().iter().filter(|m| !m.is_free()) {
            v.put(round(PieceKind::Meteor, &m.body));
        }
        for r in g.rings.active().iter().filter(|r| r.kind != 0) {
            v.put(round(PieceKind::Ring, r));
        }
        for m in g.marchers.active().iter().filter(|m| m.kind != 0) {
            let (x, y, r) = m.circle();
            let body = if m.kind == marchers::LEADER { m.leader_box() } else { (x, y, r, r) };
            let mut p = rect(PieceKind::Marcher, body);
            (p.t, p.state, p.warning) = (m.t, m.mode, m.mode == marchers::CROUCH);
            v.put(p);
        }
        if g.stage == MARCH_STAGE && matches!(g.breath.stage, BREATH_WARN | BREATH_FIRE) {
            let mut p = rect(PieceKind::Breath, BREATH_BOX);
            (p.t, p.warning) = (g.breath.t, g.breath.stage == BREATH_WARN);
            v.put(p);
        }
        for b in g.balls.active().iter().filter(|b| b.foe.alive) {
            let (x, y, r) = hits::ball_circle(b);
            v.put(round(PieceKind::Fireball, &Proj { x, y, r, ..b.body }));
        }
        for s in g.spits.active().iter().filter(|s| s.kind != 0) {
            v.put(round(PieceKind::Spit, s));
        }
        // el aviso muestra la caja completa; la llama, su collider del cuadro
        let warn = g.torch_pose().filter(|b| !b.active);
        let warn = warn.map(|b| (b.x + b.length * 0.5, b.y, b.length * 0.5, b.width * 0.5));
        if let Some(flame) = g.flame() {
            v.put(rect(PieceKind::Torch, flame));
        } else if let Some(full) = warn {
            v.put(GrimPiece { warning: true, ..rect(PieceKind::Torch, full) });
        }
        v
    }
}
