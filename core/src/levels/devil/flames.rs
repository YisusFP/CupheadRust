// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

pub(super) fn next_pitchfork_attack_type(state: &mut GameState) -> u8 {
    const P0: [u8; 3] = [4, 6, 5];
    const P1: [u8; 4] = [5, 4, 6, 4];
    const P2: [u8; 3] = [4, 5, 6];
    let seq: &[u8] = match state.devil.pitchfork_group {
        0 => &P0,
        1 => &P1,
        _ => &P2,
    };
    state.devil.pitchfork_idx = (state.devil.pitchfork_idx + 1) % (seq.len() as u8);
    seq[state.devil.pitchfork_idx as usize]
}

pub(super) fn spawn_pitchfork_flames(state: &mut GameState) -> f32 {
    for fl in &mut state.devil.flames {
        fl.active = false;
    }
    let atk = next_pitchfork_attack_type(state);
    let center_y = 50.0f32;
    let radius = 300.0f32;
    let dormant = 1.0f32;

    state.devil.sfx_flags |= DEVIL_SFX_TRIDENT_HEAD | DEVIL_SFX_PROJ_START;

    if atk == 4 {
        state.devil.bouncer_angle_idx = ((state.devil.bouncer_angle_idx as usize + 1) % BOUNCER_ANGLES.len()) as u8;
        let offset = BOUNCER_ANGLES[state.devil.bouncer_angle_idx as usize];
        let atk_delay = rand_float(&mut state.rng, 1.0, 1.5);
        let pink_idx = (next_rand(&mut state.rng) % 4) as usize;
        for i in 0..4 {
            let deg = (i as f32) * 90.0 + offset + 90.0;
            let rad = deg * core::f32::consts::PI / 180.0;
            let dx = cosf(rad);
            let dy = sinf(rad);
            let var = (next_rand(&mut state.rng) % 3) as u8;
            state.devil.flames[i] = DevilFlame {
                x: dx * radius,
                y: center_y + dy * radius,
                vx: dx * 725.0,
                vy: dy * 725.0,
                old_vx: 0.0,
                old_vy: 0.0,
                timer: dormant + atk_delay,
                anim_time: 0.0,
                angle: 0.0, // reutilizado como sparkle_timer
                rot_speed: 0.0,
                bounce_timer: 0.0,
                active: true,
                parryable: i == pink_idx,
                parried_hidden: false,
                kind: 0,
                phase: 0,
                bounces_left: 6,
                order_idx: i as u8,
                _fpad: var, // bits 0..1 = variacion orb A/B/C; bits 2..3 = eje de rebote
            };
        }
        1.5 // hesitate tras el ultimo rebote
    } else if atk == 5 {
        state.devil.spinner_angle_idx = ((state.devil.spinner_angle_idx as usize + 1) % SPINNER_ANGLES.len()) as u8;
        let offset = SPINNER_ANGLES[state.devil.spinner_angle_idx as usize];
        let rot_dir = if rand_bool(&mut state.rng) { 1.0 } else { -1.0 };
        let rot_speed = rot_dir * 85.0;

        state.devil.flames[0] = DevilFlame {
            x: 0.0,
            y: center_y,
            vx: 0.0,
            vy: 0.0,
            old_vx: 0.0,
            old_vy: 0.0,
            timer: dormant + 5.0,
            anim_time: 0.0,
            angle: 0.0,
            rot_speed: 0.0,
            bounce_timer: 0.0,
            active: true,
            parryable: true,
            parried_hidden: false,
            kind: 1,
            phase: 0,
            bounces_left: 0,
            order_idx: 0,
            _fpad: 0,
        };
        for i in 0..4 {
            let deg = (i as f32) * 90.0 + offset + 90.0;
            let rad = deg * core::f32::consts::PI / 180.0;
            state.devil.flames[1 + i] = DevilFlame {
                x: cosf(rad) * radius,
                y: center_y + sinf(rad) * radius,
                vx: 0.0,
                vy: 0.0,
                old_vx: 0.0,
                old_vy: 0.0,
                timer: dormant,
                anim_time: 0.0,
                angle: deg,
                rot_speed,
                bounce_timer: 0.0,
                active: true,
                parryable: false,
                parried_hidden: false,
                kind: 2,
                phase: 0,
                bounces_left: 0,
                order_idx: i as u8,
                _fpad: 0,
            };
        }
        5.0 + 1.5
    } else {
        state.devil.ring_angle_idx = ((state.devil.ring_angle_idx as usize + 1) % RING_ANGLES.len()) as u8;
        let offset = RING_ANGLES[state.devil.ring_angle_idx as usize];
        let pink_idx = (next_rand(&mut state.rng) % 6) as usize;
        let reverse = rand_bool(&mut state.rng);
        let init_delay = rand_float(&mut state.rng, 1.0, 1.5);
        state.devil.ring_fire_timer = init_delay;
        state.devil.ring_next_order = 0;

        for i in 0..6 {
            let deg = (i as f32) * 60.0 + offset + 90.0;
            let rad = deg * core::f32::consts::PI / 180.0;
            let order = if i == 0 {
                0
            } else if reverse {
                (6 - i) as u8
            } else {
                i as u8
            };
            let var = (next_rand(&mut state.rng) % 3) as u8;
            state.devil.flames[i] = DevilFlame {
                x: cosf(rad) * radius,
                y: center_y + sinf(rad) * radius,
                vx: 0.0,
                vy: 0.0,
                old_vx: 0.0,
                old_vy: 0.0,
                timer: dormant,
                anim_time: 0.0,
                angle: deg,
                rot_speed: 0.0,
                bounce_timer: 0.0,
                active: true,
                parryable: i == pink_idx,
                parried_hidden: false,
                kind: 3,
                phase: 0,
                bounces_left: 0,
                order_idx: order,
                _fpad: var,
            };
        }
        init_delay + 5.0 * 0.7 + 1.5
    }
}

pub(super) fn update_flames(state: &mut GameState, dt: f32) {
    let (player_cy, _, _) = player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);

    if state.devil.ring_next_order < 6 {
        let any_ring = state.devil.flames.iter().any(|f| f.active && f.kind == 3);
        if any_ring {
            state.devil.ring_fire_timer -= dt;
            if state.devil.ring_fire_timer <= 0.0 {
                let target_ord = state.devil.ring_next_order;
                state.devil.ring_next_order += 1;
                state.devil.ring_fire_timer = 0.70;
                for fl in &mut state.devil.flames {
                    if fl.active && fl.kind == 3 && fl.order_idx == target_ord {
                        let dx = state.x - fl.x;
                        let dy = player_cy - fl.y;
                        let len = sqrtf(dx * dx + dy * dy);
                        (fl.vx, fl.vy) = if len > 0.001 {
                            (dx / len * 565.0, dy / len * 565.0)
                        } else {
                            (0.0, -565.0)
                        };
                        fl.phase = 2;
                        state.devil.sfx_flags |= DEVIL_SFX_RING;
                        break;
                    }
                }
            }
        }
    }

    let mut center_pos = (0.0f32, 50.0f32);
    let mut center_alive = false;

    for i in 0..MAX_DEVIL_FLAMES {
        let mut fl = state.devil.flames[i];
        if !fl.active {
            continue;
        }
        fl.anim_time += dt;

        if fl.phase == 0 && fl.anim_time >= 1.0 {
            fl.phase = 1;
        }

        match fl.kind {
            0 => {
                // FourFlameBouncer (mantiene sprite Fire_Orb A/B/C al moverse + estela de chispas cada 0.10s!)
                if fl.phase >= 1 && fl.anim_time >= fl.timer {
                    fl.phase = 2;
                }
                if fl.phase == 2 {
                    fl.angle += dt;
                    if fl.angle >= 0.10 {
                        fl.angle -= 0.10;
                        let sk = if fl.parryable { VFX_DEVIL_SPARKLE_PINK } else { VFX_DEVIL_SPARKLE };
                        // Start behind the moving orb so the sparkle is visible as it leaves.
                        let trail_x = fl.x - fl.vx * 0.035;
                        let trail_y = fl.y - fl.vy * 0.035;
                        crate::vfx::spawn_vfx(state, sk, 0, trail_x, trail_y, 0.0, 0.0, 0.0, 0.0, 1);
                    }
                    if fl.bounce_timer > 0.0 {
                        fl.bounce_timer += dt;
                        if fl.bounce_timer > 1.0 / 12.0 {
                            fl.vx = fl.old_vx;
                            fl.vy = fl.old_vy;
                            fl.bounce_timer = 0.0;
                            fl._fpad &= 0x03;
                        }
                    } else {
                        fl.x += fl.vx * dt;
                        fl.y += fl.vy * dt;
                        let r = 30.0;
                        if fl.bounces_left > 0 {
                            if (fl.vx < 0.0 && fl.x < -700.0 + r) || (fl.vx > 0.0 && fl.x > 700.0 - r) {
                                fl.x = fl.x.clamp(-700.0 + r, 700.0 - r);
                                fl.old_vx = -fl.vx;
                                fl.old_vy = fl.vy;
                                fl.vx = 0.0;
                                fl.vy = 0.0;
                                fl.bounce_timer = dt;
                                fl._fpad = (fl._fpad & 0x03) | (1 << 2); // wall squash
                                fl.bounces_left -= 1;
                                state.devil.sfx_flags |= DEVIL_SFX_BOUNCE;
                            } else if fl.vy > 0.0 && fl.y > 360.0 - r {
                                fl.y = 360.0 - r;
                                fl.old_vx = fl.vx;
                                fl.old_vy = -fl.vy;
                                fl.vx = 0.0;
                                fl.vy = 0.0;
                                fl.bounce_timer = dt;
                                fl._fpad = (fl._fpad & 0x03) | (2 << 2); // ceiling squash
                                fl.bounces_left -= 1;
                                state.devil.sfx_flags |= DEVIL_SFX_BOUNCE;
                            }
                        }
                        if fl.vy < 0.0 && fl.y < DEVIL_GROUND_Y + r {
                            fl.y = DEVIL_GROUND_Y + r;
                            fl.old_vx = fl.vx;
                            fl.old_vy = -fl.vy;
                            fl.vx = 0.0;
                            fl.vy = 0.0;
                            fl.bounce_timer = dt;
                            fl._fpad = (fl._fpad & 0x03) | (2 << 2); // ground squash
                            fl.bounces_left = fl.bounces_left.saturating_sub(1);
                            state.devil.sfx_flags |= DEVIL_SFX_BOUNCE;
                            let vkind = if fl.parryable { VFX_DEVIL_BOUNCE_PINK } else { VFX_DEVIL_BOUNCE };
                            crate::vfx::spawn_vfx(state, vkind, 0, fl.x, DEVIL_GROUND_Y + 12.0, 0.0, 0.0, 0.0, 0.0, 1);
                        }
                        if fl.bounces_left == 0 && (fl.x.abs() > 780.0 || fl.y > 440.0 || fl.y < -400.0) {
                            fl.active = false;
                        }
                    }
                }
            }
            1 => {
                if fl.phase >= 1 {
                    fl.phase = 2;
                    let t_act = fl.anim_time - 1.0;
                    if fl.anim_time < fl.timer {
                        if state.x > fl.x {
                            fl.vx = (fl.vx + 350.0 * dt).min(275.0);
                        } else {
                            fl.vx = (fl.vx - 350.0 * dt).max(-275.0);
                        }
                        fl.angle = if state.x > fl.x { 1.0 } else { -1.0 };
                    } else {
                        let dir = if fl.angle >= 0.0 { 1.0 } else { -1.0 };
                        fl.vx = (fl.vx + dir * 350.0 * dt).clamp(-275.0, 275.0);
                    }
                    fl.x += fl.vx * dt;
                    fl.y = 50.0 + sinf(t_act * core::f32::consts::TAU / 1.5) * 10.0;
                    if fl.x.abs() > 1200.0 {
                        fl.active = false;
                    }
                }
                if fl.active {
                    center_pos = (fl.x, fl.y);
                    center_alive = true;
                }
            }
            2 => {
                if !center_alive {
                    fl.active = false;
                } else {
                    if fl.phase >= 1 {
                        fl.phase = 2;
                        fl.angle += fl.rot_speed * dt;
                    }
                    let rad = fl.angle * core::f32::consts::PI / 180.0;
                    fl.x = center_pos.0 + cosf(rad) * 300.0;
                    fl.y = center_pos.1 + sinf(rad) * 300.0;
                }
            }
            _ => {
                if fl.phase == 2 {
                    fl.x += fl.vx * dt;
                    fl.y += fl.vy * dt;
                    if fl.x.abs() > 800.0 || fl.y.abs() > 500.0 {
                        fl.active = false;
                    }
                }
            }
        }
        state.devil.flames[i] = fl;
    }
}

pub(super) fn start_next_pattern(state: &mut GameState) {
    let pat = MAIN_PATTERNS[(state.devil.pattern_idx as usize) % MAIN_PATTERNS.len()];
    state.devil.pattern_idx = (state.devil.pattern_idx + 1) % (MAIN_PATTERNS.len() as u8);
    state.devil.sub_phase = 0;
    state.devil.state_timer = 0.0;
    state.enemy.anim_time = 0.0;

    match pat {
        0 => {
            if state.devil.spider_next {
                state.devil.spider_next = false;
                state.devil.boss_state = DEVIL_STATE_SPIDER;
                state.devil.body_anim = ANIM_SPIDER_START;
                state.devil.spider_attacks_left = 3 + (next_rand(&mut state.rng) % 3) as u8; // Random.Range(3, 6)
                state.devil.sfx_flags |= DEVIL_SFX_SPIDER_INTRO;
            } else {
                state.devil.spider_next = true;
                state.devil.boss_state = DEVIL_STATE_DRAGON;
                state.devil.body_anim = ANIM_DRAGON_START;
                state.devil.dragon_left = rand_bool(&mut state.rng);
                state.devil.dragon_state = 0;
                state.devil.sfx_flags |= DEVIL_SFX_DRAGON_START;
            }
        }
        1 => {
            state.devil.boss_state = DEVIL_STATE_CLAP;
            state.devil.body_anim = ANIM_RAM_START;
            state.devil.sfx_flags |= DEVIL_SFX_RAM_START;
        }
        _ => {
            state.devil.boss_state = DEVIL_STATE_PITCHFORK;
            state.devil.body_anim = ANIM_TRIDENT_START;
            state.devil.trident_parts_on = false;
        }
    }
}
