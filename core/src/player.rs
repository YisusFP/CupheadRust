use crate::types::*;
use crate::weapons;

mod anim;
mod dash;
mod ex;
mod hit;

pub fn buffer_inputs(state: &mut GameState, input: &InputState) {
    // LevelPlayerMotor.cs:1545 -> no bufferea Dash mientras IsDashing ni EX durante EX
    if input.jump_pressed {
        state.buffered_input = 1;
        state.buffer_timer = 0.0;
    } else if input.dash_pressed && state.dash_timer <= 0.0 {
        state.buffered_input = 2;
        state.buffer_timer = 0.0;
    } else if input.ex_pressed && state.ex_timer <= 0.0 {
        state.buffered_input = 3;
        state.buffer_timer = 0.0;
    }
}

/// buffered_input: EX ya cobrado por el WeaponManager, empieza en el FixedUpdate siguiente.
const EX_PAID: u8 = 4;
/// ex_timer < 0: el EX acaba de terminar y falta la EnableGravity() de exDelay_cr/exMove_cr.
const EX_GRAVITY_REARM: f32 = -1.0;

// Replay asistido (solo tests): el evento _WeaponFireEx llega en Update con deltaTime real (Animator en
// m_UpdateMode Normal), asi que su cuadro respecto al motor no se puede simular. Si la traza trae
// <traza>_ev.csv, tests/golden_ev.rs marca aqui el cuadro del evento ex_fire grabado.
#[cfg(test)]
std::thread_local! {
    pub(crate) static EX_FIRE_ASSIST: core::cell::Cell<Option<bool>> = const { core::cell::Cell::new(None) };
}

/// _WeaponFireEx a 0.25 s del clip del EX.
fn ex_fire_due(elapsed: f32) -> bool {
    #[cfg(test)]
    if let Some(v) = EX_FIRE_ASSIST.with(|c| c.get()) {
        return v;
    }
    elapsed >= 0.25
}

fn clear_buffer(state: &mut GameState) {
    state.buffered_input = 0;
    state.buffer_timer = INPUT_BUFFER_TIME;
}

fn has_buffered(state: &GameState, kind: u8) -> bool {
    state.buffered_input == kind && state.buffer_timer < INPUT_BUFFER_TIME
}

/// LevelPlayerMotor.Ducking = LookDirection.y < 0 && !Locked && Grounded. HandleLooking() actualiza LookDirection
/// en cada FixedUpdate (tambien durante el dash) y LevelPlayerColliderManager lee Ducking despues del motor, asi
/// que un aterrizaje o el fin de un dash con abajo mantenido ya dejan la caja agachada en la fila siguiente
/// (Steam 155411 f721 -> 722, 155128 f942 -> 943).
fn refresh_ducking(state: &mut GameState, input: &InputState) {
    let duck = input.move_y < 0 && !input.lock_held && state.grounded;
    if duck && !state.ducking {
        state.duck_trans_timer = 4.0 / 24.0; // anim_player_duck_transition_in.anim
    }
    state.ducking = duck;
}

fn land_player(state: &mut GameState, snap_y: bool) {
    let gy = state.ground_y;
    if !state.grounded && state.hp > 0 {
        state.sfx_flags |= SFX_LAND;
        crate::vfx::spawn_vfx(state, VFX_GROUND_DUST, 0, state.x, gy, 0.0, 0.0, 0.0, 0.0, 1);
    }
    if snap_y {
        state.y = gy;
    }
    state.y_norm = 0.0;
    state.grounded = true;
    state.jump_holding = false;
    state.air_dash_used = false;
    state.dash_cooldown = 0.0; // LevelPlayerMotor.cs: timeSinceGroundDash = 1000f al aterrizar
    state.ex_air_able = true;
    state.parry_ready = true;
    state.parry_timer = 0.0;
}

fn set_anim(state: &mut GameState, new_anim: u8, dt: f32) {
    if state.anim_id != new_anim {
        state.anim_id = new_anim;
        state.anim_time = 0.0;
    } else {
        state.anim_time += dt;
    }
}

fn ex_anim_id(state: &GameState) -> u8 {
    let dir_off: u8 = if state.ex_aim_y > 0 && state.ex_aim_x == 0 {
        1
    } else if state.ex_aim_y > 0 {
        2
    } else if state.ex_aim_y < 0 && state.ex_aim_x == 0 {
        3
    } else if state.ex_aim_y < 0 {
        4
    } else {
        0
    };
    let base_ex: u8 = if state.grounded { 18 } else { 23 };
    base_ex + dir_off
}

pub fn update_player(state: &mut GameState, input: &InputState, dt: f32) {
    // Niveles de avion (Hilda Berg): el motor es PlanePlayerMotor, no el de suelo.
    if state.level_id == LEVEL_BLIMP {
        crate::levels::blimp::step_plane(state, input, dt);
        return;
    }
    // LevelPlayerColliderManager.FixedUpdate (-80) corre antes que LevelPlayerMotor (-20).
    state.p_collider = player_collider_state(state.grounded, state.ducking, state.dash_timer > 0.0);
    let (min_x, max_x) = if state.level_id == LEVEL_DEVIL && state.devil.underground {
        (-860.0, 860.0)
    } else if let Some(h) = crate::levels::hooks(state.level_id) {
        h.x_bounds
    } else if state.level_id == LEVEL_SLIME {
        (-SLIME_PLAYER_BOUND_X, SLIME_PLAYER_BOUND_X)
    } else {
        (PLAYER_MIN_X, PLAYER_MAX_X)
    };

    if state.hp <= 0 {
        hit::step_dead(state, dt);
        return;
    }

    if state.level_id == LEVEL_DEVIL && crate::levels::devil::player_in_transition(state) {
        state.is_shooting = false;
        state.ducking = false;
        state.locked = false;
        state.dash_timer = 0.0;
        state.ex_timer = 0.0;
        state.parry_timer = 0.0;
        clear_buffer(state);
        let anim = crate::levels::devil::step_player_transition(state, dt);
        set_anim(state, anim, dt);
        return;
    }

    state.buffer_timer += dt;
    if state.turn_timer > 0.0 {
        state.turn_timer = (state.turn_timer - dt).max(0.0);
    }
    if state.duck_trans_timer > 0.0 {
        state.duck_trans_timer = (state.duck_trans_timer - dt).max(0.0);
    }

    if let Some(h) = crate::levels::hooks(state.level_id) {
        // plataformas moviles del nivel (tragamonedas de las ranas, plataformas de la flor): arrastre y suelo
        (h.platforms_before_player)(state);
    }
    let prev_player_y = state.y;

    if state.hit_stun_timer > 0.0 {
        hit::step_hit_stun(state, input, dt, min_x, max_x, prev_player_y);
        return;
    }

    if state.level_id == LEVEL_DEVIL && state.devil.underground {
        crate::levels::devil::sync_grounded_platform(state);
    } else if state.level_id == LEVEL_DEVIL && state.devil.hole_open && state.grounded && state.x.abs() < 90.0 {
        state.grounded = false;
        state.y_norm = 0.0;
        state.devil.plunging_hole = true;
    }

    if state.grounded {
        state.ex_air_able = true;
    }

    ex::tick_ex_timers(state, dt);
    if state.ex_timer > 0.0 {
        ex::step_ex_active(state, input, dt, min_x, max_x);
        return;
    }

    if ex::try_start_ex(state, input, dt) {
        return;
    }

    dash::start_dash(state, input, dt);

    if state.dash_timer > 0.0 {
        dash::step_dash(state, input, dt, min_x, max_x);
        return;
    }

    state.locked = input.lock_held && state.grounded;
    let prev_ducking = state.ducking;
    state.ducking = input.move_y < 0 && !state.locked && state.grounded;
    if !prev_ducking && state.ducking {
        state.duck_trans_timer = 4.0 / 24.0; // anim_player_duck_transition_in.anim
    } else if !state.ducking {
        state.duck_trans_timer = 0.0;
    }

    if !state.ducking && !state.locked {
        state.x += (input.move_x as f32) * MOVE_SPEED * dt;
        state.x = state.x.clamp(min_x, max_x);
    }

    if state.level_id == LEVEL_DEVIL && state.devil.underground {
        crate::levels::devil::sync_grounded_platform(state);
    }

    // salto + parry + input buffer
    let jump_trigger = input.jump_pressed || has_buffered(state, 1);
    if state.grounded && jump_trigger {
        clear_buffer(state);
        state.sfx_flags |= SFX_JUMP; // sonido de salto
        state.grounded = false;
        state.devil.grounded_plat = -1;
        state.jump_holding = true;
        state.jump_timer = dt; // LevelPlayerMotor.cs: jumpManager.timer = CupheadTime.FixedDelta
        state.y_norm = JUMP_POWER;
    } else if !state.grounded && state.parry_ready && jump_trigger {
        clear_buffer(state);
        state.parry_ready = false;
        state.parry_timer = PARRY_DURATION;
        state.jump_holding = false;
    } else if !state.grounded && !state.parry_ready && input.jump_pressed {
        state.buffered_input = 1;
        state.buffer_timer = 0.0;
    }

    if state.jump_holding {
        // LevelPlayerMotor.cs: incluso en el último frame donde timer >= jumpHoldMax aplica jumpPower
        state.y_norm = JUMP_POWER;
        if (state.jump_timer >= JUMP_HOLD_MIN && !input.jump_held) || state.jump_timer >= JUMP_HOLD_MAX {
            state.jump_holding = false;
        } else {
            state.jump_timer += dt;
        }
    }

    // En LevelPlayerMotor.FixedUpdate, HandleFalling corre incluso durante Jump.Hold
    if !state.grounded {
        state.y_norm = (state.y_norm + GRAVITY_RATE * dt).min(1.0);
    }

    let vel_y = -state.y_norm * MAX_SPEED_Y;
    let on_platform = (state.level_id == LEVEL_FLOWER && state.ground_y > -199.5)
        || (state.level_id == LEVEL_FROGS && state.ground_y > crate::levels::frogs::FROGS_GROUND_Y + 0.5);
    if state.grounded && !(state.level_id == LEVEL_DEVIL && state.devil.underground) && !on_platform {
        // LevelPlayerMotor.Move(): mientras Grounded == true al inicio de Move(), fija y al suelo.
        state.y = state.ground_y;
    } else if !state.grounded {
        state.y += vel_y * dt;
    }

    if state.ducking {
        state.aim_x = state.facing;
        state.aim_y = 0;
    } else if input.move_y != 0 {
        state.aim_x = input.move_x;
        state.aim_y = input.move_y;
    } else {
        state.aim_x = state.facing;
        state.aim_y = 0;
    }

    state.is_shooting = !state.level_won && !state.devil.plunging_hole && input.shoot_held;
    if !state.devil.plunging_hole {
        weapons::try_shoot(state, input);
    }

    if state.level_id == LEVEL_DEVIL && state.devil.underground {
        if crate::levels::devil::handle_underground_platforms_and_pit(state, prev_player_y) {
            land_player(state, true);
        }
        if state.hp <= 0 {
            return;
        }
    } else if !state.grounded && state.y_norm > 0.0 && state.y < state.ground_y + 20.0 {
        // LevelPlayerMotor.HandleRaycasts(): aterriza si |y - ground_y| < 20f; el snap a ground_y ocurre en el siguiente Move().
        let in_hole = state.level_id == LEVEL_DEVIL
            && state.devil.hole_open
            && (state.devil.plunging_hole || state.x.abs() < 90.0);
        if in_hole {
            state.devil.plunging_hole = true;
            state.x = state.x.clamp(-80.0, 80.0);
            if state.y < -481.6 {
                // DevilLevelHole.PHASE_1_COMPLETE: el jugador baja de HOLE_FOREGROUND (y = -481.6)
                crate::levels::devil::start_underground_transition(state);
                return;
            }
        } else {
            // HandleRaycasts no corrige y: Steam marca grounded aun por debajo del suelo (155128 f1159 y=-251.07,
            // 122534 f3117 y=-252.19) y el Move() del cuadro siguiente la fija. Las plataformas si la fijan aqui.
            land_player(state, on_platform);
            refresh_ducking(state, input);
        }
    }

    anim::finish_anim(state, input, dt);
}
