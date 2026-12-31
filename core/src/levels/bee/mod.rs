//! Rumor Honeybottoms (Isla 3, `LEVEL_BEE`), armado con las piezas de LevelKit.
//!
//! - `props.rs`: `LevelProperties.Bee` por dificultad;
//! - `platforms.rs`: plataformas que pasan, subirse, bajarse y la miel;
//! - `guard.rs`: fase 1 (policia, bombas y obreras);
//! - `queen.rs` (hechizos) y `chain.rs` (cadena): fase 2; `airplane.rs`: fase 3;
//! - `saws.rs`: collider y sierras del avion; `hits.rs`: dano, parry y contacto;
//! - `scenery.rs`: fondo, explosiones, estelas y K.O. (solo se ven);
//! - `view.rs`: `BeeView`, lo que hace falta para dibujar un cuadro.
//!
//! Fuentes: `BeeLevel*.cs`, `scene_level_bee.unity`, prefabs y `.anim`. Calibrado contra
//! `trace_bee_20261221_{221933,222117,222213,222314,222354,222517,222556}` (Normal).
//! Sin medir en Steam: Simple y Experto (salen del C#). Simple no tiene avion.
//!
//! Falta al integrar: `player/update.rs` debe llamar a `can_drop_through`/`drop_through` (abajo + salto) y
//! `weapons/loadout_step` usar `floor_y()` como suelo de `LEVEL_BEE`.
use super::boss::{Bursts, HIT_FLASH_TIME};
use super::common::*;
use super::platform::Ease;
use super::proj::{angle_of, rotate, unit_to};
use crate::math::{cosf, sinf, sqrtf, wrap_degrees};
use crate::rng::next_rand;
use crate::types::*;

mod airplane;
mod chain;
mod guard;
mod hits;
mod platforms;
mod props;
mod queen;
mod saws;
mod scenery;
#[cfg(test)]
mod tests;
mod view;
pub use hits::{apply_damage, circle_hits, hits_player, try_parry, vulnerable};
#[allow(unused_imports)] // los enganches de `player/` y `weapons/` faltan (ver arriba)
pub use platforms::{can_drop_through, drop_through, floor_y, platforms_before_player};
use props::{PROPS, Props};
use queen::{Act, WARNING};
use scenery::{FxKind, Scenery};
#[allow(unused_imports)]
pub use view::{BeeFx, BeePiece, BeePlatform, BeeView, PieceKind};

/// Paredes del nivel (±680) menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-655.0, 655.0);
/// Parado sobre la plataforma central de abajo (222556 f0).
const PLAYER_START: (f32, f32) = (-405.0, -72.5);

/// A quien toco la ultima bala.
#[repr(C)]
#[derive(Clone, Copy, PartialEq)]
enum Target {
    Boss,
    Grunt(u8),
    /// Recibe la bala y no le pasa nada (seguidores).
    Shield,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct BeeState {
    life: BossLife,
    difficulty: u8,
    /// Patron que sigue y fase para la que se eligio.
    order_at: u8,
    order_phase: u8,
    /// Falta revisar la miel en este cuadro.
    pit_check: bool,
    target: Target,
    rider: Rider,
    cam_x: f32,
    platforms: platforms::Platforms,
    guard: guard::Guard,
    /// Explosiones del policia mientras se despide.
    bursts: Bursts,
    grunt_line: guard::GruntLine,
    queen: queen::Queen,
    plane: airplane::Plane,
    bombs: Pool<guard::Bomb, { guard::N_BOMBS }>,
    bits: Pool<Proj, { guard::N_BITS }>,
    grunts: Pool<guard::Grunt, { guard::N_GRUNTS }>,
    triangles: Pool<queen::Triangle, { queen::N_TRIANGLES }>,
    seeds: Pool<Proj, { queen::N_SEEDS }>,
    followers: Pool<queen::Follower, { queen::N_FOLLOWERS }>,
    spits: Pool<chain::Spit, { chain::N_SPITS }>,
    bolts: Pool<airplane::Bolt, { airplane::N_BOLTS }>,
    scenery: Scenery,
}

const _: () = assert!(core::mem::size_of::<BeeState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<BeeState>() <= 8);

fn game(state: &mut GameState) -> &mut BeeState {
    debug_assert_eq!(state.level_id, LEVEL_BEE);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<BeeState>() }
}

fn game_ref(state: &GameState) -> &BeeState {
    debug_assert_eq!(state.level_id, LEVEL_BEE);
    unsafe { &*state.level_data.as_ptr().cast::<BeeState>() }
}

impl BeeState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let props = &PROPS[difficulty as usize];
        // el C# cambia de estado con `<` estricto
        let th = [props.thresholds[0] - 1e-5, props.thresholds[1] - 1e-5];
        BeeState {
            life: BossLife::with_thresholds(props.hp, &th),
            difficulty,
            order_at: 0,
            order_phase: 0,
            pit_check: true,
            target: Target::Boss,
            rider: Rider::NONE,
            cam_x: PLAYER_START.0 * 80.0 / 680.0,
            platforms: platforms::Platforms::new(props.scroll),
            guard: guard::Guard::new(),
            bursts: Bursts::default(),
            grunt_line: guard::GruntLine::new(rng),
            queen: queen::Queen::new(),
            plane: airplane::Plane::new(),
            bombs: Pool::default(),
            bits: Pool::default(),
            grunts: Pool::default(),
            triangles: Pool::default(),
            seeds: Pool::default(),
            followers: Pool::default(),
            spits: Pool::default(),
            bolts: Pool::default(),
            scenery: Scenery::new(*rng),
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn clear_shots(&mut self) {
        self.bombs.clear();
        self.bits.clear();
        self.grunts.clear();
        self.triangles.clear();
        self.seeds.clear();
        self.followers.clear();
        self.spits.clear();
        self.bolts.clear();
        self.grunt_line.wait = 0;
    }

    /// `beePattern_cr` y `airplane_cr`: con la reina libre elige lo siguiente.
    fn direct(&mut self, rng: &mut u32) {
        let phase = self.life.phase;
        if self.queen.act != Act::Idle || self.guard.on_screen() || phase == 0 {
            return;
        }
        let props = self.props();
        if phase >= 2 && props.airplane {
            self.start_morph();
            return;
        }
        let list = props.attacks[usize::from(phase >= 2)];
        if self.order_phase != phase {
            self.order_phase = phase;
            self.order_at = rand_int(rng, 0, list.len() as i32) as u8;
        }
        self.order_at = ((self.order_at as usize + 1) % list.len()) as u8;
        self.start_attack(list[self.order_at as usize], rng);
    }

    /// Centro y semiejes del blanco para `state.enemy` (a donde van las armas que persiguen). Caido el jefe se
    /// queda el ultimo: alrededor de el salen las explosiones.
    fn sync_enemy(&self, state: &mut GameState) {
        let none = if self.life.dead { (state.enemy.x, state.enemy.y) } else { (0.0, 900.0) };
        let (x, y, hw, hh) = self.main_target().unwrap_or((none.0, none.1, 0.0, 0.0));
        self.life.sync_enemy(state, x, y, hw, hh);
    }

    fn step(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        let center = (state.x, player_combat_box(state).0);
        let rng = &mut state.rng;
        self.direct(rng);
        self.step_guard(rng, dt);
        self.step_grunts(player.0, dt);
        self.step_queen(center, rng);
        self.step_plane(player.0, rng, dt);
        self.step_bombs(dt);
        self.step_spells(center, dt);
        self.step_spits(dt);
        self.step_bolts(dt);
        if let Some(center) = self.guard.blast_center() {
            if self.bursts.step(state, center, guard::BLAST_R, dt) {
                state.enemy.hit_flash = HIT_FLASH_TIME;
            }
        }
        if self.head_lands() {
            crate::vfx::trigger_shake(state, 20.0, 0.7);
        }
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_BEE;
    (state.x, state.y) = PLAYER_START;
    state.ground_y = PLAYER_START.1;
    let g = BeeState::new(state.difficulty, &mut state.rng);
    state.cam_x = g.cam_x;
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<BeeState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// Antes de `WALLOP!` nada se mueve; durante `INTRO_STATE_SPAWN` avanza el policia y las plataformas (como Grim/Baroness/Clown).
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
    if g.life.dead {
        let (x, y) = (state.enemy.x, state.enemy.y);
        g.life.tick(state, dt, x, y);
    } else {
        state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
        let player = (state.x, state.y);
        g.step(state, player, dt);
    }
    g.platforms.step(g.props().missing, &mut state.rng, dt);
    g.step_scenery();
    g.cam_x += (state.x * 80.0 / 680.0 - g.cam_x) * 0.15;
    g.pit_check = true;
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// La camara sigue al jugador en x (±80) sin doble suavizado.
pub fn camera_target(state: &GameState) -> f32 {
    (state.x * 80.0 / 680.0).clamp(-80.0, 80.0)
}
