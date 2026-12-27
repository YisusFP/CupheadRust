//! Lo que hay que dibujar en un cuadro, pieza por pieza: cada una es una capa de un Animator (que es, en que estado y
//! desde cuando). El render solo traduce (`kind`, `act`) a su clip; las posiciones son las del transform en mundo.

use super::enemies::{self, Enemies, cannon, ducks, fx, jack, jackbox, rocket, tuba, wall};
use super::game::{Funhouse, IDLE};
use super::scene_gen::{COINS, SWITCHES};
use tuba::Pose;

pub const K_SWITCH: u8 = 1;
pub const K_COIN: u8 = 2;
pub const K_DUCK: u8 = 3;
pub const K_CAR: u8 = 4;
pub const K_ROCKET: u8 = 5;
pub const K_JACK: u8 = 6;
pub const K_BOX: u8 = 7;
pub const K_BOX_EYE: u8 = 8;
pub const K_BOX_HEAD: u8 = 9;
pub const K_BOX_HAT: u8 = 10;
pub const K_BOX_SHOT: u8 = 11;
pub const K_CANNON: u8 = 12;
pub const K_CANNON_FACE: u8 = 13;
pub const K_STAR: u8 = 14;
pub const K_TUBA: u8 = 15;
pub const K_TUBA_FX: u8 = 16;
pub const K_NOTE: u8 = 17;
pub const K_WALL: u8 = 18;
pub const K_WALL_EYE: u8 = 19;
pub const K_WALL_HORN: u8 = 20;
pub const K_WALL_SIGN: u8 = 21;
pub const K_TONGUE: u8 = 22;
pub const K_KISS: u8 = 23;
/// `act` = `fx::*`.
pub const K_FX: u8 = 24;

pub const MAX: usize = 128;
/// Mas alla de esto (respecto a la camara) nada llega a verse: media pantalla (789) y medio sprite.
const REACH: f32 = 1500.0;
/// PlatformingLevelReverseGravitySwitch.spinTimer redondeado a la vuelta de Spin_*, y Slow_*.
const SPIN: f32 = 0.5;
const SLOW: f32 = 0.5;
const COIN_DEATH: f32 = 0.6667;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Piece {
    pub x: f32,
    pub y: f32,
    pub t: f32,
    pub sx: f32,
    pub sy: f32,
    /// Grados, antihorario.
    pub rot: f32,
    pub kind: u8,
    pub act: u8,
    pub var: u8,
    /// HitFlash encendido.
    pub lit: u8,
    /// Igual de un cuadro a otro para el mismo objeto.
    pub id: u16,
    pub pad: u16,
}

pub struct List<'a> {
    out: &'a mut [Piece; MAX],
    pub len: usize,
    cam_x: f32,
}

impl<'a> List<'a> {
    pub fn new(out: &'a mut [Piece; MAX], cam_x: f32) -> List<'a> {
        List { out, len: 0, cam_x }
    }

    fn put(&mut self, slot: usize, p: Piece) {
        if self.len < MAX && (p.x - self.cam_x).abs() < REACH {
            self.out[self.len] = Piece { id: ((p.kind as u16) << 8) | slot as u16, ..p };
            self.len += 1;
        }
    }
}

const BASE: Piece =
    Piece { x: 0.0, y: 0.0, t: 0.0, sx: 1.0, sy: 1.0, rot: 0.0, kind: 0, act: 0, var: 0, lit: 0, id: 0, pad: 0 };

fn piece(kind: u8, act: u8, (x, y): (f32, f32), t: f32) -> Piece {
    Piece { x, y, t, kind, act, ..BASE }
}

/// `clock`: tiempo del nivel, para lo que nunca deja de moverse.
pub fn fill(g: &Funhouse, clock: f32, o: &mut List) {
    props(g, clock, o);
    toys(&g.en, o);
    jacks(&g.en, o);
    boxes(&g.en, clock, o);
    cannons(&g.en, o);
    tubas(&g.en, o);
    for k in 0..2 {
        walls(&g.en, k, clock, o);
    }
    for (i, s) in g.en.walls.kisses.iter().enumerate().filter(|s| s.1.on) {
        let rot = crate::math::atan2f(s.vy, s.vx).to_degrees();
        o.put(i, Piece { rot, ..piece(K_KISS, 0, (s.x, s.y), s.t) });
    }
    for (i, f) in g.en.fx.list.iter().enumerate().filter(|f| f.1.kind != fx::NONE) {
        let (x, y) = if f.kind == fx::HONK { (f.x + g.cam.x, f.y + g.cam.y) } else { (f.x, f.y) };
        let (sx, sy) = (if f.flip_x { -1.0 } else { 1.0 }, if f.flip_y { -1.0 } else { 1.0 });
        o.put(i, Piece { var: f.var, rot: f.rot, sx, sy, ..piece(K_FX, f.kind, (x, y), f.t) });
    }
}

/// Interruptores (0 Idle, 1 Spin_*, 2 Slow_*) y monedas (0 quieta, 1 recogida).
fn props(g: &Funhouse, clock: f32, o: &mut List) {
    for (i, s) in SWITCHES.iter().enumerate() {
        let t = g.switch_t[i];
        let (act, t) = match t {
            t if t >= IDLE => (0, clock),
            t if t < SPIN => (1, t),
            t if t < SPIN + SLOW => (2, t - SPIN),
            t => (0, t - SPIN - SLOW),
        };
        // el collider va 5 px bajo el transform
        o.put(i, piece(K_SWITCH, act, (s.0, s.1 + 5.0), t));
    }
    for (i, &at) in COINS.iter().enumerate() {
        let t = g.coin_t[i];
        if g.coins & (1 << i) == 0 {
            o.put(i, piece(K_COIN, 0, at, clock));
        } else if t < COIN_DEATH {
            // Collect: escala 1.2 y espejo al azar
            let flip = |bit: usize| if (g.pit_hits as usize + i) >> bit & 1 == 0 { 1.2 } else { -1.2 };
            o.put(i, Piece { sx: flip(0), sy: flip(1), ..piece(K_COIN, 1, at, t) });
        }
    }
}

/// Patos (`act`: 0 grande, 1 chico, 2 chico rosa, 3 grande muriendo), autos y cohetes (1 = despegando).
fn toys(en: &Enemies, o: &mut List) {
    for (i, d) in en.ducks.ducks.iter().enumerate().filter(|d| d.1.on) {
        let (act, t) = if d.dead_t >= 0.0 { (3, d.dead_t) } else { (d.kind, d.t) };
        let (y, sy) = if d.top { (ducks::TOP_Y, -ducks::DUCK_SCALE) } else { (ducks::BOTTOM_Y, ducks::DUCK_SCALE) };
        let lit = en.flash.lit(enemies::T_DUCK, i) as u8;
        o.put(i, Piece { sx: ducks::DUCK_SCALE, sy, lit, ..piece(K_DUCK, act, (d.x, y), t) });
    }
    for (i, c) in en.ducks.cars.iter().enumerate().filter(|c| c.1.on) {
        // Init gira el auto 180 grados sobre una escala (-0.94, +-0.94): mira a la izquierda, y el de arriba va de cabeza
        let sy = if c.flip { ducks::DUCK_SCALE } else { -ducks::DUCK_SCALE };
        o.put(i, Piece { sx: ducks::DUCK_SCALE, sy, ..piece(K_CAR, c.idx, (c.x, c.y), c.t) });
    }
    for (i, r) in en.rockets.list.iter().enumerate().filter(|r: &(usize, &rocket::Rocket)| r.1.on) {
        let (sx, sy) = (if r.left { 1.0 } else { -1.0 }, if r.top { -1.0 } else { 1.0 });
        let lit = en.flash.lit(enemies::T_ROCKET, i) as u8;
        o.put(i, Piece { sx, sy, lit, ..piece(K_ROCKET, r.launched as u8, (r.x, r.y), r.t) });
    }
}

/// `act`: Idle_A, Trans_A_B, Idle_B, Trans_B_A; +4 en el rosa.
fn jacks(en: &Enemies, o: &mut List) {
    for (i, j) in en.jacks.list.iter().enumerate().filter(|j| j.1.on) {
        let act = j.pose + if j.pink { jack::POSES } else { 0 };
        let lit = en.flash.lit(enemies::T_JACK, i) as u8;
        o.put(i, Piece { lit, ..piece(K_JACK, act, (j.x, j.y), j.pose_t) });
    }
}

/// Sombreros respecto a la caja (arriba, izquierda, abajo, derecha), hacia donde salen, y JackPopOut con su giro.
const HATS: [((f32, f32), (f32, f32)); 4] =
    [((2.0, 80.7), (0.0, 1.0)), ((-68.8, -1.9), (-1.0, 0.0)), ((2.4, -74.9), (0.0, -1.0)), ((84.9, 0.0), (1.0, 0.0))];
const HEADS: [(f32, f32, f32); 4] =
    [(4.9, 165.0, 270.0), (-161.0, -4.0, 0.0), (4.9, -163.6, 90.0), (179.1, -4.0, 180.0)];

fn boxes(en: &Enemies, clock: f32, o: &mut List) {
    for (k, b) in en.boxes.list.iter().enumerate() {
        let (x, y) = jackbox::POS[k];
        let lit = en.flash.lit(enemies::T_JACKBOX, k) as u8;
        o.put(k, piece(K_BOX, 0, (x, y), clock));
        o.put(k, piece(K_BOX_EYE, b.eye, (x, y), b.eye_t));
        for (d, &((hx, hy), (ux, uy))) in HATS.iter().enumerate() {
            if let Some(inset) = b.hat_inset(d as u8) {
                o.put(k * 4 + d, piece(K_BOX_HAT, d as u8, (x + hx - ux * inset, y + hy - uy * inset), clock));
            }
        }
        if b.st == jackbox::ST_HEAD {
            let h = HEADS[b.dir() as usize];
            o.put(k, Piece { rot: h.2, lit, ..piece(K_BOX_HEAD, b.dir(), (x + h.0, y + h.1), b.t) });
        }
    }
    // disparo: 0..3 *_Start, 4 Projectile, 5 Projectile_Move_Start, 6 Projectile_Move
    for (i, s) in en.boxes.shots.iter().enumerate().filter(|s| s.1.on) {
        let idle = jackbox::SHOT_START[s.dir as usize];
        let aim = idle + jackbox::SHOT_IDLE;
        let turn = aim + jackbox::SHOT_AIM;
        let (act, t) = match s.t {
            t if t < idle => (s.dir, t),
            t if t < aim => (4, t - idle),
            t if t < turn => (5, t - aim),
            t => (6, t - turn),
        };
        let rot = s.angle * ((s.t - turn) / jackbox::SHOT_TURN).clamp(0.0, 1.0);
        o.put(i, Piece { rot, ..piece(K_BOX_SHOT, act, (s.x, s.y), t) });
    }
}

/// Barriles (`act`: 0..3 Rotation_1..4, 4 Shoot_Straight, 5 Shoot_Diagonal), cara (idle, anti, disparo; `var` = estrella
/// B) y estrellas.
fn cannons(en: &Enemies, o: &mut List) {
    for (k, c) in en.cannons.list.iter().enumerate() {
        let at = cannon::pos(c, k);
        let barrel = if c.st == cannon::ST_WAIT { c.turn } else { 4 + c.diag() as u8 };
        o.put(k, piece(K_CANNON, barrel, at, c.barrel_t()));
        let lit = en.flash.lit(enemies::T_CANNON, k) as u8;
        o.put(k, Piece { var: c.star_b as u8, lit, ..piece(K_CANNON_FACE, c.face, at, c.face_t) });
    }
    for (i, s) in en.cannons.stars.iter().enumerate().filter(|s| s.1.on) {
        // Animator.Play(..., Random.value): cada bala en una fase distinta
        o.put(i, piece(K_STAR, 0, (s.x, s.y), s.t + i as f32 * 0.0937));
    }
}

fn tubas(en: &Enemies, o: &mut List) {
    for (k, s) in en.tubas.list.iter().enumerate().filter(|s| s.1.st != tuba::TS_GONE) {
        let d = tuba::TUBAS[k];
        let sy = if d.3 { -1.0 } else { 1.0 };
        let (pose, t) = s.pose();
        let act = match pose {
            Pose::Idle => 0,
            Pose::Anti => 1,
            Pose::Attack => 2,
            Pose::Finish => 3,
            Pose::Death => 4,
        };
        let lit = en.flash.lit(enemies::T_TUBA, k) as u8;
        o.put(k, Piece { sy, lit, ..piece(K_TUBA, act, (d.0, s.y), t) });
        if s.blowing() {
            o.put(k, Piece { sy, ..piece(K_TUBA_FX, s.fx_b as u8, (d.0, s.y), s.t) });
        }
    }
    for (i, n) in en.tubas.notes.iter().enumerate().filter(|n| n.1.on) {
        o.put(i, Piece { var: n.tuba, ..piece(K_NOTE, n.kind, tuba::note_pos(n), n.t) });
    }
}

/// Pared: 0 Both_Closed, 1..3 Top_Open_Start, Top_Open y Top_Close, 4..6 lo mismo abajo, 7 Death.
fn walls(en: &Enemies, k: usize, clock: f32, o: &mut List) {
    let (w, d) = (&en.walls.list[k], &wall::WALLS[k]);
    let at = (d.x, d.y);
    let lit = en.flash.lit(enemies::T_WALL, k) as u8;
    let side = |top: bool, step: u8| step + if top { 0 } else { 3 };
    let (act, t) = match w.mouth {
        _ if w.st == wall::W_DEAD => (7, w.dead_t),
        wall::M_OPENING => (side(w.top, 1), w.since),
        wall::M_OPEN => (side(w.top, 2), w.since),
        // `top` ya apunta a la boca siguiente
        wall::M_CLOSED if w.shutting && w.since < wall::CLOSE => (side(!w.top, 3), w.since),
        _ => (0, clock),
    };
    o.put(k, Piece { lit, ..piece(K_WALL, act, at, t) });
    if w.st == wall::W_DEAD {
        return;
    }
    let (act, t) = if w.eye_t >= 0.0 { (1, w.eye_t) } else { (0, clock) };
    o.put(k, Piece { lit, ..piece(K_WALL_EYE, act, at, t) });
    for (i, &t) in w.horn.iter().enumerate().filter(|h| *h.1 >= 0.0) {
        o.put(k * 2 + i, Piece { lit, ..piece(K_WALL_HORN, i as u8, at, t) });
    }
    if w.mouth == wall::M_WARN {
        // Uh_Oh_* entero, una vuelta quieto en el ultimo cuadro y Uh_Oh_*_Reverse
        let t = if w.since < 1.0 { w.since } else { 1.49 - w.since };
        o.put(k, piece(K_WALL_SIGN, !w.top as u8, at, t.max(0.0)));
    }
    if d.tongue && w.st == wall::W_LOCKED && w.mouth == wall::M_OPEN {
        let (act, t) = match w.since {
            t if t < wall::TONGUE_LOOP => (0, t),
            t if t < wall::TONGUE_OUT => (1, t - wall::TONGUE_LOOP),
            t => (2, t - wall::TONGUE_OUT),
        };
        if act < 2 || t < 0.3333 {
            let y = if w.top { wall::TONGUE_POS.1 } else { wall::TONGUE_POS.2 };
            let sy = if w.top { -1.0 } else { 1.0 };
            o.put(k, Piece { sy, ..piece(K_TONGUE, act, (wall::TONGUE_POS.0, y), t) });
        }
    }
}
