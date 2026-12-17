//! MausoleumLevel: un cuadro de la Mausoleum (olas de fantasmas, urna, dialogo y salida).
use super::*;

pub fn update(state: &mut GameState, dt: f32) {
    if state.hp <= 0 {
        return;
    }
    let mut just_won = false;
    let mut wave_progress = 0.0f32;
    let mut urn_failed = false;
    {
        let g = game(state);
        g.sfx = 0;
        if g.urn_hit {
            return;
        }
        g.help_sign_t += dt;
        if !g.won && !g.no_chalice {
            g.urn_shake_t += dt;
            if g.urn_shake_t >= 2.0 {
                g.urn_shake_t -= 2.0;
                g.urn_shake_kind = (rand_int(&mut g.rng, 1, 4) as u8).clamp(1, 3);
                g.sfx |= MAUS_SFX_JAR_SHAKE;
            }
        }
        if g.won {
            g.chalice_t += dt;
            match g.chalice_state {
                CHALICE_STATE_SPARKLE => {
                    if g.chalice_t >= CHALICE_SPARKLE_TIME {
                        g.chalice_t = 0.0;
                        g.chalice_state = CHALICE_STATE_LID_POP;
                        g.sfx |= MAUS_SFX_LID_POP;
                    }
                }
                CHALICE_STATE_LID_POP => {
                    if g.chalice_t >= CHALICE_POP_TIME {
                        g.chalice_t = 0.0;
                        g.chalice_state = CHALICE_STATE_ARC;
                        g.chalice_x = URN_POS.0;
                        g.chalice_y = URN_POS.1;
                        g.sfx |= MAUS_SFX_JAR_TRAVEL;
                    }
                }
                CHALICE_STATE_ARC => {
                    let val = (g.chalice_t / CHALICE_TRAVEL_TIME).clamp(0.0, 1.0);
                    let x_ease = ease_in_out_sine(val);
                    let arc_add = if g.chalice_t < CHALICE_TRAVEL_TIME * 0.5 {
                        CHALICE_ARC_HEIGHT * (1.0 - ease_in_out_sine(1.0 - val * 2.0))
                    } else {
                        CHALICE_ARC_HEIGHT * (1.0 - ease_in_out_sine(val * 2.0 - 1.0))
                    };
                    g.chalice_x = URN_POS.0 + 400.0 * x_ease;
                    g.chalice_y = URN_POS.1 + arc_add;
                    if g.chalice_t >= CHALICE_TRAVEL_TIME {
                        g.chalice_t = 0.0;
                        g.chalice_x = URN_POS.0 + 400.0;
                        g.chalice_y = URN_POS.1;
                        g.chalice_state = CHALICE_STATE_DIALOGUE;
                        g.chalice_page = 0;
                        g.sfx |= MAUS_SFX_QUEEN_APPEAR;
                    }
                }
                CHALICE_STATE_MAGIC_BURST => {
                    if g.chalice_t >= CHALICE_MAGIC_TIME {
                        g.chalice_t = 0.0;
                        g.chalice_state = CHALICE_STATE_DIALOGUE;
                        g.chalice_page = 5;
                    }
                }
                CHALICE_STATE_NO_CHALICE => {
                    if g.chalice_t >= CHALICE_NO_CHALICE_WAIT {
                        g.chalice_state = CHALICE_STATE_DONE;
                        just_won = true;
                    }
                }
                CHALICE_STATE_DONE => {
                    just_won = true;
                }
                _ => {}
            }
            if !just_won {
                return;
            }
        } else {
            // Mover fantasmas y chequear distancia a la urna (check_dist_cr)
            let mut alive_count = 0usize;
            for gh in &mut g.ghosts {
                if !gh.active {
                    continue;
                }
                alive_count += 1;
                gh.anim_t += dt;
                if gh.kind == KIND_SINE {
                    gh.sine_angle += SINE_WAVE_SPEED * dt;
                    let wave_mul = sinf(gh.sine_angle + SINE_WAVE_AMOUNT) * (SINE_WAVE_AMOUNT * 0.5);
                    gh.x += gh.norm_x * wave_mul + gh.vx * dt;
                    gh.y += gh.norm_y * wave_mul + gh.vy * dt;
                } else {
                    gh.x += gh.vx * dt;
                    gh.y += gh.vy * dt;
                }
                let dx = gh.x - URN_POS.0;
                let dy = gh.y - URN_POS.1;
                if dx * dx + dy * dy <= DIST_TO_DIE * DIST_TO_DIE {
                    urn_failed = true;
                }
            }

            if urn_failed {
                g.urn_hit = true;
                g.sfx |= MAUS_SFX_JAR_BURST;
                wave_progress = (g.wave as f32 / 3.0).clamp(0.0, 1.0);
            } else if g.repeat_rem > 0 {
                g.repeat_t -= dt;
                if g.repeat_t <= 0.0 {
                    spawn_ghost(g, g.repeat_kind, g.repeat_counts);
                    g.repeat_rem -= 1;
                    g.repeat_t = if g.repeat_kind == KIND_SINE { SINE_MULTI_DELAY } else { REG_MULTI_DELAY };
                }
            } else if g.spawn_counter < GHOST_COUNT {
                g.delay_t -= dt;
                if g.delay_t <= 0.0 {
                    let t_str = type_list(g);
                    let group = t_str.split(',').nth(g.type_idx as usize).unwrap_or("R");
                    let mut extra = 0.0f32;
                    let mut triggered_repeat = false;
                    for (si, tok) in group.split('-').enumerate() {
                        let kind = if tok.starts_with('S') { KIND_SINE } else { KIND_REGULAR };
                        let rep: u8 = tok.get(1..).and_then(|s| s.parse().ok()).unwrap_or(0);
                        spawn_ghost(g, kind, si == 0);
                        if rep > 1 && si == 0 {
                            g.repeat_rem = rep - 1;
                            g.repeat_kind = kind;
                            g.repeat_counts = true;
                            g.repeat_t = if kind == KIND_SINE { SINE_MULTI_DELAY } else { REG_MULTI_DELAY };
                            triggered_repeat = true;
                        }
                        extra += if kind == KIND_SINE { SINE_ADD_DELAY } else { REG_ADD_DELAY };
                    }
                    let d_str = delay_list(g);
                    let base_d = d_str.split(',').nth(g.delay_idx as usize).map(parse_f32_simple).unwrap_or(1.2);
                    g.delay_t = base_d + extra;
                    if triggered_repeat {
                        g.delay_t += g.repeat_rem as f32 * g.repeat_t;
                    }

                    let d_len = d_str.split(',').count();
                    if (g.delay_idx as usize) + 1 < d_len {
                        g.delay_idx += 1;
                    } else {
                        let dn = match g.wave {
                            0 => W1_DELAYS.len(),
                            1 => W2_DELAYS.len(),
                            _ => W3_DELAYS.len(),
                        };
                        g.delay_main_idx = ((g.delay_main_idx as usize + 1) % dn) as u8;
                        g.delay_idx = 0;
                    }
                    let t_len = t_str.split(',').count();
                    if (g.type_idx as usize) + 1 < t_len {
                        g.type_idx += 1;
                    } else {
                        let tn = match g.wave {
                            0 => W1_TYPES.len(),
                            1 => W2_TYPES.len(),
                            _ => W3_TYPES.len(),
                        };
                        g.type_main_idx = ((g.type_main_idx as usize + 1) % tn) as u8;
                        g.type_idx = 0;
                    }
                }
            } else if alive_count == 0 {
                if g.wave < 2 {
                    g.wave += 1;
                    g.spawn_counter = 0;
                    g.delay_t = 0.6;
                    pick_wave_indices(g);
                } else {
                    g.won = true;
                    g.chalice_t = 0.0;
                    g.chalice_state = if g.no_chalice { CHALICE_STATE_NO_CHALICE } else { CHALICE_STATE_SPARKLE };
                    g.sfx |= MAUS_SFX_VICTORY;
                }
            }
        }
    }
    if just_won && !state.level_won {
        state.level_won = true;
        state.sfx_flags |= SFX_KNOCKOUT;
    } else if urn_failed {
        state.hp = 0;
        state.invuln_timer = 0.0;
        state.hit_stun_timer = 0.0;
        state.sfx_flags |= SFX_PLAYER_DEATH;
        state.anim_id = 42; // Player startled/fail sprite
        state.anim_time = 0.0;
        state.death_timer = 0.0;
        state.death_progress = wave_progress;
    }
}
