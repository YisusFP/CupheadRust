//! Mr. Wheezy (`LEVEL_DICE_CIGAR`, `scene_level_dice_palace_cigar`): escupe espirales de humo desde un cenicero, se consume y
//! sale en el otro, mientras suben fantasmas por el centro. No hay suelo: son dos ceniceros sobre un foso.
//!
//! - `props.rs`: `LevelProperties.DicePalaceCigar` por dificultad;
//! - `smoker.rs`: el jefe; `smoke.rs`: las espirales y los fantasmas;
//! - `areas.rs`: colliders animados; `hits.rs`: dano y contacto; `view.rs`: lo que hace falta para dibujar.
use super::super::pit;
use super::*;

mod areas;
mod hits;
mod props;
mod smoke;
mod smoker;
#[cfg(test)]
mod tests;
mod view;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
pub(super) use hits::shapes;
use props::{PROPS, Props};
use smoke::{Ghost, Haunt, Spit};
use smoker::{Event, Smoker};
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use view::{CigarPiece, CigarView};

/// `Level.bounds` (644) menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-619.0, 619.0);
/// `Level_Ground` pasa muy por debajo del foso: solo lo tocan las balas.
pub const FLOOR: f32 = -360.0;
const PLAYER_X: f32 = -430.0;

/// `Left_Ash_Tray` y `Right_Ash_Tray`: centro, tapa (medida en las trazas) y semiancho. `canFallThrough: 0`, asi que no se baja
/// de ellos con abajo + salto.
const TRAYS: [(f32, f32, f32); 2] = [(-430.91, -127.975_58, 207.91), (415.6, -127.790_15, 208.0)];
/// `LevelPit` de `Cigarette_Ash_Tray`.
const PIT_Y: f32 = -261.0;
/// `LevelBossDeathExploder.offset`.
const BLAST: (f32, f32) = (35.84, -210.7);

const N_SPITS: usize = 6;
const N_GHOSTS: usize = 4;

/// Avisos de sonido (contadores que solo suben).
#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Cue {
    /// Se calla `intro_start_loop`.
    IntroLoopEnd = 0,
    VoiceIntro = 1,
    Attack = 2,
    Teleport = 3,
    VoiceTeleport = 4,
    /// Empieza `teleport_warning_loop`.
    WarningLoop = 5,
    /// Se calla el bucle; suenan `teleport_end` y `vox_warning`.
    Appear = 6,
    /// `cigar_death` y `vox_death`.
    Death = 7,
    /// `cigar_death_end`, otra vez en cada vuelta de `DEATH_LOOP`.
    DeathEnd = 8,
}

pub const N_CUES: usize = 9;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct CigarState {
    life: BossLife,
    smoker: Smoker,
    haunt: Haunt,
    spits: Pool<Spit, N_SPITS>,
    ghosts: Pool<Ghost, N_GHOSTS>,
    rider: Rider,
    /// El foso se revisa una vez por cuadro, aunque el motor pregunte varias.
    pit_check: bool,
    cues: [u8; N_CUES],
    difficulty: u8,
    target: hits::Target,
}

const _: () = assert!(core::mem::size_of::<CigarState>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<CigarState>() <= 8);

fn game(state: &mut GameState) -> &mut CigarState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_CIGAR);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<CigarState>() }
}

fn game_ref(state: &GameState) -> &CigarState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_CIGAR);
    unsafe { &*state.level_data.as_ptr().cast::<CigarState>() }
}

fn tray(i: usize) -> Option<MovingPlatform> {
    let (x, top, half_w) = TRAYS[i];
    Some(MovingPlatform::new(x, top, half_w))
}

impl CigarState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let p = &PROPS[difficulty as usize];
        let turn = |rng: &mut u32, n: usize| rand_int(rng, 0, n as i32) as u8;
        CigarState {
            life: BossLife::new(p.hp, 1),
            smoker: Smoker::new(turn(rng, p.shots.len()), turn(rng, p.clockwise.len())),
            haunt: Haunt::new(turn(rng, p.ghost_delays.len())),
            spits: Pool::default(),
            ghosts: Pool::default(),
            rider: Rider { ride: 0, ..Rider::NONE },
            pit_check: true,
            cues: [0; N_CUES],
            difficulty,
            target: hits::Target::Boss,
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn cue(&mut self, cue: Cue) {
        self.cues[cue as usize] = self.cues[cue as usize].wrapping_add(1);
    }

    fn step(&mut self, rng: &mut u32, player_x: f32, dt: f32) {
        let p = self.props();
        // FixedUpdate: humo y fantasmas, que siguen su camino despues del K.O.
        self.spits.active_mut().iter_mut().filter(|s| s.on).for_each(|s| s.step(p, dt));
        self.spits.trim();
        self.ghosts.active_mut().iter_mut().filter(|g| g.on).for_each(|g| g.step(dt));
        self.ghosts.trim();
        if !self.life.dead {
            if self.smoker.think(p) {
                self.cue(Cue::Appear);
            }
            if self.smoker.awake()
                && let Some(x) = self.haunt.think(p, rng)
            {
                self.ghosts.add(Ghost::new(x, dt));
            }
        }
        match self.smoker.animate(p, player_x, dt) {
            Event::Spit => {
                self.spits.add(Spit::new(p, &self.smoker, dt));
            }
            Event::Sound(cue) => self.cue(cue),
            Event::None => {}
        }
    }

    fn before_player(&mut self, state: &mut GameState) {
        if core::mem::take(&mut self.pit_check) {
            if state.grounded && self.rider.riding(TRAYS.len()).is_none() {
                leave_ground(state, no_floor());
            }
            if pit::before_player(state, PIT_Y) {
                self.rider.ignore = -1;
            }
        }
        self.rider.before_player(state, TRAYS.len(), no_floor(), tray);
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let b = &self.smoker;
        let (x, y, hw, hh) = b.body().unwrap_or((b.x - b.dir() * 41.5, smoker::Y, 0.0, 0.0));
        self.life.sync_enemy(state, x, y, hw, hh);
    }
}

/// `ground_y` del jugador cuando no tiene un cenicero debajo.
fn no_floor() -> f32 {
    pit::no_floor(PIT_Y)
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_DICE_CIGAR;
    (state.x, state.y, state.ground_y) = (PLAYER_X, TRAYS[0].1, TRAYS[0].1);
    state.cam_x = camera_target(state);
    let g = CigarState::new(state.difficulty, &mut state.rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<CigarState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    state.enemy.phase = 0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// Las corrutinas y los clips corren desde que carga la escena.
pub fn update_intro(state: &mut GameState, dt: f32) {
    update(state, dt);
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
    g.rider.after_player(state, TRAYS.len(), no_floor(), tray);
    let (x, y) = (g.smoker.x - g.smoker.dir() * BLAST.0, smoker::Y + BLAST.1);
    g.life.tick(state, dt, x, y);
    let mut rng = state.rng;
    g.step(&mut rng, state.x, dt);
    state.rng = rng;
    g.pit_check = true;
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// `CupheadLevelCamera`: del borde izquierdo al derecho de la arena recorre de -30 a 0 (`camera.bounds` 670 y 640).
pub fn camera_target(state: &GameState) -> f32 {
    state.x.clamp(-644.0, 644.0) * 15.0 / 644.0 - 15.0
}
