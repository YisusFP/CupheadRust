//! Mausoleos (MausoleumLevel.cs): hay que parar con parry a los fantasmas antes de que lleguen a la urna.
//! El de la isla 1 (`LEVEL_MAUSOLEUM`) da el Super Art I; el de la 2 (`LEVEL_MAUSOLEUM_2`), el II, y el de la 3
//! (`LEVEL_MAUSOLEUM_3`), el III.
pub mod consts;
pub mod props;
pub mod sim;
pub mod view;

pub use self::consts::*;
#[allow(unused_imports)]
pub use self::sim::{
    camera_target, can_drop_through, confirm_dialogue, drop_through, game, game_ref, init, platforms_before_player,
    player_input, try_parry, update,
};
#[allow(unused_imports)]
pub use self::view::{
    MausoleumGhostView, MausoleumView, mausoleum_confirm, mausoleum_set_already_cleared, mausoleum_set_talk,
    mausoleum_view,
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
    sim::timeline(game_ref(state))
}

#[cfg(test)]
mod tests {
    use super::*;
    use core::mem::MaybeUninit;

    fn fresh_mausoleum(isle: u8, seed: u32) -> Box<GameState> {
        let mut s = Box::new(MaybeUninit::<GameState>::zeroed());
        match isle {
            2 => crate::game_init_mausoleum_2(s.as_mut_ptr(), seed),
            3 => crate::game_init_mausoleum_3(s.as_mut_ptr(), seed),
            _ => crate::game_init_mausoleum(s.as_mut_ptr(), seed),
        }
        let mut s = unsafe { s.assume_init() };
        s.intro_state = INTRO_STATE_FIGHT;
        s.intro_timer = 0.0;
        s
    }

    #[test]
    fn waves_spawn_and_parry_clears_without_meter_and_urn_hit_loses() {
        waves(1);
        waves(2);
        waves(3);
    }

    fn waves(isle: u8) {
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
        let mut s_lose = fresh_mausoleum(isle, 7);
        for _ in 0..900 {
            crate::game_update(&mut *s_lose, &idle, dt);
            if s_lose.hp == 0 {
                break;
            }
        }
        assert_eq!(s_lose.hp, 0, "ghost reaching urn must fail mausoleum");
        assert!(game_ref(&s_lose).urn_hit);

        // Test parry clears all 3 waves and grants 0 super meter
        let mut s_win = fresh_mausoleum(isle, 7);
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
        assert!((game_ref(&s_win).chalice_x - (game_ref(&s_win).props().chalice.0 + 400.0)).abs() < 1e-2);
        // Camina hasta el caliz y salen 6 paginas; la 5a llega con la magia y el boton no responde en 2 s.
        for _ in 0..240 {
            crate::game_update(&mut *s_win, &idle, dt);
        }
        for page in 0..5u8 {
            assert_eq!(game_ref(&s_win).chalice_page, page);
            mausoleum_confirm(&mut *s_win);
            mausoleum_confirm(&mut *s_win); // La segunda pulsacion seguida no cuenta.
            for _ in 0..20 {
                crate::game_update(&mut *s_win, &idle, dt);
            }
        }
        assert_eq!(game_ref(&s_win).chalice_state, CHALICE_STATE_MAGIC_BURST);
        assert_eq!(game_ref(&s_win).chalice_page, CHALICE_TALKS[0].1);
    }

    /// Segundo mausoleo: cuatro paginas y la magia sale con la ultima.
    #[test]
    fn the_second_talk_gives_the_power_on_its_last_page() {
        let dt = 1.0 / 60.0;
        let idle: InputState = unsafe { core::mem::zeroed() };
        let mut s = fresh_mausoleum(2, 7);
        mausoleum_set_talk(&mut *s, 1);
        let g = game(&mut s);
        (g.wave, g.spawn_counter, g.next_t) = (2, g.props().ghost_count, 0.0);
        let run = |s: &mut GameState, n: u32| (0..n).for_each(|_| crate::game_update(s, &idle, dt));
        run(&mut s, 700);
        assert!(game_ref(&s).talking);
        for page in 1..4u8 {
            assert_eq!(game_ref(&s).chalice_state, CHALICE_STATE_DIALOGUE);
            mausoleum_confirm(&mut *s);
            assert_eq!(game_ref(&s).chalice_page, page);
            run(&mut s, 20);
        }
        assert_eq!(game_ref(&s).chalice_state, CHALICE_STATE_MAGIC_BURST);
        run(&mut s, 110);
        mausoleum_confirm(&mut *s);
        run(&mut s, 40);
        assert!(s.level_won && !game_ref(&s).talking);
    }

    #[test]
    fn already_cleared_wins_in_half_a_second() {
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
        // Reintento ya desbloqueado: win_no_chalice en 0.5s
        let mut s_rep = fresh_mausoleum(2, 7);
        mausoleum_set_already_cleared(&mut *s_rep, 1);
        game(&mut *s_rep).wave = 2;
        game(&mut *s_rep).spawn_counter = game_ref(&s_rep).props().ghost_count;
        game(&mut *s_rep).next_t = 0.0;
        for _ in 0..45 {
            crate::game_update(&mut *s_rep, &idle, dt);
            if s_rep.level_won {
                break;
            }
        }
        assert!(s_rep.level_won, "already cleared mausoleum must win in 0.5s");
    }
}
