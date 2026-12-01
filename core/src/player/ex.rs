// Extraido de player.rs (sin cambios de logica).
use super::*;

/// Temporizador del EX: segunda EnableGravity() y fin del EX (superManager vuelve a Ready).
pub(super) fn tick_ex_timers(state: &mut GameState, dt: f32) {
    if state.ex_timer < 0.0 {
        // exDelay_cr / exMove_cr despiertan en el Update que sigue a _WeaponEndEx, ven Ready y llaman otra vez
        // a EnableGravity(): velocity.y vuelve a 0 (Steam 155411: tras el EX aereo cae -1.664 en 788 y 789).
        if !state.grounded {
            state.y_norm = 0.0;
        }
        state.ex_timer = 0.0;
    }
    if state.ex_timer > 0.0 {
        state.ex_timer -= dt;
        if state.ex_timer <= 0.0 {
            // superManager vuelve a Ready: EnableInput() y este mismo FixedUpdate ya procesa la entrada
            // (Steam 122534: EX en 1032-1064, camina en 1065). ResetSuperAndEx -> EnableGravity: velocity.y = 0.
            // El valor negativo marca la segunda EnableGravity() de la corrutina en el cuadro siguiente.
            state.y_norm = 0.0;
            state.ex_timer = EX_GRAVITY_REARM;
            if state.grounded {
                state.ex_air_able = true;
            }
        }
    }
}

/// EX en curso: entrada deshabilitada, disparo en su evento y retroceso de exMove_cr.
pub(super) fn step_ex_active(state: &mut GameState, input: &InputState, dt: f32, min_x: f32, max_x: f32) {
    buffer_inputs(state, input);
    state.is_shooting = false;
    // DisableInput(): LookDirection no cambia durante el EX, asi que Ducking (y su caja) sigue como al
    // empezar (Steam 002757: caja 25x17.5 de 516 a 551 tras el EX agachado de 515).
    state.locked = false;
    state.jump_holding = false;
    state.y_norm = 0.0;
    let elapsed = (EX_DURATION - state.ex_timer).max(0.0);
    if !state.ex_fired && ex_fire_due(elapsed) {
        state.ex_fired = true;
        weapons::fire_peashot_ex(state);
        crate::vfx::trigger_shake(state, 5.0, 0.50);
    }
    // exMove_cr empuja con velocityManager.move, pero agachado el motor no se desplaza (002757: x fija).
    if state.ex_fired && !state.ducking && !(state.ex_aim_x == 0 && state.ex_aim_y != 0) {
        state.x -= (state.facing as f32) * EX_KNOCKBACK * dt;
        state.x = state.x.clamp(min_x, max_x);
    }
    let dir_anim = ex_anim_id(state);
    set_anim(state, dir_anim, dt);
}

/// Cobro y arranque del EX (LevelPlayerWeaponManager). Devuelve true si el EX empezo este cuadro.
pub(super) fn try_start_ex(state: &mut GameState, input: &InputState, dt: f32) -> bool {
    // LevelPlayerWeaponManager procesa el EX despues de LevelPlayerMotor.FixedUpdate: la pulsacion del
    // cuadro N empieza el EX en N+1 (Steam 122534: ex=1 en 1031, aun camina y la barra baja en 1032).
    let ex_ready = !state.level_won
        && state.dash_timer <= 0.0
        && state.super_meter >= EX_COST
        && (state.grounded || state.ex_air_able);
    let ex_paid = has_buffered(state, EX_PAID);
    if input.ex_pressed && ex_ready && !ex_paid {
        // El WeaponManager cobra el EX en el Update de este cuadro; el motor lo ve en el siguiente.
        state.super_meter = (state.super_meter - EX_COST).max(0.0);
        state.buffered_input = EX_PAID;
        state.buffer_timer = 0.0;
    } else if ex_paid || (ex_ready && has_buffered(state, 3)) {
        if !ex_paid {
            state.super_meter = (state.super_meter - EX_COST).max(0.0);
        }
        clear_buffer(state);
        state.ex_timer = EX_DURATION; // _WeaponEndEx @0.5417s; el cuadro de la pulsacion ya quedo antes
        state.ex_fired = false;
        state.ex_air_able = false;
        state.is_shooting = false;
        let is_locked = input.lock_held && state.grounded;
        let is_ducking = input.move_y < 0 && !is_locked && state.grounded;
        state.ducking = is_ducking; // Ducking del motor al entrar (LookDirection queda fija)
        state.locked = false;
        state.jump_holding = false;
        state.parry_timer = 0.0;
        state.y_norm = 0.0;
        if !is_ducking && input.move_y != 0 {
            state.ex_aim_x = input.move_x;
            state.ex_aim_y = input.move_y;
        } else {
            state.ex_aim_x = state.facing;
            state.ex_aim_y = 0;
        }
        state.sfx_flags |= SFX_EX_FIRE;
        crate::vfx::spawn_vfx(state, VFX_EX_CHARGE, 0, state.x, state.y + 70.0, 0.0, 0.0, 0.0, 0.0, state.facing);
        let dir_anim = ex_anim_id(state);
        set_anim(state, dir_anim, dt);
        return true;
    }
    false
}
