//! Funciones libres con la forma de los campos de `LevelHooks` para un nivel `LevelSpec`.
//! Copian el estado fuera de `level_data`, lo simulan y lo escriben de vuelta, porque la simulacion necesita
//! `&mut GameState` a la vez que el estado del nivel.
use super::super::common::{can_parry, circle_box, do_parry};
use super::spec::LevelSpec;
use super::state::CustomState;
use super::{game, game_ref};
use crate::types::*;

/// Empieza el nivel `spec` (despues de `game_init`). El estado solo guarda la referencia, por eso es `'static`: un
/// nivel del juego es un `static` y un editor reserva cada partida de prueba (`Box::leak(spec.sanitized())`).
pub fn init(state: &mut GameState, spec: &'static LevelSpec) {
    let g = CustomState::new(spec);
    let b = &spec.boss;
    let (bx, by) = g.boss_pos();
    g.life.sync_enemy(state, bx, by, b.half_w, b.half_h);
    state.enemy.hit_flash = 0.0;
    *game(state) = g;
    if spec.arena.hazard_floor {
        start_on_first_platform(state);
    }
}

/// Sobre un foso no hay suelo donde aparecer: el jugador empieza parado en la plataforma 0, si existe.
fn start_on_first_platform(state: &mut GameState) {
    let g = game(state);
    if g.spec().active_plats().is_empty() {
        return;
    }
    g.ride = 0;
    let (x, top) = (g.plats[0].x, g.plats[0].top_y());
    (state.x, state.y, state.ground_y, state.y_norm, state.grounded) = (x, top, top, 0.0, true);
}

/// Un cuadro de pelea (`LevelHooks::update`).
pub fn step(state: &mut GameState, dt: f32) {
    let mut g = *game(state);
    g.tick(state, dt);
    *game(state) = g;
}

/// La bala del jugador (circulo) toca una caja `Hurt` del jefe (o su cuerpo simple), donde esta ahora.
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    game_ref(state).bullet_touches(x, y, r)
}

/// Centro actual del jefe.
pub fn boss_pos(state: &GameState) -> (f32, f32) {
    game_ref(state).boss_pos()
}

/// El jefe recibe dano ahora mismo (no caido ni en una transicion marcada como invulnerable).
pub fn vulnerable(state: &GameState) -> bool {
    let g = game_ref(state);
    g.active() && !g.invulnerable()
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

/// El jugador (centro `px`, `py`, semiejes `hw`, `hh`) toca un proyectil, que se consume, una caja `Hazard` del jefe o un
/// haz que ya dana (los dos siguen ahi: los limita la invulnerabilidad del jugador tras el golpe).
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game(state);
    let mut hit = g.contact_touches(px, py, hw, hh) || g.beam_touches(px, py, hw, hh);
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
/// Las plataformas son de un solo sentido (se atraviesan desde abajo). Con `hazard_floor` tambien revisa el foso.
pub fn platforms_before_player(state: &mut GameState) {
    let mut g = *game(state);
    g.before_player(state);
    *game(state) = g;
}

/// Abajo + salto sobre una plataforma: el jugador esta parado sobre una y puede atravesarla.
pub fn can_drop_through(state: &GameState) -> bool {
    game_ref(state).can_drop_through(state)
}

/// Lo que le toca al nivel cuando el motor baja al jugador de la plataforma (abajo + salto).
pub fn drop_through(state: &mut GameState) {
    let mut g = *game(state);
    g.drop_through(state);
    *game(state) = g;
}

/// Limites horizontales del jugador de este nivel (para la tabla de hooks).
pub fn x_bounds(state: &GameState) -> (f32, f32) {
    let a = &game_ref(state).spec().arena;
    (a.min_x, a.max_x)
}
