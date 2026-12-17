//! Formas de dano de los enemigos del arbol para el modo de depuracion (F1): `[12, x, y, medio ancho, medio alto,
//! giro]`; los circulos van como su caja.
use super::*;

pub fn debug_shapes(state: &GameState, out: &mut [[f32; 6]; 96]) -> usize {
    let en = &game_ref(state).en;
    let mut n = 0usize;
    let mut push = |x: f32, y: f32, hw: f32, hh: f32, rot: f32| {
        if n < out.len() {
            out[n] = [12.0, x, y, hw, hh, rot.to_radians()];
            n += 1;
        }
    };
    for (w, d) in en.woodpeckers.iter().zip(WOODPECKERS.iter()).filter(|(w, _)| !w.gone) {
        let b = woodpecker::obb(w, d);
        push(b.0, b.1, b.2, b.3, b.4);
    }
    for (b, d) in en.beetles.iter().zip(BEETLES.iter()).filter(|(b, _)| b.col_on) {
        let c = beetle::circle(b, d);
        push(c.0, c.1, c.2, c.2, 0.0);
    }
    for b in en.ladybugs.iter().filter(|b| b.active && !b.fresh) {
        let c = ladybug::circle(b);
        push(c.0, c.1, c.2, c.2, 0.0);
    }
    if let Some(b) = dragonfly::bounds(&en.dragonfly) {
        push(b.0, b.1, b.2, b.3, 0.0);
    }
    for s in en.log_shots.iter().filter(|s| s.active) {
        let c = log_shot::center(s);
        push(c.0, c.1, log_shot::SHOT_R, log_shot::SHOT_R, 0.0);
    }
    for s in en.df_shots.iter().filter(|s| s.active()) {
        push(s.x, s.y, df_shot::SHOT_R, df_shot::SHOT_R, 0.0);
    }
    for (h, d) in en.handlers.iter().zip(LOG_HANDLERS.iter()).filter(|(h, _)| h.alive) {
        for k in 0..h.n as usize {
            let b = logs::log_box(h, d, k);
            push(b.0, b.1, b.2, b.3, 0.0);
        }
    }
    n
}
