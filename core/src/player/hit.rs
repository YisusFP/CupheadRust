// Extraido de player.rs (sin cambios de logica).
use super::*;

/// Jugador muerto (hp <= 0): limpia acciones, anima la muerte y sube el fantasma tras 0.25 s.
pub(super) fn step_dead(state: &mut GameState, dt: f32) {
    state.is_shooting = false;
    state.parry_timer = 0.0;
    state.parry_fx = 0;
    state.dash_timer = 0.0;
    state.ex_timer = 0.0;
    state.ex_fired = false;
    state.ex_recoil = 0;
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
}

/// damageStun de LevelPlayerMotor: empuje, gravedad y HandleRaycasts mientras dura el golpe.
pub(super) fn step_hit_stun(
    state: &mut GameState,
    input: &InputState,
    dt: f32,
    min_x: f32,
    max_x: f32,
    prev_player_y: f32,
) {
    state.is_shooting = false;
    state.ducking = false;
    state.locked = false;
    // parryHit_cr: el cuadro del golpe aun usa hitJumpPower; el siguiente arranca con velocityManager vacio.
    if state.parry_timer == crate::combat::PARRY_HIT_CLEAR_ARMED {
        state.y_norm = 0.0;
        state.parry_timer = 0.0;
    } else if state.parry_timer == crate::combat::PARRY_HIT_CLEAR_PENDING {
        state.parry_timer = crate::combat::PARRY_HIT_CLEAR_ARMED;
    } else {
        state.parry_timer = 0.0;
    }
    if input.move_x != 0 {
        state.facing = input.move_x;
    }
    if input.move_y != 0 {
        state.aim_x = input.move_x;
        state.aim_y = input.move_y;
    } else {
        state.aim_x = state.facing;
        state.aim_y = 0;
    }
    // El WeaponManager no deja de disparar durante el golpe (Steam veggies 180133: dispara en f109 y f118 con
    // hitStun activo); solo el EX, el dash y el super lo cortan.
    crate::weapons::try_shoot(state, input, dt);
    let speed = HIT_KNOCKBACK * (state.hit_stun_timer / HIT_STUN_TIME);
    let prev_stun = state.hit_stun_timer;
    state.hit_stun_timer = (prev_stun - dt).max(0.0);
    if prev_stun > f32::MIN_POSITIVE && state.hit_stun_timer == 0.0 {
        // HandleHit(): el cuadro en que timer > hitStunTime aun es Hit (sin entrada ni empuje);
        // la entrada vuelve al siguiente (Steam 122534: x quieto en 538 -> 539).
        state.hit_stun_timer = f32::MIN_POSITIVE;
    }
    state.x += (state.hit_dir as f32) * speed * dt;
    state.x = state.x.clamp(min_x, max_x);
    if state.level_id == LEVEL_DEVIL && state.devil.underground && state.grounded {
        crate::levels::devil::sync_grounded_platform(state);
    }
    if state.grounded {
        // LevelPlayerMotor.Move(): Grounded al inicio de Move() fija y al suelo (tambien durante damageStun).
        if !(state.level_id == LEVEL_DEVIL && state.devil.underground) {
            state.y = state.ground_y;
        }
    } else {
        state.y_norm = (state.y_norm + GRAVITY_RATE * dt).min(1.0);
        state.y += (-state.y_norm.clamp(-1.0, 1.0) * MAX_SPEED_Y) * dt;
    }
    anim::finish_anim(state, input, dt);

    if state.level_id == LEVEL_DEVIL && state.devil.underground {
        if !state.grounded
            && crate::levels::devil::handle_underground_platforms_and_pit(state, prev_player_y)
        {
            land_player(state, false);
        }
        return;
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

    // HandleRaycasts() corre igual durante damageStun: aterriza a menos de 20 px del suelo cayendo
    // (Steam 122534 f538: y=-243.006, grounded=1); el snap llega en el Move() del cuadro siguiente.
    if !state.grounded && state.y_norm > 0.0 && state.y < state.ground_y + 20.0 {
        let in_hole = state.level_id == LEVEL_DEVIL
            && state.devil.hole_open
            && (state.devil.plunging_hole || crate::levels::devil::in_hole_x(state.x));
        if !in_hole {
            land_player(state, false); // el Move() del cuadro siguiente fija y al suelo
        }
    }
}
