use crate::levels::veggies::spawn_enemy_bullet;
use crate::math::sqrtf;
use crate::rng::next_rand;
use crate::types::*;

const EYE_X: f32 = -9.0;
const EYE_Y: f32 = 280.3;

fn reset_bg_wave(state: &mut GameState) {
    state.veggies.carrot_bg_target = 4 + (next_rand(&mut state.rng) % 2) as i32;
    state.veggies.carrot_bg_count = 0;
    state.enemy_fire_timer = 0.0;
    // VeggiesLevelCarrot.carrot_cr(): mindmeld_start suena al iniciar cada ola de fondo
    state.sfx_flags |= SFX_CARROT_MIND;
}

// Espera entre ataques de rayo: 6.8s + Random(0, 1.2s)
fn next_beam_delay(rng: &mut u32) -> f32 {
    6.8 + (next_rand(rng) % 1201) as f32 * 0.001
}

pub fn start_fight(state: &mut GameState) {
    state.veggies.carrot_beam_state = 0;
    state.veggies.carrot_beam_timer = next_beam_delay(&mut state.rng);
    state.enemy_shot_count = 0;
    reset_bg_wave(state);
}

fn spawn_bg_carrot(state: &mut GameState, side: f32) {
    let rx = 150.0 + (next_rand(&mut state.rng) % 451) as f32;
    for bg in &mut state.veggies.bg_carrots {
        if !bg.active {
            bg.active = true;
            bg.x = side * rx;
            bg.y = -360.0;
            break;
        }
    }
}

fn update_bg_carrots(state: &mut GameState, dt: f32) {
    if state.veggies.carrot_bg_count < state.veggies.carrot_bg_target {
        state.enemy_fire_timer -= dt;
        if state.enemy_fire_timer <= 0.0 {
            let side = if state.veggies.carrot_bg_count % 2 == 0 { -1.0 } else { 1.0 };
            spawn_bg_carrot(state, side);
            state.veggies.carrot_bg_count += 1;
            state.enemy_fire_timer = 1.2;
        }
    }

    const HOMING_X: [f32; 4] = [300.0, 400.0, 500.0, 600.0];
    for i in 0..MAX_BG_CARROTS {
        if !state.veggies.bg_carrots[i].active {
            continue;
        }
        state.veggies.bg_carrots[i].y += 550.0 * dt;
        if state.veggies.bg_carrots[i].y > 720.0 {
            state.veggies.bg_carrots[i].active = false;
            // VeggiesLevelCarrot.GetHomingRoot(): alterna izquierda/derecha en cada lanzamiento
            // de forma persistente entre tandas (empieza a la izquierda).
            let side = if state.veggies.carrot_homing_right { 1.0 } else { -1.0 };
            state.veggies.carrot_homing_right = !state.veggies.carrot_homing_right;
            let rx = HOMING_X[(next_rand(&mut state.rng) % 4) as usize];
            spawn_enemy_bullet(
                &mut state.enemy_bullets,
                2,
                false,
                4.0,
                side * rx,
                611.0,
                0.0,
                -250.0,
            );
        }
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    update_bg_carrots(state, dt);

    state.veggies.carrot_beam_timer -= dt;
    if state.veggies.carrot_beam_timer > 0.0 {
        return;
    }

    match state.veggies.carrot_beam_state {
        0 => {
            state.enemy.anim_id = 3; // CARROT_ATTACK_START
            state.enemy.anim_time = 0.0;
            state.veggies.carrot_beam_state = 1;
            state.veggies.carrot_beam_timer = 0.417;
            state.enemy_shot_count = 0;
        }
        1 => {
            state.enemy.anim_id = 1; // CARROT_SHOOT
            state.enemy.anim_time = 0.0;
            state.veggies.carrot_beam_state = 2;
            state.veggies.carrot_beam_timer = 0.75;
        }
        2 => {
            state.veggies.carrot_spark_timer = 0.75;
            state.veggies.carrot_beam_state = 3;
            state.veggies.carrot_beam_timer = 0.75;
        }
        3 => {
            let (player_cy, _, _) =
                player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);
            let dx = state.x - EYE_X;
            let dy = player_cy - EYE_Y;
            let dist = sqrtf(dx * dx + dy * dy).max(1.0);
            state.enemy.beam_vx = (dx / dist) * 800.0;
            state.enemy.beam_vy = (dy / dist) * 800.0;
            state.veggies.carrot_beam_state = 4;
            state.veggies.carrot_beam_timer = 0.0;
            fire_ring(state);
        }
        4 => {
            fire_ring(state);
        }
        _ => {
            // Fin de anim_level_veggies_carrot_attack_end (0.375s) -> vuelve a Idle
            state.enemy.anim_id = 0;
            state.enemy.anim_time = 0.0;
            state.veggies.carrot_beam_state = 0;
            state.veggies.carrot_beam_timer = next_beam_delay(&mut state.rng);
            state.enemy_shot_count = 0;
            reset_bg_wave(state);
        }
    }
}

fn fire_ring(state: &mut GameState) {
    if state.enemy_shot_count >= 15 {
        // Pausa de 0.10s tras el 15.º anillo antes de Trigger("AttackEnd")
        state.enemy.anim_id = 6; // CARROT_ATTACK_END (0.375s)
        state.enemy.anim_time = 0.0;
        state.veggies.carrot_beam_state = 5;
        state.veggies.carrot_beam_timer = 0.375;
        return;
    }

    state.sfx_flags |= SFX_CARROT_BEAM;
    state.enemy_shot_count += 1;
    spawn_enemy_bullet(
        &mut state.enemy_bullets,
        3,
        false,
        0.0,
        EYE_X,
        EYE_Y,
        state.enemy.beam_vx,
        state.enemy.beam_vy,
    );

    if state.enemy_shot_count >= 15 {
        state.veggies.carrot_beam_timer = 0.10;
    } else if state.enemy_shot_count % 5 == 0 {
        // VeggiesLevelCarrot.rings_cr: 0.10s tras el 5.º anillo + bulletDelay * 0.5 (0.75s) = 0.85s
        state.veggies.carrot_beam_state = 2;
        state.veggies.carrot_beam_timer = 0.85;
    } else {
        state.veggies.carrot_beam_timer = 0.10;
    }
}
