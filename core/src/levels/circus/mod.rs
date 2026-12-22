//! Funfair Fever (Platforming_Level_2_1, scene_level_platforming_2_1F): run and gun de la Isla 2.
//! Usa el mismo motor que Forest Follies (geom, raycasts de LevelPlayerMotor, camara Path, plataformas moviles, LevelPit,
//! monedas y salida se compilan desde `levels/forest/` con la escena de este nivel, `scene_gen.rs`). Lo propio va en
//! `enemies/`: trampolin, tablas del pozo, campanas, globos, magos, corredores, canon, mastiles, pretzels, arcade y
//! puesto de hot dogs.
#![allow(dead_code, unused_imports)]
#[path = "../forest/camera.rs"]
mod camera;
pub mod enemies;
// Sin plataformas que se hunden (MAX_SAG = 0): la comparacion del motor comun es constante aqui.
#[allow(clippy::absurd_extreme_comparisons)]
#[path = "../forest/game/mod.rs"]
mod game;
#[path = "../forest/geom.rs"]
mod geom;
#[allow(clippy::needless_range_loop)]
#[path = "../forest/motor/mod.rs"]
mod motor;
#[path = "../forest/movers.rs"]
mod movers;
mod projectiles;
#[rustfmt::skip]
#[allow(dead_code, clippy::excessive_precision)]
mod scene_gen;
#[cfg(test)]
mod tests;
pub mod view;

pub use self::game::{EXIT_DONE, EXIT_WALKING, camera_pos, death_progress, exit_elapsed, update};
pub use self::motor::{after_player, before_player};
pub use self::scene_gen::{LEVEL_LEFT, LEVEL_RIGHT};
use crate::types::*;

pub const X_BOUNDS: (f32, f32) = (LEVEL_LEFT + 25.0, LEVEL_RIGHT - 25.0);

/// Cuadros que la escena de Steam corre antes de Level.Started ademas de la intro de Rust (70 cuadros): los clips que
/// arrancan con la escena van en 1.2469 s en la fila 0 de las tres trazas y las plataformas en 1.2244 s de recorrido.
const SCENE_PREROLL: u32 = 5;

pub fn init(state: &mut GameState) {
    game::init(state);
    for k in 0..SCENE_PREROLL {
        enemies::scene_frame(state, 1.0 / 60.0, k > 0);
    }
}

pub fn exit_state(state: &GameState) -> u8 {
    game::game_ref(state).exit_state
}

/// LevelCoin.Awake: las monedas ya guardadas (PlayerData.GetCoinCollected) no aparecen. Solo despues del init.
pub fn set_saved_coins(state: &mut GameState, bits: u8) {
    game::game(state).coins = bits;
}

pub fn is_pacifist(state: &GameState) -> bool {
    game::game_ref(state).pacifist_run
}

/// Monedas recogidas (bits) y recogidas en este cuadro.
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

/// AbstractCupheadCamera.CalculateContainsBounds(padding).Contains(p) con la camara del nivel (con temblor).
/// `pad` = (izquierda/derecha, abajo, arriba).
pub fn projectile_on_screen(state: &GameState, x: f32, y: f32, pad: (f32, f32, f32)) -> bool {
    let c = &game::game_ref(state).cam;
    let (cx, cy) = (c.x + c.shake.0, c.y + c.shake.1);
    let (hw, hh) = (camera::HALF_W, camera::ORTHO);
    x >= cx - hw - pad.0 && x < cx + hw + pad.0 && y >= cy - hh - pad.1 && y < cy + hh + pad.2
}

/// CollisionDeath.PlayerProjectileDefault (Walls, Ceiling, Ground); las LevelPlatform de un sentido no cuentan. Las
/// paredes de la camara tampoco: en las tres trazas las balas siguen vivas mas alla del borde y pegan ahi (220752
/// f1652 mata a un muneco a 934 px del centro).
pub fn projectile_hits_solid(state: &GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game::game_ref(state);
    let mut solids = motor::candidates::solids(x, r).filter(|&i| i != motor::COL_CAM_LEFT && i != motor::COL_CAM_RIGHT);
    solids.any(|i| {
        let (c, dx, dy) = motor::collider(g, i);
        !c.platform
            && g.col_enabled(i)
            && geom::circle_with_axes(&c, dx, dy, x, y, r, |rad| projectiles::axes(i as usize, rad))
    })
}

/// Limpia los sonidos del cuadro al empezar el tick.
pub fn clear_sfx(state: &mut GameState) {
    game::game(state).en.sfx = 0;
}

/// Escala en mundo de la LevelPlatform de la que el jugador es hijo (ver forest::parent_scale). Aqui x e y no son
/// iguales en todas: Platform_Floating_A2 mide 1.1111 en y y la caja del jugador crece con ella (Steam 220901 f6821:
/// medio alto 58.33 en vez de 52.5).
pub fn parent_scale(state: &GameState) -> (f32, f32) {
    let g = game::game_ref(state);
    let Some(&(from, n, _)) = scene_gen::COL_CHAIN.get(g.parent as usize) else { return (g.sx_world, 1.0) };
    let chain = &scene_gen::CHAIN[from as usize..from as usize + n as usize];
    (g.sx_world, chain.iter().fold(1.0, |s, t| s * t.sy).abs())
}

/// Veces que LevelPit lanzo al jugador.
pub fn pit_hits(state: &GameState) -> u16 {
    if state.level_id == LEVEL_CIRCUS { game::game_ref(state).pit_hits } else { 0 }
}

pub fn enemies_ref(state: &GameState) -> &enemies::Enemies {
    &game::game_ref(state).en
}
