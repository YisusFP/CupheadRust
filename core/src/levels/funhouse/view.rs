//! Vista plana (repr(C)) de Funhouse Frazzle para el render. Mismo sprite de enemigo que Forest/Tree
//! (`ForestEnemySprite`); el core no sabe de imagenes: (kind, anim, t) elige el clip.

use super::enemies::{cannon, ducks, jack, jackbox, rocket, tuba, wall};
use super::game::{self, Funhouse, game_ref};
use super::geom::GROUND;
use super::motor::{self, COL_CAM_LEFT};
use super::scene_gen::COINS;
use crate::levels::forest::enemies::view::ForestEnemySprite;
use crate::types::*;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct FunhouseView {
    pub cam_x: f32,
    pub cam_y: f32,
    /// directionManager.down.pos.y en mundo (LevelPlayerShadow).
    pub down_y: f32,
    /// 1 = gravedad invertida: el render voltea al jugador (scale.y = -1).
    pub gravity_reversed: u8,
    /// Bloqueos activos: bits 0..2 pared 1 (arriba, abajo, centro), 3 muerta; 4..7 igual para la pared 2.
    pub wall_groups: u8,
    pub coins: u8,
    pub coin_events: u8,
    pub exit_state: u8,
    pub coin_count: u8,
}

pub const FK_DUCK: u8 = 0;
pub const FK_CAR: u8 = 1;
pub const FK_ROCKET: u8 = 2;
pub const FK_JACK: u8 = 3;
pub const FK_JACKBOX: u8 = 4;
pub const FK_JACKBOX_SHOT: u8 = 5;
pub const FK_CANNON: u8 = 6;
pub const FK_STAR: u8 = 7;
pub const FK_TUBA: u8 = 8;
pub const FK_NOTE: u8 = 9;
pub const FK_WALL: u8 = 10;
pub const FK_KISS: u8 = 11;
pub const FK_TONGUE: u8 = 12;

pub const FUNHOUSE_EN_MAX: usize = 96;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct FunhouseEnemyView {
    pub count: u32,
    /// Bits `enemies::SFX_*` del cuadro.
    pub sfx: u32,
    pub items: [ForestEnemySprite; FUNHOUSE_EN_MAX],
}

struct Out<'a> {
    v: &'a mut FunhouseEnemyView,
}

impl Out<'_> {
    /// Sprite en `pos` sin giro ni espejo; `hp < 0` = no recibe dano.
    fn push(
        &mut self,
        kind: u8,
        slot: usize,
        anim: u8,
        t: f32,
        pos: (f32, f32),
        hp: f32,
    ) -> Option<&mut ForestEnemySprite> {
        let n = self.v.count as usize;
        if n >= FUNHOUSE_EN_MAX {
            return None;
        }
        self.v.items[n] = ForestEnemySprite {
            x: pos.0,
            y: pos.1,
            cx: pos.0,
            cy: pos.1,
            t,
            sx: 1.0,
            sy: 1.0,
            rot: 0.0,
            hp,
            kind,
            anim,
            id: ((kind as u16) << 8) | slot as u16,
        };
        self.v.count += 1;
        Some(&mut self.v.items[n])
    }
}

fn fill_enemies(g: &Funhouse, o: &mut Out) {
    let en = &g.en;
    for (i, d) in en.ducks.ducks.iter().enumerate().filter(|d| d.1.on) {
        let anim = d.kind | if d.dead_t >= 0.0 { 4 } else { 0 };
        let c = ducks::circle(d);
        let root_y = if d.top { 541.0 } else { -190.0 };
        let t = if d.dead_t >= 0.0 { d.dead_t } else { d.t };
        if let Some(s) = o.push(FK_DUCK, i, anim, t, (d.x, root_y), d.hp) {
            (s.cx, s.cy) = (c.0, c.1);
            s.sx = ducks::DUCK_SCALE;
            s.sy = if d.top { -ducks::DUCK_SCALE } else { ducks::DUCK_SCALE };
        }
    }
    for (i, c) in en.ducks.cars.iter().enumerate().filter(|c| c.1.on) {
        if let Some(s) = o.push(FK_CAR, i, c.idx, 0.0, (c.x, c.y), -1.0) {
            s.sy = if c.flip { -1.0 } else { 1.0 };
        }
    }
    for (i, r) in en.rockets.list.iter().enumerate().filter(|r| r.1.on) {
        let b = r.body();
        if let Some(s) = o.push(FK_ROCKET, i, r.launched as u8, r.t, (r.x, r.y), r.hp) {
            (s.cx, s.cy) = (b.0, b.1);
            s.sx = if r.left { 1.0 } else { -1.0 };
            s.sy = if r.top { -1.0 } else { 1.0 };
        }
    }
    for (i, j) in en.jacks.list.iter().enumerate().filter(|j| j.1.on) {
        if let Some(s) = o.push(FK_JACK, i, j.pink as u8, j.t, (j.x, j.y), j.hp) {
            s.rot = crate::math::atan2f(j.dy, j.dx).to_degrees();
        }
    }
    for (i, b) in en.boxes.list.iter().enumerate().filter(|b| b.1.started) {
        // anim: estado en los 2 bits bajos, direccion en los siguientes, bit 4 = golpeado
        let anim = b.st | (b.dir() << 2) | ((b.hit as u8) << 4);
        let p = jackbox::POS[i];
        if let Some(s) = o.push(FK_JACKBOX, i, anim, b.t, p, b.hp)
            && let Some(h) = jackbox::head(b, i)
        {
            (s.cx, s.cy) = (h.0, h.1);
        }
    }
    for (i, p) in en.boxes.shots.iter().enumerate().filter(|p| p.1.on) {
        o.push(FK_JACKBOX_SHOT, i, p.dir, p.t, (p.x, p.y), -1.0);
    }
    for (i, c) in en.cannons.list.iter().enumerate().filter(|c| c.1.started) {
        o.push(FK_CANNON, i, c.st | ((c.diag as u8) << 2), c.t, cannon::pos(c, i), -1.0);
    }
    for (i, p) in en.cannons.stars.iter().enumerate().filter(|p| p.1.on) {
        if let Some(s) = o.push(FK_STAR, i, 0, p.t, (p.x, p.y), -1.0) {
            s.rot = crate::math::atan2f(p.vy, p.vx).to_degrees();
        }
    }
    for (i, t) in en.tubas.list.iter().enumerate().filter(|t| t.1.st != tuba::TS_GONE) {
        let d = tuba::TUBAS[i];
        if let Some(s) = o.push(FK_TUBA, i, t.st, t.t, (d.0, t.y), t.hp) {
            s.sy = if d.3 { -1.0 } else { 1.0 };
            if let Some(b) = tuba::body(t, i) {
                (s.cx, s.cy) = (b.0, b.1);
            }
        }
    }
    for (i, n) in en.tubas.notes.iter().enumerate().filter(|n| n.1.on) {
        let b = tuba::note_box(n, &en.tubas.list);
        o.push(FK_NOTE, i, n.kind, 0.0, (n.x, b.1), -1.0);
    }
    for (i, w) in en.walls.list.iter().enumerate() {
        let d = &wall::WALLS[i];
        let anim = w.st | (w.mouth << 2) | ((w.top as u8) << 4);
        let t = if w.st == wall::W_DEAD { w.dead_t } else { w.t };
        let c = wall::circle(i);
        if let Some(s) = o.push(FK_WALL, i, anim, t, (d.x, d.y), w.hp) {
            (s.cx, s.cy) = (c.0, c.1);
        }
        if let Some(b) = wall::tongue(w) {
            o.push(FK_TONGUE, i, 0, w.t, (b.0, b.1), -1.0);
        }
    }
    for (i, p) in en.walls.kisses.iter().enumerate().filter(|p| p.1.on) {
        o.push(FK_KISS, i, 0, 0.0, (p.x, p.y), -1.0);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn funhouse_view(state: *const GameState, out: *mut FunhouseView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_FUNHOUSE {
        return 0;
    }
    let g = game_ref(s);
    let down = g.rays.down.pos;
    unsafe {
        *out = FunhouseView {
            cam_x: g.cam.x,
            cam_y: g.cam.y,
            down_y: if g.reversed { -down } else { down },
            gravity_reversed: g.reversed as u8,
            wall_groups: g.groups_on,
            coins: g.coins,
            coin_events: g.coin_events,
            exit_state: g.exit_state,
            coin_count: COINS.len() as u8,
        };
    }
    1
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn funhouse_enemy_view(state: *const GameState, out: *mut FunhouseEnemyView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_FUNHOUSE {
        return 0;
    }
    let v = unsafe { &mut *out };
    v.count = 0;
    let g = game_ref(s);
    v.sfx = g.en.sfx;
    fill_enemies(g, &mut Out { v });
    1
}

/// Cajas de dano de los enemigos (los circulos como su caja).
fn enemy_boxes(g: &Funhouse, mut add: impl FnMut(f32, f32, f32, f32)) {
    let en = &g.en;
    let mut ball = |c: (f32, f32, f32)| add(c.0, c.1, c.2, c.2);
    for d in en.ducks.ducks.iter().filter(|d| d.on) {
        ball(ducks::circle(d));
    }
    for r in en.rockets.list.iter().filter(|r| r.on) {
        ball(r.wheel());
    }
    for j in en.jacks.list.iter().filter(|j| j.on) {
        ball((j.x, j.y, jack::RADIUS));
    }
    for (i, c) in en.cannons.list.iter().enumerate() {
        let p = cannon::pos(c, i);
        ball((p.0, p.1, cannon::RADIUS));
    }
    for p in en.cannons.stars.iter().filter(|p| p.on) {
        ball((p.x, p.y, cannon::SHOT_R));
    }
    for p in en.boxes.shots.iter().filter(|p| p.on) {
        ball((p.x, p.y, jackbox::SHOT_R));
    }
    for p in en.walls.kisses.iter().filter(|p| p.on) {
        ball((p.x, p.y, wall::KISS_R));
    }
    for k in 0..2 {
        ball(wall::circle(k));
    }
    let mut rect = |b: (f32, f32, f32, f32)| add(b.0, b.1, b.2, b.3);
    for c in en.ducks.cars.iter().filter(|c| c.on) {
        rect(c.body());
    }
    for d in en.ducks.ducks.iter().filter(|d| d.on && d.kind == ducks::D_BIG) {
        rect(ducks::big_body(d));
    }
    for r in en.rockets.list.iter().filter(|r: &&rocket::Rocket| r.on) {
        rect(r.body());
    }
    for (i, b) in en.boxes.list.iter().enumerate() {
        jackbox::head(b, i).into_iter().for_each(&mut rect);
    }
    for (i, t) in en.tubas.list.iter().enumerate() {
        tuba::body(t, i).into_iter().for_each(&mut rect);
    }
    for n in en.tubas.notes.iter().filter(|n| n.on) {
        rect(tuba::note_box(n, &en.tubas.list));
    }
    en.walls.list.iter().filter_map(wall::tongue).for_each(&mut rect);
}

/// Colliders cerca de la camara como `[tipo, x, y, hw, hh, angulo en radianes]` (F1): 5 suelo, 11 pared o techo,
/// 12 enemigos.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn funhouse_debug_shapes(state: *const GameState, out: *mut [f32; 6], cap: u32) -> u32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_FUNHOUSE {
        return 0;
    }
    let g = game_ref(s);
    let buf = unsafe { core::slice::from_raw_parts_mut(out, cap as usize) };
    let mut n = 0usize;
    let cam = (g.cam.x, g.cam.y);
    let mut push = |kind: f32, x: f32, y: f32, hw: f32, hh: f32, rot: f32| {
        if n < buf.len() && (x - cam.0).abs() < 1400.0 + hw && (y - cam.1).abs() < 900.0 + hh {
            buf[n] = [kind, x, y, hw, hh, rot];
            n += 1;
        }
    };
    for i in 0..COL_CAM_LEFT + 2 {
        if motor::enabled(g, i) {
            let c = motor::world_col(g, i);
            let kind = if c.kind == GROUND { 5.0 } else { 11.0 };
            push(kind, c.cx, c.cy, c.hw, c.hh, c.rot.to_radians());
        }
    }
    enemy_boxes(g, |x, y, hw, hh| push(12.0, x, y, hw, hh, 0.0));
    n as u32
}

/// Monedas ya recogidas en la partida guardada (bit i = COINS[i]); se llama justo despues de game_init_funhouse.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn funhouse_set_saved_coins(state: *mut GameState, bits: u8) {
    if let Some(s) = unsafe { state.as_mut() }
        && s.level_id == LEVEL_FUNHOUSE
    {
        game::set_saved_coins(s, bits);
    }
}
