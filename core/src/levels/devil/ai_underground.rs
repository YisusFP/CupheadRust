// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;
#[path = "tear_roots.rs"]
#[rustfmt::skip]
mod tear_roots;

pub(super) fn update_underground(state: &mut GameState, dt: f32, phase_pending: bool) {
    update_p3_chips_and_hazards(state, dt);
    update_hands_and_swoopers(state, dt);

    match state.devil.boss_state {
        DEVIL_STATE_P2_GIANT => {
            match state.devil.sub_phase {
                0 => {
                    // eye_cr: el codigo pide el ataque (trigger) y espera `hesitate` desde ese momento;
                    // la cabeza lo empieza al terminar su vuelta de Idle (Has Exit Time), ver sub 3/4.
                    state.devil.p3_head_anim = P3_HEAD_IDLE;
                    state.devil.p3_head_x = -35.0;
                    state.devil.hesitate_timer -= dt;
                    if !phase_pending && state.devil.hesitate_timer <= 0.0 {
                        state.devil.p3_pattern_idx =
                            (state.devil.p3_pattern_idx + 1) % (GIANT_HEAD_PATTERNS.len() as u8);
                        #[allow(unused_mut)]
                        let mut pat =
                            GIANT_HEAD_PATTERNS[(state.devil.p3_pattern_idx as usize) % GIANT_HEAD_PATTERNS.len()];
                        #[cfg(test)]
                        if let Some(k) = super::sync::head_attack() {
                            pat = k;
                        }
                        let range = if pat == 0 { (6.5, 8.0) } else { (5.0, 6.5) };
                        #[allow(unused_mut)]
                        let mut hes = rand_float(&mut state.rng, range.0, range.1);
                        #[cfg(test)]
                        if let Some(h) = super::sync::head_hesitate(range) {
                            hes = h;
                        }
                        state.devil.hesitate_timer = hes;
                        // bomb_on_left ya se sorteo al acabar el ataque anterior
                        state.devil.sub_phase = if pat == 0 { 3 } else { 4 };
                    }
                }
                3 | 4 => {
                    state.devil.hesitate_timer -= dt;
                    if idle_loop_ended(state.enemy.anim_time, dt, P3_IDLE_LOOP) {
                        state.devil.state_timer = 0.0;
                        state.enemy.anim_time = 0.0;
                        if state.devil.sub_phase == 3 {
                            // BombEye
                            #[cfg(test)]
                            if let Some(l) = super::sync::head_bomb_left() {
                                state.devil.bomb_on_left = l;
                            }
                            state.devil.sub_phase = 1;
                            state.devil.p3_head_anim =
                                if state.devil.bomb_on_left { P3_HEAD_BOMB_L } else { P3_HEAD_BOMB_R };
                            state.devil.sfx_p3_flags |= DEVIL_P3_SFX_BOMB_ATK;
                        } else {
                            // SkullEye
                            state.devil.sub_phase = 2;
                            state.devil.p3_head_anim = P3_HEAD_SPIRAL;
                            state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SPIRAL_ATK;
                        }
                    }
                }
                1 => {
                    // BombEye: SpawnBomb en 1.50s (izq) o 1.625s (der), Offset() vuelve en 67/24=2.7917s, fin anim 70/24=2.9167s
                    let prev = state.devil.state_timer;
                    state.devil.state_timer += dt;
                    state.devil.hesitate_timer -= dt;
                    let spawn_t = if state.devil.bomb_on_left { 1.50 } else { 1.625 };
                    if !state.devil.bomb_on_left {
                        if prev < 2.0 / 24.0 && state.devil.state_timer >= 2.0 / 24.0 {
                            state.devil.p3_head_x = 25.0;
                        } else if prev < 67.0 / 24.0 && state.devil.state_timer >= 67.0 / 24.0 {
                            state.devil.p3_head_x = -35.0;
                        }
                    }
                    if prev < spawn_t && state.devil.state_timer >= spawn_t {
                        let bx = if state.devil.bomb_on_left { -25.0 } else { -45.0 };
                        let come_dir = if state.devil.bomb_on_left { 1.0 } else { -1.0 };
                        let flip_x = rand_bool(&mut state.rng);
                        let dir_y = if rand_bool(&mut state.rng) { -1.0 } else { 1.0 };
                        state.devil.sfx_p3_flags |= DEVIL_P3_SFX_BOMB_APPEAR;
                        spawn_p3_hazard(
                            state,
                            DevilP3Hazard {
                                x: bx,
                                y: 1.0,
                                vx: come_dir,
                                vy: dir_y,
                                origin_x: bx,
                                origin_y: 1.0,
                                timer: 0.0,
                                anim_time: 0.0,
                                active: true,
                                parryable: true, // Bat-Bomb rosa parreable!
                                kind: HAZ_BOMB,
                                sub_state: if flip_x { 0x02 } else { 0x00 },
                            },
                        );
                    }
                    if state.devil.state_timer >= 70.0 / 24.0 && state.devil.p3_head_anim != P3_HEAD_IDLE {
                        state.devil.p3_head_anim = P3_HEAD_IDLE;
                        state.devil.p3_head_x = -35.0;
                        state.enemy.anim_time = 0.0;
                        state.devil.bomb_on_left = rand_bool(&mut state.rng); // lado de la proxima bomba (se carga antes)
                    }
                    if state.devil.hesitate_timer <= 0.0 {
                        state.devil.sub_phase = 0;
                        state.devil.hesitate_timer = 0.0;
                    }
                }
                _ => {
                    // SkullEye (Golden Axe): SpawnSpiral en 0.8333s, fin anim en 2.333s
                    let prev = state.devil.state_timer;
                    state.devil.state_timer += dt;
                    state.devil.hesitate_timer -= dt;
                    if prev < 0.8333 && state.devil.state_timer >= 0.8333 {
                        spawn_p3_hazard(
                            state,
                            DevilP3Hazard {
                                x: -9.0,
                                y: 77.0,
                                vx: 0.0,
                                vy: 0.0,
                                origin_x: 0.0,
                                origin_y: 1.0,
                                timer: 0.0,
                                anim_time: 0.0,
                                active: true,
                                parryable: false,
                                kind: HAZ_AXE,
                                sub_state: 0,
                            },
                        );
                    }
                    if state.devil.state_timer >= 2.333 && state.devil.p3_head_anim != P3_HEAD_IDLE {
                        state.devil.p3_head_anim = P3_HEAD_IDLE;
                        state.enemy.anim_time = 0.0;
                        state.devil.bomb_on_left = rand_bool(&mut state.rng);
                    }
                    if state.devil.hesitate_timer <= 0.0 {
                        state.devil.sub_phase = 0;
                        state.devil.hesitate_timer = 0.0;
                    }
                }
            }
        }
        DEVIL_STATE_P3_HANDS => {
            state.devil.state_timer += dt;
            if state.devil.sub_phase == 1 {
                // hands_cr: while (state != Idle) y while (alguna plataforma Raising)
                state.devil.hesitate_timer -= dt;
                let raising = state.devil.plats.iter().any(|p| p.state_id == 1);
                if state.devil.hesitate_timer <= 0.0 && !raising {
                    state.devil.hesitate_timer = 0.0;
                    begin_hands(state);
                }
            }
            if state.devil.whince_active {
                let total = (state.devil._dpad1 >> 3) & 0x07;
                let end_w = if total > 0 { 25.0 / 24.0 + 0.4 * (total as f32) + 1.50 } else { 3.80 };
                let end_all = end_w + 19.0 / 24.0;
                if state.devil.p3_head_anim == P3_HEAD_WHINCE_S && state.devil.state_timer >= 25.0 / 24.0 {
                    state.devil.p3_head_anim = P3_HEAD_WHINCE;
                    state.enemy.anim_time = 0.0;
                } else if state.devil.p3_head_anim == P3_HEAD_WHINCE
                    && (state.devil._dpad1 & 0x07) == 0
                    && state.devil.state_timer >= end_w
                {
                    state.devil.p3_head_anim = P3_HEAD_WHINCE_E;
                    state.enemy.anim_time = 0.0;
                    // IsWhincing = false: aqui empieza a correr el `delay` ya sorteado (spawnDelay, 6..8 s)
                    #[cfg(test)]
                    if let Some(d) = super::sync::swoop_delay((6.0, 8.0)) {
                        state.devil.swoop_spawn_timer = d;
                    }
                } else if state.devil.p3_head_anim == P3_HEAD_WHINCE_E && state.devil.state_timer >= end_all {
                    state.devil.whince_active = false;
                    state.devil._dpad1 = 0;
                    state.devil.p3_head_anim = P3_HEAD_GRIMACE;
                    state.enemy.anim_time = 0.0;
                }
            } else if state.devil.p3_head_anim == P3_HEAD_TRANS_A && state.devil.state_timer >= 49.0 / 24.0 {
                state.devil.p3_head_anim = P3_HEAD_GRIMACE;
                state.enemy.anim_time = 0.0;
            }
        }
        _ => {
            // DEVIL_STATE_P4_TEARS: hurt_trans_b (46/24s) -> cry_start (65/24s) -> cry_idle + lagrimas rosas cada 1.0s!
            if state.devil.sub_phase == 0 && !state.devil.plats.iter().any(|pl| matches!(pl.state_id, 1 | 2 | 3)) {
                for pidx in [0usize, 1, 3, 4] {
                    if state.devil.plats[pidx].state_id < 4 {
                        state.devil.plats[pidx].state_id = 4;
                        state.devil.plats[pidx].timer = 0.0;
                    }
                }
                state.devil.sub_phase = 1;
            }
            state.devil.state_timer += dt;
            if state.devil.p3_head_anim == P3_HEAD_TRANS_B && state.devil.state_timer >= 46.0 / 24.0 {
                state.devil.p3_head_anim = P3_HEAD_CRY_START;
                state.enemy.anim_time = 0.0;
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_CRY;
            } else if state.devil.p3_head_anim == P3_HEAD_CRY_START && state.enemy.anim_time >= 65.0 / 24.0 {
                state.devil.p3_head_anim = P3_HEAD_CRY;
                state.enemy.anim_time = 0.0;
                state.devil.tear_timer = 4.0 / 60.0;
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_CRY;
            } else if state.devil.p3_head_anim == P3_HEAD_CRY && idle_loop_ended(state.enemy.anim_time, dt, 65.0 / 24.0)
            {
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_CRY;
            }

            // Las lagrimas empiezan justo al entrar en cry_idle (Steam 233025 f4984 -> f4988)
            if state.devil.p3_head_anim != P3_HEAD_CRY || phase_pending {
                return;
            }
            if state.enemy.anim_time == 0.0 {
                return;
            }
            state.devil.tear_timer -= dt;
            if state.devil.tear_timer <= 0.00001 {
                state.devil.tear_timer += 1.0; // Normal Tears(465f, 1f)
                let from_left = state.devil.tear_left_next;
                state.devil.tear_left_next = !from_left;
                // Tear_Left/Right_Root los anima el clip del llanto: la lagrima nace donde estan en ese instante.
                let (lx, ly) = tear_root(state.enemy.anim_time, from_left);
                let (tx, ty) = (state.devil.p3_head_x + lx, 1.0 + ly);
                let var = (next_rand(&mut state.rng) % 6) as u8;
                spawn_p3_hazard(
                    state,
                    DevilP3Hazard {
                        x: tx,
                        y: ty,
                        vx: 0.0,
                        vy: -465.0,
                        origin_x: 0.0,
                        origin_y: 0.0,
                        timer: 0.0,
                        anim_time: 0.0,
                        active: true,
                        parryable: true, // Lagrimas rosas parreables!
                        kind: HAZ_TEAR,
                        sub_state: var,
                    },
                );
            }
        }
    }
}

// One 65/24 s loop is 325 half-ticks. Never round it up to 163 full ticks.
fn tear_root(time: f32, left: bool) -> (f32, f32) {
    let half = (((time.max(0.0) * 60.0 + 0.5) as u32) % 325 * 2) % 325;
    let i = (half / 2) as usize;
    let eye = |idx: usize| {
        let row = tear_roots::TEAR_ROOT_ROWS[idx];
        if left { (row.0, row.1) } else { (row.2, row.3) }
    };
    let a = eye(i);
    if half % 2 == 0 { return a; }
    let b = eye(i + 1);
    ((a.0 + b.0) * 0.5, (a.1 + b.1) * 0.5)
}

#[test]
fn tear_roots_repeat_after_two_exact_animation_loops() {
    for tick in 0..325 {
        for left in [true, false] {
            assert_eq!(tear_root(tick as f32 / 60.0, left),
                       tear_root((tick + 325) as f32 / 60.0, left));
        }
    }
}
