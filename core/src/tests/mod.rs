use super::*;
use core::mem::MaybeUninit;

fn empty_input() -> InputState {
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

fn fresh_state(seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    // Los tests saltan la secuencia de inicio de pelea (tarjetas READY?/WALLOP!)
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

mod devil;
mod devil_rules;
mod ffi;
mod flower;
mod frogs;
mod isle1_fidelity;
mod frogs_diff;
mod frogs_sfx;
mod golden_av;
mod golden_master;
mod golden_movement;
mod golden_shots;
mod golden_shots_ex;
mod golden_shots_ex_homing;
mod player;
mod player_charms;
mod player_combat;
mod player_supers;
mod scenes;
mod scenes_menu;
mod slime;
mod slime_debug;
mod slime_diff;
mod slime_fx;
mod slime_gate;
mod slime_gate_tomb;
mod slime_qmarks;
mod veggies;
mod veggies_boss;
mod veggies_carrot;
mod veggies_carrot_minis;
mod veggies_diff;
mod veggies_onion;
mod shoot_gesture;
mod shot_origins;
