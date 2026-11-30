use crate::types::*;
use crate::weapons;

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

fn clear_buffer(state: &mut GameState) {
    state.buffered_input = 0;
    state.buffer_timer = INPUT_BUFFER_TIME;
}

fn has_buffered(state: &GameState, kind: u8) -> bool {
    state.buffered_input == kind && state.buffer_timer < INPUT_BUFFER_TIME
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
    let (min_x, max_x) = if state.level_id == LEVEL_DEVIL && state.devil.underground {
        (-860.0, 860.0)
    } else if let Some(h) = crate::levels::hooks(state.level_id) {
        h.x_bounds
    } else {
        (PLAYER_MIN_X, PLAYER_MAX_X)
    };

    if state.hp <= 0 {
        state.is_shooting = false;
        state.parry_timer = 0.0;
        state.dash_timer = 0.0;
        state.ex_timer = 0.0;
        state.ex_fired = false;
        state.ducking = false;
        state.locked = false;
        clear_buffer(state);
        if state.anim_id != 41 {
            state.anim_id = 41;
            state.anim_time = 0.0;
        } else {
            state.anim_time += dt;
        }
        state.death_timer += dt;
        if state.death_timer >= 0.25 {
            state.y += 125.0 * dt;
        }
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
        state.is_shooting = false;
        state.ducking = false;
        state.locked = false;
        state.parry_timer = 0.0;
        state.hit_stun_timer -= dt;
        let speed = HIT_KNOCKBACK * (state.hit_stun_timer / HIT_STUN_TIME).max(0.0);
        state.x += (state.hit_dir as f32) * speed * dt;
        state.x = state.x.clamp(min_x, max_x);
        state.y_norm = (state.y_norm + GRAVITY_RATE * dt).min(1.0);
        state.y += (-state.y_norm * MAX_SPEED_Y) * dt;
        set_anim(state, 9, dt);

        if state.level_id == LEVEL_DEVIL && state.devil.underground {
            if crate::levels::devil::handle_underground_platforms_and_pit(state, prev_player_y) {
                land_player(state, true);
            }
            return;
        }

        if state.y <= state.ground_y && state.y_norm >= 0.0 {
            let in_hole = state.level_id == LEVEL_DEVIL
                && state.devil.hole_open
                && (state.devil.plunging_hole || state.x.abs() < 90.0);
            if !in_hole {
                land_player(state, true);
            }
        }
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

    if state.ex_timer > 0.0 {
        buffer_inputs(state, input);
        state.is_shooting = false;
        state.ducking = false;
        state.locked = false;
        state.jump_holding = false;
        state.y_norm = 0.0;
        state.ex_timer -= dt;
        let elapsed = (EX_DURATION + dt - state.ex_timer).max(0.0);
        if !state.ex_fired && elapsed >= 0.25 {
            state.ex_fired = true;
            weapons::fire_peashot_ex(state);
            crate::vfx::trigger_shake(state, 5.0, 0.50);
        }
        if state.ex_fired && !(state.ex_aim_x == 0 && state.ex_aim_y != 0) {
            state.x -= (state.facing as f32) * EX_KNOCKBACK * dt;
            state.x = state.x.clamp(min_x, max_x);
        }
        let dir_anim = ex_anim_id(state);
        set_anim(state, dir_anim, dt);
        if state.ex_timer <= 0.0 {
            state.ex_timer = 0.0;
            if state.grounded {
                state.ex_air_able = true;
            }
        }
        return;
    }

    if !state.level_won
        && state.dash_timer <= 0.0
        && state.super_meter >= EX_COST
        && (state.grounded || state.ex_air_able)
        && (input.ex_pressed || has_buffered(state, 3))
    {
        clear_buffer(state);
        state.super_meter = (state.super_meter - EX_COST).max(0.0);
        state.ex_timer = EX_DURATION + dt; // 0.5417s + 1 frame salida de exMove_cr/exDelay_cr
        state.ex_fired = false;
        state.ex_air_able = false;
        state.is_shooting = false;
        state.ducking = false;
        state.locked = false;
        state.jump_holding = false;
        state.parry_timer = 0.0;
        state.y_norm = 0.0;
        let is_locked = input.lock_held && state.grounded;
        let is_ducking = input.move_y < 0 && !is_locked && state.grounded;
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
        return;
    }

    if state.dash_timer > 0.0 {
        buffer_inputs(state, input);
    }

    // dash
    if state.dash_cooldown > 0.0 {
        state.dash_cooldown -= dt;
    }

    if state.dash_timer <= 0.0 && input.move_x != 0 {
        if state.grounded && !state.locked && !state.ducking && input.move_x != state.facing {
            state.turn_timer = 0.0833; // anim_player_run_turnaround.anim
        }
        state.facing = input.move_x;
    }

    let can_dash = if state.grounded { state.dash_cooldown <= 0.0 } else { !state.air_dash_used };

    if state.dash_timer <= 0.0 && can_dash && (input.dash_pressed || has_buffered(state, 2)) {
        clear_buffer(state);
        state.sfx_flags |= SFX_DASH;
        state.dash_timer = DASH_TIME + dt; // 1 frame State.Start antes de acelerar
        state.dash_dir = state.facing;
        state.jump_holding = false;
        state.y_norm = 0.0;
        state.ducking = false;
        state.locked = false;
        state.is_shooting = false;
        state.parry_timer = 0.0; // OnDashCancel en LevelPlayerParryEffect.cs
        crate::vfx::spawn_vfx(state, VFX_DASH_DUST, 0, state.x, state.y, 0.0, 0.0, 0.0, 0.0, state.dash_dir);
        if !state.grounded {
            state.air_dash_used = true;
        }
    }

    if state.dash_timer > 0.0 {
        state.is_shooting = false;
        let next_timer = state.dash_timer - dt;
        // LevelPlayerMotor.cs:1745-1753: al llegar a dashTime, DashComplete() anula velocidad antes de Move().
        if state.dash_timer <= DASH_TIME && next_timer > 1e-5 {
            state.x += (state.dash_dir as f32) * DASH_SPEED * dt;
            state.x = state.x.clamp(min_x, max_x);
        }
        state.dash_timer = if next_timer <= 1e-5 { 0.0 } else { next_timer };
        if state.dash_timer <= 0.0 && state.grounded {
            state.dash_cooldown = DASH_COOLDOWN + dt; // 1 frame End + 0.10s cooldown en suelo
        }
        if state.level_id == LEVEL_DEVIL && state.devil.underground {
            crate::levels::devil::sync_grounded_platform(state);
        }
        set_anim(state, 4, dt);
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
            land_player(state, state.y < state.ground_y || on_platform);
        }
    }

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
