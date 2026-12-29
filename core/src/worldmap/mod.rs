#[rustfmt::skip]
pub mod world1_colliders;
#[rustfmt::skip]
pub mod world2_data;
#[rustfmt::skip]
pub mod world3_data;
#[rustfmt::skip]
pub mod world4_data;

use crate::math::sqrtf;
use crate::rng::next_rand;
use world1_colliders::*;

mod camera;
mod collide;
use self::collide::{passage_order, resolve_map_collisions, start_order};
mod update;
pub use self::update::{map_init, map_init_world, map_update, map_update_gated};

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

// scene_map_world_2.unity (world2_data.rs)
pub const ENTRY_BARONESS: u8 = 13; // Baroness Von Bon Bon (Levels.Baroness)
pub const ENTRY_DJIMMI: u8 = 14; // Djimmi the Great (Levels.FlyingGenie)
pub const ENTRY_CLOWN: u8 = 15; // Beppi the Clown (Levels.Clown)
pub const ENTRY_GRIM: u8 = 16; // Grim Matchstick (Levels.Dragon)
pub const ENTRY_WALLY: u8 = 17; // Wally Warbles (Levels.FlyingBird)
pub const ENTRY_CIRCUS: u8 = 18; // Funfair Fever (Levels.Platforming_Level_2_1)
pub const ENTRY_FUNHOUSE: u8 = 19; // Funhouse Frazzle (Levels.Platforming_Level_2_2)
pub const ENTRY_SHOP_2: u8 = 20; // Porkrind's Emporium
pub const ENTRY_MAUSOLEUM_2: u8 = 21; // Mausoleum II
pub const ENTRY_DIE_HOUSE_1: u8 = 22; // MapSceneLoader: vuelve a Inkwell Isle One
pub const ENTRY_DIE_HOUSE_2: u8 = 23; // MapDiceGateSceneLoader: paso a Inkwell Isle Three

// scene_map_world_3.unity (world3_data.rs)
pub const ENTRY_BEE: u8 = 24; // Rumor Honeybottoms (Levels.Bee)
pub const ENTRY_PIRATE: u8 = 25; // Captain Brineybeard (Levels.Pirate)
pub const ENTRY_SALLY: u8 = 26; // Sally Stageplay (Levels.SallyStagePlay)
pub const ENTRY_MOUSE: u8 = 27; // Werner Werman (Levels.Mouse)
pub const ENTRY_ROBOT: u8 = 28; // Dr. Kahl's Robot (Levels.Robot)
pub const ENTRY_MERMAID: u8 = 29; // Cala Maria (Levels.FlyingMermaid)
pub const ENTRY_TRAIN: u8 = 30; // Phantom Express (Levels.Train)
pub const ENTRY_HARBOUR: u8 = 31; // Perilous Piers (Levels.Platforming_Level_3_1)
pub const ENTRY_MOUNTAIN: u8 = 32; // Rugged Ridge (Levels.Platforming_Level_3_2)
pub const ENTRY_SHOP_3: u8 = 33; // Porkrind's Emporium
pub const ENTRY_MAUSOLEUM_3: u8 = 34; // Mausoleum III
pub const ENTRY_DIE_HOUSE_3: u8 = 35; // MapSceneLoader: vuelve a Inkwell Isle Two
pub const ENTRY_HELL_GATE: u8 = 36; // MapSceneLoader: paso a Inkwell Hell

// scene_map_world_4.unity (world4_data.rs)
pub const ENTRY_DICE_PALACE: u8 = 37; // el casino: King Dice (Levels.DicePalaceMain)
pub const ENTRY_DEVIL: u8 = 38; // la torre: el Diablo (Levels.Devil)
pub const ENTRY_HELL_EXIT: u8 = 39; // MapSceneLoader: vuelve a Inkwell Isle Three

pub const MAP_NPC_NONE: u8 = 0;
pub const MAP_NPC_APPLE: u8 = 1; // Appletraveller (+3 coins)
pub const MAP_NPC_MONEYMAN: u8 = 2; // CoinMoneyman
pub const MAP_NPC_CANTEEN: u8 = 3; // Canteen Hughes (Plane mini-bombs)
pub const MAP_NPC_AXEMAN: u8 = 4; // Axeman
pub const MAP_NPC_FISHGIRL: u8 = 5; // Fishgirl
pub const MAP_NPC_CIRCUSGIRL: u8 = 6; // Gingerbread (Isla 2, +1 coin tras atajo)
pub const MAP_NPC_QUARTET: u8 = 7; // Barbershop Quartet (Isla 2)
pub const MAP_NPC_LOSTBARBER: u8 = 8; // Barbershop/d (Isla 2)
pub const MAP_NPC_SCHOLAR: u8 = 9; // Scholar (Isla 2)
pub const MAP_NPC_QUADRATUS: u8 = 10; // Quadratus (Isla 2, conteo de muertes)
pub const MAP_NPC_JUGGLER: u8 = 11; // Juggler (Isla 2, +1 coin por 4 parries)
pub const MAP_NPC_CANTEEN_2: u8 = 12; // Canteen Hughes (Isla 2)
pub const MAP_NPC_PIRATEGIRL: u8 = 13; // Pirategirl (Isla 3)
pub const MAP_NPC_WOLFGANG: u8 = 14; // Radiohead / Wolfgang (Isla 3)
pub const MAP_NPC_LUDWIG: u8 = 15; // Phonograph / Ludwig (Isla 3)
pub const MAP_NPC_PROFESSIONAL: u8 = 16; // Forkington / Professional (Isla 3)
pub const MAP_NPC_PACIFIST: u8 = 17; // Turtle / Pacifist (Isla 3)
pub const MAP_HIDDEN_COIN_POS: (f32, f32) = (10.54, 1.44);

// Lo que la historia movio en el mapa. Va en los bits altos de `unlocked_gates`, donde no hay compuertas.
pub const MAP_STORY_CHIP: u16 = 1 << 14; // MapNPCAxeman: vencida la isla 1, Chip se corre a positionAfterWorld1
pub const MAP_STORY_QUARTET: u16 = 1 << 15; // MapNPCLostBarbershop: el cuarto barbero ya volvio con los suyos
const MAP_CHIP: (f32, f32) = (10.60, 0.77);
const MAP_CHIP_AFTER: (f32, f32) = (10.96, 0.52);

pub const MAP_GATE_VEGGIES: u16 = 1 << 0; // Stairs 3
pub const MAP_GATE_SLIME: u16 = 1 << 1; // Stairs 1
pub const MAP_GATE_FOREST: u16 = 1 << 2; // Bridge 2
pub const MAP_GATE_TREE: u16 = 1 << 3; // Stairs 2
pub const MAP_GATE_FROGS: u16 = 1 << 4; // Bridge 3
pub const MAP_GATE_BLIMP: u16 = 1 << 5; // Stairs 5
pub const MAP_GATE_FLOWER: u16 = 1 << 6; // Stairs 4
pub const MAP_GATE_SHMUP_TUT: u16 = 1 << 7; // Bridge 4 (Blueprint)

// Compuertas de la isla 2: el mismo bit abre el paso y levanta la bandera del nivel.
pub const MAP2_GATE_BARONESS: u16 = 1 << 0; // cortina de la carpa de dulces
pub const MAP2_GATE_DJIMMI: u16 = 1 << 1; // letrero del camino del genio
pub const MAP2_GATE_CLOWN: u16 = 1 << 2; // cortina de la carpa de Beppi
pub const MAP2_GATE_GRIM: u16 = 1 << 3; // arcoiris del dragon
pub const MAP2_GATE_WALLY: u16 = 1 << 4; // arcoiris de la pajarera
pub const MAP2_GATE_CIRCUS: u16 = 1 << 5; // puente 2-1
pub const MAP2_GATE_FUNHOUSE: u16 = 1 << 6; // puente 2-2

// Compuertas de la isla 3. Las nueve primeras son un nivel cada una; la ultima la abre cualquiera de dos.
pub const MAP3_GATE_BEE: u16 = 1 << 0; // porton de la ciudad
pub const MAP3_GATE_PIRATE: u16 = 1 << 1; // puente levadizo del muelle
pub const MAP3_GATE_SALLY: u16 = 1 << 2; // cordon del puente al casino
pub const MAP3_GATE_MOUSE: u16 = 1 << 3; // vallas de la calle
pub const MAP3_GATE_ROBOT: u16 = 1 << 4; // puerta de la cochera
pub const MAP3_GATE_MERMAID: u16 = 1 << 5; // escalera de caracol
pub const MAP3_GATE_TRAIN: u16 = 1 << 6; // barrera del tren
pub const MAP3_GATE_HARBOUR: u16 = 1 << 7; // escalera del parque (3-1)
pub const MAP3_GATE_MOUNTAIN: u16 = 1 << 8; // escalera del pueblo (3-2)
pub const MAP3_GATE_THEATRE: u16 = 1 << 9; // porton del teatro (SharedMapGate: Sally o Werner)

// Inkwell Hell. El segundo bit no abre nada: solo levanta la bandera del Diablo.
pub const MAP4_GATE_DICE: u16 = 1 << 0; // porton de la torre del Diablo
pub const MAP4_GATE_DEVIL: u16 = 1 << 1;

pub struct EntryDef {
    id: u8,
    point: (f32, f32),
    distance: f32,
    ret: (f32, f32),
}

/// Cuando existe un colisionador respecto a su compuerta.
#[derive(Clone, Copy, PartialEq)]
pub enum When {
    Always,
    Open,
    Closed,
}

/// Todas las compuertas abiertas.
pub const ALL_GATES: u16 = u16::MAX;

impl When {
    fn holds(self, gate: u16, unlocked: u16) -> bool {
        match self {
            When::Always => true,
            When::Open => unlocked & gate != 0,
            When::Closed => unlocked & gate == 0,
        }
    }
}

pub struct Wall {
    gate: u16,
    when: When,
    points: &'static [[f32; 2]],
}

pub struct Circle {
    gate: u16,
    when: When,
    x: f32,
    y: f32,
    r: f32,
}

/// MapLayerChanger: linea que cambia el orden de dibujo del jugador (sortingOrder; negativo: detras de la montana).
pub struct Passage {
    order: i16,
    gate: u16,
    when: When,
    points: &'static [[f32; 2]],
}

/// MapZoomOut: dentro de `area` la camara se aleja hasta `max` segun lo cerca que este el jugador del objeto (x, y).
pub struct ZoomOut {
    x: f32,
    y: f32,
    area: (f32, f32, f32, f32), // centro y medios lados del BoxCollider2D
    max: f32,
}

/// ChangeLightingZone: dentro de `area` el jugador va de `min` (en el objeto) a su color normal (a `reach` de el).
pub struct Shade {
    x: f32,
    y: f32,
    area: (f32, f32, f32, f32),
    reach: f32,
    min: f32,
}

/// Una isla cuyos datos salen enteros de su escena (world2_data.rs, world3_data.rs y world4_data.rs).
struct Isle {
    bounds: (f32, f32, f32, f32), // izquierda, derecha, abajo, arriba
    spawn: (f32, f32),
    walls: &'static [Wall],
    circles: &'static [Circle],
    passages: &'static [Passage],
    entries: &'static [EntryDef],
    coin: (f32, f32, f32),
    zoom: Option<ZoomOut>,
    shade: Option<Shade>,
}

macro_rules! isle {
    ($data:ident) => {
        Isle {
            bounds: ($data::LEFT, $data::RIGHT, $data::BOTTOM, $data::TOP),
            spawn: $data::SPAWN,
            walls: $data::WALLS,
            circles: $data::CIRCLES,
            passages: $data::PASSAGES,
            entries: $data::ENTRIES,
            coin: $data::COIN,
            zoom: None,
            shade: None,
        }
    };
}
static ISLES: [Isle; 3] = [
    isle!(world2_data),
    isle!(world3_data),
    Isle { zoom: Some(world4_data::ZOOM), shade: Some(world4_data::SHADE), ..isle!(world4_data) },
];

/// Los datos de la isla 2 o 3 o del infierno (4). La 1 es anterior y lleva los suyos aparte.
fn isle(world: u8) -> Option<&'static Isle> {
    ISLES.get((world as usize).checked_sub(2)?)
}

const ENTRIES: [EntryDef; 12] = [
    EntryDef { id: ENTRY_VEGGIES, point: (-3.28, -4.99), distance: 1.57, ret: (-1.64, -4.70) },
    EntryDef { id: ENTRY_SLIME, point: (0.57, 3.10), distance: 0.80, ret: (0.30, 2.28) },
    EntryDef { id: ENTRY_FROGS, point: (0.45, -8.71), distance: 1.28, ret: (0.52, -7.38) },
    EntryDef { id: ENTRY_BLIMP, point: (12.06, 8.25), distance: 1.64, ret: (11.37, 6.61) },
    EntryDef { id: ENTRY_FLOWER, point: (14.98, 2.04), distance: 1.00, ret: (14.09, 1.27) },
    EntryDef { id: ENTRY_HOUSE, point: (-13.75, 3.12), distance: 1.00, ret: (-13.40, 1.92) },
    // Entities/Platforming 1-1 y 1-2 (askDifficulty = 0: MapConfirmStartUI)
    EntryDef { id: ENTRY_FOREST, point: (-0.85, 1.35), distance: 0.66, ret: (-0.27, 0.88) },
    EntryDef { id: ENTRY_TREE, point: (6.77, 2.88), distance: 0.70, ret: (7.51, 2.66) },
    EntryDef { id: ENTRY_SHOP, point: (0.85, -1.26), distance: 1.00, ret: (-0.13, -1.89) },
    EntryDef { id: ENTRY_MAUSOLEUM, point: (10.72, -6.33), distance: 1.00, ret: (10.267, -7.367) },
    EntryDef { id: ENTRY_SHMUP_TUT, point: (6.71, 7.91), distance: 1.00, ret: (6.773, 7.017) },
    EntryDef { id: ENTRY_DIE_HOUSE, point: (17.25, -2.72), distance: 0.99, ret: (16.332, -3.267) },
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
    pub world: u8,    // 1 a 4: isla que se recorre (4: el infierno)
    pub hidden: bool, // detras de la montana (MapLayerChanger)
    pub over: u8,     // orden de dibujo que le dejo un MapLayerChanger; 0: se ordena por su altura
    pub shade: u8,    // SpriteRenderer.color del jugador (gris): 255 menos en la cueva del infierno
    pub ortho: f32,   // CupheadMapCamera.orthographicSize: media altura de lo que se ve
}

const _: () = {
    assert!(core::mem::size_of::<MapInput>() == 2);
    assert!(core::mem::size_of::<MapDust>() == 24);
    assert!(core::mem::size_of::<MapState>() == 240);
};

/// Limites de la isla: izquierda, derecha, abajo, arriba (Map.cameraProperties.bounds).
fn bounds(world: u8) -> (f32, f32, f32, f32) {
    isle(world).map_or((MAP_LEFT, MAP_RIGHT, MAP_BOTTOM, MAP_TOP), |i| i.bounds)
}

fn entries(world: u8) -> &'static [EntryDef] {
    isle(world).map_or(&ENTRIES, |i| i.entries)
}

fn clamp_cam(world: u8, tx: f32, ty: f32) -> (f32, f32) {
    let (left, right, bottom, top) = bounds(world);
    (
        tx.clamp(left + MAP_CAM_HALF_W, right - MAP_CAM_HALF_W),
        ty.clamp(bottom + MAP_CAM_HALF_H, top - MAP_CAM_HALF_H),
    )
}

// Entradas de la escena cuyo destino todavia no existe: no ofrecen entrar.
const NOT_BUILT: [u8; 2] = [ENTRY_MAUSOLEUM_2, ENTRY_MAUSOLEUM_3];

/// Devuelve el nivel cuya zona de interaccion contiene al jugador (AbstractMapInteractiveEntity.PlayerWithinDistance).
///
/// # Safety
/// A non-null pointer must point to an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_entry_at(state: *const MapState) -> u8 {
    let Some(state) = (unsafe { state.as_ref() }) else { return ENTRY_NONE };
    let mut best = (ENTRY_NONE, f32::MAX);
    for e in entries(state.world).iter().filter(|e| !NOT_BUILT.contains(&e.id)) {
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
    let Some(e) = (1..=4).flat_map(entries).find(|e| e.id == id) else { return false };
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
    let (seed, world) = (state.rng, state.world);
    map_init_world(state, seed, world);
    let (left, right, bottom, top) = bounds(world);
    state.x = x.clamp(left, right);
    state.y = y.clamp(bottom, top);
    resolve_map_collisions(world, &mut state.x, &mut state.y, ALL_GATES);
    state.over = start_order(world, state.x, state.y);
    state.shade = 255; // el de la entrada de la isla, que puso map_init_world, no vale aqui
    camera::shade(state);
    (state.cam_x, state.cam_y) = clamp_cam(world, state.x, state.y);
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
    (state.cam_x, state.cam_y) = clamp_cam(1, state.x, state.y);
}

fn rand_range(rng: &mut u32, min: f32, max: f32) -> f32 {
    let u = (next_rand(rng) & 0xFFFF) as f32 / 65535.0;
    min + (max - min) * u
}

/// NPC cercano al jugador (MAP_NPC_*), en las islas 1, 2 y 3; en el infierno no hay (scene_map_world_*.unity): posicion del objeto +
/// interactionPoint e interactionDistance de su MapDialogueInteraction. `unlocked_gates` trae los bits MAP_STORY_*.
///
/// # Safety
/// A non-null pointer must point to an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_npc_at(state: *const MapState, unlocked_gates: u16) -> u8 {
    let Some(s) = (unsafe { state.as_ref() }) else { return MAP_NPC_NONE };
    const NPCS_W1: &[(u8, f32, f32, f32)] = &[
        (MAP_NPC_APPLE, -4.27, 0.94, 1.0),
        (MAP_NPC_MONEYMAN, 1.67, -4.47, 1.0),
        (MAP_NPC_CANTEEN, 4.66, 8.02, 1.0),
        (MAP_NPC_AXEMAN, MAP_CHIP.0, MAP_CHIP.1, 1.0),
        (MAP_NPC_FISHGIRL, 6.99, -7.89, 1.0),
    ];
    const NPCS_W2: &[(u8, f32, f32, f32)] = &[
        (MAP_NPC_CIRCUSGIRL, -9.422, 0.986, 0.8),
        (MAP_NPC_QUARTET, -1.690, -6.411, 1.27),
        (MAP_NPC_LOSTBARBER, -14.453, 0.346, 0.56),
        (MAP_NPC_SCHOLAR, -0.656, 6.061, 1.0),
        (MAP_NPC_QUADRATUS, 9.200, -8.040, 2.62),
        (MAP_NPC_JUGGLER, 7.985, 2.255, 1.0),
        (MAP_NPC_CANTEEN_2, -8.047, -2.448, 1.0),
    ];
    const NPCS_W3: &[(u8, f32, f32, f32)] = &[
        (MAP_NPC_PIRATEGIRL, -3.241, -13.363, 1.0),
        (MAP_NPC_WOLFGANG, -5.470, 4.731, 1.0),
        (MAP_NPC_LUDWIG, -9.570, -2.475, 1.0),
        (MAP_NPC_PROFESSIONAL, -5.308, -4.045, 1.0),
        (MAP_NPC_PACIFIST, 8.706, -4.087, 1.0),
    ];
    let npcs = match s.world {
        2 => NPCS_W2,
        3 => NPCS_W3,
        4 => &[],
        _ => NPCS_W1,
    };
    let mut best = (MAP_NPC_NONE, f32::MAX);
    for &(id, mut px, mut py, d) in npcs {
        match id {
            MAP_NPC_LOSTBARBER if unlocked_gates & MAP_STORY_QUARTET != 0 => continue,
            MAP_NPC_AXEMAN if unlocked_gates & MAP_STORY_CHIP != 0 => (px, py) = MAP_CHIP_AFTER,
            _ => {}
        }
        let dx = s.x - px;
        let dy = s.y - py;
        let d2 = dx * dx + dy * dy;
        if d2 <= d * d && d2 < best.1 {
            best = (id, d2);
        }
    }
    best.0
}

/// MapSecretAchievementUnlocker: verdadero si el jugador toca la linea de un pasadizo secreto. Vale el de cualquier isla
/// (el logro FoundSecretPassage que mira MapNPCCircusgirl).
///
/// # Safety
/// A non-null pointer must point to an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_in_secret_passage(state: *const MapState) -> bool {
    let Some(s) = (unsafe { state.as_ref() }) else { return false };
    let lines: &[[[f32; 2]; 2]] = match s.world {
        2 => &[[[6.869, 5.870], [6.854, 7.646]], [[-10.191, 4.398], [-10.206, 6.174]]],
        3 => &[[[-9.456, 5.848], [-9.455, 4.277]]],
        4 => &[],
        _ => &[[[5.028, 6.190], [5.027, 6.474]]],
    };
    lines.iter().any(|&[[ax, ay], [bx, by]]| {
        let (dx, dy) = (bx - ax, by - ay);
        let t = (((s.x - ax) * dx + (s.y - ay) * dy) / (dx * dx + dy * dy)).clamp(0.0, 1.0);
        let (vx, vy) = (s.x - ax - t * dx, s.y - ay - t * dy);
        vx * vx + vy * vy <= MAP_PLAYER_RADIUS * MAP_PLAYER_RADIUS
    })
}

/// Verdadero si el jugador pisa la moneda escondida de su isla: (10.54, 1.44) en la 1 y MapCoin de la escena en las otras.
///
/// # Safety
/// A non-null pointer must point to an initialized map state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn map_at_hidden_coin(state: *const MapState) -> bool {
    let Some(s) = (unsafe { state.as_ref() }) else { return false };
    // MapCoin.OnTriggerEnter2D: circulo de la moneda contra el del jugador.
    let (x, y, reach) = match isle(s.world) {
        Some(isle) => (isle.coin.0, isle.coin.1, isle.coin.2 + MAP_PLAYER_RADIUS),
        None => (MAP_HIDDEN_COIN_POS.0, MAP_HIDDEN_COIN_POS.1, 0.75),
    };
    let dx = s.x - x;
    let dy = s.y - y;
    dx * dx + dy * dy <= reach * reach
}

#[cfg(test)]
mod tests;
