// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

pub(super) fn spawn_imp(state: &mut GameState) {
    let from_left = state.devil.imp_from_left;
    state.devil.imp_from_left = !from_left;
    let dir: i8 = if from_left { 1 } else { -1 };
    // DevilLevelDemon.Create: Random.Range(0, 3) -> 0 asoma y salta (JumpOut), 1 asoma y sale corriendo
    // desde RunRoot (RunOut), 2 salta directo. La variante de asomarse (PeekVariation) es otro Range(0, 3).
    let roll = next_rand(&mut state.rng) % 3;
    let peek_var = (next_rand(&mut state.rng) % 3) as u8;
    let px = if from_left { -124.5 } else { 133.1 };
    let (ix, iy, st) = match roll {
        0 => (px, -97.1, peek_var),      // state_id 0..=2 = Peek A/B/C -> JumpOut
        1 => (px, -97.1, 10 + peek_var), // state_id 10..=12 = Peek A/B/C -> RunOut
        _ => {
            let jx = if from_left { -219.0 } else { 219.0 };
            (jx, -49.0, 3) // state_id 3 = JumpOut directo
        }
    };

    for imp in &mut state.devil.imps {
        if !imp.active {
            *imp = DevilImp {
                x: ix,
                y: iy,
                vx: 0.0,
                vy: 0.0,
                hp: 4.5,
                hit_flash: 0.0,
                anim_time: 0.0,
                wait_timer: 0.25, // Devil_Demon.prefab: frontWaitTime = 0.25f
                scale: 0.90,
                active: true,
                foreground: false,
                state_id: st,
                dir,
            };
            state.devil.sfx_flags |= DEVIL_SFX_IMP_SPAWN;
            break;
        }
    }
}

pub(super) fn update_imps(state: &mut GameState, dt: f32) {
    if state.devil.boss_state < DEVIL_STATE_END_P1 && !phase_change_requested(state) {
        state.devil.imp_timer -= dt;
        if state.devil.imp_timer <= 0.0 {
            state.devil.imp_timer += 4.5;
            spawn_imp(state);
        }
    }

    for i in 0..MAX_DEVIL_IMPS {
        let mut imp = state.devil.imps[i];
        if !imp.active {
            continue;
        }
        let prev_anim_t = imp.anim_time;
        imp.anim_time += dt;
        if imp.hit_flash > 0.0 {
            imp.hit_flash = (imp.hit_flash - dt).max(0.0);
        }
        match imp.state_id {
            10..=12 => {
                // Peek -> RunOut: StartMoving sin haber saltado coloca al diablillo en RunRoot
                let dur = if imp.state_id == 10 { 27.0 / 24.0 } else { 21.0 / 24.0 };
                if imp.anim_time >= dur {
                    imp.anim_time = 0.0;
                    imp.x = if imp.dir > 0 { -5.0 } else { 5.0 }; // Left/RightDemonRunRoot (level37)
                    imp.y = -53.0;
                    let (px, py) = if imp.dir > 0 { (-893.0, -25.0) } else { (893.0, -25.0) };
                    let dx = px - imp.x;
                    let dy = py - imp.y;
                    let len = sqrtf(dx * dx + dy * dy).max(1.0);
                    imp.vx = (dx / len) * 550.0;
                    imp.vy = (dy / len) * 550.0;
                    imp.state_id = 4;
                    state.devil.sfx_flags |= DEVIL_SFX_IMP_SPAWN; // StartMoving: devil_imp_spawn
                }
            }
            0..=2 => {
                // Peek A (27f), B (21f), C (21f) @ 24fps -> pasa a JumpOut
                let dur = if imp.state_id == 0 { 27.0 / 24.0 } else { 21.0 / 24.0 };
                if imp.anim_time >= dur {
                    imp.state_id = 3;
                    imp.anim_time = 0.0;
                    imp.x = if imp.dir > 0 { -219.0 } else { 219.0 };
                    imp.y = -49.0;
                }
            }
            3 => {
                // JumpOut: 10 frames @ 24fps = 0.4167s -> BgRun hacia PillarDestination
                if imp.anim_time >= 10.0 / 24.0 {
                    imp.state_id = 4;
                    imp.anim_time = 0.0;
                    let (px, py) = if imp.dir > 0 { (-893.0, -25.0) } else { (893.0, -25.0) };
                    let dx = px - imp.x;
                    let dy = py - imp.y;
                    let len = sqrtf(dx * dx + dy * dy).max(1.0);
                    imp.vx = (dx / len) * 550.0;
                    imp.vy = (dy / len) * 550.0;
                }
            }
            4 => {
                // Corriendo por el fondo detras de las columnas hacia el borde
                imp.x += imp.vx * dt;
                imp.y += imp.vy * dt;
                imp.scale = (imp.scale - 0.10 * dt).max(0.78);
                if imp.x.abs() > 860.0 {
                    imp.state_id = 5;
                    imp.wait_timer = 0.25;
                }
            }
            5 => {
                // Espera tras el pilar antes de irrumpir en primer plano
                imp.wait_timer -= dt;
                if imp.wait_timer <= 0.0 {
                    imp.state_id = 6;
                    imp.foreground = true;
                    imp.scale = 1.0;
                    imp.anim_time = 0.0;
                    imp.x = if imp.dir > 0 { -849.0 } else { 849.0 };
                    imp.y = -164.9;
                    imp.vx = (imp.dir as f32) * 550.0;
                    imp.vy = 0.0;
                }
            }
            _ => {
                // Corriendo por la arena en primer plano (color morado original completo!)
                imp.x += imp.vx * dt;
                const STEP_CYCLE: f32 = 15.0 / 24.0;
                let a = prev_anim_t % STEP_CYCLE;
                let b = a + dt;
                if (a < 0.042 && b >= 0.042) || (a < 0.333 && b >= 0.333) {
                    state.devil.sfx_flags |= DEVIL_SFX_IMP_STEP;
                }
                if (imp.dir > 0 && imp.x > 880.0) || (imp.dir < 0 && imp.x < -880.0) {
                    imp.active = false;
                }
            }
        }
        state.devil.imps[i] = imp;
    }
}
