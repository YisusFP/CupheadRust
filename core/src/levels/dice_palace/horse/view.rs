//! Lo que hace falta para dibujar un cuadro, sin tocar la simulacion.
use super::*;
use crate::plane::view::PlaneView;

/// El caballo, regalos, herraduras y, por cada caballito, el y su jinete.
pub const MAX_PIECES: usize = 1 + MAX_GIFTS + MAX_SHOES + 2 * MAX_RIDERS;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    /// `state` = clip (`gifts::HIDDEN..DEATH`).
    Boss = 1,
    /// `state` = `gifts::FLY`, `TICK` o `WRAP` (se desarma).
    Gift = 2,
    /// `state` = 1 normal, 2 rosa; `look` = angulo / 45.
    Shoe = 3,
    /// `state` = `riders::RUN` o `BACK` (por el fondo: a media escala y volteado); `look` = dibujo (1 o 2).
    Rider = 4,
    /// `state` = `riders::SIT..LEAP`; `look` = dibujo (1 a 3; 4 el embozado) y, en los 5 bits altos, su vida modulo 32:
    /// cambia con cada golpe y el dibujo destella.
    Jockey = 5,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct HorsePiece {
    /// `transform` del objeto.
    pub x: f32,
    pub y: f32,
    /// Segundos en el clip.
    pub t: f32,
    pub kind: PieceKind,
    pub state: u8,
    pub look: u8,
    /// Carril del caballito (0 el de atras) y bit 7 = va por el fondo.
    pub lane: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct HorseView {
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Contadores de sonido (`Cue`).
    pub cues: [u8; N_CUES],
    pub difficulty: u8,
    pub dead: bool,
    pub n_pieces: u8,
    pub pad: [u8; 3],
    pub pieces: [HorsePiece; MAX_PIECES],
    pub plane: PlaneView,
}

const _: () = assert!(core::mem::size_of::<HorsePiece>() == 16);
const _: () = assert!(core::mem::offset_of!(HorseView, plane) == 24 + 16 * MAX_PIECES);

impl HorseView {
    fn push(&mut self, piece: HorsePiece) {
        self.pieces[self.n_pieces as usize] = piece;
        self.n_pieces += 1;
    }

    pub fn of(state: &GameState) -> HorseView {
        let g = game_ref(state);
        let mut v = HorseView {
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            cues: g.cues,
            difficulty: g.difficulty,
            dead: g.life.dead,
            n_pieces: 0,
            pad: [0; 3],
            pieces: [HorsePiece::default(); MAX_PIECES],
            plane: PlaneView::of(&g.rig, state.intro_state == INTRO_STATE_BATTLE && !g.rig.intro_played),
        };
        let none = HorsePiece::default();
        let (x, y) = BOSS_AT;
        v.push(HorsePiece { x, y, t: g.boss.t, kind: PieceKind::Boss, state: g.boss.clip, ..none });
        for r in g.riders.active().iter().filter(|r| r.st != 0) {
            let lane = r.lane | if r.st == riders::RUN { 0 } else { 0x80 };
            let st = if r.st == riders::RUN { riders::RUN } else { riders::BACK };
            v.push(HorsePiece { x: r.x, y: r.y, t: r.t, kind: PieceKind::Rider, state: st, look: r.horse, lane });
            if r.act != riders::GONE {
                let kind = PieceKind::Jockey;
                let look = r.caddy | (r.hp.max(0.0) as u32 & 31) as u8 * 8;
                v.push(HorsePiece { x: r.jx, y: r.jy, t: r.jt, kind, state: r.act, look, lane });
            }
        }
        for p in g.gifts.active().iter().filter(|p| p.st != 0) {
            let st = if p.st == gifts::FLY || p.st == gifts::WRAP { p.st } else { gifts::TICK };
            v.push(HorsePiece { x: p.x, y: p.y, t: p.t, kind: PieceKind::Gift, state: st, ..none });
        }
        for p in g.shoes.active().iter().filter(|p| p.kind != 0) {
            v.push(HorsePiece { x: p.x, y: p.y, t: p.t, kind: PieceKind::Shoe, state: p.kind, look: p.tag, ..none });
        }
        v
    }
}
