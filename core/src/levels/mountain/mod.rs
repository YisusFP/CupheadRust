//! Rugged Ridge (Platforming_Level_3_2, scene_level_platforming_3_2F): run and gun de la Isla 3.
//! Comparte con Forest Follies / Treetop Trouble la geometria, el motor (raycasts de LevelPlayerMotor), LevelPit, la
//! salida y los movers. Propio: camara con bloqueo/desvio/autoscroll, balanzas y elevador (machines.rs), ventilador,
//! ciclope que rompe las plataformas y los enemigos (enemies/).
#![allow(dead_code, unused_imports)]
// Los `match` de fase avanzan un Delay al sondearlo: con guardas (`X if d.poll(dt)`) quedaria escondido.
#![allow(clippy::collapsible_match)]
mod camera;
pub mod enemies;
mod game;
#[path = "../forest/geom.rs"]
#[rustfmt::skip]
mod geom;
mod machines;
#[path = "../forest/motor/mod.rs"]
#[allow(clippy::needless_range_loop)]
#[rustfmt::skip]
mod motor;
#[path = "../forest/movers.rs"]
#[allow(clippy::needless_range_loop)]
#[rustfmt::skip]
mod movers;
#[path = "../tree/projectiles.rs"]
#[rustfmt::skip]
pub(crate) mod projectiles;
#[rustfmt::skip]
#[allow(clippy::excessive_precision)]
mod scene_gen;
#[cfg(test)]
mod tests;
pub mod view;

#[cfg(test)]
use crate::game_init_mountain as init_projectile_test;

pub use self::game::{EXIT_DONE, EXIT_WALKING, camera_pos, death_progress, exit_elapsed, update};
pub use self::motor::before_player;
pub use self::scene_gen::{LEVEL_LEFT, LEVEL_RIGHT};
use crate::types::*;

/// Id del nivel en GameState.level_id.
pub const LEVEL_ID: u8 = LEVEL_MOUNTAIN;
pub const X_BOUNDS: (f32, f32) = (LEVEL_LEFT + 25.0, LEVEL_RIGHT - 25.0);

pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_ID;
    game::init(state);
}

/// LevelPlayerMotor.Move(): VelocityManager.Force del ventilador (FanBlow) y luego paredes, suelo y limites.
pub fn after_player(state: &mut GameState) {
    let force = game::game_ref(state).fan_force;
    // Move() solo suma GroundForce/AirForce sin golpe (hitManager) ni EX/super en curso (superManager); el retroceso
    // del EX contra el leon va sin viento (Steam 233333 f4539-f4571). super_state 1 y 2: SuperManager.State.Super.
    let in_super = matches!(crate::weapons::loadout::ws_ref(state).super_state, 1 | 2);
    if force != 0.0 && state.hp > 0 && state.hit_stun_timer <= 0.0 && state.ex_timer <= 0.0 && !in_super {
        state.x += force * enemies::util::DT;
    }
    motor::after_player(state);
}

pub fn exit_state(state: &GameState) -> u8 {
    game::game_ref(state).exit_state
}

/// LevelCoin.Awake: las monedas ya guardadas (PlayerData.GetCoinCollected) no aparecen. Solo despues del init.
pub fn set_saved_coins(state: &mut GameState, bits: u8) {
    game::game(state).coins = bits;
}

/// Golden Master: el jugador donde lo grabo Steam, tambien si es hijo de una plataforma (su localPosition se rehace).
#[cfg(test)]
pub fn place_player(state: &mut GameState, x: f32, y: f32) {
    (state.x, state.y) = (x, y);
    game::game(state).local_par = -1;
}

/// Golden Master: en la caja de viento de un leon (FanBlow), pare o sople; y si va sobre una LevelPlatform.
#[cfg(test)]
pub fn wind_and_platform(state: &GameState) -> (bool, bool) {
    let b = enemies::data::FANS.map(|f| f.blow);
    (b.iter().any(|b| (state.x - b.0).abs() <= b.2 + 40.0), game::game_ref(state).parent >= 0)
}

#[cfg(test)]
pub fn pit_hits(state: &GameState) -> u16 {
    game::game_ref(state).pit_hits
}

pub fn is_pacifist(state: &GameState) -> bool {
    game::game_ref(state).pacifist_run
}

pub fn coins(state: &GameState) -> (u8, u8) {
    let g = game::game_ref(state);
    (g.coins, g.coin_events)
}

pub fn camera_target(state: &GameState) -> f32 {
    camera_pos(state).0
}

/// Cada enemigo decide con su propio DamageReceiver (enemies::target_damageable).
pub fn always_vulnerable(_: &GameState) -> bool {
    true
}

/// AbstractCupheadCamera.CalculateContainsBounds(pad).Contains(p), con la camara de este nivel.
pub fn projectile_on_screen(state: &GameState, x: f32, y: f32, pad: (f32, f32, f32)) -> bool {
    let c = &game::game_ref(state).cam;
    let (cx, cy) = (c.x + c.shake.0, c.y + c.shake.1);
    let (hw, hh) = (camera::HALF_W, camera::ORTHO);
    x >= cx - hw - pad.0 && x < cx + hw + pad.0 && y >= cy - hh - pad.1 && y < cy + hh + pad.2
}

/// CollisionDeath contra Walls, Ceiling y Ground (las LevelPlatform de un sentido no cuentan).
pub fn projectile_hits_solid(state: &GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game::game_ref(state);
    motor::candidates::solids(x, r).any(|i| {
        let (c, dx, dy) = motor::collider(g, i);
        !c.platform
            && g.col_enabled(i)
            && geom::circle_with_axes(&c, dx, dy, x, y, r, |rad| projectiles::axes(i as usize, rad))
    })
}

pub fn clear_sfx(state: &mut GameState) {
    game::game(state).en.sfx = 0;
}

/// Escala en mundo de la LevelPlatform de la que el jugador es hijo (ver tree::parent_scale).
pub fn parent_scale(state: &GameState) -> (f32, f32) {
    let g = game::game_ref(state);
    let p = g.parent;
    let sy = if p >= 0 && (p as usize) < movers::N_COLS { scene_gen::COLLIDERS[p as usize].sx.abs() } else { 1.0 };
    (g.sx_world, sy)
}
