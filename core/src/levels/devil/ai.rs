// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

pub fn update_ai(state: &mut GameState, dt: f32) {
    if state.hp <= 0 || state.level_won {
        return;
    }

    step_transition(state, dt);

    if advance_pending_phase(state, dt) {
        return;
    }
    let phase_pending = phase_change_requested(state);

    state.enemy.anim_time += dt;

    if state.devil.boss_state == DEVIL_STATE_P2_TRANS {
        return;
    }

    if state.devil.underground {
        update_underground(state, dt, phase_pending);
        return;
    }

    update_imps(state, dt);
    update_flames(state, dt);

    update_throne_room(state, dt, phase_pending);

    if let Some((hx, hy, hr)) = devil_head_hurtbox(state) {
        state.enemy.x = hx;
        state.enemy.y = hy;
        state.enemy.half_w = hr;
        state.enemy.half_h = hr;
    }
}
