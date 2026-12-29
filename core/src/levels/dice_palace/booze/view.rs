//! Lo que hace falta para dibujar un cuadro, sin tocar la simulacion.
use super::*;

/// 3 bebidas + 3 aceitunas + chorros + pimientos.
pub const MAX_PIECES: usize = 6 + N_SPRAYS + N_SHOTS;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    /// `state` = clip (`drinks::INTRO..DEATH`).
    Decanter = 1,
    Martini = 2,
    Tumbler = 3,
    /// `state` = clip (`olives::APPEAR..DEATH`).
    Olive = 4,
    /// Chorro que cae.
    Spray = 5,
    Pimento = 6,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct BoozePiece {
    /// `transform` del objeto.
    pub x: f32,
    pub y: f32,
    /// Segundos en el clip.
    pub t: f32,
    /// Vida que le queda (bebidas y aceitunas): el dibujo saca de aqui el destello de las aceitunas.
    pub hp: f32,
    pub kind: PieceKind,
    pub state: u8,
    pub pink: bool,
    /// Le acaban de pegar.
    pub lit: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct BoozeView {
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Contadores de sonido (`Cue`).
    pub cues: [u8; N_CUES],
    pub difficulty: u8,
    pub dead: bool,
    pub n_pieces: u8,
    pub pad: [u8; 3],
    pub pieces: [BoozePiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<BoozePiece>() == 20);
const _: () = assert!(core::mem::size_of::<BoozeView>() == 28 + 20 * MAX_PIECES);

impl BoozeView {
    fn push(&mut self, piece: BoozePiece) {
        self.pieces[self.n_pieces as usize] = piece;
        self.n_pieces += 1;
    }

    pub fn of(state: &GameState) -> BoozeView {
        let g = game_ref(state);
        let mut v = BoozeView {
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            cues: g.cues,
            difficulty: g.difficulty,
            dead: g.life.dead,
            n_pieces: 0,
            pad: [0; 3],
            pieces: [BoozePiece::default(); MAX_PIECES],
        };
        let kinds = [PieceKind::Decanter, PieceKind::Martini, PieceKind::Tumbler];
        let at = [(536.0, 119.0), (219.0, 9.0), TUMBLER_AT];
        for (i, d) in g.drinks.iter().enumerate() {
            let lit = g.struck as usize == i && state.enemy.hit_flash > 0.083 && !d.dead;
            let ((x, y), t, hp) = (at[i], d.t, d.hp);
            let base = BoozePiece { x, y, t, hp, kind: kinds[i], state: d.clip, ..Default::default() };
            v.push(BoozePiece { lit, ..base });
        }
        for o in g.olives.iter().filter(|o| o.active) {
            let (hp, kind) = (o.hp, PieceKind::Olive);
            v.push(BoozePiece { x: o.x, y: o.y, t: o.t, hp, kind, state: o.clip, ..Default::default() });
        }
        for s in g.sprays.active().iter().filter(|s| s.on) {
            let t = s.tick as f32 / 60.0;
            v.push(BoozePiece { x: s.x, y: SPRAY_Y, t, kind: PieceKind::Spray, ..Default::default() });
        }
        for p in g.shots.active().iter().filter(|p| p.kind != 0) {
            let pink = p.kind == PIMENTO_PINK;
            v.push(BoozePiece { x: p.x, y: p.y, t: p.t, kind: PieceKind::Pimento, pink, ..Default::default() });
        }
        v
    }
}
