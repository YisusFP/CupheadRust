//! `FlyingBirdLevelSmallBird`: el hijo de Wally. Cruza la pantalla, dispara un laser rosa y gira una orbita de
//! huevos con puas que se abre y se cierra.
use super::props::REVIVAL;
use super::shots::Kind;
use super::*;
use crate::levels::path::Path;
use crate::math::cosf;
use core::f32::consts::PI;

/// `SmallBird::st`.
pub const OFF: u8 = 0;
pub const ALIVE: u8 = 1;
pub const DYING: u8 = 2;
pub const LEAVING: u8 = 3;

/// `ShootProjectile` y duracion del clip `small_bird_shoot`.
const SHOOT_EVENT: f32 = 0.5;
const SHOOT_LEN: f32 = 0.8333;
/// Muerte antes de irse: con `leave` da los 184 cuadros medidos hasta que asoma la camilla.
const DEATH_WAIT: f32 = 64.0 / 60.0;
/// Empieza a moverse, salen los huevos y sus colliders (cuadros desde que aparece).
const START: f32 = 95.0 / 60.0;
const EGGS_AT: f32 = 34.0 / 60.0;
const EGGS_LIVE: f32 = 102.0 / 60.0;
/// Espera del giro `bird_turn` en cada extremo, izquierdo y derecho.
const TURN: (f32, f32) = (17.0 / 60.0, 14.0 / 60.0);
const RIGHT_X: f32 = 520.0;
const TOP_Y: f32 = 260.0;
const BOTTOM_Y: f32 = -230.0;
/// `BulletRoot` mirando a la izquierda.
const MUZZLE: (f32, f32) = (-140.0, -17.0);
/// Contenedor de los huevos respecto al hijo, y su radio.
const EGGS_Y: f32 = -65.0;
pub const EGG_R: f32 = 34.0;

#[derive(Clone, Copy, Default)]
pub struct SonBird {
    pub st: u8,
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// 1 mira a la izquierda, -1 a la derecha.
    pub dir: f32,
    /// Tramo horizontal y vertical: origen, destino, reloj y duracion.
    x_leg: (f32, f32, f32, f32),
    y_leg: (f32, f32, f32, f32),
    /// Segundos para el proximo disparo y, si hay uno en curso, reloj de su clip (< 0 = no).
    wait: f32,
    pub shoot_t: f32,
    /// Reloj de la orbita (< 0 = sin huevos).
    pub eggs_t: f32,
}

impl SonBird {
    pub fn fighting(&self) -> bool {
        self.st == ALIVE
    }

    /// Balanceo del sprite (`transform` hijo), que se lleva la caja.
    pub fn bob(&self) -> f32 {
        if self.t < 1.0 { 10.0 * Ease::InOutSine.apply(self.t) } else { 10.0 * cosf(PI * (self.t - 1.0)) }
    }
}

fn leg(l: &mut (f32, f32, f32, f32), dt: f32) -> (f32, bool) {
    l.2 += dt;
    let p = (l.2.max(0.0) / l.3.max(dt)).min(1.0);
    (l.0 + (l.1 - l.0) * Ease::InOutSine.apply(p), p >= 1.0)
}

impl WallyState {
    /// `StartPattern(bird position)`.
    pub(super) fn spawn_son(&mut self, rng: &mut u32) {
        let p = self.props().son;
        let (x, y) = (self.x, self.y);
        let y_to = if rand_bool(rng) { TOP_Y } else { BOTTOM_Y };
        let y_secs = if y_to == TOP_Y { p.time_y } else { p.time_y - (BOTTOM_Y - y) / (TOP_Y - BOTTOM_Y) };
        self.son = SonBird {
            st: ALIVE,
            x,
            y,
            t: 0.0,
            dir: 1.0,
            x_leg: (x, p.min_x, 0.0, p.time_x),
            y_leg: (y, y_to, 0.0, y_secs),
            wait: 2.0 + uwait(p.shot_delay),
            shoot_t: -1.0,
            eggs_t: -1.0,
        };
    }

    /// Cambio a `BirdRevival` (o K.O. en Simple): explota la orbita y el hijo se va.
    pub(super) fn kill_son(&mut self, state: &mut GameState) {
        for (x, y) in self.son_eggs().into_iter().flatten() {
            boom(state, x, y);
        }
        (self.son.st, self.son.t, self.son.eggs_t, self.son.shoot_t) = (DYING, 0.0, -1.0, -1.0);
    }

    /// Centros de los huevos en orbita.
    pub(super) fn son_eggs(&self) -> [Option<(f32, f32)>; 6] {
        let mut out = [None; 6];
        let s = &self.son;
        if s.st != ALIVE || s.eggs_t < 0.0 || s.t < EGGS_LIVE - 1e-4 {
            return out;
        }
        let p = self.props().son;
        let k = s.eggs_t / p.egg_move;
        let (lo, hi) = p.range;
        let r = if k < 1.0 {
            let inv = 1.0 - k;
            hi * (1.0 - inv * inv * inv)
        } else {
            let c = (k - 1.0) % 2.0;
            let (from, to) = if c < 1.0 { (hi, lo) } else { (lo, hi) };
            from + (to - from) * Ease::InOutSine.apply(c % 1.0)
        };
        let n = p.eggs.min(6);
        for (i, o) in out.iter_mut().enumerate().take(n as usize) {
            let orbit = Orbit::circle(s.x, s.y + EGGS_Y, r, 360.0 / p.spin).with_phase(360.0 * i as f32 / n as f32);
            *o = Some(orbit.at(s.eggs_t));
        }
        out
    }

    pub(super) fn step_son(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        match self.son.st {
            ALIVE => self.step_son_fight(player, dt),
            DYING => {
                self.son.t += dt;
                if self.son.t >= DEATH_WAIT {
                    let edge = if self.son.dir > 0.0 { -700.0 } else { 700.0 };
                    self.son.x_leg = (self.son.x, edge, 0.0, self.props().son.leave);
                    self.son.st = LEAVING;
                    boom(state, self.son.x, self.son.y);
                }
            }
            LEAVING => {
                let (x, done) = leg(&mut self.son.x_leg, dt);
                self.son.x = x;
                if done {
                    self.son.st = OFF;
                    if self.state_id() == REVIVAL {
                        self.start_revival();
                    }
                }
            }
            _ => {}
        }
    }

    fn step_son_fight(&mut self, player: (f32, f32), dt: f32) {
        let p = self.props().son;
        self.son.t += dt;
        if self.son.eggs_t >= 0.0 {
            self.son.eggs_t += dt;
        } else if self.son.t >= EGGS_AT {
            self.son.eggs_t = 0.0;
        }
        if self.son.t <= START + 1e-4 {
            return;
        }
        let (x, done) = leg(&mut self.son.x_leg, dt);
        self.son.x = x;
        if done {
            let to = if self.son.x_leg.1 == p.min_x { RIGHT_X } else { p.min_x };
            let turn = if to > x { TURN.0 } else { TURN.1 };
            self.son.x_leg = (x, to, -turn, p.time_x);
            self.son.dir = if to > x { -1.0 } else { 1.0 };
        }
        let (y, done) = leg(&mut self.son.y_leg, dt);
        self.son.y = y;
        if done {
            let to = if self.son.y_leg.1 == TOP_Y { BOTTOM_Y } else { TOP_Y };
            self.son.y_leg = (y, to, 0.0, p.time_y);
        }
        if self.son.shoot_t >= 0.0 {
            let prev = self.son.shoot_t;
            self.son.shoot_t += dt;
            if prev < SHOOT_EVENT && self.son.shoot_t >= SHOOT_EVENT {
                let from = (self.son.x + MUZZLE.0 * self.son.dir, self.son.y + MUZZLE.1 + self.son.bob());
                let (ux, uy) = crate::levels::proj::unit_to(from.0, from.1, player.0, player.1);
                self.spawn_shot(Kind::SonLaser, from.0, from.1, ux * p.shot_speed, uy * p.shot_speed);
            }
            if self.son.shoot_t >= SHOOT_LEN {
                // la pausa corre desde el disparo: entre lasers pasan ~450 cuadros
                (self.son.shoot_t, self.son.wait) = (-1.0, uwait(p.shot_delay - (SHOOT_LEN - SHOOT_EVENT)));
            }
        } else if expired(&mut self.son.wait, dt) {
            // gira si el jugador quedo a su espalda
            self.son.dir = if player.0 > self.son.x { -1.0 } else { 1.0 };
            self.son.shoot_t = 0.0;
        }
    }
}
