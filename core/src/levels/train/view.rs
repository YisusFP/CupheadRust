//! Lo que hace falta para dibujar un cuadro del Phantom Express, sin tocar la simulacion.
//!
//! `TrainView` es `#[repr(C)]`, `Copy` y sin punteros: en C++ es un `struct` con una lista de tamano fijo.
use super::*;

/// Ojos + calabazas y sus bloques + bloques sueltos + fantasmas + calaveras + fuegos + bombas + jefes y manos.
pub const MAX_PIECES: usize = specter::N_EYES
    + 2 * pumpkins::N_PUMPKINS
    + pumpkins::N_BRICKS
    + cannons::N_GHOSTS
    + cannons::N_SKULLS
    + engine::N_FIRES
    + engine::N_DROPS
    + 8;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    /// `state` = animacion (`specter::INTRO..DEATH`).
    Specter = 1,
    Eye = 2,
    /// `state` = 1 muriendo.
    Pumpkin = 3,
    Brick = 4,
    /// `state` = animacion de la cabeza del esqueleto.
    Skull = 5,
    /// `warning` mientras la palmada no lastima.
    Hand = 6,
    /// `state` = animacion (`ghouls::COMING..DYING`).
    Ghoul = 7,
    Bolt = 8,
    /// `state` = animacion (`cannons::RISING..DYING`); `vx` = angulo en grados.
    Ghost = 9,
    GhostSkull = 10,
    /// Corazon; `state` = puerta (`engine::CLOSED..CLOSING`).
    Heart = 11,
    /// Cola: `pink` cuando se puede parrear.
    Tail = 12,
    Fire = 13,
    /// `state` = 1 corriendo en horizontal; `vx` = sentido.
    Bomb = 14,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct TrainPiece {
    /// Centro del collider.
    pub x: f32,
    pub y: f32,
    /// Semiejes; en un circulo los dos son el radio.
    pub half_w: f32,
    pub half_h: f32,
    pub vx: f32,
    pub t: f32,
    pub kind: PieceKind,
    pub state: u8,
    pub pink: bool,
    /// Todavia no lastima.
    pub warning: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct TrainView {
    /// `transform` del vagon (la tapa queda 15 px abajo).
    pub cart_x: f32,
    pub cart_y: f32,
    pub engine_x: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    pub clock: f32,
    /// Segundos desde que cayo el jefe de la fase (el tren corriendo).
    pub between_t: f32,
    pub stage: u8,
    pub difficulty: u8,
    pub between: bool,
    pub valves_on: bool,
    pub engine_on: bool,
    pub dead: bool,
    pub n_pieces: u8,
    pub pieces: [TrainPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<TrainPiece>() == 28);
const _: () = assert!(core::mem::size_of::<TrainView>() == 40 + 28 * MAX_PIECES);

impl TrainView {
    fn push(&mut self, piece: TrainPiece) {
        if let Some(slot) = self.pieces.get_mut(self.n_pieces as usize) {
            *slot = piece;
            self.n_pieces += 1;
        }
    }

    fn add(&mut self, kind: PieceKind, (x, y): (f32, f32), (half_w, half_h): (f32, f32), state: u8, t: f32) {
        self.push(TrainPiece { x, y, half_w, half_h, t, kind, state, ..TrainPiece::default() });
    }

    fn pink(&mut self, kind: PieceKind, at: (f32, f32), half: (f32, f32), t: f32) {
        let (x, y, (half_w, half_h)) = (at.0, at.1, half);
        self.push(TrainPiece { x, y, half_w, half_h, t, kind, pink: true, ..TrainPiece::default() });
    }

    pub fn of(state: &GameState) -> TrainView {
        let g = game_ref(state);
        let mut v = TrainView {
            cart_x: g.cart.x,
            cart_y: g.cart.y,
            engine_x: g.engine.x,
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            clock: g.clock,
            between_t: if g.between { g.between_t } else { 0.0 },
            stage: g.stage,
            difficulty: g.difficulty,
            between: g.between,
            valves_on: !g.cart.moving,
            engine_on: g.engine.on,
            dead: g.life.dead,
            n_pieces: 0,
            pieces: [TrainPiece::default(); MAX_PIECES],
        };
        v.bosses(g);
        v.shots(g);
        v
    }

    fn bosses(&mut self, g: &TrainState) {
        let p = g.props();
        let s = &g.specter;
        if g.stage == SPECTER && (s.present() || !reached(s.t, 123.0)) {
            let (x, y, hw, hh) = s.body();
            self.add(PieceKind::Specter, (x, y), (hw, hh), s.clip, s.t);
        }
        let k = &g.skeleton;
        if g.stage == SKELETON && k.clip != skeleton::HIDDEN {
            let at = k.head().unwrap_or((k.head_x(), skeleton::HEAD_Y));
            self.add(PieceKind::Skull, at, (skeleton::HEAD_R, skeleton::HEAD_R), k.clip, k.t);
            let (l, r) = k.hands_x();
            for x in [l, r] {
                let (half_w, half_h) = skeleton::HAND_HALF;
                let warning = !k.slapping();
                let hand = TrainPiece { x, y: skeleton::HAND_Y, half_w, half_h, t: k.cycle, ..TrainPiece::default() };
                self.push(TrainPiece { kind: PieceKind::Hand, state: k.clip, warning, ..hand });
            }
        }
        if g.stage == GHOULS {
            for (i, gh) in g.ghouls.list.iter().enumerate().filter(|(_, gh)| gh.clip != ghouls::GONE) {
                let side = if i == 0 { -1.0 } else { 1.0 };
                let dead = (side * ghouls::ROOT.0, ghouls::ROOT.1, 125.0);
                let (x, y, r) = g.ghouls.head(i, &p.ghouls).unwrap_or(dead);
                self.add(PieceKind::Ghoul, (x, y), (r, r), gh.clip, gh.t);
                if let Some((x, y, hw, hh)) = g.ghouls.bolt(i, &p.ghouls) {
                    self.add(PieceKind::Bolt, (x, y), (hw, hh), 0, gh.sweep);
                }
            }
        }
        let e = &g.engine;
        if e.on {
            self.add(PieceKind::Heart, e.heart(), (engine::HEART_R, engine::HEART_R), e.door, e.t);
            let (x, y) = e.tail();
            let tail = TrainPiece { x, y, half_w: engine::TAIL_R, half_h: engine::TAIL_R, ..TrainPiece::default() };
            self.push(TrainPiece { t: e.t, kind: PieceKind::Tail, pink: e.tail_on, warning: true, ..tail });
        }
    }

    fn shots(&mut self, g: &TrainState) {
        for e in g.eyes.active().iter().filter(|e| e.alive) {
            self.add(PieceKind::Eye, (e.x, e.y), (specter::EYE_R, specter::EYE_R), e.leg, 0.0);
        }
        for p in g.pumpkins.list.active().iter().filter(|p| p.alive) {
            let (x, y, r) = p.circle();
            self.push(TrainPiece {
                x,
                y,
                half_w: r,
                half_h: r,
                vx: p.dir,
                t: p.t,
                kind: PieceKind::Pumpkin,
                state: p.dying as u8,
                ..TrainPiece::default()
            });
            if p.holding {
                self.pink(PieceKind::Brick, p.held(), pumpkins::BRICK_HALF, p.t);
            }
        }
        for b in g.pumpkins.bricks.active().iter().filter(|b| b.alive) {
            self.pink(PieceKind::Brick, (b.x, b.y), pumpkins::BRICK_HALF, 0.0);
        }
        for f in g.cannons.ghosts.active().iter().filter(|f| f.alive) {
            let (x, y, _) = f.body();
            let (half_w, half_h) = cannons::GHOST_HALF;
            let ghost = TrainPiece { x, y, half_w, half_h, vx: f.angle, t: f.t, ..TrainPiece::default() };
            let warning = !f.hurtable();
            self.push(TrainPiece { kind: PieceKind::Ghost, state: f.clip, warning, ..ghost });
        }
        for s in g.cannons.skulls.active().iter().filter(|s| s.alive) {
            self.pink(PieceKind::GhostSkull, (s.x, s.y), (cannons::SKULL_R, cannons::SKULL_R), s.t);
        }
        for f in g.engine.fires.active().iter().filter(|f| f.kind != 0) {
            self.add(PieceKind::Fire, (f.x, f.y), (f.r, f.r), 0, f.t);
        }
        for d in g.engine.drops.active().iter().filter(|d| d.alive) {
            let (x, y, (half_w, half_h)) = (d.x, d.y, d.half());
            let bomb = TrainPiece { x, y, half_w, half_h, vx: d.dir as f32, t: d.t, ..TrainPiece::default() };
            self.push(TrainPiece { kind: PieceKind::Bomb, state: (d.dir != 0) as u8, ..bomb });
        }
    }
}
