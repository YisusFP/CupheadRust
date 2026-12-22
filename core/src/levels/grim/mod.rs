//! Grim Matchstick (Isla 2, `LEVEL_GRIM`), armado con las piezas de LevelKit.
//!
//! - `props.rs`: valores de `LevelProperties.Dragon` por dificultad;
//! - `clouds.rs`: nubes que pasan, subirse, bajarse y el foso;
//! - `dragon.rs` (fase 1), `marchers.rs` (2) y `heads.rs` (3): los ataques;
//! - `exit.rs`: cambios de fase; `hits.rs`: cajas, dano, parry y contacto; `anim.rs`: que clip corre en cada `Animator`;
//! - `view.rs`: `GrimView`, lo que hace falta para dibujar un cuadro.
//!
//! Fuentes: `DragonLevel*.cs`, `scene_level_dragon.unity`, prefabs y `.anim`. Calibrado contra
//! `trace_dragon_20261221_{215715,215844}` (Normal); `pose.rs` lleva los colliders que siguen a la animacion.
//!
//! Sin medir en Steam: Simple y Experto (salen del C#). Simple termina en la fase 2.
use super::common::*;
use super::platform::Ease;
use super::proj::{angle_of, rotate};
use super::script;
use super::seq::{Sched, uwait};
use crate::types::*;

mod anim;
mod boxes;
mod clouds;
mod dragon;
mod exit;
mod heads;
mod hits;
mod marchers;
mod pose;
mod props;
#[cfg(test)]
mod tests;
mod view;
pub use clouds::platforms_before_player;
pub use clouds::{can_drop_through, drop_through, floor_y};
pub use hits::{apply_damage, circle_hits, hits_player, try_parry, vulnerable};
use props::{PROPS, Props};
#[allow(unused_imports)]
pub use view::{GrimPiece, GrimView, PieceKind};

/// `Level.Current.Left/Right` (±640) menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-615.0, 615.0);
/// Sobre la primera nube (`playerOneSingle`).
const PLAYER_START: (f32, f32) = (-495.0, -151.0);
/// Cuadro en que empieza el primer ataque (215715 y 215844: f87).
const FIRST_ATTACK: f32 = 87.0 / 60.0;

/// Fase que se esta peleando (`GrimState::stage`).
const DRAGON_STAGE: u8 = 0;
const MARCH_STAGE: u8 = 1;
const HEADS_STAGE: u8 = 2;

/// A quien toco la ultima bala.
#[repr(C)]
#[derive(Clone, Copy, PartialEq)]
enum Target {
    Boss,
    Ball(u8),
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct GrimState {
    life: BossLife,
    difficulty: u8,
    stage: u8,
    /// Tramo de la fase 1 (`Props::sub`).
    sub: u8,
    order_at: u8,
    /// Cruzo un umbral y esta cambiando de fase.
    leaving: bool,
    /// Entrando por la izquierda.
    entering: bool,
    /// Falta revisar el foso en este cuadro.
    pit_check: bool,
    target: Target,
    rider: Rider,
    x: f32,
    y: f32,
    /// Reloj de la fase, de la salida y de cuanto lleva yendose.
    t: f32,
    exit_t: f32,
    away_t: f32,
    /// `anim::Clip` en curso y segundos dentro de el.
    clip: u8,
    clip_t: f32,
    /// Reloj de los rayos de los ojos (negativo = apagados).
    eyes_t: f32,
    /// Segundos para la proxima explosion del cambio de fase.
    burst: f32,
    /// Ataque en curso de la fase 1.
    script: Sched,
    idle: f32,
    aim: f32,
    clouds: clouds::Stream,
    tail: dragon::TailState,
    meteors: Pool<dragon::Meteor, { dragon::N_METEORS }>,
    rings: Pool<Proj, { dragon::N_RINGS }>,
    marchers: Pool<marchers::Marcher, { marchers::N_MARCHERS }>,
    spawn_in: f32,
    jump_in: f32,
    /// Segundos para que nazca el lider del desfile (0 = ya nacio).
    leader_in: f32,
    breath: marchers::Breath,
    heads: heads::HeadsState,
    balls: Pool<heads::Ball, { heads::N_BALLS }>,
    spits: Pool<Proj, { heads::N_SPITS }>,
}

const _: () = assert!(core::mem::size_of::<GrimState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<GrimState>() <= 8);

fn game(state: &mut GameState) -> &mut GrimState {
    debug_assert_eq!(state.level_id, LEVEL_GRIM);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<GrimState>() }
}

fn game_ref(state: &GameState) -> &GrimState {
    debug_assert_eq!(state.level_id, LEVEL_GRIM);
    unsafe { &*state.level_data.as_ptr().cast::<GrimState>() }
}

impl GrimState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let props = &PROPS[difficulty as usize];
        GrimState {
            life: BossLife::with_thresholds(props.hp, props.thresholds),
            difficulty,
            stage: DRAGON_STAGE,
            sub: 0,
            order_at: rand_int(rng, 0, props.sub[0].order.len() as i32) as u8,
            leaving: false,
            entering: false,
            pit_check: true,
            target: Target::Boss,
            rider: Rider::NONE,
            x: dragon::DRAGON.0,
            y: dragon::DRAGON.1,
            t: 0.0,
            exit_t: 0.0,
            away_t: 0.0,
            clip: anim::Clip::Intro as u8,
            clip_t: anim::INTRO_AT,
            eyes_t: -1.0,
            burst: 0.0,
            script: Sched::new(),
            idle: FIRST_ATTACK,
            aim: 180.0,
            clouds: clouds::Stream::new(&props.clouds, rng),
            tail: dragon::TailState::default(),
            meteors: Pool::default(),
            rings: Pool::default(),
            marchers: Pool::default(),
            spawn_in: 0.0,
            jump_in: 0.0,
            leader_in: 0.0,
            breath: marchers::Breath::default(),
            heads: heads::HeadsState::default(),
            balls: Pool::default(),
            spits: Pool::default(),
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn clouds_props(&self) -> &'static props::Clouds {
        if self.life.phase >= HEADS_STAGE { &self.props().clouds_heads } else { &self.props().clouds }
    }

    /// Cambio de tramo dentro de la fase 1.
    fn update_sub(&mut self) {
        let frac = self.life.fraction();
        let sub = self.props().subs.iter().filter(|&&t| frac <= t).count() as u8;
        if sub > self.sub && self.stage == DRAGON_STAGE {
            (self.sub, self.order_at) = (sub, 0);
        }
    }

    /// K.O.: nadie ataca mas; lo que ya volaba sigue, sin lastimar.
    fn stop_attacks(&mut self) {
        self.script.clear();
        self.tail.on = false;
        self.breath = marchers::Breath::default();
        self.heads = heads::HeadsState::default();
        self.eyes_t = -1.0;
    }

    /// Centro y semiejes del cuerpo para `state.enemy` (a donde van las armas que persiguen).
    fn sync_enemy(&self, state: &mut GameState) {
        let body = self.boss_parts().find(|b| b.role.is_hurt()).map(|b| (b.x, b.y, b.extents()));
        let (x, y, (hw, hh)) = body.unwrap_or((self.x, self.y, (0.0, 0.0)));
        self.life.sync_enemy(state, x, y, hw, hh);
    }

    fn step(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        self.t += dt;
        self.clip_t += dt;
        if self.stage == DRAGON_STAGE {
            self.step_dragon(state, player, dt);
        }
        if self.entering {
            self.step_entrance(state, dt);
        } else if self.leaving {
            self.step_exit(state, dt);
        } else if self.stage == MARCH_STAGE {
            self.drive_marchers(&mut state.rng, dt);
            self.step_breath(&mut state.rng, dt);
        } else if self.stage == HEADS_STAGE {
            self.step_heads(player, dt);
        }
        self.step_tail(state, dt);
        self.step_shots(player, dt);
    }

    fn step_shots(&mut self, player: (f32, f32), dt: f32) {
        self.step_dragon_shots(player, dt);
        self.step_marchers(player, dt);
        self.step_balls(player, dt);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_GRIM;
    (state.x, state.y) = PLAYER_START;
    state.ground_y = PLAYER_START.1;
    state.cam_x = 0.0;
    let g = GrimState::new(state.difficulty, &mut state.rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<GrimState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// Durante las tarjetas nada se mueve (el jugador ya esta sobre su nube); `OnLevelStart` llega con `WALLOP!`.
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
        g.t += dt;
        g.clip_t += dt;
        g.step_shots((state.x, state.y), dt);
        let (x, y) = exit::BURST_AT;
        g.life.tick(state, dt, x, y);
    } else {
        state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
        let player = (state.x, state.y);
        g.step(state, player, dt);
    }
    let c = g.clouds_props();
    let ride = if state.grounded { g.rider.ride } else { -1 };
    g.clouds.step(c, &mut state.rng, ride, dt);
    g.pit_check = true;
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// La camara de `scene_level_dragon` no se mueve.
pub fn camera_target(_: &GameState) -> f32 {
    0.0
}
