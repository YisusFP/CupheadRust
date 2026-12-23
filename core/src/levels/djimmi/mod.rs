//! Djimmi the Great (FlyingGenieLevel*.cs y LevelProperties.FlyingGenie), nivel de avion de la isla 2.
//! Fases: cofre (espadas, joyas, esfinges), columnas, sarcofago con momias, marioneta de Cuphead y
//! Djimmi gigante con piramides y rayos.
mod anim;
mod anim_props;
mod coffin;
mod consts;
mod director;
mod fx;
mod giant;
mod hits;
mod marionette;
mod objects;
mod pillars;
mod player;
mod props;
mod shots;
mod state;
mod targets;
#[cfg(test)]
mod tests;
mod treasure;
mod view;

pub use player::{
    begin_frame, combat, end_frame, hits_player, step_plane, step_super_paused, super_paused, try_parry, update_bullets,
};
pub use view::DjimmiView;

use crate::types::*;
use state::DjimmiState;

const _: () = assert!(core::mem::size_of::<DjimmiState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<DjimmiState>() <= 8);

fn game(state: &mut GameState) -> &mut DjimmiState {
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<DjimmiState>() }
}

fn game_ref(state: &GameState) -> &DjimmiState {
    unsafe { &*state.level_data.as_ptr().cast::<DjimmiState>() }
}

/// Arranca la pelea sobre un `game_init` ya hecho.
pub fn init(state: &mut GameState) {
    let rng = if state.rng != 0 { state.rng } else { 0x1234_5678 };
    let mut g = DjimmiState::new(state.difficulty, rng);
    g.rig.plane.bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    // SAFETY: `level_data` es [u64; LEVEL_WORDS] y los asserts de arriba cubren tamaño y alineacion.
    unsafe { core::ptr::write(state.level_data.as_mut_ptr().cast::<DjimmiState>(), g) };
    state.level_id = LEVEL_DJIMMI;
    (state.x, state.y) = consts::PLANE_START;
    state.hp = 3;
    state.grounded = false;
    state.cam_x = 0.0;
    state.ground_y = crate::plane::SCREEN_BOUNDS.ground;
    sync(state);
}

/// `LevelProperties.FlyingGenie.GetMode`: Simple 2200 | Regular 2600 | Expert 3000.
pub fn apply_difficulty(state: &mut GameState) {
    let d = state.difficulty;
    let g = game(state);
    g.props = props::for_difficulty(d);
    g.life = crate::levels::common::BossLife::with_thresholds(g.props.hp, g.props.thresholds);
    sync(state);
}

fn sync(state: &mut GameState) {
    let g = game_ref(state);
    let life = g.life;
    let (x, y, hw, hh) = hits::boss_box(g).unwrap_or((g.bx, g.by, 0.0, 0.0));
    let flash = state.enemy.hit_flash;
    life.sync_enemy(state, x, y, hw, hh);
    state.enemy.hit_flash = flash;
}

/// Tarjetas del principio. `Level.Started` llega con WALLOP!, asi que la pelea ya corre mientras sale el cartel.
pub fn update_intro(state: &mut GameState, dt: f32) {
    if state.intro_state == INTRO_STATE_SPAWN {
        update(state, dt);
    } else {
        player::update_intro(state, dt);
    }
}

/// Un cuadro del jefe.
pub fn update(state: &mut GameState, dt: f32) {
    let g = game(state);
    let (cx, cy, _, _) = player::hurtbox(g);
    let shrunk = g.rig.plane.shrunk();
    director::step(g, (cx, cy), shrunk, dt);
    let dead = g.rig.plane.dead();
    state.hp = g.rig.plane.status.health.max(0);
    if dead {
        if state.death_timer == 0.0 {
            state.sfx_flags |= SFX_PLAYER_DEATH;
        }
        state.death_timer += dt;
        state.anim_id = 41;
        state.anim_time = state.death_timer;
        state.death_progress = death_progress(state);
    }
    director::leaving_bursts(state, dt);
    let g = game_ref(state);
    let (mut life, x, y) = (g.life, g.bx, g.by);
    life.tick(state, dt, x, y);
    let g = game(state);
    g.life = life;
    // LevelEnd.win_cr: la primera explosion sale a los 0.3 s y con ella mueren los proyectiles
    if life.ko_burst >= 1 {
        director::clear_hazards(g);
    }
    sync(state);
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || state.hp < 0 {
        return;
    }
    let id = game_ref(state).last_target;
    targets::damage(state, if id < targets::ID_END { id } else { targets::ID_BOSS }, dmg);
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && hits::boss_box(game_ref(state)).is_some()
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// Enganche generico (circulo de un arma contra cualquier receptor).
pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let g = game_ref(state);
    let found = (0..targets::ID_END).find(|&id| {
        targets::target(g, id).is_some_and(|t| crate::levels::common::circle_box(cx, cy, r, t.0, t.1, t.2, t.3))
    });
    if let Some(id) = found {
        game(state).last_target = id;
    }
    found.is_some()
}

pub const X_BOUNDS: (f32, f32) = (crate::plane::SCREEN_BOUNDS.left + 70.0, crate::plane::SCREEN_BOUNDS.right - 30.0);

pub fn camera_target(_state: &GameState) -> f32 {
    0.0
}

pub fn platforms_before_player(_state: &mut GameState) {}

pub fn sync_shrink_prev(state: &mut GameState, shrink_held: bool) {
    game(state).rig.sync_shrink_prev(shrink_held);
}

pub fn set_plane_health(state: &mut GameState, hp: i32) {
    game(state).rig.set_health(hp);
}
