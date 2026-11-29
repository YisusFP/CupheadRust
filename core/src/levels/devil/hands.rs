// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

/// Altura a la que la mano trae al demonio gordo y tope de su vaiven; el piso del vaiven esta 280 px
/// abajo. Antes iban 180 px mas arriba (100 / -180) y el demonio salia a la altura de los ojos de la
/// cabeza: en el original flota a la altura de las fichas (en la captura de referencia su circulo esta
/// en y ~ -200), y sus calaveras (a demon_y - 10) cruzan a la altura del jugador parado en ellas
/// (plataforma baja ~ -336, subida ~ -146).
pub(super) const DEMON_TOP_Y: f32 = -80.0;
pub(super) const DEMON_BOTTOM_Y: f32 = DEMON_TOP_Y - 280.0;

pub(super) fn update_hands_and_swoopers(state: &mut GameState, dt: f32) {
    let in_p3 = state.devil.boss_state == DEVIL_STATE_P3_HANDS;
    let can_start_action = in_p3
        && state.devil.p3_head_anim != P3_HEAD_TRANS_A
        && !phase_change_requested(state);

    // 1. Manos Gigantes + Demonios Murcielago Azules
    for i in 0..MAX_DEVIL_HANDS {
        let mut h = state.devil.hands[i];
        let on_left = i == 0;
        let target_x = if on_left { -560.0 } else { 560.0 };
        let off_x = if on_left { -1150.0 } else { 1150.0 };
        h.anim_time += dt;
        if h.hit_flash > 0.0 {
            h.hit_flash = (h.hit_flash - dt).max(0.0);
        }

        match h.state_id {
            1 => {
                // Mano entrando 1.0s hacia x = +-560, y = DEMON_TOP_Y
                h.timer += dt;
                let u = (h.timer / 1.0).clamp(0.0, 1.0);
                h.x = off_x + (target_x - off_x) * u;
                h.hand_y = DEMON_TOP_Y;
                h.demon_y = DEMON_TOP_Y;
                if h.timer >= 1.0 {
                    h.x = target_x;
                    h.state_id = 2;
                    h.timer = 0.0;
                    h.anim_time = 0.0;
                    h.hand_anim = P3_HAND_REL_START;
                    h.demon_anim = P3_FAT_IDLE;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_HAND_REL | DEVIL_P3_SFX_FAT_SPAWN;
                }
            }
            2 => {
                // Soltando al demonio azul (0.25s) y subiendo la mano a y = 860 en 0.50s
                h.timer += dt;
                if h.timer >= 0.25 {
                    h.hand_anim = P3_HAND_REL_LOOP;
                    let u = ((h.timer - 0.25) / 0.50).clamp(0.0, 1.0);
                    h.hand_y = DEMON_TOP_Y + (860.0 - DEMON_TOP_Y) * u;
                }
                if h.timer >= 0.75 {
                    h.hand_y = 860.0;
                    h.state_id = 3;
                    h.timer = 0.0;
                    h.dir_up = false;
                }
            }
            3 => {
                // Demonio azul deslizando entre DEMON_BOTTOM_Y..DEMON_TOP_Y @ 175 px/s y disparando calaveras
                if h.dir_up {
                    h.demon_y += 175.0 * dt;
                    if h.demon_y >= DEMON_TOP_Y {
                        h.demon_y = DEMON_TOP_Y;
                        h.dir_up = false;
                    }
                } else {
                    h.demon_y -= 175.0 * dt;
                    if h.demon_y <= DEMON_BOTTOM_Y {
                        h.demon_y = DEMON_BOTTOM_Y;
                        h.dir_up = true;
                    }
                }

                if h.demon_anim == P3_FAT_ATK {
                    let prev_a = h.anim_time - dt;
                    if prev_a < 0.25 && h.anim_time >= 0.25 {
                        // Evento Fire(): patron "R,R,P" @ bulletSpeed = 415
                        let is_pink = state.devil.hand_pink_idx % 3 == 2;
                        state.devil.hand_pink_idx = (state.devil.hand_pink_idx + 1) % 3;
                        let bx = if on_left { h.x + 115.0 } else { h.x - 115.0 };
                        let bvx = if on_left { 415.0 } else { -415.0 };
                        spawn_p3_hazard(
                            state,
                            DevilP3Hazard {
                                x: bx,
                                y: h.demon_y - 10.0,
                                vx: bvx,
                                vy: 0.0,
                                origin_x: 0.0,
                                origin_y: 0.0,
                                timer: 0.0,
                                anim_time: 0.0,
                                active: true,
                                parryable: is_pink,
                                kind: HAZ_SKULL,
                                sub_state: if on_left { 0 } else { 1 },
                            },
                        );
                    }
                    if h.anim_time >= 1.583 {
                        h.demon_anim = P3_FAT_IDLE;
                        h.anim_time = 0.0;
                    }
                }
            }
            4 => {
                const SINK_DURATION: f32 = 1.0;
                const SINK_TARGET_Y: f32 = -860.0;
                let remaining = (SINK_DURATION - h.timer).max(dt);
                h.timer += dt;
                if h.timer >= 4.0 / 24.0 {
                    h.demon_anim = P3_FAT_DEATH_LOOP;
                }
                if remaining > 0.0 {
                    h.demon_y += (SINK_TARGET_Y - h.demon_y) * (dt / remaining);
                }
                if h.timer >= SINK_DURATION {
                    if in_p3 {
                        h.state_id = 5;
                        h.timer = rand_float(&mut state.rng, 6.5, 7.8);
                    } else {
                        h.state_id = 0;
                    }
                }
            }
            5 if can_start_action => {
                h.timer -= dt;
                if h.timer <= 0.0 {
                    h.state_id = 1;
                    h.hp = 42.0;
                    h.x = off_x;
                    h.hand_y = DEMON_TOP_Y;
                    h.demon_y = DEMON_TOP_Y;
                    h.hand_anim = P3_HAND_LOOP;
                    h.demon_anim = P3_FAT_IDLE;
                    h.timer = 0.0;
                    h.anim_time = 0.0;
                }
            }
            _ => {}
        }

        state.devil.hands[i] = h;
    }

    if can_start_action {
        schedule_hand_and_swooper_attacks(state, dt);
    }

    for i in 0..MAX_DEVIL_SWOOPERS {
        let mut sw = state.devil.swoopers[i];
        if !sw.active {
            continue;
        }
        sw.anim_time += dt;
        if sw.hit_flash > 0.0 {
            sw.hit_flash = (sw.hit_flash - dt).max(0.0);
        }
        match sw.state_id {
            0 => {
                // Spawn (18/24 = 0.75s) -> sube hacia el techo
                if sw.anim_time >= 0.75 {
                    sw.state_id = 1;
                    sw.anim_time = 0.0;
                }
            }
            1 => {
                sw.y += 260.0 * dt;
                if sw.y >= 470.0 {
                    sw.state_id = 2;
                    sw.anim_time = 0.0;
                }
            }
            2 => {
                // Baja hacia su slot (vx = target_x, vy = target_y) en 1.4s
                let tx = sw.vx;
                let ty = sw.vy;
                sw.x += (tx - sw.x) * (dt * 3.0).min(1.0);
                sw.y += (ty - sw.y) * (dt * 3.0).min(1.0);
                if (sw.x - tx).abs() < 8.0 && (sw.y - ty).abs() < 8.0 {
                    sw.x = tx;
                    sw.y = ty;
                    sw.state_id = 3; // Idle
                    sw.anim_time = 0.0;
                }
            }
            3 => {
                // Flotando en espera
            }
            4 => {
                // Giro breve (0.25s) y calculo de arco parabolico hacia Cuphead (gravity = 1000)
                if sw.anim_time >= 0.25 {
                    let tx = state.x;
                    let ty = state.y + 40.0;
                    let flight_t = 1.05f32;
                    let dx = tx - sw.x;
                    let dy = ty - sw.y;
                    sw.vx = (dx / flight_t).clamp(-780.0, 780.0);
                    sw.vy = (dy - 0.5 * 1000.0 * flight_t * flight_t) / flight_t;
                    sw.state_id = 5; // Swooping!
                    sw.anim_time = 0.0;
                }
            }
            5 => {
                // Picada parabolica con gravedad hacia arriba (gravity = +1000)
                sw.vy += 1000.0 * dt;
                sw.x += sw.vx * dt;
                sw.y += sw.vy * dt;
                if sw.y >= 510.0 {
                    sw.x = SWOOPER_SLOTS_X[sw.slot_idx as usize];
                    sw.vy = rand_float(&mut state.rng, 220.0, 300.0);
                    sw.state_id = 6;
                    sw.anim_time = 0.0;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SWOOP_END;
                }
            }
            _ => {
                // Regresando suave desde el techo a su slot
                let ty = sw.vy;
                sw.y += (ty - sw.y) * (dt * 3.2).min(1.0);
                if (sw.y - ty).abs() < 6.0 {
                    sw.y = ty;
                    sw.state_id = 3;
                    sw.anim_time = 0.0;
                }
            }
        }
        state.devil.swoopers[i] = sw;
    }
}

pub(super) fn schedule_hand_and_swooper_attacks(state: &mut GameState, dt: f32) {
    // Cadencia de disparo alternada entre mano izquierda y derecha (shotDelay = 2.75..4.25s)
    state.devil.hand_shot_timer -= dt;
    if state.devil.hand_shot_timer <= 0.0 {
        let h_idx = if state.devil.hand_left_turn { 0 } else { 1 };
        state.devil.hand_left_turn = !state.devil.hand_left_turn;
        if state.devil.hands[h_idx].state_id == 3 && state.devil.hands[h_idx].demon_anim == P3_FAT_IDLE {
            state.devil.hands[h_idx].demon_anim = P3_FAT_ATK;
            state.devil.hands[h_idx].anim_time = 0.0;
            state.devil.sfx_p3_flags |= DEVIL_P3_SFX_FAT_ATK;
        }
        state.devil.hand_shot_timer = rand_float(&mut state.rng, 2.75, 4.25);
    }

    // 2. Spawner de Swoopers morados (maxCount = 5, spawnCount = 2..3, spawnDelay = 6..8s)
    let active_swoopers = state.devil.swoopers.iter().filter(|s| s.active).count();
    state.devil.swoop_spawn_timer -= dt;
    if state.devil.swoop_spawn_timer <= 0.0 {
        state.devil.swoop_spawn_timer = rand_float(&mut state.rng, 6.0, 8.0);
        if active_swoopers < MAX_DEVIL_SWOOPERS {
            let want = (2 + (next_rand(&mut state.rng) % 2) as usize).min(MAX_DEVIL_SWOOPERS - active_swoopers);
            state.devil.whince_active = true;
            state.devil.p3_head_anim = P3_HEAD_WHINCE_S;
            state.enemy.anim_time = 0.0;
            state.devil.state_timer = 0.0;
            let mut spawned = 0;
            for _ in 0..13 {
                if spawned >= want {
                    break;
                }
                state.devil.swoop_slot_cursor = ((state.devil.swoop_slot_cursor as usize + 1) % SWOOPER_SLOTS_X.len()) as u8;
                let sl = state.devil.swoop_slot_cursor;
                let slot_taken = state.devil.swoopers.iter().any(|s| s.active && s.slot_idx == sl);
                if slot_taken {
                    continue;
                }
                if let Some(free_idx) = state.devil.swoopers.iter().position(|s| !s.active) {
                    let (spx, spy) = SWOOPER_SPAWNS[(sl as usize) % SWOOPER_SPAWNS.len()];
                    let idle_y = rand_float(&mut state.rng, 220.0, 300.0);
                    state.devil.swoopers[free_idx] = DevilSwooper {
                        x: spx,
                        y: spy,
                        vx: SWOOPER_SLOTS_X[sl as usize],
                        vy: idle_y,
                        hp: 3.5,
                        hit_flash: 0.0,
                        anim_time: 0.0,
                        active: true,
                        state_id: 0, // Spawning
                        slot_idx: sl,
                        facing_right: false,
                    };
                    spawned += 1;
                }
            }
        }
    }

    // Ataques en picada de los Swoopers (attackDelay = 1.8..2.9s)
    state.devil.swoop_atk_timer -= dt;
    if state.devil.swoop_atk_timer <= 0.0 {
        state.devil.swoop_atk_timer = rand_float(&mut state.rng, 1.8, 2.9);
        let start = (next_rand(&mut state.rng) as usize) % MAX_DEVIL_SWOOPERS;
        for k in 0..MAX_DEVIL_SWOOPERS {
            let idx = (start + k) % MAX_DEVIL_SWOOPERS;
            if state.devil.swoopers[idx].active && state.devil.swoopers[idx].state_id == 3 {
                let sw = &mut state.devil.swoopers[idx];
                sw.facing_right = state.x > sw.x;
                sw.state_id = 4; // Turning / Spin prep
                sw.anim_time = 0.0;
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SWOOP_ATK;
                break;
            }
        }
    }
}
