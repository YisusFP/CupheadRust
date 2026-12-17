//! Enemigos de Treetop Trouble (capa 3 del arbol), portados uno por uno contra su C# y las filas A/B de BossCapture
//! (`tests/golden_tree_enemies.rs`). Hechos: Woodpecker, Beetle (+ spawner). Corren en el cuadro del nivel (`game::update`), despues del
//! jugador, como sus Update/corrutinas; el Animator de cada uno avanza al final.
pub mod beetle;
#[rustfmt::skip]
#[allow(dead_code, clippy::excessive_precision)]
#[rustfmt::skip]
pub mod beetle_anim;
pub mod butterfly;
pub mod cr;
mod debug;
#[rustfmt::skip]
#[allow(clippy::excessive_precision)]
pub mod data;
#[rustfmt::skip]
pub mod df_anim;
pub mod df_shot;
pub mod dragonfly;
#[cfg(test)]
mod harness;
mod hits;
pub mod ladybug;
pub mod ladybugs;
pub mod log_anim;
pub mod log_level;
pub mod log_shot;
pub mod logs;
pub mod mosquito;
mod platforms;
pub mod spawner;
#[cfg(test)]
mod sync;
pub mod types;
#[path = "../../forest/enemies/util.rs"]
#[allow(dead_code)]
pub mod util;
pub mod woodpecker;
#[rustfmt::skip]
#[allow(dead_code, clippy::excessive_precision)]
#[rustfmt::skip]
pub mod wp_anim;

use self::beetle::Beetle;
use self::data::*;
pub use self::debug::debug_shapes;
#[cfg(test)]
pub use self::harness::*;
pub use self::hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry};
pub use self::platforms::step_platforms;
use self::spawner::{BeetleSpawner, beetles_update};
#[cfg(test)]
pub use self::sync::*;
use self::woodpecker::Woodpecker;
use super::game::{ForestGame, game, game_ref, player_center};
use crate::types::*;
mod paused;
use self::paused::*;

/// Bits de `Enemies::sfx` (sonidos del cuadro).
pub const SFX_WOODPECKER_ATTACK: u32 = 1;
pub const SFX_BEETLE_DEATH: u32 = 2;

#[derive(Clone, Copy)]
pub struct Enemies {
    /// Sonidos de este cuadro (bits SFX_*).
    pub sfx: u32,
    pub rng: u32,
    /// Level.OnLevelStartEvent ya llego y tiempo desde entonces (startWithCondition_cr).
    pub level_started: bool,
    pub level_t: f32,
    /// Level.OnLevelEnd (el jugador cruzo la salida): StopAllCoroutines, enabled = false y Die() en cada enemigo.
    pub level_ended: bool,
    pub woodpeckers: [Woodpecker; WOODPECKERS.len()],
    pub beetles: [Beetle; BEETLES.len()],
    pub beetle_sp: BeetleSpawner,
    pub handlers: [logs::Handler; LOG_HANDLERS.len()],
    pub log_shots: [log_shot::LogShot; log_shot::LOG_SHOTS],
    pub lb_spawners: [ladybugs::LbSpawner; LADYBUG_SPAWNERS.len()],
    pub ladybugs: [ladybug::LadyBug; ladybugs::LADYBUGS],
    pub mosq: [mosquito::MosqState; super::scene_gen::MOSQS.len()],
    pub dragonfly: dragonfly::Dragonfly,
    pub bf_spawner: butterfly::ButterflySpawner,
    pub butterflies: [butterfly::Butterfly; butterfly::BUTTERFLIES],
    pub df_shots: [df_shot::DfShot; df_shot::DF_SHOTS],
    /// Mosquitos que una bala apago en la fase de colisiones de este tick: su die_cr ya dio el primer paso.
    pub mosq_hit: u32,
    /// Ultimo blanco de una bala del jugador (circle_hits -> target_damageable / apply_damage).
    pub last_kind: u8,
    pub last_idx: u8,
}

const T_NONE: u8 = 0;
const T_WOODPECKER: u8 = 1;
const T_BEETLE: u8 = 2;
/// Handler de troncos (`last_idx` = handler; 255 = solo toco un tronco).
const T_LOG: u8 = 3;
const T_LADYBUG: u8 = 4;
const T_DRAGONFLY: u8 = 5;

pub fn init(seed: u32) -> Enemies {
    let mut rng = seed ^ 0x7EE7_0001;
    let handlers = log_level::init(&mut rng);
    let lb_spawners = ladybugs::init(&mut rng);
    let mosq = mosquito::init(&mut rng);
    let dragonfly = dragonfly::init(&mut rng);
    Enemies {
        sfx: 0,
        rng,
        level_started: false,
        level_t: 0.0,
        level_ended: false,
        woodpeckers: core::array::from_fn(|i| woodpecker::init(&WOODPECKERS[i])),
        beetles: core::array::from_fn(|i| beetle::init(&BEETLES[i])),
        beetle_sp: BeetleSpawner::default(),
        handlers,
        log_shots: [log_shot::LogShot::default(); log_shot::LOG_SHOTS],
        lb_spawners,
        mosq,
        dragonfly,
        df_shots: Default::default(),
        bf_spawner: butterfly::init(),
        butterflies: Default::default(),
        mosq_hit: 0,
        ladybugs: [ladybug::LadyBug::default(); ladybugs::LADYBUGS],
        last_kind: T_NONE,
        last_idx: 0,
    }
}

/// Update(s) de los enemigos tras el FixedUpdate de este tick: en el juego uno con el paso del tick (0 en la pausa del
/// parry: no corren); en el arnes, los grabados.
fn updates(dt: f32) -> (i32, f32) {
    #[cfg(test)]
    {
        let v = UPDATES.with(|c| c.get());
        if v.0 >= 0 {
            return v;
        }
    }
    if dt > 0.0 { (1, dt) } else { (0, 0.0) }
}

/// Cuadro de los enemigos (Update y corrutinas; luego cada Animator). Con el juego en pausa (parry) ni Update ni
/// corrutinas avanzan (AbstractPausableComponent; Steam 144823 f252-f262: el Woodpecker queda quieto a media bajada).
/// El cuadro en que empieza la pausa si corre, con CupheadTime.Delta 0 (144823 f3890: vuelve a evaluar su Lerp).
pub fn update(state: &mut GameState, dt: f32) {
    // FixedUpdate de este tick: dano de Steam (arnes), drop_logs_cr y proyectiles de los troncos
    {
        let mut en = game_ref(state).en;
        #[cfg(test)]
        if let Some(dmg) = LOG_DAMAGE.with(|c| c.get()) {
            for (i, (h, d)) in en.handlers.iter_mut().zip(LOG_HANDLERS.iter()).enumerate() {
                if dmg[i] > 0.0 {
                    logs::damage(h, d, dmg[i]);
                }
            }
        }
        log_level::fixed(&mut en, game_ref(state), dt);
        #[cfg(test)]
        if let Some(dmg) = LADYBUG_DAMAGE.with(|c| c.borrow_mut().take()) {
            for (id, d) in dmg {
                if let Some(b) = en.ladybugs.iter_mut().find(|b| b.active && b.id == id) {
                    ladybugs::damage(b, d);
                }
            }
        }
        #[cfg(test)]
        {
            let d = DF_DAMAGE.with(|c| c.replace(0.0));
            if d > 0.0 && dragonfly::damage(&mut en.dragonfly, d) {
                // PlatformingLevelBigEnemy.Die() suelta la camara en ese mismo instante
            }
        }
        #[cfg(test)]
        if LADYBUG_PARRY.with(|c| c.replace(false)) {
            let pc = player_center(state);
            let _ = ladybugs::parry(&mut en, pc.0, pc.1, 1.0e5);
        }
        // pausa del parry: sin FixedUpdate (150445 f1369: volver a pegarse al suelo la dejaba 0.99 px abajo en la
        // pendiente; #17 f1376: su vy no crece)
        if dt > 0.0 {
            ladybugs::fixed(&mut en, game_ref(state), dt);
            df_shot::fixed(&mut en.df_shots, dt);
        }
        game(state).en = en;
        if dt > 0.0 {
            mosquito::shots_hit(game(state));
        }
    }
    let (n, total) = updates(dt);
    for _ in 0..n {
        step(state, total / n as f32);
    }
    for _ in 0..paused_frames(dt) {
        paused_step(state);
    }
}

fn step(state: &mut GameState, dt: f32) {
    let pc = player_center(state);
    let fight = state.intro_state == INTRO_STATE_FIGHT;
    let mut en = game_ref(state).en;
    let mut shake = false;
    if fight && !en.level_started {
        // Level.OnLevelStartEvent: StartWithCondition(LevelStart) -> startWithCondition_cr (WaitForSeconds(_startDelay))
        en.level_started = true;
        en.level_t = 0.0;
    }
    // PlatformingLevelExit: OnLevelEnd llega al final del cuadro en que se ve al jugador pasado EXIT_X, despues de
    // los Update y de las corrutinas de los enemigos (Steam 150719 f8124: el escarabajo aun avanza; 144823 f8297:
    // los pajaros carpinteros ya no estan en la fila siguiente)
    let ending =
        game_ref(state).exit_state != super::game::EXIT_NONE || (state.hp > 0 && pc.0 > super::scene_gen::EXIT_X);
    if en.level_ended {
        // El BeetleSpawner no es enemigo: sigue activando escarabajos (Steam 144823 f8341), cuyas corrutinas y
        // Animator corren aunque el componente quede apagado.
        beetles_update(&mut en, game_ref(state), pc, dt);
        log_level::update(&mut en, game_ref(state), dt);
        ladybugs::update(&mut en, game_ref(state), pc, dt);
        let ev = step_dragonfly(&mut en, pc, dt, false);
        game(state).en = en;
        lock_camera(state, ev);
        mosquito::update(game(state), dt);
        update_shots(state, dt);
        return;
    }
    let mut start_now = false;
    if en.level_started {
        let t0 = en.level_t;
        en.level_t += dt;
        // _startDelay 0: OnStart en el primer cuadro (mismo criterio que forest/enemies)
        start_now = t0 < dt - 1e-4 && en.level_t >= dt - 1e-4;
    }
    beetles_update(&mut en, game_ref(state), pc, dt);
    log_level::update(&mut en, game_ref(state), dt);
    ladybugs::update(&mut en, game_ref(state), pc, dt);
    for (w, d) in en.woodpeckers.iter_mut().zip(WOODPECKERS.iter()) {
        if start_now {
            woodpecker::on_start(w, d, &mut en.rng, pc);
            continue;
        }
        let ev = woodpecker::update(w, d, &mut en.rng, pc, dt);
        shake |= ev & woodpecker::WE_SHAKE != 0;
        if ev & woodpecker::WE_ATTACK_SOUND != 0 {
            en.sfx |= SFX_WOODPECKER_ATTACK;
        }
    }
    let ev = step_dragonfly(&mut en, pc, dt, start_now);
    if ending {
        en.level_ended = true;
        level_end(&mut en, dt);
    }
    game(state).en = en;
    lock_camera(state, ev);
    mosquito::update(game(state), dt);
    update_shots(state, dt);
    if shake {
        crate::vfx::trigger_shake(state, woodpecker::SHAKE, woodpecker::ATTACK);
    }
}

/// Corrutinas y Animator de la libelula; los mosquitos que apunta son los del cuadro anterior.
fn step_dragonfly(en: &mut Enemies, pc: (f32, f32), dt: f32, start_now: bool) -> u8 {
    if start_now {
        dragonfly::on_start(&mut en.dragonfly, pc);
    }
    let mosq: [(f32, f32, bool); super::scene_gen::MOSQS.len()] = core::array::from_fn(|k| {
        (super::scene_gen::MOSQS[k].x, en.mosq[k].y, en.mosq[k].flags & mosquito::F_ACTIVE != 0)
    });
    let mut shot = None;
    let ev = dragonfly::update(&mut en.dragonfly, &mut en.rng, pc, &mosq, dt, &mut shot);
    if let Some(s) = shot {
        df_shot::spawn(&mut en.df_shots, s.x, s.y, s.angle, dragonfly::SHOT_SPEED);
    }
    ev
}

/// AbstractProjectile.Update de las balas de la libelula y de los mosquitos.
fn update_shots(state: &mut GameState, dt: f32) {
    let p = (state.x, state.y);
    let g = game(state);
    let cam = g.cam;
    df_shot::update(&mut g.en.df_shots, &cam, dt);
    // las mariposas (AbstractPausableComponent, no enemigos) siguen tras OnLevelEnd
    butterfly::update(&mut g.en.bf_spawner, &mut g.en.butterflies, &mut g.en.rng, &cam, p, dt);
}

/// CupheadLevelCamera.LockCamera de la libelula.
fn lock_camera(state: &mut GameState, ev: u8) {
    if ev & dragonfly::EV_LOCK != 0 {
        game(state).cam.locked = true;
    }
    if ev & dragonfly::EV_UNLOCK != 0 || game_ref(state).en.dragonfly.flags & dragonfly::F_DEAD != 0 {
        game(state).cam.locked = false;
    }
}

/// OnLevelEnd de cada enemigo: corrutinas paradas, Update apagado y Die() (el Woodpecker se destruye; el escarabajo
/// apaga su sprite y su collider).
fn level_end(en: &mut Enemies, dt: f32) {
    for w in en.woodpeckers.iter_mut() {
        w.gone = true;
    }
    for b in en.beetles.iter_mut() {
        beetle::stop(b);
    }
    // el LogHandler no es enemigo (AbstractPausableComponent sin OnLevelEnd desde el Level): sigue disparando; los
    // spawners de mariquitas tampoco, pero las que ya estan vivas mueren (Die -> Destroy)
    for b in en.ladybugs.iter_mut() {
        b.active = false;
    }
    dragonfly::die(&mut en.dragonfly, dt);
}
