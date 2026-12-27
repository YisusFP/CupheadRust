//! FunhousePlatformingLevelRocketSpawner y ...Rocket (PlatformingLevelGroundMovementEnemy): camina por el suelo (o
//! el techo) y despega cuando pasa bajo el jugador.

use super::*;
use crate::levels::funhouse::game::{game, game_ref, player_center};
use crate::levels::funhouse::geom::{CEIL, Dir, GROUND, WALL, circle_hits_box, scene_cast};
use crate::levels::funhouse::motor;

/// transform (7031, 404.97) + triggers.
const START: (f32, f32, f32, f32) = (6531.0, 152.7, 50.0, 400.0);
const STOP: (f32, f32, f32, f32) = (13631.0, 179.45, 50.0, 400.0);
/// patternString (R = entra por la derecha) y topBottomString (T = por el techo), bit i = posicion i.
const RIGHT_BITS: u16 = 0b0_1111_0111;
const RIGHT_LEN: u8 = 9;
const TOP_BITS: u16 = 0b1010_1101_0100;
const TOP_LEN: u8 = 12;
const MOVE_SPEED_ROCKET: f32 = 500.0;
const LAUNCH_SPEED: f32 = 500.0;
const DIST_TO_LAUNCH: f32 = 50.0;
const TURN_DISTANCE: f32 = 10.0;
pub const HP: f32 = 2.0;
pub const N: usize = 4;

#[derive(Clone, Copy)]
pub struct Rocket {
    pub on: bool,
    pub top: bool,
    pub left: bool,
    pub launched: bool,
    pub x: f32,
    /// transform.position.y (pegado al suelo mientras camina).
    pub y: f32,
    pub t: f32,
    pub hp: f32,
}

/// Hijo "Sprite" (0, 80.3): de ahi sale la explosion.
const SPRITE_Y: f32 = 80.3;

impl Rocket {
    pub fn explode(&mut self, en_sfx: &mut u32, fx: &mut fx::Effects) {
        self.on = false;
        *en_sfx |= SFX_ROCKET_EXPLODE;
        fx.rocket(self.x, self.y + if self.top { -SPRITE_Y } else { SPRITE_Y });
    }

    /// CircleCollider2D de la raiz (rueda).
    pub fn wheel(&self) -> (f32, f32, f32) {
        let sx = if self.left { 1.0 } else { -1.0 };
        let sy = if self.top { -1.0 } else { 1.0 };
        (self.x + 23.3 * sx, self.y + 22.7 * sy, 20.4)
    }
    /// Hijo "Collider" (Steam 220056 f2340: centro a (-37, +50) del circulo, medio tamano (41, 44)).
    pub fn body(&self) -> (f32, f32, f32, f32) {
        let sx = if self.left { 1.0 } else { -1.0 };
        let sy = if self.top { -1.0 } else { 1.0 };
        (self.x - 13.7 * sx, self.y + 72.7 * sy, 41.0, 44.0)
    }
}

#[derive(Clone, Copy)]
pub struct Rockets {
    pub st: u8,
    pub t: f32,
    pub dir_i: u8,
    pub top_i: u8,
    pub list: [Rocket; N],
}

pub fn init(rng: &mut u32) -> Rockets {
    let r = Rocket { on: false, top: false, left: true, launched: false, x: 0.0, y: 0.0, t: 0.0, hp: 0.0 };
    Rockets {
        st: 0,
        t: 0.0,
        dir_i: (next(rng) % RIGHT_LEN as u32) as u8,
        top_i: (next(rng) % TOP_LEN as u32) as u8,
        list: [r; N],
    }
}

/// Superficie mas cercana bajo (o sobre, `top`) el punto, desde `from`.
fn surface(state: &GameState, x: f32, from: f32, top: bool, reach: f32) -> Option<f32> {
    let g = game_ref(state);
    let (kind, dir) = if top { (CEIL, Dir::Up) } else { (GROUND, Dir::Down) };
    let mut best: Option<(f32, f32)> = None;
    for i in 0..motor::COL_END {
        let c = motor::world_col(g, i);
        if c.kind != kind || (c.cx - x).abs() > c.hw + c.hh + 2.0 || !motor::enabled(g, i) {
            continue;
        }
        if let Some(h) = scene_cast(i as i16, &c, 0.0, 0.0, dir, (x, from), 0.5, 0.5, reach)
            && h.distance > 0.0
            && best.is_none_or(|b| h.distance < b.1)
        {
            best = Some((h.point, h.distance));
        }
    }
    best.map(|b| b.0)
}

fn blocked(state: &GameState, x: f32, y: f32) -> bool {
    let g = game_ref(state);
    (0..motor::COL_CAM_LEFT).any(|i| {
        let c = motor::world_col(g, i);
        c.kind == WALL && motor::enabled(g, i) && circle_hits_box(&c, 0.0, 0.0, x, y, 2.0)
    })
}

fn spawn(state: &mut GameState, v: View) {
    let en = &mut game(state).en;
    let r = &mut en.rockets;
    let top = TOP_BITS & (1 << r.top_i) != 0;
    let right = RIGHT_BITS & (1 << r.dir_i) != 0;
    r.top_i = (r.top_i + 1) % TOP_LEN;
    r.dir_i = (r.dir_i + 1) % RIGHT_LEN;
    let x = if right { v.xmax + 50.0 } else { v.xmin - 50.0 };
    // GoToGround desde la altura de la camara
    let Some(y) = surface(state, x, v.y, top, 2000.0) else { return };
    let list = &mut game(state).en.rockets.list;
    if let Some(s) = list.iter_mut().find(|s| !s.on) {
        *s = Rocket { on: true, top, left: right, launched: false, x, y, t: 0.0, hp: HP };
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    let v = view_of(state);
    let c = player_center(state);
    let px = state.x;
    let pl = (c.0, c.1, 0.0, 0.0);
    {
        let en = &mut game(state).en;
        let r = &mut en.rockets;
        if r.st == 0 && box_box(pl, START) {
            r.st = 1;
            r.t = range(&mut en.rng, 1.0, 2.0);
        }
        if r.st == 1 && box_box(pl, STOP) {
            r.st = 2;
        }
    }
    if game_ref(state).en.rockets.st == 1 {
        game(state).en.rockets.t -= dt;
        if game_ref(state).en.rockets.t <= 0.0 {
            spawn(state, v);
            let en = &mut game(state).en;
            en.rockets.t = range(&mut en.rng, 2.5, 3.3);
        }
    }
    for i in 0..N {
        let mut r = game_ref(state).en.rockets.list[i];
        if !r.on {
            continue;
        }
        r.t += dt;
        if r.launched {
            let dy = LAUNCH_SPEED * dt * if r.top { -1.0 } else { 1.0 };
            r.y += dy;
            let w = r.body();
            let tip = w.1 + w.3 * if r.top { -1.0 } else { 1.0 };
            let g = game_ref(state);
            let hit = r.t > 0.1
                && (0..motor::COL_CAM_LEFT).any(|k| {
                    let c = motor::world_col(g, k);
                    c.kind != WALL && motor::enabled(g, k) && circle_hits_box(&c, 0.0, 0.0, w.0, tip, 4.0)
                });
            if hit {
                let en = &mut game(state).en;
                r.explode(&mut en.sfx, &mut en.fx);
            } else if (r.y - v.y).abs() > 1200.0 {
                r.on = false;
            }
        } else {
            let dir = if r.left { -1.0 } else { 1.0 };
            let ahead = r.x + dir * (TURN_DISTANCE + 20.4);
            let lift = if r.top { -30.0 } else { 30.0 };
            let edge = surface(state, ahead, r.y + lift, r.top, 90.0).is_none();
            if edge || blocked(state, ahead, r.y + lift) {
                r.left = !r.left;
            } else {
                r.x += dir * MOVE_SPEED_ROCKET * dt;
                if let Some(y) = surface(state, r.x, r.y + lift, r.top, 90.0) {
                    r.y = y;
                }
            }
            if r.t > 0.2 && (px - r.x).abs() <= DIST_TO_LAUNCH {
                r.launched = true;
                r.t = 0.0;
            } else if r.x < v.xmin - 600.0 || r.x > v.xmax + 900.0 {
                r.on = false;
            }
        }
        game(state).en.rockets.list[i] = r;
    }
}
