//! Enemigos de Forest Follies (capa 3 del bosque). Cada tipo en su archivo, portado de su script C#:
//! acorn.rs (AcornMaker, Acorn, AcornPropeller, AcornSpawner), ground.rs + ground_co.rs (BlobRunner, FlowerGrunt,
//! spawners de tierra y flotantes, JumpTrigger), chomper.rs, shooter.rs (Lobber, Mushroom y proyectiles),
//! spiker.rs (PathMovementEnemy) y butterfly.rs (TreePlatformingLevelButterfly*).
//! Orden por cuadro (corre despues del motor del jugador, antes de la camara): FixedUpdate de los enemigos y corrutinas
//! WaitForFixedUpdate, triggers de fisica, Update (corrutinas yield null) y Animator.
#![allow(
    clippy::too_many_arguments,
    clippy::needless_range_loop,
    clippy::field_reassign_with_default,
    clippy::collapsible_match
)]
pub mod acorn;
pub mod butterfly;
pub mod chomper;
#[rustfmt::skip]
pub mod data;
mod golden;
pub mod ground;
pub mod ground_co;
mod hits;
pub mod props;
mod sfx;
pub mod shooter;
pub mod spiker;
#[cfg(test)]
mod tests;
pub mod types;
pub mod util;
pub mod view;

use self::acorn::*;
use self::butterfly::*;
use self::chomper::*;
use self::data::*;
pub use self::golden::{clear, update_pre_start, update_started};
use self::ground::*;
use self::ground_co::*;
#[cfg(test)]
pub use self::hits::PARRY_FROM_TRACE;
pub use self::hits::{apply_damage, circle_hits, debug_shapes, hits_player, target_damageable, try_parry};
use self::sfx::{maker_events, sfx_changes, sfx_snapshot};
use self::shooter::*;
use self::spiker::*;
use self::types::*;
use self::util::*;
use super::game::{ForestGame, game, game_ref, player_center};
use crate::types::*;
mod step;
pub(super) use self::step::step;
use self::step::*;

pub const MAX_GROUND: usize = 15;
pub const MAX_SHOTS: usize = 10;
pub const MAX_EXPLOSIONS: usize = 3;

#[derive(Clone, Copy)]
pub struct Enemies {
    pub rng: u32,
    /// Level.OnLevelStartEvent ya corrio y tiempo desde entonces (para los _startDelay).
    pub level_started: bool,
    pub level_t: f32,
    pub maker: Maker,
    pub acorns: [Acorn; MAX_ACORNS],
    pub propellers: [Propeller; MAX_PROPELLERS],
    pub acorn_sp: SpawnLoop,
    pub ground: [Ground; MAX_GROUND],
    pub grunt_sp: [SpawnLoop; GRUNT_SPAWNERS.len()],
    pub float_sp: [FloatLoop; FLOAT_SPAWNERS.len()],
    pub chompers: [Chomper; CHOMPERS.len()],
    pub chomper_sp: u8,
    pub lobbers: [Shooter; LOBBERS.len()],
    pub mushrooms: [Shooter; MUSHROOMS.len()],
    /// ForestPlatformingLevelMushroomProjectile.numUntilPink (static).
    pub num_until_pink: i32,
    pub shots: [Shot; MAX_SHOTS],
    pub explosions: [Explosion; MAX_EXPLOSIONS],
    pub spikers: [Spiker; SPIKERS.len()],
    pub butterflies: [Butterfly; N_BUTTERFLIES],
    pub butterfly_sp: butterfly::Spawner,
    /// Ultimo objetivo tocado por una bala del jugador (hits.rs).
    pub last_kind: u8,
    pub last_idx: u8,
    /// Posicion de los movers al final del cuadro anterior (arrastre de los enemigos hijos de una plataforma).
    pub mover_prev: [(f32, f32); super::movers::N_MOVERS],
    /// Sonidos de este tick (view::SFX_*); update_frame los limpia al empezar.
    pub sfx: u32,
}

pub fn init(seed: u32) -> Enemies {
    let mut rng = seed ^ 0x5EED_F0E5;
    let mut ground = [Ground::default(); MAX_GROUND];
    for (i, d) in GROUND.iter().enumerate() {
        ground[i] = Ground::new(d.kind, d.x, d.y, d.dir, false);
        if d.kind == GK_BLOB {
            ground[i].anim_t = 0.0;
        }
    }
    let mut grunt_sp = [SpawnLoop::default(); GRUNT_SPAWNERS.len()];
    for (s, d) in grunt_sp.iter_mut().zip(GRUNT_SPAWNERS.iter()) {
        if !d.random_side {
            s.idx = rnd_int(&mut rng, 0, d.pattern.len() as i32) as u8; // Awake
        }
    }
    let mut acorn_sp = SpawnLoop::default();
    acorn_sp.idx = rnd_int(&mut rng, 0, ACORN_LR.len() as i32) as u8;
    acorn_sp.idx2 = rnd_int(&mut rng, 0, ACORN_Y.len() as i32) as u8;
    let mut lobbers = [Shooter::default(); LOBBERS.len()];
    for l in lobbers.iter_mut() {
        *l = shooter::init(SH_LOBBER, &mut rng);
    }
    let mut mushrooms = [Shooter::default(); MUSHROOMS.len()];
    let mut pink = 1;
    for m in mushrooms.iter_mut() {
        *m = shooter::init(SH_MUSHROOM, &mut rng);
        pink = rnd_int(&mut rng, props::MUSH_PINK.0, props::MUSH_PINK.1); // cada Awake pisa el static
    }
    let mut chompers = [Chomper::default(); CHOMPERS.len()];
    for (i, c) in chompers.iter_mut().enumerate() {
        *c = chomper::init(i);
    }
    let mut spikers = [Spiker::default(); SPIKERS.len()];
    for (i, s) in spikers.iter_mut().enumerate() {
        *s = spiker::init(i);
    }
    Enemies {
        rng,
        level_started: false,
        level_t: 0.0,
        maker: maker_init(),
        acorns: [Acorn::default(); MAX_ACORNS],
        propellers: [Propeller::default(); MAX_PROPELLERS],
        acorn_sp,
        ground,
        grunt_sp,
        float_sp: [FloatLoop::default(); FLOAT_SPAWNERS.len()],
        chompers,
        chomper_sp: 0,
        lobbers,
        mushrooms,
        num_until_pink: pink,
        shots: [Shot::default(); MAX_SHOTS],
        explosions: [Explosion::default(); MAX_EXPLOSIONS],
        spikers,
        butterflies: [Butterfly::default(); N_BUTTERFLIES],
        butterfly_sp: butterfly::Spawner::default(),
        last_kind: 0,
        last_idx: 0,
        mover_prev: [(0.0, 0.0); super::movers::N_MOVERS],
        sfx: 0,
    }
}

fn add_ground(en: &mut Enemies, e: Ground) {
    if let Some(slot) = en.ground.iter_mut().find(|g| !g.active) {
        *slot = e;
    }
}

/// Cuadro de los enemigos.
/// Plataformas que mueven los enemigos (corrutinas de Update, antes del arrastre del jugador): ninguna en el bosque.
pub fn step_platforms(_g: &mut super::game::ForestGame, _dt: f32) {}

pub fn update(state: &mut GameState, dt: f32) {
    let pc = player_center(state);
    let (px, py) = (state.x, state.y);
    let alive = state.hp > 0;
    let fight = state.intro_state == INTRO_STATE_FIGHT;
    let mut en = game_ref(state).en;
    {
        let g = game_ref(state);
        step(&mut en, g, pc, px, py, alive, fight, dt);
    }
    game(state).en = en;
}

fn add_shot(en: &mut Enemies, s: Shot) {
    if let Some(slot) = en.shots.iter_mut().find(|p| !p.active) {
        *slot = s;
    }
}
