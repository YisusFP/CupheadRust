//! Treetop Trouble (Platforming_Level_1_2, scene_level_platforming_1_2F): segundo nivel run and gun, sube por el arbol.
//! Usa el mismo motor que Forest Follies: geom, motor (raycasts de LevelPlayerMotor), camara Path (aqui con moveY),
//! plataformas moviles/que se hunden, LevelPit, monedas y salida se compilan desde `levels/forest/` con la escena
//! de este nivel (`scene_gen.rs`). Propio del arbol: PlatformingLevelPitMoveTrigger (en game), las plataformas de
//! los mosquitos (movers detras de los de pingpong_cr) y los enemigos (enemies/).
#![allow(dead_code, unused_imports)]
#[path = "../forest/camera.rs"]
mod camera;
pub mod enemies;
pub(crate) mod projectiles;
#[cfg(test)]
use crate::game_init_tree as init_projectile_test;
#[path = "../forest/game/mod.rs"]
mod game;
#[path = "../forest/geom.rs"]
mod geom;
#[path = "../forest/motor/mod.rs"]
mod motor;
#[path = "../forest/movers.rs"]
mod movers;
pub mod view;
#[rustfmt::skip]
#[allow(dead_code, clippy::excessive_precision)]
mod scene_gen;
#[cfg(test)]
mod tests;

pub use self::game::{EXIT_DONE, EXIT_WALKING, camera_pos, death_progress, exit_elapsed, update};
pub use self::motor::{after_player, before_player};
pub use self::scene_gen::{LEVEL_LEFT, LEVEL_RIGHT, MOSQS};
use crate::types::*;

/// Id del nivel en GameState.level_id.
pub const LEVEL_ID: u8 = LEVEL_TREE;

pub fn init(state: &mut GameState) {
    game::init(state);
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

pub fn coins(state: &GameState) -> (u8, u8) {
    let g = game::game_ref(state);
    (g.coins, g.coin_events)
}

pub const X_BOUNDS: (f32, f32) = (LEVEL_LEFT + 25.0, LEVEL_RIGHT - 25.0);

pub fn camera_target(state: &GameState) -> f32 {
    camera_pos(state).0
}
pub fn always_vulnerable(_: &GameState) -> bool {
    true
}

/// Veces que LevelPit lanzo al jugador (para el Golden Master).
pub fn pit_hits(state: &GameState) -> u16 {
    if state.level_id == LEVEL_TREE { game::game_ref(state).pit_hits } else { 0 }
}

/// LevelPit.ExtraOffset actual (PlatformingLevelPitMoveTrigger).
pub fn pit_extra(state: &GameState) -> f32 {
    game::game_ref(state).pit_extra
}

/// Igual que forest::projectile_on_screen, con la camara del arbol.
pub fn projectile_on_screen(state: &GameState, x: f32, y: f32, pad: (f32, f32, f32)) -> bool {
    let c = &game::game_ref(state).cam;
    let (cx, cy) = (c.x + c.shake.0, c.y + c.shake.1);
    let (hw, hh) = (camera::HALF_W, camera::ORTHO);
    x >= cx - hw - pad.0 && x < cx + hw + pad.0 && y >= cy - hh - pad.1 && y < cy + hh + pad.2
}

/// Igual que forest::projectile_hits_solid (Walls, Ceiling, Ground; las LevelPlatform de un sentido no cuentan).
pub fn projectile_hits_solid(state: &GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game::game_ref(state);
    for i in motor::candidates::solids(x, r) {
        let (c, dx, dy) = motor::collider(g, i);
        if c.platform || !g.col_enabled(i) {
            continue;
        }
        if geom::circle_with_axes(&c, dx, dy, x, y, r, |rad| projectiles::axes(i as usize, rad)) {
            return true;
        }
    }
    false
}

pub fn clear_sfx(state: &mut GameState) {
    game::game(state).en.sfx = 0;
}

// ---- Golden Master ----

pub const N_MOVERS: usize = movers::N_MOVERS;
pub const N_PINGPONG: usize = movers::N_PINGPONG;

/// Adelanta `n` cuadros de Update solo a las plataformas de pingpong_cr (ver forest::preroll_movers).
pub fn preroll_mover(state: &mut GameState, i: usize, n: u32, dt: f32) {
    let g = game::game(state);
    for _ in 0..n {
        movers::step_mover(&scene_gen::MOVERS[i], &mut g.movers[i], dt);
    }
}

/// Centro en mundo del collider de suelo de cada mover (pingpong y mosquitos).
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

/// Mover del que el jugador es hijo, si hay.
pub fn parent_mover(state: &GameState) -> Option<usize> {
    let p = game::game_ref(state).parent;
    if p >= 0 && (p as usize) < movers::N_COLS && scene_gen::COLLIDERS[p as usize].mover >= 0 {
        Some(scene_gen::COLLIDERS[p as usize].mover as usize)
    } else {
        None
    }
}

/// Golden Master: corre la plataforma `i` de pingpong_cr sobre su path y ajusta la fase (ver forest::nudge_mover).
pub fn nudge_mover(state: &mut GameState, i: usize, dx: f32, dy: f32) {
    if i >= movers::N_PINGPONG {
        let s = &mut game::game(state).movers[i];
        s.x += dx;
        s.y += dy;
        return;
    }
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
        s.t = (along * time).clamp(0.0, time) + 1.0 / 60.0;
    }
}

/// Posicion (transform de la LevelPlatform hija) del mosquito `k`.
pub fn mosq_platform(state: &GameState, k: usize) -> (f32, f32) {
    let m = &game::game_ref(state).movers[movers::N_PINGPONG + k];
    (m.x, m.y)
}

/// Golden Master: coloca la LevelPlatform del mosquito `k` donde la grabo Steam (filas L de BossCapture), con su
/// collider encendido o apagado (KillPlatform la desactiva). Si el jugador es su hijo, lo arrastra igual que Update.
pub fn set_mosq_platform(state: &mut GameState, k: usize, x: f32, y: f32, on: bool) {
    let i = movers::N_PINGPONG + k;
    let g = game::game(state);
    let (ox, oy) = (g.movers[i].x, g.movers[i].y);
    g.movers[i].x = x;
    g.movers[i].y = y;
    for (c, col) in scene_gen::COLLIDERS.iter().enumerate() {
        if col.mover as usize == i && col.mover >= 0 {
            g.set_col_enabled(c as i16, on);
        }
    }
    let _ = (ox, oy);
}

pub const N_MOSQ: usize = scene_gen::MOSQS.len();

/// Golden Master: segmento del path (inicio, fin) del transform de la Sag de cada mover de pingpong_cr.
#[cfg(test)]
pub fn scene_movers() -> Vec<((f32, f32), (f32, f32))> {
    scene_gen::MOVERS
        .iter()
        .zip(scene_gen::MOVER_PLAT.iter())
        .map(|(m, p)| ((m.ox + m.p0.0 + p.0, m.oy + m.p0.1 + p.1), (m.ox + m.p1.0 + p.0, m.oy + m.p1.1 + p.1)))
        .collect()
}

/// Golden Master: transform de escena de la LevelPlatform de cada mosquito.
#[cfg(test)]
pub fn scene_mosq_platforms() -> Vec<(f32, f32)> {
    scene_gen::MOSQS.iter().map(|q| (q.x + q.plat.0, q.y + q.plat.1)).collect()
}

/// Hundimiento actual (PlatformingLevelPlatformSag) del collider de suelo del mover `i`.
pub fn mover_sag(state: &GameState, i: usize) -> f32 {
    let g = game::game_ref(state);
    for (c, col) in scene_gen::COLLIDERS.iter().enumerate() {
        if col.mover >= 0 && col.mover as usize == i && col.sag > 0.0 {
            return g.sag_y(c as i16);
        }
    }
    0.0
}

/// Golden Master: la camara (modo Path) se mueve con Time.deltaTime de render, que la traza no graba; el arnes la
/// pone donde la grabo BossCapture (fila K) antes de cada tick, como la ve el FixedUpdate (pozo y paredes).
pub fn set_camera(state: &mut GameState, x: f32, y: f32, pit_y: f32) {
    // las filas K son el transform de Steam, con _shakeAdd: motor::before_player le vuelve a sumar el temblor
    let (sx, sy) = (state.shake_x, state.shake_y);
    let c = &mut game::game(state).cam;
    c.x = x - sx;
    c.y = y - sy;
    c.pit_cam_y = pit_y - sy;
    state.cam_x = x - sx;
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

/// Indice del collider padre del jugador (-1 sin padre). Diagnostico.
pub fn parent_index(state: &GameState) -> i16 {
    game::game_ref(state).parent
}

/// Rayos del motor (diagnostico): (up.able, up.pos, up.col, right.able, right.pos, down.able, down.pos).
#[cfg(test)]
pub fn rays_dbg(state: &GameState) -> String {
    let r = game::game_ref(state).rays;
    format!(
        "up=({},{:.3},{}) right=({},{:.3},{}) left=({},{:.3},{}) down=({},{:.3},{})",
        r.up.able,
        r.up.pos,
        r.up.col,
        r.right.able,
        r.right.pos,
        r.right.col,
        r.left.able,
        r.left.pos,
        r.left.col,
        r.down.able,
        r.down.pos,
        r.down.col
    )
}

/// Enemigos del arbol (lectura para el arnes y la vista).
pub fn enemies_ref(state: &GameState) -> &enemies::Enemies {
    &game::game_ref(state).en
}
