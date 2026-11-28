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

pub fn start_underground_transition(state: &mut GameState) {
    if state.devil.boss_state >= DEVIL_STATE_P2_TRANS {
        return;
    }
    state.devil.boss_state = DEVIL_STATE_P2_TRANS;
    state.devil.sub_phase = 0;
    state.devil.trans_timer = 0.0;
    state.devil.hole_open = false;
    state.devil.go_sign_on = false;
    state.devil.plunging_hole = false;
    state.devil.sfx_flags |= DEVIL_SFX_TRANS_STING;
    state.enemy.phase = 1; // Retrato y frase de Fase 2 en Death Card
    state.devil.p3_head_anim = P3_HEAD_INTRO;
    state.enemy.anim_time = 0.0;
    for b in &mut state.bullets {
        b.active = false;
    }
    for ex in &mut state.ex_bullets {
        ex.active = false;
    }
}

pub fn step_player_transition(state: &mut GameState, dt: f32) {
    const REVEAL_TIME: f32 = 1.1;
    const HEAD_INTRO_DURATION: f32 = 28.0 / 12.0; // DEVIL_P3_HEAD_INTRO
    let prev = state.devil.trans_timer;
    state.devil.trans_timer += dt;
    let t = state.devil.trans_timer;

    // 0.0..2.2s: scroll vertical hacia el infierno subterraneo + zoom 1.0 -> 0.811
    let u = (t / 2.2).clamp(0.0, 1.0);
    state.devil.cam_zoom = 1.0 + (0.811 - 1.0) * ease_in_out_sine(0.0, 1.0, u);
    state.devil.cam_y_off = sinf(u * core::f32::consts::PI) * 90.0;

    if prev < REVEAL_TIME && t >= REVEAL_TIME {
        state.devil.underground = true;
        state.devil.bgm_p3_started = true;
        state.enemy.anim_time = 0.0;
        // Phase2P1Spawn = (-363, -254) cayendo sobre Plataforma 1 (-372, top = -310.8)
        state.x = -363.0;
        state.y = 220.0;
        state.facing = 1;
        state.grounded = false;
        state.devil.grounded_plat = -1;
    }

    if state.devil.underground {
        let top1 = state.devil.plats[1].y + PLAT_TOP_OFF;
        if state.y > top1 {
            state.y = (state.y - 780.0 * dt).max(top1);
        }
        state.ground_y = top1;
        if state.y <= top1 {
            state.y = top1;
            state.y_norm = 0.0;
            state.grounded = true;
            state.devil.grounded_plat = 1;
        }
    }

    if t >= 2.35 && state.enemy.anim_time >= HEAD_INTRO_DURATION {
        state.devil.cam_zoom = 0.811;
        state.devil.cam_y_off = 0.0;
        state.devil.boss_state = DEVIL_STATE_P2_GIANT;
        state.devil.sub_phase = 0;
        state.devil.p3_head_anim = P3_HEAD_IDLE;
        state.enemy.anim_time = 0.0;
        state.devil.hesitate_timer = 1.2;
        state.devil.sfx_p3_flags |= DEVIL_P3_SFX_INTRO_END;
    }
}

pub fn step_devil_platforms(state: &mut GameState, dt: f32) {
    // 1. Actualizar movimiento de cada plataforma activa (DevilLevelPlatform.cs)
    for (p, &base_y) in PLAT_BASE_Y.iter().enumerate() {
        let mut pl = state.devil.plats[p];
        pl.prev_y = pl.y;
        match pl.state_id {
            1 => {
                // RaisingUp: 115 px @ 185 px/s = 0.6216s easeInOutSine
                const MOVE_T: f32 = 115.0 / 185.0;
                pl.timer += dt;
                pl.y = ease_in_out_sine(base_y, base_y + 115.0, pl.timer / MOVE_T);
                if pl.timer >= MOVE_T {
                    pl.y = base_y + 115.0;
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
                // Regresando a baseY
                const MOVE_T: f32 = 115.0 / 185.0;
                pl.timer += dt;
                pl.y = ease_in_out_sine(base_y + 115.0, base_y, pl.timer / MOVE_T);
                if pl.timer >= MOVE_T {
                    pl.y = base_y;
                    pl.timer = 0.0;
                    pl.state_id = 0;
                }
            }
            4 => {
                const SINK_T: f32 = 300.0 / 200.0;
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

    // 2. Selector de proxima plataforma que sube (riseDuringTearPhase = false en Fase 4)
    if matches!(state.devil.boss_state, DEVIL_STATE_P2_GIANT | DEVIL_STATE_P3_HANDS)
        && !phase_change_requested(state)
    {
        state.devil.plat_timer -= dt;
        if state.devil.plat_timer <= 0.0 {
            for _ in 0..PLAT_RISE_SEQ.len() {
                state.devil.plat_seq_idx = ((state.devil.plat_seq_idx as usize + 1) % PLAT_RISE_SEQ.len()) as u8;
                let pidx = PLAT_RISE_SEQ[state.devil.plat_seq_idx as usize] as usize;
                if state.devil.plats[pidx].state_id == 0 {
                    state.devil.plats[pidx].state_id = 1;
                    state.devil.plats[pidx].timer = 0.0;
                    break;
                }
            }
            state.devil.plat_timer = rand_float(&mut state.rng, 2.0, 3.5);
        }
    }
}

pub fn sync_grounded_platform(state: &mut GameState) {
    if state.grounded {
        let gp = state.devil.grounded_plat;
        if gp >= 0 && (gp as usize) < MAX_DEVIL_PLATS {
            let p = gp as usize;
            let pl = state.devil.plats[p];
            if pl.state_id != 5 && (state.x - PLAT_X[p]).abs() <= PLAT_HALF_W + 4.0 {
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
    for (p, &px) in PLAT_X.iter().enumerate() {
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
        for (p, &px) in PLAT_X.iter().enumerate() {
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
