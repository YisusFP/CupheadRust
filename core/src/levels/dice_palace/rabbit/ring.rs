//! El circulo de siete calaveras (`orbs_cr`, `collapse_cr` y `kill_orbs_cr`): gira alrededor del jugador, se endereza y se
//! cierra sobre el sitio donde lo dejo.
use super::props::{DIAMETER, GAPS, SPIN_SPEED};
use super::*;
use crate::math::{cosf, sinf};
use core::f32::consts::PI;

pub const N_ORBS: usize = 7;
/// Sitios del circulo, contando el hueco.
const PLACES: u8 = 8;
/// `CircleCollider2D` de `Rabbit_Orb`.
pub const ORB_R: f32 = 26.0;
const RADIUS: f32 = DIAMETER / 2.0;
/// `explodeDist`.
const BURST_AT: f32 = DIAMETER * 0.1;
/// Se considera derecho a 5 grados o menos.
const STRAIGHT: f32 = 5.0;
/// Alfa con el que nacen; suben a 1 en `OrbAppearTime` (2 s para toda la escala).
const BIRTH_ALPHA: f32 = 0.2;
/// `kill_orbs_cr`: rapidez y duracion.
const FLING: (f32, f32) = (2500.0, 1.0);

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug, Default)]
pub enum Stage {
    #[default]
    Off,
    /// Gira mientras el conejo ataca.
    Spin,
    /// Sigue girando hasta quedar derecho.
    Align,
    Collapse,
    /// El conejo cayo: salen volando.
    Fling,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Ring {
    pub x: f32,
    pub y: f32,
    /// Grados que lleva girados, a favor del reloj (-180 a 180).
    pub turn: f32,
    pub radius: f32,
    /// Radio del cuadro siguiente al cerrarse.
    next: f32,
    pub alpha: f32,
    /// Segundos desde que aparecio (el clip de las calaveras).
    pub t: f32,
    /// Lo que quedo inclinado cada dibujo al enderezar el circulo de golpe (grados, contra el reloj).
    pub tilt: f32,
    /// `kill_orbs_cr`: distancia recorrida, segundos y rumbo de cada una.
    flown: f32,
    fling_t: f32,
    heading: [u16; N_ORBS],
    pub gap: u8,
    pub stage: Stage,
    /// Colliders encendidos.
    pub solid: bool,
}

impl Ring {
    /// `safe`: numero de `safeZoneString`. `rotation`: `initialRotation`, contra el reloj.
    pub fn new(safe: u8, rotation: f32, player: (f32, f32)) -> Ring {
        let mut ring = Ring {
            turn: -rotation,
            radius: RADIUS,
            alpha: BIRTH_ALPHA,
            gap: GAPS[safe as usize],
            stage: Stage::Spin,
            ..Ring::default()
        };
        // la corrutina da su primera vuelta en el mismo cuadro
        ring.spin(Some(player));
        ring.fade();
        ring
    }

    /// Un `WaitForFixedUpdate`: sigue al centro del jugador (si vive) y gira.
    fn spin(&mut self, player: Option<(f32, f32)>) {
        if let Some(at) = player {
            (self.x, self.y) = at;
        }
        let turn = crate::math::wrap_degrees(self.turn + SPIN_SPEED * UNITY_DT);
        self.turn = if turn > 180.0 { turn - 360.0 } else { turn };
    }

    fn fade(&mut self) {
        self.alpha += UNITY_DT / 2.0;
        self.solid |= self.alpha >= 1.0;
    }

    /// Un cuadro. Devuelve `true` al acabar de cerrarse, que es cuando estalla.
    pub fn step(&mut self, attacking: bool, player: Option<(f32, f32)>, speed: f32, dt: f32) -> bool {
        self.t += dt;
        if self.stage == Stage::Spin {
            if attacking {
                self.spin(player);
                self.fade();
                return false;
            }
            (self.stage, self.solid) = (Stage::Align, true);
        }
        match self.stage {
            Stage::Align if self.turn.abs() > STRAIGHT => self.spin(player),
            Stage::Align => {
                (self.tilt, self.turn) = (self.turn, 0.0);
                (self.stage, self.next) = (Stage::Collapse, RADIUS);
                self.close(speed, dt);
            }
            Stage::Collapse if self.next < BURST_AT => {
                self.stage = Stage::Off;
                return true;
            }
            Stage::Collapse => self.close(speed, dt),
            Stage::Fling => {
                self.fling_t += dt;
                self.flown += FLING.0 * UNITY_DT;
                if self.fling_t >= FLING.1 {
                    self.stage = Stage::Off;
                }
            }
            _ => {}
        }
        false
    }

    /// Una vuelta de `collapse_cr`; el centro ya no sigue al jugador.
    fn close(&mut self, speed: f32, dt: f32) {
        self.radius = self.next;
        self.next -= speed * dt;
    }

    /// `kill_orbs_cr`.
    pub fn fling(&mut self, rng: &mut u32) {
        if self.stage != Stage::Off {
            (self.stage, self.solid) = (Stage::Fling, false);
            self.heading = core::array::from_fn(|_| rand_int(rng, 0, 360) as u16);
        }
    }

    /// Las siete calaveras: sitio y si es dorada.
    pub fn orbs(&self) -> impl Iterator<Item = (f32, f32, bool)> + '_ {
        let places = (0..PLACES).filter(|&i| i != self.gap && self.stage != Stage::Off);
        places.enumerate().map(|(n, i)| {
            let a = (45.0 * i as f32 + self.turn) * (PI / 180.0);
            let h = self.heading[n] as f32 * (PI / 180.0);
            let x = self.x + self.radius * sinf(a) + self.flown * cosf(h);
            let y = self.y + self.radius * cosf(a) + self.flown * sinf(h);
            (x, y, i % 2 == 1)
        })
    }
}
