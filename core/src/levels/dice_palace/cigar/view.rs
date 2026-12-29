//! Lo que hace falta para dibujar un cuadro, sin tocar la simulacion.
use super::*;

pub const MAX_PIECES: usize = N_SPITS + N_GHOSTS;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    /// Espiral de humo.
    Spit = 1,
    Ghost = 2,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct CigarPiece {
    /// `transform` del objeto.
    pub x: f32,
    pub y: f32,
    /// Segundos en el clip.
    pub t: f32,
    pub kind: PieceKind,
    /// Espiral hacia la derecha: girada 180 grados en Z (de cabeza, no en espejo).
    pub flip: bool,
    pub pad: [u8; 2],
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct CigarView {
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// `transform` del jefe y segundos en el clip (el humo del teletransporte sale en 0,9583 y 1,4583 de `VANISH`).
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// `smoker::INTRO..DEATH_LOOP`.
    pub clip: u8,
    /// En espejo: mira a la derecha.
    pub flip: bool,
    /// Cenicero del jefe; en el otro se ve la ceniza (`leftAsh`, `rightAsh`).
    pub on_right: bool,
    pub dead: bool,
    pub difficulty: u8,
    pub n_pieces: u8,
    /// Contadores de sonido (`Cue`).
    pub cues: [u8; N_CUES],
    pub pad: u8,
    pub pieces: [CigarPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<CigarPiece>() == 16);
const _: () = assert!(core::mem::size_of::<CigarView>() == 40 + 16 * MAX_PIECES);

impl CigarView {
    fn push(&mut self, piece: CigarPiece) {
        self.pieces[self.n_pieces as usize] = piece;
        self.n_pieces += 1;
    }

    pub fn of(state: &GameState) -> CigarView {
        let g = game_ref(state);
        let b = &g.smoker;
        let mut v = CigarView {
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            x: b.x,
            y: smoker::Y,
            t: b.t,
            clip: b.clip,
            flip: b.turned,
            on_right: b.on_right,
            dead: g.life.dead,
            difficulty: g.difficulty,
            n_pieces: 0,
            cues: g.cues,
            pad: 0,
            pieces: [CigarPiece::default(); MAX_PIECES],
        };
        for s in g.spits.active().iter().filter(|s| s.on) {
            let flip = s.dir > 0.0;
            v.push(CigarPiece { x: s.x, y: s.y, t: s.t, kind: PieceKind::Spit, flip, pad: [0; 2] });
        }
        for o in g.ghosts.active().iter().filter(|o| o.on) {
            v.push(CigarPiece { x: o.x, y: o.y, t: o.t, kind: PieceKind::Ghost, ..Default::default() });
        }
        v
    }
}
