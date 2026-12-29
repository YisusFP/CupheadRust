//! Lo que hace falta para dibujar un cuadro, sin tocar la simulacion.
use super::*;

/// Conejo + plataforma + 7 calaveras + 9 cartas + polvo.
pub const MAX_PIECES: usize = 3 + ring::N_ORBS + CARDS_X.len();

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    /// `state` = clip (`boss::INTRO..DEATH`).
    Rabbit = 1,
    Platform = 2,
    /// `state` = 1 si es dorada.
    Orb = 3,
    /// `state` = palo (0 a 2) o 3 si es rosa; `alt` = clip de ataque.
    Card = 4,
    /// `Rabbit_Skull_Dust`.
    Dust = 5,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct RabbitPiece {
    /// `transform` del objeto.
    pub x: f32,
    pub y: f32,
    /// Segundos en el clip.
    pub t: f32,
    /// Opacidad (0 a 1).
    pub alpha: f32,
    /// Grados, contra el reloj.
    pub angle: f32,
    pub kind: PieceKind,
    pub state: u8,
    pub alt: bool,
    /// El clip va media vuelta adelantado.
    pub half: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct RabbitView {
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Contadores de sonido (`Cue`).
    pub cues: [u8; N_CUES],
    pub difficulty: u8,
    pub dead: bool,
    pub n_pieces: u8,
    pub pad: [u8; 2],
    pub pieces: [RabbitPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<RabbitPiece>() == 24);
const _: () = assert!(core::mem::size_of::<RabbitView>() == 28 + 24 * MAX_PIECES);

impl RabbitView {
    fn push(&mut self, kind: PieceKind, (x, y): (f32, f32), t: f32, rest: RabbitPiece) {
        self.pieces[self.n_pieces as usize] = RabbitPiece { x, y, t, kind, ..rest };
        self.n_pieces += 1;
    }

    pub fn of(state: &GameState) -> RabbitView {
        let g = game_ref(state);
        let mut v = RabbitView {
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            cues: g.cues,
            difficulty: g.difficulty,
            dead: g.life.dead,
            n_pieces: 0,
            pad: [0; 2],
            pieces: [RabbitPiece::default(); MAX_PIECES],
        };
        let plain = RabbitPiece { alpha: 1.0, ..RabbitPiece::default() };
        v.push(PieceKind::Rabbit, (604.0, 130.0), g.boss.t, RabbitPiece { state: g.boss.clip, ..plain });
        v.push(PieceKind::Platform, g.platform_at(), state.world_time, plain);
        for (x, y, gold) in g.ring.orbs() {
            let look = RabbitPiece { alpha: g.ring.alpha.min(1.0), angle: g.ring.tilt, state: gold as u8, ..plain };
            v.push(PieceKind::Orb, (x, y), g.ring.t, look);
        }
        for c in g.cards.iter().filter(|c| c.stage != cards::Stage::Off) {
            let state = if c.pink { 3 } else { c.suit };
            let look = RabbitPiece { alpha: c.alpha, state, alt: c.attacking, half: c.half, ..plain };
            v.push(PieceKind::Card, (c.x, c.y), c.t.max(0.0), look);
        }
        if g.dust.2 >= 0.0 {
            v.push(PieceKind::Dust, (g.dust.0, g.dust.1), g.dust.2, plain);
        }
        v
    }
}
