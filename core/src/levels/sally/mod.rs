//! Sally Stageplay (Isla 3, `LEVEL_SALLY`), armada con las piezas de LevelKit.
//!
//! - `props.rs`: valores de `LevelProperties.SallyStagePlay` por dificultad;
//! - `diva.rs`: fases 1 y 2 de Sally; `house.rs`: ventanas (bebes o monjas);
//! - `stage.rs`: querubines, novio y candelabro (ruta secreta);
//! - `angel.rs`: fases 3 y 4; `shots.rs`: proyectiles;
//! - `hits.rs`: cajas, dano, parry y contacto; `anim.rs`/`clips.rs`: colliders animados;
//! - `view.rs`: `SallyView`, lo que hace falta para dibujar un cuadro.
//!
//! Fuentes: `SallyStagePlayLevel*.cs`, `scene_level_sally_stage_play.unity`, prefabs y `.anim`. Calibrado contra
//! `trace_sallystageplay_20261221_{224711,232116,232312}` (Regular).
//!
//! Sin medir en Steam: Simple y Experto (salen del C#). Simple termina en el angel y no tiene ruta secreta.
//!
//! Dibujo en PC: `shared/render_sally.cpp` (escenario) y `shared/render_sally_cast.h` (actores).
// sin `is_multiple_of`: el core evita exigir un Rust muy nuevo (igual que con los let-chains)
#![allow(clippy::manual_is_multiple_of)]
use super::common::*;
use super::hitbox::Part;
use crate::types::*;

mod acts;
mod angel;
mod anim;
#[rustfmt::skip]
mod clips;
mod diva;
mod hits;
mod house;
mod props;
mod shots;
mod stage;
#[cfg(test)]
mod tests;
mod view;
pub use hits::{apply_damage, circle_hits, hits_player, try_parry, vulnerable};
use props::{PROPS, Props};
pub use stage::platforms_before_player;
// abajo + salto sobre un querubin (lo llama `player/update.rs`)
pub use stage::{can_drop_through, drop_through};
#[allow(unused_imports)]
pub use view::{PieceKind, SallyPiece, SallyView};

/// `Level.Current.Ground`.
pub const FLOOR: f32 = -247.0;
/// Extremos de x del jugador en las trazas (`Level.Current.Left/Right` = ±680).
pub const X_BOUNDS: (f32, f32) = (-655.0, 655.0);
const PLAYER_START: (f32, f32) = (-410.0, FLOOR);

/// Fase de `LevelProperties` (`SallyState::stage`).
const MAIN: u8 = 0;
const HOUSE: u8 = 1;
const ANGEL: u8 = 2;

/// A quien toco la ultima bala.
#[repr(C)]
#[derive(Clone, Copy, PartialEq)]
enum Target {
    Sally,
    Angel,
    Husband,
    Window(u8),
    Meteor(u8),
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct SallyState {
    life: BossLife,
    difficulty: u8,
    stage: u8,
    /// Tiro el candelabro (`HUSBAND_GONE`).
    secret: bool,
    target: Target,
    rider: Rider,
    /// Vida del jugador en el cuadro anterior (para que el novio celebre).
    last_hp: i32,
    /// Segundos desde que empezo la pelea.
    t: f32,
    /// Segundos desde que empezo la fase (telones y fondos en PC).
    stage_t: f32,
    sally: diva::Sally,
    church: stage::Church,
    house: house::House,
    angel: angel::Angel,
    shots: Pool<Proj, { shots::N_SHOTS }>,
}

const _: () = assert!(core::mem::size_of::<SallyState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<SallyState>() <= 8);

fn game(state: &mut GameState) -> &mut SallyState {
    debug_assert_eq!(state.level_id, LEVEL_SALLY);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<SallyState>() }
}

fn game_ref(state: &GameState) -> &SallyState {
    debug_assert_eq!(state.level_id, LEVEL_SALLY);
    unsafe { &*state.level_data.as_ptr().cast::<SallyState>() }
}

/// Vida con la que entra el jugador: con menos de 3 (boss rush, 1 HP) el novio celebraria un golpe que no hubo.
pub fn set_start_health(state: &mut GameState, hp: i32) {
    game(state).last_hp = hp;
}

impl SallyState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let props = &PROPS[difficulty as usize];
        SallyState {
            life: BossLife::with_thresholds(props.hp, props.thresholds),
            difficulty,
            stage: MAIN,
            secret: false,
            target: Target::Sally,
            rider: Rider::NONE,
            last_hp: 3,
            t: 0.0,
            stage_t: 0.0,
            sally: diva::Sally::new(props, rng),
            church: stage::Church::new(),
            house: house::House::default(),
            angel: angel::Angel::new(props, rng),
            shots: Pool::default(),
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    /// Entra en las fases que la vida ya cruzo (un golpe puede saltarse mas de una).
    fn advance_stage(&mut self) {
        while self.stage < self.life.phase && !self.life.dead {
            self.stage += 1;
            self.stage_t = 0.0;
            match self.stage {
                HOUSE => {
                    self.sally.leave_church();
                    self.church.roll_up();
                }
                ANGEL => {
                    self.church.roll_up();
                    self.house.close();
                    let house = |o: &&mut Proj| matches!(o.tag, shots::BOTTLE | shots::RULER);
                    self.shots.active_mut().iter_mut().filter(house).for_each(|o| o.kind = 0);
                    self.sally.die();
                }
                _ => {
                    self.start_finale();
                    // `MeteorChangePhase`: suben los meteoros y las estrellas que queden
                    let sky = |o: &&mut Proj| matches!(o.tag, shots::METEOR | shots::STAR);
                    self.shots.active_mut().iter_mut().filter(sky).for_each(shots::meteor_leave);
                }
            }
        }
    }

    fn step(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        self.t += dt;
        self.stage_t += dt;
        self.step_church(state, dt);
        self.step_sally(state, player, dt);
        self.step_house(state, player, dt);
        self.step_angel(state, player, dt);
        self.step_shots(player, dt);
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let body = self.boss_boxes().into_iter().flatten().next();
        let (x, y, hw, hh) = body.map_or((self.sally.x, self.sally.y, 0.0, 0.0), |p| {
            let (hw, hh) = p.extents();
            (p.x, p.y, hw, hh)
        });
        self.life.sync_enemy(state, x, y, hw, hh);
    }
}

pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_SALLY;
    (state.x, state.y) = PLAYER_START;
    state.ground_y = FLOOR;
    state.cam_x = -40.0;
    let g = SallyState::new(state.difficulty, &mut state.rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<SallyState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    g.sync_enemy(state);
}

pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

pub fn update_intro(_state: &mut GameState, _dt: f32) {}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    g.after_player(state);
    if g.life.dead {
        let (x, y) = (state.enemy.x, state.enemy.y);
        g.life.tick(state, dt, x, y);
        g.stage_t += dt;
    } else {
        state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
        g.advance_stage();
        let player = (state.x, state.y);
        g.step(state, player, dt);
    }
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// La camara sigue al jugador dentro de ±40 (filas `K` de las trazas).
pub fn camera_target(state: &GameState) -> f32 {
    state.x.clamp(-40.0, 40.0)
}
