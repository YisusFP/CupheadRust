//! Fase 3 (`ClownLevelClownHorse`, `ClownLevelHorseshoe`): el caballo baja del techo por un lado y escupe herraduras.
//! Las verdes cruzan ondulando, una tras otra; las doradas salen de la pantalla y caen en columnas que dejan un hueco.
//!
//! Todo un ataque se escribe de una vez en `ClownState::script` cuando el caballo llega a su altura.
use super::super::seq::uwait;
use super::*;
use core::f32::consts::{FRAC_PI_2, TAU};

/// Escondido sobre el techo (`startPos.y`).
pub(super) const HIDDEN_Y: f32 = 860.0;
/// `640 - HorseXPosOffset`.
const SIDE_X: f32 = 440.0;
pub(super) const CEILING: f32 = 360.0;
/// `projectileRoot` respecto del caballo.
const MOUTH: (f32, f32) = (159.0, -185.0);
pub(super) const SHOE_R: f32 = 37.85;
/// `wave_cr`: 900 px/s de vaiven con el angulo adelantado 30 radianes.
const WAVE_PUSH: f32 = 900.0;
const WAVE_LEAD: f32 = 30.0;
/// `WaveBulletDelay`.
const GREEN_EVERY: f32 = 0.3;
/// Las doradas dan la vuelta fuera de la pantalla y regresan a esta altura.
const EDGE_X: f32 = 740.0;
const DROP_Y: f32 = 260.0;
const MAX_COLS: usize = 8;

/// Eventos de `script`: `a` y `b` segun el tipo.
const EV_GREEN: u8 = 1; // a = sentido de la onda (±1), b = 1 si es rosa
const EV_GOLD: u8 = 2; // a = columna, b = espera antes de caer
const EV_LEAVE: u8 = 3;
const EV_SHUT: u8 = 4; // `Spit` = false

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub(super) enum Move {
    Down,
    Attack,
    Up,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Horse {
    pub(super) act: Move,
    pub wave: bool,
    pub(super) rest_y: f32,
    wave_y: f32,
    types: Cue,
    pink: Cue,
    cols: PatternDeck,
}

impl Horse {
    pub fn new(props: &Props, rng: &mut u32) -> Self {
        let p = &props.horse;
        Horse {
            act: Move::Down,
            wave: false,
            rest_y: 0.0,
            wave_y: p.wave_y[rand_int(rng, 0, p.wave_y.len() as i32) as usize],
            types: Cue::start(props::HORSE_TYPES, rng),
            pink: Cue::start_every(p.wave_pink, p.wave_count, rng),
            cols: deck_from_random(p.drop_cols.len(), rng),
        }
    }
}

/// Una herradura dorada: su recorrido entero se conoce desde que sale.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct GoldShoe {
    alive: bool,
    pub(super) from: (f32, f32),
    /// Columna donde cae, y cuanto espera sobre ella.
    pub(super) col: f32,
    pub(super) hold: f32,
    t: f32,
    pub x: f32,
    pub y: f32,
}

impl Slot for GoldShoe {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

impl GoldShoe {
    /// `ClownPiece::act`: se va, vuelve por arriba, espera sobre su columna o cae.
    pub(super) fn act(&self) -> u8 {
        match () {
            _ if self.y == self.from.1 => 0,
            _ if self.y < DROP_Y => 3,
            _ => 1 + (self.x == self.col) as u8,
        }
    }

    /// `move_to_drop_point_cr`: sale por el lado contrario, espera, vuelve por arriba hasta su columna y cae.
    pub(super) fn path(&self, p: &props::HorseProps) -> Waypoints<7> {
        let edge = if self.from.0 > 0.0 { -EDGE_X } else { EDGE_X };
        let across = |a: f32, b: f32| (a - b).abs() / p.drop_speed;
        let (top, over) = ((edge, DROP_Y), (self.col, DROP_Y));
        let points = [self.from, (edge, self.from.1), top, top, over, over, (self.col, FLOOR)];
        let secs = [
            across(self.from.0, edge),
            0.0, // reaparece arriba
            uwait(p.drop_delay),
            across(edge, self.col),
            uwait(self.hold),
            (DROP_Y - FLOOR) / p.drop_fall,
        ];
        Waypoints::timed(&points, &secs, PathMode::Clamp)
    }
}

/// `wave_cr` integrada: una onda que arranca a mitad de su vuelta. El reloj de la bala ya va adelantado.
pub(super) fn green_motion(p: &Proj, freq: f32) -> Motion {
    let amplitude = WAVE_PUSH / freq;
    Motion::Wave { amplitude: if p.vx < 0.0 { -amplitude } else { amplitude }, freq: freq / TAU }
}

impl ClownState {
    pub(super) fn enter_horse(&mut self, rng: &mut u32) {
        self.horse = Horse::new(self.props(), rng);
        self.next_horse(rng);
    }

    /// `select_horse_cr` y `SelectStartPos`: elige ataque y lado, y vuelve a asomarse.
    fn next_horse(&mut self, rng: &mut u32) {
        let p = &self.props().horse;
        self.horse.wave = self.horse.types.next(props::HORSE_TYPES) == "W";
        self.horse.rest_y = CEILING - if self.horse.wave { self.horse.wave_y } else { p.drop_y };
        self.horse.act = Move::Down;
        self.scale = if rand_bool(rng) { -1.0 } else { 1.0 };
        (self.x, self.y) = (SIDE_X * self.scale, HIDDEN_Y);
    }

    pub(super) fn step_horse(&mut self, rng: &mut u32, dt: f32) {
        let step = self.props().horse.speed * dt;
        match self.horse.act {
            Move::Down => {
                self.y = (self.y - step).max(self.horse.rest_y);
                if self.y == self.horse.rest_y {
                    self.horse.act = Move::Attack;
                    self.script.clear();
                    if self.horse.wave { self.write_wave(rng) } else { self.write_drop(rng) }
                }
            }
            Move::Attack => {
                self.script.advance(dt);
                while let Some(e) = self.script.pop_due() {
                    match e.kind {
                        EV_GREEN => {
                            self.attack.hold(f32::INFINITY);
                            self.spit_green(e.a, e.b > 0.0);
                        }
                        EV_GOLD => {
                            self.attack.hold(f32::INFINITY);
                            self.spit_gold(e.a, e.b);
                        }
                        EV_SHUT => self.attack.stop(),
                        _ => self.horse.act = Move::Up,
                    }
                }
            }
            Move::Up => {
                self.y = (self.y + step).min(HIDDEN_Y);
                if self.y == HIDDEN_Y {
                    self.next_horse(rng);
                }
            }
        }
    }

    /// Tandas de herraduras en fila; las de una tanda ondulan igual.
    fn write_wave(&mut self, rng: &mut u32) {
        let (p, mut t) = (&self.props().horse, 0.0);
        for _ in 0..p.wave_repeat {
            let side = if rand_bool(rng) { 1.0 } else { -1.0 };
            for _ in 0..p.wave_count {
                let pink = self.horse.pink.next(p.wave_pink) == "P";
                self.script.push(t, EV_GREEN, side, pink as u8 as f32);
                t += uwait(GREEN_EVERY);
            }
            self.script.push(t, EV_SHUT, 0.0, 0.0);
            t += uwait(p.wave_delay);
        }
        self.script.push(t + uwait(props::WAVE_HESITATE), EV_LEAVE, 0.0, 0.0);
    }

    /// Una herradura por columna, de la mas cercana a la mas lejana. Caen en desorden: dos, una, dos, una...
    fn write_drop(&mut self, rng: &mut u32) {
        let p = &self.props().horse;
        let (mut cols, mut n) = ([0.0; MAX_COLS], 0);
        for (slot, col) in cols.iter_mut().zip(script::nums(p.drop_cols[self.horse.cols.next(rng) as usize])) {
            *slot = col;
            n += 1;
        }
        let mut hold = [0.0; MAX_COLS];
        let (mut order, mut wait) = (PatternDeck::new(n as u8, DeckMode::Bag), p.drop_delay);
        for i in 0..n {
            if i % 3 != 1 {
                wait += rand_range(rng, 0.1, 0.2); // la segunda de cada par cae con la primera
            }
            hold[order.next(rng) as usize] = wait;
        }
        let mut t = 0.0;
        for i in 0..n {
            self.script.push(t, EV_GOLD, cols[i], hold[i]);
            if i + 1 < n {
                t += uwait((cols[i + 1] - cols[i]) / p.drop_speed);
            }
        }
        self.script.push(t, EV_SHUT, 0.0, 0.0);
        t += uwait(p.drop_after) + uwait(p.drop_hesitate);
        self.script.push(t, EV_LEAVE, 0.0, 0.0);
    }

    fn mouth(&self) -> (f32, f32) {
        (self.x - MOUTH.0 * self.scale, self.y + MOUTH.1)
    }

    pub(super) fn spit_green(&mut self, side: f32, pink: bool) {
        let p = &self.props().horse;
        let (x, y) = self.mouth();
        // angulo inicial de la onda, llevado a una vuelta para no perder precision
        let lead = (side * WAVE_LEAD - FRAC_PI_2) / TAU;
        // y medio cuadro mas: la corrutina avanza el angulo antes de moverla
        let t = (lead - crate::math::floorf(lead)) * TAU / p.wave_freq + 1.0 / 120.0;
        let vx = -self.scale * p.wave_speed;
        self.shots.add(Proj { kind: 1 + pink as u8, tag: GREEN, x, y, vx, r: SHOE_R, t, ..Proj::default() });
    }

    pub(super) fn spit_gold(&mut self, col: f32, hold: f32) {
        let from = self.mouth();
        let col = self.scale * (640.0 - col);
        self.gold.add(GoldShoe { alive: true, from, col, hold, t: 0.0, x: from.0, y: from.1 });
    }

    pub(super) fn step_gold(&mut self, dt: f32) {
        let p = &self.props().horse;
        for s in self.gold.active_mut().iter_mut().filter(|s| s.alive) {
            s.t += dt;
            let path = s.path(p);
            (s.x, s.y) = path.at(s.t);
            s.alive = !path.done(s.t);
        }
        self.gold.trim();
    }

    /// Focos, herraduras verdes y pelotas.
    pub(super) fn step_shots(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        let freq = self.props().horse.wave_freq;
        for p in self.shots.active_mut().iter_mut().filter(|p| p.kind != 0) {
            let motion = match p.tag {
                BULB => car::BULB_FALL,
                GREEN => green_motion(p, freq),
                _ => Motion::Linear,
            };
            if p.tag == BALL && p.t < -TICK_EPS {
                p.t += dt; // la pelota espera quieta antes de salir
                continue;
            }
            p.step(&motion, player, FLOOR, dt);
            if p.tag == BULB && p.y <= FLOOR {
                p.kind = 0;
                state.sfx_flags |= SFX_WORM_EXPLODE;
            } else if p.x.abs() > if p.tag == GREEN { 690.0 } else { 900.0 } || p.y < -400.0 || p.y > 600.0 {
                p.kind = 0;
            }
        }
        self.shots.trim();
    }
}
