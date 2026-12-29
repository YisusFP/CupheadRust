//! Adaptador de Phear Lap sobre el arnes compartido `crate::plane::fight`.
use super::hits::ID_END;
use super::*;
use crate::plane::bomb::Boom;
use crate::plane::fight::{self, PlaneBoss};

struct HorseBoss;

impl PlaneBoss for HorseBoss {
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
        game_ref(state).target_box(id).map(|b| (b.0, b.1))
    }
    fn hits_all() -> bool {
        true
    }
    fn boom_radius(boom: &Boom) -> f32 {
        boom.grown_radius()
    }
    fn damage(state: &mut GameState, id: u8, dmg: f32) {
        game(state).target = id;
        apply_damage(state, dmg);
    }
    fn death_progress(state: &GameState) -> f32 {
        death_progress(state)
    }
    fn try_parry(state: &mut GameState) -> bool {
        let Some((x, y)) = game(state).take_parry() else { return false };
        crate::vfx::spawn_vfx(state, VFX_PARRY, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
        true
    }
    fn touch_player(state: &mut GameState, area: Boxed) -> bool {
        game_ref(state).touches_player(area)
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
    fight::step_plane::<HorseBoss>(state, input, dt);
}

/// `OnLevelStart`: el avion queda libre en el primer cuadro tras `WALLOP!`, como en Steam.
pub fn begin_frame(state: &mut GameState) {
    if state.intro_state == INTRO_STATE_SPAWN {
        (state.intro_state, state.intro_timer) = (INTRO_STATE_FIGHT, 0.0);
    }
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
    fight::combat_step::<HorseBoss>(state, dt);
}

pub fn update_bullets(state: &mut GameState, dt: f32) {
    fight::update_bullets::<HorseBoss>(state, dt);
}
