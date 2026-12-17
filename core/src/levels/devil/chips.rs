// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

pub(super) fn update_p3_chips_and_hazards(state: &mut GameState, dt: f32) {
    // 1. Spawner continuo de fichas de poker en llamas (DevilLevelGiantHead.fireballs_cr: delay=3.5s)
    state.devil.chip_timer -= dt;
    if state.devil.chip_timer <= 0.0 {
        let mut found_plat = None;
        for _ in 0..MAX_DEVIL_PLATS {
            let idx = state.devil.chip_plat_idx as usize;
            state.devil.chip_plat_idx = if state.devil.chip_from_right {
                ((idx + MAX_DEVIL_PLATS - 1) % MAX_DEVIL_PLATS) as u8
            } else {
                ((idx + 1) % MAX_DEVIL_PLATS) as u8
            };
            if state.devil.plats[idx].state_id != 5 {
                found_plat = Some(idx);
                break;
            }
        }
        if let Some(pidx) = found_plat {
            spawn_p3_hazard(
                state,
                DevilP3Hazard {
                    x: PLAT_X[pidx],
                    y: 500.0, // DevilLevelFireball.SPAWN_Y
                    vx: 0.0,
                    vy: -215.0, // fallSpeed = 215, fallAcceleration = 515
                    origin_x: pidx as f32,
                    origin_y: 0.0,
                    timer: 0.0,
                    anim_time: 0.0,
                    active: true,
                    parryable: false,
                    kind: HAZ_CHIP,
                    sub_state: 0,
                },
            );
            state.devil.chip_timer = 3.5;
        } else {
            state.devil.chip_timer = 0.5;
        }
    }

    // 2. Actualizar todos los proyectiles y peligros de Fases 2-4
    for i in 0..MAX_DEVIL_HAZARDS {
        let mut h = state.devil.hazards[i];
        if !h.active {
            continue;
        }
        h.anim_time += dt;

        match h.kind {
            HAZ_CHIP => {
                h.vy -= 515.0 * dt;
                h.y += h.vy * dt;
                // Romperse en pedazos al chocar con su plataforma o caer al fondo
                let pidx = (h.origin_x as usize).min(MAX_DEVIL_PLATS - 1);
                let pl = state.devil.plats[pidx];
                let hit_plat = pl.state_id != 5 && contact::chip_bottom(&h) <= pl.y + PLAT_TOP_OFF;
                if hit_plat || h.y < -560.0 {
                    h.active = false;
                    state.devil.hazards[i] = h;
                    if hit_plat {
                        let py = pl.y + PLAT_TOP_OFF + 12.0;
                        crate::vfx::spawn_vfx(state, VFX_GROUND_DUST, 0, h.x, py, 0.0, 0.0, 0.0, 0.0, 1);
                        const CHIP_VX: [f32; 4] = [-240.0, -95.0, 95.0, 240.0];
                        const CHIP_VY: [f32; 4] = [400.0, 470.0, 460.0, 390.0];
                        for s in 0..4u8 {
                            spawn_p3_hazard(
                                state,
                                DevilP3Hazard {
                                    x: h.x,
                                    y: py,
                                    vx: CHIP_VX[s as usize],
                                    vy: CHIP_VY[s as usize],
                                    origin_x: 0.0,
                                    origin_y: 0.0,
                                    timer: 0.0,
                                    anim_time: 0.0,
                                    active: true,
                                    parryable: false,
                                    kind: HAZ_CHIP_PIECE,
                                    sub_state: s,
                                },
                            );
                        }
                    }
                    continue;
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
            HAZ_BOMB => {
                // DevilLevelBomb: 0.5s saliendo +-300px -> 2.2s Lissajous (200*sin(2t), 100*sin(5t)) -> Explode!
                if (h.sub_state & 0x01) == 0 {
                    h.timer += dt;
                    let u = (h.timer / 0.50).clamp(0.0, 1.0);
                    let target_x = h.origin_x + h.vx * 300.0;
                    h.x = h.origin_x + (target_x - h.origin_x) * u;
                    if h.timer >= 0.50 {
                        h.origin_x = target_x;
                        h.vx = if (h.sub_state & 0x02) != 0 { -1.0 } else { 1.0 };
                        h.timer = 0.0;
                        h.sub_state |= 0x01;
                    }
                } else {
                    h.timer += dt;
                    let sx = if h.vx >= 0.0 { 1.0 } else { -1.0 };
                    let sy = if h.vy >= 0.0 { 1.0 } else { -1.0 };
                    h.x = h.origin_x + sinf(h.timer * 2.0 * sx) * 200.0;
                    h.y = h.origin_y + sinf(h.timer * 5.0 * sy) * 100.0;
                    if h.timer >= 2.20 {
                        let ex = h.x;
                        let ey = h.y;
                        h.active = false;
                        state.devil.hazards[i] = h;
                        state.devil.sfx_p3_flags |= DEVIL_P3_SFX_BOMB_EXPLO;
                        crate::vfx::trigger_shake(state, 22.0, 0.65);
                        spawn_p3_hazard(
                            state,
                            DevilP3Hazard {
                                x: ex,
                                y: ey,
                                vx: 0.0,
                                vy: 0.0,
                                origin_x: 0.0,
                                origin_y: 0.0,
                                timer: 0.0,
                                anim_time: 0.0,
                                active: true,
                                parryable: false,
                                kind: HAZ_BOMB_EXPLO,
                                sub_state: 0,
                            },
                        );
                        continue;
                    }
                }
            }
            HAZ_BOMB_EXPLO => {
                contact::update_explosion(&mut h);
            }
            HAZ_AXE => {
                // DevilLevelSkull (Golden Axe): Start (34/60=0.5667s) -> 0.75s hacia pies del jugador @ 315 px/s -> espiral @ 165 deg/s, 198 px/s
                if h.sub_state == 0 {
                    if h.anim_time >= 34.0 / 60.0 {
                        let dx = state.x - h.x;
                        let dy = state.y - h.y;
                        let len = sqrtf(dx * dx + dy * dy).max(1.0);
                        h.vx = (dx / len) * 315.0;
                        h.vy = (dy / len) * 315.0;
                        h.origin_x = atan2f(dy, dx);
                        h.origin_y = if rand_bool(&mut state.rng) { 1.0 } else { -1.0 };
                        h.timer = 0.0;
                        h.sub_state = 1;
                    }
                } else if h.sub_state == 1 {
                    h.timer += dt;
                    h.x += h.vx * dt;
                    h.y += h.vy * dt;
                    if h.timer >= 0.75 {
                        h.vx = h.x; // spiralOrigin.x
                        h.vy = h.y; // spiralOrigin.y
                        h.timer = 0.0;
                        h.sub_state = 2;
                    }
                } else {
                    h.timer += dt;
                    let rot_rad = h.origin_x + h.origin_y * (165.0 * core::f32::consts::PI / 180.0) * h.timer;
                    let dist = 198.0 * h.timer;
                    h.x = h.vx + cosf(rot_rad) * dist;
                    h.y = h.vy + sinf(rot_rad) * dist;
                    if h.x.abs() > 1350.0 || h.y.abs() > 950.0 {
                        h.active = false;
                    }
                }
            }
            HAZ_SKULL => {
                // DevilLevelHandProjectile: move = false durante los primeros 12 cuadros (0.20s)
                if h.anim_time >= 0.20 {
                    h.x += h.vx * dt;
                }
                if h.x.abs() > 1100.0 {
                    h.active = false;
                }
            }
            _ => {
                // HAZ_TEAR: cae a speed = 465 px/s, rosa parreable!
                h.y -= 465.0 * dt;
                if h.y < -620.0 {
                    h.active = false;
                }
            }
        }

        state.devil.hazards[i] = h;
    }
}
