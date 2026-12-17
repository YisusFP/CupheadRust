//! Cuadros en pausa del parry (PauseManager): Update sin FixedUpdate de los enemigos del arbol.
use super::*;

/// Cuadros de render en pausa (parry) de este tick: en el juego uno si el tick va en pausa (dt 0).
pub(super) fn paused_frames(dt: f32) -> i32 {
    #[cfg(test)]
    {
        let v = PAUSE_FRAMES.with(|c| c.get());
        if v >= 0 {
            return v;
        }
        if UPDATES.with(|c| c.get()).0 >= 0 {
            return 0;
        }
    }
    if dt > 0.0 { 0 } else { 1 }
}

/// Cuadro en pausa: PauseManager apaga los componentes (sin Update) y los Animator, pero las corrutinas de los
/// escarabajos siguen con CupheadTime.Delta 0 (Steam 150445 f920-f931).
pub(super) fn paused_step(state: &mut GameState) {
    let mut en = game_ref(state).en;
    spawner::beetles_paused(&mut en, game_ref(state));
    log_level::paused(&mut en);
    ladybugs::paused(&mut en, game_ref(state));
    game(state).en = en;
    {
        // corrutinas de las mariposas con CupheadTime.Delta 0
        let p = (state.x, state.y);
        let g = game(state);
        let cam = g.cam;
        butterfly::update(&mut g.en.bf_spawner, &mut g.en.butterflies, &mut g.en.rng, &cam, p, 0.0);
    }
    // la pausa acaba en este cuadro (hitstop_timer ya en 0 tras restarle el dt)
    #[allow(unused_mut)]
    let mut ending = state.hitstop_timer <= 0.0;
    #[cfg(test)]
    if let Some(e) = PAUSE_END.with(|c| c.get()) {
        ending = e;
    }
    mosquito::paused(game(state), ending);
}
