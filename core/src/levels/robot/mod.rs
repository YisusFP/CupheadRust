//! Dr. Kahl's Robot (`scene_level_robot`, Isla 3, nivel de avion) sobre `crate::plane::fight`.
//!
//! - `props.rs`: valores de Unity por dificultad; `tables.rs`: trayectorias animadas medidas en Steam;
//! - `giant.rs`: fase 1 (escotilla del pecho, orbes, corazon y abdomen); `head.rs`: antena con laser, y canon;
//! - `arms.rs`: brazos retorcidos e iman; `foes.rs`: shotbots, bombas, orbes y balas;
//! - `heli.rs`: fase 2 (cabeza voladora); `inventor.rs`: fase 3 (Dr. Kahl, gemas y paredes electricas);
//! - `hits.rs`: blancos, dano, parry y contacto; `plane.rs`: enganche del avion; `view.rs`: dibujo.
//!
//! Fuentes: `RobotLevel*.cs`, `LevelProperties.Robot`, prefabs, escena y `.anim`; calibrado contra
//! `trace_robot_20261221_{232745,232817,233027}` (Regular). El reloj es en cuadros de 60 Hz.
//!
//! Aproximado o distinto de Unity:
//! - Simple y Expert no tienen traza;
//! - los shotbots no disparan: el C# define `fire_cr` pero nunca la arranca;
//! - la variacion de velocidad de cada gema (0.92..1.08) se guarda cuantizada a `i8` (error <= 0.0006);
//! - en Simple el corazon termina la pelea (no hay cabeza voladora).
use super::boss::{BossLife, Bursts};
use super::pool::Pool;
use super::proj::Proj;
use super::rand::{rand_int, rand_range};
use crate::plane::fight::{PlaneRig, Probe};
use crate::types::*;

mod arms;
mod foes;
mod giant;
mod head;
mod heli;
mod hits;
mod inventor;
mod plane;
mod props;
mod tables;
#[cfg(test)]
mod tests;
mod view;

use arms::Arms;
use foes::{Bomb, Orb, Shotbot};
use giant::Giant;
use heli::Heli;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
use inventor::Inventor;
pub use plane::update as update_bullets;
pub use plane::{begin_frame, combat, end_frame, step_plane, step_super_paused, super_paused, sync_shrink_prev};
use props::{PROPS, Props};
pub use view::RobotView;

/// `spawns.playerOne` medido en la traza.
pub const PLANE_START: (f32, f32) = (-550.0, 76.0);
/// El avion se limita con sus `PlaneBounds`; esto es para la tabla de enganches.
pub const X_BOUNDS: (f32, f32) = (-570.0, 610.0);
/// `Level.Ground` de la escena (medido: las alturas de brazos y cabeza cuelgan de aqui).
pub const LEVEL_GROUND: f32 = -321.0;
/// `GiantRobot` en la escena y el extremo hacia el que retrocede.
pub const ROOT_X: f32 = 265.0;
const ROOT_BACK_X: f32 = 526.0;
/// Cuadro en que `IntroEnded` activa cabeza, pecho y escotilla (traza: 44, 46 y 45).
pub const INTRO_FRAMES: u32 = 44;

/// `RobotState::stage`.
pub const GIANT: u8 = 0;
/// Muerto el corazon: la cabeza baila, cae y vuelve volando.
pub const FALLING: u8 = 1;
pub const HELI: u8 = 2;
pub const INVENTOR: u8 = 3;

const N_SHOTS: usize = 40;
const N_BOMBS: usize = 8;
const N_SHOTBOTS: usize = 8;
const N_ORBS: usize = 2;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct RobotState {
    pub(crate) life: BossLife,
    pub(crate) difficulty: u8,
    pub(crate) stage: u8,
    /// Ultimo blanco tocado por una bala.
    pub(crate) target: u8,
    /// Cuadros desde que empezo el combate, sin contar las pausas de `held`.
    pub(crate) frame: u32,
    /// Cuadros dentro de la etapa actual.
    pub(crate) t: u32,
    /// Cuadros desde que murio el jefe (0: vivo).
    pub(crate) dead_t: u32,
    pub(crate) giant: Giant,
    pub(crate) arms: Arms,
    pub(crate) heli: Heli,
    pub(crate) inv: Inventor,
    pub(crate) orbs: [Orb; N_ORBS],
    pub(crate) bombs: [Bomb; N_BOMBS],
    pub(crate) bots: [Shotbot; N_SHOTBOTS],
    pub(crate) shots: Pool<Proj, N_SHOTS>,
    /// Explosiones del robot en el K.O. (las de Kahl las pone `BossLife`).
    bursts: Bursts,
    /// Cuadros que le quedan apagados a los Animator del jefe tras un golpe del super.
    held: u8,
    /// Altura de la camara, que sigue al avion (`plane::step_camera`).
    pub(crate) cam_y: f32,
    pub(crate) rig: PlaneRig,
}

const _: () = assert!(core::mem::size_of::<RobotState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<RobotState>() <= 8);

pub(crate) fn game(state: &mut GameState) -> &mut RobotState {
    debug_assert_eq!(state.level_id, LEVEL_ROBOT);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<RobotState>() }
}

pub(crate) fn game_ref(state: &GameState) -> &RobotState {
    debug_assert_eq!(state.level_id, LEVEL_ROBOT);
    unsafe { &*state.level_data.as_ptr().cast::<RobotState>() }
}

/// Segundos a cuadros (`WaitForSeconds` redondea hacia arriba al cuadro).
pub(crate) fn frames(secs: f32) -> u32 {
    (secs * 60.0 - 0.01).max(0.0) as u32 + 1
}

fn frames_in(rng: &mut u32, range: (f32, f32)) -> u32 {
    frames(rand_range(rng, range.0, range.1))
}

impl RobotState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let p = &PROPS[difficulty as usize];
        let parts = p.hose.hp + p.chest_hp + p.hatch_hp + p.heart_hp;
        // `DealDamageToNextNamedState` al morir el corazon: quedan 0.9 * total para la cabeza.
        let rest = if difficulty == DIFF_EASY { 0.0 } else { 0.9 * p.total };
        let rig = PlaneRig::new(PLANE_START.0, PLANE_START.1);
        RobotState {
            life: BossLife::with_thresholds(parts + rest, &[]),
            difficulty,
            stage: GIANT,
            target: 0,
            frame: 0,
            t: 0,
            dead_t: 0,
            giant: Giant::new(p, rng),
            arms: Arms::default(),
            heli: Heli::default(),
            inv: Inventor::default(),
            orbs: [Orb::default(); N_ORBS],
            bombs: [Bomb::default(); N_BOMBS],
            bots: [Shotbot::default(); N_SHOTBOTS],
            shots: Pool::default(),
            bursts: Bursts::default(),
            held: 0,
            cam_y: plane::camera_goal(&rig),
            rig,
        }
    }

    pub(crate) fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn enter(&mut self, stage: u8) {
        self.stage = stage;
        self.t = 0;
    }

    /// Un cuadro de la pelea. `center` es el centro de la caja del avion.
    fn step(&mut self, state: &mut GameState, center: (f32, f32), dt: f32) {
        // `frame` es el reloj de los Animator: con el super se detiene, y con el todo lo que espera a una vuelta del paso
        let held = super::hit_pause::step(&mut self.held);
        self.frame += !held as u32;
        self.t += 1;
        match self.stage {
            GIANT => self.step_giant(state, held, center),
            FALLING => self.step_fall(state),
            HELI => self.step_heli(),
            _ => self.step_inventor(state, held, dt),
        }
        self.step_arms(state);
        self.step_foes(center, dt);
    }

    /// Murio el corazon: se apaga todo lo del robot gigante.
    pub(crate) fn fall(&mut self, rng: &mut u32) {
        self.enter(FALLING);
        self.giant.head.laser_off();
        self.arms.leave(false, rng);
        self.drop_head();
    }

    /// Un cuadro del K.O.: balas, gemas, bombas, orbes y paredes siguen su vuelo hasta el final (232817: K.O. en f5974 y la
    /// ultima gema en f6108; 233027: gemas a la vista 316 cuadros despues). Ya no lastiman (`touch_player`).
    fn linger(&mut self, state: &mut GameState, center: (f32, f32), dt: f32) {
        self.step_foes(center, dt);
        self.step_arms(state); // en Simple el corazon cae con los brazos fuera: se retiran durante el K.O.
        let p = self.props();
        self.inv.linger(p);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_ROBOT;
    state.ground_y = crate::plane::SCREEN_BOUNDS.ground;
    (state.x, state.y) = PLANE_START;
    state.hp = 3;
    state.grounded = false;
    state.cam_x = 0.0;
    let mut g = RobotState::new(state.difficulty, &mut state.rng);
    g.rig.plane.bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<RobotState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    sync_enemy(state, &g);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

fn sync_enemy(state: &mut GameState, g: &RobotState) {
    let (x, y, hw, hh) = g.main_box();
    g.life.sync_enemy(state, x, y, hw, hh);
    state.enemy.phase = g.stage;
}

/// En `READY?` solo entra el avion. Con `WALLOP!` (`INTRO_STATE_SPAWN`) la pelea ya corre: es `Level.Started`, el cuadro 0
/// de las trazas.
pub fn update_intro(state: &mut GameState, dt: f32) {
    if state.intro_state == INTRO_STATE_SPAWN {
        update(state, dt);
    } else {
        plane::step_intro(state, dt);
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    if g.life.dead {
        g.t += 1;
        g.dead_t += 1;
        let (cx, cy, ..) = g.rig.plane.hurtbox();
        g.linger(state, (cx, cy), dt);
        // `LevelBossDeathExploder` de la cabeza y del robot gigante, que sigue en la escena
        let giant = (ROOT_X + g.giant.dx + 30.3, -76.7);
        let (x, y) = if g.stage == INVENTOR { (g.inv.x + 148.7, g.inv.y - 109.9) } else { giant };
        g.life.tick(state, dt, x, y);
        if !g.life.ko_finished() {
            g.bursts.step(state, giant, 149.7, dt);
        }
    } else {
        state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
        let (cx, cy, ..) = g.rig.plane.hurtbox();
        g.step(state, (cx, cy), dt);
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

/// Vista para el dibujo (`robot_view`).
pub fn view(state: &GameState) -> RobotView {
    view::build(state)
}
