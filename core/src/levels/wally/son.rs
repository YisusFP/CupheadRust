//! `FlyingBirdLevelSmallBird`: el hijo de Wally. Cruza la pantalla, dispara un laser rosa y gira una orbita de
//! huevos con puas que se abre y se cierra.
use super::props::REVIVAL;
use super::shots::Kind;
use super::*;
use crate::levels::path::Path;
use crate::math::{cosf, sinf};
use core::f32::consts::PI;

/// `SmallBird::st`.
pub const OFF: u8 = 0;
pub const ALIVE: u8 = 1;
pub const DYING: u8 = 2;
pub const LEAVING: u8 = 3;

/// `SmallBird::clip`, en el orden de `WallySonClip` en `ffi_core.h`.
pub const FLY: u8 = 0;
pub const TURN: u8 = 1;
pub const SHOOT: u8 = 2;
pub const DIE: u8 = 3;
const TURN_SECS: f32 = 0.25;
const SHOOT_SECS: f32 = 0.8333;
/// `ShootProjectile`.
const FIRE: f32 = 0.5;

/// `start_cr`: al segundo salen los huevos (en Steam, 58 cuadros) y al siguiente empieza a moverse. `leave_cr` espera
/// otro.
const EGGS_AT: f32 = 58.0 / 60.0;
const START: f32 = 2.0;
const DEATH_WAIT: f32 = 1.0;
/// Borde de la pantalla mas media anchura de su sprite.
const EXIT_X: f32 = 640.0 + 193.0;
const RIGHT_X: f32 = 520.0;
const TOP_Y: f32 = 260.0;
const BOTTOM_Y: f32 = -230.0;
/// `BulletRoot` mirando a la izquierda.
const MUZZLE: (f32, f32) = (-140.0, -17.0);
/// Contenedor de los huevos respecto al hijo, y su radio.
const EGGS_Y: f32 = -65.0;
pub const EGG_R: f32 = 34.0;

/// Tramo de ida o vuelta: origen, destino, reloj y duracion.
#[derive(Clone, Copy, Default)]
struct Leg {
    from: f32,
    to: f32,
    t: f32,
    secs: f32,
}

impl Leg {
    fn new(from: f32, to: f32, secs: f32) -> Self {
        Leg { from, to, t: 0.0, secs }
    }

    /// Avanza; devuelve donde va y si llego.
    fn step(&mut self, dt: f32) -> (f32, bool) {
        self.t += dt;
        let p = (self.t / self.secs.max(dt)).min(1.0);
        (self.from + (self.to - self.from) * Ease::InOutSine.apply(p), p >= 1.0)
    }
}

/// El vuelo de lado a lado: cruzando, recien llegado al extremo, o esperando a terminar de girar.
#[derive(Clone, Copy, Default, PartialEq)]
enum Edge {
    #[default]
    Away,
    Reached,
    Turning,
}

#[derive(Clone, Copy, Default)]
pub struct SonBird {
    pub st: u8,
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// 1 mira a la izquierda, -1 a la derecha.
    pub dir: f32,
    pub clip: u8,
    pub clip_t: f32,
    x_leg: Leg,
    y_leg: Leg,
    edge: Edge,
    /// Segundos para el proximo disparo; ya pedido, sale en cuanto acabe de girar.
    wait: f32,
    shoot_asked: bool,
    /// Reloj de la orbita (< 0 = sin huevos).
    eggs_t: f32,
}

impl SonBird {
    pub fn fighting(&self) -> bool {
        self.st == ALIVE
    }

    /// Balanceo del sprite (`transform` hijo), que se lleva la caja. Al morir vuelve a su sitio.
    pub fn bob(&self) -> f32 {
        match self.st {
            ALIVE if self.t < 1.0 => 10.0 * sinf(PI * 0.5 * self.t),
            ALIVE => 10.0 * cosf(PI * (self.t - 1.0)),
            _ => 0.0,
        }
    }

    fn play(&mut self, clip: u8) {
        (self.clip, self.clip_t) = (clip, 0.0);
    }

    /// `turn_cr`: se da la vuelta al instante y corre el clip. No hace nada si ya mira para alla.
    fn turn_to(&mut self, dir: f32) {
        if self.dir != dir {
            self.dir = dir;
            self.play(TURN);
        }
    }

    pub fn step_clip(&mut self, dt: f32) {
        self.clip_t += dt;
        let over = match self.clip {
            TURN => self.clip_t >= TURN_SECS,
            SHOOT => self.clip_t >= SHOOT_SECS,
            _ => false,
        };
        if over {
            self.play(FLY);
        }
    }
}

impl WallyState {
    /// `StartPattern(bird position)`.
    pub(super) fn spawn_son(&mut self, rng: &mut u32) {
        let p = self.props().son;
        let (x, y) = (self.x, self.y);
        let (y_to, y_secs) =
            if rand_bool(rng) { (TOP_Y, p.time_y) } else { (BOTTOM_Y, p.time_y - (BOTTOM_Y - y) / (TOP_Y - BOTTOM_Y)) };
        self.son = SonBird {
            st: ALIVE,
            x,
            y,
            dir: 1.0,
            x_leg: Leg::new(x, p.min_x, p.time_x),
            y_leg: Leg::new(y, y_to, y_secs),
            wait: uwait(p.shot_delay),
            eggs_t: -1.0,
            ..SonBird::default()
        };
    }

    /// Cambio a `BirdRevival` (o K.O. en Simple): se rompe la orbita y, si no es el final, se va entre explosiones.
    pub(super) fn kill_son(&mut self) {
        (self.son.st, self.son.t, self.son.dir) = (DYING, 0.0, 1.0);
        self.son.play(DIE);
        self.bursts.start();
    }

    /// Centros de los huevos en orbita; tras la muerte se quedan donde estaban mientras se rompen.
    pub(super) fn son_eggs(&self) -> [Option<(f32, f32)>; 6] {
        let mut out = [None; 6];
        let s = &self.son;
        if s.st == OFF || s.eggs_t < 0.0 {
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
        if self.son.st == OFF {
            return;
        }
        self.son.t += dt;
        if self.son.st == ALIVE {
            return self.step_son_fight(player, dt);
        }
        self.son.step_clip(dt);
        if self.bursts.step(state, (self.son.x, self.son.y + SON_BURST.0), SON_BURST.1, dt) {
            state.enemy.hit_flash = HIT_FLASH_TIME;
        }
        if self.son.st == DYING && self.son.t >= DEATH_WAIT {
            let edge = if self.son.x > 0.0 { EXIT_X } else { -EXIT_X };
            self.son.x_leg = Leg::new(self.son.x, edge, self.props().son.leave);
            (self.son.st, self.son.eggs_t) = (LEAVING, -1.0);
        } else if self.son.st == LEAVING {
            let (x, done) = self.son.x_leg.step(dt);
            self.son.x = x;
            if done {
                self.son.st = OFF;
                if self.state_id() == REVIVAL {
                    self.start_revival();
                }
            }
        }
    }

    fn step_son_fight(&mut self, player: (f32, f32), dt: f32) {
        let p = self.props().son;
        let s = &mut self.son;
        if s.eggs_t >= 0.0 {
            s.eggs_t += dt;
        } else if s.t >= EGGS_AT {
            s.eggs_t = 0.0;
        }
        if s.t < START {
            return s.step_clip(dt);
        }
        // moveX_cr: al cuadro siguiente de llegar gira, y no arranca hasta terminar el giro
        match s.edge {
            Edge::Away => {
                let (x, done) = s.x_leg.step(dt);
                s.x = x;
                if done {
                    s.edge = Edge::Reached;
                }
            }
            Edge::Reached => {
                s.turn_to(if s.x_leg.to == p.min_x { -1.0 } else { 1.0 });
                s.edge = Edge::Turning;
            }
            Edge::Turning if s.clip != TURN => {
                let to = if s.x_leg.to == p.min_x { RIGHT_X } else { p.min_x };
                (s.x_leg, s.edge) = (Leg::new(s.x, to, p.time_x), Edge::Away);
            }
            Edge::Turning => {}
        }
        let (y, done) = s.y_leg.step(dt);
        s.y = y;
        if done {
            let to = if s.y_leg.to == TOP_Y { BOTTOM_Y } else { TOP_Y };
            s.y_leg = Leg::new(y, to, p.time_y);
        }
        // shooting_cr: cada shotDelay se vuelve hacia el jugador y dispara
        if !s.shoot_asked && expired(&mut s.wait, dt) {
            s.turn_to(if player.0 > s.x { -1.0 } else { 1.0 });
            s.shoot_asked = true;
        }
        if s.shoot_asked && s.clip == FLY {
            (s.shoot_asked, s.wait) = (false, uwait(p.shot_delay));
            s.play(SHOOT);
        }
        let before = s.clip_t;
        let shooting = s.clip == SHOOT;
        s.step_clip(dt);
        if shooting && s.clip == SHOOT && before < FIRE && s.clip_t >= FIRE {
            let from = (s.x + MUZZLE.0 * s.dir, s.y + MUZZLE.1 + s.bob());
            let (ux, uy) = crate::levels::proj::unit_to(from.0, from.1, player.0, player.1);
            self.spawn_shot(Kind::SonLaser, from.0, from.1, ux * p.shot_speed, uy * p.shot_speed);
        }
    }
}
