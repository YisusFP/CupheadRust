//! Wally Warbles (`scene_level_flying_bird`, Isla 2, nivel de avion), armado con las piezas de LevelKit sobre
//! `crate::plane`.
//!
//! Que hace cada archivo:
//! - `props.rs`: los valores de Unity por dificultad; `flow.rs`: el estado segun la vida y la lista de patrones;
//! - `anim.rs`: los `Animator` del cuco y sus enfermeras, que marcan los tiempos; `fx.rs`: efectos y explosiones;
//! - `house.rs`: el cuco en su casa (huevos, laseres, silbato y plumas); `flock.rs`: los pajaritos;
//! - `son.rs`: el hijo y su orbita de huevos; `stretcher.rs`: camilla, enfermeras y basura; `heart.rs`: el corazon;
//! - `shots.rs`: todos los proyectiles enemigos; `boxes.rs`: cajas de golpe; `poses.rs`: colliders por clip;
//! - `hits.rs`: dano, parry y contacto; `pweapons.rs`: armas del avion; `plane.rs`: el enganche del avion;
//! - `view.rs`: lo que hace falta para dibujar un cuadro.
//!
//! Fuentes: `FlyingBirdLevel*.cs`, `LevelProperties.FlyingBird`, prefabs, escena y eventos de los `.anim`; cajas,
//! trayectorias y tiempos calibrados contra las trazas de Steam `trace_flyingbird_20261221_*` (Regular).
//!
//! Aproximado o distinto de Unity:
//! - las plumas no salen en ninguna lista de patrones del C#; aqui son el ataque de la casilla `Default` (silbato);
//! - los pajaritos no disparan (`Shoot()` esta vacio en el C#); el ultimo de cada tanda es rosa;
//! - Simple y Expert no tienen traza: usan los mismos clips y sus valores del C#;
//! - las torretas (`active = false` siempre) no se portan.
use super::common::*;
use super::platform::Ease;
use super::seq::uwait;
use crate::plane::fight::{PlaneRig, Probe};
use crate::types::*;

mod anim;
mod boxes;
mod flock;
mod flow;
mod fx;
mod heart;
mod hits;
mod house;
mod plane;
mod poses;
mod props;
mod pweapons;
mod shots;
mod son;
mod stretcher;
#[cfg(test)]
mod tests;
mod view;
use anim::BirdAnim;
use fx::{Bursts, FxRing};
use heart::HeartPart;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
use house::House;
pub use plane::{begin_frame, combat, end_frame, step_plane, step_super_paused, super_paused, sync_shrink_prev};
use props::{PROPS, Props};
pub use pweapons::update as update_bullets;
use son::SonBird;
use stretcher::Stretcher;
#[allow(unused_imports)]
pub use view::WallyPiece;
pub use view::WallyView;

/// `spawns.playerOne` de la escena.
pub const PLANE_START: (f32, f32) = (-300.0, 0.0);
/// El avion se limita solo con sus `PlaneBounds` (la pantalla); esto es para la tabla de enganches.
pub const X_BOUNDS: (f32, f32) = (-570.0, 610.0);
/// `Bird` en la escena.
const BIRD_START: (f32, f32) = (380.0, 71.0);

const N_SHOTS: usize = 56;
const N_FLOCK: usize = 10;

/// Donde esta el jefe grande (`WallyState::form`).
const HOUSE: u8 = 0;
/// La casa muere donde esta (`BirdFall`: en Steam no llega a caer).
const FALLING: u8 = 1;
/// Fuera de escena: pelea el hijo.
const GONE: u8 = 2;
/// Vuelve en camilla.
const REVIVING: u8 = 3;
const STRETCHER: u8 = 4;
/// `LevelBossDeathExploder` de `Bird` (corrimiento en y, radio) y de `SmallBird/Sprite`.
const BIRD_BURST: (f32, f32) = (-66.76, 177.12);
const SON_BURST: (f32, f32) = (-16.21, 100.0);

#[repr(C)]
#[derive(Clone, Copy)]
pub struct WallyState {
    life: BossLife,
    difficulty: u8,
    /// Indice en `Props::states`.
    stage: u8,
    form: u8,
    /// A quien toco la ultima bala: 0 el jefe, 1 + i un pajarito.
    target: u8,
    /// `patternIndex` del estado actual.
    pattern: u8,
    /// Segundos antes de pedir el siguiente patron.
    idle: f32,
    x: f32,
    y: f32,
    anim: BirdAnim,
    house: House,
    flock: flock::FlockCtl,
    son: SonBird,
    bed: Stretcher,
    heart: HeartPart,
    birds: Pool<Minion, N_FLOCK>,
    shots: Pool<Proj, N_SHOTS>,
    /// Estado de `next_look`.
    look: u8,
    fx: FxRing,
    bursts: Bursts,
    pub(crate) rig: PlaneRig,
}

const _: () = assert!(core::mem::size_of::<WallyState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<WallyState>() <= 8);

fn game(state: &mut GameState) -> &mut WallyState {
    debug_assert_eq!(state.level_id, LEVEL_WALLY);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<WallyState>() }
}

fn game_ref(state: &GameState) -> &WallyState {
    debug_assert_eq!(state.level_id, LEVEL_WALLY);
    unsafe { &*state.level_data.as_ptr().cast::<WallyState>() }
}

fn boom(state: &mut GameState, x: f32, y: f32) {
    crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
}

/// Cuenta atras de una espera; true en el cuadro en que vence (o si ya vencio).
fn expired(timer: &mut f32, dt: f32) -> bool {
    *timer -= dt;
    *timer <= 1e-4
}

impl WallyState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let props = &PROPS[difficulty as usize];
        let rig = PlaneRig::new(PLANE_START.0, PLANE_START.1);
        let mut g = WallyState {
            life: BossLife::with_thresholds(props.hp, &[]),
            difficulty,
            stage: 0,
            form: HOUSE,
            target: 0,
            pattern: 0,
            idle: 1.0,
            x: BIRD_START.0,
            y: BIRD_START.1,
            anim: BirdAnim::default(),
            house: House::default(),
            flock: flock::FlockCtl::default(),
            son: SonBird::default(),
            bed: Stretcher::default(),
            heart: HeartPart::default(),
            birds: Pool::default(),
            shots: Pool::default(),
            look: 0,
            fx: FxRing::default(),
            bursts: Bursts::default(),
            rig,
        };
        g.enter_stage(rng);
        g.start_house(rng);
        g
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    /// Estado de `LevelProperties` en curso (`props::MAIN`..`REVIVAL`).
    fn state_id(&self) -> usize {
        self.props().states[self.stage as usize].1
    }

    /// Un cuadro de la pelea. `pos` es el `transform` del avion y `center` el centro de su caja.
    fn step(&mut self, state: &mut GameState, pos: (f32, f32), center: (f32, f32), dt: f32) {
        self.step_flow(state);
        match self.form {
            HOUSE => self.step_house(state, dt),
            FALLING => self.step_fall(state, dt),
            GONE => {}
            _ => self.step_stretcher(state, center, dt),
        }
        self.step_son(state, center, dt);
        self.step_heart(pos, dt);
        self.step_flock(pos, dt);
        self.step_shots(center, dt);
        self.fx.step(dt);
    }

    /// Tras el K.O.: el jefe termina de caer y lo que iba volando sigue su camino, pero ya nada lastima.
    fn step_aftermath(&mut self, state: &mut GameState, center: (f32, f32), dt: f32) {
        self.heart.on = false;
        self.step_defeated(state, dt);
        self.son.t += dt;
        self.son.step_clip(dt);
        self.step_shots(center, dt);
        self.fx.step(dt);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_WALLY;
    state.ground_y = crate::plane::SCREEN_BOUNDS.ground;
    (state.x, state.y) = PLANE_START;
    state.hp = 3;
    state.grounded = false;
    state.cam_x = 0.0;
    let mut g = WallyState::new(state.difficulty, &mut state.rng);
    g.rig.plane.bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<WallyState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    sync_enemy(state, &g);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

fn sync_enemy(state: &mut GameState, g: &WallyState) {
    let (x, y, hw, hh) = g.target_box();
    g.life.sync_enemy(state, x, y, hw, hh);
    state.enemy.phase = g.stage;
}

/// Tarjetas READY?/WALLOP!: entra el avion y el cuco se asoma por la puerta (`Intro_Loop`).
pub fn update_intro(state: &mut GameState, dt: f32) {
    plane::step_intro(state, dt);
    game(state).anim.idle_in_place(dt);
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    if g.life.dead {
        let (cx, cy, ..) = g.rig.plane.hurtbox();
        g.step_aftermath(state, (cx, cy), dt);
        let (x, y) = g.wreck_center();
        g.life.tick(state, dt, x, y);
    } else {
        state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
        let pos = (g.rig.plane.motor.x, g.rig.plane.motor.y);
        let (cx, cy, ..) = g.rig.plane.hurtbox();
        g.step(state, pos, (cx, cy), dt);
    }
    state.hp = g.rig.plane.status.health;
    if g.rig.plane.dead() {
        state.hp = 0;
        state.death_progress = g.life.death_progress();
    }
    sync_enemy(state, &g);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

pub fn camera_target(_: &GameState) -> f32 {
    0.0
}

pub fn platforms_before_player(_: &mut GameState) {}

pub fn set_plane_health(state: &mut GameState, hp: i32) {
    game(state).rig.set_health(hp);
}
