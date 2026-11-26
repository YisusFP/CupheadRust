#![cfg_attr(target_os = "psp", no_std)]

mod combat;
mod levels;
mod math;
mod player;
mod rng;
mod types;
mod vfx;
mod weapons;
pub use types::*;

#[cfg(all(not(test), target_os = "psp"))]
#[panic_handler]
fn panic(_info: &core::panic::PanicInfo) -> ! {
    loop {}
}

#[cfg(test)]
mod tests;

// Los punteros vienen de C++ y se validan contra null; clippy no puede saberlo.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    let init = GameState {
        x: -370.0,
        y: GROUND_Y,
        y_norm: 0.0,
        grounded: true,
        jump_holding: false,
        jump_timer: 0.0,
        facing: 1,
        dash_timer: 0.0,
        dash_dir: 1,
        dash_cooldown: 0.0,
        air_dash_used: false,
        locked: false,
        ducking: false,
        aim_x: 1,
        aim_y: 0,
        fire_timer: 0.0,
        bullets: [Bullet {
            active: false,
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
        }; MAX_BULLETS],
        enemy: Enemy {
            alive: true,
            x: 400.65,
            y: -30.43,
            half_w: 152.89,
            half_h: 285.52,
            hp: 360.0,
            max_hp: 360.0,
            hit_flash: 0.0,
            anim_id: 4,
            anim_time: 0.0,
            shot_fired: false,
            burst_index: 0,
            phase: 0,
            beam_vx: 0.0,
            beam_vy: 0.0,
        },
        hp: 3,
        hit_stun_timer: 0.0,
        hit_dir: 0,
        invuln_timer: 0.0,
        enemy_fire_timer: 0.0,
        enemy_shot_count: 0,
        enemy_bullets: [EnemyBullet {
            active: false,
            parryable: false,
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
            kind: 0,
            hp: 0.0,
            anim_time: 0.0,
            death_delay: 0.0,
        }; MAX_ENEMY_BULLETS],
        parry_ready: true,
        parry_timer: 0.0,
        anim_id: 0,
        anim_time: 0.0,
        sfx_flags: 0,
        rng: if seed != 0 { seed } else { 0x12345678 },
        shot_wave_idx: 0,
        is_shooting: false,
        level_won: false,
        world_time: 0.0,
        hitstop_timer: 0.0,
        buffer_timer: INPUT_BUFFER_TIME,
        buffered_input: 0,
        veggies: VeggiesState {
            carrot_beam_state: 0,
            onion_pattern_idx: 0,
            onion_passive: false,
            onion_sad_pending: false,
            carrot_spark_timer: 0.0,
            carrot_beam_timer: 0.0,
            onion_happy_timer: 0.0,
            onion_right_timer: 0.0,
            onion_left_idx: 0,
            onion_right_idx: 0,
            onion_left_pink: 4,
            onion_right_pink: 4,
            onion_cry_target: 8,
            carrot_bg_count: 0,
            carrot_bg_target: 4,
            radish: Radish {
                active: false,
                dead: false,
                anim_id: 0,
                facing: 1,
                x: 0.0,
                y: -186.0,
                vx: 0.0,
                hp: 0.0,
                max_hp: 230.0,
                timer: 0.0,
                anim_time: 0.0,
                hit_flash: 0.0,
            },
            bg_carrots: [BgCarrot {
                active: false,
                x: 0.0,
                y: 0.0,
            }; MAX_BG_CARROTS],
        },
        shake_x: 0.0,
        shake_y: 0.0,
        shake_timer: 0.0,
        shake_duration: 0.0,
        shake_amount: 0.0,
        cam_x: (-370.0 / ARENA_BOUND_X) * 40.0,
        vfx: [Vfx {
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
            anim_time: 0.0,
            gravity: 0.0,
            rot: 0.0,
            rot_speed: 0.0,
            kind: 0,
            variant: 0,
            active: false,
            facing: 1,
        }; MAX_VFX],
        super_meter: 0.0,
        ex_timer: 0.0,
        ex_fired: false,
        ex_air_able: true,
        ex_aim_x: 1,
        ex_aim_y: 0,
        ex_bullets: [ExBullet {
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
            anim_time: 0.0,
            total_damage: 0.0,
            boss_cd: 0.0,
            radish_cd: 0.0,
            freeze_timer: 0.0,
            active: false,
            dead: false,
            _pad0: 0,
            _pad1: 0,
        }; MAX_EX_BULLETS],
        turn_timer: 0.0,
        duck_trans_timer: 0.0,
        intro_state: INTRO_STATE_BATTLE,
        _intro_pad: [0; 3],
        intro_timer: 0.0,
        win_timer: 0.0,
        // RNG aparte para efectos visuales (temblor, piezas del rabano): asi no altera
        // la secuencia aleatoria que usan los patrones de los jefes.
        vfx_rng: (seed ^ 0x9E37_79B9) | 1,
    };
    unsafe {
        core::ptr::write(state, init);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_update(state: *mut GameState, input: *const InputState, dt: f32) {
    if state.is_null() || input.is_null() || !dt.is_finite() || dt <= 0.0 {
        return;
    }
    let dt = dt.min(0.1);
    let state = unsafe { &mut *state };
    let raw_in = unsafe { &*input };
    let sanitized_input = InputState {
        move_x: raw_in.move_x.clamp(-1, 1),
        move_y: raw_in.move_y.clamp(-1, 1),
        ..*raw_in
    };

    state.sfx_flags = 0;

    // Secuencia de inicio de pelea (Level.startBattle_cr): el jugador esta bloqueado y el
    // jefe no existe hasta OnLevelStart + 1s (veggiesPattern_cr / potatoStart_cr).
    if state.intro_state != INTRO_STATE_FIGHT {
        state.intro_timer += dt;
        vfx::update_camera(state, dt);
        if state.intro_state == INTRO_STATE_BATTLE {
            if state.intro_timer >= INTRO_CARD_START + INTRO_CARD_LEN {
                state.intro_state = INTRO_STATE_SPAWN;
                state.intro_timer = 0.0;
            }
        } else if state.intro_timer >= INTRO_SPAWN_DELAY {
            state.intro_state = INTRO_STATE_FIGHT;
            state.intro_timer = 0.0;
            state.enemy.anim_id = 4; // empieza el intro de la papa
            state.enemy.anim_time = 0.0;
        }
        return;
    }

    // KO: LevelEnd.win_cr pausa el juego mientras corre la tarjeta (1.125s)
    if state.level_won && state.win_timer < WIN_KO_LEN {
        state.win_timer += dt;
        return;
    }

    if state.hitstop_timer > 0.0 {
        state.hitstop_timer -= dt;
        state.buffer_timer += dt;
        vfx::update_parry_hitstop(state, dt);
        if state.hitstop_timer < INPUT_BUFFER_TIME {
            player::buffer_inputs(state, &sanitized_input);
        }
        return;
    }

    state.world_time += dt;
    if state.world_time >= 3600.0 {
        state.world_time -= 3600.0;
    }

    weapons::update_player_bullets(state, dt);
    weapons::update_ex_bullets(state, dt);
    player::update_player(state, &sanitized_input, dt);
    levels::veggies::update_ai(state, dt);
    combat::update_combat(state, dt);
    vfx::update_camera(state, dt);
    vfx::update_shake(state, dt);
    vfx::update_vfx(state, dt);
}
