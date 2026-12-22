//! Phantom Express (Isla 3, `LEVEL_TRAIN`), armado con las piezas de LevelKit.
//!
//! - `props.rs`: valores de `LevelProperties.Train` por dificultad;
//! - `cart.rs`: el vagon (plataforma), sus dos valvulas rosas y el bache de las vias;
//! - `specter.rs`, `pumpkins.rs`: fase 1; `skeleton.rs`: fase 2;
//! - `ghouls.rs`, `cannons.rs`: fase 3; `engine.rs`: fase 4;
//! - `hits.rs`: dano, parry y contacto; `view.rs`: `TrainView`; `pose.rs`: colliders animados.
//!
//! Fuentes: `TrainLevel*.cs`, prefabs, `.anim` y la escena. Calibrado contra `trace_train_20261221_{234937,235144,
//! 235353,235541}` (Normal; 235541 llega al K.O.). Simple y Experto salen del C#, sin medir en Steam. Simple no tiene
//! calabazas (`bossPhaseOn = "0"`) ni locomotora: termina al caer los dos ghouls.
//!
//! Falta al integrar: `weapons/loadout_step` usar `floor_y()` como suelo de `LEVEL_TRAIN`. El vagon no se atraviesa
//! hacia abajo (`canFallThrough = 0`).
use super::common::*;
use super::pit;
use crate::math::{cosf, sinf};
use crate::types::*;

mod cannons;
mod cart;
mod engine;
mod ghouls;
mod hits;
mod pose;
mod props;
mod pumpkins;
mod skeleton;
mod specter;
#[cfg(test)]
mod tests;
mod view;
pub use hits::{apply_damage, circle_hits, hits_player, try_parry, vulnerable};
use props::{PROPS, Props};
#[allow(unused_imports)]
pub use view::{PieceKind, TrainPiece, TrainView};

/// `Level.Current.Left/Right` (±640) menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-615.0, 615.0);
/// Aparicion de la escena (x = -330), de pie sobre el vagon.
const PLAYER_START: (f32, f32) = (-330.0, -253.0);
/// `LevelPit` (y = -279, `extraOffset` -70).
const PIT_Y: f32 = -349.0;
/// Centro del jugador sobre sus pies (a donde apuntan fantasmas y proyectiles).
const PLAYER_CENTER: f32 = 50.0;

/// Fase que se pelea (`TrainState::stage`).
pub const SPECTER: u8 = 0;
pub const SKELETON: u8 = 1;
pub const GHOULS: u8 = 2;
pub const ENGINE: u8 = 3;

/// Cuadros (60 Hz) desde que cae el jefe anterior hasta que entra el siguiente: el tren corre entre fases.
const TO_SKELETON: f32 = 427.0; // 235541: f1089 -> f1516
const TO_GHOULS: f32 = 556.0; // 235541: f2994 -> f3550
const TO_ENGINE: f32 = 567.0; // 235541: f4933 -> f5500

/// `t` ya llego a `frames` cuadros de 60 Hz.
fn reached(t: f32, frames: f32) -> bool {
    t * 60.0 >= frames - 0.01
}

fn ease_in_out(p: f32) -> f32 {
    0.5 - 0.5 * cosf(core::f32::consts::PI * p.clamp(0.0, 1.0))
}

fn ease_out_sine(p: f32) -> f32 {
    sinf(p.clamp(0.0, 1.0) * core::f32::consts::FRAC_PI_2)
}

fn ease_in_sine(p: f32) -> f32 {
    1.0 - cosf(p.clamp(0.0, 1.0) * core::f32::consts::FRAC_PI_2)
}

fn ease_out_cubic(p: f32) -> f32 {
    let q = 1.0 - p.clamp(0.0, 1.0);
    1.0 - q * q * q
}

/// Resto positivo para `x >= 0`.
fn fmod(x: f32, m: f32) -> f32 {
    x - crate::math::floorf(x / m) * m
}

/// A quien toco la ultima bala.
#[repr(C)]
#[derive(Clone, Copy, PartialEq)]
enum Target {
    Boss,
    Eye(u8),
    Pumpkin(u8),
    Ghoul(u8),
    Ghost(u8),
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct TrainState {
    life: BossLife,
    difficulty: u8,
    stage: u8,
    /// El jefe de la fase ya cayo y el tren corre hacia el siguiente.
    between: bool,
    pit_check: bool,
    target: Target,
    rider: Rider,
    /// Segundos de pelea (marca los baches) y desde que cayo el jefe de la fase.
    clock: f32,
    between_t: f32,
    cart: cart::Cart,
    specter: specter::Specter,
    eyes: Pool<specter::Eye, { specter::N_EYES }>,
    pumpkins: pumpkins::Pumpkins,
    skeleton: skeleton::Skeleton,
    ghouls: ghouls::Ghouls,
    cannons: cannons::Cannons,
    engine: engine::Engine,
}

const _: () = assert!(core::mem::size_of::<TrainState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<TrainState>() <= 8);

fn game(state: &mut GameState) -> &mut TrainState {
    debug_assert_eq!(state.level_id, LEVEL_TRAIN);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<TrainState>() }
}

fn game_ref(state: &GameState) -> &TrainState {
    debug_assert_eq!(state.level_id, LEVEL_TRAIN);
    unsafe { &*state.level_data.as_ptr().cast::<TrainState>() }
}

impl TrainState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let p = &PROPS[difficulty as usize];
        TrainState {
            life: BossLife::new(p.total_hp(), 1),
            difficulty,
            stage: SPECTER,
            between: false,
            pit_check: true,
            target: Target::Boss,
            rider: Rider::NONE,
            clock: 0.0,
            between_t: 0.0,
            cart: cart::Cart::new(),
            specter: specter::Specter::new(p.specter.hp),
            eyes: Pool::default(),
            pumpkins: pumpkins::Pumpkins::new(rng),
            skeleton: skeleton::Skeleton::new(p.skeleton.hp),
            ghouls: ghouls::Ghouls::new(p.ghouls.hp, rng),
            cannons: cannons::Cannons::new(rng),
            engine: engine::Engine::new(p.engine.hp),
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    /// Cambia de fase cuando cayo el jefe actual y el tren termino de correr.
    fn step_stage(&mut self, state: &mut GameState, dt: f32) {
        let (fallen, run) = match self.stage {
            SPECTER => (self.specter.hp <= 0.0, TO_SKELETON),
            SKELETON => (self.skeleton.hp <= 0.0, TO_GHOULS),
            GHOULS => (self.ghouls.all_dead(), TO_ENGINE),
            _ => (false, 0.0),
        };
        if !fallen {
            return;
        }
        if !self.between {
            (self.between, self.between_t) = (true, 0.0);
        }
        self.between_t += dt;
        if !reached(self.between_t, run) {
            return;
        }
        self.between = false;
        self.stage += 1;
        state.enemy.phase = self.stage;
        match self.stage {
            SKELETON => self.skeleton.start(),
            GHOULS => self.ghouls.start(&self.props().ghouls),
            _ => self.engine.start(),
        }
    }

    /// Un cuadro de la pelea (el jugador ya se movio).
    fn step(&mut self, state: &mut GameState, dt: f32) {
        self.clock += dt;
        self.cart.step(self.clock, dt);
        let p = self.props();
        let player = (state.x, state.y + PLAYER_CENTER);
        self.step_stage(state, dt);
        self.specter.step(&p.specter, &mut self.eyes, &mut state.rng, dt);
        specter::step_eyes(&mut self.eyes, &self.cart, dt);
        let phase_on = p.pumpkins.phases & (1 << self.stage) != 0 && !(self.stage == ENGINE && self.life.dead);
        self.pumpkins.step(&p.pumpkins, phase_on, self.stage == SPECTER, &mut self.cart, dt);
        if self.stage == SKELETON {
            self.skeleton.step(&p.skeleton, state, dt);
        }
        if self.stage == GHOULS {
            self.ghouls.step(&p.ghouls, dt);
            self.cannons.step(&p.ghouls, !self.ghouls.all_dead(), dt);
        }
        self.cannons.step_shots(&p.ghouls, player, &mut self.cart, dt);
        if self.stage == ENGINE {
            self.engine.step(&p.engine, &mut state.rng, dt);
        }
        self.engine.step_shots(&p.engine, player, &self.cart, dt);
    }

    fn before_player(&mut self, state: &mut GameState) {
        let floor = pit::no_floor(PIT_Y);
        // el motor llama a este enganche varias veces por cuadro; el foso se revisa solo la primera
        if core::mem::take(&mut self.pit_check) {
            if state.grounded && self.rider.riding(1).is_none() {
                leave_ground(state, floor);
            }
            if pit::before_player(state, PIT_Y) {
                self.rider.ignore = -1;
            }
        }
        let surface = self.cart.surface();
        self.rider.before_player(state, 1, floor, |_| Some(surface));
        if state.grounded && self.rider.ride >= 0 {
            state.x = state.x.clamp(X_BOUNDS.0, X_BOUNDS.1);
        }
    }

    fn after_player(&mut self, state: &mut GameState) {
        let surface = self.cart.surface();
        self.rider.after_player(state, 1, floor_y(), |_| Some(surface));
    }

    /// Centro y semiejes del objetivo principal (a donde van las armas que persiguen).
    fn sync_enemy(&self, state: &mut GameState) {
        let (x, y, hw, hh) = self.main_target().unwrap_or((0.0, 0.0, 0.0, 0.0));
        self.life.sync_enemy(state, x, y, hw, hh);
    }
}

/// `ground_y` fuera del vagon: solo hay foso.
pub fn floor_y() -> f32 {
    pit::no_floor(PIT_Y)
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_TRAIN;
    (state.x, state.y) = PLAYER_START;
    state.ground_y = PLAYER_START.1;
    state.cam_x = 0.0;
    let g = TrainState::new(state.difficulty, &mut state.rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<TrainState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    state.enemy.phase = SPECTER;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// Antes de `WALLOP!` nada se mueve; el jugador ya esta sobre el vagon.
pub fn update_intro(state: &mut GameState, _dt: f32) {
    if state.intro_state == INTRO_STATE_SPAWN {
        let mut g = *game(state);
        g.pit_check = true;
        g.after_player(state);
        *game(state) = g;
    }
}

pub fn platforms_before_player(state: &mut GameState) {
    let mut g = *game(state);
    g.before_player(state);
    *game(state) = g;
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    g.after_player(state);
    if g.life.dead {
        let (x, y) = (state.enemy.x, state.enemy.y);
        g.life.tick(state, dt, x, y);
    } else {
        state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
        g.step(state, dt);
    }
    g.pit_check = true;
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// La camara de `scene_level_train` no se mueve.
pub fn camera_target(_: &GameState) -> f32 {
    0.0
}
