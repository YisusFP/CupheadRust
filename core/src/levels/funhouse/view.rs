//! Vistas planas (repr(C)) de Funhouse Frazzle: camara y estado del nivel, piezas que dibujar (`pieces`) y cajas (F1).

use super::enemies::{cannon, ducks, jack, jackbox, rocket, tuba, wall};
use super::game::{self, Funhouse, game_ref};
use super::geom::GROUND;
use super::motor::{self, COL_CAM_LEFT};
use super::pieces::{self, Piece};
use super::scene_gen::COINS;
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

#[repr(C)]
#[derive(Clone, Copy)]
pub struct FunhouseEnemyView {
    pub count: u32,
    /// Bits `enemies::SFX_*` del cuadro.
    pub sfx: u32,
    pub items: [Piece; pieces::MAX],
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
    let g = game_ref(s);
    v.sfx = g.en.sfx;
    let mut list = pieces::List::new(&mut v.items, g.cam.x);
    pieces::fill(g, s.world_time, &mut list);
    v.count = list.len as u32;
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
        rect(tuba::note_box(n));
    }
    en.walls.list.iter().enumerate().filter_map(|(k, w)| wall::tongue(w, k)).for_each(&mut rect);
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
