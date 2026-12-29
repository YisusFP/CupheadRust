//! Pirouletta (`LEVEL_DICE_ROULETTE`, `scene_level_dice_palace_roulette`): cruza la mesa girando y luego suelta canicas.
//!
//! - `props.rs`: `LevelProperties.DicePalaceRoulette` por dificultad;
//! - `wheel.rs`: la ruleta (giros, turnos y Animator); `marbles.rs`: las canicas;
//! - `platforms.rs`: las cuatro fichas que un parry vuelve plataforma;
//! - `hits.rs`: dano, parry y contacto; `view.rs`: lo que hace falta para dibujar.
//!
//! Las filas de la traza se escriben en el `FixedUpdate` del jugador: tras `k` cuadros del port la ruleta, las canicas y las
//! fichas estan como en la fila `k`, y el jugador como en la `k - 1`.
use super::*;

mod hits;
mod marbles;
mod platforms;
mod props;
#[cfg(test)]
mod tests;
mod view;
mod wheel;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
pub(super) use hits::shapes;
use marbles::{Marble, N_MARBLES};
use platforms::{Chip, N_CHIPS};
pub use platforms::{can_drop_through, drop_through, platforms_before_player};
use props::{PROPS, Props};
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use view::{RoulettePiece, RouletteView};
use wheel::Wheel;

/// `Level.bounds` (690) menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-665.0, 665.0);
/// `Level_Ground`.
pub const FLOOR: f32 = -267.9969;
const PLAYER_X: f32 = -410.0;
const WHEEL_Y: f32 = -3.0;
/// `LevelBossDeathExploder.offset.x`.
const BLAST_X: f32 = 44.5;

/// `KillMarblesLaunch`, y cuantos chorros caben a la vez.
const LAUNCH_LEN: f32 = 17.0 / 24.0;
const N_LAUNCHES: usize = 3;

/// Avisos de sonido (contadores que solo suben).
#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Cue {
    Intro = 0,
    AttackStart = 1,
    /// `attack_loop`, `balls_start` y `balls_shoot_loop`.
    BallsStart = 2,
    /// `balls_end` (corta `balls_shoot_loop`).
    BallsEnd = 3,
    /// `attack_end` (corta `attack_loop`).
    AttackEnd = 4,
    Splat = 5,
    /// Una vez por vuelta de `Roulette_Travel`.
    Travel = 6,
    Death = 7,
}

pub const N_CUES: usize = 8;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct RouletteState {
    life: BossLife,
    wheel: Wheel,
    chips: [Chip; N_CHIPS],
    marbles: Pool<Marble, N_MARBLES>,
    /// Segundos de cada chorro de canicas; negativo = libre.
    launches: [f32; N_LAUNCHES],
    rider: Rider,
    cues: [u8; N_CUES],
    difficulty: u8,
}

const _: () = assert!(core::mem::size_of::<RouletteState>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<RouletteState>() <= 8);

fn game(state: &mut GameState) -> &mut RouletteState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_ROULETTE);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<RouletteState>() }
}

fn game_ref(state: &GameState) -> &RouletteState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_ROULETTE);
    unsafe { &*state.level_data.as_ptr().cast::<RouletteState>() }
}

impl RouletteState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        RouletteState {
            life: BossLife::new(PROPS[difficulty as usize].hp, 1),
            wheel: Wheel::new(rand_bool(rng)),
            chips: [Chip::new(); N_CHIPS],
            marbles: Pool::default(),
            launches: [-1.0; N_LAUNCHES],
            rider: Rider::NONE,
            cues: [0; N_CUES],
            difficulty,
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn cue(&mut self, cue: Cue) {
        self.cues[cue as usize] = self.cues[cue as usize].wrapping_add(1);
    }

    fn step(&mut self, state: &mut GameState, dt: f32) {
        self.after_player(state);
        self.step_marbles(&mut state.vfx_rng, dt);
        self.wheel.was_x = self.wheel.x;
        for t in self.launches.iter_mut().filter(|t| **t >= 0.0) {
            *t += dt;
            if *t >= LAUNCH_LEN {
                *t = -1.0;
            }
        }
        for (chip, (_, offset)) in self.chips.iter_mut().zip(platforms::PLACES) {
            chip.step(offset, dt);
        }
        // en las tarjetas solo corren los clips
        if state.intro_state != INTRO_STATE_BATTLE {
            self.think(&mut state.rng, &mut state.vfx_rng, dt);
        }
        self.animate(dt);
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let (x, y, hw, hh) = hits::body(self.wheel.x);
        self.life.sync_enemy(state, x, y, hw, hh);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_DICE_ROULETTE;
    (state.x, state.y, state.ground_y) = (PLAYER_X, FLOOR, FLOOR);
    state.cam_x = camera_target(state);
    let g = RouletteState::new(state.difficulty, &mut state.rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<RouletteState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    state.enemy.phase = 0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// La ruleta y las fichas se animan desde que carga la escena.
pub fn update_intro(state: &mut GameState, dt: f32) {
    update(state, dt);
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    g.life.tick(state, dt, g.wheel.x + BLAST_X, WHEEL_Y);
    g.step(state, dt);
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// La camara recorre 50 px a cada lado mientras el jugador cruza la mesa (Steam: -29,71 con el jugador en -410).
pub fn camera_target(state: &GameState) -> f32 {
    state.x.clamp(-690.0, 690.0) * 50.0 / 690.0
}
