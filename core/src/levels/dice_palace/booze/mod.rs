//! Tipsy Troop (`LEVEL_DICE_BOOZE`, `scene_level_dice_palace_booze`): licorera, martini y vaso, cada uno con su vida.
//!
//! - `props.rs`: `LevelProperties.DicePalaceBooze` por dificultad;
//! - `drinks.rs`: las tres bebidas; `olives.rs`: las aceitunas del martini y sus pimientos;
//! - `areas.rs`: colliders animados; `hits.rs`: dano, parry y contacto; `view.rs`: lo que hace falta para dibujar.
use super::*;

mod areas;
mod drinks;
mod hits;
mod olives;
mod props;
#[cfg(test)]
mod tests;
mod view;
use drinks::Drink;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
pub(super) use hits::shapes;
use olives::{MAX_OLIVES, Olive};
use props::{PROPS, Props};
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use view::{BoozePiece, BoozeView};

/// `Level.bounds` (640) menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-615.0, 615.0);
/// `Level_Ground`.
pub const FLOOR: f32 = -312.9969;
const PLAYER_X: f32 = -390.0;

pub const DECANTER: usize = 0;
pub const MARTINI: usize = 1;
pub const TUMBLER: usize = 2;
const TUMBLER_AT: (f32, f32) = (-127.0, -195.0);
/// `sprayYRoot`.
const SPRAY_Y: f32 = 94.0;
/// `LevelBossDeathExploder` de cada bebida: centro y radio.
const BLAST: [(f32, f32, f32); 3] = [(536.0, -32.7, 146.17), (251.7, -15.1, 80.53), (334.16, -195.0, 100.0)];

pub const PIMENTO: u8 = 1;
pub const PIMENTO_PINK: u8 = 2;
const N_SHOTS: usize = 8;
const N_SPRAYS: usize = 2;

/// Avisos de sonido (contadores que solo suben).
#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Cue {
    DecanterAttack = 0,
    DecanterSpray = 1,
    DecanterDeath = 2,
    MartiniAttack = 3,
    MartiniDeath = 4,
    /// `booze_tumbler_attack`; el chorro suena medio segundo despues.
    TumblerAttack = 5,
    TumblerSpray = 6,
    TumblerDeath = 7,
    OliveAttack = 8,
    OliveDeath = 9,
}

pub const N_CUES: usize = 10;

/// Chorro de la licorera.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Spray {
    pub x: f32,
    pub tick: u16,
    pub on: bool,
}

impl Slot for Spray {
    fn is_free(&self) -> bool {
        !self.on
    }
}

impl Spray {
    /// Cuadros que dura el dibujo (25 a 24 fps).
    const LAST: u16 = 62;

    pub fn area(&self) -> Option<(f32, f32, f32, f32)> {
        areas::area(&areas::SPRAY_DOWN, self.tick as u32, (self.x, SPRAY_Y)).filter(|_| self.on)
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct BoozeState {
    life: BossLife,
    drinks: [Drink; 3],
    olives: [Olive; MAX_OLIVES],
    sprays: Pool<Spray, N_SPRAYS>,
    shots: Pool<Proj, N_SHOTS>,
    cues: [u8; N_CUES],
    difficulty: u8,
    /// `pinkShotIndex` del martini.
    pink: u8,
    /// Bebida que recibio el ultimo golpe.
    struck: u8,
    target: hits::Target,
}

const _: () = assert!(core::mem::size_of::<BoozeState>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<BoozeState>() <= 8);

fn game(state: &mut GameState) -> &mut BoozeState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_BOOZE);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<BoozeState>() }
}

fn game_ref(state: &GameState) -> &BoozeState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_BOOZE);
    unsafe { &*state.level_data.as_ptr().cast::<BoozeState>() }
}

impl BoozeState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let p = &PROPS[difficulty as usize];
        let turn = |rng: &mut u32, n: usize| rand_int(rng, 0, n as i32) as u8;
        let n = p.olive_x.len();
        let first = (turn(rng, n), turn(rng, n));
        let mut olives = [Olive::default(); MAX_OLIVES];
        for (i, o) in olives.iter_mut().enumerate().take(n) {
            *o = Olive::new(p, rng, ((first.0 + i as u8) % n as u8, (first.1 + i as u8) % n as u8));
        }
        BoozeState {
            life: BossLife::new(3.0 * p.hp, 1),
            drinks: [
                Drink::new(p.hp, turn(rng, props::DECANTER_DELAYS.len())),
                Drink::new(p.hp, 0),
                Drink::new(p.hp, turn(rng, p.tumbler_delays.len())),
            ],
            olives,
            sprays: Pool::default(),
            shots: Pool::default(),
            cues: [0; N_CUES],
            difficulty,
            // `LevelInit` gasta un turno por aceituna
            pink: (turn(rng, props::PINKS.len()) + n as u8) % props::PINKS.len() as u8,
            struck: 0,
            target: hits::Target::Drink(0),
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn cue(&mut self, cue: Cue) {
        self.cues[cue as usize] = self.cues[cue as usize].wrapping_add(1);
    }

    fn step(&mut self, state: &mut GameState, dt: f32) {
        // FixedUpdate: pimientos
        for p in self.shots.active_mut().iter_mut().filter(|p| p.kind != 0) {
            p.t += dt;
            p.x += p.vx * dt;
            p.y += p.vy * dt;
            if p.x.abs() > 900.0 || p.y.abs() > 700.0 {
                p.kind = 0;
            }
        }
        self.shots.trim();
        for s in self.sprays.active_mut().iter_mut().filter(|s| s.on) {
            s.tick += 1;
            s.on = s.tick <= Spray::LAST;
        }
        self.sprays.trim();
        let player = player_center(state);
        let wave = self.drinks[TUMBLER];
        if !self.life.dead {
            self.step_drinks(&mut state.rng, player);
        }
        self.step_olives(player, dt);
        self.animate_drinks(state, dt);
        let now = self.drinks[TUMBLER];
        if now.clip == drinks::ATTACK {
            if wave.clip != drinks::ATTACK {
                self.cue(Cue::TumblerAttack);
            } else if wave.t < 0.5 && now.t >= 0.5 {
                self.cue(Cue::TumblerSpray);
            }
        }
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let (x, y, hw, hh) = self.body(self.main_target());
        self.life.sync_enemy(state, x, y, hw, hh);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_DICE_BOOZE;
    (state.x, state.y, state.ground_y) = (PLAYER_X, FLOOR, FLOOR);
    state.cam_x = 0.0;
    let g = BoozeState::new(state.difficulty, &mut state.rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<BoozeState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    state.enemy.phase = 0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// Las bebidas se mueven desde que carga la escena.
pub fn update_intro(state: &mut GameState, dt: f32) {
    update(state, dt);
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    let (x, y, _) = BLAST[g.struck as usize];
    g.life.tick(state, dt, x, y);
    g.step(state, dt);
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
