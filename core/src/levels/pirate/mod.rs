//! Capitan Brineybeard (Isla 3, `LEVEL_PIRATE`), armado con las piezas de LevelKit.
//!
//! - `defs.rs` / `props.rs`: `LevelProperties.Pirate` por dificultad;
//! - `director.rs`: el orden de ataques (`piratePattern_cr`);
//! - `gunner.rs` (pirata y canon), `barrel.rs`, `shark.rs`, `squid.rs`, `dogfish.rs`, `boat.rs`;
//! - `fx.rs`: efectos sueltos que solo se dibujan;
//! - `hits.rs`: cajas, dano, parry y contacto; `view.rs`: `PirateView`, lo que hace falta para dibujar.
//!
//! Fuentes: `PirateLevel*.cs`, `scene_level_pirate.unity`, prefabs y `.anim`. Calibrado contra
//! `trace_pirate_20261221_{223119,223312}` (Normal). Sin medir en Steam: Simple y Experto (salen del C#).
//! Simple no tiene transformacion del barco: se gana al vaciar la vida del pirata.
use super::common::*;
use super::proj::unit_to;
use crate::math::cosf;
use crate::types::*;
use crate::vfx::trigger_shake;

mod barrel;
mod boat;
mod defs;
mod director;
mod dogfish;
mod fx;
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
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use fx::{
    FX_BARREL_DUST, FX_BUBBLE_DIE, FX_BULLET_DIE, FX_CANNON_SMOKE, FX_DOG_BOOM, FX_DOG_SPLASH, FX_INK_DIE, FX_MUZZLE,
    FX_PINK_DIE, FX_SPLAT_LARGE, FX_SPLAT_SMALL, FX_WHISTLE,
};
use fx::{Fx, N_FX};
use gunner::{Gunner, N_BALLS, N_BULLETS};
#[cfg(test)]
pub use hits::PARRY_FROM_TRACE;
pub use hits::{apply_damage, circle_hits, hits_player, try_parry, vulnerable};
use props::PROPS;
use shark::Shark;
use squid::{Ink, N_BLOBS, Squid};
#[allow(unused_imports)]
pub use view::{PirateFxView, PirateShot, PirateView};

/// Muros de la arena (Steam: x del jugador entre -615 y 228).
pub const X_BOUNDS: (f32, f32) = (-615.0, 228.0);
/// `Level_Ground`.
pub const FLOOR: f32 = -241.0;
const PLAYER_START: (f32, f32) = (-290.0, FLOOR);
/// `PingPong` del balanceo en el primer cuadro (Steam: barco en y = -132.6, bajando).
const BOB_PHASE: f32 = 0.249;

/// Cuadros de las tarjetas de inicio, hasta `Level.Started`.
const INTRO: u16 = ((INTRO_CARD_START + INTRO_READY_LEN) * 60.0 + 0.5) as u16;

/// Una x donde nunca pasa nada (finita: la FPU de la PSP se detiene con los infinitos).
const NOBODY: f32 = -10_000.0;
/// Del K.O. a `OnLevelEnd`, sin contar la pausa de la tarjeta.
const LEVEL_END: u16 = 147;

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
    /// Cuadros que faltan para `Level.Started` (0 en la pelea).
    lead: u16,
    dir: Director,
    gunner: Gunner,
    barrel: BarrelState,
    shark: Shark,
    squid: Squid,
    ink: Ink,
    blobs: Pool<Proj, N_BLOBS>,
    dogs: Pool<DogFish, N_DOGS>,
    /// Cuadros desde que entro el periscopio (0 = no ha entrado).
    scope_t: u16,
    boat: BoatState,
    /// Cuadros desde el K.O.
    over_t: u16,
    fx: Pool<Fx, N_FX>,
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
            lead: 0,
            dir: Director::new(props, rng),
            gunner: Gunner::new(),
            barrel: BarrelState::new(props.barrel.move_time),
            shark: Shark::default(),
            squid: Squid::default(),
            ink: Ink::default(),
            blobs: Pool::default(),
            dogs: Pool::default(),
            scope_t: 0,
            boat: BoatState::default(),
            over_t: 0,
            fx: Pool::default(),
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
        let t = ((self.frame as f32 - f32::from(self.lead)) / 120.0 - BOB_PHASE).abs();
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

    /// `LaunchPirate` (`Shake(15, 1)`) y el laser: `StartShake(2)` mientras dura y `EndShake(0.4)`.
    fn step_boat_shake(&self, state: &mut GameState) {
        if self.life.dead {
            return;
        }
        if self.boat.launches() {
            trigger_shake(state, 15.0, 1.0);
        }
        let firing = self.boat.beam_t > 0;
        // sin tapar una sacudida mas fuerte (el barril)
        let calm = state.shake_timer >= state.shake_duration || state.shake_amount <= 2.0;
        if firing && calm && self.boat.beam_end_t <= 1 {
            trigger_shake(state, 2.0, 0.4);
        }
    }

    /// Centro de `LevelBossDeathExploder`: el del pirata (Simple) o el del barco ya transformado. `Random.Range(-1, 1)`
    /// solo da -1 o 0: las explosiones caen hacia abajo y a la izquierda de su `offset`.
    fn blast_center(&self) -> (f32, f32) {
        if self.boat.raised() { (454.7 - 120.0, 48.2 - 120.0) } else { (503.9 - 75.0, 175.9 - 75.0 + self.bob()) }
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let (x, y, hw, hh) = self.boss_box().unwrap_or((state.enemy.x, state.enemy.y, 0.0, 0.0));
        self.life.sync_enemy(state, x, y, hw, hh);
        state.enemy.phase = self.boat.started() as u8;
    }

    fn step(&mut self, state: &mut GameState, dt: f32) {
        self.frame += 1;
        self.lead = 0;
        // primero los efectos: el que nazca en este cuadro se dibuja en su cuadro 0
        self.step_fx();
        self.scope_t = self.scope_t.saturating_add(u16::from(self.scope_t > 0));
        let (cy, hw, hh) = player_combat_box(state);
        let player = (state.x, cy, hw, hh);
        if !self.life.dead {
            self.step_director(&mut state.rng);
            self.step_boat();
        } else {
            self.boat.step_beam();
            if let Some(boat) = self.props().boat.as_ref() {
                self.boat.step_shots(boat.bullet_speed);
            }
            self.over_t = self.over_t.saturating_add(1);
            if self.over_t == LEVEL_END {
                self.end_shots();
            }
        }
        self.step_gunner((state.x, cy), dt);
        let props = self.props();
        // el K.O. no lo detiene; a un jugador muerto no lo busca (`!IsDead`)
        self.barrel.step(&props.barrel, if state.hp > 0 { state.x } else { NOBODY }, dt);
        if self.barrel.smashed() {
            trigger_shake(state, 8.0, 0.6);
            self.add_fx(FX_BARREL_DUST, self.barrel.x, self.barrel.y);
        }
        self.shark.step(&props.shark, dt);
        if self.shark.bites() {
            trigger_shake(state, 12.0, 0.5);
        }
        if self.step_squid(&mut state.rng, player, dt) {
            trigger_shake(state, 4.0, 0.3);
        }
        self.step_boat_shake(state);
        self.step_dogs(dt);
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

/// En las tarjetas el barco se mece, el barril espera y el capitan se rie. Tras `WALLOP!` (`INTRO_STATE_SPAWN`) la
/// pelea ya corre: ahi es `Level.Started`, el cuadro 0 de las trazas.
pub fn update_intro(state: &mut GameState, dt: f32) {
    if state.intro_state != INTRO_STATE_BATTLE {
        update(state, dt);
        return;
    }
    let lead = frames((INTRO_CARD_START + INTRO_READY_LEN - state.intro_timer).max(0.0));
    let g = game(state);
    g.lead = lead;
    g.gunner.intro(lead);
    g.barrel.t = INTRO.saturating_sub(lead);
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    if g.life.dead {
        let (x, y) = g.blast_center();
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
