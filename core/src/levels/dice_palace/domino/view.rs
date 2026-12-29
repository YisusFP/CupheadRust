//! Lo que hace falta para dibujar un cuadro, sin tocar la simulacion.
use super::*;

/// Grupos de picos que caben a la vez en pantalla (y uno de margen).
pub const MAX_GROUPS: usize = 6;
/// Pajaros + bolas + efectos.
pub const MAX_PIECES: usize = N_BIRDS + N_BALLS + N_FX;
/// Un grupo mide 211 px desde su x: fuera de aqui no se ve.
const SPIKES_SEEN: (f32, f32) = (-820.0, 720.0);

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    /// `state` = clip (`bird::LEFT..DEATH`); `off` = las balas ya lo borraron y aun no empieza «Death».
    Bird = 1,
    /// `state` = color (`ball::BLUE..PINK`); `t` = segundos desde el ultimo rebote, para «Bounce».
    Ball = 2,
    /// `state` = `fx::HIT..POOF`.
    Fx = 3,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct DominoPiece {
    /// `transform` del objeto.
    pub x: f32,
    pub y: f32,
    /// Segundos en el clip.
    pub t: f32,
    /// Grados.
    pub rot: f32,
    /// Pajaro: la vida que le queda (`HitFlash` se enciende al bajar). Bola: segundos desde que nacio.
    pub life: f32,
    pub kind: PieceKind,
    pub state: u8,
    pub flip_x: bool,
    pub flip_y: bool,
    pub off: bool,
    pub pad: [u8; 3],
}

/// Un grupo de tres picos.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct SpikeGroup {
    pub x: f32,
    /// Segundos desde que cada pico empezo a derretirse; negativo = entero.
    pub melt: [f32; 3],
    /// Dibujo de cada uno: 0 = `Top1`, `Mid1`, `Btm1`; 1 = `Top2`, `Mid2`, `Btm2`.
    pub look: [u8; 3],
    pub pad: u8,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct DominoView {
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// `Domino`: sitio y segundos en el clip.
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// Las dos mitades del piso (`DicePalaceDomino_FloorPrefab`) y la semilla de sus fichas (cambia al dar la vuelta).
    pub floor_x: [f32; 2],
    pub floor_look: [u32; 2],
    pub floor_speed: f32,
    /// Segundos del clip de `MidGround` y centro de la pared.
    pub mid_t: f32,
    pub wall_x: f32,
    /// Contadores de sonido (`Cue`).
    pub cues: [u8; N_CUES],
    /// `pair::INTRO_START..DEATH`.
    pub clip: u8,
    pub difficulty: u8,
    pub dead: bool,
    pub n_groups: u8,
    pub n_pieces: u8,
    pub pad: [u8; 1],
    pub groups: [SpikeGroup; MAX_GROUPS],
    pub pieces: [DominoPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<DominoPiece>() == 28);
const _: () = assert!(core::mem::size_of::<SpikeGroup>() == 20);
const _: () = assert!(core::mem::size_of::<DominoView>() == 68 + 20 * MAX_GROUPS + 28 * MAX_PIECES);

impl DominoView {
    fn push(&mut self, piece: DominoPiece) {
        self.pieces[self.n_pieces as usize] = piece;
        self.n_pieces += 1;
    }

    pub fn of(state: &GameState) -> DominoView {
        let g = game_ref(state);
        let (x, y) = g.pair.at();
        let f = &g.floor;
        let mut v = DominoView {
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            x,
            y,
            t: g.pair.t,
            floor_x: f.at,
            floor_look: f.looks,
            floor_speed: f.speed,
            mid_t: f.mid_t,
            wall_x: curves::wall_x(f.mid_t),
            cues: g.cues,
            clip: g.pair.clip,
            difficulty: g.difficulty,
            dead: g.life.dead,
            n_groups: 0,
            n_pieces: 0,
            pad: [0; 1],
            groups: [SpikeGroup::default(); MAX_GROUPS],
            pieces: [DominoPiece::default(); MAX_PIECES],
        };
        for (half, n, x) in f.groups().filter(|g| (SPIKES_SEEN.0..SPIKES_SEEN.1).contains(&g.2)).take(MAX_GROUPS) {
            let melt = |dx: f32| {
                let past = floor::MELT_X - (x + dx);
                if past < 0.0 || f.speed <= 0.0 { -1.0 } else { past / f.speed }
            };
            let look = [0, 1, 2].map(|tooth| f.look(half, n, tooth));
            v.groups[v.n_groups as usize] = SpikeGroup { x, melt: floor::TEETH.map(melt), look, pad: 0 };
            v.n_groups += 1;
        }
        for b in g.birds.active().iter().filter(|b| b.on) {
            let off = b.shot && b.clip != bird::DEATH;
            v.push(DominoPiece {
                x: b.x,
                y: b.y,
                t: b.t,
                life: b.hp,
                kind: PieceKind::Bird,
                state: b.clip,
                off,
                ..Default::default()
            });
        }
        for b in g.balls.active().iter().filter(|b| b.look != 0) {
            let (t, rot, life) = (b.since, b.spin(), b.t);
            let base = DominoPiece { x: b.x, y: b.y, t, rot, life, ..Default::default() };
            v.push(DominoPiece { kind: PieceKind::Ball, state: b.look, ..base });
        }
        for e in g.fx.active().iter().filter(|e| e.kind != 0) {
            let base = DominoPiece { x: e.x, y: e.y, t: e.t, rot: e.rot, kind: PieceKind::Fx, ..Default::default() };
            v.push(DominoPiece { state: e.kind, flip_x: e.flip_x, flip_y: e.flip_y, ..base });
        }
        v
    }
}
