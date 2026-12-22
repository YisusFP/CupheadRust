//! Adaptador del Dr. Kahl sobre el arnes compartido `crate::plane::fight`.
// `update.rs` aun no llama al avion del Dr. Kahl (ver BITACORA_IA.md): hasta entonces solo lo usan las pruebas.
#![allow(dead_code)]
use super::hits::ID_END;
use super::*;
use crate::plane::PARRY_RADIUS;
use crate::plane::fight::{self, PlaneBoss};

struct RobotBoss;

impl PlaneBoss for RobotBoss {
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
        game_ref(state).target_box(id).is_some_and(|b| probe.hits_box(b.0, b.1, b.2, b.3))
    }
    fn target_center(state: &GameState, id: u8) -> Option<(f32, f32)> {
        game_ref(state).target_box(id).map(|b| (b.0, b.1))
    }
    fn blocks_bullet(state: &GameState, probe: Probe) -> bool {
        game_ref(state).blocks(probe)
    }
    fn damage(state: &mut GameState, id: u8, dmg: f32) {
        game(state).target = id;
        apply_damage(state, dmg);
    }
    fn death_progress(state: &GameState) -> f32 {
        death_progress(state)
    }
    fn try_parry(state: &mut GameState) -> bool {
        let (x, y, ..) = game_ref(state).rig.plane.hurtbox();
        let Some((x, y)) = game(state).take_parry((x, y, PARRY_RADIUS)) else { return false };
        crate::vfx::spawn_vfx(state, VFX_PARRY, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
        true
    }
    fn touch_player(state: &mut GameState, area: (f32, f32, f32, f32)) -> bool {
        game(state).touch_player(area)
    }
}

pub(super) fn step_intro(state: &mut GameState, dt: f32) {
    let (intro_state, intro_timer) = (state.intro_state, state.intro_timer);
    game(state).rig.step_intro(intro_state, intro_timer, dt);
}

pub fn sync_shrink_prev(state: &mut GameState, shrink_held: bool) {
    game(state).rig.sync_shrink_prev(shrink_held);
}

/// Mueve el avion y aplica el tiron del iman (`magnet_cr`).
pub fn step_plane(state: &mut GameState, input: &InputState, dt: f32) {
    fight::step_plane::<RobotBoss>(state, input, dt);
    let g = game(state);
    if g.stage != GIANT || !g.arms.pulling() || g.rig.plane.dead() {
        return;
    }
    let pull = -0.5 * g.props().magnet_force * dt;
    let (ux, uy) = super::super::proj::unit_to(g.rig.plane.motor.x, g.rig.plane.motor.y, g.arms.x, g.arms.y);
    let area = crate::plane::SCREEN_BOUNDS;
    // el motor persigue su punto objetivo: hay que arrastrar los dos
    let m = &mut g.rig.plane.motor;
    (m.x, m.target_x) = ((m.x + ux * pull).clamp(area.left, area.right), m.target_x + ux * pull);
    (m.y, m.target_y) = ((m.y + uy * pull).clamp(area.ground, area.ceiling), m.target_y + uy * pull);
    (state.x, state.y) = (g.rig.plane.motor.x, g.rig.plane.motor.y);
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
    fight::combat_step::<RobotBoss>(state, dt);
}

pub fn update(state: &mut GameState, dt: f32) {
    fight::update_bullets::<RobotBoss>(state, dt);
}
