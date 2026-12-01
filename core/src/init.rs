// Extraido de lib.rs (sin cambios de logica).
use super::*;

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
        bullets: [Bullet { active: false, x: 0.0, y: 0.0, vx: 0.0, vy: 0.0 }; MAX_BULLETS],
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
            bg_carrots: [BgCarrot { active: false, x: 0.0, y: 0.0 }; MAX_BG_CARROTS],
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
        difficulty: DIFF_NORMAL,
        p_collider: PCOL_DEFAULT,
        _lpad2: 0,
        ground_y: GROUND_Y,
        devil: unsafe { core::mem::zeroed() },
        slime: unsafe { core::mem::zeroed() },
        level_data: [0; crate::levels::LEVEL_WORDS],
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

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_frogs(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_FROGS;
    s.ground_y = levels::frogs::FROGS_GROUND_Y;
    s.x = -420.0;
    s.y = levels::frogs::FROGS_GROUND_Y;
    levels::frogs::init(s);
    s.cam_x = 0.0; // camara fija: el salon de Ribby & Croaks cabe en una pantalla
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_flower(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_FLOWER;
    s.ground_y = levels::flower::GROUND_Y;
    s.x = levels::flower::PLAYER_START.0;
    s.y = levels::flower::GROUND_Y;
    levels::flower::init(s);
    s.cam_x = levels::flower::camera_target(s);
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_blimp(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_BLIMP;
    levels::blimp::init(s);
}

/// Fija la dificultad del combate (Level.Mode). Se llama justo despues de cualquier
/// game_init_*: el combate todavia esta en el intro, asi que ningun patron ha empezado.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_set_difficulty(state: *mut GameState, difficulty: u8) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    s.difficulty = difficulty.min(DIFF_HARD);
    if s.level_id == LEVEL_SLIME {
        levels::slime::apply_difficulty(s); // vida del timeline segun Level.Mode
    }
    if s.level_id == LEVEL_VEGGIES && s.enemy.phase == 0 {
        // LevelProperties.Veggies.Potato.hp: Easy 450 | Normal 360 | Hard 400
        let hp = levels::veggies::potato::props(s.difficulty).hp;
        s.enemy.hp = hp;
        s.enemy.max_hp = hp;
    }
}
