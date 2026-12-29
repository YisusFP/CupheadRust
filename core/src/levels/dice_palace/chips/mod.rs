//! Chips Bettigan (`LEVEL_DICE_CHIPS`, `scene_level_dice_palace_chips`): ocho fichas que se abren en columna, cruzan la
//! pantalla por tandas y se vuelven a juntar del otro lado.
//!
//! - `props.rs`: `LevelProperties.DicePalaceChips` por dificultad;
//! - `stack.rs`: la pila y su corrutina; `anim.rs`: su Animator y los avisos de sonido; `death.rs`: la derrota;
//! - `hits.rs`: dano y contacto; `view.rs`: lo que hace falta para dibujar.
use super::*;

mod anim;
mod death;
mod hits;
mod props;
mod stack;
#[cfg(test)]
mod tests;
mod view;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
pub(super) use hits::shapes;
use props::{PROPS, Props};
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use view::{ChipPiece, ChipsView};

/// `Level.bounds` (640) menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-615.0, 615.0);
/// `Level_Ground` (Steam: y del jugador parado).
pub const FLOOR: f32 = -273.9969;
const PLAYER_X: f32 = -410.0;
/// `LevelBossDeathExploder` de la cabeza.
const BLAST: (f32, f32) = (-10.38, -95.15);
/// `ENEMY_HIT_PAUSE_TIME`: solo la provoca la super, que pega cada 0,25 s.
const HIT_PAUSE: f32 = 0.15;

/// Avisos de sonido (contadores que solo suben). El giro en bucle (`chips_spin_loop`) va aparte, en `ChipsView::spinning`.
#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Cue {
    /// `chips_intro` y `vox_intro`.
    Intro = 0,
    /// `chips_bounce`: cada vez que empieza `Idle_2`.
    Bounce = 1,
    /// `chips_expand` y `vox_idle`.
    Expand = 2,
    /// `chips_shoot`: sale una tanda.
    Shoot = 3,
    /// `chips_retract` y `vox_idle`.
    Retract = 4,
    /// `vox_die` y `chips_death` en bucle.
    Death = 5,
}

pub const N_CUES: usize = 6;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct ChipsState {
    life: BossLife,
    stack: stack::Stack,
    clock: anim::Clock,
    death: death::Death,
    /// Segundos desde que cargo la escena.
    scene_t: f32,
    cues: [u8; N_CUES],
    difficulty: u8,
    /// `mainLayer` volteada: mira a la derecha.
    flipped: bool,
    /// `ExpandSoundPlaying` y `SpinSoundPlaying`.
    expanded: bool,
    spinning: bool,
    /// Cuadros que le quedan a la pausa de golpe.
    held: u8,
    target: hits::Target,
}

const _: () = assert!(core::mem::size_of::<ChipsState>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<ChipsState>() <= 8);

fn game(state: &mut GameState) -> &mut ChipsState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_CHIPS);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<ChipsState>() }
}

fn game_ref(state: &GameState) -> &ChipsState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_CHIPS);
    unsafe { &*state.level_data.as_ptr().cast::<ChipsState>() }
}

impl ChipsState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let p = &PROPS[difficulty as usize];
        ChipsState {
            life: BossLife::new(p.hp, 1),
            stack: stack::Stack::new(rand_int(rng, 0, p.waves.len() as i32) as u8),
            clock: anim::Clock { t: MINI_LEAD, clip: anim::INTRO },
            death: death::Death::default(),
            scene_t: MINI_LEAD,
            cues: [0; N_CUES],
            difficulty,
            flipped: false,
            expanded: false,
            spinning: false,
            held: 0,
            target: hits::Target::Head,
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn cue(&mut self, cue: Cue) {
        self.cues[cue as usize] = self.cues[cue as usize].wrapping_add(1);
    }

    /// Un cuadro: corrutinas y despues los Animator. `started` = ya paso `OnLevelStart`.
    fn step(&mut self, rng: &mut u32, started: bool, dt: f32) {
        self.scene_t += dt;
        self.held = self.held.saturating_sub(1);
        let held = self.held > 0;
        if self.life.dead {
            self.step_death();
        } else if started && self.stack.think(self.props(), rng, self.clock.clip, held) {
            self.cue(Cue::Shoot);
        }
        if !held {
            self.animate(dt);
            if self.life.dead {
                self.animate_death(dt);
            }
        }
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let (x, y, hw, hh, _) = self.body(0);
        self.life.sync_enemy(state, x, y, hw, hh);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_DICE_CHIPS;
    (state.x, state.y, state.ground_y) = (PLAYER_X, FLOOR, FLOOR);
    state.cam_x = 0.0;
    let g = ChipsState::new(state.difficulty, &mut state.rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<ChipsState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    state.enemy.phase = 0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// El Animator corre desde que carga la escena; la corrutina de ataque, desde `WALLOP!`.
pub fn update_intro(state: &mut GameState, dt: f32) {
    if state.intro_state == INTRO_STATE_BATTLE && game_ref(state).scene_t == MINI_LEAD {
        game(state).cue(Cue::Intro);
    }
    update(state, dt);
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    let head = g.stack.chips[0];
    g.life.tick(state, dt, head.x + BLAST.0, head.y + BLAST.1);
    let started = state.intro_state != INTRO_STATE_BATTLE;
    g.step(&mut state.rng, started, dt);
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
