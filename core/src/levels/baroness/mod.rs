//! Baroness von Bon Bon (Isla 2), armada con las piezas de LevelKit.
//!
//! Tres de cinco minijefes salen del castillo de uno en uno; despues, en Regular y Expert, el castillo persigue al
//! jugador (en Simple se vence a la Baronesa asomada arriba).
//!
//! - `props.rs`: los valores de Unity por dificultad; `boxes.rs`: colliders;
//! - `castle.rs`: la puerta y el turno de los minijefes; `head.rs`: la Baronesa asomada;
//! - `mini.rs` (el minijefe en turno) con `gumball.rs`, `waffle.rs`, `candy_corn.rs`, `cupcake.rs`, `jawbreaker.rs`;
//! - `jellybeans.rs`, `chase.rs` (fase final), `shots.rs` (proyectiles), `rides.rs` (plataforma);
//! - `hits.rs`: balas, dano, parry y contacto; `view.rs`: lo que hace falta para dibujar un cuadro.
//!
//! Fuentes: `BaronessLevel*.cs`, `LevelProperties.Baroness`, los prefabs, los clips y `scene_level_baroness.unity`.
//! Tiempos y cajas calibrados con seis trazas de Steam en Regular (`tests/steam.rs`). Simple y Expert usan las
//! mismas formulas con sus valores, sin traza propia. Los minijefes no son invulnerables al salir (Steam tampoco).
use super::boss::{BossLife, DamageOutcome, flash_again};
use super::common::*;
use super::hit_pause;
use super::hitbox::{HitRole, PlacedBox, Shape};
use super::minion::Minion;
use super::pattern::{DeckMode, PatternDeck};
use super::platform::{Ease, MovingPlatform};
use super::pool::{Pool, Slot};
use super::proj::{Proj, angle_of, unit_to};
use super::rand::{rand_bool, rand_int, rand_range};
use super::rider::Rider;
use super::script::{self, Cue};
use crate::math::{cosf, floorf, sinf, sqrtf, wrap_degrees};
use crate::types::*;

mod anim;
mod boxes;
mod candy_corn;
mod castle;
mod chase;
mod cupcake;
mod cupcake_boxes;
mod fx;
mod gumball;
mod head;
mod hits;
mod jawbreaker;
mod jellybeans;
mod mini;
mod orbit;
mod props;
mod rides;
mod shots;
mod tail;
#[cfg(test)]
mod tests;
mod view;
mod view_fill;
mod waffle;
use castle::Castle;
use chase::Chase;
use head::Baroness;
use hits::Target;
pub use hits::{apply_damage, circle_hits, hits_player, try_parry, vulnerable};
use jellybeans::{Bean, Spawner};
use mini::{Husk, Mini, Stopped};
use props::{PROPS, Props};
pub use rides::platforms_before_player;
pub use rides::{can_drop_through, drop_through};
pub use view::BaronessView;
#[allow(unused_imports)]
pub use view::{BaronessPiece, PieceKind};
#[allow(unused_imports)]
pub use {anim::Track, fx::FxKind};

const DEG: f32 = core::f32::consts::PI / 180.0;
/// Suelo, paredes y puntos de `scene_level_baroness.unity`.
pub const FLOOR: f32 = -250.0;
const LEFT: f32 = -700.0;
const RIGHT: f32 = 432.0;
/// Paredes menos medio cuerpo del jugador (25).
pub const X_BOUNDS: (f32, f32) = (LEFT + 25.0, RIGHT - 25.0);
const PLAYER_START_X: f32 = -410.0;
const EMERGE: (f32, f32) = (481.7, -168.0);
const PIVOT: (f32, f32) = (-74.0, -24.0);

/// `LevelBossDeathExploder` del castillo: su transform mas `offset`, y `radius`.
const KO_BLAST: (f32, f32) = (186.0 + 207.14, 11.0 - 48.1);
const KO_BLAST_R: f32 = 260.67;

const N_SHOTS: usize = 32;
const N_BEANS: usize = 8;
const N_HEADS: usize = 6;

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Stage {
    /// Los minijefes.
    Castle,
    /// Solo Simple: la Baronesa asomada hasta caer.
    LastStand,
    ChaseIntro,
    Chase,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct BaronessState {
    /// Vida del castillo; la de los minijefes va aparte.
    life: BossLife,
    difficulty: u8,
    stage: Stage,
    target: Target,
    rider: Rider,
    platform: MovingPlatform,
    platform_right: bool,
    sag: rides::Sag,
    castle: Castle,
    baroness: Baroness,
    boss: Mini,
    boss_hp: f32,
    husk: Husk,
    stopped: [Stopped; jawbreaker::MAX_MINIS],
    /// Vida total de los tres minijefes elegidos y la que ya se les quito (barra de progreso).
    mini_total: f32,
    mini_dealt: f32,
    beans_spawner: Spawner,
    beans: Pool<Bean, N_BEANS>,
    corn: Pool<Minion, { candy_corn::N_CORN }>,
    shots: Pool<Proj, N_SHOTS>,
    heads: Pool<shots::Head, N_HEADS>,
    chase: Chase,
    /// Segundos de pelea (tambien tras el K.O.) y desde el K.O.
    clock: f32,
    ko_t: f32,
    /// Segundos desde que salio el minijefe en turno.
    boss_age: f32,
    /// Cuadros que le quedan parado al jefe en turno por un golpe de super (`hit_pause`).
    held: u8,
    /// El jugador en el cuadro anterior (x, centro, pies): asi lo ven el rompemuelas y el racimo.
    seen: Option<(f32, f32, f32)>,
    fx: fx::Effects,
    bursts: super::boss::Bursts,
}

const _: () = assert!(core::mem::size_of::<BaronessState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<BaronessState>() <= 8);

fn game(state: &mut GameState) -> &mut BaronessState {
    debug_assert_eq!(state.level_id, LEVEL_BARONESS);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<BaronessState>() }
}

fn game_ref(state: &GameState) -> &BaronessState {
    debug_assert_eq!(state.level_id, LEVEL_BARONESS);
    unsafe { &*state.level_data.as_ptr().cast::<BaronessState>() }
}

impl BaronessState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let p = &PROPS[difficulty as usize];
        let castle = Castle::new(p.open, rng);
        BaronessState {
            life: BossLife::new(p.castle_hp, 1),
            difficulty,
            stage: Stage::Castle,
            target: Target::Main,
            rider: Rider::NONE,
            platform: rides::platform(),
            platform_right: false,
            sag: rides::Sag::default(),
            castle,
            baroness: Baroness::new(&p.head, rng),
            boss: Mini::None,
            boss_hp: 0.0,
            husk: Husk::default(),
            stopped: Default::default(),
            mini_total: castle.order.iter().map(|&id| Mini::hp_of(id, p)).sum(),
            mini_dealt: 0.0,
            beans_spawner: Spawner::new(&p.beans, rng),
            beans: Pool::default(),
            corn: Pool::default(),
            shots: Pool::default(),
            heads: Pool::default(),
            chase: Chase::new(),
            clock: 0.0,
            ko_t: 0.0,
            boss_age: 0.0,
            held: 0,
            seen: None,
            fx: Pool::default(),
            bursts: Default::default(),
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    /// `player` es el centro del jugador (`player.center`); el racimo y las cabezas van a sus pies (`transform.position`).
    fn step(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        let p = self.props();
        let feet = (state.x, state.y);
        let held = hit_pause::step(&mut self.held);
        match self.stage {
            Stage::Castle => self.step_castle(state, dt),
            Stage::ChaseIntro | Stage::Chase => self.step_chase(state, feet, dt),
            Stage::LastStand => {}
        }
        self.boss_age += dt;
        let now = (player.0, player.1, state.y);
        let (sx, center, below) = self.seen.replace(now).unwrap_or(now);
        self.boss.step(p, &mut self.shots, &mut self.corn, (sx, center), held, &mut state.rng, dt);
        let shut = self.castle.gate == castle::Gate::Shut;
        self.baroness.step(&p.head, &mut self.shots, (sx, below), &mut state.rng, dt);
        let may = self.stage == Stage::LastStand || (shut && !matches!(self.boss, Mini::None));
        self.beans_spawner.step(&p.beans, &mut self.beans, may, &mut state.rng, dt);
        for h in self.heads.active_mut().iter_mut().filter(|h| h.alive) {
            h.step(&p.head, feet, dt);
        }
        self.heads.trim();
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_BARONESS;
    state.ground_y = FLOOR;
    (state.x, state.y) = (PLAYER_START_X, FLOOR);
    state.cam_x = camera_target(state);
    let g = BaronessState::new(state.difficulty, &mut state.rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<BaronessState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    sync_enemy(state, &g);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// `state.enemy` sigue al jefe en turno; su vida es la del total de la pelea.
fn sync_enemy(state: &mut GameState, g: &BaronessState) {
    let (x, y, hw, hh) = match g.main_box() {
        Some(PlacedBox { x, y, shape: Shape::Box { hw, hh }, .. }) => (x, y, hw, hh),
        Some(PlacedBox { x, y, shape: Shape::Circle { r }, .. }) => (x, y, r, r),
        None => (boxes::head_box().x, boxes::head_box().y, 0.0, 0.0),
    };
    g.life.sync_enemy(state, x, y, hw, hh);
    state.enemy.max_hp = g.mini_total + g.life.max_hp;
    state.enemy.hp = (g.mini_total - g.mini_dealt).max(0.0) + g.life.hp;
}

/// Durante las tarjetas el castillo espera; se mueve en cuanto aparece.
pub fn update_intro(state: &mut GameState, dt: f32) {
    if state.intro_state == INTRO_STATE_SPAWN {
        update(state, dt);
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    g.after_player(state);
    g.clock += dt;
    state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
    if g.life.dead {
        g.ko_t += dt;
        g.chase.roll(g.props().peppermint_speed, dt);
        g.bursts.step(state, KO_BLAST, KO_BLAST_R, dt);
    } else {
        let player = (state.x, player_combat_box(state).0);
        g.step(state, player, dt);
    }
    g.step_leftovers(state, dt);
    g.step_platform(dt); // tras el K.O. sigue: el jugador puede ir encima
    sync_enemy(state, &g);
    *game(state) = g;
}

impl BaronessState {
    /// Lo que sigue moviendose aunque la pelea haya terminado.
    fn step_leftovers(&mut self, state: &mut GameState, dt: f32) {
        let p = self.props();
        jellybeans::step_beans(&mut self.beans, p.beans.speed, dt);
        candy_corn::step_minis(&mut self.corn, p.candy.mini_speed, dt);
        shots::step(&mut self.shots, &mut self.fx, p.gumball.gravity, dt);
        let husk = self.husk;
        self.husk.step(self.props(), dt);
        if husk.id == mini::JAW && self.husk.id == 0 {
            fx::spawn(&mut self.fx, FxKind::Ghost, 0, husk.x, husk.y);
        }
        self.step_husk_bursts(state, dt);
        for s in &mut self.stopped {
            s.step(dt);
        }
        fx::step(&mut self.fx, dt);
    }
}

/// Fraccion del avance en la que cae cada minijefe, en el orden en que salen (`Timeline` de Unity).
fn death_marks(g: &BaronessState) -> [f32; castle::N_MINIS] {
    let total = g.mini_total + g.life.max_hp;
    let mut sum = 0.0;
    g.castle.order.map(|id| {
        sum += Mini::hp_of(id, g.props());
        sum / total
    })
}

pub fn death_progress(state: &GameState) -> f32 {
    let g = game_ref(state);
    let total = g.mini_total + g.life.max_hp;
    ((g.mini_dealt + g.life.max_hp - g.life.hp) / total).clamp(0.0, 1.0)
}

/// `LevelCamera`: recorre 60 px mientras el jugador cruza la arena (Steam: -43.6 con el jugador en -410).
pub fn camera_target(state: &GameState) -> f32 {
    -59.0 + (state.x.clamp(LEFT, RIGHT) - LEFT) * 60.0 / (RIGHT - LEFT)
}
