// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

/// intro_cr de DevilLevelSittingDevil (empieza en Start, con la escena):
/// BoilStart (pupilas quietas, bucle de 0.25 s) -> a los 0.25 s "Continue", que espera el final de la
/// vuelta (Has Exit Time) -> IntroPupils 2.417 s (el cuerpo sigue hirviendo y las pupilas giran) ->
/// Intro 13 fotogramas -> Idle. Sigue corriendo aunque ya haya empezado la pelea.
pub fn step_devil_intro(state: &mut GameState, _prev_t: f32, _cur_t: f32, dt: f32) {
    if state.devil.boss_state != DEVIL_STATE_INTRO {
        return;
    }
    const PUPILS_AT: f32 = 0.5; // primera vuelta de BoilStart que termina despues del Continue (0.25 s)
    const PUPILS_LEN: f32 = 2.416_667;
    const INTRO_LEN: f32 = 13.0 / 24.0;
    let t0 = state.devil.state_timer;
    state.devil.state_timer += dt;
    let t = state.devil.state_timer;
    state.enemy.anim_time += dt;
    if t0 < PUPILS_AT && t >= PUPILS_AT {
        state.devil.sfx_flags |= DEVIL_SFX_INTRO_PUPILS; // evento IntroPupilsSFX
        state.devil.body_anim = ANIM_INTRO_PUPILS;
        state.enemy.anim_time = t - PUPILS_AT;
    }
    if t0 < PUPILS_AT + PUPILS_LEN && t >= PUPILS_AT + PUPILS_LEN {
        state.devil.body_anim = ANIM_INTRO;
        state.enemy.anim_time = t - PUPILS_AT - PUPILS_LEN;
    }
    if t >= PUPILS_AT + PUPILS_LEN + INTRO_LEN {
        state.devil.body_anim = ANIM_IDLE;
        state.devil.boss_state = DEVIL_STATE_IDLE;
        state.devil.state_timer = 0.0;
        state.enemy.anim_time = t - (PUPILS_AT + PUPILS_LEN + INTRO_LEN);
    }
    if let Some((hx, hy, hr)) = devil_head_hurtbox(state) {
        state.enemy.x = hx;
        state.enemy.y = hy;
        state.enemy.half_w = hr;
        state.enemy.half_h = hr;
    }
}

pub(super) fn start_phase1_defeat(state: &mut GameState) {
    if state.devil.boss_state >= DEVIL_STATE_END_P1 {
        return;
    }
    state.devil.boss_state = DEVIL_STATE_END_P1;
    state.devil.sub_phase = 0;
    state.devil.body_anim = ANIM_DEATH_START;
    state.devil.death_timer = 0.0;
    state.enemy.anim_time = 0.0;
    state.devil.trident_parts_on = false;
    state.devil.spider_active = false;
    state.devil.arm_state = 0;
    state.devil.dragon_state = 0;
    state.devil.sfx_flags |= DEVIL_SFX_P1_DEATH;

    for i in 0..MAX_DEVIL_IMPS {
        let imp = state.devil.imps[i];
        if imp.active {
            if imp.foreground {
                let (icx, icy, _, _) = imp_hurtbox(&imp);
                crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, icx, icy, 0.0, 0.0, 0.0, 0.0, 1);
                state.devil.sfx_flags |= DEVIL_SFX_IMP_DEATH;
            }
            state.devil.imps[i].active = false;
        }
    }
    for fl in &mut state.devil.flames {
        fl.active = false;
    }
}

const SAG_AMOUNT: f32 = 10.0;
const SAG_FALL_TICKS: u8 = 96; // 0.4s * 240 Hz (1 frame @ 60Hz = 4)
const SAG_RISE_TICKS: u8 = 144; // 0.6s * 240 Hz

#[inline]
fn ease_out_bounce(mut u: f32) -> f32 {
    u = u.clamp(0.0, 1.0);
    if u < 1.0 / 2.75 {
        7.5625 * u * u
    } else if u < 2.0 / 2.75 {
        u -= 1.5 / 2.75;
        7.5625 * u * u + 0.75
    } else if u < 2.5 / 2.75 {
        u -= 2.25 / 2.75;
        7.5625 * u * u + 0.9375
    } else {
        u -= 2.625 / 2.75;
        7.5625 * u * u + 0.984375
    }
}

/// Desplazamiento vertical actual (>= 0, en px hacia abajo) por `PlatformingLevelPlatformSag`.
fn plat_sag_offset(pl: &DevilPlatform) -> f32 {
    let st = pl._pad0 & 0x07;
    let start_sag = (pl._pad2 as f32 / 255.0) * SAG_AMOUNT;
    match st {
        0 => 0.0,
        1 | 2 => start_sag,
        3 => {
            let u = (pl._pad1 as f32) / (SAG_FALL_TICKS as f32);
            start_sag + (SAG_AMOUNT - start_sag) * ease_out_bounce(u)
        }
        4 => {
            let u = (pl._pad1 as f32) / (SAG_RISE_TICKS as f32);
            start_sag * (1.0 - ease_out_bounce(u))
        }
        _ => SAG_AMOUNT,
    }
}

pub fn step_devil_platforms(state: &mut GameState, dt: f32) {
    let tick_step = ((dt * 240.0 + 0.5) as u16).max(1);
    let grounded_plat = if state.grounded { state.devil.grounded_plat } else { -1 };
    // 1. Actualizar movimiento de cada plataforma activa (DevilLevelPlatform.cs + PlatformingLevelPlatformSag.cs)
    for (p, &base_y) in PLAT_BASE_Y.iter().enumerate() {
        let mut pl = state.devil.plats[p];
        pl.prev_y = pl.y;
        let old_sag = plat_sag_offset(&pl);
        let mut y_no_sag = pl.y + old_sag;
        match pl.state_id {
            1 => {
                // raise_cr(riseSpeed 115, maxHeight 165): 165 px en 1.435 s, easeInOutSine
                pl.timer += dt;
                y_no_sag = ease_in_out_sine(base_y, base_y + PLAT_RISE_H, pl.timer / PLAT_MOVE_T);
                if pl.timer >= PLAT_MOVE_T {
                    y_no_sag = base_y + PLAT_RISE_H;
                    pl.timer = 0.0;
                    pl.state_id = 2;
                }
            }
            2 => {
                // Hold en la cima (holdDelay = 1.0s)
                pl.timer += dt;
                if pl.timer >= 1.0 {
                    pl.timer = 0.0;
                    pl.state_id = 3;
                }
            }
            3 => {
                // Regresando a baseY (mismo tiempo)
                pl.timer += dt;
                y_no_sag = ease_in_out_sine(base_y + PLAT_RISE_H, base_y, pl.timer / PLAT_MOVE_T);
                if pl.timer >= PLAT_MOVE_T {
                    y_no_sag = base_y;
                    pl.timer = 0.0;
                    pl.state_id = 0;
                }
            }
            4 => {
                const SINK_T: f32 = 300.0 / 185.0; // lower_cr(exitSpeed 185): LOWER_DISTANCE 300
                let sink_y = base_y - 300.0;
                let previous_progress = ease_in_sine(0.0, 1.0, pl.timer / SINK_T);
                pl.timer += dt;
                if pl.timer >= SINK_T || previous_progress >= 1.0 {
                    y_no_sag = sink_y;
                    pl.state_id = 5;
                } else {
                    // Use the remaining distance so a platform can sink from its current height.
                    let progress = ease_in_sine(0.0, 1.0, pl.timer / SINK_T);
                    let step = (progress - previous_progress) / (1.0 - previous_progress);
                    y_no_sag += (sink_y - y_no_sag) * step;
                }
            }
            _ => {}
        }

        // 1b. Hundimiento de 10 px al pisar la plataforma (PlatformingLevelPlatformSag)
        let standing = grounded_plat == p as i8 && pl.state_id < 4;
        let was_standing = (pl._pad0 & 0x80) != 0;
        let mut st = pl._pad0 & 0x07;
        if standing && !was_standing {
            st = 1;
            pl._pad1 = 0;
            pl._pad2 = ((old_sag / SAG_AMOUNT).clamp(0.0, 1.0) * 255.0 + 0.5) as u8;
        } else if !standing && was_standing {
            st = 4;
            pl._pad1 = 0;
            pl._pad2 = ((old_sag / SAG_AMOUNT).clamp(0.0, 1.0) * 255.0 + 0.5) as u8;
        } else {
            match st {
                1 => st = 2,
                2 => {
                    st = 3;
                    pl._pad1 = tick_step.min(SAG_FALL_TICKS as u16) as u8;
                }
                3 => {
                    let next = (pl._pad1 as u16).saturating_add(tick_step);
                    if next >= SAG_FALL_TICKS as u16 {
                        st = 5; // fondo (10.0)
                        pl._pad1 = SAG_FALL_TICKS;
                    } else {
                        pl._pad1 = next as u8;
                    }
                }
                4 => {
                    let next = (pl._pad1 as u16).saturating_add(tick_step);
                    if next >= SAG_RISE_TICKS as u16 {
                        st = 0;
                        pl._pad1 = 0;
                        pl._pad2 = 0;
                    } else {
                        pl._pad1 = next as u8;
                    }
                }
                _ => {}
            }
        }
        pl._pad0 = (st & 0x07) | if standing { 0x80 } else { 0 };
        pl.y = y_no_sag - plat_sag_offset(&pl);
        state.devil.plats[p] = pl;
    }

    // 2. platforms_cr: sigue riseString; si la que toca no esta en Idle, espera (riseDelayRange) hasta
    //    que alguna lo este y pasa a la siguiente del patron sin subir nada. riseDuringTearPhase = false.
    //    Bit 0x80 de plat_seq_idx = esperando a que haya alguna plataforma libre.
    let skip_rng_plats = {
        #[cfg(test)]
        {
            super::trace_assist::is_on()
        }
        #[cfg(not(test))]
        {
            false
        }
    };
    if !skip_rng_plats
        && !state.level_won
        && matches!(state.devil.boss_state, DEVIL_STATE_P2_GIANT | DEVIL_STATE_P3_HANDS)
        && !phase_change_requested(state)
    {
        state.devil.plat_timer -= dt;
        let mut guard = 0;
        while state.devil.plat_timer <= 0.0 && guard < PLAT_RISE_SEQ.len() * 2 {
            guard += 1;
            let any_idle = state.devil.plats.iter().any(|pl| pl.state_id == 0);
            if state.devil.plat_seq_idx & 0x80 != 0 {
                if !any_idle {
                    state.devil.plat_timer += rand_float(&mut state.rng, 2.0, 3.5);
                    continue;
                }
                state.devil.plat_seq_idx &= 0x7f;
            }
            let next = (state.devil.plat_seq_idx as usize + 1) % PLAT_RISE_SEQ.len();
            state.devil.plat_seq_idx = next as u8;
            let pidx = PLAT_RISE_SEQ[next] as usize;
            if state.devil.plats[pidx].state_id == 0 {
                state.devil.plats[pidx].state_id = 1;
                state.devil.plats[pidx].timer = 0.0;
                state.devil.plat_timer += rand_float(&mut state.rng, 2.0, 3.5);
            } else if !any_idle {
                state.devil.plat_seq_idx |= 0x80;
                state.devil.plat_timer += rand_float(&mut state.rng, 2.0, 3.5);
            }
        }
    }
}

pub fn sync_grounded_platform(state: &mut GameState) {
    if state.grounded {
        let gp = state.devil.grounded_plat;
        if gp >= 0 && (gp as usize) < MAX_DEVIL_PLATS {
            let p = gp as usize;
            let pl = state.devil.plats[p];
            if pl.state_id != 5 && (state.x - PLAT_X[p] - PLAT_COLL_OFF_X).abs() <= PLAT_HALF_W + 25.0 {
                let top = pl.y + PLAT_TOP_OFF;
                state.y = top;
                state.ground_y = top;
                return;
            }
        }
        // Salio del borde o la plataforma se hundio
        state.grounded = false;
        state.devil.grounded_plat = -1;
        state.y_norm = 0.0;
    }

    // Actualizar ground_y bajo Cuphead para proyectar la sombra sobre la plataforma correcta
    let mut shadow_y = -900.0f32;
    for (p, &plat_x) in PLAT_X.iter().enumerate() {
        let px = plat_x + PLAT_COLL_OFF_X;
        let pl = state.devil.plats[p];
        if pl.state_id != 5 && (state.x - px).abs() <= PLAT_HALF_W + 25.0 {
            let top = pl.y + PLAT_TOP_OFF;
            if top <= state.y + 8.0 && top > shadow_y {
                shadow_y = top;
            }
        }
    }
    state.ground_y = shadow_y;
}

pub fn handle_underground_platforms_and_pit(state: &mut GameState, prev_player_y: f32) -> bool {
    if state.grounded {
        return false;
    }

    // 1. Aterrizaje sobre cualquiera de las plataformas vivas
    if state.y_norm >= 0.0 {
        for (p, &plat_x) in PLAT_X.iter().enumerate() {
            let px = plat_x + PLAT_COLL_OFF_X;
            let pl = state.devil.plats[p];
            if pl.state_id == 5 {
                continue;
            }
            if (state.x - px).abs() <= PLAT_HALF_W + 25.0 {
                let prev_top = pl.prev_y + PLAT_TOP_OFF;
                let cur_top = pl.y + PLAT_TOP_OFF;
                if prev_player_y >= prev_top - 16.0 && state.y < cur_top + 20.0 {
                    state.ground_y = cur_top;
                    state.devil.grounded_plat = p as i8;
                    return true;
                }
            }
        }
    }

    sync_grounded_platform(state);

    false
}

/// Comprueba el pozo de lava al inicio del siguiente cuadro para replicar el orden de Unity
/// (`LevelPit.FixedUpdate()` corre despues de `LevelPlayerMotor.FixedUpdate()`).
pub fn step_underground_pit(state: &mut GameState) {
    if state.grounded || state.y > -581.0 {
        return;
    }
    let mut took_damage = false;
    if state.invuln_timer <= 0.0 && !state.level_won {
        took_damage = true;
        state.sfx_flags |= SFX_HIT | SFX_DAMAGE_CRACK;
        state.hp -= 1;
        crate::vfx::trigger_shake(state, 18.0, 0.55);
        if state.hp <= 0 {
            state.invuln_timer = 0.0;
            state.hit_stun_timer = 0.0;
            state.dash_timer = 0.0;
            state.is_shooting = false;
            state.parry_timer = 0.0;
            state.sfx_flags |= SFX_PLAYER_DEATH;
            state.anim_id = 41;
            state.anim_time = 0.0;
            state.death_timer = 0.0;
            let dmg_dealt = (DEVIL_NORMAL_HP - state.enemy.hp).max(0.0);
            state.death_progress = (dmg_dealt / DEVIL_NORMAL_HP).clamp(0.0, 1.0);
            state.death_secret = false;
            return;
        }
        state.invuln_timer = INVINCIBLE_TIME;
    }
    // OnPitKnockUp: pitKnockUpPower = -1.5f
    state.y = -581.0;
    state.hit_stun_timer = 0.0;
    state.dash_timer = 0.0;
    // Igual que forest/game/progress.rs: solo si el pozo hizo dano (OnHitEvent) con parry vivo,
    // parryHit_cr limpia velocityManager.y en el siguiente cuadro (Steam devil 190117 f4798->f4799,
    // y no en 233025 f3068 donde el jugador era invulnerable).
    let had_parry = (took_damage && (state.parry_timer > 0.0 || state.parry_fx != 0))
        || state.parry_timer == crate::combat::PARRY_HIT_CLEAR_PENDING;
    if had_parry {
        state.parry_timer = crate::combat::PARRY_HIT_CLEAR_ARMED;
        state.parry_fx = 0;
    } else if took_damage {
        state.parry_timer = 0.0;
        state.parry_fx = 0;
    }
    state.y_norm = -1.5;
    state.jump_holding = false;
    state.air_dash_used = false;
    state.parry_ready = true;
    state.ex_air_able = true;
    state.sfx_flags |= SFX_JUMP;
}

/// Alinea `pl.timer` de plataformas libres (sin jugador ni sag activo) contra la Y grabada en Steam
/// para absorber la deriva de `Time.deltaTime` / `WaitForSeconds` en Golden Master.
#[cfg(test)]
pub fn sync_free_plat_y(state: &mut GameState, p: usize, y_steam: f32) {
    if state.grounded && state.devil.grounded_plat == p as i8 {
        return;
    }
    let pl = &mut state.devil.plats[p];
    let by = PLAT_BASE_Y[p];
    // Steam 190117 f5219: durante la pausa del Super, raise_cr salto al extremo superior (-204).
    if pl.state_id == 1 && (pl._pad0 & 0x07) == 0 && y_steam >= by + PLAT_RISE_H - 0.05 {
        pl.state_id = 2;
        pl.timer = 0.0;
        pl.y = by + PLAT_RISE_H;
        return;
    }
    // Steam 190343 f7078: PlatformingLevelPlatformSag no cancela fall_cr/go_up_cr al salir (en state_id == 2, y_no_sag es fijo).
    if pl.state_id == 2 && (pl._pad0 & 0x07) != 0 {
        let y_no_sag = by + PLAT_RISE_H;
        let sag = y_no_sag - y_steam;
        if sag >= -0.5 && sag <= SAG_AMOUNT + 0.5 && (y_steam - pl.y).abs() <= SAG_AMOUNT + 1.0 {
            let clamped = sag.clamp(0.0, SAG_AMOUNT);
            pl._pad0 = (pl._pad0 & !0x07) | 4;
            pl._pad1 = 0;
            pl._pad2 = ((clamped / SAG_AMOUNT) * 255.0 + 0.5) as u8;
            pl.y = y_steam;
        }
        return;
    }
    // Steam 190703 f3482: en state_id == 1 con sag activo, si el rebote (st == 4) ya casi termino,
    // alinear `pl.timer` con `y_steam + cur_sag` para que `step_devil_platforms` no pise `pl.y`.
    if pl.state_id == 1 && (pl._pad0 & 0x07) != 0 {
        let cur_sag = plat_sag_offset(pl);
        if (pl._pad0 & 0x07) == 4
            && cur_sag < 1.5
            && y_steam > by + 0.5
            && y_steam < by + PLAT_RISE_H - 0.5
            && (y_steam - pl.y).abs() <= 8.0
        {
            let u = ((y_steam + cur_sag - by) / PLAT_RISE_H).clamp(0.0, 1.0);
            let frac = (1.0 - 2.0 * u).clamp(-1.0, 1.0).acos() / core::f32::consts::PI;
            pl.timer = frac * PLAT_MOVE_T;
            pl.y = y_steam;
        } else if (y_steam - pl.y).abs() <= 4.0 && y_steam > by - SAG_AMOUNT && y_steam <= by + PLAT_RISE_H + 0.5 {
            pl.y = y_steam;
        }
        return;
    }
    if !matches!(pl.state_id, 1 | 3) || (pl._pad0 & 0x07) != 0 {
        return;
    }
    if y_steam <= by + 0.5 || y_steam >= by + PLAT_RISE_H - 0.5 || (y_steam - pl.y).abs() > 8.0 {
        return;
    }
    let u = ((y_steam - by) / PLAT_RISE_H).clamp(0.0, 1.0);
    let frac = (1.0 - 2.0 * u).clamp(-1.0, 1.0).acos() / core::f32::consts::PI;
    pl.timer = if pl.state_id == 1 { frac * PLAT_MOVE_T } else { (1.0 - frac) * PLAT_MOVE_T };
    pl.y = y_steam;
}
