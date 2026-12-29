//! Mangosteen (`LEVEL_DICE_EIGHT_BALL`, `scene_level_dice_palace_eight_ball`): la bola 8 que flota, dispara y suelta bolas de
//! billar.
//!
//! - `props.rs`: `LevelProperties.DicePalaceEightBall` por dificultad;
//! - `mango.rs`: el jefe y su disparo; `balls.rs`: las bolas que cruzan a saltos;
//! - `hits.rs`: dano y contacto; `view.rs`: lo que hace falta para dibujar.
use super::*;

mod balls;
mod hits;
mod mango;
mod props;
#[cfg(test)]
mod tests;
mod view;
use balls::Ball;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
pub(super) use hits::shapes;
use mango::Mango;
use props::{PROPS, Props};
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use view::{EightBallPiece, EightBallView};

/// `Level.bounds` (670) menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-645.0, 645.0);
/// `Level_Ground`.
pub const FLOOR: f32 = -262.9969;
const PLAYER_X: f32 = -410.0;
/// `8Ball` y su hijo `Root`, de donde salen las balas.
const AT: (f32, f32) = (-13.0, 153.0);
const ROOT: (f32, f32) = (-13.0, 173.0);
/// `LevelBossDeathExploder`: `offset` desde el jefe.
const BLAST: (f32, f32) = (AT.0 - 4.38, AT.1 + 22.9);
/// `intro_cr`: segundos desde que carga la escena.
const INTRO_WAIT: f32 = 1.5;

const SHOT_R: f32 = 27.2;
const N_SHOTS: usize = 2;
/// En Experto llega a haber cuatro a la vez (tres en Simple y Normal).
const N_BALLS: usize = 6;

/// Avisos de sonido (contadores que solo suben).
#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Cue {
    /// `dice_palace_eight_ball_intro`.
    Awake = 0,
    AttackStart = 1,
    /// `dice_palace_eight_ball_eight_attack_fire`.
    Fire = 2,
    AttackEnd = 3,
    /// `dice_palace_eight_ball_attack_death_loop`: en bucle.
    Death = 4,
}

pub const N_CUES: usize = 5;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct EightBallState {
    life: BossLife,
    mango: Mango,
    balls: Pool<Ball, N_BALLS>,
    shots: Pool<Proj, N_SHOTS>,
    cues: [u8; N_CUES],
    difficulty: u8,
    /// `newList`: orden de los tipos, barajado una vez, y el que sigue.
    order: [u8; props::N_KINDS],
    turn: u8,
    /// `sideString` es `L,R`: la proxima entra por la izquierda.
    from_left: bool,
}

const _: () = assert!(core::mem::size_of::<EightBallState>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<EightBallState>() <= 8);

fn game(state: &mut GameState) -> &mut EightBallState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_EIGHT_BALL);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<EightBallState>() }
}

fn game_ref(state: &GameState) -> &EightBallState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_EIGHT_BALL);
    unsafe { &*state.level_data.as_ptr().cast::<EightBallState>() }
}

impl EightBallState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        // `Awake`: saca los tipos de una lista, uno por uno
        let mut order = [0, 1, 2];
        for i in 0..order.len() {
            let pick = rand_int(rng, i as i32, order.len() as i32) as usize;
            order[i..=pick].rotate_right(1);
        }
        EightBallState {
            life: BossLife::new(PROPS[difficulty as usize].hp, 1),
            mango: Mango::new(),
            balls: Pool::default(),
            shots: Pool::default(),
            cues: [0; N_CUES],
            difficulty,
            order,
            turn: 0,
            from_left: rand_int(rng, 0, 2) == 0,
        }
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn cue(&mut self, cue: Cue) {
        self.cues[cue as usize] = self.cues[cue as usize].wrapping_add(1);
    }

    fn step(&mut self, state: &mut GameState, dt: f32) {
        // FixedUpdate: balas (`DestroyedAfterLeavingScreen`: 150 px fuera de la pantalla)
        for p in self.shots.active_mut().iter_mut().filter(|p| p.kind != 0) {
            p.t += dt;
            p.x += p.vx * dt;
            p.y += p.vy * dt;
            if (p.x - state.cam_x).abs() > 790.0 || p.y.abs() > 510.0 {
                p.kind = 0;
            }
        }
        self.shots.trim();
        let p = self.props();
        // Update: corrutinas. Una bola recien creada empieza a caer en el cuadro siguiente
        for b in self.balls.active_mut().iter_mut().filter(|b| b.on) {
            b.think(&p.balls[b.kind as usize], dt);
        }
        if !self.life.dead {
            self.spawn();
            self.shoot(state);
        }
        self.mango.animate(dt);
        for b in self.balls.active_mut().iter_mut().filter(|b| b.on) {
            b.animate(dt);
            b.end_of_frame(&p.balls[b.kind as usize], dt);
        }
        self.balls.trim();
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let (x, y, r) = hits::BODY;
        self.life.sync_enemy(state, x, y, r, r);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_DICE_EIGHT_BALL;
    (state.x, state.y, state.ground_y) = (PLAYER_X, FLOOR, FLOOR);
    state.cam_x = camera_target(state);
    let g = EightBallState::new(state.difficulty, &mut state.rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<EightBallState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    state.enemy.phase = 0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// El jefe se mueve desde que carga la escena.
pub fn update_intro(state: &mut GameState, dt: f32) {
    update(state, dt);
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    g.life.tick(state, dt, BLAST.0, BLAST.1);
    g.step(state, dt);
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// Los limites de la camara son los de la arena (670): se corre hasta 30 px.
pub fn camera_target(state: &GameState) -> f32 {
    (state.x / 670.0).clamp(-1.0, 1.0) * 30.0
}
