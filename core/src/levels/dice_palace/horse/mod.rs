//! Phear Lap (`LEVEL_DICE_HORSE`, `scene_level_dice_palace_flying_horse`): el minijefe de avion del caballo.
//!
//! - `props.rs`: `LevelProperties.DicePalaceFlyingHorse` por dificultad;
//! - `gifts.rs`: el caballo, sus regalos y las herraduras; `riders.rs`: los caballitos y sus jinetes;
//! - `areas.rs`: colliders animados; `hits.rs`: dano, parry y contacto; `plane.rs`: conexion con `crate::plane::fight`;
//! - `view.rs`: lo que hace falta para dibujar.
//!
//! `OnLevelStart` cae en el ultimo cuadro de las tarjetas: ahi sale el primer caballito, y en el siguiente ya se mueve el
//! avion. Por eso `begin_frame` se salta el segundo de `INTRO_STATE_SPAWN` que esperan los demas niveles de avion.
use super::*;
use crate::plane::fight::{PlaneRig, Probe};

mod areas;
mod gifts;
mod hits;
mod plane;
mod props;
mod riders;
#[cfg(test)]
mod tests;
mod view;
use areas::Boxed;
use gifts::{Boss, Gift, MAX_GIFTS, MAX_SHOES};
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
pub(super) use hits::shapes;
pub use plane::{
    begin_frame, combat, end_frame, step_plane, step_super_paused, super_paused, sync_shrink_prev, update_bullets,
};
use props::{PROPS, Props};
use riders::{MAX_RIDERS, Rider, Track};
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use view::{HorsePiece, HorseView};

/// `Level.bounds`.
pub const X_BOUNDS: (f32, f32) = (-640.0, 640.0);
pub const FLOOR: f32 = -360.0;
/// Donde deja al avion su entrada (`start_x` y `start_y` de las trazas de avion).
const PLANE_START: (f32, f32) = (-550.0, 74.3);
const BOSS_AT: (f32, f32) = (439.0, 142.0);
/// `LevelBossDeathExploder`.
const BLAST: (f32, f32) = (BOSS_AT.0 - 92.4, BOSS_AT.1 - 10.75);
/// Segundos de escena al empezar la introduccion. Las tarjetas del port gastan 170 cuadros y no 169 (la suma en `f32` no
/// llega): sin quitar ese cuadro, el caballo cambia de clip uno antes que en Steam.
const LEAD: f32 = MINI_LEAD - UNITY_DT;

/// Avisos de sonido (contadores que solo suben).
#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Cue {
    Intro = 0,
    /// `dice_palace_horse_vox`.
    Vox = 1,
    Trot = 2,
    Attack = 3,
    /// `projectile_explo`.
    Burst = 4,
    /// `dice_horse_death` y su bucle.
    Death = 5,
}

pub const N_CUES: usize = 6;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct HorseState {
    life: BossLife,
    boss: Boss,
    track: Track,
    gifts: Pool<Gift, MAX_GIFTS>,
    shoes: Pool<Proj, MAX_SHOES>,
    riders: Pool<Rider, MAX_RIDERS>,
    cues: [u8; N_CUES],
    difficulty: u8,
    /// Ya paso `OnLevelStart`.
    started: bool,
    /// Blanco del ultimo golpe (`hits::ID_*`).
    target: u8,
    rig: PlaneRig,
}

const _: () = assert!(core::mem::size_of::<HorseState>() <= crate::levels::LEVEL_WORDS * 8 || !ISLAS_2_3);
const _: () = assert!(core::mem::align_of::<HorseState>() <= 8);

fn game(state: &mut GameState) -> &mut HorseState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_HORSE);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<HorseState>() }
}

fn game_ref(state: &GameState) -> &HorseState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_HORSE);
    unsafe { &*state.level_data.as_ptr().cast::<HorseState>() }
}

impl HorseState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let p = &PROPS[difficulty as usize];
        HorseState {
            life: BossLife::new(p.hp, 1),
            boss: Boss::new(rng),
            track: Track::new(p, rng),
            gifts: Pool::default(),
            shoes: Pool::default(),
            riders: Pool::default(),
            cues: [0; N_CUES],
            difficulty,
            started: false,
            target: hits::ID_BOSS,
            rig: PlaneRig::new(PLANE_START.0, PLANE_START.1),
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn cue(&mut self, cue: Cue) {
        self.cues[cue as usize] = self.cues[cue as usize].wrapping_add(1);
    }

    /// Un cuadro: `FixedUpdate`, corrutinas y Animator. `go` = el nivel ya empezo. Tras el K.O. solo se para el caballo:
    /// los caballitos siguen corriendo y los regalos que volaban estallan (traza, f1733).
    fn step(&mut self, rng: &mut u32, go: bool, dt: f32) {
        let player = (self.rig.plane.motor.x, self.rig.plane.motor.y);
        self.step_shoes(dt);
        if !self.life.dead {
            self.step_boss(go && !self.started);
            self.started |= go;
        }
        self.step_riders(player.0, dt);
        if self.started && !self.life.dead {
            self.step_track(rng, player.0, dt);
        }
        self.step_gifts(rng, dt);
        self.animate_boss(rng, player, dt);
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let (x, y, hw, hh) = self.boss.body();
        self.life.sync_enemy(state, x, y, hw, hh);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_DICE_HORSE;
    (state.x, state.y) = PLANE_START;
    state.ground_y = FLOOR;
    state.grounded = false;
    state.cam_x = 0.0;
    let mut g = HorseState::new(state.difficulty, &mut state.rng);
    g.rig.set_health(state.hp);
    g.rig.plane.bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<HorseState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// Amuletos de vida y `Hub::enter`.
pub fn set_plane_health(state: &mut GameState, hp: i32) {
    game(state).rig.set_health(hp);
}

/// Durante las tarjetas entra el avion y el caballo se asoma; en el ultimo cuadro empieza el nivel.
pub fn update_intro(state: &mut GameState, dt: f32) {
    plane::step_intro(state, dt);
    update(state, dt);
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    g.life.tick(state, dt, BLAST.0, BLAST.1);
    let cards = state.intro_state == INTRO_STATE_BATTLE && state.intro_timer < INTRO_CARD_START + INTRO_READY_LEN;
    g.step(&mut state.rng, !cards, dt);
    state.hp = g.rig.plane.status.health.max(0);
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// La camara no se mueve (`moveX` y `moveY` a 0).
pub fn camera_target(_: &GameState) -> f32 {
    0.0
}
