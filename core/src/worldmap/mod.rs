#[rustfmt::skip]
pub mod world1_colliders;

use crate::math::sqrtf;
use crate::rng::next_rand;
use world1_colliders::*;

mod collide;
use self::collide::resolve_map_collisions;
mod update;
pub use self::update::{map_init, map_update, map_update_gated};

pub const MAX_MAP_DUST: usize = 8;
pub const MAP_MOVE_SPEED: f32 = 2.5; // MapPlayerMotor.cs: SPEED = 2.5f
pub const MAP_CAM_HALF_W: f32 = 6.4; // CupheadMapCamera.cs: Ortho 3.6 -> 12.8 x 7.2
pub const MAP_CAM_HALF_H: f32 = 3.6;
pub const MAP_CAM_LERP: f32 = 6.0;
pub const MAP_WALK_CYCLE: f32 = 16.0 / 30.0; // 0.53333336s

// scene_map_world_1.unity: MapLevelLoader de cada nivel (posicion del objeto + interactionPoint,
// interactionDistance y returnPositions.singlePlayer).
pub const ENTRY_NONE: u8 = 0;
pub const ENTRY_VEGGIES: u8 = 1; // The Root Pack (Levels.Veggies)
pub const ENTRY_SLIME: u8 = 2; // Ruse of an Ooze (Levels.Slime)
pub const ENTRY_FROGS: u8 = 3; // Ribby and Croaks (Levels.Frogs)
pub const ENTRY_BLIMP: u8 = 4; // Hilda Berg (Levels.FlyingBlimp)
pub const ENTRY_FLOWER: u8 = 5; // Cagney Carnation (Levels.Flower)
pub const ENTRY_HOUSE: u8 = 6; // Elder Kettle's House (CupHouse)
pub const ENTRY_FOREST: u8 = 7; // Forest Follies (Levels.Platforming_Level_1_1)
pub const ENTRY_TREE: u8 = 8; // Treetop Trouble (Levels.Platforming_Level_1_2)
pub const ENTRY_SHOP: u8 = 9; // Porkrind's Emporium
pub const ENTRY_MAUSOLEUM: u8 = 10; // Mausoleum I
pub const ENTRY_SHMUP_TUT: u8 = 11; // Shmup Tutorial (Blueprint)
pub const ENTRY_DIE_HOUSE: u8 = 12; // Die House (King Dice)

pub const MAP_NPC_NONE: u8 = 0;
pub const MAP_NPC_APPLE: u8 = 1; // Appletraveller (+3 coins)
pub const MAP_NPC_MONEYMAN: u8 = 2; // CoinMoneyman
pub const MAP_NPC_CANTEEN: u8 = 3; // Canteen Hughes (Plane mini-bombs)
pub const MAP_NPC_AXEMAN: u8 = 4; // Axeman
pub const MAP_NPC_FISHGIRL: u8 = 5; // Fishgirl
pub const MAP_HIDDEN_COIN_POS: (f32, f32) = (10.54, 1.44);

pub const MAP_GATE_VEGGIES: u8 = 1 << 0; // Stairs 3
pub const MAP_GATE_SLIME: u8 = 1 << 1; // Stairs 1
pub const MAP_GATE_FOREST: u8 = 1 << 2; // Bridge 2
pub const MAP_GATE_TREE: u8 = 1 << 3; // Stairs 2
pub const MAP_GATE_FROGS: u8 = 1 << 4; // Bridge 3
pub const MAP_GATE_BLIMP: u8 = 1 << 5; // Stairs 5
pub const MAP_GATE_FLOWER: u8 = 1 << 6; // Stairs 4
pub const MAP_GATE_SHMUP_TUT: u8 = 1 << 7; // Bridge 4 (Blueprint)

struct MapEntry {
    id: u8,
    point: (f32, f32),
    distance: f32,
    ret: (f32, f32),
}

const ENTRIES: [MapEntry; 12] = [
    MapEntry { id: ENTRY_VEGGIES, point: (-3.28, -4.99), distance: 1.57, ret: (-1.64, -4.70) },
    MapEntry { id: ENTRY_SLIME, point: (0.57, 3.10), distance: 0.80, ret: (0.30, 2.28) },
    MapEntry { id: ENTRY_FROGS, point: (0.45, -8.71), distance: 1.28, ret: (0.52, -7.38) },
    MapEntry { id: ENTRY_BLIMP, point: (12.06, 8.25), distance: 1.64, ret: (11.37, 6.61) },
    MapEntry { id: ENTRY_FLOWER, point: (14.98, 2.04), distance: 1.00, ret: (14.09, 1.27) },
    MapEntry { id: ENTRY_HOUSE, point: (-13.75, 3.12), distance: 1.00, ret: (-13.40, 1.92) },
    // Entities/Platforming 1-1 y 1-2 (askDifficulty = 0: MapConfirmStartUI)
    MapEntry { id: ENTRY_FOREST, point: (-0.85, 1.35), distance: 0.66, ret: (-0.27, 0.88) },
    MapEntry { id: ENTRY_TREE, point: (6.77, 2.88), distance: 0.70, ret: (7.51, 2.66) },
    MapEntry { id: ENTRY_SHOP, point: (0.85, -1.26), distance: 1.00, ret: (-0.13, -1.89) },
    MapEntry { id: ENTRY_MAUSOLEUM, point: (10.72, -6.33), distance: 1.00, ret: (10.267, -7.367) },
    MapEntry { id: ENTRY_SHMUP_TUT, point: (6.71, 7.91), distance: 1.00, ret: (6.773, 7.017) },
    MapEntry { id: ENTRY_DIE_HOUSE, point: (17.25, -2.72), distance: 0.99, ret: (16.332, -3.267) },
];

// Posicion usada solo para partidas viejas que ya habian superado el primer nivel
const ROOT_PACK_ENTRY: (f32, f32) = (-1.64, -4.70);

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MapInput {
    pub move_x: i8,
    pub move_y: i8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MapDust {
    pub x: f32,
    pub y: f32,
    pub anim_time: f32,
    pub scale: f32,
    pub alpha: f32,
    pub active: bool,
    pub _pad0: u8,
    pub _pad1: u8,
    pub _pad2: u8,
}

#[repr(C)]
pub struct MapState {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub cam_x: f32,
    pub cam_y: f32,
    pub world_time: f32,
    pub anim_time: f32,
    pub dir: u8, // 0=Up, 1=DiagUp, 2=Side, 3=DiagDown, 4=Down
    pub flip_x: bool,
    pub walking: bool,
    pub step_sfx: u8, // 1 cuando ocurre WalkStepLeft / WalkStepRight en este tick
    pub dust: [MapDust; MAX_MAP_DUST],
    pub rng: u32,
}

const _: () = {
    assert!(core::mem::size_of::<MapInput>() == 2);
    assert!(core::mem::size_of::<MapDust>() == 24);
    assert!(core::mem::size_of::<MapState>() == 232);
};

fn clamp_cam(tx: f32, ty: f32) -> (f32, f32) {
    (
        tx.clamp(MAP_LEFT + MAP_CAM_HALF_W, MAP_RIGHT - MAP_CAM_HALF_W),
        ty.clamp(MAP_BOTTOM + MAP_CAM_HALF_H, MAP_TOP - MAP_CAM_HALF_H),
    )
}

/// Devuelve el nivel cuya zona de interaccion contiene al jugador (AbstractMapInteractiveEntity.PlayerWithinDistance).
///
/// # Safety
/// A non-null pointer must point to an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_entry_at(state: *const MapState) -> u8 {
    let Some(state) = (unsafe { state.as_ref() }) else { return ENTRY_NONE };
    let mut best = (ENTRY_NONE, f32::MAX);
    for e in &ENTRIES {
        let dx = state.x - e.point.0;
        let dy = state.y - e.point.1;
        let d2 = dx * dx + dy * dy;
        if d2 <= e.distance * e.distance && d2 < best.1 {
            best = (e.id, d2);
        }
    }
    best.0
}

/// Posicion a la que vuelve el jugador al salir del nivel (loader + returnPositions.singlePlayer).
///
/// # Safety
/// `x` and `y` must be null or valid for writes.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_entry_return_pos(id: u8, x: *mut f32, y: *mut f32) -> bool {
    let Some(e) = ENTRIES.iter().find(|e| e.id == id) else { return false };
    if let Some(x) = unsafe { x.as_mut() } {
        *x = e.ret.0;
    }
    if let Some(y) = unsafe { y.as_mut() } {
        *y = e.ret.1;
    }
    true
}

/// # Safety
/// A non-null pointer must point to an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_at_root_pack_entry(state: *const MapState) -> bool {
    unsafe { map_entry_at(state) == ENTRY_VEGGIES }
}

/// Reinicia el mapa y coloca al jugador en una posicion guardada (Map.CreatePlayers).
///
/// # Safety
/// A non-null pointer must uniquely reference an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_place_player(state: *mut MapState, x: f32, y: f32) {
    let Some(state) = (unsafe { state.as_mut() }) else { return };
    let seed = state.rng;
    map_init(state, seed);
    state.x = x.clamp(MAP_LEFT, MAP_RIGHT);
    state.y = y.clamp(MAP_BOTTOM, MAP_TOP);
    resolve_map_collisions(&mut state.x, &mut state.y, 0xFF);
    (state.cam_x, state.cam_y) = clamp_cam(state.x, state.y);
}

/// # Safety
/// A non-null pointer must uniquely reference an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_spawn_at_root_pack(state: *mut MapState) {
    let Some(state) = (unsafe { state.as_mut() }) else { return };
    let seed = state.rng;
    map_init(state, seed);
    state.x = ROOT_PACK_ENTRY.0;
    state.y = ROOT_PACK_ENTRY.1;
    (state.cam_x, state.cam_y) = clamp_cam(state.x, state.y);
}

fn rand_range(rng: &mut u32, min: f32, max: f32) -> f32 {
    let u = (next_rand(rng) & 0xFFFF) as f32 / 65535.0;
    min + (max - min) * u
}

/// NPC cercano al jugador en Isla 1 (MAP_NPC_*).
///
/// # Safety
/// A non-null pointer must point to an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_npc_at(state: *const MapState) -> u8 {
    let Some(s) = (unsafe { state.as_ref() }) else { return MAP_NPC_NONE };
    const NPCS: [(u8, f32, f32, f32); 5] = [
        (MAP_NPC_APPLE, -4.27, 0.94, 1.0),
        (MAP_NPC_MONEYMAN, 1.67, -4.47, 1.0),
        (MAP_NPC_CANTEEN, 4.66, 8.02, 1.0),
        (MAP_NPC_AXEMAN, 10.60, 0.77, 1.0),
        (MAP_NPC_FISHGIRL, 6.99, -7.89, 1.0),
    ];
    let mut best = (MAP_NPC_NONE, f32::MAX);
    for &(id, px, py, d) in &NPCS {
        let dx = s.x - px;
        let dy = s.y - py;
        let d2 = dx * dx + dy * dy;
        if d2 <= d * d && d2 < best.1 {
            best = (id, d2);
        }
    }
    best.0
}

/// Verdadero si el jugador pisa la moneda escondida de Isla 1 en (10.54, 1.44).
///
/// # Safety
/// A non-null pointer must point to an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_at_hidden_coin(state: *const MapState) -> bool {
    let Some(s) = (unsafe { state.as_ref() }) else { return false };
    let dx = s.x - MAP_HIDDEN_COIN_POS.0;
    let dy = s.y - MAP_HIDDEN_COIN_POS.1;
    dx * dx + dy * dy <= 0.75 * 0.75
}

#[cfg(test)]
mod tests;
