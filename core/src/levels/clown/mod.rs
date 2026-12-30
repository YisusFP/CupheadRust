//! Beppi the Clown (Isla 2), el primer jefe oficial armado con las piezas de LevelKit.
//!
//! Que hace cada archivo:
//! - `props.rs`: los valores de Unity por dificultad;
//! - `boxes.rs`: las cajas de golpe; `hits.rs`: balas, dano, parry y contacto;
//! - `car.rs` (fase 1), `balloon.rs` (2), `horse.rs` (3) y `carousel.rs` (4): los ataques de cada fase;
//! - `attack.rs`: el reloj del ataque en curso, para la vista;
//! - `exit.rs`: como se va cada uno (y sus explosiones) y llega el siguiente;
//! - `face.rs` y `penguin.rs`: la cara del carrusel y lo que sale de ella;
//! - `coaster.rs`: la montana rusa; `rides.rs`: subirse a sus vagones y a los columpios;
//! - `view.rs`: lo que hace falta para dibujar un cuadro.
//!
//! Fuentes: `ClownLevel*.cs`, `LevelProperties.Clown` y los colliders grabados en Steam en Regular
//! (`trace_clown_20261204_001142`). Donde el C# y Steam no coinciden manda Steam: el coche sigue recibiendo dano
//! despues de cruzar el umbral, hasta que acaba su embestida.
//!
//! La montana rusa sigue a Unity: arranca al cruzar el umbral de la fase 2, asi que la primera pasa cuando el coche ya
//! se fue, y en Simple no hay. Simple termina con el caballo.
//!
//! Un `update` es un cuadro de Unity: las esperas cuentan cuadros enteros (`seq::uwait`) y cada pieza avanza primero su
//! corrutina y despues su Animator. `tests/golden.rs` repite la grabacion entera y compara todas las cajas.
use super::boss::flash_again;
use super::common::*;
use super::pattern::DeckMode;
use super::platform::Ease;
use super::script;
use super::seq::Sched;
use crate::types::*;

mod attack;
mod balloon;
mod boxes;
mod car;
mod carousel;
mod coaster;
mod exit;
mod face;
mod hits;
mod horse;
mod penguin;
mod props;
mod rides;
#[cfg(test)]
mod tests;
mod view;
use attack::Attack;
use car::{Car, Duck};
use coaster::Coaster;
use face::Face;
pub use hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry, vulnerable};
use horse::{GoldShoe, Horse};
use penguin::Penguin;
use props::{PROPS, Props};
pub use rides::{can_drop_through, drop_through, platforms_before_player};
pub use view::ClownView;

/// Suelo de `scene_level_clown.unity`.
pub const FLOOR: f32 = -210.0;
/// `Level.Current.Left/Right` (±680) menos medio cuerpo del jugador.
pub const X_BOUNDS: (f32, f32) = (-655.0, 655.0);
const PLAYER_START_X: f32 = -410.0;

/// Fase que se esta peleando (`ClownState::stage`).
const CAR: u8 = 0;
const BALLOON: u8 = 1;
const HORSE: u8 = 2;
const SWING: u8 = 3;

/// Subida del globo y de los columpios (`time = 5f`).
const RISE_SECS: f32 = 5.0;

const N_DUCKS: usize = 6;
const N_MOBS: usize = 12;
const N_SHOTS: usize = 20;
const N_GOLD: usize = 12;
const N_SEATS: usize = 6;

/// Holgura de los relojes que cuentan cuadros enteros.
const TICK_EPS: f32 = 1e-3;

/// Cuadros de 60 Hz en `secs`.
fn ticks(secs: f32) -> u16 {
    (secs * 60.0 + 0.5) as u16
}

/// A quien toco la ultima bala (`circle_hits`), para el `apply_damage` que sigue.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
enum Target {
    Boss,
    Duck(u8),
    Mob(u8),
    /// Un foco que cae: su pato lo resiente.
    Bulb(u8),
}

/// Un perro globo o un pinguino (`foe.tag`): `foe` es su vida y su destello; `body`, el vuelo y el tipo del perro;
/// `penguin`, lo que hace el pinguino.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
struct Mob {
    body: Proj,
    foe: Minion,
    penguin: Penguin,
}

impl Slot for Mob {
    fn is_free(&self) -> bool {
        !self.foe.alive
    }
}

/// `Proj::tag` de cada cosa que vuela.
const DOG: u8 = 0;
const PENGUIN: u8 = 1;
const BULB: u8 = 2;
const GREEN: u8 = 3;
const BALL: u8 = 4;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct ClownState {
    life: BossLife,
    difficulty: u8,
    stage: u8,
    /// Ya cruzo el umbral de la fase 1 pero falta que termine la embestida.
    leaving: bool,
    /// La locomotora toco al jugador: sale disparado en el proximo cuadro.
    knock: bool,
    target: Target,
    /// Columpio o vagon sobre el que va el jugador (`rides.rs`).
    rider: Rider,
    x: f32,
    y: f32,
    /// `localScale.x`: 1 mira a la izquierda, -1 a la derecha.
    scale: f32,
    /// Reloj de la fase, y segundos que le quedan a la salida (0 = se esta peleando).
    t: f32,
    exit: f32,
    /// Donde estaba al empezar la salida.
    from: (f32, f32),
    /// Segundos para la proxima explosion de la salida.
    burst: f32,
    attack: Attack,
    face: Face,
    /// Lo que le falta al ataque en curso (caballo, tanda de pinguinos).
    script: Sched,
    /// Segundos para el proximo pato o perro, y sus listas.
    spawn_in: f32,
    order: Cue,
    kinds: Cue,
    delays: Cue,
    car: Car,
    horse: Horse,
    waves: PatternDeck,
    train: Coaster,
    ducks: Pool<Duck, N_DUCKS>,
    mobs: Pool<Mob, N_MOBS>,
    shots: Pool<Proj, N_SHOTS>,
    gold: Pool<GoldShoe, N_GOLD>,
    seats: [MovingPlatform; N_SEATS],
    /// La fila de atras (x, y): solo decorado.
    back_seats: [(f32, f32); N_SEATS],
}

const _: () = assert!(core::mem::size_of::<ClownState>() <= super::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<ClownState>() <= 8);

fn game(state: &mut GameState) -> &mut ClownState {
    debug_assert_eq!(state.level_id, LEVEL_CLOWN);
    unsafe { &mut *state.level_data.as_mut_ptr().cast::<ClownState>() }
}

fn game_ref(state: &GameState) -> &ClownState {
    debug_assert_eq!(state.level_id, LEVEL_CLOWN);
    unsafe { &*state.level_data.as_ptr().cast::<ClownState>() }
}

/// Un cuadro menos de destello.
fn fade_flash(left: f32, dt: f32) -> f32 {
    if left > dt + TICK_EPS { left - dt } else { 0.0 }
}

/// `Random.Range(0, n)` y de ahi en orden: como recorre Unity sus listas de tandas.
fn deck_from_random(n: usize, rng: &mut u32) -> PatternDeck {
    let mut deck = PatternDeck::new(n as u8, DeckMode::Sequential);
    for _ in 0..rand_int(rng, 0, n as i32) {
        deck.next(rng);
    }
    deck
}

/// Explosion de jefe. Focos, perros y pinguinos no la usan: tienen su propia animacion.
fn boom(state: &mut GameState, x: f32, y: f32) {
    crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
}

impl ClownState {
    fn new(difficulty: u8, rng: &mut u32) -> Self {
        let props = &PROPS[difficulty.min(DIFF_HARD) as usize];
        let mut g = ClownState {
            life: BossLife::with_thresholds(props.hp, props.thresholds),
            difficulty: difficulty.min(DIFF_HARD),
            stage: CAR,
            leaving: false,
            knock: false,
            target: Target::Boss,
            rider: Rider::NONE,
            x: 0.0,
            y: 0.0,
            scale: 1.0,
            t: 0.0,
            exit: 0.0,
            from: (0.0, 0.0),
            burst: 0.0,
            attack: Attack::IDLE,
            face: Face::NEW,
            script: Sched::new(),
            spawn_in: 0.0,
            order: Cue::default(),
            kinds: Cue::default(),
            delays: Cue::default(),
            car: Car::default(),
            horse: Horse::new(props, rng),
            waves: deck_from_random(props.swing.waves.len(), rng),
            train: Coaster::default(),
            ducks: Pool::default(),
            mobs: Pool::default(),
            shots: Pool::default(),
            gold: Pool::default(),
            seats: [MovingPlatform::new(0.0, 0.0, 0.0); N_SEATS],
            back_seats: [(0.0, 0.0); N_SEATS],
        };
        g.enter(CAR, rng);
        g
    }

    fn props(&self) -> &'static Props {
        &PROPS[self.difficulty as usize]
    }

    /// Ultima fase de esta dificultad.
    fn last_stage(&self) -> u8 {
        self.life.n_phases - 1
    }

    /// En plena pelea: ni saliendo ni caido.
    fn fighting(&self) -> bool {
        self.exit <= 0.0 && !self.life.dead
    }

    fn enter(&mut self, stage: u8, rng: &mut u32) {
        self.stage = stage;
        self.leaving = false;
        self.exit = 0.0;
        self.t = 0.0;
        self.script.clear();
        self.attack = Attack::IDLE;
        match stage {
            CAR => self.enter_car(rng),
            BALLOON => self.enter_balloon(rng),
            HORSE => self.enter_horse(rng),
            _ => self.enter_swing(),
        }
    }

    /// Centro y semiejes de lo que se puede golpear del jefe, para `state.enemy`.
    fn target_box(&self) -> (f32, f32, f32, f32) {
        match self.boss_boxes().find(|b| b.role.is_hurt()) {
            Some(PlacedBox { x, y, shape: Shape::Box { hw, hh }, .. }) => (x, y, hw, hh),
            Some(PlacedBox { x, y, shape: Shape::Circle { r }, .. }) => (x, y, r, r),
            None => (self.x, self.y, 0.0, 0.0),
        }
    }

    /// `player` son sus pies: `transform.position`, a donde apunta todo en este nivel.
    fn step(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        self.t += dt;
        self.attack.step(dt);
        if self.stage != SWING {
            self.step_face(&mut state.rng, dt); // nadie la ve, pero su reposo ya corre
        }
        if self.exit > 0.0 {
            self.step_exit(dt, &mut state.rng);
            self.step_bursts(state, dt);
        } else {
            match self.stage {
                CAR => self.step_car(dt),
                BALLOON => self.step_balloon(player, dt),
                HORSE => self.step_horse(&mut state.rng, dt),
                _ => self.step_swing(&mut state.rng, dt),
            }
        }
        self.send_ducks(&mut state.rng, dt);
        self.step_ducks(player, dt);
        self.step_loose(state, player, dt);
    }

    /// Lo que ya solto y va por su cuenta: sigue su vuelo aunque el caiga.
    fn step_loose(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        self.step_mobs(state, player, dt);
        self.step_shots(state, player, dt);
        self.step_gold(dt);
    }
}

/// Arranca el nivel sobre un `GameState` recien iniciado, con la dificultad que tenga puesta.
pub fn init(state: &mut GameState) {
    state.level_id = LEVEL_CLOWN;
    state.ground_y = FLOOR;
    (state.x, state.y) = (PLAYER_START_X, FLOOR);
    state.cam_x = 0.0;
    let g = ClownState::new(state.difficulty, &mut state.rng);
    *unsafe { &mut *state.level_data.as_mut_ptr().cast::<core::mem::MaybeUninit<ClownState>>() } =
        core::mem::MaybeUninit::new(g);
    state.enemy.hit_flash = 0.0;
    sync_enemy(state, &g);
}

/// `game_set_difficulty`: vuelve a empezar con los valores de `state.difficulty`.
pub fn apply_difficulty(state: &mut GameState) {
    init(state);
}

fn sync_enemy(state: &mut GameState, g: &ClownState) {
    let (x, y, hw, hh) = g.target_box();
    g.life.sync_enemy(state, x, y, hw, hh);
}

/// Durante las tarjetas Beppi espera; se mueve en cuanto aparece.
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
        let (x, y, ..) = g.target_box();
        g.life.tick(state, dt, x, y);
        g.step_loose(state, (state.x, state.y), dt);
    } else {
        state.enemy.hit_flash = fade_flash(state.enemy.hit_flash, dt);
        let player = (state.x, state.y);
        g.step(state, player, dt);
    }
    // tras el K.O. los columpios y el tren tambien siguen: el jugador puede ir encima
    g.step_seats(dt);
    g.step_coaster(&mut state.rng, dt);
    let (cy, hw, hh) = player_combat_box(state);
    g.knock = !g.life.dead && state.hp > 0 && g.train.engine_touches(state.x, cy, hw, hh);
    sync_enemy(state, &g);
    *game(state) = g;
}

pub fn death_progress(state: &GameState) -> f32 {
    game_ref(state).life.death_progress()
}

/// La camara apenas acompania al jugador: la arena cabe casi entera en pantalla.
pub fn camera_target(state: &GameState) -> f32 {
    state.x.clamp(-40.0, 40.0)
}
