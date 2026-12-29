//! Mr. Chimes (`LEVEL_DICE_MEMORY`, `scene_level_dice_palace_flying_memory`), nivel de avion sobre
//! `crate::plane::fight`: un mono de juguete rebota cerrado por la pantalla y solo se abre cuando el jugador voltea
//! una pareja de cartas a parrys.
//!
//! - `props.rs`: `LevelProperties.DicePalaceFlyingMemory` por dificultad;
//! - `board.rs`: las cartas; `toy.rs`: como se mueve el mono; `volley.rs`: sus ataques; `anim.rs`: su Animator;
//! - `notes.rs`: las notas que dispara;
//! - `plane.rs`: avion, camara, dano, parry y contacto; `view.rs`: lo que hace falta para dibujar.
//!
//! Fuera a proposito: los bots y sus puntos de contacto (`botsOn` es falso en las tres dificultades) y los disparos
//! sencillo y en espiral (`shotType` siempre es 2).
use super::*;
use crate::plane::fight::PlaneRig;

mod anim;
mod board;
mod notes;
mod plane;
mod props;
#[cfg(test)]
mod tests;
mod toy;
mod view;
mod volley;
use board::{Board, Order};
use notes::{N_NOTES, Note};
pub(super) use plane::shapes;
pub use plane::{
    begin_frame, combat, end_frame, step_plane, step_super_paused, super_paused, sync_shrink_prev, update_bullets,
};
use props::{PROPS, Props};
use toy::Toy;
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use view::{MemoryCard, MemoryNote, MemoryView};

/// Donde deja al avion su entrada (las 36 trazas de avion empiezan ahi).
const PLANE_START: (f32, f32) = (-550.0, 74.3);
/// `bounds` 640 menos los margenes del avion; el avion se limita solo, esto es para la tabla de enganches.
pub const X_BOUNDS: (f32, f32) = (-570.0, 610.0);
pub const FLOOR: f32 = -360.0;
/// La camara empieza en 0 y ya lleva `MINI_LEAD` segundos acercandose a su tope.
const CAM_START: f32 = -26.7;

/// Avisos de sonido (contadores que solo suben).
#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Cue {
    /// `dice_palace_memory_monkey_intro`.
    Intro = 0,
    /// `..open_to_close`: solo suena mientras baja, una vez por vuelta del clip.
    Clatter = 1,
    /// `..open_attack` y `..attack_end`.
    Attack = 2,
    AttackEnd = 3,
    /// `vox_angry` (en la entrada suena 0,125 s despues) y `vox_anticipation`.
    Angry = 4,
    Anticipation = 5,
    Death = 6,
}

pub const N_CUES: usize = 7;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MemoryState {
    life: BossLife,
    toy: Toy,
    board: Board,
    notes: Pool<Note, N_NOTES>,
    /// `CupheadLevelCamera`, modo `Lerp`. Lleva las paredes en las que rebota el mono.
    cam_x: f32,
    cues: [u8; N_CUES],
    difficulty: u8,
    /// `SFXAnticipationActive`.
    hushed: bool,
    /// Suena la grua (`soundLooping`).
    crane: bool,
    pub(crate) rig: PlaneRig,
}

const _: () = assert!(core::mem::size_of::<MemoryState>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<MemoryState>() <= 8);

fn game(state: &mut GameState) -> &mut MemoryState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_MEMORY);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<MemoryState>() }
}

fn game_ref(state: &GameState) -> &MemoryState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_MEMORY);
    unsafe { &*state.level_data.as_ptr().cast::<MemoryState>() }
}

impl MemoryState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let p = &PROPS[difficulty as usize];
        MemoryState {
            life: BossLife::new(p.hp, 1),
            toy: Toy::new(p, rng),
            board: Board::new(p.decks[rand_int(rng, 0, p.decks.len() as i32) as usize]),
            notes: Pool::default(),
            cam_x: CAM_START,
            cues: [0; N_CUES],
            difficulty,
            hushed: false,
            crane: false,
            rig: PlaneRig::new(PLANE_START.0, PLANE_START.1),
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn cue(&mut self, cue: Cue) {
        self.cues[cue as usize] = self.cues[cue as usize].wrapping_add(1);
    }

    /// Un cuadro sin pausa.
    fn step(&mut self, rng: &mut u32, dt: f32) {
        let p = self.props();
        // FixedUpdate y fisica
        self.step_notes(dt);
        self.toy.collide(self.cam_x);
        if self.parry_lands() {
            // la fisica encuentra la carta y pausa el juego antes que las corrutinas: el mono ya no avanza en este
            // cuadro
            return self.step_fury(0.0);
        }
        // `move_cr`: al callarse la grua se rearma la voz
        self.hushed &= self.toy.moving || !self.crane;
        self.crane = self.toy.moving;
        self.toy.step_fixed(p, dt);
        // Update y corrutinas
        match self.board.update(&self.life, self.toy.touching) {
            Order::Open => self.toy.open_up(),
            Order::Close => self.toy.shut(),
            Order::Wrong => self.toy.wrong = true,
            Order::None => {}
        }
        self.board.step_slide(dt);
        if self.toy.step_entry(dt) {
            self.cue(Cue::Intro);
        }
        self.step_fury(dt);
        for i in 0..volley::N_VOLLEYS {
            if self.toy.step_volley(i, p, rng) {
                self.fire();
            }
        }
        self.toy.step_shut();
        self.animate(dt);
        self.toy.end_frame(p);
        self.step_camera(dt);
    }

    fn step_fury(&mut self, dt: f32) {
        let was = self.toy.fury;
        self.toy.step_fury(self.props(), dt);
        if was != self.toy.fury && self.toy.fury == toy::Fury::Calm {
            self.hushed = false;
        }
    }

    fn animate(&mut self, dt: f32) {
        let was = self.toy.clip;
        let started = self.toy.animate(dt);
        if !started {
            return;
        }
        match self.toy.clip {
            anim::INTRO_LOOP => self.cue(Cue::Clatter),
            anim::INTRO => self.cue(Cue::Angry),
            anim::ATTACK_A => {
                self.cue(Cue::Attack);
                self.cue(Cue::Angry);
            }
            anim::ATTACK_B => self.cue(Cue::Attack),
            anim::BRACE_B if was != anim::BRACE_B => self.cue(Cue::Angry),
            anim::RELEASE => self.cue(Cue::AttackEnd),
            anim::SHAKE if !self.hushed => {
                self.hushed = true;
                self.cue(Cue::Anticipation);
            }
            _ => {}
        }
    }

    fn sync_enemy(&self, state: &mut GameState) {
        self.life.sync_enemy(state, self.toy.x, self.toy.y, toy::RADIUS, toy::RADIUS);
    }

    /// `OnWinEvent` y `OnLevelEnd`.
    fn finish(&mut self) {
        self.toy.die();
        self.spend_notes();
        self.cue(Cue::Death);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_DICE_MEMORY;
    (state.x, state.y) = PLANE_START;
    state.ground_y = FLOOR;
    state.grounded = false;
    let mut g = MemoryState::new(state.difficulty, &mut state.rng);
    g.rig.plane.bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    g.rig.set_health(state.hp);
    state.cam_x = g.cam_x;
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<MemoryState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    state.enemy.phase = 0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// El mono y las cartas bajan desde que carga la escena, mientras entra el avion.
pub fn update_intro(state: &mut GameState, dt: f32) {
    plane::step_intro(state, dt);
    update(state, dt);
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    g.life.tick(state, dt, g.toy.x, g.toy.y);
    if g.life.dead {
        g.step_notes(dt);
        g.board.step_slide(dt);
        g.toy.animate(dt);
        g.step_camera(dt);
    } else {
        g.step(&mut state.rng, dt);
        if g.toy.lost() {
            let left = g.life.hp;
            g.hurt(state, left);
        }
    }
    state.hp = g.rig.plane.status.health.max(0);
    if g.rig.plane.dead() {
        state.death_progress = g.life.death_progress();
    }
    state.cam_x = g.cam_x;
    g.sync_enemy(state);
    *game(state) = g;
}

/// Un cuadro de la pausa de un parry, con `hitstop_timer` ya descontado. `CupheadTime.Delta` es 0, pero
/// `punishment_cr` cambia la velocidad en cada cuadro dibujado (B f3164 a f3177: de 630 a 565). En el ultimo la pausa
/// acaba antes de que corran el Animator y la camara.
pub fn paused(state: &mut GameState, dt: f32) {
    let last = state.hitstop_timer <= 0.0;
    let g = game(state);
    if g.life.dead {
        return;
    }
    g.step_fury(0.0);
    if last {
        g.animate(dt);
        g.step_camera(dt);
        state.cam_x = game_ref(state).cam_x;
    }
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// La camara la lleva el nivel (`plane.rs`), con su propia inercia.
pub fn camera_target(state: &GameState) -> f32 {
    game_ref(state).cam_x
}

pub fn set_plane_health(state: &mut GameState, hp: i32) {
    game(state).rig.set_health(hp);
}

// Enganches de la tabla `LevelHooks` (el dano entra por `plane::fight`, no por aqui).
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    game_ref(state).touches(crate::plane::fight::Probe::Circle(x, y, r))
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && !game_ref(state).life.dead
}

pub fn target_damageable(state: &GameState) -> bool {
    game_ref(state).toy.hurts
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    if g.toy.hurts {
        g.hurt(state, dmg);
    }
    *game(state) = g;
}

pub fn try_parry(state: &mut GameState, _: f32) -> bool {
    game(state).take_parry().is_some()
}

pub fn hits_player(state: &mut GameState, x: f32, cy: f32, hw: f32, hh: f32) -> bool {
    let g = game_ref(state);
    !g.life.dead && g.touches_player((x, cy, hw, hh))
}

/// Abre al mono sin jugar a las parejas (`dice_palace::run`).
#[cfg(test)]
pub(super) fn open_up(state: &mut GameState) {
    game(state).toy.hurts = true;
}
