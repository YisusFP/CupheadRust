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
                        let pat =
                            GIANT_HEAD_PATTERNS[(state.devil.p3_pattern_idx as usize) % GIANT_HEAD_PATTERNS.len()];
                        state.devil.p3_pattern_idx =
                            (state.devil.p3_pattern_idx + 1) % (GIANT_HEAD_PATTERNS.len() as u8);
                        if pat == 0 {
                            state.devil.sub_phase = 3; // bomb_on_left ya se sorteo al acabar el ataque anterior
                            state.devil.hesitate_timer = rand_float(&mut state.rng, 6.5, 8.0);
                        } else {
                            state.devil.sub_phase = 4;
                            state.devil.hesitate_timer = rand_float(&mut state.rng, 5.0, 6.5);
                        }
                    }
                }
                3 | 4 => {
                    state.devil.hesitate_timer -= dt;
                    if idle_loop_ended(state.enemy.anim_time, dt, P3_IDLE_LOOP) {
                        state.devil.state_timer = 0.0;
                        state.enemy.anim_time = 0.0;
                        if state.devil.sub_phase == 3 {
                            // BombEye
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
                    // BombEye: SpawnBomb en 1.50s (izq) o 1.625s (der), fin anim en 2.917s
                    let prev = state.devil.state_timer;
                    state.devil.state_timer += dt;
                    state.devil.hesitate_timer -= dt;
                    let spawn_t = if state.devil.bomb_on_left { 1.50 } else { 1.625 };
                    if !state.devil.bomb_on_left {
                        if prev < 0.0833 && state.devil.state_timer >= 0.0833 {
                            state.devil.p3_head_x = 25.0;
                        } else if prev < 2.79 && state.devil.state_timer >= 2.79 {
                            state.devil.p3_head_x = -35.0;
                        }
                    }
                    if prev < spawn_t && state.devil.state_timer >= spawn_t {
                        let bx = if state.devil.bomb_on_left { -215.0 } else { 195.0 };
                        let dir_x = if state.devil.bomb_on_left { 1.0 } else { -1.0 };
                        let dir_y = if rand_bool(&mut state.rng) { 1.0 } else { -1.0 };
                        state.devil.sfx_p3_flags |= DEVIL_P3_SFX_BOMB_APPEAR;
                        spawn_p3_hazard(
                            state,
                            DevilP3Hazard {
                                x: bx,
                                y: 15.0,
                                vx: dir_x,
                                vy: dir_y,
                                origin_x: bx,
                                origin_y: 15.0,
                                timer: 0.0,
                                anim_time: 0.0,
                                active: true,
                                parryable: true, // Bat-Bomb rosa parreable!
                                kind: HAZ_BOMB,
                                sub_state: 0,
                            },
                        );
                    }
                    if state.devil.state_timer >= 2.917 && state.devil.p3_head_anim != P3_HEAD_IDLE {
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
            if state.devil.whince_active {
                if state.devil.p3_head_anim == P3_HEAD_WHINCE_S && state.devil.state_timer >= 1.05 {
                    state.devil.p3_head_anim = P3_HEAD_WHINCE;
                    state.enemy.anim_time = 0.0;
                } else if state.devil.p3_head_anim == P3_HEAD_WHINCE && state.devil.state_timer >= 2.30 {
                    state.devil.p3_head_anim = P3_HEAD_WHINCE_E;
                    state.enemy.anim_time = 0.0;
                } else if state.devil.p3_head_anim == P3_HEAD_WHINCE_E && state.devil.state_timer >= 3.10 {
                    state.devil.whince_active = false;
                    state.devil.p3_head_anim = P3_HEAD_GRIMACE;
                    state.enemy.anim_time = 0.0;
                }
            } else if state.devil.p3_head_anim == P3_HEAD_TRANS_A && state.devil.state_timer >= 2.08 {
                state.devil.p3_head_anim = P3_HEAD_GRIMACE;
                state.enemy.anim_time = 0.0;
            }
        }
        _ => {
            // DEVIL_STATE_P4_TEARS: hurt_trans_b (1.92s) -> cry_start (2.75s) -> cry_idle + lagrimas rosas cada 1.0s!
            state.devil.state_timer += dt;
            if state.devil.p3_head_anim == P3_HEAD_TRANS_B && state.devil.state_timer >= 1.92 {
                state.devil.p3_head_anim = P3_HEAD_CRY_START;
                state.enemy.anim_time = 0.0;
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_CRY;
            } else if state.devil.p3_head_anim == P3_HEAD_CRY_START && state.enemy.anim_time >= 2.70 {
                state.devil.p3_head_anim = P3_HEAD_CRY;
                state.enemy.anim_time = 0.0;
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_CRY;
            }

            // The countdown begins with the crying animation, after the transformation.
            if state.devil.p3_head_anim == P3_HEAD_TRANS_B || phase_pending {
                return;
            }
            state.devil.tear_timer -= dt;
            if state.devil.tear_timer <= 0.0 {
                state.devil.tear_timer = 1.0; // Normal Tears(465f, 1f)
                let from_left = state.devil.tear_left_next;
                state.devil.tear_left_next = !from_left;
                // Tear_Left/Right_Root los anima el clip del llanto: la lagrima nace donde estan en ese instante.
                let (tx, ty) = if state.devil.p3_head_anim == P3_HEAD_CRY {
                    let n = tear_roots::TEAR_ROOT_ROWS.len();
                    let row = tear_roots::TEAR_ROOT_ROWS[(state.enemy.anim_time.max(0.0) * 60.0) as usize % n];
                    let (lx, ly) = if from_left { (row.0, row.1) } else { (row.2, row.3) };
                    (state.devil.p3_head_x + lx, 1.0 + ly)
                } else if from_left {
                    (-159.0, 199.0)
                } else {
                    (95.0, 187.0)
                };
                let var = (next_rand(&mut state.rng) % 2) as u8;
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
