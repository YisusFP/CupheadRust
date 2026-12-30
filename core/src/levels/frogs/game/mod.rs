// Union entre la simulacion de Ribby & Croaks (sim.rs) y el GameState del juego:
// golpes a los jefes, dano al jugador, parry, viento del abanico y K.O.
use super::anim::*;
use super::consts::{SHORT_POS, State};
use super::hits::platforms_after_player;
use super::morph::*;
use super::sim::*;
use crate::levels::hit_pause;
use crate::types::*;

pub const FROGS_GROUND_Y: f32 = super::consts::GROUND_Y;
pub const FROGS_WORDS: usize = crate::levels::LEVEL_WORDS; // u64 reservados en GameState (FrogsGame debe caber)

pub use super::sfx::*;

pub const T_NONE: u8 = 0;
pub const T_SHORT: u8 = 1;
pub const T_TALL: u8 = 2;
pub const T_FIREFLY: u8 = 3;
pub const T_MORPHED: u8 = 4;
pub const T_DEMON: u8 = 5;

#[derive(Clone, Copy)]
pub struct FrogsGame {
    pub sim: FrogsSim,
    pub sfx: u32,
    pub loops: u32,
    /// eventos pendientes de un golpe fuera de update (muerte)
    pub pend: u32,
    /// bucles que siguen sonando tras la muerte
    pub dead_loops: u32,
    pub sp: Prev,
    pub last_target: u8,
    pub last_idx: u8,
    pub short_anim_t: f32,
    pub tall_anim_t: f32,
    pub morph_anim_t: f32,
    pub fire_age: [f32; MAX_FIREBALLS],
    pub clap_age: [f32; MAX_CLAPS],
    pub firefly_age: [f32; MAX_FIREFLIES],
    pub coin_age: [f32; MAX_COINS],
    pub slot_age: [f32; MAX_SLOT_BULLETS],
    pub ko_t: f32,
    /// segundos desde OnBossDeath (clip Death de las ranas en Simple)
    pub dead_t: f32,
    pub ko_burst: u8,
    /// plataforma de la tragamonedas donde esta parado el jugador (-1 = suelo) y su x al empezar el frame
    pub ride: i8,
    pub ride_x: f32,
    pub ride_top: f32,
    /// lo que el arrastre de la plataforma lo empujo mas alla de la pared en este cuadro
    pub wall_overshoot: f32,
    prev_shake: f32,
    intro_clock: f32,
    seed: u32, // semilla de FrogsSim (apply_difficulty la rehace con el mismo RNG)
}

const _: () = assert!(core::mem::size_of::<FrogsGame>() <= FROGS_WORDS * 8);
const _: () = assert!(core::mem::align_of::<FrogsGame>() <= 8);

pub fn game(state: &mut GameState) -> &mut FrogsGame {
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut FrogsGame) }
}
pub fn game_ref(state: &GameState) -> &FrogsGame {
    unsafe { &*(state.level_data.as_ptr() as *const FrogsGame) }
}

pub fn init(state: &mut GameState) {
    let seed = state.rng;
    let sim = FrogsSim::new(seed);
    let hp = sim.hp;
    let g = FrogsGame {
        sim,
        sfx: 0,
        loops: 0,
        pend: 0,
        dead_loops: 0,
        sp: Prev::new(),
        last_target: 0,
        last_idx: 0,
        short_anim_t: 0.0,
        tall_anim_t: 0.0,
        morph_anim_t: 0.0,
        fire_age: [0.0; MAX_FIREBALLS],
        clap_age: [0.0; MAX_CLAPS],
        firefly_age: [0.0; MAX_FIREFLIES],
        coin_age: [0.0; MAX_COINS],
        slot_age: [0.0; MAX_SLOT_BULLETS],
        ko_t: 0.0,
        dead_t: 0.0,
        ko_burst: 0,
        ride: -1,
        ride_x: 0.0,
        ride_top: 0.0,
        wall_overshoot: 0.0,
        prev_shake: 0.0,
        intro_clock: 0.0,
        seed,
    };
    unsafe { core::ptr::write(state.level_data.as_mut_ptr() as *mut FrogsGame, g) };
    state.enemy = Enemy {
        alive: true,
        x: SHORT_POS.0,
        y: SHORT_POS.1,
        half_w: 100.0,
        half_h: 160.0,
        hp,
        max_hp: hp,
        hit_flash: 0.0,
        anim_id: 0,
        anim_time: 0.0,
        shot_fired: false,
        flash_again: false,
        burst_index: 0,
        phase: 0,
        beam_vx: 0.0,
        beam_vy: 0.0,
    };
}

fn age(ages: &mut [f32], alive: impl Fn(usize) -> bool, dt: f32) {
    for (i, a) in ages.iter_mut().enumerate() {
        *a = if alive(i) { *a + dt } else { 0.0 };
    }
}

fn count<T>(items: &[T], alive: impl Fn(&T) -> bool) -> u8 {
    items.iter().filter(|x| alive(x)).count() as u8
}

/// Level.startBattle_cr dispara OnIntroEvent 0.25 s despues del intro de Cuphead (t = 0.65 s):
/// la rana alta hace Play("Intro") en ese momento y la baja espera 1 s mas (intro_cr).
pub const INTRO_EVENT_T: f32 = 0.9;

/// Durante las tarjetas READY?/WALLOP! y la aparicion: corre el intro de las ranas.
pub fn update_intro(state: &mut GameState, dt: f32) {
    if state.intro_state == INTRO_STATE_SPAWN {
        // Level.Started (el jugador ya se mueve): OnLevelStart -> StartState(Main) y las ranas reciben dano.
        // Steam 232809: primer golpe en f17 y Rage al terminar la primera vuelta de Idle tras el intro.
        update(state, dt);
        return;
    }
    let g = game(state);
    let c0 = g.intro_clock;
    g.intro_clock += dt;
    let c = g.intro_clock;
    g.sim.short.anim_t += dt;
    g.sim.tall.anim_t += dt;
    if c0 < INTRO_EVENT_T && c >= INTRO_EVENT_T {
        g.sim.tall.set_anim(TA_INTRO);
    }
    if c0 < INTRO_EVENT_T + 1.0 && c >= INTRO_EVENT_T + 1.0 {
        g.sim.short.set_anim(SA_INTRO_START);
    }
    g.short_anim_t = g.sim.short.anim_t;
    g.tall_anim_t = g.sim.tall.anim_t;
    let (one, lp) = derive(&g.sim, &mut g.sp);
    g.sfx = one;
    g.loops = lp;
}

/// Corre `frames` cuadros de 1/60 s de las tarjetas READY?/WALLOP! (arnes: las trazas empiezan en Level.Started).
pub fn preroll_intro(state: &mut GameState, frames: u32) {
    for _ in 0..frames {
        update_intro(state, 1.0 / 60.0);
    }
}

/// Los avisos de sonido duran un solo game_update, tambien si el motor esta en pausa.
pub fn clear_sfx(state: &mut GameState) {
    game(state).sfx = 0;
}

pub fn update(state: &mut GameState, dt: f32) {
    let (py, _, _) = player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);
    let px = state.x;
    let won = state.level_won;
    let alive_player = state.hp > 0;
    platforms_after_player(state);
    let g = game(state);
    g.sfx = core::mem::take(&mut g.pend);
    g.loops = 0;
    if !won {
        g.sim.step(dt, px, py);
        if g.sim.morphed.anim != g.sp.morph_anim {
            g.morph_anim_t = 0.0;
        }
        let (one, lp) = derive(&g.sim, &mut g.sp);
        g.sfx |= one;
        g.loops = lp;
    }
    let step_fx = !won || g.dead_t > 0.0;
    if won {
        // En el cuadro exacto del K.O. (dead_t == 0), el jugador si cae pero las balas aun no avanzan
        // (Steam frogs 232809 f5658, 181624 f5158, 181003 f4870/f4910).
        if g.dead_t > 0.0 {
            g.sim.morphed.step_projectiles(dt, px);
        }
        g.dead_t += dt;
    }
    g.loops |= g.dead_loops;
    g.sim.flash.step();
    g.short_anim_t = g.sim.short.anim_t;
    g.tall_anim_t = g.sim.tall.anim_t;
    if step_fx {
        g.morph_anim_t += if hit_pause::step(&mut g.sim.held[2]) { 0.0 } else { dt };
        let (sim_ref, fa, ca, ffa, coa, sla) =
            (g.sim, &mut g.fire_age, &mut g.clap_age, &mut g.firefly_age, &mut g.coin_age, &mut g.slot_age);
        age(fa, |i| sim_ref.fireballs[i].alive, dt);
        age(ca, |i| sim_ref.claps[i].alive, dt);
        age(ffa, |i| sim_ref.fireflies[i].alive, dt);
        age(coa, |i| sim_ref.morphed.coins[i].alive, dt);
        age(sla, |i| sim_ref.morphed.bullets[i].alive, dt);
    }
    let (hp, shake, force) = (g.sim.hp, g.sim.shake, g.sim.fan_force);
    let (once, prev_shake) = (g.sim.shake_once, g.prev_shake);
    g.sim.shake_once = 0.0;
    g.prev_shake = shake;
    let mx = g.sim.morphed;
    // viento del abanico sobre el jugador (LevelPlayerMotor.Move: las fuerzas solo cuentan con superManager en
    // Ready y fuera de HitManager.Hit; Steam 232809 f2065: durante el EX el viento no lo mueve)
    let motor_free = state.ex_timer <= 0.0 && state.hit_stun_timer <= 0.0;
    if alive_player && !won && force != 0.0 && motor_free {
        state.x = (state.x + force * dt).clamp(super::consts::PLAYER_MIN, super::consts::PLAYER_MAX);
    }
    state.enemy.hp = hp.max(0.0);
    state.enemy.x = if mx.active { MORPH_POS.0 } else { SHORT_POS.0 };
    state.enemy.y = if mx.active { MORPH_POS.1 } else { SHORT_POS.1 };
    // StartShake mantiene el temblor; EndShake(0.5) lo apaga en medio segundo; Shake(x, 0.6) es un golpe
    if shake > 0.0 {
        crate::vfx::trigger_shake(state, shake, 0.05);
    } else if prev_shake > 0.0 {
        crate::vfx::trigger_shake(state, prev_shake, 0.5);
    }
    if once > 0.0 {
        crate::vfx::trigger_shake(state, once, 0.6);
    }
    if won {
        knockout(state, dt);
    }
}

fn knockout(state: &mut GameState, dt: f32) {
    let g = game(state);
    g.ko_t += dt;
    if g.ko_burst < 9 && g.ko_t >= 0.30 {
        g.ko_t -= 0.30;
        g.ko_burst += 1;
        let first = g.ko_burst == 1;
        let morphed = g.sim.morphed.active;
        let ox = crate::levels::frogs::rand_range(&mut state.vfx_rng, -200.0, 200.0);
        let oy = crate::levels::frogs::rand_range(&mut state.vfx_rng, -150.0, 250.0);
        let (bx, by) = if morphed {
            (MORPH_POS.0 - 180.0 + ox, MORPH_POS.1 + 330.0 + oy)
        } else {
            (SHORT_POS.0 + 40.0 + ox, SHORT_POS.1 + 140.0 + oy)
        };
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
        crate::vfx::trigger_shake(state, 10.0, 0.40);
        if first {
            state.sfx_flags |= SFX_BOSS_EXPLO;
        }
    }
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || state.hp <= 0 {
        return;
    }
    let (t, i) = {
        let g = game_ref(state);
        (g.last_target, g.last_idx as usize)
    };
    let g = game(state);
    match t {
        T_SHORT => g.sim.damage_short(dmg),
        T_TALL => g.sim.damage_tall(dmg),
        T_FIREFLY => g.sim.damage_firefly(i, dmg),
        T_MORPHED => g.sim.damage_morphed(dmg),
        T_DEMON => g.sim.hit_demon_trigger(),
        _ => {}
    }
    if let Some(k) = [T_SHORT, T_TALL, T_MORPHED].iter().position(|&k| k == t) {
        let mut held = game_ref(state).sim.held[k];
        hit_pause::hit(state, &mut held, dmg);
        game(state).sim.held[k] = held;
    }
    let g = game(state);
    if g.sim.hp <= 0.0 {
        if super::assist::trace_assist() {
            g.sim.hp = f32::MIN_POSITIVE; // el K.O. llega con el boss_hp = 0 de la traza
            return;
        }
        boss_death(state);
    }
}

/// Vida del jefe impuesta desde fuera (arnes Golden Master: boss_hp de Steam al empezar el cuadro).
pub fn set_boss_hp(state: &mut GameState, hp: f32) {
    if state.level_won {
        return;
    }
    game(state).sim.hp = hp;
    state.enemy.hp = hp.max(0.0);
    if hp <= 0.0 {
        boss_death(state);
    }
}

/// properties.OnBossDeath: KO y sonidos de muerte de las ranas (y de la maquina si ya esta abierta).
fn boss_death(state: &mut GameState) {
    let g = game(state);
    g.sim.hp = 0.0;
    let m = g.sim.morphed.active;
    if m {
        // frogs::update no vuelve a correr sim.step tras level_won: hay que pasar la maquina a Death aqui.
        g.sim.morphed.die();
        g.sp.morph_anim = MA_DEATH;
        g.morph_anim_t = 0.0;
    } else {
        g.sim.morphed.damageable = false;
    }
    // OnBossDeath suscritos (la baja se va al final de morphRoll_cr, la alta en OnMorphAnimationComplete). Sus
    // StopAllCoroutines matan los Stop de ragefist/rolling/fan/spin/platform: siguen (Steam 232649, 232809).
    let short_on = !m && !(g.sim.state == State::Morph && g.sim.short.hidden);
    g.pend |= if short_on { FSFX_SHORT_DEATH } else { 0 } | if m { 0 } else { FSFX_TALL_DEATH };
    g.dead_loops = if short_on { FLOOP_SHORT_DEATH } else { 0 } | if m { FLOOP_MORPH_DEATH } else { 0 };
    g.dead_loops |= g.loops & !FLOOP_FLAME;
    state.enemy.hp = 0.0;
    state.level_won = true;
    state.is_shooting = false;
    state.sfx_flags |= SFX_KNOCKOUT;
}

/// `game_set_difficulty` (todavia en el intro): rehace la simulacion con LevelProperties.Frogs.GetMode(mode).
/// Conserva la pose de intro de las ranas. En Regular el estado queda identico al de `init`.
pub fn apply_difficulty(state: &mut GameState) {
    let d = state.difficulty;
    let g = game(state);
    let old = g.sim;
    let mut sim = FrogsSim::new_mode(g.seed, d);
    sim.short = old.short;
    sim.tall = old.tall;
    sim.time = old.time;
    g.sim = sim;
    let hp = sim.hp;
    state.enemy.hp = hp;
    state.enemy.max_hp = hp;
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && (state.intro_state == INTRO_STATE_FIGHT || state.intro_state == INTRO_STATE_SPAWN)
}

/// DamageReceiver.enabled del ultimo objetivo tocado (la maquina cerrada no recibe golpes ni carga cartas).
pub fn target_damageable(state: &GameState) -> bool {
    let g = game_ref(state);
    g.last_target != T_MORPHED || g.sim.morphed.damageable
}

/// CupheadLevelCamera.UpdateModeRelative: Level.bounds +-640 y camara con limites +-680 (se mueve +-40).
pub fn camera_target(state: &GameState) -> f32 {
    (state.x / super::consts::RIGHT).clamp(-1.0, 1.0) * 40.0
}

pub fn on_player_death_progress(state: &GameState) -> f32 {
    let max = game_ref(state).sim.props().hp;
    ((max - state.enemy.hp) / max).clamp(0.0, 1.0)
}

#[cfg(test)]
mod tests;
