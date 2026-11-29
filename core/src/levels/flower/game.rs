//! Union entre FlowerSim y el GameState: ciclo del cuadro, dano a la flor, K.O. y camara.
use super::anim_man_gen as am;
use super::consts::*;
use super::hits::*;
use super::props_gen::HP;
use super::sim::*;
use crate::types::*;

pub const FLOWER_WORDS: usize = crate::levels::LEVEL_WORDS;

#[derive(Clone, Copy)]
pub struct FlowerGame {
    pub sim: FlowerSim,
    pub sfx: u32,
    pub ride: i8,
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
        hp: HP as f32,
        max_hp: HP as f32,
        hit_flash: 0.0,
        anim_id: 0,
        anim_time: 0.0,
        shot_fired: false,
        burst_index: 0,
        phase: 0,
        beam_vx: 0.0,
        beam_vy: 0.0,
    };
}

/// Level.startBattle_cr dispara OnIntroEvent 0.25 s despues del intro de Cuphead.
pub const INTRO_EVENT_T: f32 = 0.9;

pub fn update_intro(state: &mut GameState, dt: f32) {
    let g = game(state);
    let c0 = g.intro_clock;
    g.intro_clock += dt;
    if c0 < INTRO_EVENT_T && g.intro_clock >= INTRO_EVENT_T {
        g.sim.intro_event();
    }
    g.sim.step_intro(dt);
    g.sfx = g.sim.ev as u32;
}

pub fn update(state: &mut GameState, dt: f32) {
    let (py, _, _) = player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);
    let px = state.x;
    let won = state.level_won;
    state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
    platforms_after_player(state);
    let g = game(state);
    if !g.started {
        g.started = true;
        g.sim.start_fight();
    }
    let ride = g.ride;
    g.sim.step(dt, px, py, ride);
    g.sfx = g.sim.ev as u32 | g.sim.sfx << 24;
    let hp = g.sim.hp;
    let shake = core::mem::take(&mut g.sim.shake);
    state.enemy.hp = hp.max(0.0);
    if shake > 0.0 {
        crate::vfx::trigger_shake(state, shake, 0.4);
    }
    if hp <= 0.0 && !won {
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
        v.dying = 0.5;
    }
    for c in g.sim.chomps.iter_mut().filter(|c| c.alive && c.dying <= 0.0) {
        c.dying = 0.5;
    }
    if g.sim.mini.alive && !g.sim.mini.dead {
        g.sim.kill_mini();
    }
    g.sim.man.set_trigger(if g.sim.phase2 { am::P_PHASETWODEATH } else { am::P_PHASEONEDEATH });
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
    if state.level_won || state.hp < 0 {
        return;
    }
    let (t, i) = {
        let g = game_ref(state);
        (g.last_target, g.last_idx as usize)
    };
    let s = &mut game(state).sim;
    match t {
        T_BODY => s.hp -= dmg,
        T_VENUS => {
            s.venus[i].hp -= dmg;
            if s.venus[i].hp <= 0.0 && s.venus[i].dying <= 0.0 {
                s.venus[i].dying = 0.5;
            }
        }
        T_CHOMP => {
            s.chomps[i].hp -= dmg;
            if s.chomps[i].hp <= 0.0 && s.chomps[i].dying <= 0.0 {
                s.chomps[i].dying = 0.5;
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
    if s.hp <= 0.0 {
        s.hp = 0.0;
        kill(state);
    }
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && state.intro_state == INTRO_STATE_FIGHT
}

pub fn death_progress(state: &GameState) -> f32 {
    ((HP as f32 - state.enemy.hp) / HP as f32).clamp(0.0, 1.0)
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
