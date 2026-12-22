//! Pruebas de Funfair Fever. Los numeros esperados son medidas sueltas de las tres trazas de Steam (220552, 220752 y
//! 220901); ninguna prueba abre archivos.
mod enemies;
mod shots;
mod terrain;

use super::game::{ForestGame, game, game_ref};
use crate::types::*;

const DT: f32 = 1.0 / 60.0;

fn idle() -> InputState {
    InputState {
        move_x: 0,
        jump_pressed: false,
        jump_held: false,
        dash_pressed: false,
        move_y: 0,
        lock_held: false,
        shoot_held: false,
        ex_pressed: false,
        dash_held: false,
    }
}

/// Partida recien creada, con la intro sin correr.
fn fresh(seed: u32) -> Box<GameState> {
    // SAFETY: GameState es POD (tambien lo crea asi el C++) y game_init_circus lo llena entero.
    let mut s = unsafe { Box::<GameState>::new_zeroed().assume_init() };
    crate::game_init_circus(&mut *s, seed);
    s
}

/// Partida en el primer cuadro con control: la fila 0 de las trazas.
fn start(seed: u32) -> Box<GameState> {
    let mut s = fresh(seed);
    while s.intro_state == INTRO_STATE_BATTLE {
        tick(&mut s);
    }
    s
}

fn tick(s: &mut GameState) {
    crate::game_update(s, &idle(), DT);
}

/// Un cuadro con el jugador clavado en el aire en (x, y), sin recibir golpes.
fn tick_at(s: &mut GameState, x: f32, y: f32) {
    s.invuln_timer = 1.0;
    (s.x, s.y) = (x, y);
    s.grounded = false;
    s.y_norm = 0.0;
    tick(s);
    (s.x, s.y) = (x, y);
}

/// Lleva la camara (que va a velocidad limitada) hasta el jugador.
fn camera_to(s: &mut GameState, x: f32, y: f32) {
    game(s).terrain.cam.x = x;
    for _ in 0..3 {
        tick_at(s, x, y);
    }
}

fn near(a: f32, b: f32, tol: f32) -> bool {
    (a - b).abs() <= tol
}
