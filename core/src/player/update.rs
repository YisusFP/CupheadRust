//! LevelPlayerMotor/LevelPlayerAnimationController: un cuadro del jugador en tierra.
use super::*;

pub fn update_player(state: &mut GameState, input: &InputState, dt: f32) {
    // Niveles de avion (Hilda Berg / Tutorial): el motor es PlanePlayerMotor, no el de suelo.
    if state.level_id == LEVEL_BLIMP {
        crate::levels::blimp::step_plane(state, input, dt);
        return;
    }
    if state.level_id == LEVEL_DJIMMI {
        crate::levels::djimmi::step_plane(state, input, dt);
        return;
    }
    if state.level_id == LEVEL_WALLY {
        crate::levels::wally::step_plane(state, input, dt);
        return;
    }
    if state.level_id == LEVEL_ROBOT {
        crate::levels::robot::step_plane(state, input, dt);
        return;
    }
    if state.level_id == LEVEL_MERMAID {
        crate::levels::mermaid::step_plane(state, input, dt);
        return;
    }
    if ISLAS_2_3 && state.level_id == LEVEL_DICE_HORSE {
        crate::levels::dice_palace::horse::step_plane(state, input, dt);
        return;
    }
    if ISLAS_2_3 && state.level_id == LEVEL_DICE_MEMORY {
        crate::levels::dice_palace::memory::step_plane(state, input, dt);
        return;
    }
    if crate::levels::custom::flying(state) {
        crate::levels::custom::step_plane(state, input, dt);
        return;
    }
    if state.level_id == LEVEL_SHMUP_TUTORIAL {
        crate::levels::shmup_tutorial::step_plane(state, input, dt);
        return;
    }
    // LevelPlayerColliderManager.FixedUpdate (-80) corre antes que LevelPlayerMotor (-20).
    // Ducking es una propiedad viva en C# (LookDirection.y < 0 && !Locked && Grounded): si los raycasts del
    // cuadro anterior aterrizaron con abajo sostenido, el collider ya se agacha aunque el motor aun no
    // haya corrido HandleLocked/HandleWalking en suelo (Steam flower 220716 f3351: aterriza con abajo+lock,
    // caja 25x17.5 un cuadro y luego de pie).
    let ducking_live = state.ducking || (state.grounded && !state.locked && state.aim_y < 0);
    state.p_collider = player_collider_state(state.grounded, ducking_live, state.dash_timer > 0.0);
    let (mut min_x, mut max_x) = if state.level_id == LEVEL_CUSTOM && crate::levels::custom::FITS {
        crate::levels::custom::x_bounds(state)
    } else if state.level_id == LEVEL_DEVIL && state.devil.underground {
        (-907.0, 907.0)
    } else if state.level_id == LEVEL_DEVIL {
        (-675.0, 675.0)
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
        state.parry_fx = 0;
        clear_buffer(state);
        let anim = crate::levels::devil::step_player_transition(state, dt);
        set_anim(state, anim, dt);
        return;
    }

    if state.level_id == LEVEL_DEVIL && state.devil.underground {
        if state.parry_timer == crate::combat::PARRY_HIT_CLEAR_ARMED && state.hit_stun_timer <= 0.0 {
            state.y_norm = 0.0;
            state.parry_timer = 0.0;
        }
        crate::levels::devil::step_underground_pit(state);
        if state.hp <= 0 {
            return;
        }
    }

    if state.level_id == LEVEL_DEVIL && !state.devil.underground {
        state.ground_y = crate::levels::devil::phase1_ground_y(state);
        if state.devil.hole_open
            && state.devil.boss_state != crate::levels::devil::DEVIL_STATE_P2_TRANS
            && state.y < DEVIL_GROUND_Y - 0.1
            && state.y > -450.5
            && crate::levels::devil::in_hole_x(state.x)
        {
            min_x = min_x.max(-60.65);
            max_x = max_x.min(75.65);
        }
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
        super_arts::note_look(state, input);
        hit::step_hit_stun(state, input, dt, min_x, max_x, prev_player_y);
        return;
    }
    if state.parry_fx == 2 {
        state.parry_fx = 0;
    }

    let ss = crate::weapons::loadout::ws_ref(state).super_state;
    if ss == 1 || ss == 2 {
        ex::step_super_beam(state, dt);
        return;
    }
    if ss == 3 {
        ex::tick_super_beam_end(state, dt);
    }

    // Tras ganar el mausoleo: sin disparo y, cuando habla el caliz, el jugador camina solo hasta su sitio.
    let filtered;
    let input = if is_mausoleum(state.level_id) {
        filtered = crate::levels::mausoleum::player_input(state, input);
        &filtered
    } else {
        input
    };
    let cutscene_freeze = state.level_id == LEVEL_DICE_GATE && crate::levels::dice_gate::game_ref(state).dlg_open;
    if cutscene_freeze {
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
        if state.grounded {
            state.y = state.ground_y;
            state.y_norm = 0.0;
        } else {
            state.y_norm = (state.y_norm + GRAVITY_RATE * dt).min(1.0);
            state.y -= state.y_norm.clamp(-1.0, 1.0) * MAX_SPEED_Y * dt;
            if state.y <= state.ground_y {
                land_player(state, true);
            }
        }
        state.is_shooting = false;
        anim::finish_anim(state, &idle, dt);
        return;
    }

    if state.level_id == LEVEL_DEVIL && state.devil.underground {
        crate::levels::devil::sync_grounded_platform(state);
    }

    if state.grounded {
        state.ex_air_able = true;
    }

    ex::tick_ex_timers(state, dt);
    if state.ex_timer > 0.0 {
        ex::step_ex_active(state, input, dt, min_x, max_x);
        return;
    }

    if !super_arts::claim_press(state, input) && ex::try_start_ex(state, input, dt, min_x, max_x) {
        return;
    }
    super_arts::note_look(state, input);

    let was_dashing = state.dash_timer > 0.0;
    dash::start_dash(state, input, dt);

    if state.dash_timer > 0.0 {
        if !was_dashing {
            // fireWeapon_cr corre tras el FixedUpdate con motor.Dashing del inicio del cuadro: el dash que empieza
            // aqui no impide el disparo de este cuadro (Steam veggies 180243 f4323).
            weapons::try_shoot(state, input, dt);
        } else {
            // El Update del WeaponManager sigue leyendo el boton durante el dash (fireWeapon_cr solo hace continue):
            // Steam 180243 f7391 dispara en el primer cuadro sin dash.
            weapons::loadout::latch_only(state, input);
        }
        dash::step_dash(state, input, dt, min_x, max_x);
        return;
    }

    // LevelPlayerMotor.HandleInput: HandleJumping (LeaveGround) corre antes que HandleLocked y HandleWalking,
    // asi que en el cuadro del salto Locked/Ducking ya leen Grounded == false y si camina (Steam frogs 232809 f617).
    let jumps_now = state.grounded && (input.jump_pressed || has_buffered(state, 1));
    state.locked = input.lock_held && state.grounded && !jumps_now;
    let prev_ducking = state.ducking;
    state.ducking = input.move_y < 0 && !state.locked && state.grounded && !jumps_now;
    if !prev_ducking && state.ducking {
        state.duck_trans_timer = 4.0 / 24.0; // anim_player_duck_transition_in.anim
    } else if !state.ducking {
        state.duck_trans_timer = 0.0;
    }

    if !state.ducking && !state.locked {
        state.x += (input.move_x as f32) * MOVE_SPEED * dt;
        // En Ranitas el recorte a la pared corre en platforms_after_player (como ClampToBounds en Unity),
        // para no perder el arrastre de la tapa antes de sumar +vx ni antes de revisar si sigue encima.
        if state.level_id != LEVEL_FROGS {
            state.x = state.x.clamp(min_x, max_x);
        }
    }

    // salto + parry + input buffer
    let jump_trigger = input.jump_pressed || has_buffered(state, 1);
    let drop_plat = state.grounded && input.move_y < 0 && state.level_id == LEVEL_FLOWER && state.ground_y > -199.5;
    let drop_custom = state.grounded
        && input.move_y < 0
        && state.level_id == LEVEL_CUSTOM
        && crate::levels::custom::FITS
        && crate::levels::custom::can_drop_through(state);
    let drop_clown = state.grounded
        && input.move_y < 0
        && state.level_id == LEVEL_CLOWN
        && crate::levels::clown::can_drop_through(state);
    let drop_baroness = state.grounded
        && input.move_y < 0
        && state.level_id == LEVEL_BARONESS
        && crate::levels::baroness::can_drop_through(state);
    let drop_grim = state.grounded
        && input.move_y < 0
        && state.level_id == LEVEL_GRIM
        && crate::levels::grim::can_drop_through(state);
    let drop_bee = state.grounded
        && input.move_y < 0
        && state.level_id == LEVEL_BEE
        && crate::levels::bee::can_drop_through(state);
    let drop_mouse = state.grounded
        && input.move_y < 0
        && state.level_id == LEVEL_MOUSE
        && crate::levels::mouse::can_drop_through(state);
    let drop_sally = state.grounded
        && input.move_y < 0
        && state.level_id == LEVEL_SALLY
        && crate::levels::sally::can_drop_through(state);
    let drop_palace = state.grounded && input.move_y < 0 && crate::levels::dice_palace::can_drop_through(state);
    // jumpManager sigue en Ready tras caer de una plataforma sin saltar mientras timeInAir <= 0.0834
    // (jump_timer < 0 lo marca; Steam frogs 232809: deja la tapa del tigre en 4289 y salta en 4290).
    let coyote = !state.grounded && !state.jump_holding && state.jump_timer < 0.0;
    let drop_mausoleum = state.grounded
        && input.move_y < 0
        && is_mausoleum(state.level_id)
        && crate::levels::mausoleum::can_drop_through(state);
    if drop_mausoleum && jump_trigger {
        clear_buffer(state);
        state.jump_holding = false;
        state.jump_timer = 0.0;
        state.parry_ready = true;
        crate::levels::mausoleum::drop_through(state);
    } else if drop_plat && jump_trigger {
        // LevelPlayerMotor.HandleJumping: bajar de plataforma canFallThrough sin sonido ni salto
        clear_buffer(state);
        state.grounded = false;
        state.jump_holding = false;
        state.jump_timer = 0.0;
        state.y_norm = 0.0;
        state.parry_ready = true;
        state.ground_y = crate::levels::flower::GROUND_Y;
        crate::levels::flower::ignore_current_platform(state);
    } else if drop_custom && jump_trigger {
        clear_buffer(state);
        state.jump_holding = false;
        state.jump_timer = 0.0;
        state.parry_ready = true;
        crate::levels::custom::drop_through(state);
    } else if drop_clown && jump_trigger {
        clear_buffer(state);
        state.jump_holding = false;
        state.jump_timer = 0.0;
        state.parry_ready = true;
        crate::levels::clown::drop_through(state);
    } else if drop_baroness && jump_trigger {
        clear_buffer(state);
        state.jump_holding = false;
        state.jump_timer = 0.0;
        state.parry_ready = true;
        crate::levels::baroness::drop_through(state);
    } else if drop_grim && jump_trigger {
        clear_buffer(state);
        state.jump_holding = false;
        state.jump_timer = 0.0;
        state.parry_ready = true;
        crate::levels::grim::drop_through(state);
    } else if drop_bee && jump_trigger {
        clear_buffer(state);
        state.jump_holding = false;
        state.jump_timer = 0.0;
        state.parry_ready = true;
        crate::levels::bee::drop_through(state);
    } else if drop_mouse && jump_trigger {
        clear_buffer(state);
        state.jump_holding = false;
        state.jump_timer = 0.0;
        state.parry_ready = true;
        crate::levels::mouse::drop_through(state);
    } else if drop_sally && jump_trigger {
        clear_buffer(state);
        state.jump_holding = false;
        state.jump_timer = 0.0;
        state.parry_ready = true;
        crate::levels::sally::drop_through(state);
    } else if drop_palace && jump_trigger {
        clear_buffer(state);
        state.jump_holding = false;
        state.jump_timer = 0.0;
        state.parry_ready = true;
        crate::levels::dice_palace::drop_through(state);
    } else if (state.grounded || coyote) && jump_trigger {
        clear_buffer(state);
        state.sfx_flags |= SFX_JUMP; // sonido de salto
        state.grounded = false;
        state.devil.grounded_plat = -1;
        state.jump_holding = true;
        state.jump_timer = dt; // LevelPlayerMotor.cs: jumpManager.timer = CupheadTime.FixedDelta
        state.y_norm = JUMP_POWER;
        // HandleJumping: hardExitParry = false y LeaveGround() (P. Sugar: ForceParry si no hay dash)
        crate::weapons::loadout::ws(state).hard_exit_parry = false;
        charm_leave_ground(state);
    } else if !state.grounded && !coyote && state.parry_ready && jump_trigger {
        clear_buffer(state);
        state.parry_ready = false;
        state.parry_timer = PARRY_DURATION;
        state.parry_fx = 1;
        // LevelPlayerMotor.HandleParry() no limpia jumpManager.state (si sigue en Hold, HandleJumping sigue aplicando jumpPower:
        // Steam frogs 182857 f4190-f4192).
    }
    // Sin rama para un salto pulsado en el aire con el parry ya gastado: HandleInput solo llama a BufferInputs durante el
    // dash o sin control, asi que esa pulsacion se pierde (Steam mausoleum 221426 f2563: aterriza en 2569 y no salta).
    if coyote && !state.jump_holding {
        state.jump_timer = (state.jump_timer + dt).min(0.0);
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

    // VelocityManager.Total: Ease(linear, maxY, -maxY, y/2+0.5) con Mathf.Lerp, que acota y a [-1, 1] (el knock-up del
    // pit pone -1.95 y aun asi sube 27 px/cuadro: Steam 135433 f4544-4545).
    let vel_y = -state.y_norm.clamp(-1.0, 1.0) * MAX_SPEED_Y;
    let on_platform = (state.level_id == LEVEL_FLOWER && state.ground_y > -199.5)
        || (state.level_id == LEVEL_FROGS && state.ground_y > crate::levels::frogs::FROGS_GROUND_Y + 0.5);
    if state.grounded && !(state.level_id == LEVEL_DEVIL && state.devil.underground) && !on_platform {
        // LevelPlayerMotor.Move(): mientras Grounded == true al inicio de Move(), fija y al suelo.
        state.y = state.ground_y;
    } else if !state.grounded {
        state.y += vel_y * dt;
    }

    if state.level_id == LEVEL_DEVIL && state.devil.underground {
        let was_g = state.grounded;
        crate::levels::devil::sync_grounded_platform(state);
        if was_g && !state.grounded {
            state.jump_timer = -super::COYOTE_TIME;
        }
    } else if state.level_id == LEVEL_DEVIL && !state.devil.underground {
        state.ground_y = crate::levels::devil::phase1_ground_y(state);
        if state.grounded && state.devil.hole_open && crate::levels::devil::in_hole_x(state.x) {
            state.grounded = false;
            state.y_norm = 0.0;
            state.jump_timer = -super::COYOTE_TIME;
            state.devil.plunging_hole = true;
        }
        if state.devil.hole_open && state.y < -481.6 {
            crate::levels::devil::start_underground_transition(state);
        }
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

    state.is_shooting = !state.level_won && input.shoot_held;
    weapons::try_shoot(state, input, dt);

    if state.level_id == LEVEL_DEVIL && state.devil.underground {
        if crate::levels::devil::handle_underground_platforms_and_pit(state, prev_player_y) {
            land_player(state, false);
        }
        if state.hp <= 0 {
            return;
        }
    } else if !state.grounded && (state.y_norm > 0.0 || state.dash_timer > 0.0) {
        if let Some(h) = crate::levels::hooks(state.level_id) {
            (h.platforms_before_player)(state);
        }
        if state.y < state.ground_y + 20.0 {
            // LevelPlayerMotor.HandleRaycasts(): aterriza si |y - ground_y| < 20f; el snap a ground_y ocurre en el siguiente Move().
            let in_hole = state.level_id == LEVEL_DEVIL
                && state.devil.boss_state != crate::levels::devil::DEVIL_STATE_P2_TRANS
                && state.devil.hole_open
                && (state.devil.plunging_hole || crate::levels::devil::in_hole_x(state.x));
            if !in_hole {
                land_player(state, false);
                refresh_ducking(state, input);
            }
        }
    }

    anim::finish_anim(state, input, dt);
}
