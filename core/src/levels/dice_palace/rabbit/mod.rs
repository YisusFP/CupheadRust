//! Hopus Pocus (`LEVEL_DICE_RABBIT`, `scene_level_dice_palace_rabbit`): encierra al jugador en un circulo de calaveras que se
//! cierra, o le lanza una fila de nueve cartas que cruza la pantalla.
//!
//! - `props.rs`: `LevelProperties.DicePalaceRabbit` por dificultad;
//! - `boss.rs`: el conejo, su Animator y sus turnos; `ring.rs`: las calaveras; `cards.rs`: las cartas;
//! - `stage.rs`: la plataforma y la camara; `hits.rs`: dano, parry y contacto; `view.rs`: lo que hace falta para dibujar.
//!
//! Fuentes: `DicePalaceRabbitLevel*.cs`, `FlowerLevelPlatform.cs`, la escena, `Rabbit_{Orb,Magic}.prefab` y sus
//! controladores. Calibrado con la traza 20261221_235938 y comprobado con 20261222_000657 (Normal).
use super::super::seq::UNITY_DT;
use super::*;

mod boss;
mod cards;
mod hits;
mod props;
mod ring;
mod stage;
#[cfg(test)]
mod tests;
mod view;
use boss::Boss;
use cards::Card;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
pub(super) use hits::shapes;
use props::{CARDS_X, PROPS, Props};
use ring::Ring;
use stage::Lift;
pub use stage::{camera_target, can_drop_through, drop_through, platforms_before_player};
#[allow(unused_imports)] // los lee el C++ (`ffi_core.h`)
pub use view::{RabbitPiece, RabbitView};

/// `Level.bounds` (-680 a 670) menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-655.0, 645.0);
/// `Level_Ground`.
pub const FLOOR: f32 = -301.9969;
const PLAYER_X: f32 = -410.0;
/// `LevelBossDeathExploder`.
const BLAST: (f32, f32) = (457.9, 71.7);
/// Cuadros entre el `Start` de la escena y la introduccion del port. `Start` llega cuadro y medio despues de cargar: con
/// eso, en `WALLOP!` quedan a la vez en su sitio el conejo, la plataforma y la camara de la traza (210 cuadros).
const LEAD: u32 = (MINI_LEAD * 60.0 - 1.5 + 0.5) as u32;
/// Duracion de `Rabbit_Skull_Dust` (`OnEffectComplete`).
const DUST_LEN: f32 = 17.0 / 24.0;

/// Avisos de sonido (contadores que solo suben).
#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Cue {
    IntroContinue = 0,
    IdleRock = 1,
    IdleVox = 2,
    /// Empieza el bucle `stick_twirl`; se para con `AttackStart` o `Death`.
    StickTwirl = 3,
    AttackStart = 4,
    /// Empieza `attack_loop` (o sigue, si ya sonaba); se para con `AttackEnd` o `Death`.
    AttackLoop = 5,
    AttackEnd = 6,
    /// `projectile_magic_start`, `projectile_laser` y `projectile_explo`.
    CardsAppear = 7,
    CardsLaunch = 8,
    RingBurst = 9,
    Death = 10,
}

pub const N_CUES: usize = 11;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct RabbitState {
    life: BossLife,
    boss: Boss,
    ring: Ring,
    cards: [Card; CARDS_X.len()],
    lift: Lift,
    rider: Rider,
    /// `Rabbit_Skull_Dust`: sitio y segundos (negativo = no hay).
    dust: (f32, f32, f32),
    cues: [u8; N_CUES],
    difficulty: u8,
    /// El ultimo golpe dio en `Rabbit/Bottom`, que no recibe dano.
    blocked: bool,
}

const _: () = assert!(core::mem::size_of::<RabbitState>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<RabbitState>() <= 8);

fn game(state: &mut GameState) -> &mut RabbitState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_RABBIT);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<RabbitState>() }
}

fn game_ref(state: &GameState) -> &RabbitState {
    debug_assert_eq!(state.level_id, LEVEL_DICE_RABBIT);
    unsafe { &*state.level_data.as_ptr().cast::<RabbitState>() }
}

impl RabbitState {
    /// `lead`: cuadros que la escena lleva cargada.
    fn new(difficulty: u8, rng: &mut u32, lead: u32) -> Self {
        let difficulty = difficulty.min(DIFF_HARD);
        let mut g = RabbitState {
            life: BossLife::new(PROPS[difficulty as usize].hp, 1),
            boss: Boss::new(rng),
            ring: Ring::default(),
            cards: [Card::default(); CARDS_X.len()],
            lift: Lift::new(),
            rider: Rider::NONE,
            dust: (0.0, 0.0, -1.0),
            cues: [0; N_CUES],
            difficulty,
            blocked: false,
        };
        for i in 0..lead {
            // la plataforma, un cuadro detras (`stage.rs`)
            if i > 0 {
                g.step_platform(UNITY_DT);
            }
            g.animate(UNITY_DT);
        }
        g
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    fn cue(&mut self, cue: Cue) {
        self.cues[cue as usize] = self.cues[cue as usize].wrapping_add(1);
    }

    /// Lo que se mueve desde que carga la escena.
    fn step_scene(&mut self, dt: f32) {
        self.step_platform(dt);
        self.animate(dt);
    }

    /// Un cuadro desde `WALLOP!`: `WaitForFixedUpdate`, corrutinas y Animator.
    fn step(&mut self, state: &mut GameState, dt: f32) {
        let player = player_center(state);
        if self.dust.2 >= 0.0 {
            self.dust.2 += dt;
            self.dust.2 = if self.dust.2 >= DUST_LEN { -1.0 } else { self.dust.2 };
        }
        let speed = self.props().wand.speed;
        if self.ring.step(self.boss.attacking, (state.hp > 0).then_some(player), speed, dt) {
            self.dust = (self.ring.x, self.ring.y, 0.0);
            self.cue(Cue::RingBurst);
        }
        if !self.life.dead {
            self.think(&mut state.rng, &mut state.vfx_rng, player);
            self.talk(&mut state.vfx_rng);
        }
        let speed = self.props().parry.speed;
        self.cards.iter_mut().for_each(|c| c.step(speed, &mut state.vfx_rng, dt));
        self.step_scene(dt);
    }

    fn sync_enemy(&self, state: &mut GameState) {
        let (x, y, hw, hh) = hits::BODY;
        self.life.sync_enemy(state, x, y, hw, hh);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_DICE_RABBIT;
    (state.x, state.y, state.ground_y) = (PLAYER_X, FLOOR, FLOOR);
    state.cam_x = stage::camera_after(LEAD);
    let g = RabbitState::new(state.difficulty, &mut state.rng, LEAD);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<RabbitState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    state.enemy.phase = 0;
    g.sync_enemy(state);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

/// El conejo se asoma y la plataforma flota desde que carga la escena; los ataques empiezan a contar en `WALLOP!`.
pub fn update_intro(state: &mut GameState, dt: f32) {
    if state.intro_state == INTRO_STATE_BATTLE {
        game(state).step_scene(dt);
    } else {
        update(state, dt);
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    if dt <= 0.0 {
        return;
    }
    let mut g = *game(state);
    g.life.tick(state, dt, BLAST.0, BLAST.1);
    g.after_player(state);
    g.step(state, dt);
    g.release(state);
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}
