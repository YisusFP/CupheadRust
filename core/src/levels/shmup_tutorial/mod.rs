//! Tutorial de avion (ShmupTutorialLevel.cs + ShmupTutorialExitSign.cs + scene_level_shmup_tutorial.unity).
//!
//! El avion es el de los jefes (`plane::fight`), sin blancos ni golpes. El Canvas de la escena esta guardado con la
//! escala de la ventana del editor (0.487); en marcha CanvasScaler lo deja a 1 (referencia 1280x720), asi que las
//! posiciones de aqui son las guardadas pasadas a escala 1 desde la camara.
use crate::levels::common::circle_box;
use crate::plane::fight::{self, PlaneBoss, PlaneRig, Probe};
use crate::plane::{PARRY_RADIUS, PlaneBounds};
use crate::types::*;
mod view;

pub const CAM_POS: (f32, f32) = (-86.0, 185.0);
pub const BOUNDS: PlaneBounds = PlaneBounds { left: -727.0, right: 554.0, ground: -177.0, ceiling: 545.0 };
pub const SPAWN: (f32, f32) = (-520.0, 325.0);
/// `interactionPoint` e `interactionDistance` del letrero de salida, y donde se dibuja (`Canvas/ExitSign`).
pub const EXIT_POS: (f32, f32) = (369.16, -105.88);
pub const EXIT_DIST: f32 = 100.0;
pub const EXIT_SIGN: (f32, f32) = (347.46, -104.61);
/// `ShmupTutorialExitSign.go_cr`: WaitForSeconds(1).
pub const EXIT_WAIT: f32 = 1.0;

/// `Canvas/Parry1` y `Canvas/Parry2`, dentro de los circulos 1 y 2 del dibujo; BoxCollider2D de 35 x 35.
pub const PARRY_POS: [(f32, f32); 2] = [(159.61, 142.19), (297.89, 142.19)];
const PARRY_HALF: f32 = 17.5;

/// `Level.startNonBattle_cr`: PlayIntro a los 0.4 - 0.25 + 0.5 s (los mismos 0.65 de `PLANE_PLAY_INTRO`) y LevelStart
/// 0.25 + 1.25 s despues. El reloj empieza, como en los jefes, con EndTransitionDelay (0.6 s) ya pasado.
pub const LEVEL_START: f32 = fight::PLANE_PLAY_INTRO + 0.25 + 1.25;

/// El plano (`Canvas.controller`): sale de su estado vacio a los 0.75 s de Start, se desenrolla una vez y se queda en
/// bucle. OpenShmupTutorial son los cuadros 1-37 y LoopShmupTutorial los 38-46, a 24 por segundo.
const PAPER_FPS: f32 = 24.0;
const PAPER_OPEN: u8 = 37;
const PAPER_LOOP: u8 = 9;
const PAPER_START: f32 = 0.6 - 0.75;

#[derive(Clone, Copy)]
pub struct ShmupTutorialGame {
    pub rig: PlaneRig,
    /// Segundos hasta LEVEL_START; ahi se queda.
    pub clock: f32,
    /// Reloj del plano: negativo, aun enrollado.
    pub paper_t: f32,
    /// La esfera rosa encendida (TutorialShmupLevelParryNext): 0 o 1.
    pub pink: u8,
    pub in_exit: bool,
    pub exit_triggered: bool,
    pub exit_t: f32,
}

const _: () = assert!(core::mem::size_of::<ShmupTutorialGame>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<ShmupTutorialGame>() <= 8);

impl ShmupTutorialGame {
    /// `Level.Started`: desde aqui el avion obedece.
    pub fn started(&self) -> bool {
        self.clock >= LEVEL_START
    }

    fn step_paper(&mut self, dt: f32) {
        self.paper_t += dt;
        if self.paper_t >= (PAPER_OPEN + PAPER_LOOP) as f32 / PAPER_FPS {
            self.paper_t -= PAPER_LOOP as f32 / PAPER_FPS;
        }
    }

    /// Cuadro del plano que toca dentro de `ahead` segundos (0 a 45).
    fn paper(&self, ahead: f32) -> u8 {
        let k = ((self.paper_t + ahead).max(0.0) * PAPER_FPS) as u8;
        if k < PAPER_OPEN { k } else { PAPER_OPEN + (k - PAPER_OPEN) % PAPER_LOOP }
    }

    /// `ShmupTutorialExitSign.go_cr`: PauseAll del avion y la capa Player parada.
    fn leave(&mut self) {
        self.exit_triggered = true;
        self.exit_t = 0.0;
        self.rig.plane.paused = true;
        self.rig.plane.weapons.fire_loop = false;
    }
}

struct Tutorial;

impl PlaneBoss for Tutorial {
    fn rig(state: &GameState) -> &PlaneRig {
        &game_ref(state).rig
    }
    fn rig_mut(state: &mut GameState) -> &mut PlaneRig {
        &mut game(state).rig
    }
    fn id_end() -> u8 {
        0
    }
    fn target_touches(_: &GameState, _: u8, _: Probe) -> bool {
        false
    }
    fn target_center(_: &GameState, _: u8) -> Option<(f32, f32)> {
        None
    }
    fn damage(_: &mut GameState, _: u8, _: f32) {}
    fn death_progress(_: &GameState) -> f32 {
        0.0
    }
    fn bounds(_: &GameState) -> PlaneBounds {
        BOUNDS
    }
    fn camera_y(_: &GameState) -> f32 {
        CAM_POS.1
    }
    /// ParrySwitch: el circulo del parry contra la caja de la esfera encendida, que pasa el turno a la otra.
    fn try_parry(state: &mut GameState) -> bool {
        let g = game(state);
        let (x, y, ..) = g.rig.plane.hurtbox();
        let at = PARRY_POS[g.pink as usize];
        if !circle_box(x, y, PARRY_RADIUS, at.0, at.1, PARRY_HALF, PARRY_HALF) {
            return false;
        }
        g.pink ^= 1;
        crate::vfx::spawn_vfx(state, VFX_PARRY, 0, at.0, at.1, 0.0, 0.0, 0.0, 0.0, 1);
        true
    }
    fn touch_player(_: &mut GameState, _: (f32, f32, f32, f32)) -> bool {
        false
    }
}

pub fn game(state: &mut GameState) -> &mut ShmupTutorialGame {
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut ShmupTutorialGame) }
}

pub fn game_ref(state: &GameState) -> &ShmupTutorialGame {
    unsafe { &*(state.level_data.as_ptr() as *const ShmupTutorialGame) }
}

pub fn init(state: &mut GameState) {
    let g = ShmupTutorialGame {
        rig: PlaneRig::new(SPAWN.0, SPAWN.1),
        clock: 0.0,
        paper_t: PAPER_START,
        pink: 0,
        in_exit: false,
        exit_triggered: false,
        exit_t: 0.0,
    };
    unsafe { core::ptr::write(state.level_data.as_mut_ptr() as *mut ShmupTutorialGame, g) };
    (state.x, state.y) = SPAWN;
    state.hp = 3;
    state.grounded = false;
    state.cam_x = CAM_POS.0;
    state.ground_y = BOUNDS.ground;
    state.intro_state = INTRO_STATE_FIGHT;
    state.intro_timer = 0.0;
}

/// Boton de aceptar (PC y PSP) en el letrero de salida.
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
        g.leave();
        s.is_shooting = false;
    }
}

pub fn update_intro(_state: &mut GameState, _dt: f32) {}

pub fn begin_frame(state: &mut GameState) {
    game(state).rig.begin_frame();
}

pub fn end_frame(state: &mut GameState, dt: f32) {
    let meter = state.super_meter;
    game(state).rig.end_frame(meter, dt);
}

pub fn sync_shrink_prev(state: &mut GameState, shrink_held: bool) {
    game(state).rig.sync_shrink_prev(shrink_held);
}

pub fn step_plane(state: &mut GameState, input: &InputState, dt: f32) {
    let g = game(state);
    if g.exit_triggered {
        g.exit_t += dt;
        if g.exit_t >= EXIT_WAIT {
            state.level_won = true;
        }
        return;
    }
    if !g.started() {
        g.clock += dt;
        let clock = g.clock;
        g.rig.step_intro(INTRO_STATE_BATTLE, clock, dt);
        crate::weapons::loadout::take_plane_switch(state);
        return;
    }
    let (dx, dy) = (g.rig.plane.motor.x - EXIT_POS.0, g.rig.plane.motor.y - EXIT_POS.1);
    g.in_exit = dx * dx + dy * dy <= EXIT_DIST * EXIT_DIST;
    if g.in_exit && input.jump_pressed {
        g.leave();
        state.is_shooting = false;
        return;
    }
    fight::step_plane::<Tutorial>(state, input, dt);
}

pub fn update_bullets(state: &mut GameState, dt: f32) {
    if !game_ref(state).exit_triggered {
        fight::update_bullets::<Tutorial>(state, dt);
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    game(state).step_paper(dt);
}

pub fn super_paused(state: &GameState) -> bool {
    game_ref(state).rig.super_paused()
}

pub fn step_super_paused(state: &mut GameState, dt: f32) {
    game(state).rig.step_super_paused(dt);
}

pub fn combat(state: &mut GameState, dt: f32) {
    let g = game_ref(state);
    if g.started() && !g.exit_triggered {
        fight::combat_step::<Tutorial>(state, dt);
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
