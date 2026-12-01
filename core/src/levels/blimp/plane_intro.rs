//! Entrada del avion durante las tarjetas READY?/WALLOP!. PlanePlayerAnimationController.LevelInit apaga el
//! sprite (`Level.Current.Started` es false) y Level.startBattle_cr llama a PlayIntro tras
//! `WaitForSeconds(0.4 + EndTransitionDelay)` y `WaitForSeconds(0.25)`: enciende el sprite y hace
//! `animator.Play("Intro")` (anim_player_plane_intro, 1.7917 s, sale a Idle por exitTime). La intro termina
//! antes de Level.Started (0.65 + 1.79 < 2.82 s), por eso las trazas, que empiezan ahi, ya estan en Idle.
use super::game::game;
use crate::plane::anim_plane_gen as pa;
use crate::types::*;

/// Segundos de la fase INTRO_STATE_BATTLE en que Level.startBattle_cr llama a PlayIntro (0.4 + 0.25; en el
/// port EndTransitionDelay ya va dentro del inicio de las tarjetas, igual que el PLAYER_INTRO_DELAY de tierra).
pub const PLANE_PLAY_INTRO: f32 = 0.4 + 0.25;

/// Un cuadro de la fase INTRO_STATE_BATTLE (antes de que corra PlanePlayer::step).
pub fn step(state: &mut GameState, dt: f32) {
    if state.intro_state != INTRO_STATE_BATTLE {
        return;
    }
    let t = state.intro_timer;
    let g = game(state);
    if !g.plane_intro {
        if t >= PLANE_PLAY_INTRO {
            g.plane_intro = true;
            g.plane.anim.play(pa::S_INTRO);
            g.plane.anim.step(&pa::TABLE, t - PLANE_PLAY_INTRO);
        }
    } else {
        g.plane.anim.step(&pa::TABLE, dt);
    }
}

/// El sprite del avion sigue apagado (LevelInit) hasta PlayIntro.
pub fn hidden(state: &GameState) -> bool {
    state.intro_state == INTRO_STATE_BATTLE && !super::game::game_ref(state).plane_intro
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::levels::blimp::{PLANE_START, game_ref};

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

    fn fresh() -> GameState {
        let mut s = core::mem::MaybeUninit::<GameState>::uninit();
        crate::game_init_blimp(s.as_mut_ptr(), 7);
        unsafe { s.assume_init() }
    }

    /// Hasta el primer cuadro jugable: oculto, Intro desde 0.65 s, Idle al acabar el clip y sin moverse.
    fn check_intro(s: &mut GameState) {
        let (mut shown_at, mut idle_at, mut f) = (None, None, 0u32);
        while s.intro_state != INTRO_STATE_FIGHT && f < 600 {
            let input = InputState { move_x: 1, move_y: 1, shoot_held: true, ..idle() };
            crate::game_update(s, &input, DT);
            f += 1;
            let st = game_ref(s).plane.anim.state;
            if shown_at.is_none() && !hidden(s) {
                shown_at = Some(f);
                assert_eq!(st, pa::S_INTRO, "PlayIntro reproduce Intro");
            }
            if shown_at.is_some() && idle_at.is_none() && st == pa::S_IDLE {
                idle_at = Some(f);
            }
        }
        let (shown, idle_f) = (shown_at.expect("aparece"), idle_at.expect("vuelve a Idle"));
        assert!(shown.abs_diff((PLANE_PLAY_INTRO * 60.0).round() as u32) <= 1, "PlayIntro a 0.65 s: {shown}");
        // anim_player_plane_intro: 43 cuadros a 24 fps = 1.7917 s -> Idle por exitTime 1.0
        assert!((idle_f - shown).abs_diff(108) <= 1, "Intro dura 1.79 s: {} cuadros", idle_f - shown);
        assert_eq!(s.intro_state, INTRO_STATE_FIGHT, "llega al combate");
        assert_eq!(game_ref(s).plane.anim.state, pa::S_IDLE);
        assert!(!hidden(s));
        // Durante las tarjetas el avion no se mueve ni dispara (levelStarted = false).
        assert_eq!((game_ref(s).plane.motor.x, game_ref(s).plane.motor.y), PLANE_START);
        assert!(s.bullets.iter().all(|b| !b.active));
    }

    #[test]
    fn plane_plays_intro_during_cards_and_after_retry() {
        let mut s = fresh();
        assert!(hidden(&s), "LevelInit: sprite apagado");
        check_intro(&mut s);
        // Retry: main.cpp vuelve a llamar a game_init_blimp, mismo camino.
        crate::game_init_blimp(&mut s, 11);
        assert!(hidden(&s));
        check_intro(&mut s);
    }
}
