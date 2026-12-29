//! Los caballitos (`DicePalaceFlyingHorseLevelMiniHorse`): cruzan de derecha a izquierda por tres carriles y vuelven por el
//! fondo, donde ya solo son dibujo. El tipo 3 lleva un jinete embozado que salta hacia arriba al pasar junto al jugador.
//! El tipo 2 dispararia a los 999 s, mucho despues de irse: en el original tampoco dispara nunca, y aqui no se porta.
use super::props::{JOCKEY_SPEED, PROX, RUN_SPEED};
use super::*;

/// Caben los del peor caso (270 px/s, 17,7 s de recorrido, con las esperas de Experto).
pub const MAX_RIDERS: usize = 20;
/// `Level.Right` + 100, y hasta donde llegan por cada lado.
const START_X: f32 = 740.0;
/// Alturas de `TopRoot`, `MidRoot` y `BottomRoot`, y las del fondo.
const LANES: [f32; 3] = [-149.0, -177.0, -214.0];
const BACK_X: f32 = -775.0;
const BACK_LANES: [f32; 3] = [2.0, -8.0, -22.0];
/// `Caddy` respecto a su caballito.
const SEAT: (f32, f32) = (10.6, 6.1);
/// Techo donde desaparece el jinete.
const CEILING: f32 = 360.0;
const CLOAKED: u8 = 3;

/// `Rider::st`: cruza, espera fuera de la pantalla y vuelve por el fondo.
pub const RUN: u8 = 1;
const TURN: u8 = 2;
pub const BACK: u8 = 3;

/// `Rider::act`: sentado, encogiendose, en el aire y ya sin jinete.
pub const SIT: u8 = 0;
pub const CROUCH: u8 = 1;
pub const LEAP: u8 = 2;
pub const GONE: u8 = 3;
/// `cloaked_attack_start`.
const CROUCH_LEN: f32 = 4.0 / 24.0;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Rider {
    pub x: f32,
    pub y: f32,
    speed: f32,
    /// Sitio del jinete; al saltar deja de seguir al caballito.
    pub jx: f32,
    pub jy: f32,
    pub hp: f32,
    /// Segundos en el clip del caballito y en el del jinete.
    pub t: f32,
    pub jt: f32,
    /// `threeProximity` y la ultima distancia medida.
    prox: f32,
    dist: f32,
    left: u16,
    /// 0 = casilla libre.
    pub st: u8,
    pub act: u8,
    pub kind: u8,
    pub lane: u8,
    /// Dibujos sorteados: `Horse` (1 o 2) y `Caddy` (1 a 3; 4 el embozado).
    pub horse: u8,
    pub caddy: u8,
    /// El jinete ya se separo.
    loose: bool,
}

impl Slot for Rider {
    fn is_free(&self) -> bool {
        self.st == 0
    }
}

impl Rider {
    fn new(rng: &mut u32, kind: u8, lane: u8, prox: f32, hp: f32) -> Rider {
        let (x, y) = (START_X, LANES[lane as usize]);
        let horse = rand_int(rng, 1, 3) as u8;
        let caddy = if kind == CLOAKED { 4 } else { rand_int(rng, 1, 4) as u8 };
        let speed = rand_range(rng, RUN_SPEED.0, RUN_SPEED.1);
        let mut r =
            Rider { x, y, speed, hp, prox, dist: f32::MAX, st: RUN, kind, lane, horse, caddy, ..Rider::default() };
        r.sit();
        r
    }

    fn sit(&mut self) {
        (self.jx, self.jy) = (self.x + SEAT.0, self.y + SEAT.1);
    }

    /// Collider del caballito.
    pub fn body(&self) -> Option<Boxed> {
        (self.st == RUN).then_some((self.x - 21.221, self.y - 12.2, 60.029, 47.548))
    }

    /// Collider del jinete. Al llegar el caballito a la izquierda se apaga, aunque ande por el aire.
    pub fn jockey(&self) -> Option<Boxed> {
        if self.st != RUN || self.act == GONE {
            return None;
        }
        Some(match self.act {
            CROUCH => areas::area(&areas::CROUCH, self.jt, (self.jx, self.jy)),
            LEAP => (self.jx + 10.0, self.jy + 170.0, 12.5, 50.0),
            _ => (self.jx - 5.09, self.jy + 10.1, 43.5, 37.97),
        })
    }

    /// `horse_three_cr`: mide antes de que el caballito se mueva y actua con la medida del cuadro anterior.
    fn think(&mut self, player_x: f32, dt: f32) {
        if self.kind != CLOAKED {
            return;
        }
        match self.act {
            SIT if self.dist > self.prox => self.dist = self.x - player_x,
            // el Animator cambia en este mismo cuadro, con el clip en 0
            SIT => (self.act, self.jt) = (CROUCH, -dt),
            LEAP => {
                self.loose = true;
                if self.jy < CEILING {
                    self.jy += JOCKEY_SPEED * dt;
                } else {
                    self.act = GONE;
                }
            }
            _ => {}
        }
    }

    /// `move_cr`.
    fn run(&mut self, dt: f32) {
        match self.st {
            RUN if self.x > -START_X => self.x -= self.speed * dt,
            RUN => {
                (self.x, self.y) = (BACK_X, BACK_LANES[self.lane as usize]);
                (self.st, self.left) = (TURN, wait_frames(1.0));
            }
            TURN if self.left > 1 => self.left -= 1,
            _ if self.x < START_X => {
                self.st = BACK;
                self.x += self.speed * dt * 0.5;
            }
            _ => self.st = 0,
        }
        if !self.loose {
            self.sit();
        }
    }

    fn step(&mut self, player_x: f32, dt: f32) {
        self.think(player_x, dt);
        self.run(dt);
    }

    fn animate(&mut self, dt: f32) {
        self.t += dt;
        self.jt += dt;
        if self.act == CROUCH && self.jt >= CROUCH_LEN - 1e-4 {
            (self.act, self.jt) = (LEAP, self.jt - CROUCH_LEN);
        }
    }

    /// Pone la velocidad que sorteo Steam a uno que acaba de salir.
    #[cfg(test)]
    pub fn set_speed(&mut self, speed: f32, dt: f32) {
        self.x += (self.speed - speed) * dt;
        self.speed = speed;
        self.sit();
    }

    pub fn hurt(&mut self, dmg: f32) {
        self.hp -= dmg;
        if self.hp < 0.0 {
            self.act = GONE;
        }
    }
}

/// `mini_horses_cr`: de donde sale el siguiente caballito.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct Track {
    left: u16,
    /// Listas sorteadas (tipos y esperas).
    lists: (u8, u8),
    /// Turnos de tipo, espera y distancia.
    turn: (u8, u8, u8),
    lane: u8,
}

impl Track {
    pub fn new(p: &Props, rng: &mut u32) -> Track {
        let pick = |rng: &mut u32, n: usize| rand_int(rng, 0, n as i32) as u8;
        let lists = (pick(rng, p.types.len()), pick(rng, p.delays.len()));
        let turn = (
            pick(rng, p.types[lists.0 as usize].len()),
            pick(rng, p.delays[lists.1 as usize].len()),
            pick(rng, PROX.len()),
        );
        Track { left: 0, lists, turn, lane: 0 }
    }

    /// Repite el sorteo de una pelea de Steam.
    #[cfg(test)]
    pub fn replay(&mut self, lists: (u8, u8), turn: (u8, u8, u8)) {
        (self.lists, self.turn) = (lists, turn);
    }

    /// Cuadros que faltan para el siguiente.
    #[cfg(test)]
    pub fn left(&self) -> u16 {
        self.left
    }

    #[cfg(test)]
    pub fn hold_for(&mut self, frames: u16) {
        self.left = frames;
    }
}

impl HorseState {
    /// Suelta el que toque; ese da su primer paso en el mismo cuadro.
    pub(super) fn step_track(&mut self, rng: &mut u32, player_x: f32, dt: f32) {
        self.track.left = self.track.left.saturating_sub(1);
        if self.track.left > 0 {
            return;
        }
        let p = self.props();
        let k = &mut self.track;
        let (types, delays) = (p.types[k.lists.0 as usize], p.delays[k.lists.1 as usize]);
        let kind = types[k.turn.0 as usize];
        let mut prox = 0.0;
        if kind == CLOAKED {
            prox = PROX[k.turn.2 as usize];
            k.turn.2 = (k.turn.2 + 1) % PROX.len() as u8;
        }
        let mut rider = Rider::new(rng, kind, k.lane, prox, p.jockey_hp);
        k.left = wait_frames(delays[k.turn.1 as usize]).max(1);
        k.turn.1 = (k.turn.1 + 1) % delays.len() as u8;
        k.turn.0 += 1;
        if k.turn.0 as usize == types.len() {
            // fin de la lista: el `while` da un `yield return null` de mas
            (k.turn.0, k.left) = (0, k.left + 1);
        }
        k.lane = (k.lane + 1) % LANES.len() as u8;
        rider.step(player_x, dt);
        self.riders.add(rider);
    }

    pub(super) fn step_riders(&mut self, player_x: f32, dt: f32) {
        for r in self.riders.active_mut().iter_mut().filter(|r| r.st != 0) {
            r.step(player_x, dt);
            r.animate(dt);
        }
        self.riders.trim();
    }
}
