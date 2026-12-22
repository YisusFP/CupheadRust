//! Enemigos de Rugged Ridge, portados de MountainPlatformingLevel*.cs y calibrados con las trazas de Steam 3_2.
//! Orden de un tick: FixedUpdate y contactos (`fixed`), Update + corrutinas + Animator de cada enemigo, y despues de la
//! camara las corrutinas que la mandan (`after_camera`). El CyclopsBG que tira rocas esta apagado en la escena.
pub mod cyclops;
#[rustfmt::skip]
#[allow(clippy::excessive_precision)]
pub mod data;
mod debug;
pub mod dragon;
pub mod fan;
pub mod flamer;
pub mod ground;
mod hits;
pub mod miner;
pub mod mudman;
pub mod satyr;
pub mod types;
#[path = "../../forest/enemies/util.rs"]
#[rustfmt::skip]
#[allow(dead_code, clippy::too_many_arguments)]
pub mod util;
pub mod wall;

use self::data::*;
pub use self::debug::debug_shapes;
pub use self::hits::{apply_damage, circle_hits, hits_player, target_damageable, try_parry};
use super::camera::Cam;
use super::game::{EXIT_NONE, ForestGame, Terrain, game, game_ref, giant_knock_up, player_box, player_center};
use super::machines::{EV_END, EV_MOVE, EV_START};
use super::motor;
use super::scene_gen::{FIRST_GIANT, N_GIANT};
use crate::types::*;

/// Bits de `Enemies::sfx` (sonidos del cuadro; el nombre del AudioManager va al lado).
pub const SFX_MINER_SPAWN: u32 = 1; // castle_miner_spawn
pub const SFX_MINER_THROW: u32 = 1 << 1; // castle_miner_throw
pub const SFX_MINER_CATCH: u32 = 1 << 2; // castle_miner_catch_pick
pub const SFX_GENERIC_DEATH: u32 = 1 << 3; // castle_generic_death
pub const SFX_SATYR_SPAWN: u32 = 1 << 4; // castle_imp_spawn
pub const SFX_SATYR_LAND: u32 = 1 << 5; // castle_imp_land
pub const SFX_SATYR_DEATH: u32 = 1 << 6; // castle_generic_death_honk
pub const SFX_MUD_SPAWN: u32 = 1 << 7; // castle_mudman_small_spawn / large_spawn
pub const SFX_MUD_DEATH: u32 = 1 << 8; // castle_mudman_small_death
pub const SFX_MUD_BIG_DEATH: u32 = 1 << 9; // castle_mudman_large_death
pub const SFX_DRAGON_SPAWN: u32 = 1 << 10; // castle_dragon_spawn
pub const SFX_DRAGON_ATTACK: u32 = 1 << 11; // castle_dragon_attack
pub const SFX_DRAGON_DEATH: u32 = 1 << 12; // castle_dragon_death
pub const SFX_LION_ROAR: u32 = 1 << 13; // castle_rock_lion_roar
pub const SFX_LION_DEATH: u32 = 1 << 14; // castle_rock_lion_death
pub const SFX_WALL_SPAWN: u32 = 1 << 15; // castle_mountain_wall_spawn
pub const SFX_WALL_ATTACK: u32 = 1 << 16; // castle_mountain_wall_attack
pub const SFX_WALL_DEATH: u32 = 1 << 17; // castle_mountain_wall_death
pub const SFX_OIL_BOUNCE: u32 = 1 << 18; // castle_mountain_wall_oil_bounce
pub const SFX_CYCLOPS_STEP: u32 = 1 << 19; // castle_giant_rock_chase_footstep
pub const SFX_CYCLOPS_FALL: u32 = 1 << 20; // castle_giant_rock_chase_death
pub const SFX_LIFT_START: u32 = 1 << 21; // castle_lift_start
pub const SFX_LIFT_LOOP: u32 = 1 << 22; // castle_lift_loop (hasta SFX_LIFT_END)
pub const SFX_LIFT_END: u32 = 1 << 23; // castle_lift_end
pub const SFX_PLATFORM_BREAK: u32 = 1 << 24; // SmallExplosion_Only de MountainLevelGiantPlatform

#[derive(Clone, Copy)]
pub struct Enemies {
    pub sfx: u32,
    pub rng: u32,
    /// Segundos desde Level.OnLevelStartEvent (-1 = aun no).
    pub level_t: f32,
    /// Level.OnLevelEnd: cada enemigo hace Die().
    pub level_ended: bool,
    pub last_kind: u8,
    pub last_idx: u8,
    /// bit i = la plataforma i del ciclope se rompio en este cuadro.
    pub broken: u64,
    pub miners: [miner::Miner; MINERS.len()],
    pub picks: [miner::Pick; miner::PICKS],
    pub satyr_sp: [satyr::SatyrSpawner; SATYRS.len()],
    pub satyrs: [satyr::Satyr; satyr::SATYR_POOL],
    pub mud_sp: mudman::MudSpawner,
    pub muds: [mudman::Mudman; mudman::MUD_POOL],
    pub dragon_sp: dragon::DragonSpawner,
    pub dragons: [dragon::Dragon; dragon::DRAGONS],
    pub fires: [dragon::Fire; dragon::FIRES],
    pub flamers: [flamer::Flamer; FLAMERS.len()],
    pub fans: [fan::Fan; FANS.len()],
    pub walls: [wall::Wall; WALLS.len()],
    pub oils: [wall::Oil; wall::OILS],
    pub cyclops: cyclops::Cyclops,
}

/// Lo que ve un enemigo en su Update.
pub struct Ctx<'a> {
    pub rng: &'a mut u32,
    pub sfx: &'a mut u32,
    pub cam: &'a Cam,
    /// player.transform.position y player.center.
    pub feet: (f32, f32),
    pub center: (f32, f32),
}

pub fn init(seed: u32) -> Enemies {
    let mut rng = seed ^ 0x3000_0002;
    Enemies {
        sfx: 0,
        level_t: -1.0,
        level_ended: false,
        last_kind: 0,
        last_idx: 0,
        broken: 0,
        miners: miner::init(&mut rng),
        picks: Default::default(),
        satyr_sp: satyr::init(&mut rng),
        satyrs: Default::default(),
        mud_sp: Default::default(),
        muds: Default::default(),
        dragon_sp: dragon::init(&mut rng),
        dragons: Default::default(),
        fires: Default::default(),
        flamers: core::array::from_fn(flamer::init),
        fans: [fan::init(); FANS.len()],
        walls: [wall::init(); WALLS.len()],
        oils: Default::default(),
        cyclops: cyclops::init(),
        rng,
    }
}

/// PlatformingLevelGroundMovementEnemy.CalculateRender: se destruye al salir de camara (padding 100) o del nivel.
fn offscreen(active: &mut bool, entered: &mut bool, destroy: bool, p: (f32, f32), cam: &Cam) {
    use super::scene_gen::{LEVEL_BOTTOM, LEVEL_LEFT, LEVEL_RIGHT};
    *entered |= util::cam_contains(cam, p, (0.0, 0.0));
    if (*entered && destroy && !util::cam_contains(cam, p, (100.0, 100.0)))
        || p.0 < LEVEL_LEFT - 100.0
        || p.0 > LEVEL_RIGHT + 100.0
        || p.1 < LEVEL_BOTTOM - 100.0
    {
        *active = false;
    }
}

/// Avisos del elevador (machines::step_elevator).
pub fn elevator_event(state: &mut GameState, ev: u8) {
    if ev == 0 {
        return;
    }
    let en = &mut game(state).en;
    if ev & EV_START != 0 {
        en.sfx |= SFX_LIFT_START;
    }
    if ev & EV_MOVE != 0 {
        en.sfx |= SFX_LIFT_LOOP;
        mudman::start(&mut en.mud_sp, &mut en.rng);
    }
    if ev & EV_END != 0 {
        en.sfx |= SFX_LIFT_END;
    }
    if ev & EV_START != 0 {
        crate::vfx::trigger_shake(state, 10.0, 1.0);
    } else if ev & EV_END != 0 {
        crate::vfx::trigger_shake(state, 10.0, 0.5);
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    break_platforms(state);
    let pbox = player_box(state);
    let feet = (state.x, state.y);
    let center = player_center(state);
    let fight = state.intro_state == INTRO_STATE_FIGHT;
    let ForestGame { terrain: g, en } = game(state);
    fixed(g, en, pbox, dt);
    if en.level_t >= 0.0 {
        en.level_t += dt;
    } else if fight {
        en.level_t = 0.0;
    }
    let cam = g.cam;
    let Enemies { rng, sfx, .. } = en;
    let mut c = Ctx { rng, sfx, cam: &cam, feet, center };
    let moving = g.mach.moving;
    let scroll = g.scroll();
    for (i, m) in en.miners.iter_mut().enumerate() {
        miner::update(m, i, &mut en.picks, &mut c, dt);
    }
    for (i, s) in en.satyr_sp.iter_mut().enumerate() {
        satyr::spawner(s, i, &mut en.satyrs, &mut c, scroll, dt);
    }
    for e in en.satyrs.iter_mut().filter(|e| e.active) {
        satyr::update(e, &mut c, dt);
    }
    mudman::spawner(&mut en.mud_sp, &mut en.muds, moving, &mut c, dt);
    for m in en.muds.iter_mut().filter(|m| m.active) {
        mudman::update(m, moving, dt);
    }
    dragon::spawner(&mut en.dragon_sp, &mut en.dragons, moving, &mut c, dt);
    for d in en.dragons.iter_mut().filter(|d| d.active) {
        dragon::update(d, &mut en.dragon_sp, &mut en.fires, moving, &mut c, dt);
    }
    for f in en.fires.iter_mut().filter(|f| f.active) {
        dragon::fire_update(f, &c);
    }
    for (i, f) in en.flamers.iter_mut().enumerate() {
        flamer::update(f, i, c.rng, en.level_t, dt);
    }
    for (i, f) in en.fans.iter_mut().enumerate() {
        fan::update(f, i, &mut c, dt);
    }
    for o in en.oils.iter_mut().filter(|o| o.active) {
        wall::oil_update(o, &mut c, dt);
    }
    for (i, w) in en.walls.iter_mut().enumerate() {
        wall::update(w, i, &mut en.oils, g, &mut c, dt);
    }
    if g.exit_state != EXIT_NONE && !en.level_ended {
        level_end(en);
    }
}

/// FixedUpdate de cada enemigo y contactos de la fisica de este tick.
fn fixed(g: &mut Terrain, en: &mut Enemies, pbox: (f32, f32, f32, f32), dt: f32) {
    let scroll = g.scroll();
    let bodies: [_; WALLS.len()] = core::array::from_fn(|i| wall::body(&en.walls[i], i, scroll));
    for m in en.miners.iter_mut().filter(|m| m.alive()) {
        miner::fixed(m, g);
    }
    for p in en.picks.iter_mut().filter(|p| p.active) {
        miner::pick_fixed(p, dt);
    }
    for e in en.satyrs.iter_mut().filter(|e| e.active) {
        satyr::fixed(e, g, &bodies);
    }
    for m in en.muds.iter_mut().filter(|m| m.active) {
        mudman::fixed(m, g);
    }
    for f in en.fires.iter_mut().filter(|f| f.active) {
        dragon::fire_fixed(f, dt);
    }
    for (i, f) in en.flamers.iter_mut().enumerate().filter(|(_, f)| !f.off) {
        flamer::fixed(f, i);
    }
    for o in en.oils.iter_mut().filter(|o| o.active) {
        wall::oil_fixed(o, dt);
    }
    g.fan_force = en.fans.iter().enumerate().map(|(i, f)| fan::force(f, i, pbox)).sum();
}

/// MountainLevelGiantPlatform.OnCollisionEnemy(ciclope): explota y lanza al jugador que estaba encima.
fn break_platforms(state: &mut GameState) {
    let ForestGame { terrain: g, en } = game(state);
    en.broken = 0;
    if cyclops::bounds(&en.cyclops).is_none() {
        return;
    }
    let mut launched = false;
    for k in 0..N_GIANT {
        let i = (FIRST_GIANT + k) as i16;
        if !g.col_enabled(i) {
            continue;
        }
        let (c, dx, dy) = motor::collider(g, i);
        if cyclops::breaks(&en.cyclops, (c.cx + dx, c.cy + dy, c.hw, c.hh)) {
            g.set_col_enabled(i, false);
            en.broken |= 1 << k;
            en.sfx |= SFX_PLATFORM_BREAK;
            launched |= g.parent == i;
        }
    }
    if launched && state.hp > 0 {
        giant_knock_up(state);
    }
}

/// Corrutinas que mandan la camara: van despues de CupheadLevelCamera.Update.
pub fn after_camera(state: &mut GameState, dt: f32) {
    let px = player_center(state).0;
    let ForestGame { terrain: g, en } = game(state);
    if cyclops::update(&mut en.cyclops, &mut g.cam, px, &mut en.sfx, dt) {
        crate::vfx::trigger_shake(state, 10.0, 0.5);
    }
}

/// PlatformingLevelExit -> Level.OnLevelEnd: Die() de cada enemigo vivo (sin tocar pacifistRun).
fn level_end(en: &mut Enemies) {
    en.level_ended = true;
    for m in en.miners.iter_mut() {
        m.phase = miner::P_WAIT;
        m.wait = types::Delay::new(f32::MAX);
    }
    for e in en.satyrs.iter_mut() {
        e.active = false;
    }
    for m in en.muds.iter_mut() {
        m.active = false;
    }
    for d in en.dragons.iter_mut() {
        d.active = false;
    }
    for f in en.flamers.iter_mut() {
        flamer::deactivate(f);
    }
    for f in en.fans.iter_mut() {
        f.dead = true;
        f.fan_on = false;
    }
    for w in en.walls.iter_mut() {
        w.gone = true;
    }
}
