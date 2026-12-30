// Extraido de player.rs (sin cambios de logica).
use super::*;

/// Buffer durante el dash, enfriamiento, giro y arranque del dash (DashManager.State.Start).
pub(super) fn start_dash(state: &mut GameState, input: &InputState, dt: f32) {
    if state.dash_timer > 0.0 {
        buffer_inputs(state, input);
    }

    // dash
    if state.dash_cooldown > 0.0 {
        state.dash_cooldown -= dt;
    }

    if input.move_x != 0 {
        state.facing = input.move_x;
    }

    let can_dash = if state.grounded { state.dash_cooldown <= 0.0 } else { !state.air_dash_used };

    if state.dash_timer <= 0.0 && can_dash && (input.dash_pressed || has_buffered(state, 2)) {
        clear_buffer(state);
        state.sfx_flags |= SFX_DASH;
        state.dash_timer = DASH_TIME + dt; // 1 frame State.Start antes de acelerar
        state.dash_dir = state.facing;
        crate::weapons::loadout::ws(state).dash_started_grounded = state.grounded;
        state.jump_holding = false;
        if !state.grounded {
            // DashManager.State.Start: sin gravedad ni empuje, pero Move() aun aplica la velocidad y previa;
            // velocityManager.y = 0 llega con Dashing (Steam 122534: y 124.98 -> 118.70 en 1624, luego fija).
            state.y += -state.y_norm.clamp(-1.0, 1.0) * MAX_SPEED_Y * dt;
        }
        state.y_norm = 0.0;
        state.ducking = false;
        state.locked = false;
        state.is_shooting = false;
        state.parry_timer = 0.0; // OnDashCancel en LevelPlayerParryEffect.cs
        state.parry_fx = 0;
        if crate::weapons::loadout::charm(state) == CHARM_SMOKE_DASH {
            crate::vfx::spawn_vfx(state, VFX_SMOKE_DASH, 0, state.x, state.y + 46.0, 0.0, 0.0, 0.0, 0.0, state.dash_dir);
        } else {
            // LevelPlayerAnimationController.OnDashStart: el polvo nace en el centro del jugador, no en los pies.
            crate::vfx::spawn_vfx(state, VFX_DASH_DUST, 0, state.x, state.y + 60.0, 0.0, 0.0, 0.0, 0.0, state.dash_dir);
        }
        if !state.grounded {
            state.air_dash_used = true;
        }
    }
}

/// Dash en curso: avance a DASH_SPEED, DashComplete() y enfriamiento en suelo.
pub(super) fn step_dash(state: &mut GameState, input: &InputState, dt: f32, min_x: f32, max_x: f32) {
    state.is_shooting = false;
    // LevelPlayerMotor.HandleLooking() corre tambien durante el dash (LookDirection.y se actualiza para que
    // al acabar el dash no siga agachado en el collider si se solto Abajo; Steam forest 170704 f2201).
    if input.move_y != 0 {
        state.aim_x = input.move_x;
        state.aim_y = input.move_y;
    } else {
        state.aim_x = state.facing;
        state.aim_y = 0;
    }
    let next_timer = state.dash_timer - dt;
    // LevelPlayerMotor.cs:1745-1753: al llegar a dashTime, DashComplete() anula velocidad antes de Move().
    if state.dash_timer <= DASH_TIME && next_timer > 1e-5 {
        state.x += (state.dash_dir as f32) * DASH_SPEED * dt;
        state.x = state.x.clamp(min_x, max_x);
    }
    // LevelPlayerMotor.Move(): con Grounded al inicio de Move() fija y = directionManager.down.pos.y tambien
    // durante el dash (Steam 134605 f636: dash en tierra sobre una plataforma que se mueve).
    let on_platform = (state.level_id == LEVEL_FLOWER && state.ground_y > -199.5)
        || (state.level_id == LEVEL_FROGS && state.ground_y > crate::levels::frogs::FROGS_GROUND_Y + 0.5);
    if state.grounded && !(state.level_id == LEVEL_DEVIL && state.devil.underground) && !on_platform {
        state.y = state.ground_y;
    }
    state.dash_timer = if next_timer <= 1e-5 { 0.0 } else { next_timer };
    if state.dash_timer <= 0.0 {
        refresh_ducking(state, input);
        if crate::weapons::loadout::charm(state) == CHARM_SMOKE_DASH {
            crate::vfx::spawn_vfx(state, VFX_SMOKE_DASH, 1, state.x, state.y + 46.0, 0.0, 0.0, 0.0, 0.0, state.facing);
        }
        // DashComplete: P. Sugar hace ForceParry
        if crate::weapons::loadout::charm(state) == CHARM_PARRY_PLUS {
            super::force_parry(state);
        }
    }
    // DashManager.State.End solo vuelve a Ready si Grounded (LevelPlayerMotor.cs:1760-1778): un dash que
    // termina en el aire (aunque empezara en tierra) bloquea otro dash hasta aterrizar (Steam 134605 f1348).
    // Si empezo en el aire, aunque aterrice durante el dash, timeSinceGroundDash no se reinicia (Steam 171129 f532).
    if !state.grounded {
        crate::weapons::loadout::ws(state).dash_started_grounded = false;
    }
    if state.dash_timer <= 0.0 && !state.grounded {
        state.air_dash_used = true;
    }
    if state.level_id == LEVEL_DEVIL && !state.devil.underground {
        state.ground_y = crate::levels::devil::phase1_ground_y(state);
        if state.grounded && state.devil.hole_open && crate::levels::devil::in_hole_x(state.x) {
            state.grounded = false;
            state.y_norm = 0.0;
            state.devil.plunging_hole = true;
        }
        if state.devil.hole_open && state.y < -481.6 {
            crate::levels::devil::start_underground_transition(state);
        }
    }
    if state.level_id == LEVEL_DEVIL && state.devil.underground && state.grounded {
        crate::levels::devil::sync_grounded_platform(state);
    }
    if !state.grounded && state.jump_timer < 0.0 {
        // LevelPlayerMotor: jumpManager.timeInAir sigue corriendo durante el dash en el aire
        // (Steam flower 183659 f928-f939: 6 cuadros de dash + 5 cayendo agotan el coyote).
        state.jump_timer = (state.jump_timer + dt).min(0.0);
    }
    if state.dash_timer <= 0.0 && state.grounded {
        if crate::weapons::loadout::ws_ref(state).dash_started_grounded {
            state.dash_cooldown = DASH_COOLDOWN + dt; // 1 frame End + 0.10s cooldown en suelo
        }
        crate::weapons::loadout::ws(state).dash_started_grounded = false;
    } else {
        let prev_y = state.y;
        if state.dash_timer <= 0.0 && !state.grounded {
            // DashComplete() dentro de HandleDash: HandleFalling ya suma gravedad desde velocity.y = 0 en
            // este mismo FixedUpdate (Steam 122534: x fija y y baja 1.66 en 1642).
            state.y_norm = (GRAVITY_RATE * dt).min(1.0);
            state.y += -state.y_norm.clamp(-1.0, 1.0) * MAX_SPEED_Y * dt;
        }
        if !state.grounded {
            if state.level_id == LEVEL_DEVIL && state.devil.underground {
                if crate::levels::devil::handle_underground_platforms_and_pit(state, prev_y) {
                    land_player(state, false);
                    refresh_ducking(state, input);
                }
            } else {
                if let Some(h) = crate::levels::hooks(state.level_id) {
                    (h.platforms_before_player)(state);
                }
                if state.y < state.ground_y + 20.0 {
                    land_player(state, false);
                    refresh_ducking(state, input);
                }
            }
        }
    }
    anim::finish_anim(state, input, dt);
}
