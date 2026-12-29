//! La fase final (`PirateLevelBoat.transform_cr`): el barco se transforma, escupe balas que giran desde la
//! campanilla y dispara el laser.
//!
//! Steam 223312: pide la mueca en f9206, `transform_start` f9326, disparos en f9525/9645/9765, carga f9867,
//! laser f9988, fin f10168 y otra vuelta f10428.
use super::*;
use crate::math::{cosf, sinf};

pub(super) const N_SHOTS: usize = 6;

pub const BOAT_NONE: u8 = 0;
/// `WaitForSeconds(0.3)` antes de la mueca.
pub const BOAT_PAUSE: u8 = 1;
pub const BOAT_WINCE: u8 = 2;
/// `transform_start`: el pirata sale volando.
pub const BOAT_LAUNCH: u8 = 3;
pub const BOAT_SPIT: u8 = 4;
pub const BOAT_POST_SPIT: u8 = 5;
pub const BOAT_CHARGE: u8 = 6;
pub const BOAT_BEAM: u8 = 7;
pub const BOAT_REST: u8 = 8;

/// `LaunchPirate`: cuadro 3 de `transform_start` (24 fps).
const LAUNCH_AT: u16 = 8;
/// La campanilla sale (y se puede danar) cuando acaba `transform_start`: Steam 223312 f9326 a f9487.
const TRANSFORMED: u16 = 161;
/// `Shoot`: cuadro 7 de `uvula_shoot`.
const SHOOT_AT: u16 = 18;
/// Cuanto suben el pirata y las piezas del barco (1200 px/s durante 1 s).
const FLY_FRAMES: u16 = 60;
/// Raiz de los proyectiles (ya con el barco en `Y_TRANSFORMED`) y radio de la orbita.
const PROJECTILE_ROOT: (f32, f32) = (378.0, -43.86);
const ORBIT: f32 = 130.0;
pub(super) const SHOT_R: f32 = 30.0;
/// Caja del laser: collider 2000x128 en (-1000, 0) desde `Beam Root`.
pub(super) const BEAM_X: f32 = -510.0;
pub(super) const BEAM_Y: f32 = -64.86;
pub(super) const BEAM_HW: f32 = 1000.0;
/// Collider de la campanilla: 200x200; x segun la animacion, desde el barco (330, -69.9).
pub(super) const UVULA_HALF: (f32, f32) = (100.0, 100.0);
const UVULA_Y: f32 = -49.9;
const UVULA_IDLE: f32 = 270.0;

/// Desplazamiento x de la campanilla por cuadro desde que se pide el disparo (Steam 223312 f9507).
#[rustfmt::skip]
const UVULA_SHOOT: [f32; 33] = [
    300.0, 302.9, 307.1, 312.4, 317.5, 322.5, 326.4, 328.5, 328.5, 325.5, 318.9, 307.6, 291.0, 270.7, 248.3,
    225.2, 194.5, 163.6, 150.7, 146.4, 146.9, 151.4, 159.1, 170.2, 182.1, 196.3, 210.7, 224.8, 238.3, 250.2,
    260.0, 260.0, 260.0,
];

/// Proyectil que gira alrededor de un punto que avanza; `age` 0 = libre.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub(super) struct Orbiter {
    pub age: u16,
}

impl Slot for Orbiter {
    fn is_free(&self) -> bool {
        self.age == 0
    }
}

impl Orbiter {
    pub fn pos(&self, speed: f32, spin: f32) -> (f32, f32) {
        let s = self.age as f32 / 60.0;
        let a = -spin * s * (core::f32::consts::PI / 180.0);
        let x = PROJECTILE_ROOT.0 - ORBIT - speed * s + ORBIT * cosf(a);
        (x, PROJECTILE_ROOT.1 + ORBIT * sinf(a))
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub(super) struct BoatState {
    pub stage: u8,
    pub t: u16,
    /// Disparos que faltan de la tanda.
    left: u8,
    /// Cuadros desde `transform_start` (0 = todavia no).
    pub fly_t: u16,
    /// 1 + cuadros desde que se pidio el disparo de la campanilla.
    pub uvula_t: u16,
    /// 1 + cuadros desde que nacio el laser, y desde que se pidio apagarlo.
    pub beam_t: u16,
    pub beam_end_t: u16,
    /// Cuadros hasta poder parrear el laser otra vez.
    pub beam_cooldown: u16,
    pub shots: Pool<Orbiter, N_SHOTS>,
}

impl BoatState {
    fn to(&mut self, stage: u8) {
        (self.stage, self.t) = (stage, 0);
    }

    pub fn started(&self) -> bool {
        self.stage != BOAT_NONE
    }

    /// El barco ya subio a `Y_TRANSFORMED` y dejo de balancearse.
    pub fn raised(&self) -> bool {
        self.fly_t >= LAUNCH_AT
    }

    /// El pirata sale volando en este cuadro.
    pub fn launches(&self) -> bool {
        self.fly_t == LAUNCH_AT
    }

    /// Cuanto se ha elevado el pirata al salir volando; `None` cuando ya no esta.
    pub fn pirate_lift(&self) -> Option<f32> {
        let t = self.fly_t.saturating_sub(LAUNCH_AT);
        (t < FLY_FRAMES).then_some(20.0 * t as f32)
    }

    /// Centro de la campanilla si su collider esta puesto.
    pub fn uvula(&self) -> Option<(f32, f32)> {
        if self.fly_t <= TRANSFORMED {
            return None;
        }
        let on = match self.stage {
            BOAT_SPIT | BOAT_POST_SPIT => self.beam_end_t == 0 || !(2..5).contains(&self.beam_end_t),
            // `beam_start` la apaga en su cuadro 2
            BOAT_CHARGE => self.t < 5,
            BOAT_BEAM => self.t >= 8,
            BOAT_REST => !(1..4).contains(&self.t),
            _ => false,
        };
        let dx = match self.uvula_t {
            0 => UVULA_IDLE,
            n => *UVULA_SHOOT.get(n as usize - 1).unwrap_or(&UVULA_IDLE),
        };
        on.then_some((330.0 + dx, UVULA_Y))
    }

    /// Semialto del laser en este cuadro (crece al nacer y se cierra al apagarse).
    pub fn beam_half(&self) -> Option<f32> {
        match (self.beam_t, self.beam_end_t) {
            (0, _) => None,
            (a, 0) => Some(match a {
                1 => 5.0,
                2..=4 => 20.0,
                5..=6 => 50.0,
                _ => 64.0,
            }),
            (_, e) => match e {
                0..=4 => Some(50.0),
                5..=7 => Some(20.0),
                8..=10 => Some(5.0),
                _ => None,
            },
        }
    }

    pub fn end_beam(&mut self) {
        if self.beam_t > 0 && self.beam_end_t == 0 {
            self.beam_end_t = 1;
        }
    }

    pub fn step(&mut self, props: &super::defs::Boat) {
        if !self.started() {
            return;
        }
        self.t = self.t.saturating_add(1);
        self.beam_cooldown = self.beam_cooldown.saturating_sub(1);
        if self.fly_t > 0 {
            self.fly_t = self.fly_t.saturating_add(1);
        }
        if self.uvula_t > 0 {
            self.uvula_t += 1;
            if self.uvula_t == SHOOT_AT + 1 {
                self.shots.add(Orbiter { age: 1 });
            }
            if self.uvula_t as usize > UVULA_SHOOT.len() {
                self.uvula_t = 0;
            }
        }
        self.step_beam();
        match self.stage {
            BOAT_PAUSE if self.t >= frames(0.3) => self.to(BOAT_WINCE),
            BOAT_WINCE if self.t >= frames(props.wince) => {
                self.to(BOAT_LAUNCH);
                self.fly_t = 1;
            }
            BOAT_LAUNCH if self.t >= frames(1.0) => self.spit(props),
            BOAT_SPIT if self.t >= frames(props.attack_delay) => {
                self.uvula_t = 1;
                self.left = self.left.saturating_sub(1);
                if self.left > 0 {
                    self.to(BOAT_SPIT);
                } else {
                    self.to(BOAT_POST_SPIT);
                }
            }
            BOAT_POST_SPIT if self.t >= frames(props.post_bullets) => self.to(BOAT_CHARGE),
            BOAT_CHARGE if self.t > frames(props.beam_delay + 1.0) => {
                self.to(BOAT_BEAM);
                (self.beam_t, self.beam_end_t) = (1, 0);
            }
            BOAT_BEAM if self.t > frames(props.beam_time) => {
                self.to(BOAT_REST);
                self.end_beam();
            }
            BOAT_REST if self.t > frames(props.post_beam) => self.spit(props),
            _ => {}
        }
    }

    fn spit(&mut self, props: &super::defs::Boat) {
        self.left = props.count;
        self.to(BOAT_SPIT);
    }

    /// El laser sigue su animacion aun despues del K.O.
    pub fn step_beam(&mut self) {
        if self.beam_t > 0 {
            self.beam_t = self.beam_t.saturating_add(1);
        }
        if self.beam_end_t > 0 {
            self.beam_end_t += 1;
            if self.beam_end_t > 10 {
                (self.beam_t, self.beam_end_t) = (0, 0);
            }
        }
    }

    /// Los proyectiles se van por la izquierda (`transform.position.x < -1280`).
    pub fn step_shots(&mut self, speed: f32) {
        for s in self.shots.active_mut().iter_mut().filter(|s| s.age != 0) {
            s.age = s.age.saturating_add(1);
            if PROJECTILE_ROOT.0 - ORBIT - speed * s.age as f32 / 60.0 < -1280.0 {
                s.age = 0;
            }
        }
        self.shots.trim();
    }
}

impl PirateState {
    /// `StartBoat`: `StopAllCoroutines` del nivel y del barco (el canon calla).
    pub(super) fn start_boat(&mut self) {
        self.gunner.stop_cannon();
        self.boat.to(BOAT_PAUSE);
    }

    pub(super) fn step_boat(&mut self) {
        let Some(props) = self.props().boat.as_ref() else { return };
        // primero los que ya volaban, para que el recien nacido quede en su primer cuadro
        self.boat.step_shots(props.bullet_speed);
        self.boat.step(props);
    }
}
