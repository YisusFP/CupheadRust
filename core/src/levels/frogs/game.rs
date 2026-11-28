// Union entre la simulacion de Ribby & Croaks (sim.rs) y el GameState del juego:
// golpes a los jefes, dano al jugador, parry, viento del abanico y K.O.
use super::consts::{FROGS_HP, SHORT_POS};
use super::morph::*;
use super::short::*;
use super::tall::*;
use super::sim::*;
use super::anim::*;
use super::hits::platforms_after_player;
use crate::types::*;

pub const FROGS_GROUND_Y: f32 = super::consts::GROUND_Y;
pub const FROGS_WORDS: usize = 440; // u64 reservados en GameState (FrogsGame debe caber)

// bits de FrogsGame.sfx (los lee plataform_pc via FrogsView)
pub const FSFX_FIREBALL: u32 = 1 << 0;
pub const FSFX_CLAP: u32 = 1 << 1;
pub const FSFX_FIREFLY: u32 = 1 << 2;
pub const FSFX_COIN: u32 = 1 << 3;
pub const FSFX_FAN: u32 = 1 << 4;
pub const FSFX_ROLL: u32 = 1 << 5;
pub const FSFX_MORPH: u32 = 1 << 6;
pub const FSFX_ARM_DOWN: u32 = 1 << 7;
pub const FSFX_SLOT_SPIN: u32 = 1 << 8;
pub const FSFX_SLOT_STOP: u32 = 1 << 9;
pub const FSFX_ATTACK: u32 = 1 << 10;
pub const FSFX_RAGE: u32 = 1 << 11;
pub const FSFX_FIREFLY_DIE: u32 = 1 << 12;
pub const FSFX_SWITCH: u32 = 1 << 13;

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
    pub ko_burst: u8,
    prev_short: u8,
    prev_tall: u8,
    /// plataforma de la tragamonedas donde esta parado el jugador (-1 = suelo) y su x al empezar el frame
    pub ride: i8,
    pub ride_x: f32,
    prev_shake: f32,
    intro_clock: f32,
    prev_morph: u8,
    prev_slots: bool,
    prev_counts: [u8; 4],
}

const _: () = assert!(core::mem::size_of::<FrogsGame>() <= FROGS_WORDS * 8);
const _: () = assert!(core::mem::align_of::<FrogsGame>() <= 8);

pub fn game(state: &mut GameState) -> &mut FrogsGame {
    unsafe { &mut *(state.frogs.as_mut_ptr() as *mut FrogsGame) }
}
pub fn game_ref(state: &GameState) -> &FrogsGame {
    unsafe { &*(state.frogs.as_ptr() as *const FrogsGame) }
}

pub fn init(state: &mut GameState) {
    let seed = state.rng;
    let sim = FrogsSim::new(seed);
    let hp = sim.hp;
    let g = FrogsGame {
        sim, sfx: 0, last_target: 0, last_idx: 0, short_anim_t: 0.0, tall_anim_t: 0.0, morph_anim_t: 0.0,
        fire_age: [0.0; MAX_FIREBALLS], clap_age: [0.0; MAX_CLAPS], firefly_age: [0.0; MAX_FIREFLIES],
        coin_age: [0.0; MAX_COINS], slot_age: [0.0; MAX_SLOT_BULLETS], ko_t: 0.0, ko_burst: 0,
        prev_short: 255, prev_tall: 255, ride: -1, ride_x: 0.0, prev_shake: 0.0, intro_clock: 0.0, prev_morph: 255, prev_slots: false, prev_counts: [0; 4],
    };
    unsafe { core::ptr::write(state.frogs.as_mut_ptr() as *mut FrogsGame, g) };
    state.enemy = Enemy {
        alive: true, x: SHORT_POS.0, y: SHORT_POS.1, half_w: 100.0, half_h: 160.0, hp, max_hp: hp,
        hit_flash: 0.0, anim_id: 0, anim_time: 0.0, shot_fired: false, burst_index: 0, phase: 0, beam_vx: 0.0, beam_vy: 0.0,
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
}

pub fn update(state: &mut GameState, dt: f32) {
    let (py, _, _) = player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);
    let px = state.x;
    let won = state.level_won;
    let alive_player = state.hp > 0;
    platforms_after_player(state);
    let g = game(state);
    g.sfx = 0;
    if !won {
        g.sim.step(dt, px, py);
        // sonidos por cambios de estado/animacion
        let c = [
            count(&g.sim.fireballs, |f| f.alive),
            count(&g.sim.claps, |f| f.alive),
            count(&g.sim.fireflies, |f| f.alive),
            count(&g.sim.morphed.coins, |f| f.alive),
        ];
        if c[0] > g.prev_counts[0] { g.sfx |= FSFX_FIREBALL; }
        if c[1] > g.prev_counts[1] { g.sfx |= FSFX_CLAP; }
        if c[2] > g.prev_counts[2] { g.sfx |= FSFX_FIREFLY; }
        if c[2] < g.prev_counts[2] { g.sfx |= FSFX_FIREFLY_DIE; }
        if c[3] > g.prev_counts[3] { g.sfx |= FSFX_COIN; }
        g.prev_counts = c;
        let (sa, ta, ma) = (g.sim.short.anim_seq, g.sim.tall.anim_seq, g.sim.morphed.anim);
        let (sa_id, ta_id) = (g.sim.short.anim, g.sim.tall.anim);
        if sa != g.prev_short {
            if sa_id == SA_RAGE_START { g.sfx |= FSFX_RAGE; }
            if sa_id == SA_ROLL_START || sa_id == SA_ROLLING_START { g.sfx |= FSFX_ROLL; }
        }
        if ta != g.prev_tall {
            if ta_id == TA_FAN_ATTACK { g.sfx |= FSFX_FAN; }
            if ta_id == TA_MORPH { g.sfx |= FSFX_MORPH; }
        }
        if ma != g.prev_morph {
            g.morph_anim_t = 0.0;
            if ma == MA_ARM_DOWN { g.sfx |= FSFX_ARM_DOWN; }
            if ma == MA_ATTACK { g.sfx |= FSFX_ATTACK; }
        }
        let spin = g.sim.morphed.slots_spinning;
        if spin && !g.prev_slots { g.sfx |= FSFX_SLOT_SPIN; }
        if !spin && g.prev_slots { g.sfx |= FSFX_SLOT_STOP; }
        g.prev_slots = spin;
        g.prev_short = sa;
        g.prev_tall = ta;
        g.prev_morph = ma;
    }
    g.short_anim_t = g.sim.short.anim_t;
    g.tall_anim_t = g.sim.tall.anim_t;
    g.morph_anim_t += dt;
    let (sim_ref, fa, ca, ffa, coa, sla) = (g.sim, &mut g.fire_age, &mut g.clap_age, &mut g.firefly_age, &mut g.coin_age, &mut g.slot_age);
    age(fa, |i| sim_ref.fireballs[i].alive, dt);
    age(ca, |i| sim_ref.claps[i].alive, dt);
    age(ffa, |i| sim_ref.fireflies[i].alive, dt);
    age(coa, |i| sim_ref.morphed.coins[i].alive, dt);
    age(sla, |i| sim_ref.morphed.bullets[i].alive, dt);
    let (hp, shake, force) = (g.sim.hp, g.sim.shake, g.sim.fan_force);
    let (once, prev_shake) = (g.sim.shake_once, g.prev_shake);
    g.sim.shake_once = 0.0;
    g.prev_shake = shake;
    let mx = g.sim.morphed;
    // viento del abanico sobre el jugador (LevelPlayerMotor.Force)
    if alive_player && !won && force != 0.0 {
        state.x = (state.x + force * dt).clamp(PLAYER_MIN_X, PLAYER_MAX_X);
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
        let ox = crate::levels::frogs::rand_range(&mut state.vfx_rng, -200.0, 200.0);
        let oy = crate::levels::frogs::rand_range(&mut state.vfx_rng, -150.0, 250.0);
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, MORPH_POS.0 - 180.0 + ox, MORPH_POS.1 + 330.0 + oy, 0.0, 0.0, 0.0, 0.0, 1);
        crate::vfx::trigger_shake(state, 10.0, 0.40);
        if first {
            state.sfx_flags |= SFX_BOSS_EXPLO;
        }
    }
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || state.hp < 0 {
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
        T_FIREFLY => g.sim.fireflies[i].damage(dmg),
        T_MORPHED => g.sim.damage_morphed(dmg),
        T_DEMON => g.sim.hit_demon_trigger(),
        _ => {}
    }
    let dead = g.sim.hp <= 0.0;
    if dead {
        g.sim.hp = 0.0;
        g.sim.morphed.damageable = false;
        state.enemy.hp = 0.0;
        state.level_won = true;
        state.is_shooting = false;
        state.sfx_flags |= SFX_KNOCKOUT;
    }
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && state.intro_state == INTRO_STATE_FIGHT
}

pub fn on_player_death_progress(state: &GameState) -> f32 {
    ((FROGS_HP - state.enemy.hp) / FROGS_HP).clamp(0.0, 1.0)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn frogs_game_fits_reserved_space() {
        let n = core::mem::size_of::<FrogsGame>();
        assert!(n <= FROGS_WORDS * 8, "FrogsGame ocupa {} bytes", n);
        std::println!("FrogsGame = {} bytes", n);
    }
}
