// Extraido de mod.rs (sin cambios de logica).
use super::*;

pub fn start_jump_cycle(state: &mut GameState, s: &mut SlimeState) {
    let big = s.mode == MODE_BIG;
    s.jump_state = current_jump_state(state, s); // jump_cr: p = CurrentPropertyState.jump
    let cfg = jump_cfg(state, s);
    s.ground_delay = cfg.ground_delay;
    s.pattern_len = parse_pattern(cfg.pattern, &mut s.pattern, &mut s.pattern_delay);
    s.pattern_idx = rand_int(&mut state.rng, 0, s.pattern_len as i32) as u8;
    s.jumps_left = if big && s.first_time {
        s.first_time = false;
        cfg.big_initial_punch // bigSlimeInitialJumpPunchCount (2 en los tres modos)
    } else {
        rand_int(&mut state.rng, 5, 8) // MinMax(5, 8).RandomInt() -> 5..7
    };
    #[cfg(test)]
    {
        let n = s.pattern_len as usize;
        let peaks = (peak(cfg.high_v, cfg.high_g), peak(cfg.low_v, cfg.low_g));
        if let Some((idx, jumps)) =
            crate::levels::slime::sync::forced_cycle(big, &s.pattern[..n], &s.pattern_delay[..n], peaks)
        {
            s.pattern_idx = idx;
            if !(big && !s.first_punch) {
                s.jumps_left = jumps;
            }
        }
    }
    s.sub = SUB_SQUISH;
    s.timer = 0.0;
    s.turn_timer = 0.0;
    s.move_dir = s.facing;
    s.queued_jump = false;
    set_anim(s, squish_start(big));
    s.anim_time = 0.0;
}

/// Altura maxima de un salto (v^2 / 2g): solo para clasificar los saltos de Steam en el arnes.
#[cfg(test)]
fn peak(v: f32, g: f32) -> f32 {
    v * v / (2.0 * g)
}

pub fn begin_big_death(s: &mut SlimeState) {
    if s.sub == SUB_DYING {
        return;
    }
    s.sub = SUB_DYING;
    s.death_timer = 0.0;
    s.punch_damage = false;
    s.wants_transform = false;
    s.speed_x = 0.0;
    s.qmarks_on = false;
    if s.in_air {
        s.die_on_land = true;
        set_anim(s, A_BIG_DEATH_FALLING);
    } else {
        set_anim(s, A_BIG_DEATH_GROUND);
    }
    s.anim_time = 0.0;
}

pub fn update(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    s.anim_time += dt;
    match s.sub {
        SUB_INTRO => update_intro(state, s, dt),
        SUB_SQUISH => update_squish(state, s, dt),
        SUB_TAKEOFF => update_takeoff(state, s, dt),
        SUB_AIR => update_air(state, s, dt),
        SUB_PUNCH => update_punch(state, s, dt),
        SUB_MORPH => update_morph(state, s, dt),
        SUB_DYING => update_dying(state, s, dt),
        _ => {}
    }
}

pub(super) fn update_intro(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    s.timer += dt;
    s.intro_timer += dt;
    // Intro (3.2083s) -> Intro_Loop.
    if s.anim == A_SMALL_INTRO && s.anim_time >= INTRO_LEN {
        s.anim = A_SMALL_IDLE;
        s.anim_time -= INTRO_LEN;
    }
    // OnLevelStart -> IntroContinue() -> StartJump(): el trigger "Jump" espera al Intro_Loop.
    if state.intro_state != INTRO_STATE_BATTLE {
        s.queued_jump = true;
    }
    // Intro_Loop -> Jump_Squish_Start tiene exitTime: el salto espera al final del ciclo (0.4167 s).
    // Steam: Jump_Squish_Start 6-9 cuadros despues de Level.Started.
    let crossed =
        crate::math::floorf(s.anim_time / INTRO_LOOP_LEN) > crate::math::floorf((s.anim_time - dt) / INTRO_LOOP_LEN);
    if s.queued_jump && s.anim == A_SMALL_IDLE && crossed {
        start_jump_cycle(state, s);
    }
}

pub(super) fn resolve_delay_tokens(s: &mut SlimeState) {
    // El token "D.5" del patternString no salta: solo cambia la espera del salto siguiente.
    for _ in 0..24 {
        let idx = s.pattern_idx as usize;
        if *s.pattern.get(idx).unwrap_or(&b'L') != b'D' {
            break;
        }
        s.ground_delay = *s.pattern_delay.get(idx).unwrap_or(&0.5);
        s.pattern_idx = ((idx + 1) % (s.pattern_len as usize).max(1)) as u8;
    }
}

pub(super) fn update_squish(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    let big = s.mode == MODE_BIG;
    s.timer += dt;
    if s.anim == squish_start(big) && s.anim_time >= SQUISH_START {
        // Jump_Squish_Start -> Jump_Squish_Loop: aqui suena el salto (SmallJumpAudio/BigJumpAudio)
        set_anim(s, squish_loop(big));
        s.sfx_flags |= SLIME_SFX_JUMP;
        s.timer = 0.0;
        s.squish_held = 0;
        resolve_delay_tokens(s);
    }
    if s.anim != squish_loop(big) {
        return;
    }
    // jump_cr: WaitForAnimationToStart(Loop) + WaitForSeconds(delay) + Continue (CR_LAG); la salida
    // Jump_Squish_Loop -> Jump_Squish_End tiene exitTime y espera al final del ciclo del bucle.
    // Steam: 34 cuadros en el suelo (chico, 0.2 s), 37-38 (grande, 0.3 s), 54 (D.5).
    // `s.timer` es el reloj del bucle: lo que paso apagado por una super cuenta para la espera, no para el ciclo.
    let ready = s.ground_delay + CR_LAG - s.squish_held as f32 / 60.0;
    let exit = crate::math::ceilf(ready.max(0.001) / SQUISH_LOOP - 1.0e-3) * SQUISH_LOOP;
    if s.timer + 1.0e-4 < exit {
        return;
    }
    take_off(state, s);
}

pub(super) fn take_off(state: &mut GameState, s: &mut SlimeState) {
    let big = s.mode == MODE_BIG;
    let p = jump_cfg(state, s);
    let (hi_v, hi_h, hi_g, lo_v, lo_h, lo_g) = (p.high_v, p.high_h, p.high_g, p.low_v, p.low_h, p.low_g);
    let idx = s.pattern_idx as usize;
    let token = *s.pattern.get(idx).unwrap_or(&b'L');
    let mut high = token == b'H';
    if token == b'R' {
        high = rand_bool(&mut state.rng);
    }
    #[cfg(test)]
    if let Some(h) = crate::levels::slime::sync::forced_high(big, peak(hi_v, hi_g), peak(lo_v, lo_g)) {
        high = h;
    }
    s.vy = if high { hi_v } else { lo_v };
    s.speed_x = if high { hi_h } else { lo_h };
    s.gravity = if high { hi_g } else { lo_g };
    s.high_jump = high;
    s.timer = 0.0;
    s.sub = SUB_TAKEOFF;
    // Continue -> Jump_Squish_End; la velocidad se aplica al entrar en "Up".
    set_anim(s, squish_end(big));
    s.pattern_idx = ((idx + 1) % (s.pattern_len as usize).max(1)) as u8;
}

pub(super) fn update_takeoff(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    let big = s.mode == MODE_BIG;
    s.timer += dt;
    let len = if big { SQUISH_END_BIG } else { SQUISH_END_SMALL };
    if s.timer < len {
        return;
    }
    if s.anim != jump_up(big) {
        // Jump_Squish_End -> Up; jump_cr aplica la velocidad al ver "Up" (WaitForAnimationToStart).
        set_anim(s, jump_up(big));
        return;
    }
    s.in_air = true;
    s.going_up = true;
    s.sub = SUB_AIR;
    s.timer = 0.0;
    s.move_dir = s.facing;
    update_air(state, s, dt); // primer paso del bucle de vuelo en este mismo cuadro
}

pub(super) fn update_air(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    let big = s.mode == MODE_BIG;
    s.timer += dt;
    let ground = SLIME_BOSS_Y;

    // Turn(): la direccion de movimiento cambia al instante, el sprite gira al
    // terminar el clip Up_Turn / Down_Turn.
    if s.turn_timer > 0.0 {
        s.turn_timer = (s.turn_timer - dt).max(0.0);
        if s.turn_timer == 0.0 {
            s.facing = s.move_dir;
            // Up_Turn -> Up (exitTime) y el trigger Apex que llego durante el giro sigue pendiente: Up -> Apex.
            // Down_Turn -> Down. (Steam 155128 f1908-f1920: lg_slime_air_up_turn -> up_down_trans.)
            if s.anim == up_turn(big) {
                set_anim(s, if s.going_up { jump_up(big) } else { anim(big, A_SMALL_APEX, A_BIG_APEX) });
            } else if s.anim == down_turn(big) {
                set_anim(s, air_down(big));
            }
        }
    }

    if s.going_up || state.enemy.y > ground {
        s.vy -= s.gravity * dt;
        state.enemy.y += s.vy * dt;
        state.enemy.x += (s.move_dir as f32) * s.speed_x * dt;
        if s.vy < 0.0 && s.going_up {
            s.going_up = false;
            if s.turn_timer <= 0.0 {
                set_anim(s, anim(big, A_SMALL_APEX, A_BIG_APEX));
            }
        }
        let apex = anim(big, A_SMALL_APEX, A_BIG_APEX);
        if s.anim == apex && s.anim_time >= APEX_LEN {
            // Apex -> Down (exitTime); un Turn pedido durante Apex espera a Down: Down -> Down_Turn.
            set_anim(s, if s.turn_timer > 0.0 { down_turn(big) } else { air_down(big) });
        }
        let limit = max_x(big);
        if (state.enemy.x > limit || state.enemy.x < -limit) && s.turn_timer <= 0.0 {
            state.enemy.x = state.enemy.x.clamp(-limit, limit);
            s.move_dir = -s.move_dir; // moveDir se invierte ya; facing espera al clip Turn
            if s.anim == apex && s.anim_time > 0.0 {
                // Apex no tiene transicion Turn: el trigger queda pendiente hasta Down (turn_cr espera Down_Turn).
                s.turn_timer = (APEX_LEN - s.anim_time).max(0.0) + TURN_LEN;
            } else {
                // Up: Up_Turn va antes que Apex en las transiciones del estado, aunque Apex llegue en el mismo cuadro.
                let up = s.going_up || s.anim == apex;
                s.turn_timer = TURN_LEN;
                set_anim(s, if up { up_turn(big) } else { down_turn(big) });
            }
            if !s.going_up {
                s.speed_x = 0.0; // jump_cr: speedX = 0 al tocar el borde bajando
            }
        }
        // jump_cr: el `while (goingUp || y > onGroundY)` se evalua al volver de WaitForFixedUpdate, asi que el
        // cuadro del ultimo paso deja el cuerpo bajo el suelo y SetPosition(onGroundY) + Land llegan en el
        // siguiente (Steam 155128 f84: collider en y -195.89 < -172; aterriza en f85). Aterrizar en el mismo
        // cuadro adelantaba cada salto 1 cuadro (13 cuadros tras 13 saltos).
    } else {
        state.enemy.y = ground;
        land(state, s);
    }
}
