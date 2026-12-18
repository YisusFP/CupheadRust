// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

pub(super) fn update_throne_room(state: &mut GameState, dt: f32, phase_pending: bool) {
    match state.devil.boss_state {
        DEVIL_STATE_INTRO => {
            // la intro sigue si la pelea empieza antes de que termine (el primer ataque espera a Idle)
            state.enemy.anim_time -= dt; // update_ai ya lo avanzo; step_devil_intro lo hace otra vez
            step_devil_intro(state, 0.0, 0.0, dt);
        }
        DEVIL_STATE_IDLE => {
            // El codigo pide el ataque cuando acaba su espera; el Animator lo empieza al terminar la vuelta
            // de Idle (Has Exit Time). Si el pedido llega justo despues del final, espera otra vuelta.
            state.devil.body_anim = ANIM_IDLE;
            let ready_before = state.devil.hesitate_timer <= 0.0;
            state.devil.hesitate_timer -= dt;
            if !phase_pending && ready_before && idle_loop_ended(state.enemy.anim_time, dt, P1_IDLE_LOOP) {
                start_next_pattern(state);
            }
        }
        DEVIL_STATE_CLAP => {
            state.devil.state_timer += dt;
            match state.devil.sub_phase {
                0 => {
                    if state.devil.state_timer >= 28.0 / 24.0 {
                        state.devil.sub_phase = 1;
                        state.devil.body_anim = ANIM_RAM_LOOP;
                        state.enemy.anim_time = 0.0;
                        state.devil.state_timer = rand_float(&mut state.rng, 0.10, 0.50);
                        #[cfg(test)]
                        if let Some(d) = super::sync::ram_delay(0.775) {
                            // Golden Master: delay de Steam (0.20 + 0.375 + 0.20 s de brazos despues)
                            state.devil.state_timer = d.clamp(0.10, 0.50);
                        }
                    }
                }
                1 => {
                    state.devil.state_timer -= 2.0 * dt; // compensa el += dt de arriba: cuenta atras real
                    if state.devil.state_timer <= 0.0 {
                        state.devil.sub_phase = 2;
                        state.devil.arm_state = 1;
                        state.devil.arm_anim = ANIM_ARM_START;
                        state.devil.arm_timer = 0.0;
                        state.devil.arm_left_x = -1132.0;
                        state.devil.arm_right_x = 1126.0;
                    }
                }
                2 => {
                    state.devil.arm_timer += dt;
                    let u = (state.devil.arm_timer / 0.20).clamp(0.0, 1.0);
                    state.devil.arm_left_x = -1132.0 + (-416.0 - (-1132.0)) * u;
                    state.devil.arm_right_x = 1126.0 + (447.0 - 1126.0) * u;
                    if u > 0.85 && state.devil.arm_anim != ANIM_ARM_CLAP {
                        state.devil.arm_anim = ANIM_ARM_CLAP;
                    }
                    if state.devil.arm_timer >= 0.20 {
                        state.devil.sub_phase = 3;
                        state.devil.arm_state = 2;
                        state.devil.arm_anim = ANIM_ARM_CLAP;
                        state.devil.arm_timer = 0.0;
                        crate::vfx::trigger_shake(state, 20.0, 0.70);
                        state.devil.sfx_flags |= DEVIL_SFX_RAM_CLAP;
                    }
                }
                3 => {
                    state.devil.arm_timer += dt;
                    if state.devil.arm_timer >= 0.375 {
                        state.devil.sub_phase = 4;
                        state.devil.arm_state = 3;
                        state.devil.arm_anim = ANIM_ARM_END;
                        state.devil.arm_timer = 0.0;
                    }
                }
                4 => {
                    state.devil.arm_timer += dt;
                    let u = (state.devil.arm_timer / 0.20).clamp(0.0, 1.0);
                    state.devil.arm_left_x = -416.0 + (-1132.0 - (-416.0)) * u;
                    state.devil.arm_right_x = 447.0 + (1126.0 - 447.0) * u;
                    if state.devil.arm_timer >= 0.20 {
                        state.devil.arm_state = 0;
                        state.devil.sub_phase = 5;
                        state.devil.body_anim = ANIM_RAM_END;
                        state.enemy.anim_time = 0.0;
                        state.devil.state_timer = 0.0;
                        state.devil.sfx_flags |= DEVIL_SFX_RAM_END;
                    }
                }
                _ => {
                    if state.devil.state_timer >= 50.0 / 24.0 {
                        state.devil.body_anim = ANIM_IDLE;
                        state.devil.boss_state = DEVIL_STATE_IDLE;
                        state.devil.hesitate_timer = 0.0;
                        state.enemy.anim_time = 0.0;
                    }
                }
            }
        }
        DEVIL_STATE_SPIDER => {
            state.devil.state_timer += dt;
            match state.devil.sub_phase {
                0 => {
                    if state.devil.state_timer >= 60.0 / 24.0 {
                        state.devil.sub_phase = 1;
                        state.devil.body_anim = ANIM_SPIDER_LOOP;
                        state.enemy.anim_time = 0.0;
                        state.devil.spider_timer = rand_float(&mut state.rng, 0.30, 0.70);
                    }
                }
                1 => {
                    state.devil.spider_timer -= dt;
                    if state.devil.spider_timer <= 0.0 {
                        state.devil.spider_offset_idx =
                            ((state.devil.spider_offset_idx as usize + 1) % SPIDER_OFFSETS.len()) as u8;
                        let off = SPIDER_OFFSETS[state.devil.spider_offset_idx as usize];
                        state.devil.spider_x = (state.x + off).clamp(-620.0, 620.0);
                        state.devil.spider_y = 507.0;
                        state.devil.spider_active = true;
                        state.devil.spider_anim = ANIM_SPIDER_FALL;
                        state.devil.spider_timer = 0.0;
                        state.devil.sub_phase = 2;
                        state.devil.sfx_flags |= DEVIL_SFX_SPIDER_FALL;
                    }
                }
                2 => {
                    const DOWN_TIME: f32 = 520.0 / 805.0;
                    state.devil.spider_timer += dt;
                    state.devil.spider_y = ease_out_sine(507.0, -13.0, state.devil.spider_timer / DOWN_TIME);
                    if state.devil.spider_timer >= DOWN_TIME {
                        state.devil.spider_y = -13.0;
                        state.devil.spider_anim = ANIM_SPIDER_SPLAT;
                        state.devil.spider_timer = 0.0;
                        state.devil.sub_phase = 3;
                        state.devil.sfx_flags |= DEVIL_SFX_SPIDER_HIT;
                    }
                }
                3 => {
                    state.devil.spider_timer += dt;
                    if state.devil.spider_timer >= 14.0 / 24.0 {
                        state.devil.spider_anim = ANIM_SPIDER_UP;
                        state.devil.spider_timer = 0.0;
                        state.devil.sub_phase = 4;
                    }
                }
                4 => {
                    const UP_TIME: f32 = 520.0 / 1050.0;
                    state.devil.spider_timer += dt;
                    state.devil.spider_y = ease_in_sine(-13.0, 507.0, state.devil.spider_timer / UP_TIME);
                    if state.devil.spider_timer >= UP_TIME {
                        state.devil.spider_y = 507.0;
                        state.devil.spider_active = false;
                        state.devil.spider_attacks_left = state.devil.spider_attacks_left.saturating_sub(1);
                        if state.devil.spider_attacks_left > 0 {
                            state.devil.sub_phase = 1;
                            state.devil.spider_timer = rand_float(&mut state.rng, 0.30, 0.70);
                        } else {
                            state.devil.sub_phase = 5;
                            state.devil.body_anim = ANIM_SPIDER_END;
                            state.enemy.anim_time = 0.0;
                            state.devil.state_timer = 0.0;
                            state.devil.sfx_flags |= DEVIL_SFX_SPIDER_END;
                        }
                    }
                }
                _ => {
                    if state.devil.state_timer >= 40.0 / 24.0 {
                        state.devil.body_anim = ANIM_IDLE;
                        state.devil.boss_state = DEVIL_STATE_IDLE;
                        state.devil.hesitate_timer = 0.0; // spider_cr: hesitate a la par que Spider_End
                        state.enemy.anim_time = 0.0;
                    }
                }
            }
        }
        DEVIL_STATE_DRAGON => {
            state.devil.state_timer += dt;
            match state.devil.sub_phase {
                0 => {
                    if state.devil.state_timer >= 46.0 / 24.0 {
                        state.devil.sub_phase = 1;
                        state.devil.body_anim =
                            if state.devil.dragon_left { ANIM_DRAGON_LEFT } else { ANIM_DRAGON_RIGHT };
                        state.enemy.anim_time = 0.0;
                        state.devil.state_timer = 0.0;
                    }
                }
                1 => {
                    if state.devil.state_timer >= 5.0 / 24.0 {
                        state.devil.sub_phase = 2;
                        state.devil.body_anim =
                            if state.devil.dragon_left { ANIM_DRAGON_MID_L } else { ANIM_DRAGON_MID_R };
                        state.enemy.anim_time = 0.0;
                        state.devil.dragon_state = 1;
                        state.devil.dragon_timer = 0.0;
                        state.devil.dragon_x = if state.devil.dragon_left { -1639.0 } else { 1651.0 };
                        state.devil.dragon_y = -113.0;
                    }
                }
                2 => {
                    state.devil.dragon_timer += dt;
                    if state.devil.dragon_timer < 3.05 {
                        let dir = if state.devil.dragon_left { 1.0 } else { -1.0 };
                        state.devil.dragon_x += dir * 490.0 * dt;
                    } else {
                        state.devil.dragon_state = 2;
                    }
                    if state.devil.dragon_timer >= DRAGON_ATTACK_DURATION {
                        state.devil.dragon_state = 0;
                        state.devil.sub_phase = 3;
                        state.devil.body_anim = ANIM_DRAGON_END;
                        state.enemy.anim_time = 0.0;
                        state.devil.state_timer = 0.0;
                        state.devil.sfx_flags |= DEVIL_SFX_DRAGON_END;
                    }
                }
                _ => {
                    if state.devil.state_timer >= 49.0 / 24.0 {
                        state.devil.body_anim = ANIM_IDLE;
                        state.devil.boss_state = DEVIL_STATE_IDLE;
                        state.devil.hesitate_timer = 1.5;
                        state.enemy.anim_time = 0.0;
                    }
                }
            }
        }
        DEVIL_STATE_PITCHFORK => {
            let prev_t = state.devil.state_timer;
            state.devil.state_timer += dt;
            match state.devil.sub_phase {
                0 => {
                    if prev_t < 0.8333333 && state.devil.state_timer >= 0.8333333 {
                        state.devil.sfx_flags |= DEVIL_SFX_TRIDENT_START;
                    }
                    if prev_t < 1.125 && state.devil.state_timer >= 1.125 {
                        state.devil.sfx_flags |= DEVIL_SFX_TRIDENT_ATK;
                        state.devil.hesitate_timer = spawn_pitchfork_flames(state);
                    }
                    if state.devil.state_timer >= 28.0 / 24.0 {
                        state.devil.sub_phase = 1;
                        state.devil.body_anim = ANIM_TRIDENT_HEAD;
                        state.devil.trident_parts_on = true;
                        state.devil.trident_timer = 0.0;
                        state.enemy.anim_time = 0.0;
                    }
                }
                1 => {
                    state.devil.trident_timer += dt;
                    // FourFlameBouncer: la espera empieza cuando terminan los rebotes (pitchforkFourFlameBouncer_cr)
                    let bouncing = state.devil.flames.iter().any(|f| f.active && f.kind == 0 && f.bounces_left > 0);
                    if state.devil.hesitate_timer > 0.0 && !bouncing {
                        state.devil.hesitate_timer = (state.devil.hesitate_timer - dt).max(0.0);
                    }
                    if state.devil.trident_timer >= 1.375 {
                        state.devil.trident_parts_on = false;
                        state.devil.sub_phase = 2;
                        state.devil.body_anim = ANIM_TRIDENT_END;
                        state.enemy.anim_time = 0.0;
                        state.devil.trident_timer = 0.0;
                        state.devil.sfx_flags |= DEVIL_SFX_TRIDENT_END;
                    }
                }
                2 => {
                    state.devil.trident_timer += dt;
                    // FourFlameBouncer: la espera empieza cuando terminan los rebotes (pitchforkFourFlameBouncer_cr)
                    let bouncing = state.devil.flames.iter().any(|f| f.active && f.kind == 0 && f.bounces_left > 0);
                    if state.devil.hesitate_timer > 0.0 && !bouncing {
                        state.devil.hesitate_timer = (state.devil.hesitate_timer - dt).max(0.0);
                    }
                    if state.devil.trident_timer >= 22.0 / 24.0 {
                        state.devil.sub_phase = 3;
                        state.devil.body_anim = ANIM_IDLE;
                        state.enemy.anim_time = 0.0;
                    }
                }
                _ => {
                    let bouncers_busy =
                        state.devil.flames.iter().any(|f| f.active && f.kind == 0 && f.bounces_left > 0);
                    if !bouncers_busy {
                        if state.devil.hesitate_timer > 0.0 {
                            state.devil.hesitate_timer -= dt;
                        } else {
                            state.devil.sfx_flags |= DEVIL_SFX_PROJ_STOP;
                            state.devil.boss_state = DEVIL_STATE_IDLE;
                            state.devil.hesitate_timer = 0.0; // Idle ya corre desde el fin de Trident_End
                        }
                    }
                }
            }
        }
        _ => {
            let prev_d = state.devil.death_timer;
            state.devil.death_timer += dt;
            // Death_Start dura 3.875 s (el cuerpo se queda en el ultimo cuadro desde 2.625 mientras el
            // esqueleto TOP salta al foso); despues Death_Hole: piel, foso y muros de fuego (on_phase_2_cr)
            let auto_hole = {
                #[cfg(test)]
                {
                    !super::trace_assist::is_on()
                }
                #[cfg(not(test))]
                {
                    true
                }
            };
            if auto_hole && prev_d < 3.875 && state.devil.death_timer >= 3.875 {
                state.devil.body_anim = ANIM_DEATH_SKIN;
                state.enemy.anim_time = 0.0;
                state.devil.hole_open = true;
                state.devil.sfx_flags |= DEVIL_SFX_FIREWALL;
            }
            if state.devil.death_timer >= 3.8333333 {
                state.devil.go_sign_on = true;
            }
            if state.devil.hole_open && !state.level_won {
                if state.devil.firewall_left_x < -200.0 {
                    state.devil.firewall_left_x = (state.devil.firewall_left_x + 300.0 * dt).min(-200.0);
                }
                if state.devil.firewall_right_x > 200.0 {
                    state.devil.firewall_right_x = (state.devil.firewall_right_x - 300.0 * dt).max(200.0);
                }
            }
        }
    }
}
