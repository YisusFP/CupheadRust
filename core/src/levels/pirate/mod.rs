//! Capitan Brineybeard (Isla 3, `LEVEL_PIRATE`), armado con las piezas de LevelKit.
//!
//! - `defs.rs` / `props.rs`: `LevelProperties.Pirate` por dificultad;
//! - `director.rs`: el orden de ataques (`piratePattern_cr`);
//! - `gunner.rs` (pirata y canon), `barrel.rs`, `shark.rs`, `squid.rs`, `dogfish.rs`, `boat.rs`;
//! - `hits.rs`: cajas, dano, parry y contacto; `view.rs`: `PirateView`, lo que hace falta para dibujar.
//!
//! Fuentes: `PirateLevel*.cs`, `scene_level_pirate.unity`, prefabs y `.anim`. Calibrado contra
//! `trace_pirate_20261221_{223119,223312}` (Normal). Sin medir en Steam: Simple y Experto (salen del C#).
//! Simple no tiene transformacion del barco: se gana al vaciar la vida del pirata.
use super::common::*;
use super::proj::unit_to;
use crate::math::cosf;
use crate::types::*;

mod barrel;
mod boat;
mod defs;
mod director;
mod dogfish;
mod gunner;
mod hits;
mod props;
mod shark;
mod squid;
#[cfg(test)]
mod tests;
mod view;
use barrel::BarrelState;
use boat::{BoatState, N_SHOTS};
use defs::Props;
use director::Director;
use dogfish::{DogFish, N_DOGS};
use gunner::{Gunner, N_BALLS, N_BULLETS};
pub use hits::{apply_damage, circle_hits, hits_player, try_parry, vulnerable};
use props::PROPS;
use shark::Shark;
use squid::{Ink, N_BLOBS, Squid};
#[allow(unused_imports)]
pub use view::{PirateShot, PirateView};

/// Muros de la arena (Steam: x del jugador entre -615 y 228).
pub const X_BOUNDS: (f32, f32) = (-615.0, 228.0);
/// `Level_Ground`.
pub const FLOOR: f32 = -241.0;
const PLAYER_START: (f32, f32) = (-290.0, FLOOR);
/// `PingPong` del balanceo en el primer cuadro (Steam: barco en y = -132.6, bajando).
const BOB_PHASE: f32 = 0.249;

/// Cuadros de un `WaitForSeconds`.
fn frames(secs: f32) -> u16 {
    (secs * 60.0 + 0.5) as u16
}

/// Igual, redondeando hacia arriba (esperas de fracciones de cuadro).
fn frames_up(secs: f32) -> u16 {
    ((secs * 60.0 + 0.999) as u16).max(1)
}

/// A quien toco la ultima bala.
#[repr(C)]
#[derive(Clone, Copy, PartialEq)]
enum Target {
    Boss,
    Squid,
    Dog(u8),
    Shark,
    Barrel,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct PirateState {
    life: BossLife,
    difficulty: u8,
    target: Target,
    /// `PeekLevelSecondsPassed` en cuadros (balanceo).
    frame: u32,
    dir: Director,
    gunner: Gunner,
    barrel: BarrelState,
    shark: Shark,
    squid: Squid,
    ink: Ink,
    blobs: Pool<Proj, N_BLOBS>,
    dogs: Pool<DogFish, N_DOGS>,
    /// El periscopio ya entro.
    scope: bool,
    boat: BoatState,
}

const _: () = assert!(core::mem::size_of::<PirateState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<PirateState>() <= 8);

fn game(state: &mut GameState) -> &mut PirateState {
    debug_assert_eq!(state.level_id, LEVEL_PIRATE);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<PirateState>() }
}

fn game_ref(state: &GameState) -> &PirateState {
    debug_assert_eq!(state.level_id, LEVEL_PIRATE);
    unsafe { &*state.level_data.as_ptr().cast::<PirateState>() }
}

impl PirateState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let props = PROPS[difficulty as usize];
        PirateState {
            life: BossLife::new(props.hp, 1),
            difficulty,
            target: Target::Boss,
            frame: 0,
            dir: Director::new(props, rng),
            gunner: Gunner::new(),
            barrel: BarrelState::new(props.barrel.move_time),
            shark: Shark::default(),
            squid: Squid::default(),
            ink: Ink::default(),
            blobs: Pool::default(),
            dogs: Pool::default(),
            scope: false,
            boat: BoatState::default(),
        }
    }

    fn props(&self) -> &'static Props {
        PROPS[self.difficulty as usize]
    }

    /// `PirateLevelBoatContainer`: sube y baja 50 px; se para al transformarse.
    fn bob(&self) -> f32 {
        if self.boat.raised() {
            return 0.0;
        }
        let t = (self.frame as f32 / 120.0 - BOB_PHASE).abs();
        let cycle = t - 2.0 * ((t / 2.0) as u32 as f32);
        let u = if cycle > 1.0 { 2.0 - cycle } else { cycle };
        25.0 * (1.0 - cosf(core::f32::consts::PI * u))
    }

    /// Centro y semiejes de lo que recibe el dano del jefe, para `state.enemy` y para las balas.
    fn boss_box(&self) -> Option<(f32, f32, f32, f32)> {
        if self.life.dead {
            return None;
        }
        if self.boat.raised() {
            let (hw, hh) = boat::UVULA_HALF;
            return self.boat.uvula().map(|(x, y)| (x, y, hw, hh));
        }
        let (x, y, hw, hh) = gunner::PIRATE_BOX;
        Some((x, y + self.bob(), hw, hh))
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let (x, y, hw, hh) = self.boss_box().unwrap_or((state.enemy.x, state.enemy.y, 0.0, 0.0));
        self.life.sync_enemy(state, x, y, hw, hh);
        state.enemy.phase = self.boat.started() as u8;
    }

    fn step(&mut self, state: &mut GameState, dt: f32) {
        self.frame += 1;
        let (cy, hw, hh) = player_combat_box(state);
        let player = (state.x, cy, hw, hh);
        if !self.life.dead {
            self.step_director(&mut state.rng);
            self.step_boat();
        } else {
            self.boat.step_beam();
        }
        self.step_gunner((state.x, cy), dt);
        let props = self.props();
        if !self.life.dead {
            self.barrel.step(&props.barrel, state.x, dt);
        }
        self.shark.step(&props.shark, dt);
        self.step_squid(&mut state.rng, player, dt);
        for d in self.dogs.active_mut() {
            d.step(&props.dog, self.life.dead, dt);
        }
        self.dogs.trim();
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_PIRATE;
    (state.x, state.y) = PLAYER_START;
    state.ground_y = FLOOR;
    state.cam_x = 0.0;
    let g = PirateState::new(state.difficulty, &mut state.rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<PirateState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// Antes de `WALLOP!` nada se mueve.
pub fn update_intro(_: &mut GameState, _dt: f32) {}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    if g.life.dead {
        let (x, y) = (state.enemy.x, state.enemy.y);
        g.life.tick(state, dt, x, y);
    } else {
        state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
    }
    g.step(state, dt);
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// La camara de `scene_level_pirate` no se mueve.
pub fn camera_target(_: &GameState) -> f32 {
    0.0
}
