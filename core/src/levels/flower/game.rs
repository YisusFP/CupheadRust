//! Union entre FlowerSim y el GameState: ciclo del cuadro, dano a la flor, K.O. y camara.
use super::anim_man_gen as am;
use super::consts::*;
use super::hits::*;
use super::plants::{CHOMP_DEATH, VENUS_DEATH};
use super::sim::*;
use crate::types::*;

pub const FLOWER_WORDS: usize = crate::levels::LEVEL_WORDS;

#[derive(Clone, Copy)]
pub struct FlowerGame {
    pub sim: FlowerSim,
    pub sfx: u32,
    pub ride: i8,
    /// PlatformManager.ignoredPlatforms: plataforma de la que se bajo (-1: ninguna) y lo que falta de ignorePlatform_cr.
    pub ignore_plat: i8,
    pub ignore_t: f32,
    pub last_target: u8,
    pub last_idx: u8,
    pub started: bool,
    pub ko_t: f32,
    pub ko_burst: u8,
    pub intro_clock: f32,
    pub prev_shake: f32,
}

const _: () = assert!(core::mem::size_of::<FlowerGame>() <= FLOWER_WORDS * 8);
const _: () = assert!(core::mem::align_of::<FlowerGame>() <= 8);

pub fn game(state: &mut GameState) -> &mut FlowerGame {
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut FlowerGame) }
}
pub fn game_ref(state: &GameState) -> &FlowerGame {
    unsafe { &*(state.level_data.as_ptr() as *const FlowerGame) }
}

pub fn init(state: &mut GameState) {
    let g = FlowerGame {
        sim: FlowerSim::new(state.rng),
        sfx: 0,
        ride: -1,
        ignore_plat: -1,
        ignore_t: 0.0,
        last_target: 0,
        last_idx: 0,
        started: false,
        ko_t: 0.0,
        ko_burst: 0,
        intro_clock: 0.0,
        prev_shake: 0.0,
    };
    unsafe { core::ptr::write(state.level_data.as_mut_ptr() as *mut FlowerGame, g) };
    state.enemy = Enemy {
        alive: true,
        x: FLOWER_POS.0,
        y: FLOWER_POS.1,
        half_w: 100.0,
        half_h: 160.0,
        hp: max_hp(crate::types::DIFF_NORMAL),
        max_hp: max_hp(crate::types::DIFF_NORMAL),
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

/// Level.startBattle_cr dispara OnIntroEvent 0.25 s despues del intro de Cuphead.
pub const INTRO_EVENT_T: f32 = 0.9;

/// LevelPlayerMotor.Properties.platformIgnoreTime.
const PLATFORM_IGNORE_TIME: f32 = 1.0;

pub fn ignore_current_platform(state: &mut GameState) {
    let g = game(state);
    g.ignore_plat = g.ride;
    g.ignore_t = PLATFORM_IGNORE_TIME;
    g.ride = -1;
}

/// LevelPlayerMotor.OnParryComplete -> platformManager.ResetAll (Steam 183935: baja en f544, parry en f553 y en f591 ya
/// la pisa otra vez).
pub fn forget_ignored_platform(state: &mut GameState) {
    game(state).ignore_plat = -1;
}

/// Avanza las plataformas `frames` cuadros antes de la traza (tiempo entre `Start()` y `Level.Started`).
#[cfg(test)]
pub fn preroll_plats(state: &mut GameState, frames: u32, dt: f32) {
    let g = game(state);
    g.sim.plats = super::plats::init();
    for _ in 0..frames {
        super::plats::step(&mut g.sim.plats, -1, dt);
    }
}

/// Corre la intro de la flor durante las tarjetas (como las ranas): la traza de Steam empieza en
/// Level.Started, con Cagney ya en man_idle.
pub fn preroll_intro(state: &mut GameState, frames: u32) {
    for _ in 0..frames {
        update_intro(state, 1.0 / 60.0);
    }
}

pub fn update_intro(state: &mut GameState, dt: f32) {
    if state.intro_state == crate::types::INTRO_STATE_SPAWN {
        platforms_after_player(state);
    }
    let ride = if state.intro_state == crate::types::INTRO_STATE_SPAWN { game(state).ride } else { -1 };
    let g = game(state);
    let c0 = g.intro_clock;
    g.intro_clock += dt;
    if c0 < INTRO_EVENT_T && g.intro_clock >= INTRO_EVENT_T {
        g.sim.intro_event();
    }
    g.sim.step_intro(dt, ride);
    g.sfx = g.sim.ev as u32;
}

/// Los avisos de sonido duran un solo game_update, tambien si el motor esta en pausa.
pub fn clear_sfx(state: &mut GameState) {
    game(state).sfx = 0;
}

pub fn update(state: &mut GameState, dt: f32) {
    let (py, _, _) = player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);
    let px = state.x;
    let feet_y = state.y;
    let won = state.level_won;
    crate::levels::hit_flash::fade(&mut state.enemy, dt);
    platforms_after_player(state);
    let g = game(state);
    g.ignore_t -= dt;
    if g.ignore_t <= 0.0 {
        g.ignore_plat = -1;
    }
    if !g.started {
        g.started = true;
        g.sim.start_fight();
    }
    let ride = g.ride;
    g.sim.step(dt, px, py, feet_y, ride);
    g.sfx = g.sim.ev as u32 | g.sim.sfx << 24;
    let hp = g.sim.hp;
    let shake = core::mem::take(&mut g.sim.shake);
    state.enemy.hp = hp.max(0.0);
    if shake > 0.0 {
        crate::vfx::trigger_shake(state, shake, 0.4);
    }
    if hp <= 0.0 && !won && !trace_owns_hp() {
        kill(state);
    }
    if state.level_won {
        knockout(state, dt);
    }
}

fn kill(state: &mut GameState) {
    let g = game(state);
    g.sim.dead = true;
    g.sim.dir_on = false;
    g.sim.timers.clear();
    for s in g.sim.seeds.iter_mut() {
        s.alive = false;
    }
    for b in g.sim.buls.iter_mut() {
        b.alive = false;
    }
    for v in g.sim.venus.iter_mut().filter(|v| v.alive && v.dying <= 0.0) {
        v.dying = VENUS_DEATH;
    }
    for c in g.sim.chomps.iter_mut().filter(|c| c.alive && c.dying <= 0.0) {
        c.dying = CHOMP_DEATH;
    }
    if g.sim.mini.alive && !g.sim.mini.dead {
        g.sim.kill_mini();
    }
    g.sim.man.set_trigger(if g.sim.mode == crate::types::DIFF_EASY {
        am::P_PHASEONEDEATH
    } else {
        am::P_PHASETWODEATH
    });
    state.enemy.hp = 0.0;
    state.level_won = true;
    state.is_shooting = false;
    state.sfx_flags |= SFX_KNOCKOUT;
}

fn knockout(state: &mut GameState, dt: f32) {
    let g = game(state);
    g.ko_t += dt;
    if g.ko_burst < 9 && g.ko_t >= 0.30 {
        g.ko_t -= 0.30;
        g.ko_burst += 1;
        let first = g.ko_burst == 1;
        let ox = crate::levels::common::rand_range(&mut state.vfx_rng, -150.0, 150.0);
        let oy = crate::levels::common::rand_range(&mut state.vfx_rng, -150.0, 150.0);
        crate::vfx::spawn_vfx(
            state,
            VFX_BOSS_EXPLO,
            0,
            FLOWER_POS.0 + 40.0 + ox,
            FLOWER_POS.1 + 350.0 + oy,
            0.0,
            0.0,
            0.0,
            0.0,
            1,
        );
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
    let s = &mut game(state).sim;
    match t {
        // Replay asistido: la vida del cuerpo la pone la traza; un golpe propio de Rust (bala que en Steam no dio)
        // adelantaria el cambio de estado por vida (221244 f2160: Steam sigue en 598.99/1300 > 0.46 hasta f2311).
        T_BODY if trace_owns_hp() => {}
        T_BODY => s.hp -= dmg,
        T_VENUS => {
            s.venus[i].hp -= dmg;
            if s.venus[i].hp <= 0.0 && s.venus[i].dying <= 0.0 {
                s.venus[i].dying = VENUS_DEATH;
            }
        }
        T_CHOMP => {
            s.chomps[i].hp -= dmg;
            if s.chomps[i].hp <= 0.0 && s.chomps[i].dying <= 0.0 {
                s.chomps[i].dying = CHOMP_DEATH;
            }
        }
        T_MINI => {
            s.mini.hp -= dmg;
            if s.mini.hp <= 0.0 && !s.mini.dead {
                s.kill_mini();
            }
        }
        _ => {}
    }
    if t == T_BODY {
        let mut held = s.held;
        crate::levels::hit_pause::hit(state, &mut held, dmg);
        game(state).sim.held = held;
    }
    let s = &mut game(state).sim;
    if s.hp <= 0.0 && !trace_owns_hp() {
        s.hp = 0.0;
        kill(state);
    }
}

#[cfg(test)]
std::thread_local! {
    /// Replay asistido con check_boss=0: la vida del jefe la manda la traza (tambien su muerte).
    pub static TRACE_HP_ASSIST: core::cell::Cell<bool> = const { core::cell::Cell::new(false) };
}

fn trace_owns_hp() -> bool {
    #[cfg(test)]
    if TRACE_HP_ASSIST.with(|c| c.get()) {
        return true;
    }
    false
}

/// Replay asistido (trazas con check_boss=0): la vida del jefe se toma de Steam, como en las ranas.
#[cfg(test)]
pub fn set_boss_hp(state: &mut GameState, hp: f32) {
    TRACE_HP_ASSIST.with(|c| c.set(true));
    if state.level_won {
        return;
    }
    game(state).sim.hp = hp;
    state.enemy.hp = hp.max(0.0);
    if hp <= 0.0 {
        kill(state);
    }
}

/// Replay asistido: altura real de la plataforma `i` (orden PLAT_X: B, C, A) leida de `_av.jsonl`.
#[cfg(test)]
pub fn sync_plat_y(state: &mut GameState, i: usize, y: f32, dt: f32) {
    super::plats::sync_y(&mut game(state).sim.plats[i], y, dt);
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && state.intro_state == INTRO_STATE_FIGHT
}

pub fn death_progress(state: &GameState) -> f32 {
    let hp = state.enemy.max_hp.max(1.0);
    ((hp - state.enemy.hp) / hp).clamp(0.0, 1.0)
}

/// Level.mode elegido (game_set_difficulty corre despues de init): vida y estados de GetMode(mode).
pub fn apply_difficulty(state: &mut GameState) {
    let d = state.difficulty;
    // misma semilla que game_init_flower (FlowerSim::new(state.rng)): game_set_difficulty corre justo despues
    let seed = state.rng;
    let g = game(state);
    let old = g.sim;
    let mut sim = FlowerSim::new_mode(seed, d);
    // conserva lo que ya corrio (plataformas, animadores de la intro, reloj)
    sim.plats = old.plats;
    sim.man = old.man;
    sim.vine = old.vine;
    sim.twinkle = old.twinkle;
    g.sim = sim;
    let hp = g.sim.hp;
    state.enemy.hp = hp;
    state.enemy.max_hp = hp;
}

/// Camara Relative: x = lerp(-80, 30, porcentaje del jugador dentro de la arena).
pub fn camera_target(state: &GameState) -> f32 {
    let pct = ((state.x - LEFT) / WIDTH).clamp(0.0, 1.0);
    CAM_MIN + (CAM_MAX - CAM_MIN) * pct
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn flower_game_fits_reserved_space() {
        let n = core::mem::size_of::<FlowerGame>();
        assert!(n <= FLOWER_WORDS * 8, "FlowerGame ocupa {} bytes", n);
        std::println!("FlowerGame = {} bytes", n);
    }

    #[test]
    fn bottom_laser_outro_disables_only_the_body_collider() {
        let mut state = core::mem::MaybeUninit::<GameState>::uninit();
        crate::game_init_flower(state.as_mut_ptr(), 3);
        let mut state = unsafe { state.assume_init() };
        let man = &mut game(&mut state).sim.man;
        man.play(am::S_BOTTOMLASERATTACKEND);
        man.t = 6.0 / 60.0;
        assert!(body_circle(&game_ref(&state).sim).is_some());
        game(&mut state).sim.man.t = 7.0 / 60.0;
        assert!(body_circle(&game_ref(&state).sim).is_none());

        game(&mut state).sim.man.t = 8.0 / 60.0;
        let (x, y) = (238.5, -76.3);
        assert!(!circle_hits(&mut state, x, y, 1.0));
        assert!(!hits_player(&mut state, x, y, 1.0, 1.0));
        let (x, y, _, _) = adr_box(&game_ref(&state).sim);
        assert!(circle_hits(&mut state, x, y, 1.0));

        let mut shapes = [[0.0; 6]; 16];
        let count = super::super::debug::shapes(&state, &mut shapes);
        assert!(shapes[..count].iter().all(|shape| shape[0] != 0.0 && shape[0] != 3.0));

        game(&mut state).sim.man.t = 10.0 / 60.0;
        let (x, y, _) = body_circle(&game_ref(&state).sim).unwrap();
        assert!(circle_hits(&mut state, x, y, 1.0));
        assert!(hits_player(&mut state, x, y, 1.0, 1.0));
    }
}
