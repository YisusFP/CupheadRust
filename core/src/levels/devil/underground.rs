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

pub fn step_devil_platforms(state: &mut GameState, dt: f32) {
    // 1. Actualizar movimiento de cada plataforma activa (DevilLevelPlatform.cs)
    for (p, &base_y) in PLAT_BASE_Y.iter().enumerate() {
        let mut pl = state.devil.plats[p];
        pl.prev_y = pl.y;
        match pl.state_id {
            1 => {
                // raise_cr(riseSpeed 115, maxHeight 165): 165 px en 1.435 s, easeInOutSine
                pl.timer += dt;
                pl.y = ease_in_out_sine(base_y, base_y + PLAT_RISE_H, pl.timer / PLAT_MOVE_T);
                if pl.timer >= PLAT_MOVE_T {
                    pl.y = base_y + PLAT_RISE_H;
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
                pl.y = ease_in_out_sine(base_y + PLAT_RISE_H, base_y, pl.timer / PLAT_MOVE_T);
                if pl.timer >= PLAT_MOVE_T {
                    pl.y = base_y;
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
                    pl.y = sink_y;
                    pl.state_id = 5;
                } else {
                    // Use the remaining distance so a platform can sink from its current height.
                    let progress = ease_in_sine(0.0, 1.0, pl.timer / SINK_T);
                    let step = (progress - previous_progress) / (1.0 - previous_progress);
                    pl.y += (sink_y - pl.y) * step;
                }
            }
            _ => {}
        }
        state.devil.plats[p] = pl;
    }

    // 2. platforms_cr: sigue riseString; si la que toca no esta en Idle, espera (riseDelayRange) hasta
    //    que alguna lo este y pasa a la siguiente del patron sin subir nada. riseDuringTearPhase = false.
    //    Bit 0x80 de plat_seq_idx = esperando a que haya alguna plataforma libre.
    if matches!(state.devil.boss_state, DEVIL_STATE_P2_GIANT | DEVIL_STATE_P3_HANDS)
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
            if pl.state_id != 5 && (state.x - PLAT_X[p] - PLAT_COLL_OFF_X).abs() <= PLAT_HALF_W + 4.0 {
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
        if pl.state_id != 5 && (state.x - px).abs() <= PLAT_HALF_W {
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
            if (state.x - px).abs() <= PLAT_HALF_W {
                let prev_top = pl.prev_y + PLAT_TOP_OFF;
                let cur_top = pl.y + PLAT_TOP_OFF;
                if prev_player_y >= prev_top - 16.0 && state.y <= cur_top {
                    state.ground_y = cur_top;
                    state.devil.grounded_plat = p as i8;
                    return true;
                }
            }
        }
    }

    sync_grounded_platform(state);

    // 2. Caida al pozo de lava (LevelPit.cs @ y = -560): 1 de dano + gran impulso hacia arriba
    if state.y <= -560.0 {
        if state.invuln_timer <= 0.0 && !state.level_won {
            state.sfx_flags |= SFX_HIT | SFX_DAMAGE_CRACK;
            state.hp -= 1;
            crate::vfx::trigger_shake(state, 18.0, 0.55);
            if state.hp <= 0 {
                state.invuln_timer = 0.0;
                state.hit_stun_timer = 0.0;
                state.is_shooting = false;
                state.parry_timer = 0.0;
                state.sfx_flags |= SFX_PLAYER_DEATH;
                state.anim_id = 41;
                state.anim_time = 0.0;
                state.death_timer = 0.0;
                let dmg_dealt = (DEVIL_NORMAL_HP - state.enemy.hp).max(0.0);
                state.death_progress = (dmg_dealt / DEVIL_NORMAL_HP).clamp(0.0, 1.0);
                state.death_secret = false;
                return false;
            }
            state.invuln_timer = INVINCIBLE_TIME;
        }
        // OnPitKnockUp: impulsa alto para poder volver a una plataforma viva
        state.y = -555.0;
        state.hit_stun_timer = 0.0;
        state.y_norm = -1.22;
        state.jump_holding = false;
        state.air_dash_used = false;
        state.parry_ready = true;
        state.ex_air_able = true;
        state.sfx_flags |= SFX_JUMP;
    }

    false
}
