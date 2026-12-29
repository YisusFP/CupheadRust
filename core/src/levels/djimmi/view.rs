//! Lo que hace falta para dibujar un cuadro de Djimmi, sin tocar la simulacion.
//!
//! `DjimmiView` es `#[repr(C)]`, `Copy` y sin punteros (igual en PC y PSP). Las posiciones son las del `transform` de
//! Unity, que es el pivote de cada sprite; los angulos van en radianes.
use super::consts::PYRAMID_CLOSE;
use super::fx::N_FX;
use super::state::*;
use super::{anim, anim_props, game_ref, giant, pillars};
use crate::math::atan2f;
use crate::plane::view::PlaneView;
use crate::types::*;

pub const MAX_PIECES: usize = MAX_SHOTS + MAX_SWORDS + MAX_SPHINX + MAX_HALVES + MAX_MUMMIES + MAX_RINGS + N_FX;

/// `DjimmiPiece::kind`: 1..=9 son los `shots::T_*`, 40.. son `fx::FxKind` y estos.
pub const P_SWORD: u8 = 16;
pub const P_SPHINX: u8 = 17;
pub const P_HALF: u8 = 18;
pub const P_MUMMY: u8 = 19;
pub const P_RING: u8 = 20;
/// Esfinge que aun no se parte. Finito y chico: el dibujo pasa `angle` a grados y con `f32::MAX` se desbordaba (en
/// PSP, una excepcion de la FPU).
pub const SPHINX_WHOLE: f32 = 1000.0;

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct DjimmiPiece {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub angle: f32,
    /// Segundos desde que aparecio (en espadas y esfinges, en su paso actual).
    pub t: f32,
    pub kind: u8,
    /// Dibujo o paso de la pieza: joya, momia, ojo de arriba, paso de la espada, lado de la media esfinge.
    pub look: u8,
    pub pink: bool,
    /// Destello de golpe.
    pub flash: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct DjimmiColumn {
    pub x: f32,
    /// Sierra, en el mundo.
    pub saw_x: f32,
    pub saw_y: f32,
    pub on: bool,
    pub saw: bool,
    /// Bits de los bloques que son cabezas y de las que siguen vivas.
    pub heads: u8,
    pub alive: u8,
    /// Numero fijo: el bit 0 elige el sentido de giro y el 7 la base.
    pub look: u8,
    pub _pad: [u8; 3],
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct DjimmiPyramid {
    pub x: f32,
    pub y: f32,
    /// Reloj de los cuatro rayos (< 0 = ojo cerrado).
    pub beam_t: f32,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct DjimmiView {
    /// Djimmi: `anim::Clip` y su reloj.
    pub x: f32,
    pub y: f32,
    pub clip_t: f32,
    pub alpha: f32,
    pub carpet_x: f32,
    pub carpet_y: f32,
    pub carpet_alpha: f32,
    /// Relojes que valen menos de 0 cuando su dibujo no esta: humo de la entrada, espiral (y su salida) y manos.
    pub smoke_t: f32,
    pub spiral_t: f32,
    pub spiral_out: f32,
    pub hands_t: f32,
    pub orbit_t: f32,
    /// `pyramid.warning` y `beamDuration` de la dificultad, para los pasos del ojo.
    pub beam_warning: f32,
    pub beam_time: f32,
    /// Techo y suelo de las columnas, y su velocidad.
    pub hiero_y: f32,
    pub brick_y: f32,
    pub wall_speed: f32,
    pub tomb_x: f32,
    pub tomb_y: f32,
    pub tomb_t: f32,
    pub goop_x: f32,
    pub goop_y: f32,
    pub goop_t: f32,
    pub hat_x: f32,
    pub hat_y: f32,
    pub hat_t: f32,
    pub tiny_x: f32,
    pub tiny_y: f32,
    pub tiny_t: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Fracciones de vida de las fases (0 = no hay).
    pub thresholds: [f32; 3],
    pub stage_t: f32,
    /// `Stage` (0 intro .. 12 muerto).
    pub stage: u8,
    /// `anim::Clip`, y `Tomb`, `Goop`, `HatClip` y `TinyClip` de `anim_props`.
    pub clip: u8,
    pub tomb: u8,
    pub goop: u8,
    pub hat_on: bool,
    pub hat: u8,
    pub tiny_on: bool,
    pub tiny: u8,
    pub tiny_look: u8,
    pub tiny_flip: bool,
    pub tiny_flash: bool,
    pub skipped: bool,
    /// Etapa en la que cayo.
    pub died_in: u8,
    pub dead: bool,
    pub n_pieces: u8,
    pub _pad: u8,
    pub pyramids: [DjimmiPyramid; N_PYRAMIDS],
    pub columns: [DjimmiColumn; MAX_COLUMNS],
    pub plane: PlaneView,
    pub pieces: [DjimmiPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<DjimmiPiece>() == 28);
const _: () = assert!(core::mem::size_of::<DjimmiColumn>() == 20);
const _: () = assert!(MAX_PIECES == 67);
const _: () = assert!(core::mem::size_of::<DjimmiView>() == 276 + core::mem::size_of::<PlaneView>() + 28 * MAX_PIECES);

impl DjimmiView {
    pub fn of(state: &GameState) -> Self {
        let g = game_ref(state);
        let cards = (state.intro_state == INTRO_STATE_BATTLE).then_some(state.intro_timer);
        let body = anim::body(g, cards);
        let (carpet_x, carpet_y, carpet_alpha) = anim::carpet(g, cards);
        let (spiral_t, spiral_out) = anim::spiral(g);
        let (hiero_y, brick_y) = anim_props::walls(g);
        let (tomb, tomb_t) = anim_props::tomb(g);
        let (goop, goop_t, goop_away) = anim_props::goop(g);
        let (goop_x, goop_y) = super::coffin::goop_at(&g.coffin);
        let (hat, hat_t) = anim_props::hat(&g.hat);
        let tiny = anim_props::tiny(&g.tiny, g.clockwise);
        let mut v = DjimmiView {
            x: g.bx,
            y: g.by,
            clip_t: body.t,
            alpha: anim::body_alpha(g),
            carpet_x,
            carpet_y,
            carpet_alpha,
            smoke_t: anim::smoke(g, cards),
            spiral_t,
            spiral_out,
            hands_t: anim::hands(g),
            orbit_t: g.orbit_t,
            beam_warning: g.props.pyramid_warning,
            beam_time: g.props.beam_time,
            hiero_y,
            brick_y,
            wall_speed: g.props.obelisk_speed,
            tomb_x: g.coffin.x,
            tomb_y: g.coffin.y,
            tomb_t,
            goop_x: goop_x + goop_away,
            goop_y,
            goop_t,
            hat_x: g.hat.x,
            hat_y: g.hat.y,
            hat_t,
            tiny_x: g.tiny.x,
            tiny_y: g.tiny.y,
            tiny_t: tiny.t,
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            stage_t: g.st,
            stage: g.stage as u8,
            clip: body.clip as u8,
            tomb: tomb as u8,
            goop: goop as u8,
            hat_on: g.hat.on,
            hat: hat as u8,
            tiny_on: g.tiny.on,
            tiny: tiny.clip as u8,
            tiny_look: tiny.look,
            tiny_flip: tiny.flip,
            tiny_flash: g.tiny.flash > 0.0,
            skipped: g.skipped,
            died_in: g.died_in as u8,
            dead: g.life.dead,
            plane: PlaneView::of(&g.rig, cards.is_some() && !g.rig.intro_played),
            thresholds: [0.0; 3],
            n_pieces: 0,
            _pad: 0,
            pyramids: [DjimmiPyramid::default(); N_PYRAMIDS],
            columns: [DjimmiColumn::default(); MAX_COLUMNS],
            pieces: [DjimmiPiece::default(); MAX_PIECES],
        };
        for (slot, &th) in v.thresholds.iter_mut().zip(g.props.thresholds) {
            *slot = th;
        }
        for (slot, p) in v.pyramids.iter_mut().zip(&g.pyramids) {
            // los cuatro rayos de una piramide salen y acaban juntos
            let beam_t = match p.beams[0] {
                b if b.on => b.t,
                _ if g.orbit_t >= 0.0 && p.off_t < PYRAMID_CLOSE => {
                    let spec = giant::beam_spec(g.props.pyramid_warning, g.props.beam_time, 0);
                    spec.telegraph_secs + spec.active_secs + p.off_t
                }
                _ => -1.0,
            };
            *slot = DjimmiPyramid { x: p.x, y: p.y, beam_t };
        }
        for (slot, c) in v.columns.iter_mut().zip(g.columns.active()) {
            let alive = (0..5).filter(|&l| pillars::block_alive(c, l)).fold(0, |bits, l| bits | 1 << l);
            let (saw_x, saw_y) = (c.x + c.bx, c.by);
            *slot = DjimmiColumn {
                x: c.x,
                saw_x,
                saw_y,
                on: c.on,
                saw: c.ball,
                heads: c.heads,
                alive,
                look: c.look,
                _pad: [0; 3],
            };
        }
        v.fill(g);
        v
    }

    fn push(&mut self, p: DjimmiPiece) {
        if (self.n_pieces as usize) < MAX_PIECES {
            self.pieces[self.n_pieces as usize] = p;
            self.n_pieces += 1;
        }
    }

    fn fill(&mut self, g: &DjimmiState) {
        let still = |kind: u8, x: f32, y: f32, t: f32| DjimmiPiece { kind, x, y, t, ..DjimmiPiece::default() };
        for s in g.shots.active().iter().filter(|s| s.kind != 0) {
            let (vx, vy, look, pink, angle) = (s.vx, s.vy, s.bounces, s.kind == 2, atan2f(s.vy, s.vx));
            self.push(DjimmiPiece { vx, vy, look, pink, angle, ..still(s.tag, s.x, s.y, s.t) });
        }
        for s in g.swords.active().iter().filter(|s| s.on) {
            self.push(DjimmiPiece { angle: s.angle, look: s.stage, pink: s.pink, ..still(P_SWORD, s.x, s.y, s.t) });
        }
        for s in g.sphinxes.active().iter().filter(|s| s.on) {
            // `angle` lleva aqui lo que falta para partirse (solo cuando ya llego)
            let left = if s.stage == 2 { s.split_at - s.age } else { SPHINX_WHOLE };
            self.push(DjimmiPiece { look: s.stage, angle: left, ..still(P_SPHINX, s.x, s.y, s.age) });
        }
        for h in g.halves.active().iter().filter(|h| h.on) {
            let vx = h.dir * g.props.sphinx_split_speed;
            self.push(DjimmiPiece { vx, look: u8::from(h.dir > 0.0), ..still(P_HALF, h.x, h.y, h.t) });
        }
        for m in g.mummies.active().iter().filter(|m| m.m.alive) {
            let (angle, flash) = (atan2f(-m.body.vy, -m.body.vx), m.m.flash > 0.0);
            self.push(DjimmiPiece { look: m.kind, angle, flash, ..still(P_MUMMY, m.m.x, m.m.y, m.m.t) });
        }
        for r in g.rings.active().iter().filter(|r| r.on) {
            let (vx, vy, angle) = (r.vx, r.vy, r.angle);
            self.push(DjimmiPiece { vx, vy, angle, ..still(P_RING, r.x, r.y, r.t) });
        }
        for f in g.fx.active() {
            self.push(DjimmiPiece { angle: f.extra, look: f.look, ..still(f.kind as u8, f.x, f.y, f.t) });
        }
    }
}
