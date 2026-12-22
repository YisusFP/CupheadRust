//! Lo que hace falta para dibujar un cuadro de Grim, sin tocar la simulacion.
//!
//! `GrimView` es `#[repr(C)]`, `Copy` y sin punteros: en C++ es un `struct` con una lista de tamano fijo. Las posiciones
//! son las del `transform` de cada prefab, no las de sus colliders.
use super::marchers::*;
use super::*;

/// Nubes + meteoros + anillos + fuegos + bolas + balas + cola.
pub const MAX_PIECES: usize =
    clouds::N_CLOUDS + dragon::N_METEORS + dragon::N_RINGS + N_MARCHERS + heads::N_BALLS + heads::N_SPITS + 1;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    /// `state` = dibujo (0..2) * 4 + `cloud_state`.
    Cloud = 1,
    Meteor = 2,
    Ring = 3,
    Tail = 4,
    /// `state`: `marcher_clip`.
    Marcher = 5,
    /// `state` = 1: reventando.
    Fireball = 6,
    Spit = 7,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct GrimPiece {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    /// Segundos dentro de su clip.
    pub t: f32,
    /// Escala en x: los fuegos nacen creciendo y al saltar se voltean.
    pub scale: f32,
    pub kind: PieceKind,
    pub state: u8,
    /// Se puede parrear.
    pub pink: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct GrimView {
    /// `transform` del dragon.
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Segundos dentro de `clip` (negativo: aun no aparece).
    pub clip_t: f32,
    /// Rayos de los ojos mientras dispara anillos (negativo = apagados).
    pub eyes_t: f32,
    /// Silueta que cruza al fondo entre las fases 1 y 2; `dash_t` negativo = no esta.
    pub dash_x: f32,
    pub dash_y: f32,
    pub dash_t: f32,
    pub tongue_t: f32,
    pub breath_t: f32,
    /// Vuelta de las tres cabezas y del cuerpo.
    pub heads_t: f32,
    pub shot_t: f32,
    pub torch_t: f32,
    /// Segundos desde que se encendio o se apago la llamarada (`flame`).
    pub flame_t: f32,
    /// Saliva de la boca que acaba de disparar; negativo = no hay.
    pub spit_x: f32,
    pub spit_y: f32,
    pub spit_t: f32,
    /// Segundos de tormenta (negativo = aun es de dia).
    pub storm: f32,
    /// Integral de `DragonLevel.SPEED`: cuanto han corrido el fondo y la torre.
    pub scroll: f32,
    pub difficulty: u8,
    /// 0 derecha, 1 desfile, 2 tres cabezas.
    pub stage: u8,
    pub dead: bool,
    /// `anim::Clip`.
    pub clip: u8,
    /// `anim::Tongue`.
    pub tongue: u8,
    /// `marchers::BREATH_*`.
    pub breath: u8,
    /// Ataque de una cabeza: 0 ninguno, 1 y 2 la de abajo (arriba, abajo), 3 y 4 la de arriba.
    pub shot: u8,
    /// `heads::TorchStep`.
    pub torch: u8,
    /// 0 apagada, 1 encendida, 2 apagandose.
    pub flame: u8,
    pub n_pieces: u8,
    pub pieces: [GrimPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<GrimPiece>() == 28);
const _: () = assert!(MAX_PIECES == 83);
const _: () = assert!(core::mem::size_of::<GrimView>() == 2420);

const SHOT_SECS: f32 = 14.0 * anim::FRAME;

/// Estado del `Animator` de una nube: 0 arriba, 1 se hunde, 2 abajo, 3 vuelve. El segundo valor es el reloj del clip.
pub fn cloud_state(held: bool, t: f32) -> (u8, f32) {
    let press = if held { 2.0 } else { 7.0 } * anim::FRAME;
    match (held, t < press) {
        (true, true) => (1, t),
        (true, false) => (2, t - press),
        (false, true) => (3, t),
        (false, false) => (0, t - press),
    }
}

/// Clip de un fuego: 0 lider, 1 A, 2 B, 3 C, 4 y 5 se agacha, 6 se endereza, 7 y 8 salta.
fn marcher_clip(m: &Marcher, crouch: f32) -> (u8, f32) {
    const START: f32 = 6.0 * anim::FRAME;
    const TWO: f32 = 2.0 * anim::FRAME;
    match (m.mode, m.kind) {
        (CROUCH, _) if m.t < START => (4, m.t),
        // `Crouch_End` corre los dos ultimos cuadros antes de despegar
        (CROUCH, _) if m.t >= crouch - TWO => (6, m.t - crouch + TWO),
        (CROUCH, _) => (5, m.t - START),
        (JUMP, _) if m.t < TWO => (7, m.t),
        (JUMP, _) => (8, m.t - TWO),
        (_, LEADER) => (0, m.age),
        (_, JUMPER) => (2, m.age),
        (_, STOUT) => (3, m.age),
        _ => (1, m.age),
    }
}

fn shot(kind: PieceKind, p: &Proj) -> GrimPiece {
    GrimPiece { x: p.x, y: p.y, vx: p.vx, vy: p.vy, t: p.t, scale: 1.0, kind, pink: p.kind == 2, ..Default::default() }
}

impl GrimView {
    pub fn pieces(&self) -> &[GrimPiece] {
        &self.pieces[..(self.n_pieces as usize).min(MAX_PIECES)]
    }

    fn put(&mut self, piece: GrimPiece) {
        if let Some(slot) = self.pieces.get_mut(self.n_pieces as usize) {
            *slot = piece;
            self.n_pieces += 1;
        }
    }

    /// La vista de lo que hay ahora en `state`.
    pub fn of(state: &GameState) -> Self {
        let g = game_ref(state);
        let (h, off) = (&g.heads, (0.0, 0.0, -1.0));
        let (clip, clip_t) = g.base_clip(state);
        let (tongue, tongue_t) = g.tongue();
        let (flame, flame_t) = g.torch_clock().map_or((0, 0.0), |(on, t)| (if on { 1 } else { 2 }, t));
        let (spit_x, spit_y, spit_t) = g.spittle().unwrap_or(off);
        let crossing = if g.stage == DRAGON_STAGE && g.leaving { exit::dash(g.exit_t) } else { None };
        let (dash_x, dash_y, dash_t) = crossing.map_or(off, |(x, y)| (x, y, g.exit_t - exit::DASH_AT));
        let mut v = GrimView {
            x: g.x,
            y: g.y,
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            clip_t,
            eyes_t: g.eyes_t,
            dash_x,
            dash_y,
            dash_t,
            tongue_t,
            breath_t: g.breath.t,
            heads_t: g.t,
            shot_t: h.shot_t,
            torch_t: h.torch_t,
            flame_t,
            spit_x,
            spit_y,
            spit_t,
            storm: g.storm(),
            scroll: g.clouds.scroll(),
            difficulty: g.difficulty,
            stage: g.stage,
            dead: g.life.dead,
            clip,
            tongue: tongue as u8,
            breath: g.breath.stage,
            shot: if h.shot_t < SHOT_SECS { h.shot } else { 0 },
            torch: h.torch as u8,
            flame,
            n_pieces: 0,
            pieces: [GrimPiece::default(); MAX_PIECES],
        };
        v.put_scenery(g);
        v.put_shots(g);
        v
    }

    fn put_scenery(&mut self, g: &GrimState) {
        for c in g.clouds.pool.active().iter().filter(|c| c.alive) {
            let (pose, t) = cloud_state(c.held, c.t);
            let state = c.look * 4 + pose;
            let (vx, kind) = (c.dx * 60.0, PieceKind::Cloud);
            self.put(GrimPiece { x: c.x, y: c.y, vx, t, scale: 1.0, state, kind, ..Default::default() });
        }
        if g.tail.on {
            let (x, y, t) = (g.tail.x, g.tail.y, g.tail.sway);
            self.put(GrimPiece { x, y, t, scale: 1.0, kind: PieceKind::Tail, ..Default::default() });
        }
    }

    fn put_shots(&mut self, g: &GrimState) {
        for m in g.meteors.active().iter().filter(|m| !m.is_free()) {
            self.put(shot(PieceKind::Meteor, &m.body));
        }
        for r in g.rings.active().iter().filter(|r| r.kind != 0) {
            self.put(shot(PieceKind::Ring, r));
        }
        let p = g.props().marchers;
        for m in g.marchers.active().iter().filter(|m| m.kind != 0) {
            let ((x, y), (state, t)) = (m.pivot(), marcher_clip(m, crouch_secs(&p)));
            let (vx, vy) = match m.mode {
                JUMP => (m.body.vx, m.body.vy),
                CROUCH => (0.0, 0.0),
                _ => (p.speed, 0.0),
            };
            let side = if m.launch.0 < 0.0 { -1.0 } else { 1.0 };
            let scale = m.scale() * side;
            self.put(GrimPiece { x, y, vx, vy, t, scale, state, kind: PieceKind::Marcher, ..Default::default() });
        }
        for b in g.balls.active().iter().filter(|b| !b.is_free()) {
            let mut p = shot(PieceKind::Fireball, &b.body);
            if !b.foe.alive {
                (p.vx, p.vy, p.state, p.t) = (0.0, 0.0, 1, heads::POP_SECS - b.pop);
            }
            self.put(p);
        }
        for s in g.spits.active().iter().filter(|s| s.kind != 0) {
            self.put(shot(PieceKind::Spit, s));
        }
    }
}
