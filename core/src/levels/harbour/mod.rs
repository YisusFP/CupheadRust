//! Perilous Piers (Platforming_Level_3_1, scene_level_platforming_3_1F): run and gun del puerto (Isla 3).
//! Reutiliza el motor de Forest Follies (`levels/forest/{game,geom,motor,movers}`) con su propia escena. Propio del
//! puerto: la camara (camera.rs: CupheadLevelCamera con autoscroll y OffsetCamera, que usa el pulpo), las plataformas
//! que llevan los objetos (tentaculos, cangrejos, cabeza del pulpo) y los enemigos (enemies/).
#![allow(dead_code, unused_imports)]
mod camera;
pub mod enemies;
#[path = "../forest/game/mod.rs"]
mod game;
#[path = "../forest/geom.rs"]
mod geom;
#[path = "../forest/motor/mod.rs"]
mod motor;
#[path = "../forest/movers.rs"]
mod movers;
#[path = "../tree/projectiles.rs"]
pub(crate) mod projectiles;
#[rustfmt::skip]
#[allow(clippy::excessive_precision)]
mod scene_gen;
#[cfg(test)]
mod tests;
pub mod view;
#[cfg(test)]
use crate::game_init_harbour as init_projectile_test;

pub use self::game::{EXIT_DONE, EXIT_WALKING, camera_pos, death_progress, exit_elapsed};
pub use self::motor::after_player;
pub use self::scene_gen::{LEVEL_LEFT, LEVEL_RIGHT};
use crate::types::*;

pub const LEVEL_ID: u8 = LEVEL_HARBOUR;
pub const X_BOUNDS: (f32, f32) = (LEVEL_LEFT + 25.0, LEVEL_RIGHT - 25.0);

pub fn init(state: &mut GameState) {
    game::init(state);
    // El spawn esta 49 px sobre el muelle: Cuphead cae durante la carga y ya esta de pie al empezar.
    let g = game::game(state);
    let down = g.rays.down;
    if down.col >= 0 {
        state.y = down.pos;
        let r = motor::raycasts(game::game_ref(state), state.x, state.y);
        game::game(state).rays = r;
        state.ground_y = r.down.pos;
        state.grounded = true;
    }
    enemies::preroll(state);
}

/// Cuadro del nivel: FixedUpdate de los objetos, pozo, salida, monedas y camara; luego las corrutinas de los objetos,
/// que en Unity corren despues de todos los Update y ya ven la camara movida (Steam 234727 fila 1916: la langosta sale
/// a 350 px del borde de esa misma fila).
pub fn update(state: &mut GameState, dt: f32) {
    game::update(state, dt);
    enemies::coroutines(state, dt);
}

/// LevelPlayerMotor.FixedUpdate. Los cangrejos se mueven en FixedUpdate, asi que un golpe (que suelta al jugador en la
/// fase de colisiones) llega despues de que lo arrastraran (Steam 234501 fila 1922); el motor comun supone plataformas
/// de Update, que ya no lo arrastran.
pub fn before_player(state: &mut GameState, input: &InputState, dt: f32) -> InputState {
    if !state.grounded {
        state.x += enemies::crab_drag(game::game_ref(state));
    }
    motor::before_player(state, input, dt)
}

pub fn exit_state(state: &GameState) -> u8 {
    game::game_ref(state).exit_state
}

/// LevelCoin.Awake: las monedas ya guardadas (PlayerData.GetCoinCollected) no aparecen. Solo despues del init.
pub fn set_saved_coins(state: &mut GameState, bits: u8) {
    game::game(state).coins = bits;
}

/// Sin bajas por dano (Level.ScoringData.pacifistRun). El parry de un krill o una estrella no cuenta: OnParry llama a
/// Die() sin pasar por OnDamageTaken.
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

/// Cada enemigo decide con su DamageReceiver (enemies::target_damageable).
pub fn always_vulnerable(_: &GameState) -> bool {
    true
}

pub fn clear_sfx(state: &mut GameState) {
    game::game(state).en.sfx = 0;
}

/// Igual que forest::projectile_on_screen, con la camara del puerto.
pub fn projectile_on_screen(state: &GameState, x: f32, y: f32, pad: (f32, f32, f32)) -> bool {
    let c = &game::game_ref(state).cam;
    let (cx, cy) = (c.x + c.shake.0, c.y + c.shake.1);
    let (hw, hh) = (camera::HALF_W, camera::ORTHO);
    x >= cx - hw - pad.0 && x < cx + hw + pad.0 && y >= cy - hh - pad.1 && y < cy + hh + pad.2
}

/// Igual que forest::projectile_hits_solid (Walls, Ceiling, Ground; las LevelPlatform no cuentan).
pub fn projectile_hits_solid(state: &GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game::game_ref(state);
    motor::candidates::solids(x, r).any(|i| {
        let (c, dx, dy) = motor::collider(g, i);
        !c.platform
            && g.col_enabled(i)
            && geom::circle_with_axes(&c, dx, dy, x, y, r, |rad| projectiles::axes(i as usize, rad))
    })
}

/// Escala en mundo de la LevelPlatform de la que el jugador es hijo (ver tree::parent_scale).
pub fn parent_scale(state: &GameState) -> (f32, f32) {
    let g = game::game_ref(state);
    let p = g.parent;
    let sy = if p >= 0 && (p as usize) < movers::N_COLS { scene_gen::COLLIDERS[p as usize].sx.abs() } else { 1.0 };
    (g.sx_world, sy)
}

pub fn enemies_ref(state: &GameState) -> &enemies::Enemies {
    &game::game_ref(state).en
}
