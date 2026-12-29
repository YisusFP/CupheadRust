//! game_init_<nivel>: arranque de cada jefe y nivel sobre game_init (vida, escena, camara).
use super::*;

/// Rumor Honeybottoms (Isla 3): plataformas sobre miel, policia, reina y avion.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_bee(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::bee::init(unsafe { &mut *state });
}

/// Lo que hay que dibujar de Rumor; devuelve 0 si el nivel no es este.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn bee_view(state: *const GameState, out: *mut levels::bee::BeeView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_BEE {
        return 0;
    }
    unsafe { out.write(levels::bee::BeeView::of(s)) };
    1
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

/// Rugged Ridge (run and gun de la Isla 3).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_mountain(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::mountain::init(unsafe { &mut *state });
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_funhouse(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_FUNHOUSE;
    levels::funhouse::init(s);
}

/// Perilous Piers (run and gun de la Isla 3, platforming_level_3_1).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_harbour(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_HARBOUR;
    levels::harbour::init(s);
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

/// Mausoleo de la isla 2.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_mausoleum_2(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_MAUSOLEUM_2;
    levels::mausoleum::init(s);
}

/// Mausoleo de la isla 3.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_mausoleum_3(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_MAUSOLEUM_3;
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

/// Almacenamiento estatico (`no_std`, sin `alloc`) del `LevelSpec` activo cargado desde `.chlvl`.
struct CustomSlot(core::cell::UnsafeCell<levels::custom::LevelSpec>);
unsafe impl Sync for CustomSlot {}
static CUSTOM_SLOT: CustomSlot = CustomSlot(core::cell::UnsafeCell::new(levels::custom::SAMPLE_SPEC));

/// Inicia un nivel custom (`LEVEL_CUSTOM`). Si `bytes` es null o `len == 0`, usa `SAMPLE_SPEC`.
/// Devuelve `0` en exito, `-1` si `state` es null o `-2` si el `.chlvl` es invalido.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_custom_bytes(state: *mut GameState, bytes: *const u8, len: usize, seed: u32) -> i32 {
    if state.is_null() || !levels::custom::FITS {
        return -1;
    }
    let spec: &'static levels::custom::LevelSpec = if bytes.is_null() || len == 0 {
        &levels::custom::SAMPLE_SPEC
    } else {
        let slice = unsafe { core::slice::from_raw_parts(bytes, len) };
        match levels::custom::decode_level(slice) {
            Ok(decoded) => {
                unsafe { *CUSTOM_SLOT.0.get() = decoded };
                unsafe { &*CUSTOM_SLOT.0.get() }
            }
            Err(_) => return -2,
        }
    };
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_CUSTOM;
    s.ground_y = spec.arena.ground_y;
    s.x = (spec.arena.min_x + 120.0).min(spec.arena.max_x);
    s.y = spec.arena.ground_y;
    s.cam_x = 0.0;
    levels::custom::init_with_difficulty(s, spec, levels::custom::Difficulty::from_index(s.difficulty));
    0
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_CUSTOM`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn custom_view(state: *const GameState, out: *mut levels::custom::CustomView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_CUSTOM {
        return 0;
    }
    unsafe { *out = levels::custom::CustomView::of(s) };
    1
}

/// Copia los limites y tipo de suelo de la arena de `LEVEL_CUSTOM`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn custom_arena(state: *const GameState, out: *mut levels::custom::ArenaSpec) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_CUSTOM {
        return 0;
    }
    unsafe { *out = levels::custom::game_ref(s).spec().arena };
    1
}

/// Beppi the Clown (Isla 2). La dificultad se cambia despues con `game_set_difficulty`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_clown(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::clown::init(unsafe { &mut *state });
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_CLOWN`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn clown_view(state: *const GameState, out: *mut levels::clown::ClownView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_CLOWN {
        return 0;
    }
    unsafe { *out = levels::clown::ClownView::of(s) };
    1
}

/// Baroness von Bon Bon (Isla 2). La dificultad se cambia despues con `game_set_difficulty`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_baroness(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::baroness::init(unsafe { &mut *state });
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_BARONESS`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn baroness_view(state: *const GameState, out: *mut levels::baroness::BaronessView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_BARONESS {
        return 0;
    }
    unsafe { *out = levels::baroness::BaronessView::of(s) };
    1
}

/// Werner Werman (Isla 3). La dificultad se cambia despues con `game_set_difficulty`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_mouse(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::mouse::init(unsafe { &mut *state });
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_MOUSE`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn mouse_view(state: *const GameState, out: *mut levels::mouse::MouseView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_MOUSE {
        return 0;
    }
    unsafe { *out = levels::mouse::MouseView::of(s) };
    1
}

/// Djimmi the Great (Isla 2, avion). La dificultad se cambia despues con `game_set_difficulty`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_djimmi(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::djimmi::init(unsafe { &mut *state });
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_DJIMMI`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn djimmi_view(state: *const GameState, out: *mut levels::djimmi::DjimmiView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_DJIMMI {
        return 0;
    }
    unsafe { *out = levels::djimmi::DjimmiView::of(s) };
    1
}

/// Wally Warbles (Isla 2, avion). La dificultad se cambia despues con `game_set_difficulty`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_wally(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::wally::init(unsafe { &mut *state });
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_WALLY`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn wally_view(state: *const GameState, out: *mut levels::wally::WallyView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_WALLY {
        return 0;
    }
    unsafe { *out = levels::wally::WallyView::of(s) };
    1
}

/// Cala Maria (Isla 3, avion). La dificultad se cambia despues con `game_set_difficulty`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_mermaid(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::mermaid::init(unsafe { &mut *state });
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_MERMAID`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn mermaid_view(state: *const GameState, out: *mut levels::mermaid::MermaidView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_MERMAID {
        return 0;
    }
    unsafe { *out = levels::mermaid::MermaidView::of(s) };
    1
}

/// Grim Matchstick (Isla 2). La dificultad se cambia despues con `game_set_difficulty`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_grim(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::grim::init(unsafe { &mut *state });
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_pirate(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::pirate::init(unsafe { &mut *state });
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_PIRATE`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn pirate_view(state: *const GameState, out: *mut levels::pirate::PirateView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_PIRATE {
        return 0;
    }
    unsafe { out.write(levels::pirate::PirateView::of(s)) };
    1
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_GRIM`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn grim_view(state: *const GameState, out: *mut levels::grim::GrimView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_GRIM {
        return 0;
    }
    unsafe { out.write(levels::grim::GrimView::of(s)) };
    1
}

/// Dr. Kahl's Robot (Isla 3). La dificultad se cambia despues con `game_set_difficulty`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_robot(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::robot::init(unsafe { &mut *state });
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_ROBOT`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn robot_view(state: *const GameState, out: *mut levels::robot::RobotView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_ROBOT {
        return 0;
    }
    unsafe { out.write(levels::robot::view(s)) };
    1
}

/// Sally Stageplay (Isla 3). La dificultad se cambia despues con `game_set_difficulty`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_sally(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::sally::init(unsafe { &mut *state });
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_SALLY`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn sally_view(state: *const GameState, out: *mut levels::sally::SallyView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_SALLY {
        return 0;
    }
    unsafe { out.write(levels::sally::SallyView::of(s)) };
    1
}

/// Phantom Express (`LEVEL_TRAIN`).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_train(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    levels::train::init(unsafe { &mut *state });
}

/// Copia la vista de dibujo del cuadro actual de `LEVEL_TRAIN`. Devuelve `1` si aplica, `0` si no.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn train_view(state: *const GameState, out: *mut levels::train::TrainView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_TRAIN {
        return 0;
    }
    unsafe { out.write(levels::train::TrainView::of(s)) };
    1
}

/// Funfair Fever (run and gun de la Isla 2).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_init_circus(state: *mut GameState, seed: u32) {
    if state.is_null() {
        return;
    }
    game_init(state, seed);
    let s = unsafe { &mut *state };
    s.level_id = LEVEL_CIRCUS;
    levels::circus::init(s);
}
