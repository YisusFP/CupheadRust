//! Adaptador del Dr. Kahl sobre el arnes compartido `crate::plane::fight`.
use super::hits::ID_END;
use super::*;
use crate::plane::PARRY_RADIUS;
use crate::plane::bomb::Boom;
use crate::plane::fight::{self, PlaneBoss};

/// `CupheadLevelCamera` en modo `Relative` (`scene_level_robot`: `moveY`, limites 384/370): sube y baja con el centro del
/// avion entre el suelo (-321) y el techo (381) del nivel.
const CAM_Y: (f32, f32) = (-10.0, 24.0);
const CAM_EASE: f32 = 5.0;
/// `Level.Ceiling`.
const CEILING: f32 = 381.0;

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
        game_ref(state).touches(id, probe)
    }
    fn hits_all() -> bool {
        true
    }
    fn starts_with_wallop() -> bool {
        true
    }
    fn target_center(state: &GameState, id: u8) -> Option<(f32, f32)> {
        game_ref(state).target_box(id).map(|b| (b.0, b.1))
    }
    fn blocks_bullet(state: &GameState, probe: Probe) -> bool {
        game_ref(state).blocks(probe)
    }
    fn boom_radius(boom: &Boom) -> f32 {
        boom.grown_radius()
    }
    fn damage(state: &mut GameState, id: u8, dmg: f32) {
        let g = game(state);
        g.target = id;
        let by_super = dmg == crate::plane::super_bomb::DAMAGE && g.rig.plane.super_active();
        apply_damage(state, dmg);
        if by_super {
            hits::super_pause(state, id);
        }
    }
    fn death_progress(state: &GameState) -> f32 {
        death_progress(state)
    }
    fn camera_y(state: &GameState) -> f32 {
        game_ref(state).cam_y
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

/// Donde quiere estar la camara con el avion a esa altura.
pub(super) fn camera_goal(rig: &PlaneRig) -> f32 {
    let (_, y, ..) = rig.plane.hurtbox();
    let at = ((y - LEVEL_GROUND) / (CEILING - LEVEL_GROUND)).clamp(0.0, 1.0);
    CAM_Y.0 + (CAM_Y.1 - CAM_Y.0) * at
}

impl RobotState {
    /// `CupheadLevelCamera.Update` corre antes que el paso del avion: mira donde quedo el cuadro pasado.
    pub(super) fn step_camera(&mut self, dt: f32) {
        self.cam_y += (camera_goal(&self.rig) - self.cam_y) * (CAM_EASE * dt).min(1.0);
    }
}

pub(super) fn step_intro(state: &mut GameState, dt: f32) {
    let (intro_state, intro_timer) = (state.intro_state, state.intro_timer);
    game(state).step_camera(dt);
    game(state).rig.step_intro(intro_state, intro_timer, dt);
}

pub fn sync_shrink_prev(state: &mut GameState, shrink_held: bool) {
    game(state).rig.sync_shrink_prev(shrink_held);
}

/// Mueve el avion. El iman empuja el punto que persigue el motor (`PlanePlayerMotor.Force`), antes del paso: asi el
/// avion se deja arrastrar con su misma inercia y puede resistirse.
pub fn step_plane(state: &mut GameState, input: &InputState, dt: f32) {
    let g = game(state);
    g.step_camera(dt);
    if let Some((mx, my)) = g.arms.pull(g.props()).filter(|_| g.stage == GIANT && !g.life.dead && !g.rig.plane.dead()) {
        let pull = -0.5 * g.props().magnet_force * dt;
        let (x, y, ..) = g.rig.plane.hurtbox();
        let (ux, uy) = super::super::proj::unit_to(x, y, mx, my);
        let m = &mut g.rig.plane.motor;
        (m.target_x, m.target_y) = (m.target_x + ux * pull, m.target_y + uy * pull);
    }
    fight::step_plane::<RobotBoss>(state, input, dt);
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
