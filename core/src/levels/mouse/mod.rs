//! Werner Werman (Isla 3), `MouseLevel`: lata con ruedas, lata rota sobre tijera y gato mecanico.
//!
//! - `props.rs`: valores de Unity por dificultad; `boxes.rs`: medidas y curvas sacadas de Steam;
//! - `can.rs` (fase 1) con `attacks.rs` (catapulta, cherry, dash); `shots.rs`: proyectiles y resortes;
//! - `broken.rs` (lata rota y llamas), `saws.rs` (sierras); `cat.rs`, `claw.rs`, `ghosts.rs` (fase 3);
//! - `pieces.rs`: la lista unica de colliders; `hits.rs`: balas, dano, parry y contacto;
//! - `platforms.rs`: carrito y repisa; `scenery.rs` y `fx.rs`: lo que solo se ve;
//! - `view.rs`: que clip corre cada Animator, para dibujar un cuadro.
//!
//! Fuentes: `MouseLevel*.cs`, `LevelProperties.Mouse`, prefabs, clips y `scene_level_mouse.unity`. Tiempos y cajas
//! calibrados con las trazas de Steam en Regular `trace_mouse_20261221_222756` y `_222917`. Simple y Expert usan las
//! mismas formulas con sus valores, sin traza propia.
//!
//! Orden de un cuadro: proyectiles ya vivos, despues el jefe (que puede soltar otros nuevos): un proyectil no se
//! mueve el cuadro en que nace.
use super::boss::{BossLife, DamageOutcome};
use super::common::*;
use super::hitbox::{HitRole, PlacedBox, Shape};
use super::platform::{Ease, MovingPlatform};
use super::pool::{Pool, Slot};
use super::proj::Proj;
use super::rand::{rand_int, rand_range};
use super::rider::Rider;
use crate::math::{cosf, floorf, sinf, sqrtf};
use crate::types::*;

mod attacks;
mod boxes;
mod broken;
mod can;
mod cat;
mod claw;
mod clips;
mod fx;
mod ghosts;
mod hits;
mod pieces;
mod platforms;
mod props;
mod saws;
mod scenery;
mod sheet;
mod shots;
#[cfg(test)]
mod tests;
mod view;

use broken::Broken;
use can::Can;
use cat::Cat;
use fx::{Effects, FxKind};
use ghosts::Ghosts;
pub use hits::{apply_damage, circle_hits, hits_player, try_parry, vulnerable};
pub use platforms::{can_drop_through, drop_through, platforms_before_player};
use props::{CatPattern, PROPS, Pattern, Props};
use saws::Saws;
use scenery::Scenery;
use shots::{Cherry, Spring};
pub use view::MouseView;

/// Suelo y bordes de `scene_level_mouse.unity` (`Level.Ground` = -265, paredes +-650).
pub const FLOOR: f32 = -265.0;
/// Paredes menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-625.0, 625.0);
const PLAYER_START_X: f32 = -410.0;
/// Modo `Relative` de la camara: con el jugador en la pared (650) llega a su tope (670 - 640).
const CAMERA_FOLLOW: f32 = 30.0 / 650.0;
const DT: f32 = 1.0 / 60.0;
/// `MouseLevel.mousePattern_cr`: `initialHesitate` 1 s mas un cuadro (catapulta en el cuadro 61 de 222917).
const FIRST_PATTERN: u16 = 61;

const N_SHOTS: usize = 24;
const N_CHERRIES: usize = 20;
const N_DEBRIS: usize = 12;

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Stage {
    /// Fase 1: la lata con ruedas.
    Can,
    /// La lata va al centro y revienta.
    Explode,
    /// Fase 2: lata rota sobre la tijera, sierras y llamas.
    Broken,
    /// La lata rota termina su ciclo antes de que la coman.
    Transform,
    /// Fase 3: el gato.
    Cat,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MouseState {
    life: BossLife,
    difficulty: u8,
    stage: Stage,
    /// Cuadros que faltan para el siguiente patron y su indice en la lista de la fase.
    wait: u16,
    index: u8,
    /// A quien toco la ultima bala (0 = el jefe; 1 + i = el fantasma i).
    target: u8,
    /// Cuadros desde `WALLOP!` y desde el K.O.
    clock: u16,
    ko_t: u16,
    can: Can,
    broken: Broken,
    saws: Saws,
    cat: Cat,
    ghosts: Ghosts,
    rider: Rider,
    springs: [Spring; 2],
    cherries: Pool<Cherry, N_CHERRIES>,
    shots: Pool<Proj, N_SHOTS>,
    debris: Pool<claw::Debris, N_DEBRIS>,
    fx: Effects,
    blasts: fx::Blasts,
    scenery: Scenery,
}

const _: () = assert!(core::mem::size_of::<MouseState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<MouseState>() <= 8);

fn game(state: &mut GameState) -> &mut MouseState {
    debug_assert_eq!(state.level_id, LEVEL_MOUSE);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<MouseState>() }
}

fn game_ref(state: &GameState) -> &MouseState {
    debug_assert_eq!(state.level_id, LEVEL_MOUSE);
    unsafe { &*state.level_data.as_ptr().cast::<MouseState>() }
}

fn boom(state: &mut GameState, x: f32, y: f32) {
    crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
}

/// Cuantos cuadros dura `secs` (hacia arriba, como `WaitForSeconds`).
fn frames(secs: f32) -> u16 {
    let f = secs * 60.0;
    let whole = floorf(f);
    (if f - whole > 0.001 { whole + 1.0 } else { whole }) as u16
}

fn in_out_sine(from: f32, to: f32, k: f32) -> f32 {
    from + (to - from) * Ease::InOutSine.apply(k.clamp(0.0, 1.0))
}

impl MouseState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let p = &PROPS[difficulty as usize];
        MouseState {
            life: BossLife::with_thresholds(p.hp, p.thresholds),
            difficulty,
            stage: Stage::Can,
            wait: FIRST_PATTERN,
            index: rand_int(rng, 0, p.main.len() as i32) as u8,
            target: 0,
            clock: 0,
            ko_t: 0,
            can: Can::new(),
            broken: Broken::new(1.0),
            saws: Saws::new(p, rng),
            cat: Cat::new(p, rng),
            ghosts: Ghosts::new(),
            rider: Rider::NONE,
            springs: [Spring::default(); 2],
            cherries: Pool::default(),
            shots: Pool::default(),
            debris: Pool::default(),
            fx: Effects::default(),
            blasts: fx::Blasts::default(),
            scenery: Scenery::new(),
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    /// `px`: centro del jugador (`player.center`).
    fn step(&mut self, state: &mut GameState, px: f32) {
        let p = self.props();
        self.clock = self.clock.wrapping_add(1);
        shots::step(self, p);
        claw::step_debris(&mut self.debris, &mut self.fx, p.debris_gravity);
        self.fx.step();
        match self.stage {
            _ if self.life.dead => self.step_knocked_out(),
            Stage::Can => self.step_can_stage(state, p),
            Stage::Explode => self.step_explode(state, p),
            Stage::Broken => self.step_broken(state, p),
            Stage::Transform => self.step_transform(state, p),
            Stage::Cat => self.step_cat_stage(state, p, px),
        }
        self.saws.step(p, px, &mut state.rng);
    }

    /// El patron que sigue en la fase de la lata. El `Dash` se salta si la lata no se ha movido.
    fn next_main(&mut self, p: &'static Props) -> Option<Pattern> {
        let n = p.main.len();
        let pattern = p.main[self.index as usize % n];
        self.index = ((self.index as usize + 1) % n) as u8;
        (pattern != Pattern::Dash || self.can.has_moved).then_some(pattern)
    }

    fn step_can_stage(&mut self, state: &mut GameState, p: &'static Props) {
        self.can.step(p, &mut self.shots, &mut self.cherries, &mut self.springs, &mut self.fx, &mut state.rng);
        if !self.can.idle() {
            return;
        }
        if self.life.phase >= 1 {
            self.stage = Stage::Explode;
            self.saws.begin();
            self.can.leave();
        } else if self.wait > 0 {
            self.wait -= 1;
        } else if let Some(pattern) = self.next_main(p) {
            self.can.start(p, pattern, &mut self.springs, &mut state.rng);
        }
    }

    fn step_explode(&mut self, state: &mut GameState, p: &'static Props) {
        self.can.step(p, &mut self.shots, &mut self.cherries, &mut self.springs, &mut self.fx, &mut state.rng);
        if self.can.exploded() {
            self.stage = Stage::Broken;
            self.broken = Broken::new(self.can.scale);
        }
    }

    fn step_broken(&mut self, state: &mut GameState, p: &'static Props) {
        self.broken.step(p, &mut state.rng);
        if self.life.phase >= 2 {
            self.stage = Stage::Transform;
            self.broken.leave();
            self.saws.leave();
        }
    }

    fn step_transform(&mut self, state: &mut GameState, p: &'static Props) {
        self.broken.step_leave(p, &mut state.rng);
        if self.broken.ready_to_be_eaten() {
            self.stage = Stage::Cat;
            self.cat.start();
        }
    }

    fn step_cat_stage(&mut self, state: &mut GameState, p: &'static Props, px: f32) {
        if self.cat.step(p, &mut self.ghosts, &mut self.debris, &mut state.rng) {
            crate::vfx::trigger_shake(state, 15.0, 1.0);
        }
        self.ghosts.step(p, &mut self.shots, px, &mut state.rng);
    }

    /// Caida del jefe. Lo que ya estaba en el aire sigue su camino, pero `pieces::visit` deja de contarlo.
    fn knock_out(&mut self, rng: &mut u32) {
        self.ghosts.die(rng);
        self.saws.leave();
        self.broken.cut_flames();
        self.cat.stop();
    }

    fn step_knocked_out(&mut self) {
        self.ko_t = self.ko_t.saturating_add(1);
        self.cat.t = self.cat.t.saturating_add(1);
        self.ghosts.step_dying();
        if self.stage != Stage::Cat {
            self.broken.step_crazy();
        }
    }
}

/// Deja en `state.enemy` la caja principal del jefe de la fase (lo que miran super y vista).
fn sync_enemy(state: &mut GameState, g: &MouseState) {
    let (x, y, hw, hh) = pieces::main_body(g);
    g.life.sync_enemy(state, x, y, hw, hh);
}

pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_MOUSE;
    state.ground_y = FLOOR;
    state.x = PLAYER_START_X;
    state.y = FLOOR;
    state.cam_x = PLAYER_START_X * CAMERA_FOLLOW;
    let mut rng = state.rng;
    let g = MouseState::new(state.difficulty, &mut rng);
    state.rng = rng;
    unsafe {
        state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<MouseState>>().write(core::mem::MaybeUninit::new(g))
    };
    sync_enemy(state, &g);
}

pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// Durante las tarjetas la lata solo anima su entrada; `OnLevelStart` llega con `WALLOP!`.
pub fn update_intro(state: &mut GameState, dt: f32) {
    if state.intro_state == INTRO_STATE_SPAWN {
        update(state, dt);
    }
}

/// La simulacion va por cuadros de 60 Hz, como las corrutinas de Unity.
pub fn update(state: &mut GameState, dt: f32) {
    let px = state.x;
    let mut g = *game(state);
    platforms::after_player(&mut g, state);
    g.step(state, px);
    let cat = g.stage == Stage::Cat && !g.life.dead;
    let shelf = platforms::shelf(&g);
    g.scenery.step(state, &g.life, shelf, cat);
    if g.life.dead {
        state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
        g.blasts.step(state, &mut g.life, g.stage, &g.broken, dt);
    } else {
        g.life.tick(state, dt, 0.0, 0.0);
    }
    sync_enemy(state, &g);
    *game(state) = g;
}

/// La camara sigue un poco al jugador (-18.92 con el en -410, cuadro 0).
pub fn camera_target(state: &GameState) -> f32 {
    state.x * CAMERA_FOLLOW
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}
