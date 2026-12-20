// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

// ======================= FASES 2, 3 Y 4 SUBTERRANEAS =======================

pub(super) fn spawn_p3_hazard(state: &mut GameState, h: DevilP3Hazard) {
    for slot in &mut state.devil.hazards {
        if !slot.active {
            *slot = h;
            return;
        }
    }
}

/// DevilLevelGiantHead.StartHands: SetTrigger("OnTransA") y hands_cr, que espera (`waitingForTransform`) a que la
/// cabeza vuelva a State.Idle (fin del `hesitate` de eye_cr, que sigue corriendo) y a que ninguna plataforma suba.
/// `sub_phase = 1` marca esa espera; `begin_hands` hace el resto de hands_cr.
pub fn start_phase3_hands(state: &mut GameState) {
    state.devil.boss_state = DEVIL_STATE_P3_HANDS;
    state.devil.sub_phase = 1;
    state.devil.state_timer = 0.0;
    state.devil.p3_head_x = -35.0;
    state.devil.p3_head_anim = P3_HEAD_TRANS_A;
    state.enemy.anim_time = 0.0;
    state.enemy.phase = 2; // Retrato y frase de Fase 3
    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_HURT_TRANS;
}

/// hands_cr tras la espera: HandsPhaseExit.Lower, StartSwoopers, manos y spawn_hand_cr.
pub(super) fn begin_hands(state: &mut GameState) {
    state.devil.sub_phase = 0;
    // Hundir plataformas exteriores 0 (-697) y 4 (+640): quedan 3 plataformas!
    for &pidx in &[0usize, 4usize] {
        if state.devil.plats[pidx].state_id != 5 {
            state.devil.plats[pidx].state_id = 4;
            state.devil.plats[pidx].timer = 0.0;
        }
    }

    // Iniciar aparicion escalonada de las dos manos gigantes (initialSpawnDelay = 1.0..2.0s)
    let d0 = rand_float(&mut state.rng, 1.0, 2.0);
    let d1 = d0 + rand_float(&mut state.rng, 1.0, 2.0);
    state.devil.hands[0] = DevilHand {
        x: hands::LEFT_HAND_OFF_X,
        hand_y: hands::DEMON_TOP_Y,
        demon_y: hands::DEMON_TOP_Y + hands::FAT_LOCAL_OFF_Y,
        hp: 42.0,
        hit_flash: 0.0,
        timer: d0,
        anim_time: 0.0,
        state_id: 5, // esperando spawn inicial
        hand_anim: P3_HAND_LOOP,
        demon_anim: P3_FAT_IDLE,
        dir_up: false,
    };
    state.devil.hands[1] = DevilHand {
        x: hands::RIGHT_HAND_OFF_X,
        hand_y: hands::DEMON_TOP_Y,
        demon_y: hands::DEMON_TOP_Y + hands::FAT_LOCAL_OFF_Y,
        hp: 42.0,
        hit_flash: 0.0,
        timer: d1,
        anim_time: 0.0,
        state_id: 5,
        hand_anim: P3_HAND_LOOP,
        demon_anim: P3_FAT_IDLE,
        dir_up: false,
    };
    state.devil.hand_shot_timer = 3.2;
    // swoopers.initialSpawnDelay (Normal: MinMax(2, 3))
    state.devil.swoop_spawn_timer = rand_float(&mut state.rng, 2.0, 3.0);
    #[cfg(test)]
    if let Some(d) = super::sync::swoop_delay((2.0, 3.0)) {
        state.devil.swoop_spawn_timer = d;
    }
    state.devil.swoop_atk_timer = rand_float(&mut state.rng, 2.0, 2.9);
}

pub fn start_phase4_tears(state: &mut GameState) {
    state.devil.boss_state = DEVIL_STATE_P4_TEARS;
    state.devil.sub_phase = 0;
    state.devil.state_timer = 0.0;
    state.devil.p3_head_x = -35.0;
    state.devil.p3_head_anim = P3_HEAD_TRANS_B;
    state.enemy.anim_time = 0.0;
    state.enemy.phase = 3;
    state.devil.whince_active = false;
    state.devil._dpad1 = 0;
    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_HURT_TRANS;

    // DevilLevelGiantHead.tears_cr espera a que todas las plataformas vuelvan a State.Idle (raise_cr = 1|2|3) antes de Lower().
    if !state.devil.plats.iter().any(|pl| matches!(pl.state_id, 1 | 2 | 3)) {
        // Hundir plataformas 1 (-372) y 3 (+350) (y 0,4 si seguian vivas): queda SOLO la central (2: x=7)!
        for pidx in [0usize, 1, 3, 4] {
            if state.devil.plats[pidx].state_id < 4 {
                state.devil.plats[pidx].state_id = 4;
                state.devil.plats[pidx].timer = 0.0;
            }
        }
        state.devil.sub_phase = 1;
    }

    // Matar manos y swoopers activos igual que DevilLevelGiantHead.tears_cr
    for h_idx in 0..MAX_DEVIL_HANDS {
        let h = state.devil.hands[h_idx];
        if h.state_id != 0 && h.state_id != 5 {
            state.devil.hands[h_idx].state_id = 4;
            state.devil.hands[h_idx].demon_anim = P3_FAT_DEATH;
            state.devil.hands[h_idx].timer = 0.0;
            state.devil.hands[h_idx].anim_time = 0.0;
        } else {
            state.devil.hands[h_idx].state_id = 0;
        }
    }
    for s_idx in 0..MAX_DEVIL_SWOOPERS {
        let sw = state.devil.swoopers[s_idx];
        if sw.active {
            crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, sw.x, sw.y, 0.0, 0.0, 0.0, 0.0, 1);
            state.devil.swoopers[s_idx].active = false;
        }
    }
    state.devil.tear_timer = 2.0;
}

pub(super) fn on_final_knockout(state: &mut GameState) {
    state.enemy.hp = 0.0;
    state.level_won = true;
    state.is_shooting = false;
    state.sfx_flags |= SFX_KNOCKOUT;
    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_DEAD_LOOP;
    state.devil.p3_head_anim = P3_HEAD_DEAD;
    state.devil.p3_head_x = -35.0;
    state.enemy.anim_time = 0.0;
    state.devil.p3_explo_timer = 0.15;
    for h in &mut state.devil.hazards {
        if h.kind != HAZ_TEAR && h.kind != HAZ_CHIP_PIECE {
            h.active = false;
        }
    }
    for sw in &mut state.devil.swoopers {
        sw.active = false;
    }
    for hd in &mut state.devil.hands {
        hd.state_id = 0;
    }
}

pub fn step_devil_win_explosions(state: &mut GameState, dt: f32) {
    state.enemy.anim_time += dt;
    for h in &mut state.devil.hazards {
        if !h.active {
            continue;
        }
        h.anim_time += dt;
        match h.kind {
            HAZ_TEAR => {
                h.y -= 465.0 * dt;
                if h.y < -620.0 {
                    h.active = false;
                }
            }
            HAZ_CHIP_PIECE => {
                h.vy -= 1450.0 * dt;
                h.x += h.vx * dt;
                h.y += h.vy * dt;
                if h.y < -600.0 || h.anim_time > 1.2 {
                    h.active = false;
                }
            }
            _ => {
                h.active = false;
            }
        }
    }
    state.devil.p3_explo_timer -= dt;
    if state.devil.p3_explo_timer <= 0.0 && state.win_timer < 4.5 {
        state.devil.p3_explo_timer = 0.22;
        let rx = rand_float(&mut state.vfx_rng, -240.0, 200.0);
        let ry = rand_float(&mut state.vfx_rng, -90.0, 220.0);
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, rx, ry, 0.0, 0.0, 0.0, 0.0, 1);
        state.sfx_flags |= SFX_BOSS_EXPLO;
    }
}
