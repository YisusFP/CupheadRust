//! Objetos y enemigos de Perilous Piers, portados de los HarbourPlatformingLevel*.cs y calibrados contra las trazas de
//! Steam platforming_level_3_1 (234421, 234501, 234637 y 234727). Corren en el cuadro del nivel (`game::update`),
//! despues del jugador: primero lo de FixedUpdate (erizos, cangrejos, proyectiles) y luego Update y corrutinas.
pub mod barnacle;
#[rustfmt::skip]
pub mod barnacle_anim;
pub mod clam;
#[rustfmt::skip]
pub mod clam_anim;
pub mod cr;
#[rustfmt::skip]
pub mod crab_anim;
#[rustfmt::skip]
#[allow(clippy::excessive_precision)]
pub mod data;
pub mod curves;
mod hits;
pub mod lobster;
#[rustfmt::skip]
pub mod lobster_anim;
#[rustfmt::skip]
pub mod octopus_anim;
pub mod rides;
pub mod shots;
pub mod swimmers;
pub mod types;
#[rustfmt::skip]
pub mod urchin_anim;
#[path = "../../forest/enemies/util.rs"]
pub mod util;
pub mod walker;

use self::data::*;
pub use self::hits::{apply_damage, circle_hits, debug_shapes, hits_player, target_damageable, try_parry};
use self::swimmers::{Fish, FishSpawner, Krill, KrillSpawner, MAX_FISH, MAX_KRILL, MAX_STARS, Star, StarSpawner};
use super::game::{ForestGame, game, game_ref, player_center};
use super::scene_gen::{COLLIDERS, EXIT_X, MOVERS};
use crate::types::*;

/// Bits de `Enemies::sfx` (AudioManager.Play de cada script en este cuadro).
pub const SFX_BARNACLE_ATTACK: u32 = 1 << 0; // harbour_barnacle_attack
pub const SFX_BARNACLE_DEATH: u32 = 1 << 1; // harbour_barnacle_death
pub const SFX_URCHIN_TURN: u32 = 1 << 2; // harbour_urchin_turn
pub const SFX_URCHIN_DEATH: u32 = 1 << 3; // harmour_urchin_death
pub const SFX_CRAB_TURN: u32 = 1 << 4; // harbour_crab_turn
pub const SFX_FISH_DEATH: u32 = 1 << 5; // harbour_flying_fish_death
pub const SFX_KRILL_JUMP: u32 = 1 << 6; // harbour_shrimp_jump
pub const SFX_KRILL_DEATH: u32 = 1 << 7; // harbour_krill_death
pub const SFX_STAR_DEATH: u32 = 1 << 8; // harbour_star_death
pub const SFX_LOBSTER_EMERGE: u32 = 1 << 9; // harbour_lobster_emerge
pub const SFX_LOBSTER_SINK: u32 = 1 << 10; // harbour_lobster_sink
pub const SFX_LOBSTER_ATTACK: u32 = 1 << 11; // harbour_lobster_attack
pub const SFX_CLAM_ATTACK: u32 = 1 << 12; // harbour_clam_attack
pub const SFX_OCTOPUS_SHOOT: u32 = 1 << 13; // harbour_octopus_shoot
pub const SFX_OCTOPUS_SQUISH: u32 = 1 << 14; // harbour_octopus_head_squish
pub const SFX_ICEBERG_SMASH: u32 = 1 << 15; // harbour_iceberg_smash
pub const SFX_BUOY_PARRY: u32 = 1 << 16; // harbour_buoy_parry

/// Orden de MOVERS: tentaculos, cangrejos y cabeza del pulpo.
pub const N_TENTACLES: usize = 4;
const M_CRAB: usize = N_TENTACLES;
const M_HEAD: usize = M_CRAB + CRABS.len();
const _: () = assert!(MOVERS.len() == M_HEAD + 1);
/// Ancho del BoxCollider2D del cangrejo: a menos distancia, dos cangrejos chocan.
const CRAB_TOUCH: f32 = 710.24 * 0.79;
/// CupheadLevelCamera.Shake(10, 0.4) al girar un cangrejo en pantalla.
const CRAB_SHAKE: (f32, f32) = (10.0, 0.4);
/// Cuadros que corre el nivel antes de los 70 de la cuenta de entrada: la carga de Unity deja 72-74 en las cuatro
/// trazas (Crab en x 7360-7370 al empezar).
const PREROLL: usize = 4;

#[derive(Clone, Copy)]
pub struct Enemies {
    /// Sonidos de este cuadro (bits SFX_*).
    pub sfx: u32,
    pub rng: u32,
    /// Tiempo de juego sin pausas desde que cargo el nivel (Animator de las boyas).
    pub clock: f32,
    pub level_started: bool,
    /// Level.OnLevelEnd (el jugador cruzo la salida): Die() en cada enemigo.
    pub level_ended: bool,
    /// Parejas de cangrejos vecinos en contacto (bit i = CRABS[i] y CRABS[i + 1]).
    crab_touch: u8,
    /// bit i = ICEBERGS[i] roto.
    pub icebergs: u8,
    /// Ultimo blanco de una bala (circle_hits -> target_damageable / apply_damage).
    last: (u8, u8),
    pub barnacles: [barnacle::Barnacle; BARNACLES.len()],
    pub urchins: [walker::Walker; URCHINS.len()],
    pub crabs: [walker::Walker; CRABS.len()],
    pub fish_sp: [FishSpawner; FISH_SPAWNERS.len()],
    pub fish: [Fish; MAX_FISH],
    pub krill_sp: KrillSpawner,
    pub krill: [Krill; MAX_KRILL],
    pub star_sp: [StarSpawner; STAR_SPAWNERS.len()],
    pub stars: [Star; MAX_STARS],
    pub lobster: lobster::Lobster,
    pub clam: clam::Clam,
    pub octopus: rides::Octopus,
    pub tentacles: [rides::Tentacle; N_TENTACLES],
    pub buoys: [rides::Buoy; BUOYS.len()],
    pub shots: [shots::Shot; shots::SHOTS],
    pub octo_shot: shots::OctoShot,
}

pub fn init(seed: u32) -> Enemies {
    let mut rng = seed ^ 0x4A2B_0031;
    Enemies {
        sfx: 0,
        clock: 0.0,
        level_started: false,
        level_ended: false,
        crab_touch: 0,
        icebergs: 0,
        last: (hits::T_NONE, 0),
        barnacles: [barnacle::init(); BARNACLES.len()],
        urchins: URCHINS.map(|u| walker::init((u.0, u.1), false)),
        crabs: CRABS.map(|p| walker::init(p, true)),
        fish_sp: core::array::from_fn(|i| FishSpawner::new(&FISH_SPAWNERS[i], &mut rng)),
        fish: Default::default(),
        krill_sp: KrillSpawner::new(&KRILL_SPAWNER, &mut rng),
        krill: Default::default(),
        star_sp: core::array::from_fn(|i| StarSpawner::new(&STAR_SPAWNERS[i], &mut rng, util::DT)),
        stars: Default::default(),
        lobster: lobster::init(),
        clam: clam::init(),
        octopus: rides::init(),
        tentacles: Default::default(),
        buoys: Default::default(),
        shots: Default::default(),
        octo_shot: Default::default(),
        rng,
    }
}

/// Cuadros de carga: erizos, cangrejos y Animator ya corren antes de la cuenta de entrada.
pub fn preroll(state: &mut GameState) {
    let g = game(state);
    for _ in 0..PREROLL {
        fixed(g, util::DT);
        animate(&mut g.en, util::DT);
    }
    g.en.sfx = 0;
}

/// LevelPlatform que llevan los objetos: posicion con la que quedaron en el cuadro anterior. La llama
/// `game::step_platforms` entre medir al padre del jugador y arrastrarlo.
pub fn step_platforms(g: &mut ForestGame, _dt: f32) {
    let (t, en) = (&mut g.terrain, &mut g.en);
    en.octopus.follow(&t.cam);
    let mut put = |i: usize, x: f32, y: f32| (t.movers[i].x, t.movers[i].y) = (x, y);
    for (i, s) in en.tentacles.iter().enumerate() {
        put(i, MOVERS[i].ox, MOVERS[i].oy + s.dy);
    }
    for (i, c) in en.crabs.iter().enumerate() {
        let p = curves::crab_platform(&c.anim);
        put(M_CRAB + i, c.x + p.0, c.y + p.1);
    }
    put(M_HEAD, en.octopus.x + rides::HEAD.0, en.octopus.y + rides::HEAD.1);
}

/// Apaga la LevelPlatform de `mover` (Destroy) y suelta al jugador (LevelPlatform.OnDestroy: player.parent = null).
fn destroy_platform(g: &mut ForestGame, mover: usize) {
    for (i, c) in COLLIDERS.iter().enumerate().filter(|(_, c)| c.mover as usize == mover && c.mover >= 0) {
        debug_assert!(c.platform);
        g.set_col_enabled(i as i16, false);
        if g.parent == i as i16 {
            g.parent = -1;
            g.local_par = -1;
        }
    }
}

/// FixedUpdate de los que caminan y choques entre cangrejos. Devuelve bits de los cangrejos que giraron.
fn fixed(g: &mut ForestGame, dt: f32) -> u8 {
    let (t, en) = (&g.terrain, &mut g.en);
    let mut turned = 0u8;
    for u in en.urchins.iter_mut() {
        if walker::fixed(u, t, dt) && util::cam_contains(&t.cam, (u.x, u.y), (100.0, 1000.0)) {
            en.sfx |= SFX_URCHIN_TURN;
        }
    }
    for (i, c) in en.crabs.iter_mut().enumerate() {
        turned |= (walker::fixed(c, t, dt) as u8) << i;
    }
    for i in 0..CRABS.len() - 1 {
        let touch = en.crabs[i].alive && en.crabs[i + 1].x - en.crabs[i].x < CRAB_TOUCH;
        if touch && en.crab_touch & (1 << i) == 0 {
            // OnCollision Enter -> prepare_turn_cr: ya estan a menos de 670 px
            walker::turn(&mut en.crabs[i]);
            walker::turn(&mut en.crabs[i + 1]);
            turned |= 3 << i;
        }
        en.crab_touch = en.crab_touch & !(1 << i) | (touch as u8) << i;
    }
    turned
}

fn animate(en: &mut Enemies, dt: f32) {
    en.clock += dt;
    en.urchins.iter_mut().chain(en.crabs.iter_mut()).for_each(|w| walker::animate(w, dt));
    if !en.level_started {
        for b in en.barnacles.iter_mut() {
            b.anim.step(&barnacle_anim::TABLE, dt);
        }
    }
}

/// FixedUpdate de los objetos (antes de la camara). En la pausa del parry no corre: update_frame vuelve antes.
pub fn update(state: &mut GameState, dt: f32) {
    let g = game(state);
    let turned = fixed(g, dt);
    let mut shake = false;
    for i in (0..CRABS.len()).filter(|i| turned & (1 << i) != 0) {
        let (cam, p) = (&g.terrain.cam, (g.en.crabs[i].x, g.en.crabs[i].y));
        shake |= util::cam_contains(cam, p, (100.0, 100.0));
        if util::cam_contains(cam, p, (1000.0, 1000.0)) {
            g.en.sfx |= SFX_CRAB_TURN;
        }
    }
    shots::step(&mut g.en.shots, &g.terrain.cam, dt);
    if shake {
        crate::vfx::trigger_shake(state, CRAB_SHAKE.0, CRAB_SHAKE.1);
    }
}

/// Lo que el ultimo FixedUpdate del cangrejo movio al jugador que lleva encima.
pub fn crab_drag(g: &ForestGame) -> f32 {
    let m = if g.parent >= 0 { COLLIDERS[g.parent as usize].mover } else { -1 };
    let i = (m as usize).wrapping_sub(M_CRAB);
    if i < CRABS.len() { g.en.crabs[i].dx } else { 0.0 }
}

/// Update y corrutinas de los objetos, con la camara de este cuadro, y despues sus Animator.
pub fn coroutines(state: &mut GameState, dt: f32) {
    let pc = player_center(state);
    let px = state.x;
    let fight = state.intro_state == INTRO_STATE_FIGHT;
    let alive = state.hp > 0;
    let g = game(state);
    // LevelPlatform.AddChild sobre un tentaculo
    let stepped = if g.parent >= 0 { COLLIDERS[g.parent as usize].mover } else { -1 };
    for i in 0..N_TENTACLES {
        g.en.tentacles[i].step(stepped == i as i8, dt);
        if g.en.tentacles[i].gone {
            destroy_platform(g, i);
        }
    }
    let (t, en) = (&mut g.terrain, &mut g.en);
    if fight && !en.level_started {
        // Level.OnLevelStartEvent -> OnStart (_startDelay 0)
        en.level_started = true;
        en.barnacles.iter_mut().for_each(|b| barnacle::on_start(b, &mut en.rng));
        en.clam.on_start(&mut en.rng);
    }
    animate(en, dt);
    let rng = &mut en.rng;
    if en.level_started {
        for (b, &p) in en.barnacles.iter_mut().zip(BARNACLES.iter()) {
            if barnacle::update(b, p, pc, &mut en.shots, rng, dt) {
                en.sfx |= SFX_BARNACLE_ATTACK;
            }
        }
    }
    en.fish.iter_mut().for_each(|f| f.step(&t.cam, dt));
    en.stars.iter_mut().for_each(|s| s.step(&t.cam, dt));
    for k in en.krill.iter_mut() {
        if k.step(&t.cam, rng, dt) {
            en.sfx |= SFX_KRILL_JUMP;
        }
    }
    if !en.level_ended {
        for (s, d) in en.fish_sp.iter_mut().zip(FISH_SPAWNERS.iter()) {
            s.step(d, &mut en.fish, &t.cam, pc, dt);
        }
        en.krill_sp.step(&KRILL_SPAWNER, &mut en.krill, &t.cam, pc, dt);
        for (s, d) in en.star_sp.iter_mut().zip(STAR_SPAWNERS.iter()) {
            s.step(d, &mut en.stars, &t.cam, rng, dt);
        }
    }
    let ev = en.lobster.update(&t.cam, px, pc, &mut en.shots, dt);
    en.sfx |= lobster_sfx(ev);
    en.buoys.iter_mut().for_each(|b| b.step(dt));
    en.octo_shot.step(&t.cam, dt);
    let ev = en.octopus.update(&mut t.cam, &mut en.octo_shot, dt) | smash_icebergs(en);
    if ev & rides::EV_SHOOT_SFX != 0 {
        en.sfx |= SFX_OCTOPUS_SHOOT;
    }
    if ev & rides::EV_SQUISH != 0 {
        en.sfx |= SFX_OCTOPUS_SQUISH;
    }
    if en.clam.update(&t.cam, pc, &mut en.shots, &mut en.rng, dt) {
        en.sfx |= SFX_CLAM_ATTACK;
    }
    if en.octopus.phase == rides::O_GONE {
        destroy_platform(g, M_HEAD);
    }
    if !g.en.level_ended && (g.exit_state != super::game::EXIT_NONE || (alive && pc.0 > EXIT_X)) {
        level_end(g);
    }
}

fn lobster_sfx(ev: u8) -> u32 {
    [
        (lobster::EV_EMERGE, SFX_LOBSTER_EMERGE),
        (lobster::EV_SINK, SFX_LOBSTER_SINK),
        (lobster::EV_ATTACK, SFX_LOBSTER_ATTACK),
    ]
    .iter()
    .filter(|(b, _)| ev & b != 0)
    .fold(0, |a, (_, s)| a | s)
}

/// HarbourPlatformingLevelIceberg.OnCollision (bala del pulpo) y HarbourPlatformingLevelOctopus.OnCollision.
fn smash_icebergs(en: &mut Enemies) -> u8 {
    let mut ev = 0;
    for (i, ice) in ICEBERGS.iter().enumerate() {
        if en.icebergs & (1 << i) != 0 {
            continue;
        }
        if en.octo_shot.active && ice.hits_circle((en.octo_shot.x, en.octo_shot.y, shots::OCTO_R)) {
            en.octo_shot.active = false;
            en.icebergs |= 1 << i;
            en.sfx |= SFX_ICEBERG_SMASH;
        } else if en.octopus.body().is_some_and(|b| ice.hits_box(b)) {
            en.icebergs |= 1 << i;
            ev |= en.octopus.hit_iceberg();
        }
    }
    ev
}

/// OnLevelEnd: Die() en cada enemigo (Steam 234727 fila 5652: desaparecen todos y la almeja cae).
fn level_end(g: &mut ForestGame) {
    let en = &mut g.en;
    en.level_ended = true;
    en.barnacles.iter_mut().for_each(|b| b.alive = false);
    en.urchins.iter_mut().chain(en.crabs.iter_mut()).for_each(|w| w.alive = false);
    en.fish.iter_mut().for_each(|f| f.active = false);
    en.krill.iter_mut().for_each(|k| k.active = false);
    en.stars.iter_mut().for_each(|s| s.active = false);
    en.shots.iter_mut().for_each(|s| s.active = false);
    en.lobster.die();
    en.clam.die();
    for i in 0..CRABS.len() {
        destroy_platform(g, M_CRAB + i);
    }
}
