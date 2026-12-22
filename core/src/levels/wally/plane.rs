//! Adaptador de Wally sobre el arnes compartido `crate::plane::fight`.
use super::hits::ID_END;
use super::*;
use crate::plane::SCREEN_BOUNDS;
use crate::plane::fight::{self, PlaneBoss, PlaneRig, Probe};

struct WallyBoss;

impl PlaneBoss for WallyBoss {
    fn rig(state: &GameState) -> &PlaneRig {
        &game_ref(state).rig
    }
    fn rig_mut(state: &mut GameState) -> &mut PlaneRig {
        &mut game(state).rig
    }
    fn id_end() -> u8 {
        ID_END
    }
    fn target_touches(state: &GameState, id: u8, probe: Probe) -> bool {
        game_ref(state).target_touches(id, probe)
    }
    fn target_center(state: &GameState, id: u8) -> Option<(f32, f32)> {
        game_ref(state).target_center(id)
    }
    fn first_hit(state: &GameState, probe: Probe) -> Option<u8> {
        game_ref(state).first_hit(probe)
    }
    fn damage(state: &mut GameState, id: u8, dmg: f32) {
        game(state).target = id;
        apply_damage(state, dmg);
    }
    fn death_progress(state: &GameState) -> f32 {
        death_progress(state)
    }
    fn try_parry(state: &mut GameState) -> bool {
        let Some((x, y)) = game(state).take_parry() else {
            return false;
        };
        crate::vfx::spawn_vfx(state, VFX_PARRY, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
        true
    }
    fn touch_player(state: &mut GameState, _area: (f32, f32, f32, f32)) -> bool {
        game(state).touch_player()
    }
}

pub(super) fn step_intro(state: &mut GameState, dt: f32) {
    let (intro_state, intro_timer) = (state.intro_state, state.intro_timer);
    game(state).rig.step_intro(intro_state, intro_timer, dt);
}

pub fn sync_shrink_prev(state: &mut GameState, shrink_held: bool) {
    game(state).rig.sync_shrink_prev(shrink_held);
}

pub fn step_plane(state: &mut GameState, input: &InputState, dt: f32) {
    fight::step_plane::<WallyBoss>(state, input, dt);
}

pub fn begin_frame(state: &mut GameState) {
    game(state).rig.begin_frame();
}

pub fn end_frame(state: &mut GameState, dt: f32) {
    let meter = state.super_meter;
    game(state).rig.end_frame(meter, dt);
}

pub fn super_paused(state: &GameState) -> bool {
    game_ref(state).rig.super_paused()
}

pub fn step_super_paused(state: &mut GameState, dt: f32) {
    game(state).rig.step_super_paused(dt);
}

pub fn combat(state: &mut GameState, dt: f32) {
    fight::combat_step::<WallyBoss>(state, dt);
}

pub(super) fn update_bullets(state: &mut GameState, dt: f32) {
    let _ = SCREEN_BOUNDS;
    fight::update_bullets::<WallyBoss>(state, dt);
}
