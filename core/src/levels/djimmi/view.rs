//! Lo que hace falta para dibujar un cuadro. `#[repr(C)]`, `Copy` y sin punteros: igual en PC y en PSP.
use super::consts::*;
use super::shots::*;
use super::state::*;
use super::{giant, pillars};
use crate::types::*;

pub const MAX_PIECES: usize = 160;

/// Que es cada pieza (`ViewPiece::kind`).
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    /// Djimmi del cofre.
    Genie = 1,
    Coffin = 2,
    Heart = 3,
    Marionette = 4,
    Giant = 5,
    Sword = 6,
    Gem = 7,
    GemBig = 8,
    Sphinx = 9,
    SphinxHalf = 10,
    MiniCat = 11,
    Skull = 12,
    Block = 13,
    Head = 14,
    Bouncer = 15,
    Mummy = 16,
    HeartShot = 17,
    Hat = 18,
    PuppetShot = 19,
    SpreadShot = 20,
    HatShot = 21,
    Tiny = 22,
    TinyShot = 23,
    Pyramid = 24,
    /// `angle` en radianes, `x`/`y` es el origen y `half_w` el largo; `variant` 0 = aviso, 1 = daña.
    Beam = 25,
    Ring = 26,
    PlayerEx = 27,
    PlayerBomb = 28,
    PlayerBoom = 29,
    PlayerBombEx = 30,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct ViewPiece {
    pub x: f32,
    pub y: f32,
    pub half_w: f32,
    pub half_h: f32,
    /// Radianes.
    pub angle: f32,
    /// Reloj de la pieza.
    pub t: f32,
    pub kind: PieceKind,
    pub variant: u8,
    pub pink: bool,
    pub flash: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct DjimmiView {
    pub boss_x: f32,
    pub boss_y: f32,
    pub boss_hp: f32,
    pub boss_max_hp: f32,
    /// Segundos en la etapa.
    pub stage_t: f32,
    pub plane_x: f32,
    pub plane_y: f32,
    pub plane_rotation: f32,
    pub plane_anim_t: f32,
    /// Sonidos del jugador (bits `plane::sfx::PSFX_*`).
    pub psfx: u32,
    /// `Stage` (0 intro .. 13 muerto).
    pub stage: u8,
    pub phase: u8,
    pub plane_anim: u8,
    pub plane_health: u8,
    pub plane_shrunk: bool,
    pub plane_invulnerable: bool,
    /// Sprite del avion apagado hasta PlayIntro.
    pub plane_hidden: bool,
    pub pyramids_clockwise: bool,
    pub n_pieces: u16,
    pub pieces: [ViewPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<ViewPiece>() == 28);
const _: () = assert!(MAX_PIECES == 160);
const _: () = assert!(core::mem::size_of::<DjimmiView>() == 4532);

impl DjimmiView {
    fn push(&mut self, kind: PieceKind, r: (f32, f32, f32, f32)) -> &mut ViewPiece {
        let i = (self.n_pieces as usize).min(MAX_PIECES - 1);
        self.n_pieces = (i + 1) as u16;
        self.pieces[i] = ViewPiece { x: r.0, y: r.1, half_w: r.2, half_h: r.3, kind, ..ViewPiece::default() };
        &mut self.pieces[i]
    }

    pub fn of(state: &GameState) -> Self {
        let g = super::game_ref(state);
        let m = &g.rig.plane.motor;
        let mut v = DjimmiView {
            boss_x: g.bx,
            boss_y: g.by,
            boss_hp: g.life.hp,
            boss_max_hp: g.life.max_hp,
            stage_t: g.st,
            plane_x: m.x,
            plane_y: m.y,
            plane_rotation: g.rig.plane.rotation,
            plane_anim_t: g.rig.plane.anim.t,
            psfx: g.rig.psfx,
            stage: g.stage as u8,
            phase: g.life.phase,
            plane_anim: g.rig.plane.anim.state,
            plane_health: g.rig.plane.status.health.clamp(0, 255) as u8,
            plane_shrunk: g.rig.plane.shrunk(),
            plane_invulnerable: g.rig.plane.invulnerable(),
            plane_hidden: state.intro_state == INTRO_STATE_BATTLE && !g.rig.intro_played,
            pyramids_clockwise: g.clockwise,
            n_pieces: 0,
            pieces: [ViewPiece::default(); MAX_PIECES],
        };
        v.bosses(g, state.enemy.hit_flash > 0.0);
        v.hazards(g);
        v.player(g);
        v
    }

    fn bosses(&mut self, g: &DjimmiState, flash: bool) {
        let body = match g.stage {
            Stage::Intro | Stage::Treasure | Stage::TreasureExit | Stage::ToPuppet => Some(PieceKind::Genie),
            Stage::Morph | Stage::Marionette | Stage::PuppetLeave => Some(PieceKind::Marionette),
            Stage::GiantIntro if g.st < 100.0 => Some(PieceKind::Marionette),
            Stage::GiantIntro | Stage::Giant => Some(PieceKind::Giant),
            _ => None,
        };
        if let Some(kind) = body {
            let r = super::hits::boss_box(g).unwrap_or((g.bx, g.by, 0.0, 0.0));
            let p = self.push(kind, (g.bx, g.by, r.2, r.3));
            (p.t, p.flash) = (g.st, flash);
        }
        if matches!(g.stage, Stage::Coffin | Stage::CoffinExit) {
            let c = &g.coffin;
            self.push(PieceKind::Coffin, (c.x, c.y, TOMB_BOX.2, TOMB_BOX.3)).t = g.st;
            if c.open {
                let (x, y) = super::coffin::goop_at(c);
                let p = self.push(PieceKind::Heart, (x, y, GOOP_BOX.2, GOOP_BOX.3));
                (p.t, p.flash) = (c.attack_t, flash);
            }
        }
        if g.hat.on {
            let p = self.push(PieceKind::Hat, (g.hat.x, g.hat.y, HAT_R, HAT_R));
            p.angle = g.hat.rot.to_radians();
        }
        if g.tiny.on {
            let p = self.push(PieceKind::Tiny, (g.tiny.x, g.tiny.y, TINY_BOX.2, TINY_BOX.3));
            (p.t, p.variant) = (g.tiny.t, g.tiny.stage);
        }
    }

    fn hazards(&mut self, g: &DjimmiState) {
        for s in g.shots.active().iter().filter(|s| s.kind != 0) {
            let kind = match s.tag {
                T_GEM => PieceKind::Gem,
                T_GEM_BIG => PieceKind::GemBig,
                T_MINI => PieceKind::MiniCat,
                T_SKULL => PieceKind::Skull,
                T_PUPPET => PieceKind::PuppetShot,
                T_SPREAD => PieceKind::SpreadShot,
                T_CHILD => PieceKind::HatShot,
                T_HEART => PieceKind::HeartShot,
                _ => PieceKind::TinyShot,
            };
            let p = self.push(kind, (s.x, s.y, s.r, s.r));
            (p.t, p.pink, p.angle) = (s.t, s.kind == 2, crate::math::atan2f(s.vy, s.vx));
            // en las joyas, la variante elige el tamaño (indice de GEM_SHAPES)
            p.variant = s.bounces;
        }
        for s in g.swords.active().iter().filter(|s| s.on) {
            let p = self.push(PieceKind::Sword, (s.x, s.y, SWORD_BOX.2, SWORD_BOX.3));
            (p.t, p.pink, p.angle, p.variant) = (s.t, s.pink, s.angle, s.stage);
        }
        for s in g.sphinxes.active().iter().filter(|s| s.on) {
            let p = self.push(PieceKind::Sphinx, (s.x, s.y, SPHINX_HALF.0, SPHINX_HALF.1));
            (p.t, p.variant) = (s.t, s.stage);
        }
        for h in g.halves.active().iter().filter(|h| h.on) {
            let p = self.push(PieceKind::SphinxHalf, (h.x, h.y, HALF_HALF.0, HALF_HALF.1));
            p.variant = (h.dir > 0.0) as u8;
        }
        for c in g.columns.active().iter().filter(|c| c.on) {
            for l in (0..5).filter(|&l| pillars::block_alive(c, l)) {
                let (x, y) = pillars::block_at(c, l);
                let head = c.heads & (1 << l) != 0;
                let kind = if head { PieceKind::Head } else { PieceKind::Block };
                self.push(kind, (x, y, BLOCK_HALF.0, BLOCK_HALF.1));
            }
            if c.ball {
                self.push(PieceKind::Bouncer, (c.x + c.bx, c.by, BALL_R, BALL_R));
            }
        }
        for m in g.mummies.active().iter().filter(|m| m.m.alive) {
            let p = self.push(PieceKind::Mummy, super::hits::mummy_box(m));
            (p.t, p.pink, p.flash, p.variant) = (m.m.t, m.pink, m.m.flash > 0.0, m.kind);
        }
        for r in g.rings.active().iter().filter(|r| r.on && r.drop) {
            let p = self.push(PieceKind::Ring, (r.dx, r.dy, RING_HALF.0, RING_HALF.1));
            (p.t, p.angle) = (r.t, r.angle);
        }
        if g.orbit_t >= 0.0 {
            for (i, y) in g.pyramids.iter().enumerate() {
                let p = self.push(PieceKind::Pyramid, (y.x, y.y, PYRAMID_BOX.2, PYRAMID_BOX.3));
                (p.t, p.variant) = (g.orbit_t, i as u8 + 1);
                for (arm, beam) in y.beams.iter().enumerate() {
                    let spec = giant::beam_spec(g.props.pyramid_warning, g.props.beam_time, arm);
                    if let Some(q) = beam.pose(&spec, (y.x, y.y)) {
                        let p = self.push(PieceKind::Beam, (q.x, q.y, q.length, q.width * 0.5));
                        (p.t, p.angle, p.variant) = (beam.t, q.angle.to_radians(), q.active as u8);
                    }
                }
            }
        }
    }

    fn player(&mut self, g: &DjimmiState) {
        let a = &g.rig.arsenal;
        for e in a.ex.iter().filter(|e| e.active) {
            let (ox, oy, hw, hh) = e.collider();
            self.push(PieceKind::PlayerEx, (e.x + ox, e.y + oy, hw, hh)).t = e.life;
        }
        for b in a.bombs.iter().filter(|b| b.active) {
            self.push(PieceKind::PlayerBomb, (b.x, b.y, 22.0, 12.0));
        }
        for b in a.booms.iter().filter(|b| b.active) {
            self.push(PieceKind::PlayerBoom, (b.x, b.y, 60.0, 60.0)).t = b.t;
        }
        for b in a.bex.iter().filter(|b| b.active) {
            let (x, y, hw, hh, angle) = b.obb();
            self.push(PieceKind::PlayerBombEx, (x, y, hw, hh)).angle = angle;
        }
    }
}
