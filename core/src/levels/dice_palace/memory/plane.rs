//! Adaptador de Mr. Chimes sobre `crate::plane::fight`, y su camara.
use super::notes::NOTE_R;
use super::toy::RADIUS;
use super::*;
use crate::plane::PARRY_RADIUS;
use crate::plane::bomb::Boom;
use crate::plane::fight::{self, PlaneBoss, Probe};
use crate::plane::sfx::PSFX_PARRY_POWER;

/// `CupheadLevelCamera` en modo `Lerp`: busca el centro del avion, sin pasar de los limites de la camara (675) menos
/// media pantalla.
const CAM_REACH: f32 = 35.0;
const CAM_SPEED: f32 = 2.0;

/// La escena trae sus colliders `Ceiling` y `Ground`, y el avion se queda pegado a ellos (menos sus margenes, 65 y
/// 35) en cuanto llega a medio pixel. Medido en A f1410, f3732 y f4094 y en B f614, f1473 y f1919.
const STOPS: (f32, f32) = (-363.3387 + 35.0, 360.3387 - 65.0);
const STICK: f32 = 0.5035;

struct MemoryBoss;

impl PlaneBoss for MemoryBoss {
    fn rig(state: &GameState) -> &PlaneRig {
        &game_ref(state).rig
    }
    fn rig_mut(state: &mut GameState) -> &mut PlaneRig {
        &mut game(state).rig
    }
    fn id_end() -> u8 {
        1
    }
    fn target_touches(state: &GameState, _: u8, probe: Probe) -> bool {
        let g = game_ref(state);
        g.toy.hurts && g.touches(probe)
    }
    fn target_center(state: &GameState, _: u8) -> Option<(f32, f32)> {
        let g = game_ref(state);
        (!g.life.dead).then_some(g.toy.body)
    }
    /// Cerrado frena balas y bombas, pero no recibe dano ni llena la barra.
    fn blocks_bullet(state: &GameState, probe: Probe) -> bool {
        game_ref(state).touches(probe)
    }
    fn boom_radius(boom: &Boom) -> f32 {
        boom.grown_radius()
    }
    fn damage(state: &mut GameState, _: u8, dmg: f32) {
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
    fn touch_player(state: &mut GameState, area: (f32, f32, f32, f32)) -> bool {
        let g = game_ref(state);
        !g.life.dead && g.touches_player(area)
    }
}

impl MemoryState {
    pub(super) fn touches(&self, probe: Probe) -> bool {
        let (x, y) = self.toy.body;
        !self.life.dead && probe.hits_circle(x, y, RADIUS)
    }

    pub(super) fn touches_player(&self, (x, y, hw, hh): (f32, f32, f32, f32)) -> bool {
        let (bx, by) = self.toy.body;
        circle_box(bx, by, RADIUS, x, y, hw, hh)
            || self.notes.active().iter().any(|n| n.harmful() && circle_box(n.x, n.y, NOTE_R, x, y, hw, hh))
    }

    pub(super) fn take_parry(&mut self) -> Option<(f32, f32)> {
        let (x, y, ..) = self.rig.plane.hurtbox();
        self.board.parry(x, y, PARRY_RADIUS)
    }

    /// El parry de este cuadro va a dar en una carta (lo resuelve `combat`, al final del cuadro).
    pub(super) fn parry_lands(&self) -> bool {
        let plane = &self.rig.plane;
        let (x, y, ..) = plane.hurtbox();
        plane.parrying() && !plane.paused && !plane.dead() && self.board.within(x, y, PARRY_RADIUS).is_some()
    }

    pub(super) fn hurt(&mut self, state: &mut GameState, dmg: f32) {
        self.life.hit(state, dmg);
        if self.life.dead {
            self.finish();
        }
    }

    pub(super) fn step_camera(&mut self, dt: f32) {
        let (x, ..) = self.rig.plane.hurtbox();
        self.cam_x += (x.clamp(-CAM_REACH, CAM_REACH) - self.cam_x) * (CAM_SPEED * dt).min(1.0);
    }

    /// Fin del cuadro: la fisica del siguiente ve las cosas donde quedaron.
    fn settle(&mut self) {
        self.toy.body = (self.toy.x, self.toy.y);
        self.board.settle();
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
    fight::step_plane::<MemoryBoss>(state, input, dt);
    let rig = &mut game(state).rig;
    let m = &mut rig.plane.motor;
    let stop = if m.y <= STOPS.0 + STICK {
        STOPS.0
    } else if m.y >= STOPS.1 - STICK {
        STOPS.1
    } else {
        return;
    };
    let shift = stop - m.y;
    m.y = stop;
    let born = rig.arsenal.pea.map(|p| p.start_x);
    state.y = stop;
    // la bala que salio en este cuadro ya sale de ahi
    state.bullets.iter_mut().zip(born).filter(|(b, x)| b.active && b.x == *x).for_each(|(b, _)| b.y += shift);
}

/// `OnLevelStart`: el avion queda libre en el primer cuadro tras `WALLOP!`, como en Phear Lap (A y B se mueven desde
/// f0).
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

/// Las cartas son `ParrySwitch`: el parry pausa y suena, pero la barra de cartas no se mueve (001122 f99: sigue en
/// 3,5).
pub fn combat(state: &mut GameState, dt: f32) {
    let (meter, pause) = (state.super_meter, state.hitstop_timer);
    fight::combat_step::<MemoryBoss>(state, dt);
    if state.hitstop_timer > pause {
        state.super_meter = meter;
        game(state).rig.plane.sfx &= !PSFX_PARRY_POWER;
    }
    game(state).settle();
}

pub fn update_bullets(state: &mut GameState, dt: f32) {
    fight::update_bullets::<MemoryBoss>(state, dt);
}

/// Colliders de este cuadro (`dice_debug_shapes`): lo mismo que miran `aim` y `touches_player`.
pub(in super::super) fn shapes(state: &GameState, out: &mut Shapes) {
    let g = game_ref(state);
    out.plane(&g.rig);
    g.board.shapes(out);
    if g.life.dead {
        return;
    }
    let (x, y) = g.toy.body;
    if g.toy.hurts { out.target_circle(x, y, RADIUS) } else { out.wall_circle(x, y, RADIUS) }
    out.hurt_circle(x, y, RADIUS);
    g.notes.active().iter().filter(|n| n.harmful()).for_each(|n| out.hurt_circle(n.x, n.y, NOTE_R));
}
