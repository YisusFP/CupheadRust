//! Modo avion de un nivel de datos: el adaptador de `plane::fight`, el mismo arnes de Djimmi, Wally, Kahl y Cala Maria.
//!
//! Con `FlightSpec::on` el jugador pilotea el avion y todo lo demas (disparadores, haces, esbirros, fases, parry...) es
//! lo mismo que en tierra. La arena da los limites del avion; las plataformas y el foso no cuentan.
use super::hooks::{apply_damage, death_progress, hits_player};
use super::state::CustomState;
use super::{MAX_MINIONS, game, game_ref};
use crate::plane::fight::{self, PlaneBoss, PlaneRig, Probe};
use crate::plane::view::PlaneView;
use crate::plane::{PARRY_RADIUS, PlaneBounds};
use crate::types::*;

/// Como empieza el avion. Apagado (`on` = false) el nivel es de tierra.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct FlightSpec {
    pub start_x: f32,
    pub start_y: f32,
    pub on: bool,
    /// El jugador puede cambiar a las mini-bombas.
    pub bombs: bool,
}

const _: () = assert!(core::mem::size_of::<FlightSpec>() == 12);

impl FlightSpec {
    /// Nivel de tierra. Los demas valores son los de siempre en los jefes de avion (`spawns.playerOne`).
    pub const GROUND: FlightSpec = FlightSpec { start_x: -300.0, start_y: 0.0, on: false, bombs: true };
    pub const PLANE: FlightSpec = FlightSpec { on: true, ..FlightSpec::GROUND };
}

/// Los blancos del avion: 0 es el jefe y `i + 1`, el esbirro de la casilla `i`.
const BOSS_ID: u8 = 0;
const _: () = assert!(MAX_MINIONS < 64); // `Boom::hit` guarda un bit por blanco

struct CustomBoss;

impl CustomState {
    pub fn flying(&self) -> bool {
        self.spec().flight.on
    }

    fn touches(&self, id: u8, probe: Probe) -> bool {
        let hit = |b: super::super::hitbox::PlacedBox| match b.shape {
            super::super::hitbox::Shape::Box { hw, hh } => probe.hits_box(b.x, b.y, hw, hh),
            super::super::hitbox::Shape::Circle { r } => probe.hits_circle(b.x, b.y, r),
        };
        if id != BOSS_ID {
            return self.minion(id as usize - 1).is_some_and(|(m, s)| hit(m.body(s)));
        }
        if !self.active() {
            return false;
        }
        if self.uses_simple_body() {
            let (b, (x, y)) = (&self.spec().boss, self.boss_pos());
            return probe.hits_box(x, y, b.half_w, b.half_h);
        }
        self.hit_pose().iter().any(|(_, b)| b.role.is_hurt() && hit(b))
    }
}

impl PlaneBoss for CustomBoss {
    fn rig(state: &GameState) -> &PlaneRig {
        &game_ref(state).rig
    }
    fn rig_mut(state: &mut GameState) -> &mut PlaneRig {
        &mut game(state).rig
    }
    fn id_end() -> u8 {
        MAX_MINIONS as u8 + 1
    }
    fn target_touches(state: &GameState, id: u8, probe: Probe) -> bool {
        game_ref(state).touches(id, probe)
    }
    fn target_center(state: &GameState, id: u8) -> Option<(f32, f32)> {
        let g = game_ref(state);
        if id == BOSS_ID {
            return g.active().then(|| g.boss_pos());
        }
        g.minion(id as usize - 1).map(|(m, _)| (m.x, m.y))
    }
    /// Un esbirro tapa al jefe, igual que en tierra.
    fn first_hit(state: &GameState, probe: Probe) -> Option<u8> {
        let g = game_ref(state);
        (1..Self::id_end()).chain([BOSS_ID]).find(|&id| g.touches(id, probe))
    }
    fn damage(state: &mut GameState, id: u8, dmg: f32) {
        game(state).target = id as i8 - 1; // el jefe queda en `TARGET_BOSS`
        apply_damage(state, dmg);
    }
    fn death_progress(state: &GameState) -> f32 {
        death_progress(state)
    }
    fn bounds(state: &GameState) -> PlaneBounds {
        let a = &game_ref(state).spec().arena;
        PlaneBounds { left: a.min_x, right: a.max_x, ground: a.ground_y, ceiling: a.ceiling_y }
    }
    fn try_parry(state: &mut GameState) -> bool {
        let mut g = *game(state);
        let (px, py, ..) = g.rig.plane.hurtbox();
        let Some((x, y)) = g.parry_nearest(state, px, py, PARRY_RADIUS) else { return false };
        *game(state) = g;
        crate::vfx::spawn_vfx(state, VFX_PARRY, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
        true
    }
    fn touch_player(state: &mut GameState, (x, y, hw, hh): (f32, f32, f32, f32)) -> bool {
        hits_player(state, x, y, hw, hh)
    }
}

/// El nivel custom que se juega es de avion.
pub fn flying(state: &GameState) -> bool {
    state.level_id == LEVEL_CUSTOM && super::FITS && game_ref(state).flying()
}

pub fn begin_frame(state: &mut GameState) {
    game(state).rig.begin_frame();
}

pub fn end_frame(state: &mut GameState, dt: f32) {
    let meter = state.super_meter;
    game(state).rig.end_frame(meter, dt);
}

/// La entrada del avion durante las tarjetas.
pub fn update_intro(state: &mut GameState, dt: f32) {
    if flying(state) {
        let (at, t) = (state.intro_state, state.intro_timer);
        game(state).rig.step_intro(at, t, dt);
    }
}

pub fn step_plane(state: &mut GameState, input: &InputState, dt: f32) {
    fight::step_plane::<CustomBoss>(state, input, dt);
}

pub fn update_bullets(state: &mut GameState, dt: f32) {
    fight::update_bullets::<CustomBoss>(state, dt);
}

pub fn combat(state: &mut GameState, dt: f32) {
    fight::combat_step::<CustomBoss>(state, dt);
}

pub fn super_paused(state: &GameState) -> bool {
    flying(state) && game_ref(state).rig.super_paused()
}

pub fn step_super_paused(state: &mut GameState, dt: f32) {
    game(state).rig.step_super_paused(dt);
}

pub fn sync_shrink_prev(state: &mut GameState, held: bool) {
    game(state).rig.sync_shrink_prev(held);
}

pub fn set_plane_health(state: &mut GameState, hp: i32) {
    game(state).rig.set_health(hp);
}

/// Lo que dibuja `shared/render_plane.h`; `None` en un nivel de tierra.
pub fn plane_view(state: &GameState) -> Option<PlaneView> {
    let rig = &game_ref(state).rig;
    let early = state.intro_state == INTRO_STATE_BATTLE && !rig.intro_played;
    flying(state).then(|| PlaneView::of(rig, early))
}
