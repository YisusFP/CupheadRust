// Extraido de player.rs (sin cambios de logica).
use super::*;

/// Temporizador del EX: segunda EnableGravity() y fin del EX (superManager vuelve a Ready).
pub(super) fn tick_ex_timers(state: &mut GameState, dt: f32) {
    if state.ex_timer < 0.0 && !ex_rearm_late() {
        // exDelay_cr / exMove_cr despiertan en el Update que sigue a _WeaponEndEx, ven Ready y llaman otra vez
        // a EnableGravity(): velocity.y vuelve a 0 (Steam 155411: tras el EX aereo cae -1.664 en 788 y 789).
        if !state.grounded {
            state.y_norm = 0.0;
        }
        state.ex_timer = 0.0;
        state.ex_recoil = 0;
    }
    if state.ex_timer > 0.0 {
        state.ex_timer -= dt;
        if !ex_end_due(state.ex_timer) {
            // replay asistido: el EX grabado sigue un cuadro mas (el clip lo cierra el Update real)
            state.ex_timer = state.ex_timer.max(f32::MIN_POSITIVE);
        } else {
            // superManager vuelve a Ready: EnableInput() y este mismo FixedUpdate ya procesa la entrada
            // (Steam 122534: EX en 1032-1064, camina en 1065). ResetSuperAndEx -> EnableGravity: velocity.y = 0.
            // El valor negativo marca la segunda EnableGravity() de la corrutina en el cuadro siguiente.
            state.y_norm = 0.0;
            state.ex_timer = ex_rearm_marker();
            if state.ex_timer >= 0.0 {
                state.ex_recoil = 0;
            }
            if state.grounded {
                state.ex_air_able = true;
            }
        }
    }
}

/// LevelPlayerMotor.LeaveGround -> ResetSuperAndEx(): si el EX sigue activo (superManager != Ready) lo
/// termina en seco: EnableInput() + EnableGravity() (velocity.y = 0). Pasa cuando el retroceso de
/// exMove_cr saca al jugador del borde de una plataforma (Steam flower 220716: EX en 881, cae en 912,
/// en 913 ya camina con la entrada).
pub fn reset_super_and_ex(state: &mut GameState) {
    if state.ex_timer > 0.0 {
        state.ex_timer = 0.0;
        state.ex_recoil = 0;
        state.y_norm = 0.0;
    }
}

fn has_ex_recoil(state: &GameState) -> bool {
    state.ex_fired && !state.ducking && !(state.ex_aim_x == 0 && state.ex_aim_y != 0)
}

fn apply_ex_recoil(state: &mut GameState, dt: f32, min_x: f32, max_x: f32) {
    state.x = (state.x - (state.facing as f32) * EX_KNOCKBACK * dt).clamp(min_x, max_x);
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
    // Cambiar de arma durante el EX mantiene el disparo basico del arma entrante (LevelPlayerWeaponManager).
    if weapons::loadout::ws_ref(state).switched_in_ex {
        weapons::loadout::latch_only(state, input);
        weapons::loadout::step_fire(state, input, input.shoot_held, dt);
    }
    let elapsed = (EX_DURATION - state.ex_timer).max(0.0);
    if !state.ex_fired && ex_fire_due(elapsed) {
        state.ex_fired = true;
        weapons::loadout::fire_ex(state);
        crate::vfx::trigger_shake(state, 5.0, 0.50);
    }
    // exMove_cr empuja con velocityManager.move, pero agachado el motor no se desplaza (002757: x fija).
    // Si se encadena en el mismo cuadro que termino el EX previo, `ex_recoil` mantiene su exMove_cr activo.
    if has_ex_recoil(state) || state.ex_recoil != 0 {
        apply_ex_recoil(state, dt, min_x, max_x);
    }
    // LevelPlayerMotor.Move(): con Grounded fija y = directionManager.down.pos.y tambien durante el EX. En suelo
    // plano no cambia nada; en una pendiente el retroceso de exMove_cr baja/sube con el raycast del cuadro
    // anterior (Steam platforming_level_1_1 134605 f2821-2822: x -3.83 y luego y -0.075 sobre la caja de 1.12 grados).
    if crate::levels::is_platforming(state.level_id) && state.grounded {
        state.y = state.ground_y;
    }
    anim::finish_anim(state, input, dt);
}

/// Cobro y arranque del EX / Super Art I (LevelPlayerWeaponManager). Devuelve true si empezo este cuadro.
pub(super) fn try_start_ex(state: &mut GameState, input: &InputState, dt: f32, min_x: f32, max_x: f32) -> bool {
    let super_ready = !state.level_won
        && state.dash_timer <= 0.0
        && state.super_meter >= SUPER_METER_MAX
        && crate::weapons::loadout::ws_ref(state).super_art == SUPER_BEAM;
    if super_ready && (input.ex_pressed || has_buffered(state, 3)) {
        clear_buffer(state);
        state.super_meter = (state.super_meter - SUPER_METER_MAX).max(0.0);
        state.is_shooting = false;
        state.locked = false;
        state.jump_holding = false;
        state.grounded = false; // LevelPlayerMotor.StartSuper -> LeaveGround() -> DoPostSuperHop() al acabar.
        state.parry_timer = 0.0;
        state.parry_fx = 0;
        state.y_norm = 0.0;
        state.sfx_flags |= SFX_EX_FIRE;
        let facing = if state.facing >= 0 { 1 } else { -1 };
        let (px, py) = (state.x, state.y);
        let w = crate::weapons::loadout::ws(state);
        w.super_state = 1;
        w.super_scored = false;
        w.super_t = 0.0;
        w.super_hit_cd = 0.0;
        w.super_facing = facing;
        w.super_x = px;
        w.super_y = py;
        let dir_anim = ex_anim_id(state);
        set_anim(state, dir_anim, dt);
        return true;
    }
    // LevelPlayerWeaponManager procesa el EX despues de LevelPlayerMotor.FixedUpdate: la pulsacion del
    // cuadro N empieza el EX en N+1 (Steam 122534: ex=1 en 1031, aun camina y la barra baja en 1032).
    // CanUseEx exige CanGainSuperMeter: con el Super Art II activo no hay EX aunque quede barra (Steam 111818 f2473).
    let ex_ready = !state.level_won
        && !super_invincible(state)
        && state.dash_timer <= 0.0
        && state.super_meter >= EX_COST
        && (state.grounded || state.ex_air_able);
    let paid_recoil = has_buffered(state, EX_PAID_RECOIL);
    let ex_paid = paid_recoil || has_buffered(state, EX_PAID);
    if input.ex_pressed && ex_ready && !ex_paid {
        // El WeaponManager cobra el EX en el Update de este cuadro; el motor lo ve en el siguiente.
        // Si el EX anterior acaba de cerrar antes de que exMove_cr despierte, ese exMove_cr sigue vivo.
        state.super_meter = (state.super_meter - EX_COST).max(0.0);
        state.buffered_input = if state.ex_timer < 0.0 && (has_ex_recoil(state) || state.ex_recoil != 0) {
            EX_PAID_RECOIL
        } else {
            EX_PAID
        };
        state.buffer_timer = 0.0;
    } else if ex_paid || (ex_ready && has_buffered(state, 3)) {
        if !ex_paid {
            state.super_meter = (state.super_meter - EX_COST).max(0.0);
        }
        clear_buffer(state);
        state.ex_timer = EX_DURATION; // _WeaponEndEx @0.5417s; el cuadro de la pulsacion ya quedo antes
        state.ex_fired = false;
        state.ex_recoil = u8::from(paid_recoil);
        state.ex_air_able = false;
        state.is_shooting = false;
        weapons::loadout::on_ex_start(state, input, dt);
        // LevelPlayerMotor.StartEx -> DisableInput() pone Locked = false antes de leer Ducking
        // (LookDirection.y < 0 && !Locked && Grounded; Steam flower 183359 f2091-2092: lock+abajo+EX -> hh=17.5).
        let is_ducking = input.move_y < 0 && state.grounded;
        state.ducking = is_ducking; // Ducking del motor al entrar (LookDirection queda fija)
        state.p_collider = player_collider_state(state.grounded, is_ducking, false);
        state.locked = false;
        state.jump_holding = false;
        state.parry_timer = 0.0;
        state.parry_fx = 0; // OnWeaponCancel (weaponManager.OnExStart)
        state.y_norm = 0.0;
        if state.grounded && !(state.level_id == LEVEL_DEVIL && state.devil.underground) {
            // El Move() de este FixedUpdate corre antes que BeginEx y fija y al suelo tras aterrizar
            // (Steam frogs 232649: aterriza en 2330 a y=-235.47, EX en 2331 ya en y=-245).
            state.y = state.ground_y;
        }
        if state.ex_recoil != 0 {
            apply_ex_recoil(state, dt, min_x, max_x);
        }
        // StartEx: exFirePose = GetDirectionPose() con el LookDirection del FixedUpdate anterior (el
        // WeaponManager cobra en el Update del cuadro de la pulsacion). Steam veggies 180243 f2378/f6759:
        // (0,1) y luego (+-1,1) da Pose.Down (sin exMove_cr) y no Down_D.
        if !is_ducking && state.aim_y != 0 {
            state.ex_aim_x = state.aim_x;
            state.ex_aim_y = state.aim_y;
        } else {
            state.ex_aim_x = state.facing;
            state.ex_aim_y = 0;
        }
        crate::weapons::loadout::start_ex_aim(state);
        state.sfx_flags |= SFX_EX_FIRE;
        crate::vfx::spawn_vfx(state, VFX_EX_CHARGE, 0, state.x, state.y + 70.0, 0.0, 0.0, 0.0, 0.0, state.facing);
        let grounded = state.grounded;
        crate::weapons::loadout::ws(state).animator.ex(grounded);
        anim::finish_anim(state, input, dt);
        return true;
    }
    false
}

/// Intro de un Super Art con PauseManager.Pause() activo (solo avanza su clip).
pub fn step_super_beam_intro(state: &mut GameState, dt: f32) {
    if weapons::loadout::ws_ref(state).arts.intro != 0 {
        super_arts::step_intro(state, dt);
        return;
    }
    step_super_beam(state, dt);
}

/// Maquina de estados de Super Art I (PlayerSuperBeam.cs + AbstractPlayerSuper.cs):
/// Intro con PauseManager.Pause (1.5416666s) -> Rayo (1.25s, 14.5 cada 0.25s) -> Fin (0.29166666s).
pub(super) fn step_super_beam(state: &mut GameState, dt: f32) {
    state.is_shooting = false;
    state.locked = false;
    state.jump_holding = false;
    state.y_norm = 0.0;
    let (st, dir, bx, by) = {
        let w = crate::weapons::loadout::ws(state);
        w.super_t += dt;
        (w.super_state, w.super_facing, w.super_x, w.super_y)
    };
    match st {
        1 => {
            if crate::weapons::loadout::ws_ref(state).super_t >= SUPER_BEAM_INTRO_TIME {
                let w = crate::weapons::loadout::ws(state);
                w.super_state = 2;
                w.super_t = 0.0;
                w.super_hit_cd = SUPER_BEAM_RATE;
                if weapons::hit_super_beam(state, bx, by, dir) && !ws_ref_scored(state) {
                    mark_super_scored(state);
                }
                crate::vfx::trigger_shake(state, 6.0, 0.30);
            }
        }
        2 => {
            let do_tick = {
                let w = crate::weapons::loadout::ws(state);
                w.super_hit_cd -= dt;
                if w.super_hit_cd <= 0.0 {
                    w.super_hit_cd += SUPER_BEAM_RATE;
                    true
                } else {
                    false
                }
            };
            if do_tick && weapons::hit_super_beam(state, bx, by, dir) && !ws_ref_scored(state) {
                mark_super_scored(state);
            }
            if crate::weapons::loadout::ws_ref(state).super_t >= SUPER_BEAM_TIME {
                let w = crate::weapons::loadout::ws(state);
                w.super_state = 3;
                w.super_t = 0.0;
                if !state.grounded {
                    state.y_norm = SUPER_KNOCK_UP;
                }
            }
        }
        _ => {
            if crate::weapons::loadout::ws_ref(state).super_t >= SUPER_BEAM_END_TIME {
                crate::weapons::loadout::ws(state).super_state = 0;
            }
        }
    }
    let dir_anim = ex_anim_id(state);
    set_anim(state, dir_anim, dt);
}

fn ws_ref_scored(state: &GameState) -> bool {
    crate::weapons::loadout::ws_ref(state).super_scored
}

fn mark_super_scored(state: &mut GameState) {
    crate::weapons::loadout::ws(state).super_scored = true;
    state.super_used = state.super_used.saturating_add(5);
}

/// Avanza la fase visual final del rayo (`super_state == 3`) sin congelar al jugador.
pub(super) fn tick_super_beam_end(state: &mut GameState, dt: f32) {
    let w = crate::weapons::loadout::ws(state);
    if w.super_state == 3 {
        w.super_t += dt;
        if w.super_t >= SUPER_BEAM_END_TIME {
            w.super_state = 0;
            w.super_t = 0.0;
        }
    }
}
