//! Mausoleum I (MausoleumLevel.cs): minijuego de parry de fantasmas para desbloquear Super Art I.
pub mod consts;
pub mod sim;
pub mod view;

pub use self::consts::*;
#[allow(unused_imports)]
pub use self::sim::{confirm_dialogue, game, game_ref, init, platforms_before_player, try_parry, update};
#[allow(unused_imports)]
pub use self::view::{
    MausoleumGhostView, MausoleumView, mausoleum_confirm, mausoleum_set_already_cleared, mausoleum_view,
};

use crate::types::*;

pub fn update_intro(_state: &mut GameState, _dt: f32) {}

pub fn circle_hits(_state: &mut GameState, _cx: f32, _cy: f32, _r: f32) -> bool {
    false
}

pub fn vulnerable(_state: &GameState) -> bool {
    false
}

pub fn apply_damage(_state: &mut GameState, _dmg: f32) {}

pub fn hits_player(_state: &mut GameState, _px: f32, _py: f32, _hw: f32, _hh: f32) -> bool {
    false
}

pub fn death_progress(state: &GameState) -> f32 {
    (game_ref(state).wave as f32 / 3.0).clamp(0.0, 1.0)
}

#[cfg(test)]
mod tests {
    use super::*;
    use core::mem::MaybeUninit;

    fn fresh_mausoleum() -> Box<GameState> {
        let mut s = Box::new(MaybeUninit::<GameState>::zeroed());
        crate::game_init_mausoleum(s.as_mut_ptr(), 7);
        let mut s = unsafe { s.assume_init() };
        s.intro_state = INTRO_STATE_FIGHT;
        s.intro_timer = 0.0;
        s
    }

    #[test]
    fn waves_spawn_and_parry_clears_without_meter_and_urn_hit_loses() {
        let dt = 1.0 / 60.0;
        let idle = InputState {
            move_x: 0,
            jump_pressed: false,
            jump_held: false,
            dash_pressed: false,
            move_y: 0,
            lock_held: false,
            shoot_held: false,
            ex_pressed: false,
            dash_held: false,
        };
        // Test loss when ghost reaches urn
        let mut s_lose = fresh_mausoleum();
        for _ in 0..800 {
            crate::game_update(&mut *s_lose, &idle, dt);
            if s_lose.hp == 0 {
                break;
            }
        }
        assert_eq!(s_lose.hp, 0, "ghost reaching urn must fail mausoleum");
        assert!(game_ref(&s_lose).urn_hit);

        // Test parry clears all 3 waves and grants 0 super meter
        let mut s_win = fresh_mausoleum();
        for _ in 0..5400 {
            crate::game_update(&mut *s_win, &idle, dt);
            let target =
                game_ref(&s_win).ghosts.iter().find(|gh| gh.active && gh.x.abs() <= 620.0).map(|gh| (gh.x, gh.y));
            let mut parried_any = false;
            if let Some((gx, gy)) = target {
                s_win.x = gx;
                s_win.y = gy - 40.0;
                s_win.grounded = false;
                s_win.parry_ready = true;
                let mut jp = idle;
                jp.jump_pressed = true;
                crate::game_update(&mut *s_win, &jp, dt);
                parried_any = true;
            }
            if parried_any {
                assert_eq!(s_win.super_meter, 0.0, "mausoleum parry must not grant meter");
            }
            if game_ref(&s_win).won {
                break;
            }
        }
        assert!(game_ref(&s_win).won, "clearing 3 waves must win mausoleum");
        assert_eq!(game_ref(&s_win).chalice_state, CHALICE_STATE_SPARKLE);

        // Avanza Sparkle (2.5s) -> Pop (2.0s) -> Arc (1.5s) -> Dialogue
        for _ in 0..370 {
            crate::game_update(&mut *s_win, &idle, dt);
        }
        assert_eq!(game_ref(&s_win).chalice_state, CHALICE_STATE_DIALOGUE);
        assert!((game_ref(&s_win).chalice_x - (URN_POS.0 + 400.0)).abs() < 1e-2);
        // 6 paginas con magic burst de 1.2s entre la 5a y 6a
        for _ in 0..5 {
            mausoleum_confirm(&mut *s_win);
        }
        assert_eq!(game_ref(&s_win).chalice_state, CHALICE_STATE_MAGIC_BURST);
        for _ in 0..80 {
            crate::game_update(&mut *s_win, &idle, dt);
        }
        assert_eq!(game_ref(&s_win).chalice_state, CHALICE_STATE_DIALOGUE);
        mausoleum_confirm(&mut *s_win);
        assert!(s_win.level_won, "confirming final chalice page must finish mausoleum");

        // Reintento ya desbloqueado: win_no_chalice en 0.5s
        let mut s_rep = fresh_mausoleum();
        mausoleum_set_already_cleared(&mut *s_rep, 1);
        game(&mut *s_rep).wave = 2;
        game(&mut *s_rep).spawn_counter = GHOST_COUNT;
        for _ in 0..45 {
            crate::game_update(&mut *s_rep, &idle, dt);
            if s_rep.level_won {
                break;
            }
        }
        assert!(s_rep.level_won, "already cleared mausoleum must win in 0.5s");
    }
}
