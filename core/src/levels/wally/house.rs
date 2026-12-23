//! Fase de la casa (`FlyingBirdLevelBird`): el cuco flota arriba y abajo, escupe huevos, dispara tres laseres,
//! toca el silbato y suelta abanicos de plumas. Los tiempos los marcan los clips de `anim.rs`.
use super::anim::{ASK_CONTINUE, ASK_LASERS, Clip};
use super::fx::FxKind;
use super::props::*;
use super::shots::Kind;
use super::*;
use crate::math::{cosf, sinf};
use core::f32::consts::PI;

/// Eventos de los clips: `OnIntroAnimComplete`, `FireEgg`, `FireLasers`, `LasersAnimEnded` y `OnDeathExploded`.
const INTRO_DONE: f32 = 1.3333;
const FIRE_EGG: f32 = 0.2083;
const FIRE_LASERS: f32 = 1.0417;
const LASERS_DONE: f32 = 2.0833;
const EXPLODED: f32 = 1.875;
/// `EggRoot` y `LasersRoot` (con su giro) respecto al pajaro.
const EGG_ROOT: (f32, f32) = (-285.0, -125.0);
const LASER_ROOTS: [(f32, f32, f32); 3] = [(-285.0, 22.0, -10.0), (-285.0, -95.0, 0.0), (-285.0, -200.0, 10.0)];

/// `DeathEffectsRoot`.
const SMOKE_ROOT: (f32, f32) = (-143.0, -54.0);

/// `House::act`.
pub const INTRO: u8 = 0;
pub const IDLE: u8 = 1;
pub const SPITTING: u8 = 2;
pub const LASER: u8 = 3;
pub const WHISTLING: u8 = 4;
pub const FEATHERING: u8 = 5;

#[derive(Clone, Copy, Default)]
pub struct House {
    pub act: u8,
    /// Paso dentro del ataque y espera en curso.
    step: u8,
    wait: f32,
    /// Lista elegida, entrada por la que va y disparos que le quedan.
    line: u8,
    token: u8,
    left: u8,
    offset: f32,
    feathered: bool,
    /// Flote vertical: encendido, reloj, de donde salio y si sube.
    floating: bool,
    float_t: f32,
    float_from: f32,
    up: bool,
}

impl House {
    fn begin(&mut self, act: u8, wait: f32) {
        (self.act, self.step, self.wait) = (act, 0, wait);
        (self.token, self.left) = (0, 0);
    }
}

impl WallyState {
    pub(super) fn start_house(&mut self, rng: &mut u32) {
        let (lo, hi) = self.props().floating[MAIN].delay;
        self.house.begin(INTRO, rand_range(rng, lo, hi));
        self.house.float_from = self.y;
        self.house.up = rand_bool(rng);
        self.anim.ask(ASK_CONTINUE, true);
    }

    pub(super) fn start_whistle(&mut self) {
        if self.form == HOUSE {
            self.house.begin(WHISTLING, 0.0);
            self.house.floating = false;
            self.anim.play(Clip::Whistle);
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
        if self.house.floating {
            self.step_float(dt);
        }
        match self.house.act {
            INTRO => {
                if self.anim.event(Clip::Intro, INTRO_DONE) {
                    self.house.floating = true;
                }
                if self.house.floating && expired(&mut self.house.wait, dt) {
                    self.house.begin(IDLE, 0.0);
                }
            }
            IDLE => {
                if expired(&mut self.idle, dt) {
                    self.begin_pattern(&mut state.rng);
                }
            }
            SPITTING => self.step_eggs(dt),
            LASER => self.step_lasers(dt),
            WHISTLING => {
                if self.anim.ended == Some(Clip::Whistle) {
                    self.house.floating = true;
                    self.rest();
                }
            }
            _ => self.step_feathers(dt),
        }
        self.anim.step(&mut state.rng, dt);
        if self.anim.event(Clip::Spit, FIRE_EGG) {
            let speed = self.props().feathers.speed;
            self.spawn_shot(Kind::Egg, self.x + EGG_ROOT.0, self.y + EGG_ROOT.1, -speed, 0.0);
        }
        if self.anim.event(Clip::Lasers, FIRE_LASERS) {
            self.fire_lasers();
        }
    }

    /// Acabo el ataque: pide el siguiente.
    fn rest(&mut self) {
        (self.idle, self.house.act) = (0.0, IDLE);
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
                self.house.begin(LASER, uwait(p.laser_hesitate));
                self.house.floating = false;
                self.anim.ask(ASK_LASERS, true);
            }
            Some(DEFAULT) => {
                self.house.begin(FEATHERING, 0.0);
                self.house.floating = false;
                self.house.line = rand_int(rng, 0, p.feathers.lines.len() as i32) as u8;
                self.anim.play(Clip::FeathersIn);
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
                    (self.house.left, self.house.step) = (n as u8, 1);
                    self.house.wait = uwait(eggs.shot_delay);
                }
                Some((_, secs)) => {
                    self.house.token += 1;
                    self.house.wait = uwait(secs);
                }
                None => self.house.step = 2,
            },
            1 => {
                self.anim.play(Clip::Spit);
                self.house.left = self.house.left.saturating_sub(1);
                if self.house.left == 0 {
                    self.house.step = 0;
                    self.house.token += 1;
                } else {
                    self.house.wait = uwait(eggs.shot_delay);
                }
            }
            2 => {
                if self.anim.clip != Clip::Spit {
                    (self.house.step, self.house.wait) = (3, uwait(eggs.hesitate));
                }
            }
            _ => self.rest(),
        }
    }

    /// El cuco no flota desde que lo pide hasta `LasersAnimEnded`; despues espera `laser_hesitate`.
    fn step_lasers(&mut self, dt: f32) {
        self.house.floating |= self.anim.event(Clip::Lasers, LASERS_DONE);
        if self.house.floating && expired(&mut self.house.wait, dt) {
            self.rest();
        }
    }

    fn fire_lasers(&mut self) {
        let speed = self.props().laser_speed;
        for (ox, oy, deg) in LASER_ROOTS {
            let a = deg * PI / 180.0;
            self.spawn_shot(Kind::Laser, self.x + ox, self.y + oy, -cosf(a) * speed, -sinf(a) * speed);
        }
        self.fx.add(FxKind::Cannon, self.x + LASER_ROOTS[1].0, self.y + LASER_ROOTS[1].1);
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
        if self.anim.clip == Clip::FeathersIn || !expired(&mut self.house.wait, dt) {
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
                    self.house.floating = true;
                    self.anim.play(Clip::FeathersOut);
                    (self.house.step, self.house.wait) = (2, uwait(f.hesitate));
                }
            },
            1 => {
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
                self.anim.play(Clip::PantOut);
                self.house.step = 3;
            }
            _ => {
                if self.anim.clip != Clip::PantOut {
                    self.rest();
                }
            }
        }
    }

    /// `BirdFall`: muere donde esta, entre explosiones, y el hijo sale de ahi (`OnDeathExploded`). El clip sigue solo.
    pub(super) fn start_fall(&mut self) {
        if self.form == HOUSE {
            self.form = FALLING;
            self.anim.play(Clip::Death);
            // die_cr espera a estar entre 0 y 100, pero ya no se mueve: el humo solo sale si murio ahi
            if (0.0..=100.0).contains(&self.y) {
                for smoke in [FxKind::SmokeBack, FxKind::SmokeFront] {
                    self.fx.add(smoke, self.x + SMOKE_ROOT.0, self.y + SMOKE_ROOT.1);
                }
            }
            self.bursts.start();
        }
    }

    pub(super) fn step_fall(&mut self, state: &mut GameState, dt: f32) {
        self.anim.step(&mut state.rng, dt);
        if self.bursts.step(state, (self.x, self.y + BIRD_BURST.0), BIRD_BURST.1, dt) {
            state.enemy.hit_flash = HIT_FLASH_TIME;
        }
        if self.anim.event(Clip::Death, EXPLODED) {
            self.spawn_son(&mut state.rng);
        }
        if self.anim.ended.is_some() {
            self.form = GONE;
        }
    }
}
