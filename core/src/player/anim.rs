// Extraido de player.rs (sin cambios de logica).
use super::*;

/// Eleccion del clip del jugador al final del cuadro y polvo de carrera (OnRunDust).
pub(super) fn finish_anim(state: &mut GameState, input: &InputState, dt: f32) {
    let new_anim: u8 = if state.parry_timer > 0.0 {
        8
    } else if !state.grounded {
        2
    } else if state.ducking {
        if state.is_shooting {
            13
        } else if state.duck_trans_timer > 0.0 {
            31
        } else {
            3
        }
    } else if !state.locked && input.move_x != 0 {
        if state.turn_timer > 0.0 {
            if state.is_shooting { 33 } else { 32 }
        } else if state.is_shooting {
            if state.aim_y > 0 { 12 } else { 11 }
        } else {
            1
        }
    } else if state.is_shooting {
        match (state.aim_y.signum(), state.aim_x == 0) {
            (1, true) => 6,
            (1, false) => 7,
            (-1, true) => 14,
            (-1, false) => 15,
            _ => 5,
        }
    } else {
        0
    };

    let prev_anim = state.anim_id;
    let prev_t = state.anim_time;
    set_anim(state, new_anim, dt);

    // anim_player_run.anim: OnRunDust en t=0.25s y t=0.50s del ciclo de 16 frames @24fps (0.6667s)
    if state.grounded && (new_anim == 1 || new_anim == 11 || new_anim == 12) && prev_anim == new_anim {
        const CYCLE: f32 = 16.0 / 24.0;
        let a = prev_t % CYCLE;
        let b = a + dt;
        if (a < 0.25 && b >= 0.25) || (a < 0.50 && b >= 0.50) {
            let rx = state.x - (state.facing as f32) * 14.0;
            crate::vfx::spawn_vfx(state, VFX_RUN_DUST, 0, rx, state.ground_y + 8.0, 0.0, 0.0, 0.0, 0.0, 1);
        }
    }
}
