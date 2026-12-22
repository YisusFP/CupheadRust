//! Adaptador de Djimmi sobre el arnes compartido `crate::plane::fight`.
use super::consts::*;
use super::state::*;
use super::{game, game_ref, hits, targets};
use crate::plane::fight::{self, PlaneBoss, PlaneRig, Probe};
use crate::plane::{PlaneBounds, SCREEN_BOUNDS};
use crate::types::*;

/// Bordes del avion: en las columnas entran el techo y el suelo del escenario.
pub fn bounds(g: &DjimmiState) -> PlaneBounds {
    let mut b = SCREEN_BOUNDS;
    if g.stage == Stage::Pillars {
        let k = g.st.min(1.0);
        b.ground += (PILLAR_FLOOR - b.ground) * k;
        b.ceiling += (PILLAR_CEILING - b.ceiling) * k;
    }
    b
}

/// Caja de impacto actual del avion.
pub fn hurtbox(g: &DjimmiState) -> hits::Rect {
    g.rig.plane.hurtbox()
}

struct DjimmiBoss;

impl PlaneBoss for DjimmiBoss {
    fn rig(state: &GameState) -> &PlaneRig {
        &game_ref(state).rig
    }
    fn rig_mut(state: &mut GameState) -> &mut PlaneRig {
        &mut game(state).rig
    }
    fn id_end() -> u8 {
        targets::ID_END
    }
    fn boss_id() -> u8 {
        targets::ID_BOSS
    }
    fn target_touches(state: &GameState, id: u8, probe: Probe) -> bool {
        targets::target(game_ref(state), id).is_some_and(|t| probe.hits_box(t.0, t.1, t.2, t.3))
    }
    fn target_center(state: &GameState, id: u8) -> Option<(f32, f32)> {
        targets::target(game_ref(state), id).map(|t| (t.0, t.1))
    }
    fn blocks_bullet(state: &GameState, probe: Probe) -> bool {
        match probe {
            Probe::Box(x, y, hw, hh) => targets::solid(game_ref(state), (x, y, hw, hh)),
            Probe::Circle(x, y, r) => targets::solid(game_ref(state), (x, y, r, r)),
            Probe::Obb(x, y, hw, hh, _) => targets::solid(game_ref(state), (x, y, hw, hh)),
        }
    }
    fn damage(state: &mut GameState, id: u8, dmg: f32) {
        targets::damage(state, id, dmg);
    }
    fn death_progress(state: &GameState) -> f32 {
        super::death_progress(state)
    }
    fn bounds(state: &GameState) -> PlaneBounds {
        bounds(game_ref(state))
    }
    fn try_parry(state: &mut GameState) -> bool {
        hits::try_parry(game(state))
    }
    fn touch_player(state: &mut GameState, area: (f32, f32, f32, f32)) -> bool {
        hits::hits_player(game_ref(state), area)
    }
    fn after_contact(state: &mut GameState, area: (f32, f32, f32, f32)) {
        hits::contact_deaths(game(state), area);
    }
}

pub fn update_intro(state: &mut GameState, dt: f32) {
    let (intro_state, intro_timer) = (state.intro_state, state.intro_timer);
    game(state).rig.step_intro(intro_state, intro_timer, dt);
}

pub fn step_plane(state: &mut GameState, input: &InputState, dt: f32) {
    fight::step_plane::<DjimmiBoss>(state, input, dt);
}

pub fn try_parry(state: &mut GameState, _cy: f32) -> bool {
    if !game_ref(state).rig.plane.parrying() || !hits::try_parry(game(state)) {
        return false;
    }
    let pl = &mut game(state).rig.plane;
    pl.attack_parry_used = true;
    pl.parry_hit();
    state.parries_count = state.parries_count.saturating_add(1);
    state.hitstop_timer = HITSTOP_TIME;
    state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
    true
}

pub fn hits_player(state: &mut GameState, _x: f32, _cy: f32, _hw: f32, _hh: f32) -> bool {
    let g = game_ref(state);
    hits::hits_player(g, hurtbox(g))
}

pub fn combat(state: &mut GameState, dt: f32) {
    fight::combat_step::<DjimmiBoss>(state, dt);
}

pub fn super_paused(state: &GameState) -> bool {
    game_ref(state).rig.super_paused()
}

pub fn step_super_paused(state: &mut GameState, dt: f32) {
    game(state).rig.step_super_paused(dt);
}

pub fn begin_frame(state: &mut GameState) {
    game(state).rig.begin_frame();
}

pub fn end_frame(state: &mut GameState, dt: f32) {
    let meter = state.super_meter;
    game(state).rig.end_frame(meter, dt);
}

pub(super) fn update_bullets(state: &mut GameState, dt: f32) {
    fight::update_bullets::<DjimmiBoss>(state, dt);
}
