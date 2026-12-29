//! MausoleumLevel: un cuadro del mausoleo (olas de fantasmas, urna, dialogo y salida).
use super::*;

pub fn update(state: &mut GameState, dt: f32) {
    platforms_after_player(state);
    if state.hp <= 0 {
        return;
    }
    let (px, grounded) = (state.x, state.grounded);
    let g = game(state);
    g.sfx = core::mem::take(&mut g.sfx_next);
    for hat in g.hats.iter_mut().filter(|h| h.active) {
        hat.step(dt);
    }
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
        let progress = timeline(g);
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
        if g.spawn_counter < g.props().ghost_count || g.repeat > 0 {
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

/// SetupTimeline: cada ola aporta `ghostCount` y cada grupo que sale gasta uno (de un R2 o un R-R, solo uno).
pub fn timeline(g: &MausoleumGame) -> f32 {
    (g.groups as f32 / (g.props().ghost_count as f32 * 3.0)).clamp(0.0, 1.0)
}

/// Un paso de main_pattern_cr. Devuelve la espera hasta el siguiente.
fn spawn_group(g: &mut MausoleumGame) -> f32 {
    let p = g.props();
    let types = type_list(g);
    let group = types.split(',').nth(g.type_idx as usize).unwrap_or("R");
    // El original mira la primera letra del grupo entero, tambien para los que van detras de un guion.
    let (kind, multi, add) = match group.as_bytes()[0] {
        b'S' => (KIND_SINE, p.sine_multi_delay, p.sine_add_delay),
        b'C' => (KIND_CIRCLE, 0.0, 0.0),
        b'B' => (KIND_BIG, 0.0, p.big_add_delay),
        _ => (KIND_REGULAR, p.reg_multi_delay, p.reg_add_delay),
    };
    let times = group[1..].parse::<u8>().unwrap_or(0);
    let mut wait = 0.0f32;
    let mut extra = 0.0f32;
    if times > 0 {
        // R2: el mismo sitio, uno tras otro, y despues del ultimo tambien espera.
        spawn_ghost(g, kind, true);
        g.repeat += 1;
        wait = multi + WAIT_EXTRA;
        if g.repeat < times {
            return wait;
        }
        g.repeat = 0;
        extra = add;
        next_spawn_pos(g);
    } else {
        for i in 0..group.split('-').count() {
            spawn_ghost(g, kind, i == 0);
            extra = if kind == KIND_SINE { add } else { extra + add };
            next_spawn_pos(g);
        }
    }
    g.groups = g.groups.saturating_add(1);
    let delays = delay_list(g);
    let base = delays.split(',').nth(g.delay_idx as usize).map(parse_f32_simple).unwrap_or(1.2);
    if (g.delay_idx as usize) + 1 < delays.split(',').count() {
        g.delay_idx += 1;
    } else {
        g.delay_main_idx = ((g.delay_main_idx as usize + 1) % g.list().delays.len()) as u8;
        g.delay_idx = 0;
    }
    if (g.type_idx as usize) + 1 < types.split(',').count() {
        g.type_idx += 1;
    } else {
        g.type_main_idx = ((g.type_main_idx as usize + 1) % g.list().types.len()) as u8;
        g.type_idx = 0;
    }
    wait + base + extra + SPAWN_EXTRA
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
    let home = g.props().chalice;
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
                (g.chalice_x, g.chalice_y) = home;
                g.sfx |= MAUS_SFX_JAR_TRAVEL;
            }
        }
        CHALICE_STATE_ARC => {
            let val = (g.chalice_t / CHALICE_TRAVEL_TIME).clamp(0.0, 1.0);
            let up = if val < 0.5 { 1.0 - val * 2.0 } else { val * 2.0 - 1.0 };
            g.chalice_x = home.0 + CHALICE_TRAVEL_X * ease_in_out_sine(val);
            g.chalice_y = home.1 + CHALICE_ARC_HEIGHT * (1.0 - ease_in_out_sine(up));
            if g.chalice_t >= CHALICE_TRAVEL_TIME + dt * 0.5 {
                g.chalice_t = 0.0;
                g.chalice_x = home.0 + CHALICE_TRAVEL_X;
                g.chalice_y = home.1;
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
