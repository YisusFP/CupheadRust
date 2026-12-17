//! Vista plana (repr(C)) de Forest Follies para el render de plataform_pc y formas de depuracion (F1).
use super::game::{ForestGame, game_ref};
use super::geom::{GROUND, WALL};
use super::motor::{self, COL_CAM_LEFT};
use super::movers::N_MOVERS;
use super::scene_gen::{COINS, COLLIDERS};
use crate::types::*;

pub const FOREST_MOVERS: usize = N_MOVERS;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct ForestView {
    /// Posicion de CupheadLevelCamera (modo Path).
    pub cam_x: f32,
    pub cam_y: f32,
    /// PlatformingLevelMovingPlatform: posicion actual del origen de cada plataforma (orden de MOVERS).
    pub mover_x: [f32; N_MOVERS],
    pub mover_y: [f32; N_MOVERS],
    /// Hundimiento actual (PlatformingLevelPlatformSag) de la plataforma hija de cada mover.
    pub mover_sag: [f32; N_MOVERS],
    /// directionManager.down.pos.y (suelo bajo el jugador; LevelPlayerShadow).
    pub down_y: f32,
    /// bit i = moneda i recogida / recogida en este cuadro.
    pub coins: u8,
    pub coin_events: u8,
    /// EXIT_* de PlatformingLevelExit.
    pub exit_state: u8,
    pub coin_count: u8,
}

const _: () = assert!(N_MOVERS == 6);

fn fill(g: &ForestGame, out: &mut ForestView) {
    out.cam_x = g.cam.x;
    out.cam_y = g.cam.y;
    for i in 0..N_MOVERS {
        out.mover_x[i] = g.movers[i].x;
        out.mover_y[i] = g.movers[i].y;
        out.mover_sag[i] = 0.0;
    }
    for (slot, &c) in g.sag_col.iter().enumerate() {
        if c >= 0 {
            let m = COLLIDERS[c as usize].mover;
            if m >= 0 {
                out.mover_sag[m as usize] = g.sag[slot].y;
            }
        }
    }
    out.down_y = g.rays.down.pos;
    out.coins = g.coins;
    out.coin_events = g.coin_events;
    out.exit_state = g.exit_state;
    out.coin_count = COINS.len() as u8;
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn forest_view(state: *const GameState, out: *mut ForestView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_FOREST {
        return 0;
    }
    fill(game_ref(s), unsafe { &mut *out });
    1
}

/// Colliders del nivel cerca de la camara como `[tipo, x, y, hw, hh, angulo en radianes]`: 5 suelo/plataforma (azul),
/// 11 pared o techo (gris). Incluye las paredes de la camara.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn forest_debug_shapes(state: *const GameState, out: *mut [f32; 6], cap: u32) -> u32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_FOREST {
        return 0;
    }
    let g = game_ref(s);
    let buf = unsafe { core::slice::from_raw_parts_mut(out, cap as usize) };
    let mut n = 0usize;
    for i in 0..COL_CAM_LEFT + 2 {
        if n >= buf.len() {
            break;
        }
        if !g.col_enabled(i) {
            continue;
        }
        let (c, dx, dy) = motor::collider(g, i);
        let (x, y) = (c.cx + dx, c.cy + dy);
        if (x - g.cam.x).abs() > 1400.0 + c.hw.max(c.hh) {
            continue;
        }
        let kind = if c.kind == GROUND {
            5.0
        } else if c.kind == WALL {
            11.0
        } else {
            11.0
        };
        buf[n] = [kind, x, y, c.hw, c.hh, c.rot * (core::f32::consts::PI / 180.0)];
        n += 1;
    }
    // Enemigos (tipo 12, gris en debug_draw.cpp): colliders de daño cerca de la camara. Los circulos van como su caja.
    let mut shapes = [[0.0f32; 6]; 64];
    let k = super::enemies::debug_shapes(s, &mut shapes);
    for sh in shapes.iter().take(k) {
        if n >= buf.len() {
            break;
        }
        if (sh[1] - g.cam.x).abs() > 1400.0 {
            continue;
        }
        buf[n] = *sh;
        n += 1;
    }
    n as u32
}
