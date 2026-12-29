//! El escenario: `Rabbit_Platform_A` (un `FlowerLevelPlatform`, con la logica de Cagney en `flower/plats.rs`) y la camara.
//!
//! La plataforma es la que pisa el jugador, que en Steam va un cuadro detras de la que se dibuja (A f40: el dibujo ya esta en
//! -85 y los pies siguen en -56,28 hasta f41). `Rabbit_Platform_B` esta en x = 1000: ni se ve ni se alcanza, asi que no se
//! simula.
use super::*;
use crate::levels::flower::{Plat, plat_start, plat_step};

/// `platformOnePosition`.
const PLAT_X: f32 = -200.0;
const PLAT_UP: f32 = -50.0;
/// Del `transform` a la tapa (`offset.y` 5,06 y 20 de alto) y medio ancho del collider.
const PLAT_TOP: f32 = 15.06;
const PLAT_HALF: f32 = 105.0;
const N: usize = 1;
/// `Level.camera.bounds` (-680 a 670) menos media pantalla.
const CAMERA: (f32, f32) = (-40.0, 30.0);
/// `LERP_SPEED` de esta camara y el que aplica `vfx::update_camera`.
const FOLLOW: f32 = 2.0;
const VFX_FOLLOW: f32 = 5.0;

fn surface(p: &Plat, i: usize) -> Option<MovingPlatform> {
    (i < N).then(|| MovingPlatform::new(PLAT_X, p.y + PLAT_TOP, PLAT_HALF))
}

/// La plataforma y lo que recuerda del cuadro anterior.
#[repr(C)]
#[derive(Clone, Copy)]
pub(super) struct Lift {
    plat: Plat,
    /// Alturas de los dos cuadros anteriores: la que se piso en este y la que se piso en el otro.
    was_y: f32,
    felt: f32,
    was_on: bool,
    /// El jugador se solto de ella en este cuadro (salto, bajo o lo golpearon).
    let_go: bool,
}

impl Lift {
    /// `state: Down` en la escena: empieza arriba y baja.
    pub fn new() -> Lift {
        Lift { plat: plat_start(PLAT_UP, true), was_y: PLAT_UP, felt: PLAT_UP, was_on: false, let_go: false }
    }

    /// La tapa que se pisa.
    pub fn shape(&self, out: &mut Shapes) {
        out.platform(PLAT_X, self.plat.y + PLAT_TOP, PLAT_HALF, 20.0);
    }
}

impl RabbitState {
    pub(super) fn step_platform(&mut self, dt: f32) {
        let (on, l) = (self.rider.riding(N).is_some(), &mut self.lift);
        (l.felt, l.was_y) = (l.was_y, l.plat.y);
        // `OnPlayerExit` llega con el movimiento de ese cuadro ya hecho: sube desde el siguiente (A f148-f150)
        plat_step(&mut l.plat, PLAT_UP, on || l.was_on, dt);
        l.was_on = on;
    }

    /// Anota si el jugador quedo en la plataforma, antes de moverla.
    pub(super) fn after_player(&mut self, state: &mut GameState) {
        let p = self.lift.plat;
        self.lift.let_go = self.lift.was_on && !state.grounded;
        self.rider.after_player(state, N, FLOOR, |i| surface(&p, i));
    }

    /// Ya movida la plataforma. El jugador es su hijo: al soltarse no encaja en la tapa, parte de donde tenia los pies mas lo
    /// que ella se acaba de mover. Solo se nota si salta en pleno rebote (A f271: 8,1 px mas arriba).
    pub(super) fn release(&mut self, state: &mut GameState) {
        if core::mem::take(&mut self.lift.let_go) {
            let (l, snapped) = (&self.lift, self.lift.was_y);
            state.y += (l.felt + l.plat.y - snapped) - snapped;
        }
    }

    /// `transform` de la plataforma.
    pub(super) fn platform_at(&self) -> (f32, f32) {
        (PLAT_X, self.lift.plat.y)
    }
}

pub fn platforms_before_player(state: &mut GameState) {
    let g = game_ref(state);
    let (p, mut rider) = (g.lift.plat, g.rider);
    rider.before_player(state, N, FLOOR, |i| surface(&p, i));
    game(state).rider = rider;
}

pub fn can_drop_through(state: &GameState) -> bool {
    let g = game_ref(state);
    g.rider.can_drop_through(state, N, |i| surface(&g.lift.plat, i))
}

pub fn drop_through(state: &mut GameState) {
    let mut rider = game_ref(state).rider;
    rider.drop_through(state, N, FLOOR);
    game(state).rider = rider;
}

/// La camara sigue al jugador sin pasarse de sus limites, a 2/s; `update_camera` avanza a 5/s hacia lo que se le pida, asi que
/// se le pide un punto mas cercano.
pub fn camera_target(state: &GameState) -> f32 {
    let goal = state.x.clamp(CAMERA.0, CAMERA.1);
    state.cam_x + (goal - state.cam_x) * (FOLLOW / VFX_FOLLOW)
}

/// Sale de 0 al cargar la escena; el jugador ya espera a la izquierda.
pub(super) fn camera_after(frames: u32) -> f32 {
    (0..frames).fold(0.0, |x, _| x + (CAMERA.0 - x) * FOLLOW * UNITY_DT)
}
