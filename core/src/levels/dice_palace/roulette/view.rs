//! Lo que hace falta para dibujar un cuadro, sin tocar la simulacion.
use super::*;

/// Ruleta + fichas + chorros + canicas.
pub const MAX_PIECES: usize = 1 + platforms::N_CHIPS + N_LAUNCHES + marbles::N_MARBLES;
/// `MarblesRoot` + el sitio del prefab, desde la ruleta.
const LAUNCH_AT: (f32, f32) = (65.0, 278.0);

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    /// `state` = clip (`wheel::INTRO..DEATH`).
    Wheel = 1,
    /// `state` = clip (`platforms::IDLE..BACK`; `BACK` es `FLIP` al reves).
    Chip = 2,
    /// `state` = `marbles::FALLING` o `SPLASH..`.
    Marble = 3,
    /// Canicas que salen hacia arriba.
    Launch = 4,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct RoulettePiece {
    /// `transform` del objeto.
    pub x: f32,
    pub y: f32,
    /// Segundos en el clip.
    pub t: f32,
    pub kind: PieceKind,
    pub state: u8,
    /// Ficha con los clips `A` (`isOffset`).
    pub offset: bool,
    /// Le acaban de pegar.
    pub lit: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct RouletteView {
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Contadores de sonido (`Cue`).
    pub cues: [u8; N_CUES],
    pub difficulty: u8,
    pub dead: bool,
    pub n_pieces: u8,
    /// El jugador ya cayo: el mezclador del original calla los efectos (`Snapshots.Death`).
    pub player_down: bool,
    pub pieces: [RoulettePiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<RoulettePiece>() == 16);
const _: () = assert!(core::mem::size_of::<RouletteView>() == 24 + 16 * MAX_PIECES);

impl RouletteView {
    fn push(&mut self, kind: PieceKind, (x, y): (f32, f32), t: f32, state: u8) -> &mut RoulettePiece {
        let piece = &mut self.pieces[self.n_pieces as usize];
        *piece = RoulettePiece { x, y, t, kind, state, ..Default::default() };
        self.n_pieces += 1;
        piece
    }

    pub fn of(state: &GameState) -> RouletteView {
        let g = game_ref(state);
        let mut v = RouletteView {
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            cues: g.cues,
            difficulty: g.difficulty,
            dead: g.life.dead,
            n_pieces: 0,
            player_down: state.hp <= 0,
            pieces: [RoulettePiece::default(); MAX_PIECES],
        };
        let w = &g.wheel;
        v.push(PieceKind::Wheel, (w.x, WHEEL_Y), w.t.max(0.0), w.clip).lit = state.enemy.hit_flash > 0.083 && !v.dead;
        for (chip, (x, offset)) in g.chips.iter().zip(platforms::PLACES) {
            v.push(PieceKind::Chip, (x, platforms::Y), chip.t, chip.clip).offset = offset;
        }
        for t in g.launches.iter().filter(|t| **t >= 0.0) {
            v.push(PieceKind::Launch, (w.x + LAUNCH_AT.0, LAUNCH_AT.1), *t, 0);
        }
        for m in g.marbles.active().iter().filter(|m| m.kind != 0) {
            v.push(PieceKind::Marble, (m.x, m.y), m.t, m.kind);
        }
        v
    }
}
