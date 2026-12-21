//! Funciones libres con la forma de los campos de `LevelHooks` para un nivel `LevelSpec`.
//! Copian el estado fuera de `level_data`, lo simulan y lo escriben de vuelta, porque la simulacion necesita
//! `&mut GameState` a la vez que el estado del nivel.
use super::super::common::{can_parry, circle_box, do_parry};
use super::spec::LevelSpec;
use super::state::CustomState;
use super::{game, game_ref};
use crate::types::*;

/// Empieza el nivel `spec` (despues de `game_init`).
pub fn init(state: &mut GameState, spec: &LevelSpec) {
    let g = CustomState::new(spec);
    let b = g.spec.boss;
    g.life.sync_enemy(state, b.x, b.y, b.half_w, b.half_h);
    state.enemy.hit_flash = 0.0;
    *game(state) = g;
}

/// Un cuadro de pelea (`LevelHooks::update`).
pub fn step(state: &mut GameState, dt: f32) {
    let mut g = *game(state);
    g.tick(state, dt);
    *game(state) = g;
}

/// La bala del jugador (circulo) toca el cuerpo del jefe.
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game_ref(state);
    let b = &g.spec.boss;
    g.active() && circle_box(x, y, r, b.x, b.y, b.half_w, b.half_h)
}

/// El jefe recibe dano ahora mismo (no durante la transicion de fase ni caido).
pub fn vulnerable(state: &GameState) -> bool {
    let g = game_ref(state);
    g.active() && g.transition <= 0.0
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    g.damage(state, dmg);
    *game(state) = g;
}

/// Parry del proyectil rosa mas cercano dentro del radio (true = el parry se consumio).
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let (px, py) = (state.x, player_cy);
    let g = game(state);
    let mut best: Option<(usize, f32)> = None;
    for (i, p) in g.projs.active().iter().enumerate() {
        if p.kind != 2 {
            continue;
        }
        let d2 = (p.x - px) * (p.x - px) + (p.y - py) * (p.y - py);
        let reach = PARRY_RADIUS + p.r;
        let closer = match best {
            None => true,
            Some((_, bd)) => d2 < bd,
        };
        if d2 <= reach * reach && closer {
            best = Some((i, d2));
        }
    }
    let Some((i, _)) = best else { return false };
    let (cx, cy) = (g.projs[i].x, g.projs[i].y);
    g.projs[i].kind = 0;
    g.projs.trim();
    do_parry(state, cx, cy);
    true
}

/// El jugador (centro `px`, `py`, semiejes `hw`, `hh`) toca un proyectil; el proyectil se consume.
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game(state);
    let mut hit = false;
    for p in g.projs.active_mut().iter_mut().filter(|p| p.kind != 0) {
        if circle_box(p.x, p.y, p.r, px, py, hw, hh) {
            p.kind = 0;
            hit = true;
        }
    }
    g.projs.trim();
    hit
}

/// Fraccion de dano hecho al jefe (barra de la tarjeta de muerte).
pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// Antes de mover al jugador: lo lleva con la plataforma donde esta parado y fija el suelo bajo sus pies.
/// Las plataformas son de un solo sentido (se atraviesan desde abajo).
pub fn platforms_before_player(state: &mut GameState) {
    let (x, y, grounded) = (state.x, state.y, state.grounded);
    let mut g = *game(state);
    let floor = g.spec.arena.ground_y;
    let mut gy = floor;
    let mut fall = false;
    if grounded && g.ride >= 0 {
        let p = &g.plats[g.ride as usize];
        if p.in_reach(x) {
            gy = p.top_y();
        } else {
            g.ride = -1;
            fall = true;
        }
    } else if !grounded {
        for i in 0..g.spec.n_plats as usize {
            if let Some(top) = g.plats[i].try_land(x, y) {
                if top > gy {
                    gy = top;
                }
            }
        }
    }
    state.ground_y = gy;
    if grounded && g.ride >= 0 && !fall {
        g.plats[g.ride as usize].carry_player(state);
    }
    if fall {
        crate::player::reset_super_and_ex(state);
        state.grounded = false;
        state.y_norm = 0.0;
        state.ground_y = floor;
    }
    *game(state) = g;
}

/// Limites horizontales del jugador de este nivel (para la tabla de hooks).
pub fn x_bounds(state: &GameState) -> (f32, f32) {
    let a = &game_ref(state).spec.arena;
    (a.min_x, a.max_x)
}
