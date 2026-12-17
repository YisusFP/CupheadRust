//! Golden Master: alinear los enemigos del arbol con la fila de arranque de la traza.

use super::*;

/// Golden Master: estado y tiempo del Animator del escarabajo `i` (fase de la fila 0 de la traza).
pub fn harness_beetle_anim(state: &mut GameState, i: usize, st: u8, t: f32) {
    let b = &mut game(state).en.beetles[i];
    b.anim.play(st);
    b.anim.t = t;
}

/// Golden Master: el escarabajo `i` ya iba por su path en (x, y) (traza que empieza o se reinicia a mitad de camino).
pub fn harness_beetle_midpath(state: &mut GameState, i: usize, x: f32, y: f32) {
    beetle::set_midpath(&mut game(state).en.beetles[i], &BEETLES[i], x, y);
}

/// Golden Master: alinea los LogHandler con la fila de arranque. `ticks` = ticks hasta la fila en que el collider del
/// handler `h` deja de ser 1 x 1: de ahi salen las vueltas de drop_logs_cr ya corridas (la camara de Rust hace de la de
/// antes de la traza). `anims` = (handler, puesto, clip, tiempo normalizado) de Steam.
pub fn harness_logs_init(state: &mut GameState, h: usize, ticks: u32, anims: &[(usize, usize, String, f32)]) {
    let ymax = util::cam_bounds(&game_ref(state).cam).3;
    let en = &mut game(state).en;
    // vueltas de drop_logs_cr hasta ajustar el collider del handler h
    let mut probe = logs::init(&LOG_HANDLERS[h], &mut 0);
    let mut k = 0u32;
    while !probe.box_set && k < 10_000 {
        logs::drop_step(&mut probe, &LOG_HANDLERS[h], ymax, 1.0 / 60.0);
        k += 1;
    }
    let done = k.saturating_sub(ticks);
    for (i, d) in LOG_HANDLERS.iter().enumerate() {
        let mut hd = logs::init(d, &mut en.rng);
        logs::fast_forward(&mut hd, d, i, ymax, done);
        en.handlers[i] = hd;
    }
    for (hi, rank, clip, norm) in anims {
        let lg = &mut en.handlers[*hi].logs[*rank];
        if let Some(st) = log_anim::state_of(lg.ty as usize, clip) {
            lg.st = st;
            lg.t = norm * log_anim::TABLES[lg.ty as usize].states[st as usize].len;
        }
    }
    en.log_shots = [log_shot::LogShot::default(); log_shot::LOG_SHOTS];
}

/// Golden Master: como sale en la fila de Steam una mariquita creada en este tick: en su sitio de Spawn, aun sin Start
/// (clip por defecto del Animator) pero ya con el radio de escala +-1 (Steam 150445 f990).
pub fn harness_lb_preview(state: &GameState, b: &ladybug::LadyBug) -> ladybug::LadyBug {
    let mut c = *b;
    if c.fresh {
        let (x, y) = ladybug::spawn_pos(&c, game_ref(state));
        c.x = x;
        c.y = y;
        c.scaled = true;
    }
    c
}

/// Golden Master: la camara de Steam en el Update de las mariquitas no se conoce al pixel (las filas K difieren de la
/// que ve ContainsPoint hasta ~3 px en los 178 finales de mariquita de las 5 trazas); dentro de esa franja alrededor de
/// los 100 px de margen, la salida de pantalla sigue a Steam (LADYBUG_FATE: sigue viva tras el tick).
pub fn harness_lb_fate(b: &mut ladybug::LadyBug, cam: &super::super::camera::Cam) {
    let Some(alive) =
        LADYBUG_FATE.with(|c| c.borrow().as_ref().and_then(|v| v.iter().find(|e| e.0 == b.id).map(|e| e.1)))
    else {
        return;
    };
    use super::super::scene_gen::{LEVEL_BOTTOM, LEVEL_LEFT, LEVEL_RIGHT};
    let in_level = b.x >= LEVEL_LEFT - 100.0 && b.x <= LEVEL_RIGHT + 100.0 && b.y >= LEVEL_BOTTOM - 100.0;
    if in_level && (ladybug::screen_margin(b, cam) - 100.0).abs() <= 3.0 {
        b.active = alive;
    }
}

/// Golden Master: los mosquitos siguen las filas L de Steam hasta su primera activacion (Random.Range de Start).
pub fn harness_mosq_sync(state: &mut GameState) {
    for s in game(state).en.mosq.iter_mut() {
        s.phase = mosquito::P_SYNC;
    }
}

/// Golden Master: fase de goTo_cr del mosquito `k` desde su y de Steam (mosquito::harness_sync_y).
pub fn harness_mosq_y(state: &mut GameState, k: usize, y: f32) {
    mosquito::harness_sync_y(game(state), k, y);
}
