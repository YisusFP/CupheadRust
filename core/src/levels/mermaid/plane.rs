//! Adaptador de Cala Maria sobre `crate::plane::fight`, mas lo que el avion compartido no tiene todavia:
//! la petrificacion (`PlayerStatsManager.GetStoned` / `UpdateStone`) y el empuje del chorro del caballito
//! (`PlanePlayerMotor.AddForce`).
// `update.rs`, `combat.rs`, `player/` y `weapons/` aun no llaman a estos enganches (ver BITACORA_IA.md).
#![allow(dead_code)]
use super::hits::ID_END;
use super::*;
use crate::plane::PlaneBounds;
use crate::plane::bomb::Boom;
use crate::plane::fight::{self, PlaneBoss, PlaneRig, Probe};

/// Limites del nivel: ±640, techo 480 y suelo -250 (`scene_level_flying_mermaid`).
const BOUNDS: PlaneBounds = PlaneBounds { left: -640.0, right: 640.0, ground: -250.0, ceiling: 480.0 };
/// En la cueva `Level.SetBounds(null, null, null, 300)`: el cuarto es `bottom`, el suelo baja y el techo se queda.
const CAVE_GROUND: f32 = -300.0;
/// `CupheadLevelCamera` en modo `Relative`: la altura del avion (centro de su caja, +15) entre suelo y techo lleva la
/// camara de -40 a 120 (limites 480 y 400 menos media pantalla), con `Lerp(delta * 5)`.
const CAM_LOW: f32 = -40.0;
const CAM_HIGH: f32 = 120.0;
const CAM_EASE: f32 = 5.0;
const CAM_AIM: f32 = 15.0;
/// El chorro: 150 de ancho y llega 842 px por encima del caballito.
const SPRAY_HALF: f32 = 75.0;
const SPRAY_TOP: f32 = 842.0;

/// Avion convertido en piedra.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct Stone {
    /// `StoneTime`: > 0 petrificado.
    pub left: f32,
    /// `timeSinceStoned`.
    pub(super) since: f32,
    /// Botones mantenidos el cuadro anterior.
    held: u8,
    /// `true` si en `touch_player` el avion podia recibir daño (`after_contact` limpia la piedra al entrar el golpe).
    pub(super) was_vuln: bool,
}

impl Stone {
    pub(super) const NONE: Stone = Stone { left: 0.0, since: 1000.0, held: 0, was_vuln: false };

    pub(super) fn petrify(&mut self, time: f32) {
        if time > 0.0 && self.left <= 0.0 && self.since > 1.0 {
            (self.left, self.since) = (time, 0.0);
        }
    }

    /// `UpdateStone`: la piedra no se gasta sola; cada cuadro con algun boton recien pulsado (las direcciones
    /// tambien cuentan) le resta `dt + 0.1`. Comprobado en la traza `223940` f3237..3308: 20 cuadros = 2.3 s.
    pub(super) fn update(&mut self, i: &InputState, dt: f32) {
        self.since += dt;
        let bit = |b: bool, k: u8| (b as u8) << k;
        let held = bit(i.move_x < 0, 0)
            | bit(i.move_x > 0, 1)
            | bit(i.move_y < 0, 2)
            | bit(i.move_y > 0, 3)
            | bit(i.shoot_held, 4)
            | bit(i.lock_held, 5)
            | bit(i.dash_held, 6)
            | bit(i.jump_held, 7);
        let pressed = i.jump_pressed || i.dash_pressed || i.ex_pressed || held & !self.held != 0;
        self.held = held;
        if self.left > 0.0 && pressed {
            self.left -= dt + 0.1;
        }
    }
}

struct MermaidBoss;

impl PlaneBoss for MermaidBoss {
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
    fn starts_with_wallop() -> bool {
        true
    }
    fn boom_radius(boom: &Boom) -> f32 {
        boom.grown_radius()
    }
    fn damage(state: &mut GameState, id: u8, dmg: f32) {
        let mut g = *game(state);
        g.damage_target(state, id, dmg);
        *game(state) = g;
    }
    fn death_progress(state: &GameState) -> f32 {
        death_progress(state)
    }
    fn bounds(state: &GameState) -> PlaneBounds {
        game_ref(state).plane_bounds()
    }
    fn camera_y(state: &GameState) -> f32 {
        game_ref(state).cam_y
    }
    fn try_parry(state: &mut GameState) -> bool {
        let Some((x, y)) = game(state).take_parry() else { return false };
        crate::vfx::spawn_vfx(state, VFX_PARRY, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
        true
    }
    fn touch_player(state: &mut GameState, _area: (f32, f32, f32, f32)) -> bool {
        game(state).touch_player()
    }
    /// `PlayerStatsManager.TakeDamage`: recibir daño real rompe la petrificacion (`StoneTime = 0`).
    fn after_contact(state: &mut GameState, _area: (f32, f32, f32, f32)) {
        let won = state.level_won;
        let g = game(state);
        let took_hit = g.stone.was_vuln && (g.rig.plane.invulnerable() || g.rig.plane.dead());
        g.stone.was_vuln = false;
        if !won && took_hit && g.stone.left > 0.0 {
            g.stone.left = 0.0;
        }
    }
}

impl MermaidState {
    pub(super) fn plane_bounds(&self) -> PlaneBounds {
        if self.head.act != head::OFF { PlaneBounds { ground: CAVE_GROUND, ..BOUNDS } } else { BOUNDS }
    }

    /// `CupheadLevelCamera.Update`: corre antes que el `FixedUpdate` del avion, asi que mira donde quedo el cuadro pasado
    /// (las cuatro trazas, a menos de 0.1 px).
    pub(super) fn step_camera(&mut self, dt: f32) {
        let b = self.plane_bounds();
        let at = ((self.rig.plane.motor.y + CAM_AIM - b.ground) / (b.ceiling - b.ground)).clamp(0.0, 1.0);
        self.cam_y += (CAM_LOW + (CAM_HIGH - CAM_LOW) * at - self.cam_y) * (CAM_EASE * dt).min(1.0);
    }

    /// Fuerza hacia arriba del chorro sobre el avion (px/s).
    pub(super) fn water_force(&self) -> f32 {
        let s = &self.sea;
        let p = &self.rig.plane;
        let (_, cy, ..) = p.hurtbox();
        let under = (p.motor.x - s.x).abs() < SPRAY_HALF && cy < s.y + SPRAY_TOP;
        if s.st != critters::OFF && s.spray != 0 && under { self.props().sea_water } else { 0.0 }
    }
}

pub(super) fn step_intro(state: &mut GameState, dt: f32) {
    let (intro_state, intro_timer) = (state.intro_state, state.intro_timer);
    let g = game(state);
    g.step_camera(dt);
    g.rig.step_intro(intro_state, intro_timer, dt);
}

pub fn sync_shrink_prev(state: &mut GameState, shrink_held: bool) {
    game(state).rig.sync_shrink_prev(shrink_held);
}

pub fn step_plane(state: &mut GameState, input: &InputState, dt: f32) {
    let g = game(state);
    g.step_camera(dt);
    g.stone.update(input, dt);
    if g.stone.left > 0.0 {
        // de piedra el motor no corre: ni se mueve, ni dispara, ni se encoge
        let motor = g.rig.plane.motor;
        let still = InputState {
            move_x: 0,
            jump_pressed: false,
            jump_held: false,
            dash_pressed: false,
            move_y: 0,
            lock_held: false,
            shoot_held: false,
            ex_pressed: false,
            dash_held: false,
        };
        fight::step_plane::<MermaidBoss>(state, &still, dt);
        game(state).rig.plane.motor = motor;
        (state.x, state.y) = (motor.x, motor.y);
        return;
    }
    // `Move` suma la fuerza externa al punto objetivo antes del Lerp
    g.rig.plane.motor.target_y += g.water_force() * dt;
    fight::step_plane::<MermaidBoss>(state, input, dt);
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
    fight::combat_step::<MermaidBoss>(state, dt);
}

pub fn update_bullets(state: &mut GameState, dt: f32) {
    fight::update_bullets::<MermaidBoss>(state, dt);
}
