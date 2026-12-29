//! Lo que hace falta para dibujar un cuadro, sin tocar la simulacion.
use super::*;

/// Cada bola con su sombra y su polvo, las balas, el efecto que se carga y el destello.
pub const MAX_PIECES: usize = 3 * N_BALLS + N_SHOTS + 2;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    /// `state` = clip (`balls::SMASH_START..FLIP_JUMP_BOIL`), `color` = tipo.
    Ball = 1,
    /// `DicePalaceEightBall_CueMen_Shadow` (4 cuadros y se queda en el ultimo).
    Shadow = 2,
    /// `DicePalaceEightBall_CueMen_Dust`: `Dust_Front` va 50,7 px mas abajo y `Dust_Back`, 9,4.
    Dust = 3,
    Shot = 4,
    /// `DicePalaceEightBall_Projectile_Effect`.
    Charge = 5,
    /// `DicePalaceEightBall_Effect`.
    Flash = 6,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct EightBallPiece {
    /// `transform` del objeto.
    pub x: f32,
    pub y: f32,
    /// Segundos en el clip.
    pub t: f32,
    /// Giro en grados, contra reloj.
    pub rot: f32,
    pub kind: PieceKind,
    pub state: u8,
    pub color: u8,
    pub flip_x: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct EightBallView {
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Segundos en el clip del jefe; en `DEATH`, desde el K.O. (tambien corre `Death_Splash`).
    pub t: f32,
    /// Contadores de sonido (`Cue`).
    pub cues: [u8; N_CUES],
    pub difficulty: u8,
    pub dead: bool,
    /// Clip del jefe (`mango::INTRO_START..DEATH`).
    pub clip: u8,
    pub n_pieces: u8,
    pub pad: [u8; 2],
    pub pieces: [EightBallPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<EightBallPiece>() == 20);
const _: () = assert!(core::mem::size_of::<EightBallView>() == 28 + 20 * MAX_PIECES);

impl EightBallView {
    fn push(&mut self, piece: EightBallPiece) {
        self.pieces[self.n_pieces as usize] = piece;
        self.n_pieces += 1;
    }

    pub fn of(state: &GameState) -> EightBallView {
        let g = game_ref(state);
        let m = &g.mango;
        let mut v = EightBallView {
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            t: m.t,
            cues: g.cues,
            difficulty: g.difficulty,
            dead: g.life.dead,
            clip: m.clip,
            n_pieces: 0,
            pad: [0; 2],
            pieces: [EightBallPiece::default(); MAX_PIECES],
        };
        let none = EightBallPiece::default();
        for b in g.balls.active().iter().filter(|b| b.on) {
            for (kind, (x, t)) in [(PieceKind::Shadow, b.shadow), (PieceKind::Dust, b.dust)] {
                if t >= 0.0 {
                    v.push(EightBallPiece { x, y: balls::GROUND, t, kind, ..none });
                }
            }
            v.push(EightBallPiece {
                x: b.x,
                y: b.y,
                t: b.t,
                kind: PieceKind::Ball,
                state: b.clip,
                color: b.kind,
                ..none
            });
        }
        for p in g.shots.active().iter().filter(|p| p.kind != 0) {
            let rot = super::super::super::proj::angle_of(p.vx, p.vy);
            v.push(EightBallPiece { x: p.x, y: p.y, t: p.t, rot, kind: PieceKind::Shot, ..none });
        }
        for (kind, t, flip_x) in [(PieceKind::Charge, m.charge, false), (PieceKind::Flash, m.flash, m.flash_flip)] {
            if t >= 0.0 {
                v.push(EightBallPiece { x: ROOT.0, y: ROOT.1, t, kind, flip_x, ..none });
            }
        }
        v
    }
}
