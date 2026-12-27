//! Funciones libres con la forma de los campos de `LevelHooks` para un nivel `LevelSpec`.
//! Copian el estado fuera de `level_data`, lo simulan y lo escriben de vuelta, porque la simulacion necesita
//! `&mut GameState` a la vez que el estado del nivel.
use super::super::common::{can_parry, circle_box, do_parry};
use super::difficulty::Difficulty;
use super::minions::TARGET_BOSS;
use super::spec::LevelSpec;
use super::state::CustomState;
use super::{game, game_ref};
use crate::types::*;

/// Empieza el nivel `spec` (despues de `game_init`). El estado solo guarda la referencia, por eso es `'static`: un
/// nivel del juego es un `static` y un editor reserva cada partida de prueba (`Box::leak(spec.sanitized())`).
/// Se juega en Regular: el nivel tal como esta escrito.
pub fn init(state: &mut GameState, spec: &'static LevelSpec) {
    init_with_difficulty(state, spec, Difficulty::Regular);
}

/// Igual que `init`, con los ajustes de esa dificultad (`Difficulty::from_index(state.difficulty)` da la elegida).
pub fn init_with_difficulty(state: &mut GameState, spec: &'static LevelSpec, difficulty: Difficulty) {
    let g = CustomState::with_difficulty(spec, difficulty);
    let b = &spec.boss;
    let (bx, by) = g.boss_pos();
    g.life.sync_enemy(state, bx, by, b.half_w, b.half_h);
    state.enemy.hit_flash = 0.0;
    *game(state) = g;
    if spec.flight.on {
        (state.x, state.y, state.grounded) = (spec.flight.start_x, spec.flight.start_y, false);
        let hp = state.hp;
        game(state).rig.set_health(hp);
    } else if spec.arena.hazard_floor {
        start_on_first_platform(state);
    }
}

/// Aplica `state.difficulty` al nivel custom activo (lo llama `game_set_difficulty`).
pub fn apply_difficulty(state: &mut GameState) {
    let g = game_ref(state);
    if g.life.max_hp <= 0.0 {
        return;
    }
    let spec = g.spec();
    let difficulty = Difficulty::from_index(state.difficulty);
    init_with_difficulty(state, spec, difficulty);
}

/// Sobre un foso no hay suelo donde aparecer: el jugador empieza parado en la primera plataforma de la fase 0, si hay.
fn start_on_first_platform(state: &mut GameState) {
    let g = game(state);
    let Some(i) = (0..g.plats.len()).find(|&i| g.plat_on(i)) else { return };
    g.rider.ride = i as i8;
    let (x, top) = (g.plats[i].x, g.plats[i].top_y());
    (state.x, state.y, state.ground_y, state.y_norm, state.grounded) = (x, top, top, 0.0, true);
}

/// Un cuadro de pelea (`LevelHooks::update`).
pub fn step(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    g.tick(state, dt);
    *game(state) = g;
}

/// La bala del jugador (circulo) toca un esbirro, o una caja `Hurt` del jefe (o su cuerpo simple), donde estan ahora.
/// Anota a quien toco para el `apply_damage` que sigue.
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    game(state).aim_bullet(x, y, r)
}

/// Centro actual del jefe.
pub fn boss_pos(state: &GameState) -> (f32, f32) {
    game_ref(state).boss_pos()
}

/// El objetivo de la ultima bala recibe dano ahora mismo: un esbirro siempre, y el jefe si no ha caido ni esta en una
/// transicion marcada como invulnerable.
pub fn vulnerable(state: &GameState) -> bool {
    let g = game_ref(state);
    g.active() && (g.target != TARGET_BOSS || !g.invulnerable())
}

/// Resta vida a quien toco la ultima bala (`circle_hits`); si no fue un esbirro, al jefe.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    g.take_hit(state, dmg);
    *game(state) = g;
}

/// Parry del objeto rosa mas cercano dentro del radio: proyectil, esbirro o interruptor (true = el parry se consumio).
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let (mut g, px) = (*game(state), state.x);
    let Some((x, y)) = g.parry_nearest(state, px, player_cy, PARRY_RADIUS) else { return false };
    *game(state) = g;
    do_parry(state, x, y);
    true
}

/// El jugador (centro `px`, `py`, semiejes `hw`, `hh`) toca un proyectil, que se consume, una caja `Hazard` del jefe, un
/// haz que ya dana o un esbirro (los tres siguen ahi: los limita la invulnerabilidad del jugador tras el golpe).
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game(state);
    let mut hit =
        g.contact_touches(px, py, hw, hh) || g.beam_touches(px, py, hw, hh) || g.minion_touches(px, py, hw, hh);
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
    if game_ref(state).flying() {
        return;
    }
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
