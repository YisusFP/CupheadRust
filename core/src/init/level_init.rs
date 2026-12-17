//! game_init_<nivel>: arranque de cada jefe y nivel sobre game_init (vida, escena, camara).
use super::*;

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
    s.x = -410.0;
    s.y = DEVIL_GROUND_Y;
    s.cam_x = (-410.0 / ARENA_BOUND_X) * 40.0;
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

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_forest(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_FOREST;
    levels::forest::init(s);
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_tree(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_TREE;
    levels::tree::init(s);
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_mausoleum(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_MAUSOLEUM;
    levels::mausoleum::init(s);
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_shmup_tutorial(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_SHMUP_TUTORIAL;
    levels::shmup_tutorial::init(s);
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_dice_gate(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_DICE_GATE;
    levels::dice_gate::init(s);
}

/// Posicion de la camara de Forest Follies (CupheadLevelCamera en modo Path) para el render.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn forest_camera(state: *const GameState, out_x: *mut f32, out_y: *mut f32) {
    if state.is_null() || out_x.is_null() || out_y.is_null() {
        return;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_FOREST {
        return;
    }
    let (x, y) = levels::forest::camera_pos(s);
    unsafe {
        *out_x = x;
        *out_y = y;
    }
}
