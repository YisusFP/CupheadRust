//! `BeeView`: todo lo que hace falta para dibujar un cuadro, sin punteros.
use super::airplane::{BOLT_R, Flight};
use super::chain::{SPIT_HW, spit_angle};
use super::guard::{BIT_R, BOMB_R, GRUNT_R};
use super::platforms::N_PLATFORMS;
use super::queen::{FOLLOWER_R, SEED_R, TRIANGLE_R};
use super::*;

pub const MAX_PLATFORMS: usize = 48;
pub const MAX_PIECES: usize = 80;

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq, Default)]
pub enum PieceKind {
    #[default]
    Bomb,
    /// Proyectil de la bomba (rosa si `pink`).
    BombBit,
    Grunt,
    /// El maletin que suelta una obrera.
    Briefcase,
    Triangle,
    /// Bala de una punta del triangulo.
    Seed,
    Follower,
    /// Bala de la cadena (`angle` = rumbo).
    Spit,
    /// Bala de turbina.
    Bolt,
    /// Sierra del avion (`r` = radio, o semiejes `r`×`h` girados `angle`).
    Saw,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct BeePiece {
    pub x: f32,
    pub y: f32,
    pub r: f32,
    pub h: f32,
    /// Grados.
    pub angle: f32,
    /// Cuadros de vida.
    pub t: u16,
    pub kind: PieceKind,
    pub pink: u8,
    /// 1 = mira a la derecha.
    pub facing: u8,
    /// Destello de golpe.
    pub flash: u8,
    pub _pad: [u8; 2],
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct BeePlatform {
    pub x: f32,
    /// Altura de la tapa.
    pub y: f32,
    pub half_w: f32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct BeeView {
    pub phase: u8,
    pub n_platforms: u8,
    pub n_pieces: u8,
    pub dead: u8,
    pub cam_x: f32,
    /// Desplazamiento de la miel y el fondo (px/s).
    pub scroll_speed: f32,
    /// Policia: posicion, hacia donde mira (1 = izquierda), paso (`guard::Step`) y cuadros en el.
    pub guard_x: f32,
    pub guard_y: f32,
    pub guard_side: f32,
    pub guard_t: u16,
    pub guard_step: u8,
    /// Reina: `queen::Act`, cuadros en el y lado.
    pub queen_act: u8,
    pub queen_x: f32,
    pub queen_y: f32,
    pub queen_side: f32,
    pub queen_t: u16,
    /// `queen::Attack`.
    pub queen_attack: u8,
    /// Cuerpo de la cadena y cabeza en pantalla (`body_y`, `head_y`).
    pub body_on: u8,
    pub body_y: f32,
    pub head_on: u8,
    /// Avion: `airplane::Flight`.
    pub plane_flight: u8,
    pub plane_right: u8,
    pub plane_pylon_right: u8,
    pub plane_x: f32,
    pub plane_y: f32,
    pub head_y: f32,
    pub plane_t: u16,
    pub _pad: [u8; 2],
    pub platforms: [BeePlatform; MAX_PLATFORMS],
    pub pieces: [BeePiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<BeePiece>() == 28);
const _: () = assert!(core::mem::size_of::<BeePlatform>() == 12);
const _: () = assert!(core::mem::size_of::<BeeView>() == 68 + 12 * MAX_PLATFORMS + 28 * MAX_PIECES);

impl BeeView {
    pub fn of(state: &GameState) -> Self {
        let g = game_ref(state);
        let (q, p, gd) = (&g.queen, &g.plane, &g.guard);
        let mut v = BeeView {
            phase: g.life.phase,
            n_platforms: 0,
            n_pieces: 0,
            dead: g.life.dead as u8,
            cam_x: g.cam_x,
            scroll_speed: g.platforms.speed,
            guard_x: gd.x,
            guard_y: gd.y,
            guard_side: gd.side,
            guard_t: gd.t,
            guard_step: gd.step as u8,
            queen_act: q.act as u8,
            queen_x: q.x,
            queen_y: q.y,
            queen_side: q.side,
            queen_t: q.t,
            queen_attack: q.attack as u8,
            body_on: g.chain_body().is_some() as u8,
            body_y: g.chain_body().unwrap_or(0.0),
            head_on: g.head().is_some() as u8,
            plane_flight: p.flight as u8,
            plane_right: p.right as u8,
            plane_pylon_right: p.pylon_right as u8,
            plane_x: p.x,
            plane_y: p.y,
            head_y: g.head().map_or(0.0, |h| h.1),
            plane_t: if matches!(p.flight, Flight::Swipe | Flight::SwipeHold) { p.swipe_t } else { p.t },
            _pad: [0; 2],
            platforms: [BeePlatform::default(); MAX_PLATFORMS],
            pieces: [BeePiece::default(); MAX_PIECES],
        };
        for i in 0..N_PLATFORMS {
            let Some((x, y, half_w)) = g.platforms.at(i) else { continue };
            if (-400.0..=420.0).contains(&y) && (v.n_platforms as usize) < MAX_PLATFORMS {
                v.platforms[v.n_platforms as usize] = BeePlatform { x, y, half_w };
                v.n_platforms += 1;
            }
        }
        g.push_pieces(&mut v);
        v
    }

    pub fn pieces(&self) -> &[BeePiece] {
        &self.pieces[..self.n_pieces as usize]
    }

    fn push(&mut self, piece: BeePiece) {
        if (self.n_pieces as usize) < MAX_PIECES {
            self.pieces[self.n_pieces as usize] = piece;
            self.n_pieces += 1;
        }
    }
}

impl BeeState {
    fn push_pieces(&self, v: &mut BeeView) {
        let at = |kind, x, y, r| BeePiece { kind, x, y, r, ..BeePiece::default() };
        let pink = |p: &Proj| (p.kind == 2) as u8;
        for b in self.bombs.active().iter().filter(|b| b.alive) {
            let (x, y) = b.pos();
            v.push(BeePiece { t: b.t, ..at(PieceKind::Bomb, x, y, BOMB_R) });
        }
        for p in self.bits.active().iter().filter(|p| p.kind != 0) {
            v.push(BeePiece { pink: pink(p), ..at(PieceKind::BombBit, p.x, p.y, BIT_R) });
        }
        for g in self.grunts.active().iter().filter(|g| g.alive) {
            let kind = if g.case_t > 0 { PieceKind::Briefcase } else { PieceKind::Grunt };
            let (facing, flash) = ((g.dir > 0) as u8, (g.flash > 0.0) as u8);
            v.push(BeePiece { t: g.case_t, facing, flash, ..at(kind, g.x, g.y, GRUNT_R) });
        }
        for t in self.triangles.active().iter().filter(|t| t.alive) {
            v.push(BeePiece { t: t.t, angle: t.angle, ..at(PieceKind::Triangle, t.x, t.y, TRIANGLE_R) });
        }
        for p in self.seeds.active().iter().filter(|p| p.kind != 0) {
            v.push(BeePiece { pink: pink(p), ..at(PieceKind::Seed, p.x, p.y, SEED_R) });
        }
        for f in self.followers.active().iter().filter(|f| f.alive) {
            v.push(BeePiece { t: f.t, angle: f.heading, pink: 1, ..at(PieceKind::Follower, f.x, f.y, FOLLOWER_R) });
        }
        let chain = &self.props().chain;
        for s in self.spits.active().iter().filter(|s| s.alive) {
            let a = spit_angle(s.t, chain.time_x, chain.time_y);
            let angle = if s.side > 0 { a } else { 180.0 - a };
            v.push(BeePiece { t: s.t, angle, ..at(PieceKind::Spit, s.x, s.y, SPIT_HW) });
        }
        for b in self.bolts.active().iter().filter(|b| b.alive) {
            v.push(at(PieceKind::Bolt, b.x, b.y, BOLT_R));
        }
        for s in self.saws().iter().flatten() {
            let angle = s.angle * (180.0 / core::f32::consts::PI);
            v.push(BeePiece { h: s.hh, angle, ..at(PieceKind::Saw, s.x, s.y, s.hw) });
        }
    }
}
