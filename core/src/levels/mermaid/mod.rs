//! Cala Maria (`scene_level_flying_mermaid`, Isla 3, nivel de avion) sobre `crate::plane::fight`.
//!
//! Que hace cada archivo:
//! - `props.rs`: los valores de `LevelProperties.FlyingMermaid` por dificultad;
//! - `queen.rs`: la sirena (entrada, grito, invocaciones, transformacion), `fish.rs` (sus peces) y `anim.rs` (su
//!   collider animado);
//! - `critters.rs`: caballito, tortuga y peces globo; `merdusa.rs`: la Medusacabeza, su rayo y las anguilas;
//!   `head.rs`: la cabeza en la cueva;
//! - `shots.rs`: proyectiles enemigos; `hits.rs`: blancos, daño y contacto; `plane.rs`: avion, piedra y chorro;
//! - `view.rs`: lo que hace falta para dibujar un cuadro; `util.rs`: tiempos y cadenas.
//!
//! Fuentes: `FlyingMermaidLevel*.cs`, `LevelProperties.FlyingMermaid`, prefabs, escena y `.anim`; cajas, tiempos y
//! trayectorias contra las trazas de Steam `trace_flyingmermaid_20261221_*` (Regular).
//!
//! Distinto de Unity o aproximado:
//! - en Simple no hay fase de la cabeza: muere como Medusacabeza (`DieEasyMode`);
//! - no hay ataque de fantasmas piratas ni de olas: las salpicaduras son solo dibujo;
//! - Simple y Expert no tienen traza: usan los mismos clips y sus valores del C#;
//! - los segmentos de anguila, brazos y burbujitas son solo dibujo y no se simulan.
use super::boss::flash_again;
use super::common::*;
use super::minion::Minion;
use super::pool::Pool;
use super::proj::{Proj, rotate, unit_to};
use super::rand::{rand_int, rand_range};
use crate::plane::fight::{PlaneRig, Probe};
use crate::types::*;

mod anim;
mod coral;
mod critters;
mod fish;
mod head;
mod hits;
mod merdusa;
mod plane;
mod props;
mod queen;
mod shots;
#[cfg(test)]
mod tests;
mod util;
mod view;
#[allow(unused_imports)]
pub use plane::{
    begin_frame, combat, end_frame, step_plane, step_super_paused, super_paused, sync_shrink_prev, update_bullets,
};
use props::{Atk, PROPS, Props};
pub use shots::Kind;
use util::expired;
pub use view::MermaidView;

/// Donde esta el avion en el cuadro 0 de las cuatro trazas. `spawns.playerOneSingle` de la escena dice (-520, 0) y no se
/// usa, igual que en Dr. Kahl.
pub const PLANE_START: (f32, f32) = (-550.0, 74.3);
/// El avion se limita solo con sus `PlaneBounds`; esto es para la tabla de enganches.
pub const X_BOUNDS: (f32, f32) = (-570.0, 610.0);
const N_SHOTS: usize = 48;
const N_PUFFS: usize = 14;

/// `mermaidPattern_cr`: pide el siguiente patron cuando quien lo ejecuta vuelve a reposo.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Sequencer {
    pub i: u8,
    pub running: bool,
    pub wait: f32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MermaidState {
    life: BossLife,
    difficulty: u8,
    /// Indice en `Props::stages`.
    stage: u8,
    transforming: bool,
    seq: Sequencer,
    queen: queen::Queen,
    sea: critters::Seahorse,
    turtle: critters::Turtle,
    school: critters::School,
    puffs: Pool<Minion, N_PUFFS>,
    med: merdusa::Merdusa,
    eels: [merdusa::Eel; 8],
    head: head::Head,
    shots: Pool<Proj, N_SHOTS>,
    stone: plane::Stone,
    /// Altura de la camara, que sigue al avion (`plane::step_camera`).
    cam_y: f32,
    pub(crate) rig: PlaneRig,
}

const _: () = assert!(core::mem::size_of::<MermaidState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<MermaidState>() <= 8);

fn game(state: &mut GameState) -> &mut MermaidState {
    debug_assert_eq!(state.level_id, LEVEL_MERMAID);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<MermaidState>() }
}

fn game_ref(state: &GameState) -> &MermaidState {
    debug_assert_eq!(state.level_id, LEVEL_MERMAID);
    unsafe { &*state.level_data.as_ptr().cast::<MermaidState>() }
}

impl MermaidState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let mut g = MermaidState {
            life: BossLife::with_thresholds(PROPS[difficulty as usize].hp, &[]),
            difficulty,
            stage: 0,
            transforming: false,
            seq: Sequencer::default(),
            queen: queen::Queen::default(),
            sea: critters::Seahorse::default(),
            turtle: critters::Turtle::default(),
            school: critters::School::default(),
            puffs: Pool::default(),
            med: merdusa::Merdusa::default(),
            eels: [merdusa::Eel::default(); 8],
            head: head::Head::default(),
            shots: Pool::default(),
            stone: plane::Stone::NONE,
            cam_y: 0.0,
            rig: PlaneRig::new(PLANE_START.0, PLANE_START.1),
        };
        g.init_queen(rng);
        g.seq.i = rand_int(rng, 0, g.pattern().len() as i32) as u8;
        g
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    /// `props::MAIN`..`HEAD`.
    fn stage_id(&self) -> u8 {
        self.props().stages[self.stage as usize].1
    }

    fn pattern(&self) -> &'static [Atk] {
        self.props().stages[self.stage as usize].2
    }

    /// `OnStateChanged`: al cruzar el umbral de vida.
    fn step_stages(&mut self, state: &mut GameState) {
        let stages = self.props().stages;
        let Some(&(at, id, list)) = stages.get(self.stage as usize + 1) else { return };
        // la cueva necesita que la Medusacabeza ya exista
        if self.life.fraction() > at || (id == props::HEAD && self.med.act == merdusa::OFF) {
            return;
        }
        self.stage += 1;
        self.seq = Sequencer { i: rand_int(&mut state.rng, 0, list.len() as i32) as u8, ..Sequencer::default() };
        match id {
            props::MERDUSA => self.start_transform(),
            props::HEAD => self.start_head(state),
            _ => {}
        }
    }

    /// Centro de `LevelBossDeathExploder`: el de la Medusacabeza (Simple; radio 250) o el de la cabeza suelta (radio 200).
    /// `Random.Range(-1, 1)` solo da -1 o 0: caen hacia abajo y a la izquierda (trazas `223940` y `224505`).
    fn blast_center(&self) -> (f32, f32) {
        if self.head.act == head::OFF {
            (self.med.x - 125.0, self.med.y - 125.0)
        } else {
            (self.head.x - 30.0 - 100.0, self.head.y - 80.0 - 100.0)
        }
    }

    fn step_sequencer(&mut self, dt: f32) {
        let idle = match self.stage_id() {
            // `FlyingMermaidLevelMerdusa.intro_cr`: el clip dura 0.75 s, pero `state = Idle` entra a 1 s.
            props::MERDUSA => self.med.act == merdusa::IDLE && self.med.moved >= 1.0 && !self.med.want,
            props::HEAD => self.head.act == head::IDLE && self.head.want == 0,
            _ => self.queen.act == queen::IDLE && self.queen.want == 0,
        };
        let s = &mut self.seq;
        if !idle {
            return;
        }
        if s.running {
            (s.running, s.wait) = (false, s.wait.max(dt));
            return;
        }
        if s.wait > 0.0 {
            s.wait -= dt;
            return;
        }
        let list = self.pattern();
        self.seq.i = ((self.seq.i as usize + 1) % list.len()) as u8;
        self.seq.running = true;
        match list[self.seq.i as usize] {
            Atk::Yell => self.queen.want = queen::YELL,
            Atk::Summon => self.queen.want = queen::SUMMON,
            Atk::Fish => self.queen.want = queen::FISH,
            Atk::Eel => (self.seq.running, self.seq.wait) = (false, 1.0),
            Atk::Zap => self.med.want = true,
            Atk::Bubble => self.head.want = 1,
            Atk::Blast => self.head.want = 2,
            Atk::Both => self.head.want = 3,
        }
    }

    /// Un cuadro de la pelea. `center` es el centro de la caja del avion.
    fn step(&mut self, state: &mut GameState, center: (f32, f32), dt: f32) {
        self.step_stages(state);
        self.step_sequencer(dt);
        self.step_queen(state, center, dt);
        self.step_merdusa(state, dt);
        self.step_head(state, dt);
        self.step_critters(state, dt);
        self.step_shots(center, dt);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_MERMAID;
    state.ground_y = -250.0;
    (state.x, state.y) = PLANE_START;
    state.hp = 3;
    state.grounded = false;
    state.cam_x = 0.0;
    let mut g = MermaidState::new(state.difficulty, &mut state.rng);
    g.rig.plane.bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<MermaidState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    sync_enemy(state, &g);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

fn sync_enemy(state: &mut GameState, g: &MermaidState) {
    let (x, y, r) = g.boss_ball().unwrap_or((state.enemy.x, state.enemy.y, 0.0));
    g.life.sync_enemy(state, x, y, r, r);
    state.enemy.phase = g.stage;
}

/// En `READY?` solo entra el avion. Con `WALLOP!` (`INTRO_STATE_SPAWN`) la pelea ya corre y la sirena sale del agua: es
/// `Level.Started`, el cuadro 0 de las trazas.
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
        let (cx, cy, ..) = g.rig.plane.hurtbox();
        g.linger((cx, cy), dt);
        let (x, y) = g.blast_center();
        g.life.tick(state, dt, x, y);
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

// Enganches de la tabla `LevelHooks` (el daño del avion entra por `plane::fight`, no por aqui).
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    game_ref(state).first_hit(Probe::Circle(x, y, r)).is_some()
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && game_ref(state).boss_ball().is_some()
}

pub fn target_damageable(state: &GameState) -> bool {
    vulnerable(state)
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    g.damage_target(state, 0, dmg);
    *game(state) = g;
}

pub fn try_parry(state: &mut GameState, _: f32) -> bool {
    game(state).take_parry().is_some()
}

pub fn hits_player(state: &mut GameState, _: f32, _: f32, _: f32, _: f32) -> bool {
    game(state).touch_player()
}
