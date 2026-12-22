//! Fase de la casa (`FlyingBirdLevelBird`): el cuco flota arriba y abajo, escupe huevos, dispara tres laseres,
//! toca el silbato y suelta abanicos de plumas. Las duraciones son las de sus clips.
use super::props::*;
use super::shots::Kind;
use super::*;
use crate::math::{cosf, sinf};
use core::f32::consts::PI;

/// Clips de `anim_level_flying_bird_bird_*` y sus eventos.
const INTRO_LEN: f32 = 1.333;
const SPIT_EVENT: f32 = 0.2083;
const SPIT_LEN: f32 = 0.7083;
const LASER_EVENT: f32 = 1.0417;
const LASER_LEN: f32 = 127.0 / 60.0;
const WHISTLE_LEN: f32 = 137.0 / 60.0;
const FEATHERS_IN: f32 = 26.0 / 60.0;
const FEATHERS_OUT: f32 = 8.0 / 60.0;
const FEATHERS_REST: f32 = 41.0 / 60.0;
/// `EggRoot` y `LasersRoot` (con su giro) respecto al pajaro.
const EGG_ROOT: (f32, f32) = (-285.0, -125.0);
const LASER_ROOTS: [(f32, f32, f32); 3] = [(-285.0, 22.0, -10.0), (-285.0, -95.0, 0.0), (-285.0, -200.0, 10.0)];

/// `House::act`.
pub const INTRO: u8 = 0;
pub const IDLE: u8 = 1;
pub const SPITTING: u8 = 2;
pub const LASER: u8 = 3;
pub const WHISTLING: u8 = 4;
pub const FEATHERING: u8 = 5;

/// `House::clip`: el clip con collider propio que corre ahora (0 = el circulo de siempre).
pub const C_NONE: u8 = 0;
pub const C_SPIT: u8 = 1;
pub const C_LASERS: u8 = 2;
pub const C_WHISTLE: u8 = 3;
pub const C_F_IN: u8 = 4;
pub const C_F_LOOP: u8 = 5;
pub const C_F_END: u8 = 6;
pub const C_F_WAIT: u8 = 7;

#[derive(Clone, Copy, Default)]
pub struct House {
    pub act: u8,
    /// Paso dentro del ataque.
    step: u8,
    /// Reloj del ataque (para animarlo) y espera en curso.
    pub t: f32,
    /// Clip en curso y su reloj.
    pub clip: u8,
    pub clip_t: f32,
    wait: f32,
    /// Lista elegida, entrada por la que va y disparos que le quedan.
    line: u8,
    token: u8,
    left: u8,
    /// Segundos para que salga el huevo ya pedido (0 = ninguno).
    pub spit: f32,
    offset: f32,
    feathered: bool,
    /// Flote vertical: reloj, de donde salio y si sube.
    float_t: f32,
    float_from: f32,
    up: bool,
}

impl House {
    fn floating(&self) -> bool {
        matches!(self.act, IDLE | SPITTING) || (self.act == FEATHERING && self.step >= 2)
    }

    pub(super) fn play(&mut self, clip: u8) {
        (self.clip, self.clip_t) = (clip, 0.0);
    }

    fn begin(&mut self, act: u8, wait: f32) {
        (self.act, self.step, self.t, self.wait) = (act, 0, 0.0, wait);
        self.play(C_NONE);
        (self.token, self.left) = (0, 0);
    }
}

impl WallyState {
    pub(super) fn start_house(&mut self, rng: &mut u32) {
        let (lo, hi) = self.props().floating[MAIN].delay;
        self.house.begin(INTRO, uwait(INTRO_LEN) + rand_range(rng, lo, hi));
        self.house.float_from = self.y;
        self.house.up = rand_bool(rng);
    }

    pub(super) fn start_whistle(&mut self) {
        if self.form == HOUSE {
            self.house.spit = 0.0;
            self.house.begin(WHISTLING, uwait(WHISTLE_LEN));
            self.house.play(C_WHISTLE);
        }
    }

    fn step_float(&mut self, dt: f32) {
        let f = self.props().floating[self.state_id()];
        let h = &mut self.house;
        let to = if h.up { f.top } else { f.bottom };
        h.float_t += dt;
        self.y = h.float_from + (to - h.float_from) * Ease::InOutSine.apply((h.float_t / f.time).min(1.0));
        if h.float_t >= f.time {
            (h.float_from, h.float_t, h.up) = (to, 0.0, !h.up);
        }
    }

    pub(super) fn step_house(&mut self, state: &mut GameState, dt: f32) {
        if self.house.floating() {
            self.step_float(dt);
        }
        self.house.t += dt;
        self.house.clip_t += dt;
        if self.house.spit > 0.0 && expired(&mut self.house.spit, dt) {
            self.house.spit = 0.0;
            let speed = self.props().feathers.speed;
            self.spawn_shot(Kind::Egg, self.x + EGG_ROOT.0, self.y + EGG_ROOT.1, -speed, 0.0);
        }
        match self.house.act {
            INTRO => {
                if expired(&mut self.house.wait, dt) {
                    self.house.begin(IDLE, 0.0);
                }
            }
            IDLE => {
                if expired(&mut self.idle, dt) {
                    self.begin_pattern(&mut state.rng);
                }
            }
            SPITTING => self.step_eggs(dt),
            LASER => self.step_laser(dt),
            WHISTLING => {
                if expired(&mut self.house.wait, dt) {
                    (self.idle, self.house.act) = (0.0, IDLE);
                    self.house.play(C_NONE);
                }
            }
            _ => self.step_feathers(dt),
        }
    }

    fn begin_pattern(&mut self, rng: &mut u32) {
        let p = self.props();
        match self.next_pattern() {
            Some(EGGS) => {
                let n = p.eggs[self.state_id()].lines.len();
                self.house.begin(SPITTING, 0.0);
                self.house.line = rand_int(rng, 0, n as i32) as u8;
            }
            Some(LASERS) => {
                self.house.begin(LASER, LASER_EVENT);
                self.house.play(C_LASERS);
            }
            Some(DEFAULT) => {
                self.house.begin(FEATHERING, uwait(FEATHERS_IN));
                self.house.play(C_F_IN);
                self.house.line = rand_int(rng, 0, p.feathers.lines.len() as i32) as u8;
            }
            _ => self.idle = 1.0,
        }
    }

    /// Entrada `token` de la lista `line` ("P:2,D:1" = 2 disparos y 1 s de pausa).
    fn entry(lines: &[&str], line: u8, token: u8) -> Option<(u8, f32)> {
        let mut out = [(0u8, 0.0f32); 12];
        let n = parse_kv(lines.get(line as usize).or_else(|| lines.first())?, &mut out);
        out[..n].get(token as usize).copied()
    }

    fn step_eggs(&mut self, dt: f32) {
        if !expired(&mut self.house.wait, dt) {
            return;
        }
        let eggs = self.props().eggs[self.state_id()];
        match self.house.step {
            0 => match Self::entry(eggs.lines, self.house.line, self.house.token) {
                Some((b'P', n)) => {
                    self.house.left = n as u8;
                    self.house.step = 1;
                    self.house.wait = uwait(eggs.shot_delay);
                }
                Some((_, secs)) => {
                    self.house.token += 1;
                    self.house.wait = uwait(secs);
                }
                None => {
                    self.house.step = 2;
                    self.house.wait = uwait(SPIT_LEN - SPIT_EVENT) + uwait(eggs.hesitate);
                }
            },
            1 => {
                self.house.spit = SPIT_EVENT;
                self.house.play(C_SPIT);
                self.house.left = self.house.left.saturating_sub(1);
                if self.house.left == 0 {
                    self.house.step = 0;
                    self.house.token += 1;
                } else {
                    self.house.wait = uwait(eggs.shot_delay);
                }
            }
            _ => (self.idle, self.house.act) = (0.0, IDLE),
        }
    }

    fn step_laser(&mut self, dt: f32) {
        if !expired(&mut self.house.wait, dt) {
            return;
        }
        let p = self.props();
        match self.house.step {
            0 => {
                for (ox, oy, deg) in LASER_ROOTS {
                    let a = deg * PI / 180.0;
                    let v = (-cosf(a) * p.laser_speed, -sinf(a) * p.laser_speed);
                    self.spawn_shot(Kind::Laser, self.x + ox, self.y + oy, v.0, v.1);
                }
                self.house.step = 1;
                self.house.wait = uwait(LASER_LEN - LASER_EVENT) + uwait(p.laser_hesitate);
            }
            _ => (self.idle, self.house.act) = (0.0, IDLE),
        }
    }

    /// `FireFeathers`: `count` plumas en abanico completo, giradas `offset` grados.
    fn fire_feathers(&mut self) {
        let f = self.props().feathers;
        for i in 0..f.count {
            let a = (self.house.offset + 360.0 * i as f32 / f.count as f32 - 180.0) * PI / 180.0;
            self.spawn_shot(Kind::Feather, self.x, self.y, -cosf(a) * f.speed, -sinf(a) * f.speed);
        }
        self.house.offset += f.offset;
    }

    fn step_feathers(&mut self, dt: f32) {
        if !expired(&mut self.house.wait, dt) {
            return;
        }
        let f = self.props().feathers;
        match self.house.step {
            0 => match Self::entry(f.lines, self.house.line, self.house.token) {
                Some((b'P', n)) => {
                    (self.house.left, self.house.offset, self.house.step) = (n as u8, 0.0, 1);
                }
                Some((_, secs)) => {
                    self.house.token += 1;
                    self.house.wait = uwait(secs);
                }
                None => {
                    self.house.step = 2;
                    self.house.wait = uwait(FEATHERS_OUT);
                    self.house.play(C_F_END);
                }
            },
            1 => {
                if self.house.clip != C_F_LOOP {
                    self.house.play(C_F_LOOP);
                }
                self.fire_feathers();
                let first = !core::mem::replace(&mut self.house.feathered, true);
                self.house.wait = uwait(if first { f.first_delay } else { f.shot_delay });
                self.house.left = self.house.left.saturating_sub(1);
                if self.house.left == 0 {
                    self.house.step = 0;
                    self.house.token += 1;
                }
            }
            2 => {
                (self.house.step, self.house.wait) = (3, uwait(f.hesitate));
                self.house.play(C_F_WAIT);
            }
            3 => {
                (self.house.step, self.house.wait) = (4, uwait(FEATHERS_REST));
                self.house.play(C_NONE);
            }
            _ => (self.idle, self.house.act) = (0.0, IDLE),
        }
    }
}

/// `bird_death`: muere donde esta y a los 150 cuadros sale el hijo desde ahi (`OnDeathExploded`).
const DEATH_EXPLODED: f32 = 150.0 / 60.0;

impl WallyState {
    pub(super) fn start_fall(&mut self, state: &mut GameState) {
        if self.form == HOUSE {
            self.form = FALLING;
            self.house.spit = 0.0;
            self.house.begin(INTRO, 0.0);
            boom(state, self.x, self.y);
        }
    }

    pub(super) fn step_fall(&mut self, state: &mut GameState, dt: f32) {
        self.house.t += dt;
        if self.house.t >= DEATH_EXPLODED - 1e-4 {
            self.form = GONE;
            boom(state, self.x, self.y);
            self.spawn_son(&mut state.rng);
        }
    }
}
