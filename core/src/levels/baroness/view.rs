//! Lo que hace falta para dibujar un cuadro de la Baronesa, sin tocar la simulacion.
//!
//! `BaronessView` es `#[repr(C)]`, `Copy` y sin punteros. Las piezas van de atras hacia adelante, en coordenadas del
//! mundo, y sus medidas son las de la caja de golpe.
use super::candy_corn::{N_CORN, mini_box};
use super::jawbreaker::MINI_RADIUS;
use super::shots::{GUMBALL, SPLASH};
use super::*;

/// Plataforma + castillo (3) + resto de un minijefe + jefe (10) + bolas chicas + maices + gomitas + proyectiles +
/// cabezas + menta.
pub const MAX_PIECES: usize = 1 + 3 + 1 + 10 + 2 * jawbreaker::MAX_MINIS + N_CORN + N_BEANS + N_SHOTS + N_HEADS + 1;

/// Que es cada pieza (`BaronessPiece::kind`).
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    Platform = 1,
    /// La Baronesa asomada arriba (`action` de la vista dice su pose).
    Baroness = 2,
    /// La Baronesa y el frente del castillo al perseguir.
    ChaseBaroness = 3,
    CastleWall = 4,
    /// Minijefe vencido: `variant` es su id (1..5).
    Husk = 5,
    /// Caja de un minijefe: `variant` es su id (1..5).
    Mini = 6,
    MiniJawbreaker = 7,
    MiniCandyCorn = 8,
    Jellybean = 9,
    /// Bola del racimo: `variant` 0..2 (la 2 es la rosa).
    Bunch = 10,
    Gumball = 11,
    Splash = 12,
    TossedHead = 13,
    Peppermint = 14,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct BaronessPiece {
    pub x: f32,
    pub y: f32,
    /// Semiejes; en un circulo los dos son el radio.
    pub half_w: f32,
    pub half_h: f32,
    /// Reloj de la pieza.
    pub t: f32,
    pub kind: PieceKind,
    pub variant: u8,
    pub circle: bool,
    /// Se puede parrear.
    pub pink: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct BaronessView {
    /// Vida que le queda a la pelea entera (minijefes y castillo) y la total.
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Transform del minijefe en turno (0, 0 si no hay).
    pub boss_x: f32,
    pub boss_y: f32,
    /// -1 si el cupcake mira a la derecha; 1 en lo demas.
    pub boss_scale: f32,
    /// Reloj de la puerta, de la Baronesa y de la persecucion.
    pub gate_t: f32,
    pub baroness_t: f32,
    pub chase_t: f32,
    pub difficulty: u8,
    /// `Stage`: 0 minijefes, 1 Baronesa asomada (Simple), 2 transformacion, 3 persecucion.
    pub stage: u8,
    /// Puerta: 0 presentacion, 1 cerrada, 2 abriendo, 3 abierta, 4 cerrando.
    pub gate: u8,
    /// Baronesa: 0 escondida, 1 asomando, 2 asomada, 3 escondiendose, 4 rabieta.
    pub action: u8,
    /// Minijefe en turno (1..5, 0 ninguno).
    pub boss_id: u8,
    /// Boca del castillo: 0 cerrada, 1 por abrir, 2 abierta, 3 cerrando.
    pub teeth: u8,
    pub vulnerable: bool,
    pub dead: bool,
    pub n_pieces: u16,
    pub pieces: [BaronessPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<BaronessPiece>() == 24);
const _: () = assert!(MAX_PIECES == 72);
const _: () = assert!(core::mem::size_of::<BaronessView>() == 1776);

impl BaronessView {
    pub fn pieces(&self) -> &[BaronessPiece] {
        &self.pieces[..(self.n_pieces as usize).min(MAX_PIECES)]
    }

    fn push(&mut self, kind: PieceKind, variant: u8, b: PlacedBox, t: f32, pink: bool) {
        let n = self.n_pieces as usize;
        if n >= MAX_PIECES {
            return;
        }
        let (half_w, half_h, circle) = match b.shape {
            Shape::Box { hw, hh } => (hw, hh, false),
            Shape::Circle { r } => (r, r, true),
        };
        self.pieces[n] = BaronessPiece { x: b.x, y: b.y, half_w, half_h, t, kind, variant, circle, pink };
        self.n_pieces += 1;
    }

    /// El cuadro actual de `LEVEL_BARONESS`.
    pub fn of(state: &GameState) -> Self {
        let g = game_ref(state);
        let (boss_x, boss_y) = g.boss.pos();
        let mut v = BaronessView {
            hp: state.enemy.hp,
            max_hp: state.enemy.max_hp,
            hit_flash: state.enemy.hit_flash,
            boss_x,
            boss_y,
            boss_scale: if let Mini::Cupcake(c) = &g.boss { c.scale() } else { 1.0 },
            gate_t: g.castle.t,
            baroness_t: g.baroness.t,
            chase_t: g.chase.t,
            difficulty: g.difficulty,
            stage: g.stage as u8,
            gate: g.castle.gate as u8,
            action: g.baroness.pose as u8,
            boss_id: g.boss.id(),
            teeth: g.chase.teeth as u8,
            vulnerable: g.main_box().is_some() && !g.life.dead,
            dead: g.life.dead,
            n_pieces: 0,
            pieces: [BaronessPiece::default(); MAX_PIECES],
        };
        v.fill(g);
        v
    }

    fn fill(&mut self, g: &BaronessState) {
        use PieceKind as K;
        let top = g.platform.top_y();
        self.push(K::Platform, 0, boxes::rect(g.platform.x, top - 22.0, 184.67, 44.0, HitRole::Hurt), 0.0, false);
        if g.baroness.popped() {
            self.push(K::Baroness, 0, boxes::head_box(), g.baroness.t, false);
        }
        if matches!(g.stage, Stage::ChaseIntro | Stage::Chase) {
            self.push(K::ChaseBaroness, 0, boxes::chase_hurt_box(), g.chase.t, false);
            self.push(K::CastleWall, 0, boxes::castle_wall_box(), g.chase.t, false);
        }
        if g.husk.id != 0 {
            let at = boxes::ball(g.husk.x, g.husk.y, 0.0, HitRole::Hurt);
            self.push(K::Husk, g.husk.id, at, g.husk.t, false);
        }
        for b in g.boss_boxes().as_slice() {
            self.push(K::Mini, g.boss.id(), *b, 0.0, false);
        }
        for (x, y) in g.jaw_minis() {
            self.push(K::MiniJawbreaker, 0, boxes::ball(x, y, MINI_RADIUS, HitRole::Hazard), 0.0, false);
        }
        for m in g.corn.active().iter().filter(|m| m.alive) {
            self.push(K::MiniCandyCorn, 0, mini_box(m), m.t, false);
        }
        for b in g.beans.active().iter().filter(|b| b.alive) {
            self.push(K::Jellybean, 0, b.shape(), b.t, b.pink);
        }
        for p in g.shots.active() {
            let Some(b) = shots::shape(p) else { continue };
            let kind = match p.tag {
                GUMBALL => K::Gumball,
                SPLASH => K::Splash,
                _ => K::Bunch,
            };
            self.push(kind, p.tag, b, p.t, p.kind == 2);
        }
        for h in g.heads.active().iter().filter(|h| h.alive) {
            self.push(K::TossedHead, 0, h.shape(), 0.0, false);
        }
        if let Some(b) = g.chase.mint() {
            self.push(K::Peppermint, 0, b, g.chase.t, true);
        }
    }
}
