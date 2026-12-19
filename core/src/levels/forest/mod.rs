//! Forest Follies (Platforming_Level_1_1, scene_level_platforming_1_1F): primer nivel run and gun.
//! Capa 0-1: geometria de la escena, motor de plataformas (raycasts de LevelPlayerMotor), plataformas
//! moviles/que se hunden, camara Path, LevelPit, monedas y salida. Capa 3: enemigos (enemies/).
// La API de salida/monedas/colliders la usaran la capa de enemigos y el render (aun sin conectar).
#![allow(dead_code, unused_imports)]
mod camera;
#[path = "../tree/projectiles.rs"]
pub(crate) mod projectiles;
#[cfg(test)]
use crate::game_init_forest as init_projectile_test;
pub mod enemies;
mod game;
mod geom;
mod motor;
mod movers;
#[rustfmt::skip]
#[allow(dead_code, clippy::excessive_precision)]
mod scene_gen;
#[cfg(test)]
mod tests;
pub mod view;

pub use self::game::{EXIT_DONE, EXIT_WALKING, camera_pos, death_progress, exit_elapsed, init, update};
pub use self::motor::{after_player, before_player};
pub use self::scene_gen::{LEVEL_LEFT, LEVEL_RIGHT};
use crate::types::*;

/// Estado de la salida (EXIT_*), monedas recogidas (bits) y monedas recogidas en este cuadro.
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

pub fn coins(state: &GameState) -> (u8, u8) {
    let g = game::game_ref(state);
    (g.coins, g.coin_events)
}

pub const X_BOUNDS: (f32, f32) = (LEVEL_LEFT + 25.0, LEVEL_RIGHT - 25.0);

pub fn camera_target(state: &GameState) -> f32 {
    camera_pos(state).0
}
pub fn no_hit(_: &mut GameState, _: f32, _: f32, _: f32) -> bool {
    false
}
pub fn no_box_hit(_: &mut GameState, _: f32, _: f32, _: f32, _: f32) -> bool {
    false
}
pub fn not_vulnerable(_: &GameState) -> bool {
    false
}
/// Los enemigos deciden con su propio DamageReceiver (enemies::target_damageable).
pub fn always_vulnerable(_: &GameState) -> bool {
    true
}
pub fn no_damage(_: &mut GameState, _: f32) {}

/// Golden Master: las corrutinas pingpong_cr arrancan en Start(), un tiempo variable antes de Level.Started
/// (carga de la escena). El arnes adelanta `n` cuadros de Update solo a las plataformas moviles.
pub fn preroll_movers(state: &mut GameState, n: u32, dt: f32) {
    let g = game::game(state);
    #[allow(clippy::needless_range_loop)]
    for _ in 0..n {
        for (m, s) in scene_gen::MOVERS.iter().zip(g.movers.iter_mut()) {
            movers::step_mover(m, s, dt);
        }
    }
}

/// Centro en mundo del collider de suelo de cada plataforma movil: (indice de mover, x, y).
pub fn mover_centers(state: &GameState) -> [(f32, f32); movers::N_MOVERS] {
    let g = game::game_ref(state);
    let mut out = [(f32::NAN, f32::NAN); movers::N_MOVERS];
    for (i, c) in scene_gen::COLLIDERS.iter().enumerate() {
        if c.mover >= 0 && c.kind == geom::GROUND && out[c.mover as usize].0.is_nan() {
            let (col, dx, dy) = motor::collider(g, i as i16);
            out[c.mover as usize] = (col.cx + dx, col.cy + dy);
        }
    }
    out
}

/// Igual que `preroll_movers` pero para una sola plataforma (cada corrutina se ajusta por separado).
pub fn preroll_mover(state: &mut GameState, i: usize, n: u32, dt: f32) {
    let g = game::game(state);
    for _ in 0..n {
        movers::step_mover(&scene_gen::MOVERS[i], &mut g.movers[i], dt);
    }
}

pub const N_MOVERS: usize = movers::N_MOVERS;

/// Plataforma movil de la que el jugador es hijo (indice de mover), si hay.
pub fn parent_mover(state: &GameState) -> Option<usize> {
    let p = game::game_ref(state).parent;
    if p >= 0 && (p as usize) < movers::N_COLS && scene_gen::COLLIDERS[p as usize].mover >= 0 {
        Some(scene_gen::COLLIDERS[p as usize].mover as usize)
    } else {
        None
    }
}

/// Golden Master: corre la plataforma `i` sobre su path (dx, dy) y ajusta la fase de su tween para que siga desde
/// ahi. pingpong_cr avanza con el deltaTime de Update, que la traza no puede grabar (dentro de FixedUpdate vale
/// 0.0166667); el arnes absorbe ese jitter igual que en la flor.
pub fn nudge_mover(state: &mut GameState, i: usize, dx: f32, dy: f32) {
    let m = &scene_gen::MOVERS[i];
    let s = &mut game::game(state).movers[i];
    let (px, py) = (m.p1.0 - m.p0.0, m.p1.1 - m.p0.1);
    let len2 = px * px + py * py;
    if len2 <= 0.0 {
        return;
    }
    s.x += dx;
    s.y += dy;
    if s.phase == movers::MV_TWEEN {
        let v = ((s.x - m.ox - m.p0.0) * px + (s.y - m.oy - m.p0.1) * py) / len2;
        let time = movers::path_distance(m) / m.speed;
        let along = if s.going_up { v } else { 1.0 - v };
        // step_mover coloca con `t` y luego suma dt: la siguiente colocacion es un paso despues de esta posicion.
        s.t = (along * time).clamp(0.0, time) + 1.0 / 60.0;
    }
}

/// Golden Master: pasa al hundimiento de la plataforma padre la parte de `dy` que explica su tween (ver
/// movers::sync_sag) y devuelve el resto; `None` si no se esta hundiendo o el resto pasa de `max`.
pub fn nudge_sag(state: &mut GameState, dy: f32, max: f32) -> Option<f32> {
    let g = game::game(state);
    let slot = g.sag_slot(g.parent)?;
    movers::sync_sag(&mut g.sag[slot], dy, max)
}

/// Veces que LevelPit lanzo al jugador (para el Golden Master).
pub fn pit_hits(state: &GameState) -> u16 {
    if state.level_id == LEVEL_FOREST { game::game_ref(state).pit_hits } else { 0 }
}

/// AbstractCupheadCamera.CalculateContainsBounds(padding).Contains(p) con la camara del bosque (con temblor): las balas
/// del jugador se destruyen fuera de ella (AbstractProjectile.Update) en vez de los limites fijos de las arenas.
/// `pad` = (izquierda/derecha, abajo, arriba).
pub fn projectile_on_screen(state: &GameState, x: f32, y: f32, pad: (f32, f32, f32)) -> bool {
    let c = &game::game_ref(state).cam;
    let (cx, cy) = (c.x + c.shake.0, c.y + c.shake.1);
    let (hw, hh) = (camera::HALF_W, camera::ORTHO);
    x >= cx - hw - pad.0 && x < cx + hw + pad.0 && y >= cy - hh - pad.1 && y < cy + hh + pad.2
}

/// CollisionDeath.PlayerProjectileDefault (Walls, Ceiling, Ground): la bala choca con un collider con tag Wall, Ceiling o
/// Ground (hijos de los PlatformingLevelEditorPlatform solidos, Level_Ground y las paredes de la camara). Las
/// LevelPlatform de un sentido (Untagged) no se cuentan.
pub fn projectile_hits_solid(state: &GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game::game_ref(state);
    for i in motor::candidates::solids(x, r) {
        let (c, dx, dy) = motor::collider(g, i);
        if c.platform || !g.col_enabled(i) {
            continue;
        }
        if geom::circle_hits_box(&c, dx, dy, x, y, r) {
            return true;
        }
    }
    false
}

/// Enemigos del nivel (lectura para el render y el Golden Master).
/// Limpia los sonidos de los enemigos al empezar el tick (como sfx_flags en update_frame).
pub fn clear_sfx(state: &mut GameState) {
    game::game(state).en.sfx = 0;
}

pub fn enemies_ref(state: &GameState) -> &enemies::Enemies {
    &game::game_ref(state).en
}

/// Golden Master: los enemigos de tierra, los spawners flotantes y las mariposas corren desde Start()/Awake(), antes
/// de Level.Started (la carga de la escena). El arnes adelanta `n` cuadros solo a los enemigos.
pub fn preroll_enemies(state: &mut GameState, n: u32, dt: f32) {
    for _ in 0..n {
        enemies::update_pre_start(state, dt);
    }
}

/// Golden Master: Level.OnLevelStartEvent llega `n` cuadros antes de la fila 0 de la traza (los Spiker de Steam van
/// 6 cuadros por delante del arranque en la fila 0). Corre esos cuadros solo para los enemigos, ya con el nivel empezado.
pub fn preroll_level_start(state: &mut GameState, n: u32, dt: f32) {
    for _ in 0..n {
        enemies::update_started(state, dt);
    }
}

/// Golden Master: alinea la fase del Spiker `i` con su posicion en Steam (ver enemies::spiker::nudge).
pub fn nudge_spiker(state: &mut GameState, i: usize, steam_y: f32) {
    enemies::spiker::nudge(&mut game::game(state).en.spikers[i], i, steam_y);
}

/// Golden Master: mata la maquina de bellotas (Die(): colliders apagados) si sigue viva. Devuelve true si estaba viva.
pub fn force_maker_death(state: &mut GameState) -> bool {
    let g = game::game(state);
    if g.en.maker.dying {
        return false;
    }
    g.en.maker.hp = 0.0;
    enemies::acorn::maker_die(&mut g.en.maker, &mut g.en.acorns);
    for &k in scene_gen::ACORN_MAKER_COLS.iter() {
        g.set_col_enabled(k, false);
    }
    true
}

/// La maquina de bellotas ya murio (Die() en curso o terminado).
pub fn maker_dead(state: &GameState) -> bool {
    game::game_ref(state).en.maker.dying
}

/// Golden Master: tiempo del clip Idle del Lobber `i` (Awake lo arranca en un punto al azar).
pub fn set_lobber_idle(state: &mut GameState, i: usize, t: f32) {
    let l = &mut game::game(state).en.lobbers[i];
    l.anim = enemies::shooter::SA_IDLE;
    l.anim_t = t;
}

/// Escala en mundo (lossyScale) de la LevelPlatform de la que el jugador es hijo: escala su collider.
/// Devuelve (x, y): la y la fija AddChild/ClearParent (localScale.y = 1); la x es la escala en mundo que
/// dejo el ultimo SetScale del AnimationController (ver Game::sx_world). Steam 144823 f7283/f7290/f7370.
pub fn parent_scale(state: &GameState) -> (f32, f32) {
    let g = game::game_ref(state);
    let p = g.parent;
    let sy = if p >= 0 && (p as usize) < movers::N_COLS { scene_gen::COLLIDERS[p as usize].sx.abs() } else { 1.0 };
    (g.sx_world, sy)
}
