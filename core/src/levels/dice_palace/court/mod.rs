//! El tablero del Rey Dado y su pelea final (`LEVEL_KING_DICE`, `scene_level_dice_palace_main`).
//!
//! - `props.rs`: `LevelProperties.DicePalaceMain` por dificultad;
//! - `king.rs`: el Animator del Rey Dado; `arms.rs`: los colliders de sus brazos;
//! - `die.rs`: el dado que se parrea; `board.rs`: la ficha y las casillas;
//! - `cards.rs`: las cartas de la pelea; `hits.rs`: dano, parry y contacto; `view.rs`: lo que hace falta para dibujar.
//!
//! Orden de cada cuadro, como en Unity: movimiento de `FixedUpdate`, corrutinas y, al final, los Animator.
use super::*;

mod arms;
mod board;
mod cards;
mod die;
mod hits;
mod king;
mod props;
#[cfg(test)]
mod tests;
mod view;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
pub(super) use hits::shapes;
use props::{PROPS, Props};
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use view::{CourtView, KingCard};

/// `Level.bounds` (665) menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-640.0, 640.0);
/// `Level_Ground` (Steam: y del jugador parado).
pub const FLOOR: f32 = -301.9968;
const PLAYER_X: f32 = -410.0;
/// Segundos que ya lleva la escena cuando empieza la introduccion del port: en Steam el Rey Dado y el dado corren desde
/// que carga, 4,077 s antes de que el jugador se mueva (18 trazas; +-0,02).
const SCENE_LEAD: f32 = 4.06 - COURT_INTRO;
const DT: f32 = 1.0 / 60.0;

/// Avisos de sonido: cada uno es un contador que solo sube, para que la plataforma no pierda ni repita ninguno.
#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Cue {
    /// `vox_curious`.
    Curious = 0,
    /// `vox_laugh` (corta `vox_curious`).
    Laugh = 1,
    /// `vox_startover` (corta `vox_curious`).
    StartOver = 2,
    /// `counter_move`.
    Counter = 3,
    /// `pop_up`.
    Heart = 4,
    /// `vox_death` y `king_dice_death` en bucle.
    Death = 5,
}

pub const N_CUES: usize = 6;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct CourtState {
    life: BossLife,
    hub: Hub,
    king: king::King,
    die: die::Die,
    board: board::Board,
    volley: cards::Volley,
    cards: Pool<cards::Card, { cards::N_CARDS }>,
    /// Segundos desde `EndBoardGame`.
    battle_t: f32,
    /// `clearSpace`: casillas que se ven ganadas. La del minijefe que toca no cambia hasta volver al tablero (`GameSetup`).
    cleared: u16,
    /// Casillas con corazon que se quedan dibujadas en la pelea: `CleanUpRetry` borra la cuenta, no el tablero.
    hearts_left: u16,
    cues: [u8; N_CUES],
    difficulty: u8,
    battle: bool,
    target: hits::Target,
}

const _: () = assert!(core::mem::size_of::<CourtState>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<CourtState>() <= 8);

fn game(state: &mut GameState) -> &mut CourtState {
    debug_assert_eq!(state.level_id, LEVEL_KING_DICE);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<CourtState>() }
}

fn game_ref(state: &GameState) -> &CourtState {
    debug_assert_eq!(state.level_id, LEVEL_KING_DICE);
    unsafe { &*state.level_data.as_ptr().cast::<CourtState>() }
}

impl CourtState {
    fn new(difficulty: u8, hub: Hub) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        CourtState {
            life: BossLife::new(PROPS[difficulty as usize].hp, 1),
            hub,
            king: king::King::new(SCENE_LEAD),
            die: die::Die::new(SCENE_LEAD),
            board: board::Board::new(hub.moved),
            volley: cards::Volley::OFF,
            cards: Pool::default(),
            battle_t: 0.0,
            cleared: hub.safe,
            hearts_left: 0,
            cues: [0; N_CUES],
            difficulty,
            battle: false,
            target: hits::Target::Boss,
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn cue(&mut self, cue: Cue) {
        self.cues[cue as usize] = self.cues[cue as usize].wrapping_add(1);
    }

    /// Bits de las casillas que se dibujan con corazon.
    fn drawn_hearts(&self) -> u16 {
        if self.battle {
            return self.hearts_left;
        }
        self.hub.hearts.iter().filter(|h| **h >= 0).fold(0, |m, h| m | 1 << *h)
    }

    /// `EndBoardGame`: `CleanUpRetry` y la pelea.
    fn start_battle(&mut self, state: &mut GameState) {
        self.board.step = board::Step::Over;
        self.hearts_left = self.drawn_hearts();
        self.hub = Hub { entered: true, greeted: true, ..Hub::new(&mut state.rng) };
        (self.battle, self.battle_t) = (true, 0.0);
        (self.king.attacking, self.king.battling) = (true, true);
        self.die.on = false;
        self.start_volleys(&mut state.rng);
    }

    fn step(&mut self, state: &mut GameState, dt: f32) {
        self.step_cards(dt);
        if self.life.dead {
            self.king.step(dt);
            return;
        }
        if self.battle {
            self.battle_t += dt;
            self.step_volley();
        } else {
            self.die.float(dt);
            self.step_board(state);
        }
        if self.king.step(dt) && !self.battle {
            self.die.start(rand_bool(&mut state.rng));
        }
        self.die.animate(dt);
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let (x, y, hw, hh) = hits::BODY;
        self.life.sync_enemy(state, x, y, hw, hh);
        state.enemy.alive &= self.battle;
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con un palacio nuevo. `Hub::enter` pone el guardado.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_KING_DICE;
    (state.x, state.y, state.ground_y) = (PLAYER_X, FLOOR, FLOOR);
    let hub = Hub::new(&mut state.rng);
    load(state, hub);
    state.cam_x = camera_target(state);
}

fn load(state: &mut GameState, hub: Hub) {
    let g = CourtState::new(state.difficulty, hub);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<CourtState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    state.enemy.phase = 0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    let hub = game_ref(state).hub;
    load(state, hub);
}

pub(super) fn set_hub(state: &mut GameState, hub: &Hub) {
    load(state, *hub);
}

pub(super) fn hub(state: &GameState) -> Hub {
    game_ref(state).hub
}

/// `!IS_FIRST_ENTRY`: vuelve de un minijefe.
pub(super) fn entered(state: &GameState) -> bool {
    game_ref(state).hub.hp > 0
}

/// Minijefe que toca cargar (0 = ninguno): el Rey Dado ya se trago la pantalla.
pub fn next_level(state: &GameState) -> u8 {
    game_ref(state).board.next
}

/// El tablero corre desde que carga la escena.
pub fn update_intro(state: &mut GameState, dt: f32) {
    update(state, dt);
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    let (x, y) = (hits::BODY.0, 51.0 + 174.87);
    g.life.tick(state, dt, x, y);
    g.step(state, dt);
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// La camara se corre 25 px mientras el jugador cruza la mesa.
pub fn camera_target(state: &GameState) -> f32 {
    state.x.clamp(-665.0, 665.0) * 25.0 / 665.0
}
