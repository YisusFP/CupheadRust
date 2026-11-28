#![cfg_attr(target_os = "psp", no_std)]

mod combat;
pub mod intro;
mod levels;
mod math;
pub mod menu;
mod overworld;
mod player;
mod rng;
mod types;
mod vfx;
mod weapons;
pub mod worldmap;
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
                rot: 0.0,
            },
            bg_carrots: [BgCarrot {
                active: false,
                x: 0.0,
                y: 0.0,
            }; MAX_BG_CARROTS],
            carrot_homing_right: false,
            onion_drops: 0,
            _vpad0: 0,
            _vpad1: 0,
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
        parries_count: 0,
        super_used: 0,
        death_secret: false,
        intro_timer: 0.0,
        win_timer: 0.0,
        fight_time: 0.0,
        death_timer: 0.0,
        death_progress: 0.0,
        // RNG aparte para efectos visuales (temblor, piezas del rabano): asi no altera
        // la secuencia aleatoria que usan los patrones de los jefes.
        vfx_rng: (seed ^ 0x9E37_79B9) | 1,
        level_id: LEVEL_VEGGIES,
        _lpad0: 0,
        _lpad1: 0,
        _lpad2: 0,
        ground_y: GROUND_Y,
        devil: unsafe { core::mem::zeroed() },
        slime: unsafe { core::mem::zeroed() },
    };
    unsafe {
        core::ptr::write(state, init);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_devil(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_DEVIL;
    s.ground_y = DEVIL_GROUND_Y;
    s.x = -380.0;
    s.y = DEVIL_GROUND_Y;
    s.cam_x = (-380.0 / ARENA_BOUND_X) * 40.0;
    s.devil = levels::devil::init_devil_state(&mut s.rng);
    s.enemy = Enemy {
        alive: true,
        x: -18.0,
        y: 170.0,
        half_w: 67.4,
        half_h: 67.4,
        hp: levels::devil::DEVIL_NORMAL_HP,
        max_hp: levels::devil::DEVIL_NORMAL_HP,
        hit_flash: 0.0,
        anim_id: 0,
        anim_time: 0.0,
        shot_fired: false,
        burst_index: 0,
        phase: 0,
        beam_vx: 0.0,
        beam_vy: 0.0,
    };
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_slime(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_SLIME;
    s.ground_y = SLIME_GROUND_Y;
    s.x = -420.0;
    s.y = SLIME_GROUND_Y;
    levels::slime::init(s);
    s.x = -420.0;
    s.y = SLIME_GROUND_Y;
    s.cam_x = 0.0; // camara fija: la arena de Goopy cabe en una pantalla
}

fn step_potato_intro_anim(state: &mut GameState, prev_t: f32, cur_t: f32, dt: f32) {
    if cur_t < INTRO_POTATO_SPAWN {
        return;
    }
    if prev_t < INTRO_POTATO_SPAWN {
        state.sfx_flags |= SFX_POTATO_GROUND;
        state.enemy.anim_id = 4;
        state.enemy.anim_time = cur_t - INTRO_POTATO_SPAWN;
    } else {
        state.enemy.anim_time += dt;
    }
    // anim_level_veggies_potato_in.anim dura 1.3333s (0.875s de tierra + 0.4583s saliendo)
    if state.enemy.anim_id == 4 && state.enemy.anim_time >= (4.0 / 3.0) {
        state.enemy.anim_id = 0;
        state.enemy.anim_time = 0.0;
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
    state.veggies.onion_drops = 0;
    state.devil.sfx_flags = 0;
    state.devil.sfx_p3_flags = 0;
    state.slime.sfx_flags = 0;

    // Secuencia de inicio de pelea (Level.startBattle_cr):
    // En t=0..0.65s Cuphead espera en Idle; a t=0.4s habla el locutor y tiembla la tierra de la Papa;
    // en t=0.65s Cuphead hace su intro; a 1.9s sale "READY?" y a 2.8167s ("WALLOP!") se libera.
    if state.intro_state == INTRO_STATE_BATTLE {
        let prev_intro = state.intro_timer;
        state.intro_timer += dt;
        state.world_time += dt;
        if state.world_time >= 3600.0 {
            state.world_time -= 3600.0;
        }
        const PLAYER_INTRO_DELAY: f32 = 0.65;
        const PLAYER_INTRO_LEN: f32 = 28.0 / 24.0;
        if state.intro_timer < PLAYER_INTRO_DELAY {
            state.anim_id = 0;
            state.anim_time = state.intro_timer;
        } else if state.intro_timer < PLAYER_INTRO_DELAY + PLAYER_INTRO_LEN {
            state.anim_id = 40;
            state.anim_time = state.intro_timer - PLAYER_INTRO_DELAY;
        } else {
            state.anim_id = 0;
            state.anim_time = state.intro_timer - (PLAYER_INTRO_DELAY + PLAYER_INTRO_LEN);
        }
        if state.level_id == LEVEL_DEVIL {
            levels::devil::step_devil_intro(state, prev_intro, state.intro_timer, dt);
        } else if state.level_id == LEVEL_SLIME {
            // El Animator ya corre Intro -> Intro_Loop durante las tarjetas;
            // el salto se encola hasta el inicio del nivel (WALLOP!).
            levels::slime::update_battle_intro(state, dt);
        } else {
            step_potato_intro_anim(state, prev_intro, state.intro_timer, dt);
        }
        vfx::update_camera(state, dt);
        if state.intro_timer >= INTRO_CARD_START + INTRO_READY_LEN {
            state.intro_state = INTRO_STATE_SPAWN;
            state.intro_timer = 0.0;
            state.fight_time = 0.0;
        }
        return;
    }

    // KO: LevelEnd.win_cr pausa el juego mientras corre la tarjeta (1.125s) y luego sigue
    // contando hasta completar explosiones (2.3s) y el fade a WinScreen (3.0s).
    if state.level_won {
        let was_paused = state.win_timer < WIN_KO_LEN;
        state.win_timer += dt;
        if was_paused {
            return;
        }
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
    if state.hp > 0 && !state.level_won {
        state.fight_time += dt;
    }

    weapons::update_player_bullets(state, dt);
    weapons::update_ex_bullets(state, dt);
    if state.level_id == LEVEL_DEVIL && state.devil.underground && !state.level_won {
        levels::devil::step_devil_platforms(state, dt);
    }
    player::update_player(state, &sanitized_input, dt);
    if state.intro_state == INTRO_STATE_SPAWN {
        if state.level_id == LEVEL_DEVIL {
            levels::devil::step_devil_intro(state, 1.0, 1.0 + dt, dt);
        } else if state.level_id == LEVEL_SLIME {
            // El Animator no se pausa en la fase de aparicion: sigue Intro -> Intro_Loop
            // y el trigger Jump de OnLevelStart arranca el ciclo en cuanto termina.
            levels::slime::update(state, dt);
        } else {
            step_potato_intro_anim(state, INTRO_POTATO_SPAWN, INTRO_POTATO_SPAWN + dt, dt);
        }
        combat::update_combat(state, dt);
        state.intro_timer += dt;
        if state.intro_timer >= INTRO_SPAWN_DELAY {
            state.intro_state = INTRO_STATE_FIGHT;
            state.intro_timer = 0.0;
            state.enemy.anim_id = 0;
            state.enemy.anim_time = 0.0;
            state.enemy_fire_timer = 0.0;
        }
    } else {
        match state.level_id {
            LEVEL_DEVIL => levels::devil::update_ai(state, dt),
            LEVEL_SLIME => levels::slime::update(state, dt),
            _ => levels::veggies::update_ai(state, dt),
        }
        combat::update_combat(state, dt);
    }
    vfx::update_camera(state, dt);
    vfx::update_shake(state, dt);
    vfx::update_vfx(state, dt);
}
