//! Pip and Dot (`LEVEL_DICE_DOMINO`, `scene_level_dice_palace_domino`): se balancean arriba a la derecha y alternan una bola que
//! rebota con un pajaro que va y vuelve, sobre un piso con picos que arrastra al jugador hacia la pared del fondo.
//!
//! - `props.rs`: `LevelProperties.DicePalaceDomino` por dificultad; `curves.rs`: curvas de los `.anim`;
//! - `pair.rs`: la pareja; `ball.rs` y `bird.rs`: lo que lanza; `fx.rs`: efectos;
//! - `floor.rs`: piso, picos, pared y la fuerza sobre el jugador; `hits.rs`: dano, parry y contacto; `view.rs`: dibujo.
//!
//! `DicePalaceDominoLevelFloorTile`, `mainString` y los colores del piso no se usan en el original: sus listas nunca se llenan.
use super::*;

mod ball;
mod bird;
mod curves;
mod floor;
mod fx;
mod hits;
mod pair;
mod props;
#[cfg(test)]
mod tests;
mod view;
use ball::Ball;
use bird::Bird;
pub use floor::platforms_before_player;
use fx::Fx;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
pub(super) use hits::shapes;
use props::{PROPS, Props};
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use view::{DominoPiece, DominoView, SpikeGroup};

/// `Level.bounds` (640) menos medio cuerpo del jugador. A la izquierda manda antes la pared (`floor::settle`).
pub const X_BOUNDS: (f32, f32) = (-615.0, 615.0);
/// `Level_Ground`.
pub const FLOOR: f32 = -266.9969;
const PLAYER_X: f32 = -160.0;
/// `LevelPlayerColliderManager.DefaultWidth / 2`.
const PLAYER_HALF: f32 = 25.0;

/// `Level.bounds`: lo que miran la bola y el pajaro.
const CEILING_Y: f32 = 360.0;
const GROUND_Y: f32 = -267.0;
const SIDE: f32 = 640.0;
/// Dos colliders que se tocan ya chocan: Box2D suma el radio de cada poligono (0,01).
const TOUCH: f32 = 0.02;
/// `LevelBossDeathExploder`, desde `Domino`.
const BLAST: (f32, f32) = (116.28, -221.57);

const N_BALLS: usize = 4;
const N_BIRDS: usize = 2;
const N_FX: usize = 6;

/// Avisos de sonido (contadores que solo suben). `intro_start_loop` suena mientras el clip sea `INTRO_START` y
/// `death_start_loop`, los primeros 0,5417 s de `DEATH_START`.
#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Cue {
    Intro = 0,
    SwingForward = 1,
    SwingBack = 2,
    /// `dice_palace_domino_projectile_attack`.
    BallAttack = 3,
    BirdAttack = 4,
    /// `dice_palace_domino_death`: una vez por vuelta del clip.
    Death = 5,
    /// `dice_projectile_bounce`: en cada rebote y al romperse.
    Bounce = 6,
    BirdDive = 7,
    BirdFlap = 8,
    BirdDeath = 9,
}

pub const N_CUES: usize = 10;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct DominoState {
    life: BossLife,
    pair: pair::Pair,
    floor: floor::Floor,
    balls: Pool<Ball, N_BALLS>,
    birds: Pool<Bird, N_BIRDS>,
    fx: Pool<Fx, N_FX>,
    cues: [u8; N_CUES],
    difficulty: u8,
    target: hits::Target,
}

const _: () = assert!(core::mem::size_of::<DominoState>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<DominoState>() <= 8);

fn game(state: &mut GameState) -> &mut DominoState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_DOMINO);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<DominoState>() }
}

fn game_ref(state: &GameState) -> &DominoState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_DOMINO);
    unsafe { &*state.level_data.as_ptr().cast::<DominoState>() }
}

impl DominoState {
    fn new(difficulty: u8, rng: &mut u32, vfx_rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let p = &PROPS[difficulty as usize];
        DominoState {
            life: BossLife::new(p.hp, 1),
            pair: pair::Pair::new(p, rng),
            floor: floor::Floor::new(vfx_rng),
            balls: Pool::default(),
            birds: Pool::default(),
            fx: Pool::default(),
            cues: [0; N_CUES],
            difficulty,
            target: hits::Target::Pair,
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn cue(&mut self, cue: Cue) {
        self.cues[cue as usize] = self.cues[cue as usize].wrapping_add(1);
    }

    /// `started`: ya paso `WALLOP!`. Los dibujos al azar salen de `vfx_rng`: no cambian la pelea.
    fn step(&mut self, vfx_rng: &mut u32, started: bool, dt: f32) {
        let speed = self.props().floor_speed;
        self.step_balls(vfx_rng, dt);
        self.step_birds(dt);
        self.step_pair(started, dt);
        self.floor.step(speed, vfx_rng, dt);
        self.step_fx(dt);
        self.animate_birds(vfx_rng, dt);
        self.animate_pair(vfx_rng, dt);
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let (x, y, hw, hh) = self.pair.area();
        self.life.sync_enemy(state, x, y, hw, hh);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_DICE_DOMINO;
    (state.x, state.y, state.ground_y) = (PLAYER_X, FLOOR, FLOOR);
    state.cam_x = 0.0;
    let g = DominoState::new(state.difficulty, &mut state.rng, &mut state.vfx_rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<DominoState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    state.enemy.phase = 0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// La pareja saluda y la pared se mueve desde que carga la escena.
pub fn update_intro(state: &mut GameState, dt: f32) {
    update(state, dt);
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    floor::settle(state);
    let mut g = *game(state);
    let (x, y) = g.pair.at();
    g.life.tick(state, dt, x + BLAST.0, y + BLAST.1);
    g.step(&mut state.vfx_rng, state.intro_state != INTRO_STATE_BATTLE, dt);
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// La camara no se mueve (`moveX: 0`).
pub fn camera_target(_: &GameState) -> f32 {
    0.0
}
