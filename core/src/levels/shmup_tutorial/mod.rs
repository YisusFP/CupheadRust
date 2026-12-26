//! Tutorial de avion (ShmupTutorialLevel.cs + ShmupTutorialExitSign.cs + scene_level_shmup_tutorial.unity).
use crate::plane::{PARRY_RADIUS, ParryState, PlaneBounds, PlaneInput, PlanePlayer, projectiles};
use crate::types::*;
mod view;

pub const CAM_POS: (f32, f32) = (-86.0, 185.0);
pub const BOUNDS: PlaneBounds = PlaneBounds { left: -727.0, right: 554.0, ground: -177.0, ceiling: 545.0 };
pub const SPAWN: (f32, f32) = (-520.0, 325.0);
pub const EXIT_POS: (f32, f32) = (369.16, -105.88);
pub const EXIT_DIST: f32 = 100.0;
pub const EXIT_WAIT: f32 = 1.0;

pub const PARRY_POS: [(f32, f32); 2] = [(33.62, 164.15), (100.97, 164.15)];

#[derive(Clone, Copy)]
pub struct ParryTarget {
    pub x: f32,
    pub y: f32,
    pub active: bool,
}

#[derive(Clone, Copy)]
pub struct ShmupTutorialGame {
    pub plane: PlanePlayer,
    pub arsenal: projectiles::Arsenal,
    pub targets: [ParryTarget; 2],
    pub in_exit: bool,
    pub exit_triggered: bool,
    pub exit_t: f32,
}

const _: () = assert!(core::mem::size_of::<ShmupTutorialGame>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<ShmupTutorialGame>() <= 8);

pub fn game(state: &mut GameState) -> &mut ShmupTutorialGame {
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut ShmupTutorialGame) }
}

pub fn game_ref(state: &GameState) -> &ShmupTutorialGame {
    unsafe { &*(state.level_data.as_ptr() as *const ShmupTutorialGame) }
}

pub fn init(state: &mut GameState) {
    let mut plane = PlanePlayer::new();
    plane.spawn(SPAWN.0, SPAWN.1);
    plane.bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    let g = ShmupTutorialGame {
        plane,
        arsenal: projectiles::Arsenal::new(),
        targets: [
            ParryTarget { x: PARRY_POS[0].0, y: PARRY_POS[0].1, active: true },
            ParryTarget { x: PARRY_POS[1].0, y: PARRY_POS[1].1, active: false },
        ],
        in_exit: false,
        exit_triggered: false,
        exit_t: 0.0,
    };
    unsafe { core::ptr::write(state.level_data.as_mut_ptr() as *mut ShmupTutorialGame, g) };
    state.x = SPAWN.0;
    state.y = SPAWN.1;
    state.hp = 3;
    state.grounded = false;
    state.cam_x = CAM_POS.0;
    state.ground_y = BOUNDS.ground;
    state.intro_state = INTRO_STATE_FIGHT;
    state.intro_timer = 0.0;
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn shmup_tutorial_confirm(state: *mut GameState) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    if s.level_id != LEVEL_SHMUP_TUTORIAL {
        return;
    }
    let g = game(s);
    if g.in_exit && !g.exit_triggered {
        g.exit_triggered = true;
        g.exit_t = 0.0;
        g.plane.paused = true;
        s.is_shooting = false;
    }
}

pub fn update_intro(_state: &mut GameState, _dt: f32) {}

pub fn step_plane(state: &mut GameState, input: &InputState, dt: f32) {
    let g = game(state);
    if g.exit_triggered {
        g.exit_t += dt;
        if g.exit_t >= EXIT_WAIT && !state.level_won {
            state.level_won = true;
            state.sfx_flags |= SFX_KNOCKOUT;
        }
        return;
    }

    let dx = g.plane.motor.x - EXIT_POS.0;
    let dy = g.plane.motor.y - EXIT_POS.1;
    g.in_exit = dx * dx + dy * dy <= EXIT_DIST * EXIT_DIST;
    if g.in_exit && (input.jump_pressed || input.ex_pressed) {
        g.exit_triggered = true;
        g.exit_t = 0.0;
        g.plane.paused = true;
        state.is_shooting = false;
        return;
    }

    let switch_pressed = crate::weapons::loadout::take_plane_switch(state);
    let bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    let inp = PlaneInput {
        mx: input.move_x,
        my: input.move_y,
        shrink_held: input.lock_held || input.dash_held || input.dash_pressed,
        parry_pressed: input.jump_pressed,
        firing: input.shoot_held,
        ex_pressed: input.ex_pressed,
        switch_pressed,
    };
    let shot = {
        let mut rng = state.rng;
        let mut meter = state.super_meter;
        let g = game(state);
        g.plane.bomb_unlocked = bomb_unlocked;
        let s = g.plane.step(&inp, &BOUNDS, &mut rng, &mut meter, &mut g.arsenal, dt);
        let changed = g.plane.weapons.changed;
        crate::weapons::loadout::ws(state).plane_changed = changed;
        state.rng = rng;
        state.super_meter = meter;
        s
    };
    if let Some(s) = shot {
        for i in 0..MAX_BULLETS {
            if !state.bullets[i].active {
                state.bullets[i] = Bullet { active: true, x: s.x, y: s.y, vx: s.speed, vy: 0.0 };
                let variant = crate::levels::rand::rand_int(&mut state.vfx_rng, 0, 3) as u8;
                game(state).arsenal.pea[i] = projectiles::PeaMeta {
                    start_x: s.x,
                    destroy_distance: s.destroy_distance as u16,
                    shrunk: s.shrunk,
                    variant,
                };
                break;
            }
        }
    }
    let (px, py) = {
        let g = game_ref(state);
        (g.plane.motor.x, g.plane.motor.y)
    };
    state.x = px;
    state.y = py;
    state.is_shooting = input.shoot_held;
}

pub fn update_bullets(state: &mut GameState, dt: f32) {
    if game_ref(state).exit_triggered {
        return;
    }
    for i in 0..MAX_BULLETS {
        if !state.bullets[i].active {
            continue;
        }
        state.bullets[i].x += state.bullets[i].vx * dt;
        let (bx, by) = (state.bullets[i].x, state.bullets[i].y);
        let meta = game_ref(state).arsenal.pea[i];
        if (bx - meta.start_x).abs() >= meta.destroy_distance as f32
            || bx > BOUNDS.right + 180.0
            || bx < BOUNDS.left - 180.0
            || by > BOUNDS.ceiling + 180.0
            || by < BOUNDS.ground - 180.0
        {
            state.bullets[i].active = false;
        }
    }
    let g = game(state);
    for e in &mut g.arsenal.ex {
        if e.active {
            e.step(dt);
        }
    }
    let mut booms = [(0.0f32, 0.0f32); projectiles::MAX_BOMBS];
    let mut n_booms = 0usize;
    for b in &mut g.arsenal.bombs {
        if b.active {
            b.step(dt);
            if b.y <= BOUNDS.ground - 30.0 || b.x > BOUNDS.right + 160.0 {
                b.active = false;
                if n_booms < booms.len() {
                    booms[n_booms] = (b.x, b.y);
                    n_booms += 1;
                }
            }
        }
    }
    for &(bx, by) in &booms[..n_booms] {
        g.arsenal.add_boom(bx, by);
    }
    for bm in &mut g.arsenal.booms {
        if bm.active {
            bm.step(dt);
        }
    }
    for bx in &mut g.arsenal.bex {
        if bx.active {
            bx.step(None, dt);
        }
    }
}

pub fn update(state: &mut GameState, _dt: f32) {
    let _ = state;
}

pub fn super_paused(state: &GameState) -> bool {
    game_ref(state).plane.world_paused()
}

pub fn step_super_paused(state: &mut GameState, dt: f32) {
    game(state).plane.super_intro_step(dt);
}

pub fn combat(state: &mut GameState, dt: f32) {
    let mut parried = false;
    {
        let g = game(state);
        if g.exit_triggered {
            return;
        }
        if !g.plane.paused && g.plane.parry == ParryState::Parrying && g.plane.parry_t > 0.0 {
            let (px, py) = (g.plane.motor.x, g.plane.motor.y);
            let r = PARRY_RADIUS + 35.0;
            for i in 0..2 {
                if !g.targets[i].active {
                    continue;
                }
                let dx = g.targets[i].x - px;
                let dy = g.targets[i].y - py;
                if dx * dx + dy * dy <= r * r {
                    g.targets[i].active = false;
                    g.targets[1 - i].active = true;
                    parried = true;
                    break;
                }
            }
        }
    }
    if parried {
        game(state).plane.parry_hit();
        state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
        state.parries_count = state.parries_count.saturating_add(1);
        state.sfx_flags |=
            SFX_PARRY | if state.super_meter >= SUPER_METER_MAX { SFX_PARRY_FULL } else { SFX_PARRY_POWER };
    }
    let super_active = game_ref(state).plane.super_active() || game_ref(state).plane.weapons.in_super;
    if super_active {
        game(state).plane.post_step(dt);
    }
}

pub fn circle_hits(_: &mut GameState, _: f32, _: f32, _: f32) -> bool {
    false
}
pub fn vulnerable(_: &GameState) -> bool {
    false
}
pub fn apply_damage(_: &mut GameState, _: f32) {}
pub fn try_parry(_: &mut GameState, _: f32) -> bool {
    false
}
pub fn hits_player(_: &mut GameState, _: f32, _: f32, _: f32, _: f32) -> bool {
    false
}
pub fn death_progress(_: &GameState) -> f32 {
    0.0
}

#[cfg(test)]
mod tests;
