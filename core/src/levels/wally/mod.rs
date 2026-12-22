//! Wally Warbles (`scene_level_flying_bird`, Isla 2, nivel de avion), armado con las piezas de LevelKit sobre
//! `crate::plane`.
//!
//! Que hace cada archivo:
//! - `props.rs`: los valores de Unity por dificultad; `flow.rs`: el estado segun la vida y la lista de patrones;
//! - `house.rs`: el cuco en su casa (huevos, laseres, silbato y plumas); `flock.rs`: los pajaritos;
//! - `son.rs`: el hijo y su orbita de huevos; `stretcher.rs`: camilla, enfermeras y basura; `heart.rs`: el corazon;
//! - `shots.rs`: todos los proyectiles enemigos; `boxes.rs`: cajas de golpe; `poses.rs`: colliders por clip;
//! - `hits.rs`: dano, parry y contacto; `pweapons.rs`: armas del avion; `plane.rs`: el enganche del avion;
//! - `view.rs`: lo que hace falta para dibujar un cuadro.
//!
//! Fuentes: `FlyingBirdLevel*.cs`, `LevelProperties.FlyingBird`, prefabs, escena y eventos de los `.anim`; cajas,
//! trayectorias y tiempos calibrados contra las trazas de Steam `trace_flyingbird_20261221_*` (Regular).
//!
//! Aproximado o distinto de Unity:
//! - las plumas no salen en ninguna lista de patrones del C#; aqui son el ataque de la casilla `Default` (silbato);
//! - los pajaritos no disparan (`Shoot()` esta vacio en el C#); el ultimo de cada tanda es rosa;
//! - Simple y Expert no tienen traza: usan los mismos clips y sus valores del C#;
//! - las torretas (`active = false` siempre) no se portan.
use super::common::*;
use super::platform::Ease;
use super::seq::uwait;
use crate::plane::{PlanePlayer, projectiles::Arsenal};
use crate::types::*;

mod boxes;
mod flock;
mod flow;
mod heart;
mod hits;
mod house;
mod plane;
mod poses;
mod props;
mod pweapons;
mod shots;
mod son;
mod stretcher;
#[cfg(test)]
mod tests;
mod view;
use heart::HeartPart;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
use house::House;
// `update.rs`, `player/`, `weapons/` y `combat.rs` los llamaran al fusionar los jefes de avion (BITACORA_IA.md)
#[allow(unused_imports)]
pub use plane::{begin_frame, combat, end_frame, step_plane, step_super_paused, super_paused, sync_shrink_prev};
use props::{PROPS, Props};
#[allow(unused_imports)]
pub use pweapons::update as update_bullets;
use son::SonBird;
use stretcher::Stretcher;
#[allow(unused_imports)]
pub use view::{WallyPiece, WallyView};

/// `spawns.playerOne` de la escena.
pub const PLANE_START: (f32, f32) = (-300.0, 0.0);
/// El avion se limita solo con sus `PlaneBounds` (la pantalla); esto es para la tabla de enganches.
pub const X_BOUNDS: (f32, f32) = (-570.0, 610.0);
/// `Bird` en la escena.
const BIRD_START: (f32, f32) = (380.0, 71.0);

const N_SHOTS: usize = 56;
const N_FLOCK: usize = 10;

/// Donde esta el jefe grande (`WallyState::form`).
const HOUSE: u8 = 0;
/// La casa muere donde esta (`BirdFall`: en Steam no llega a caer).
const FALLING: u8 = 1;
/// Fuera de escena: pelea el hijo.
const GONE: u8 = 2;
/// Vuelve en camilla.
const REVIVING: u8 = 3;
const STRETCHER: u8 = 4;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct WallyState {
    life: BossLife,
    difficulty: u8,
    /// Indice en `Props::states`.
    stage: u8,
    form: u8,
    /// A quien toco la ultima bala: 0 el jefe, 1 + i un pajarito.
    target: u8,
    /// `patternIndex` del estado actual.
    pattern: u8,
    /// Segundos antes de pedir el siguiente patron.
    idle: f32,
    x: f32,
    y: f32,
    house: House,
    flock: flock::FlockCtl,
    son: SonBird,
    bed: Stretcher,
    heart: HeartPart,
    birds: Pool<Minion, N_FLOCK>,
    shots: Pool<Proj, N_SHOTS>,
    pub(crate) plane: PlanePlayer,
    pub(crate) arsenal: Arsenal,
    /// Sonidos del jugador de este cuadro (bits `plane::sfx::PSFX_*`).
    psfx: u32,
    incr_playing: f32,
    meter_cards: u8,
    plane_intro: bool,
}

const _: () = assert!(core::mem::size_of::<WallyState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<WallyState>() <= 8);

fn game(state: &mut GameState) -> &mut WallyState {
    debug_assert_eq!(state.level_id, LEVEL_WALLY);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<WallyState>() }
}

fn game_ref(state: &GameState) -> &WallyState {
    debug_assert_eq!(state.level_id, LEVEL_WALLY);
    unsafe { &*state.level_data.as_ptr().cast::<WallyState>() }
}

fn boom(state: &mut GameState, x: f32, y: f32) {
    crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
}

/// Cuenta atras de una espera; true en el cuadro en que vence (o si ya vencio).
fn expired(timer: &mut f32, dt: f32) -> bool {
    *timer -= dt;
    *timer <= 1e-4
}

impl WallyState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let props = &PROPS[difficulty as usize];
        let mut plane = PlanePlayer::new();
        plane.spawn(PLANE_START.0, PLANE_START.1);
        let mut g = WallyState {
            life: BossLife::with_thresholds(props.hp, &[]),
            difficulty,
            stage: 0,
            form: HOUSE,
            target: 0,
            pattern: 0,
            idle: 1.0,
            x: BIRD_START.0,
            y: BIRD_START.1,
            house: House::default(),
            flock: flock::FlockCtl::default(),
            son: SonBird::default(),
            bed: Stretcher::default(),
            heart: HeartPart::default(),
            birds: Pool::default(),
            shots: Pool::default(),
            plane,
            arsenal: Arsenal::new(),
            psfx: 0,
            incr_playing: 0.0,
            meter_cards: 0,
            plane_intro: false,
        };
        g.enter_stage(rng);
        g.start_house(rng);
        g
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    /// Estado de `LevelProperties` en curso (`props::MAIN`..`REVIVAL`).
    fn state_id(&self) -> usize {
        self.props().states[self.stage as usize].1
    }

    /// Un cuadro de la pelea. `pos` es el `transform` del avion y `center` el centro de su caja.
    fn step(&mut self, state: &mut GameState, pos: (f32, f32), center: (f32, f32), dt: f32) {
        self.step_flow(state);
        match self.form {
            HOUSE => self.step_house(state, dt),
            FALLING => self.step_fall(state, dt),
            GONE => {}
            _ => self.step_stretcher(state, center, dt),
        }
        self.step_son(state, center, dt);
        self.step_heart(pos, dt);
        self.step_flock(pos, dt);
        self.step_shots(center, dt);
    }

    /// K.O.: el jefe cae y todo lo que lastima se apaga.
    fn clear_hazards(&mut self) {
        self.shots.clear();
        self.birds.clear();
        self.heart.on = false;
        self.son.eggs_t = -1.0;
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_WALLY;
    state.ground_y = crate::plane::SCREEN_BOUNDS.ground;
    (state.x, state.y) = PLANE_START;
    state.hp = 3;
    state.grounded = false;
    state.cam_x = 0.0;
    let mut g = WallyState::new(state.difficulty, &mut state.rng);
    g.plane.bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<WallyState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    sync_enemy(state, &g);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

fn sync_enemy(state: &mut GameState, g: &WallyState) {
    let (x, y, hw, hh) = g.target_box();
    g.life.sync_enemy(state, x, y, hw, hh);
    state.enemy.phase = g.stage;
}

/// Tarjetas READY?/WALLOP!: solo entra el avion; el cuco empieza con el combate.
pub fn update_intro(state: &mut GameState, dt: f32) {
    plane::step_intro(state, dt);
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    if g.life.dead {
        g.clear_hazards();
        let (x, y, ..) = g.target_box();
        g.life.tick(state, dt, x, y);
    } else {
        state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
        let pos = (g.plane.motor.x, g.plane.motor.y);
        let (cx, cy, ..) = g.plane.hurtbox();
        g.step(state, pos, (cx, cy), dt);
    }
    state.hp = g.plane.status.health;
    if g.plane.dead() {
        state.hp = 0;
        state.death_progress = g.life.death_progress();
    }
    sync_enemy(state, &g);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

pub fn camera_target(_: &GameState) -> f32 {
    0.0
}

pub fn platforms_before_player(_: &mut GameState) {}
