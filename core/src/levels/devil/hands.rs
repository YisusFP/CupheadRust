// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

/// Altura maxima de DevilLevelHand (properties.yRange.max = 100, min = -180) y offsets locales de
/// FatSprite respecto a Left_Hand/Right_Hand en scene_level_devil.unity (-146, -286).
/// HandSprite para en x = +-547, y = 100; FatSprite queda en x = +-693, y = -186..-180..+100.
pub(super) const DEMON_TOP_Y: f32 = 100.0;
pub(super) const DEMON_BOTTOM_Y: f32 = -180.0;
pub(super) const FAT_LOCAL_OFF_X: f32 = -146.0;
pub(super) const FAT_LOCAL_OFF_Y: f32 = -286.0;
pub(super) const LEFT_HAND_OFF_X: f32 = -1285.0;
pub(super) const RIGHT_HAND_OFF_X: f32 = 1362.0;

pub(super) fn hand_demon_x(hand_idx: usize, hand_x: f32) -> f32 {
    if hand_idx == 0 { hand_x + FAT_LOCAL_OFF_X } else { hand_x - FAT_LOCAL_OFF_X }
}

pub(super) fn hand_collider_center(hand_idx: usize, h: &DevilHand) -> (f32, f32) {
    let cx = hand_demon_x(hand_idx, h.x) + if hand_idx == 0 { 23.1 } else { -23.1 };
    (cx, h.demon_y - 42.03)
}

fn launch_swooper(sw: &mut DevilSwooper, px: f32, py: f32) {
    let tx = px;
    let ty = py + 52.5;
    let rel_x = (tx - sw.x).abs();
    let rel_y = ty - sw.y;
    let mut best_dist = f32::MAX;
    let mut best_vx = 0.0f32;
    let mut best_vy = 0.0f32;
    for k in 0..100u32 {
        let u = (k as f32) * 0.01;
        let angle = -(45.0 + 45.0 * u) * core::f32::consts::PI / 180.0;
        let speed = 1200.0 - 400.0 * u;
        let dvx = cosf(angle) * speed;
        let dvy = sinf(angle) * speed;
        if dvx.abs() < 1.0 {
            continue;
        }
        let t = rel_x / dvx;
        let arc_y = dvy * t + 0.5 * 1000.0 * t * t;
        let end_vy = dvy + 1000.0 * t;
        let dist = (rel_y - arc_y).abs();
        if end_vy >= 0.0 && dist < best_dist {
            best_dist = dist;
            best_vx = dvx;
            best_vy = dvy;
        }
    }
    if best_dist < f32::MAX {
        sw.vx = if tx < sw.x { -best_vx } else { best_vx };
        sw.vy = best_vy;
    } else {
        let flight_t = 1.05f32;
        sw.vx = ((tx - sw.x) / flight_t).clamp(-780.0, 780.0);
        sw.vy = (rel_y - 0.5 * 1000.0 * flight_t * flight_t) / flight_t;
    }
    sw.state_id = 5; // Swooping!
    sw.anim_time = 0.0;
}

fn put_swooper_in_slot(state: &mut GameState, self_idx: usize, cur_x: f32) -> (u8, f32) {
    let mut best_dist = f32::MAX;
    let mut best_slot = 0usize;
    for (sidx, &sx) in SWOOPER_SLOTS_X.iter().enumerate() {
        let taken = state
            .devil
            .swoopers
            .iter()
            .enumerate()
            .any(|(idx, s)| idx != self_idx && s.active && s.slot_idx as usize == sidx);
        if !taken {
            let d = (sx - cur_x).abs();
            if d < best_dist {
                best_dist = d;
                best_slot = sidx;
            }
        }
    }
    (best_slot as u8, SWOOPER_SLOTS_X[best_slot])
}

fn spawn_one_swooper(state: &mut GameState) {
    let active_swoopers = state.devil.swoopers.iter().filter(|s| s.active).count();
    if active_swoopers >= MAX_DEVIL_SWOOPERS {
        return;
    }
    for _ in 0..13 {
        state.devil.swoop_slot_cursor =
            ((state.devil.swoop_slot_cursor as usize + 1) % SWOOPER_SLOTS_X.len()) as u8;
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
            break;
        }
    }
}

pub(super) fn update_hands_and_swoopers(state: &mut GameState, dt: f32) {
    let in_p3 = state.devil.boss_state == DEVIL_STATE_P3_HANDS;
    if in_p3 && state.devil.sub_phase == 1 {
        return; // hands_cr aun espera (waitingForTransform): ni manos ni murcielagos
    }
    let can_start_action = in_p3 && state.devil.p3_head_anim != P3_HEAD_TRANS_A && !phase_change_requested(state);

    // 1. Manos Gigantes + Demonios Murcielago Azules
    for i in 0..MAX_DEVIL_HANDS {
        let mut h = state.devil.hands[i];
        let on_left = i == 0;
        let target_x = if on_left { -547.0 } else { 547.0 };
        let off_x = if on_left { LEFT_HAND_OFF_X } else { RIGHT_HAND_OFF_X };
        h.anim_time += dt;
        if h.hit_flash > 0.0 {
            h.hit_flash = (h.hit_flash - dt).max(0.0);
        }

        match h.state_id {
            1 => {
                // Mano entrando 1.0s hacia x = +-547, y = DEMON_TOP_Y
                h.timer += dt;
                let u = (h.timer / 1.0).clamp(0.0, 1.0);
                h.x = off_x + (target_x - off_x) * u;
                h.hand_y = DEMON_TOP_Y;
                h.demon_y = DEMON_TOP_Y + FAT_LOCAL_OFF_Y;
                if h.timer >= 1.0 {
                    h.x = target_x;
                    h.state_id = 2;
                    h.timer = 0.0;
                    h.anim_time = 0.0;
                    h.hand_anim = P3_HAND_REL_START;
                    h.demon_anim = P3_FAT_TRANS;
                    h.dir_up = false;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_HAND_REL | DEVIL_P3_SFX_FAT_SPAWN;
                }
            }
            2 => {
                // Transicion del demonio (17/24s) y mano subiendo a y = 860 tras 0.25s
                if h.demon_anim == P3_FAT_TRANS && h.anim_time >= 17.0 / 24.0 {
                    h.demon_anim = P3_FAT_IDLE;
                    h.anim_time = 0.0;
                }
                h.timer += dt;
                if h.timer >= 0.25 {
                    h.hand_anim = P3_HAND_REL_LOOP;
                    let u = ((h.timer - 0.25) / 0.50).clamp(0.0, 1.0);
                    h.hand_y = DEMON_TOP_Y + (860.0 - DEMON_TOP_Y) * u;
                    let leg_u = ((h.timer - 0.25) / 1.60).clamp(0.0, 1.0);
                    h.demon_y = (DEMON_TOP_Y + FAT_LOCAL_OFF_Y) + (DEMON_BOTTOM_Y - (DEMON_TOP_Y + FAT_LOCAL_OFF_Y)) * leg_u;
                }
                if h.timer >= 0.75 {
                    h.hand_y = 860.0;
                    h.state_id = 3;
                    h.timer = 0.50; // tiempo ya transcurrido del primer tramo (-186 -> -180 en 1.6s)
                    h.dir_up = false;
                }
            }
            3 => {
                if h.demon_anim == P3_FAT_TRANS && h.anim_time >= 17.0 / 24.0 {
                    h.demon_anim = P3_FAT_IDLE;
                    h.anim_time = 0.0;
                }
                // Demonio azul: completa tramo inicial (-186 -> -180) y luego oscila entre -180 y +100 @ 175 px/s
                if !h.dir_up && h.timer < 1.60 {
                    h.timer += dt;
                    let leg_u = (h.timer / 1.60).clamp(0.0, 1.0);
                    h.demon_y = (DEMON_TOP_Y + FAT_LOCAL_OFF_Y) + (DEMON_BOTTOM_Y - (DEMON_TOP_Y + FAT_LOCAL_OFF_Y)) * leg_u;
                    if h.timer >= 1.60 {
                        h.demon_y = DEMON_BOTTOM_Y;
                        h.dir_up = true;
                    }
                } else if h.dir_up {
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
                        // Evento Fire(): patron "R,R,P" (1 de 5) independiente por mano @ bulletSpeed = 415
                        let is_pink = if on_left {
                            let p = state.devil.hand_pink_idx % 5 == 4;
                            state.devil.hand_pink_idx = (state.devil.hand_pink_idx + 1) % 5;
                            p
                        } else {
                            let p = state.devil._dpad0 % 5 == 4;
                            state.devil._dpad0 = (state.devil._dpad0 + 1) % 5;
                            p
                        };
                        let demon_x = hand_demon_x(i, h.x);
                        let bx = if on_left { demon_x + 304.0 } else { demon_x - 304.0 };
                        let bvx = if on_left { 415.0 } else { -415.0 };
                        spawn_p3_hazard(
                            state,
                            DevilP3Hazard {
                                x: bx,
                                y: h.demon_y + 28.0,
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
                    h.demon_y = DEMON_TOP_Y + FAT_LOCAL_OFF_Y;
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
    } else if in_p3 && state.devil.whince_active {
        // Whince_End espera que la oleada en curso se agote antes del llanto.
        // No reiniciar temporizadores ni programar disparos durante la salida.
        advance_swooper_wave(state);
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
                // Spawn (23/60 = 0.3833s) -> sube hacia el techo @ 200 px/s
                if sw.anim_time >= 23.0 / 60.0 {
                    sw.state_id = 1;
                    sw.anim_time = 0.0;
                }
            }
            1 => {
                sw.y += 200.0 * dt;
                if sw.y >= 494.0 {
                    sw.state_id = 2;
                    sw.anim_time = 0.0;
                }
            }
            2 => {
                // Baja linealmente hacia su slot (vx = target_x, vy = target_y) en 2.0s
                let tx = sw.vx;
                let ty = sw.vy;
                let rem = (2.0 - sw.anim_time).max(dt);
                let step = (dt / rem).clamp(0.0, 1.0);
                sw.x += (tx - sw.x) * step;
                sw.y += (ty - sw.y) * step;
                if sw.anim_time >= 2.0 {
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
                // Turn (0.25s) solo si target.x > sw.x; al final de Turn ejecuta OnTurn (flip) y sale en picada
                if state.x <= sw.x && sw.anim_time <= dt + 1e-4 {
                    sw.facing_right = false;
                    launch_swooper(&mut sw, state.x, state.y);
                } else {
                    sw.facing_right = false;
                    if sw.anim_time >= 0.25 {
                        sw.facing_right = true;
                        launch_swooper(&mut sw, state.x, state.y);
                    }
                }
            }
            5 => {
                // Picada parabolica con gravedad hacia arriba (gravity = +1000) hasta Ceiling + 150 (610)
                sw.vy += 1000.0 * dt;
                sw.x += sw.vx * dt;
                sw.y += sw.vy * dt;
                if sw.y >= 610.0 {
                    let (sl, sx) = put_swooper_in_slot(state, i, sw.x);
                    sw.slot_idx = sl;
                    sw.x = sx;
                    sw.y = 610.0;
                    sw.vy = rand_float(&mut state.rng, 220.0, 300.0);
                    sw.state_id = 6; // espera 0.5s en el techo
                    sw.anim_time = 0.0;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SWOOP_END;
                }
            }
            6 => {
                if sw.anim_time >= 0.50 {
                    sw.state_id = 7;
                    sw.anim_time = 0.0;
                }
            }
            _ => {
                // Regresando en 1.5s con easeOutSine desde 610 hasta sw.vy
                let ty = sw.vy;
                let u = (sw.anim_time / 1.5).clamp(0.0, 1.0);
                sw.y = ease_out_sine(610.0, ty, u);
                if sw.anim_time >= 1.5 {
                    sw.y = ty;
                    sw.facing_right = false;
                    sw.state_id = 3;
                    sw.anim_time = 0.0;
                }
            }
        }
        state.devil.swoopers[i] = sw;
    }
}

fn advance_swooper_wave(state: &mut GameState) {
    // 2. Spawner escalonado de Swoopers cada 0.4s durante Whince (Normal: maxCount = 5, spawnCount = 3, spawnDelay = 6..8s)
    if state.devil.whince_active && state.devil.p3_head_anim == P3_HEAD_WHINCE {
        let rem = state.devil._dpad1 & 0x07;
        let total = (state.devil._dpad1 >> 3) & 0x07;
        if rem > 0 {
            let spawned = total.saturating_sub(rem);
            let target_t = 1.05 + 0.4 * (spawned as f32);
            if state.devil.state_timer >= target_t {
                spawn_one_swooper(state);
                state.devil._dpad1 = ((total & 0x07) << 3) | ((rem - 1) & 0x07);
            }
        }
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

    advance_swooper_wave(state);
    let active_swoopers = state.devil.swoopers.iter().filter(|s| s.active).count();
    // swooper_spawn_cr: WaitForSeconds(delay) corre solo fuera del whince. El bucle de spawns + la espera de 1.5 s
    // terminan con SetBool("IsWhincing", false), que es cuando la cabeza pasa a Whince_End (ai_underground).
    let waiting = !state.devil.whince_active || state.devil.p3_head_anim == P3_HEAD_WHINCE_E;
    if waiting {
        state.devil.swoop_spawn_timer -= dt;
    }
    if waiting && !state.devil.whince_active && state.devil.swoop_spawn_timer <= 0.0 {
        // delay = spawnDelay.RandomFloat() (Normal: 6..8 s) se sortea antes que spawnCount.
        state.devil.swoop_spawn_timer = rand_float(&mut state.rng, 6.0, 8.0);
        if active_swoopers < MAX_DEVIL_SWOOPERS {
            // spawnCount = MinMax(3, 4).RandomInt() = Random.Range(3, 4): siempre 3 (se consume la llamada).
            let _ = next_rand(&mut state.rng);
            let want = 3usize.min(MAX_DEVIL_SWOOPERS - active_swoopers) as u8;
            state.devil.whince_active = true;
            state.devil.p3_head_anim = P3_HEAD_WHINCE_S;
            state.enemy.anim_time = 0.0;
            state.devil.state_timer = 0.0;
            state.devil._dpad1 = ((want & 0x07) << 3) | (want & 0x07);
        } else {
            // sin lugar: igual corre WaitForSeconds(1.5) antes de volver a esperar `delay`
            state.devil.swoop_spawn_timer += 1.5;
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
                sw.facing_right = false;
                sw.state_id = 4; // Turning / Spin prep
                sw.anim_time = 0.0;
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SWOOP_ATK;
                break;
            }
        }
    }
}
