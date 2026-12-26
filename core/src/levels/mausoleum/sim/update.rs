//! MausoleumLevel: un cuadro de la Mausoleum (olas de fantasmas, urna, dialogo y salida).
use super::*;

pub fn update(state: &mut GameState, dt: f32) {
    platforms_after_player(state);
    if state.hp <= 0 {
        return;
    }
    let (px, grounded) = (state.x, state.grounded);
    let g = game(state);
    g.sfx = core::mem::take(&mut g.sfx_next);
    if g.urn_hit {
        return;
    }
    g.help_sign_t += dt;
    if !g.won && !g.no_chalice {
        g.urn_shake_t += dt;
        if g.urn_shake_t + 1e-4 >= URN_SHAKE_EVERY {
            g.urn_shake_t = 0.0;
            g.urn_shake_kind = (rand_int(&mut g.rng, 1, 4) as u8).clamp(1, 3);
            g.sfx |= MAUS_SFX_JAR_SHAKE;
        }
    }
    if g.won {
        let mut face_right = false;
        let done = step_chalice(g, px, grounded, dt, &mut face_right);
        if face_right {
            state.facing = 1; // MoveToX_cr: LookDirection final.
        }
        if done && !state.level_won {
            state.level_won = true;
            state.sfx_flags |= SFX_KNOCKOUT;
        }
        return;
    }

    // Fantasmas y distancia a la urna (check_dist_cr)
    let mut urn_failed = false;
    for gh in g.ghosts.iter_mut().filter(|gh| gh.active) {
        gh.anim_t += dt;
        gh.fly(dt);
        let (dx, dy) = (gh.x - URN_POS.0, gh.y - URN_POS.1);
        urn_failed |= dx * dx + dy * dy <= DIST_TO_DIE * DIST_TO_DIE;
    }
    if urn_failed {
        g.urn_hit = true;
        g.sfx |= MAUS_SFX_JAR_BURST;
        let progress = (g.wave as f32 / 3.0).clamp(0.0, 1.0);
        state.hp = 0;
        state.invuln_timer = 0.0;
        state.hit_stun_timer = 0.0;
        state.sfx_flags |= SFX_PLAYER_DEATH;
        state.anim_id = 42; // Player startled/fail sprite
        state.anim_time = 0.0;
        state.death_timer = 0.0;
        state.death_progress = progress;
        return;
    }

    g.next_t -= dt;
    if g.next_t <= 1e-4 {
        if g.spawn_counter < GHOST_COUNT {
            g.next_t = spawn_group(g);
        } else if g.ghosts.iter().any(|gh| gh.active) {
            g.next_t = CLEAR_POLL;
        } else if g.wave < 2 {
            g.wave += 1;
            g.spawn_counter = 0;
            g.next_t = 1.0 / 60.0;
            pick_wave_indices(g);
        } else {
            g.won = true;
            g.chalice_t = 0.0;
            g.chalice_state = if g.no_chalice { CHALICE_STATE_NO_CHALICE } else { CHALICE_STATE_SPARKLE };
            g.sfx |= MAUS_SFX_VICTORY;
        }
    }
}

/// Un paso de main_pattern_cr. Devuelve la espera hasta el siguiente.
fn spawn_group(g: &mut MausoleumGame) -> f32 {
    let types = type_list(g);
    let group = types.split(',').nth(g.type_idx as usize).unwrap_or("R");
    let mut extra = 0.0f32;
    for (i, tok) in group.split('-').enumerate() {
        if tok.starts_with('S') {
            spawn_ghost(g, KIND_SINE, i == 0);
            extra = SINE_ADD_DELAY;
        } else {
            spawn_ghost(g, KIND_REGULAR, i == 0);
            extra += REG_ADD_DELAY;
        }
    }
    let delays = delay_list(g);
    let base = delays.split(',').nth(g.delay_idx as usize).map(parse_f32_simple).unwrap_or(1.2);
    if (g.delay_idx as usize) + 1 < delays.split(',').count() {
        g.delay_idx += 1;
    } else {
        let n = match g.wave {
            0 => W1_DELAYS.len(),
            1 => W2_DELAYS.len(),
            _ => W3_DELAYS.len(),
        };
        g.delay_main_idx = ((g.delay_main_idx as usize + 1) % n) as u8;
        g.delay_idx = 0;
    }
    if (g.type_idx as usize) + 1 < types.split(',').count() {
        g.type_idx += 1;
    } else {
        let n = match g.wave {
            0 => W1_TYPES.len(),
            1 => W2_TYPES.len(),
            _ => W3_TYPES.len(),
        };
        g.type_main_idx = ((g.type_main_idx as usize + 1) % n) as u8;
        g.type_idx = 0;
    }
    base + extra + SPAWN_EXTRA
}

/// legendarychaliceappear_cr, el dialogo y la salida. Devuelve true cuando toca volver al mapa.
fn step_chalice(g: &mut MausoleumGame, px: f32, grounded: bool, dt: f32, face_right: &mut bool) -> bool {
    g.chalice_t += dt;
    g.page_lock = (g.page_lock - dt).max(0.0);
    if g.page_lock < 1e-4 {
        g.page_lock = 0.0;
    }
    if g.power_t >= 0.0 {
        g.power_t += dt;
        if g.power_t >= POWER_UP_LEN {
            g.power_t = -1.0;
        }
    }
    let t = g.chalice_t + 1e-4;
    match g.chalice_state {
        CHALICE_STATE_SPARKLE => {
            if t >= CHALICE_SPARKLE_TIME {
                g.chalice_t = 0.0;
                g.chalice_state = CHALICE_STATE_LID_POP;
                g.sfx |= MAUS_SFX_LID_POP;
            }
        }
        CHALICE_STATE_LID_POP => {
            if t >= CHALICE_POP_TIME {
                g.chalice_t = 0.0;
                g.chalice_state = CHALICE_STATE_ARC;
                (g.chalice_x, g.chalice_y) = CHALICE_POS;
                g.sfx |= MAUS_SFX_JAR_TRAVEL;
            }
        }
        CHALICE_STATE_ARC => {
            let val = (g.chalice_t / CHALICE_TRAVEL_TIME).clamp(0.0, 1.0);
            let up = if val < 0.5 { 1.0 - val * 2.0 } else { val * 2.0 - 1.0 };
            g.chalice_x = CHALICE_POS.0 + 400.0 * ease_in_out_sine(val);
            g.chalice_y = CHALICE_POS.1 + CHALICE_ARC_HEIGHT * (1.0 - ease_in_out_sine(up));
            if g.chalice_t >= CHALICE_TRAVEL_TIME + dt * 0.5 {
                g.chalice_t = 0.0;
                g.chalice_x = CHALICE_POS.0 + 400.0;
                g.chalice_y = CHALICE_POS.1;
                g.chalice_state = CHALICE_STATE_DIALOGUE;
                g.chalice_page = 0;
                g.sfx |= MAUS_SFX_QUEEN_APPEAR;
                g.walk = WALK_NEXT;
            }
        }
        CHALICE_STATE_DIALOGUE if !g.talking => {
            if g.walk == WALK_NEXT {
                // move_cr empieza con `yield null`.
                g.walk = if px < DIALOGUE_X { 1 } else { -1 };
                return false;
            }
            if g.walk != 0 && (DIALOGUE_X - px) * g.walk as f32 <= 0.0 {
                g.walk = 0;
                *face_right = true;
                g.chalice_t = 0.0;
            }
            if g.walk == 0 && grounded && g.chalice_t >= 1.5 / 60.0 {
                g.talking = true;
                g.page_lock = PAGE_LOCK;
                g.sfx |= MAUS_SFX_SPEECH;
            }
        }
        CHALICE_STATE_MAGIC_BURST => {
            if t >= CHALICE_SOUND_AT && t - dt < CHALICE_SOUND_AT {
                g.sfx |= MAUS_SFX_POWER_UP;
            }
            if t >= CHALICE_MAGIC_TIME {
                g.chalice_t = 0.0;
                g.chalice_state = CHALICE_STATE_DIALOGUE;
                g.power_t = 0.0;
            }
        }
        CHALICE_STATE_NO_CHALICE => {
            if t >= CHALICE_NO_CHALICE_WAIT {
                g.chalice_state = CHALICE_STATE_DONE;
                return true;
            }
        }
        CHALICE_STATE_DONE => return t >= LEAVE_TIME,
        _ => {}
    }
    false
}
