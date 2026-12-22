//! Lo que hace falta para dibujar un cuadro (`robot_view`): sin punteros y de tamano fijo.
use super::foes::{BOLT, TWISTY_SHOT};
use super::*;

/// En Expert las gemas viven 7 s: unas 190 a la vez como mucho.
pub const MAX_PIECES: usize = 200;

/// `RobotPiece::kind`.
#[allow(dead_code)]
pub const PIECE_NONE: u8 = 0;
pub const PIECE_BOLT: u8 = 1;
pub const PIECE_NUT: u8 = 2;
pub const PIECE_TWISTY_SHOT: u8 = 3;
pub const PIECE_BOMB: u8 = 4;
pub const PIECE_BLAST: u8 = 5;
pub const PIECE_SHOTBOT: u8 = 6;
pub const PIECE_ORB: u8 = 7;
pub const PIECE_ORB_LASER: u8 = 8;
pub const PIECE_GEM: u8 = 9;
pub const PIECE_BLOCK: u8 = 10;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct RobotPiece {
    pub kind: u8,
    /// 1 si se puede parrear.
    pub pink: u8,
    /// Gemas: 0 azul, 1 roja.
    pub variant: u8,
    pub _pad: u8,
    pub x: f32,
    pub y: f32,
    pub deg: f32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct RobotView {
    pub stage: u8,
    pub head_alive: u8,
    pub chest_alive: u8,
    pub hatch_alive: u8,
    pub heart_out: u8,
    /// 0 sin brazos, 1 retorcidos, 2 iman.
    pub arms: u8,
    pub laser_warn: u8,
    pub laser_on: u8,
    pub heli_on: u8,
    /// Paso del inventor (`inventor::DIVE`..`REST`).
    pub inventor_step: u8,
    pub gem_color: u8,
    pub n_pieces: u8,
    /// Cuadros dentro de la etapa.
    pub t: u32,
    pub root_x: f32,
    pub head_x: f32,
    pub head_y: f32,
    pub heart_x: f32,
    pub heart_y: f32,
    pub laser_deg: f32,
    pub arms_x: f32,
    pub arms_y: f32,
    /// Cabeza voladora (fase 2) o Dr. Kahl (fase 3).
    pub heli_x: f32,
    pub heli_y: f32,
    pub heli_dir: f32,
    pub pieces: [RobotPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<RobotPiece>() == 16);
const _: () = assert!(core::mem::size_of::<RobotView>() == 60 + 16 * MAX_PIECES);

impl RobotView {
    fn push(&mut self, kind: u8, pink: bool, variant: u8, (x, y): (f32, f32), deg: f32) {
        let n = self.n_pieces as usize;
        // lo que ya salio de la pantalla no ocupa sitio
        if n < MAX_PIECES && x.abs() < 760.0 && y.abs() < 820.0 {
            self.pieces[n] = RobotPiece { kind, pink: pink as u8, variant, _pad: 0, x, y, deg };
            self.n_pieces += 1;
        }
    }
}

pub(super) fn build(g: &RobotState) -> RobotView {
    let (gi, p) = (&g.giant, g.props());
    let (head_x, head_y, ..) = gi.head_box(g.frame);
    let (heart_x, heart_y, ..) = gi.heart_box();
    let inventor = g.stage == INVENTOR;
    let mut v = RobotView {
        stage: g.stage,
        head_alive: (gi.head_hp > 0.0) as u8,
        chest_alive: (gi.chest_hp > 0.0) as u8,
        hatch_alive: (gi.hatch_hp > 0.0) as u8,
        heart_out: gi.heart_out() as u8,
        arms: g.arms.kind * (g.arms.step > 0) as u8,
        laser_warn: gi.laser_warn as u8,
        laser_on: gi.laser_on as u8,
        heli_on: (g.stage == HELI && g.heli.on()) as u8,
        inventor_step: g.inv.step,
        gem_color: g.inv.color,
        n_pieces: 0,
        t: g.t,
        root_x: ROOT_X + gi.dx,
        head_x,
        head_y,
        heart_x,
        heart_y,
        laser_deg: gi.laser_deg,
        arms_x: g.arms.x,
        arms_y: g.arms.y,
        heli_x: if inventor { g.inv.x } else { g.heli.x },
        heli_y: if inventor { g.inv.y } else { g.heli.y },
        heli_dir: g.heli.dir,
        pieces: [RobotPiece::default(); MAX_PIECES],
    };
    for s in g.shots.active().iter().filter(|s| s.kind != 0) {
        let kind = match s.tag {
            BOLT => PIECE_BOLT,
            TWISTY_SHOT => PIECE_TWISTY_SHOT,
            _ => PIECE_NUT,
        };
        v.push(kind, false, 0, (s.x, s.y), super::super::proj::angle_of(s.vx, s.vy));
    }
    for b in g.bombs.iter().filter(|b| b.age != 0) {
        v.push(if b.blast > 0 { PIECE_BLAST } else { PIECE_BOMB }, false, 0, (b.x, b.y), b.deg);
    }
    for pos in g.bots.iter().filter_map(Shotbot::pos) {
        v.push(PIECE_SHOTBOT, false, 0, pos, 0.0);
    }
    for o in g.orbs.iter().filter(|o| o.age != 0) {
        v.push(PIECE_ORB, o.pink(), 0, (o.x, o.y), 0.0);
        for l in o.lasers(p).into_iter().flatten() {
            v.push(PIECE_ORB_LASER, false, 0, (l.0, l.1), 0.0);
        }
    }
    for b in g.inv.blocks.iter().filter(|b| b.age != 0) {
        v.push(PIECE_BLOCK, false, 0, b.pos(p), 0.0);
    }
    for w in g.inv.waves.iter().filter(|w| w.age != 0) {
        for i in (0..w.count(p)).filter(|i| w.gone & (1 << i) == 0) {
            let (x, y, deg) = w.bullet(p, i);
            v.push(PIECE_GEM, w.pink(i), w.color, (x, y), deg);
        }
    }
    v
}
