//! Enemigos y mecanismos de Funfair Fever, portados de los CircusPlatformingLevel*.cs. Corren en el cuadro del nivel
//! (`game::update`), despues del jugador: primero lo que Unity hace en FixedUpdate y en las colisiones, luego
//! Update/corrutinas y al final cada Animator con sus eventos. Lo que se ve tras el tick f es la fila f + 1 de Steam.
mod arcade;
mod balloon;
mod bell;
pub mod blast;
mod cannon;
pub mod data;
mod debug;
mod dunk;
mod hits;
mod hotdog;
mod magician;
mod pole;
mod pretzel;
mod runner;
pub mod shots;
mod trampoline;
#[path = "../../forest/enemies/util.rs"]
#[allow(dead_code, clippy::too_many_arguments)]
pub mod util;

use self::data::*;
pub use self::debug::debug_shapes;
#[cfg(test)]
pub use self::hits::PARRY_FROM_TRACE;
pub use self::hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry};
use super::game::{EXIT_NONE, ForestGame, game, game_ref, player_center};
use super::geom::Mover;
use super::movers::{self, MoverState};
use super::scene_gen::{EXIT_X, MOVERS, TRAMP_MOVER};
use crate::types::*;

pub use self::arcade::Arcade;
pub use self::balloon::{Balloon, Spawner};
pub use self::bell::{Bell, RING_LEN};
use self::blast::Blast;
pub use self::cannon::Cannon;
pub use self::dunk::Dunk;
pub use self::hotdog::{H_GONE as HOTDOG_GONE, Hotdog};
pub use self::magician::{A_DEAD as MAGICIAN_DEAD, Magician};
pub use self::pole::{PoleBot, PoleHandler};
pub use self::pretzel::{Pretzel, collider as pretzel_box, pos as pretzel_pos};
pub use self::runner::Runner;
pub use self::shots::Shot;
pub use self::trampoline::Trampoline;

/// Redondeo al sumar pasos de 1/60 contra los tiempos de los clips y las esperas.
pub const EPS: f32 = 1.0e-4;

/// Sonidos del cuadro (`Enemies::sfx`): clave de AudioManager.
pub const SFX_BELL: u32 = 1 << 0; // circus_bell_ding
pub const SFX_RUNNER_DEATH: u32 = 1 << 1; // circus_generic_death_fun
pub const SFX_GENERIC_DEATH: u32 = 1 << 2; // circus_generic_death_big (mago y pretzel)
pub const SFX_BALLOON_HIT: u32 = 1 << 3; // circus_balloon_hit
pub const SFX_BALLOON_DEATH: u32 = 1 << 4; // circus_balloon_death
pub const SFX_CANNON_SHOOT: u32 = 1 << 5; // circus_cannon_shoot
pub const SFX_CANNON_DROOP: u32 = 1 << 6; // circus_cannon_droop
pub const SFX_PLANK_TARGET: u32 = 1 << 7; // circus_platform_plank_target
pub const SFX_PLANK_DROP: u32 = 1 << 8; // circus_platform_plank_drop
pub const SFX_PLANK_RAISE: u32 = 1 << 9; // circus_platform_plank_raise
pub const SFX_MAGICIAN_APPEAR: u32 = 1 << 10; // circus_magician_appears
pub const SFX_MAGICIAN_INTRO: u32 = 1 << 11; // circus_magician_attack_intro
pub const SFX_MAGICIAN_OUTRO: u32 = 1 << 12; // circus_magician_attack_outro
pub const SFX_POLE_FALL: u32 = 1 << 13; // circus_pole_guy_falling
pub const SFX_POLE_DEATH: u32 = 1 << 14; // circus_pole_guy_death
pub const SFX_ARCADE_ATTACK: u32 = 1 << 15; // circus_arcade_attack
pub const SFX_ARCADE_DEATH: u32 = 1 << 16; // circus_arcade_death
pub const SFX_HOTDOG_DANCE: u32 = 1 << 17; // circus_hotdog_dance
pub const SFX_HOTDOG_SHOOT: u32 = 1 << 18; // circus_hotdog_projectile_shoot
pub const SFX_HOTDOG_DEATH: u32 = 1 << 19; // circus_hotdog_death
pub const SFX_TRAMPOLINE: u32 = 1 << 20; // circus_trampoline_bounce
/// Cada explosion de LevelBossDeathExploder; la primera lleva level_explosion_boss_death.
pub const SFX_BLAST_CANNON: u32 = 1 << 21;
pub const SFX_BLAST_ARCADE: u32 = 1 << 22;
pub const SFX_BLAST_HOTDOG: u32 = 1 << 23;

#[derive(Clone, Copy)]
pub struct Enemies {
    /// Sonidos de este cuadro (bits SFX_*).
    pub sfx: u32,
    pub rng: u32,
    /// Tiempo de juego sin pausas desde que cargo la escena: el de los Animator que corren solos.
    pub clock: f32,
    /// Level.OnLevelStartEvent ya llego.
    pub level_started: bool,
    /// Level.OnLevelEnd (el jugador cruzo la salida): Die() en cada enemigo y proyectil.
    pub level_ended: bool,
    /// Ultimo blanco de una bala del jugador (circle_hits -> target_damageable / apply_damage).
    pub last_kind: u8,
    pub last_idx: u8,
    pub tramp: Trampoline,
    pub dunks: [Dunk; DUNKS.len()],
    pub bells: [Bell; BELLS.len()],
    pub runners: [Runner; RUNNERS.len()],
    pub spawner: Spawner,
    pub balloons: [Balloon; balloon::MAX],
    pub magicians: [Magician; MAGICIANS.len()],
    pub cannon: Cannon,
    pub handlers: [PoleHandler; POLES.len()],
    pub bots: [[PoleBot; POLE_BOTS]; POLES.len()],
    pub pretzels: [Pretzel; PRETZELS.len()],
    /// Tiempo del clip de salto (los cuatro pretzels arrancan con la escena).
    pub pretzel_t: f32,
    pub arcade: Arcade,
    pub hotdog: Hotdog,
    pub shots: [Shot; shots::MAX],
    pub blasts: [Blast; 3],
}

/// `yield return CupheadTime.WaitForSeconds(this, time)`: la primera vuelta corre en el cuadro en que se pide y el padre
/// sigue en el mismo cuadro en que el hijo termina; con `time` = 0 cuesta un cuadro (ver tree/enemies/cr.rs).
#[derive(Clone, Copy, Default)]
pub struct UWait {
    pub t: f32,
    pub time: f32,
}

impl UWait {
    pub fn start(time: f32, dt: f32) -> UWait {
        UWait { t: dt, time }
    }
    pub fn poll(&mut self, dt: f32) -> bool {
        if self.t < self.time - EPS {
            self.t += dt;
            false
        } else {
            true
        }
    }
}

/// Evento de animacion en `at` cruzado al pasar de `t0` a `t1`.
fn crossed(t0: f32, t1: f32, at: f32) -> bool {
    t0 < at - EPS && t1 >= at - EPS
}

pub fn init(seed: u32) -> Enemies {
    let mut rng = seed ^ 0xC12C_0501;
    Enemies {
        sfx: 0,
        clock: 0.0,
        level_started: false,
        level_ended: false,
        last_kind: 0,
        last_idx: 0,
        tramp: trampoline::init(),
        dunks: Default::default(),
        bells: core::array::from_fn(|i| bell::init(&BELLS[i])),
        runners: core::array::from_fn(|i| runner::init(&RUNNERS[i])),
        spawner: balloon::init(&mut rng),
        balloons: Default::default(),
        magicians: [magician::init(); MAGICIANS.len()],
        cannon: cannon::init(&mut rng),
        handlers: [pole::init_handler(); POLES.len()],
        bots: core::array::from_fn(|h| pole::init_bots(&POLES[h], &mut rng)),
        pretzels: [pretzel::init(); PRETZELS.len()],
        pretzel_t: 0.0,
        arcade: arcade::init(&mut rng),
        hotdog: hotdog::init(&mut rng),
        shots: [Shot::default(); shots::MAX],
        blasts: Default::default(),
        rng,
    }
}

/// Un cuadro de pingpong_cr. `movers::step_mover` deja la plataforma quieta 5 cuadros en cada extremo; en las tres
/// trazas de este nivel son 4 (filas 29-32, media vuelta de 106 filas), asi que se salta el paso MV_END.
fn step_path(m: &Mover, s: &mut MoverState, dt: f32) {
    movers::step_mover(m, s, dt);
    skip_end(s);
}

fn skip_end(s: &mut MoverState) {
    if s.phase == movers::MV_END {
        s.phase = movers::MV_RESUME;
    }
}

/// Plataformas que mueven los enemigos, antes del jugador: el suelo solido de la trampolin. Tambien corrige el paso
/// que `game::step_platforms` acaba de dar a las de pingpong_cr.
pub fn step_platforms(g: &mut ForestGame, _dt: f32) {
    g.terrain.movers.iter_mut().for_each(skip_end);
    let m = &mut g.terrain.movers[TRAMP_MOVER];
    m.x = g.en.tramp.x;
    m.y = MOVERS[TRAMP_MOVER].oy;
}

/// Cuadro de la escena antes de Level.Started: corren Start() y sus corrutinas (tambien pingpong_cr), sin el jugador.
/// `paths`: las plataformas arrancan un cuadro despues que los Animator.
pub fn scene_frame(state: &mut GameState, dt: f32, paths: bool) {
    let g = game(state);
    if paths {
        for (m, s) in MOVERS.iter().zip(g.terrain.movers.iter_mut()) {
            step_path(m, s, dt);
        }
    }
    step_platforms(g, dt);
    updates(state, dt);
}

/// Pausa del parry (CupheadTime.Delta 0): los tween de los paths se quedan donde estan, pero sus corrutinas siguen y
/// consumen los `yield return null` de los extremos, asi que un parry en pleno giro les quita cuadros quietos (Steam
/// 220901 f360: el primer corredor sale 3 cuadros antes).
pub fn paused(state: &mut GameState) {
    fn step(m: &Mover, s: &mut MoverState) {
        if s.phase != movers::MV_TWEEN {
            step_path(m, s, 1.0 / 60.0);
        }
    }
    let g = game(state);
    for (m, s) in MOVERS.iter().zip(g.terrain.movers.iter_mut()) {
        step(m, s);
    }
    let en = &mut g.en;
    if !en.level_started || en.level_ended {
        return;
    }
    for (b, d) in en.bells.iter_mut().zip(BELLS.iter()) {
        step(&bell::path_mover(d, BELL_SPEED), &mut b.m);
    }
    for (r, d) in en.runners.iter_mut().zip(RUNNERS.iter()).filter(|(r, _)| r.hp > 0.0) {
        step(&bell::path_mover(d, RUNNER_SPEED), &mut r.m);
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    if state.intro_state == INTRO_STATE_BATTLE {
        scene_frame(state, dt, true);
        return;
    }
    trampoline::bounce(state);
    let g = game(state);
    shots::fixed(&mut g.en.shots, dt);
    shots::collide(g);
    dunk::collide(g);
    runner::fixed(g, dt);
    for h in g.en.bots.iter_mut() {
        pole::fixed(h, &g.terrain.cam, dt);
    }
    cannon::fixed(&mut g.en.cannon, dt);
    hotdog::trigger(state);
    updates(state, dt);
    blast::update(state, dt);
}

/// Update y corrutinas de cada objeto; cada uno termina con su Animator.
fn updates(state: &mut GameState, dt: f32) {
    let px = state.x;
    let foot = (state.x, state.y);
    let center = player_center(state);
    let alive = state.hp > 0;
    let start_now = state.intro_state == INTRO_STATE_FIGHT && !game_ref(state).en.level_started;
    let g = game(state);
    let en = &mut g.en;
    let cam = g.terrain.cam;
    en.clock += dt;
    en.level_started |= start_now;
    trampoline::update(&mut en.tramp, px, dt);
    if en.level_ended {
        cannon::update(&mut en.cannon, &mut en.shots, &mut en.rng, &mut en.sfx, px, dt);
        arcade::update(en, &cam, dt);
        hotdog::update(en, dt);
        dunk::update(g, dt);
        shots::update(&mut g.en, &cam, dt);
        return;
    }
    for (b, d) in en.bells.iter_mut().zip(BELLS.iter()) {
        bell::update(b, d, en.level_started, dt);
    }
    for (r, d) in en.runners.iter_mut().zip(RUNNERS.iter()) {
        runner::update(r, d, en.level_started, cam.x, dt);
    }
    balloon::update(en, &cam, center, dt);
    for i in 0..MAGICIANS.len() {
        magician::update(en, i, &cam, foot, dt);
    }
    cannon::update(&mut en.cannon, &mut en.shots, &mut en.rng, &mut en.sfx, px, dt);
    for (h, b) in en.handlers.iter_mut().zip(en.bots.iter_mut()) {
        pole::update(h, b, &mut en.sfx, dt);
    }
    en.pretzel_t += dt;
    if en.pretzel_t >= pretzel::CLIP {
        en.pretzel_t -= pretzel::CLIP;
    }
    arcade::update(en, &cam, dt);
    hotdog::update(en, dt);
    dunk::update(g, dt);
    shots::update(&mut g.en, &cam, dt);
    // PlatformingLevelExit -> Level.OnLevelEnd al final del cuadro en que el jugador pasa EXIT_X.
    if g.terrain.exit_state != EXIT_NONE || (alive && center.0 > EXIT_X) {
        level_end(&mut g.en);
    }
}

/// AbstractPlatformingLevelEnemy.OnLevelEnd -> Die() y AbstractProjectile.OnLevelEnd. El canon y las tablas siguen; la
/// maquina repite su muerte aunque ya este rota (Steam 220901 f7501).
fn level_end(en: &mut Enemies) {
    en.level_ended = true;
    for r in en.runners.iter_mut() {
        if r.hp > 0.0 {
            en.sfx |= SFX_RUNNER_DEATH;
        }
        r.col_on = false;
        r.hp = 0.0;
        r.ball_dir = 0;
    }
    for b in en.balloons.iter_mut() {
        b.active = false;
    }
    for m in en.magicians.iter_mut().filter(|m| !m.dead()) {
        m.kill();
        en.sfx |= SFX_GENERIC_DEATH;
    }
    for b in en.bots.iter_mut().flatten().filter(|b| b.visible()) {
        b.kill();
        en.sfx |= SFX_POLE_DEATH;
    }
    for p in en.pretzels.iter_mut() {
        p.hp = 0.0;
    }
    for b in en.bells.iter_mut() {
        b.gone = true;
    }
    arcade::die(&mut en.arcade, &mut en.sfx);
    en.blasts[blast::B_ARCADE].start();
    if en.hotdog.hp > 0.0 {
        en.hotdog.hp = 0.0;
        hotdog::die(&mut en.hotdog, &mut en.sfx);
        en.blasts[blast::B_HOTDOG].start();
    }
    for s in en.shots.iter_mut() {
        s.free();
    }
}
