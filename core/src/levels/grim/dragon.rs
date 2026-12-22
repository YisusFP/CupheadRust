//! Fase 1: Grim a la derecha. Meteoros (`DragonLevelMeteor`), anillos de los ojos (`peashot_cr`) y la cola.
//!
//! Las duraciones de animacion salen de los `.anim` del proyecto de Unity.
use super::props::{Sub, Tail};
use super::*;
use crate::math::{cosf, sinf};

/// `Dragon` en la escena.
pub const DRAGON: (f32, f32) = (276.0, -25.0);
const MOUTH: (f32, f32) = (312.0, 70.0);
const EYES: (f32, f32) = (427.0, 260.0);
pub const METEOR_R: f32 = 60.0;
/// `Dragon_Peashot`: radio 45 con escala 0.9.
pub const RING_R: f32 = 40.5;
pub const N_METEORS: usize = 8;
pub const N_RINGS: usize = 16;

const METEOR_START: f32 = 0.333;
const METEOR_ANTIC: f32 = 0.167;
const METEOR_FIRE: f32 = 0.292;
const METEOR_ATTACK: f32 = 0.375;
const METEOR_END: f32 = 0.333;
const PEA_IN: f32 = 0.667;
const PEA_OUT: f32 = 0.25;

const EV_METEOR: u8 = 1;
const EV_AIM: u8 = 2;
const EV_RING: u8 = 3;
const EV_DONE: u8 = 4;

/// Un meteoro: `body` lleva posicion y velocidad en x; la altura va y viene entre +-300.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Meteor {
    pub body: Proj,
    /// Tramo vertical en curso: de `from` a `to` en `dur` segundos.
    from: f32,
    to: f32,
    t: f32,
    dur: f32,
    time_y: f32,
    /// Primer tramo (curva `easeOutSine`); los demas son `easeInOutSine`.
    first: bool,
}

impl Slot for Meteor {
    fn is_free(&self) -> bool {
        self.body.kind == 0
    }
}

impl Meteor {
    /// `dir`: 1 arriba, -1 abajo, 0 de frente.
    fn new(speed: f32, time_y: f32, dir: f32) -> Self {
        let body = Proj { kind: 1, x: MOUTH.0, y: MOUTH.1, vx: -speed, r: METEOR_R, ..Proj::default() };
        let dur = if dir == 0.0 { 0.0 } else { time_y * 0.5 };
        Meteor { body, from: MOUTH.1, to: 300.0 * dir, t: 0.0, dur, time_y, first: true }
    }

    fn step(&mut self, dt: f32) {
        self.body.x += self.body.vx * dt;
        self.body.t += dt;
        if self.dur > 0.0 {
            self.t += dt;
            if self.t >= self.dur {
                self.t -= self.dur;
                (self.from, self.to) = (self.to, -self.to);
                (self.dur, self.first) = (self.time_y, false);
            }
            let p = self.t / self.dur;
            let k = if self.first { Ease::OutSine.apply(p) } else { Ease::InOutSine.apply(p) };
            self.body.y = self.from + (self.to - self.from) * k;
        }
        if self.body.x <= -840.0 {
            self.body.kind = 0;
        }
    }
}

/// La cola: sale bajo el jugador, asoma (aviso) y sube.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct TailState {
    pub on: bool,
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// Segundos para la proxima.
    wait: f32,
    warn: f32,
    in_t: f32,
    hold: f32,
    out_t: f32,
}

const TAIL_OUT_Y: f32 = -1210.0;
const TAIL_PEEK_Y: f32 = -1045.0;
const TAIL_IN_Y: f32 = -465.0;
const TAIL_PEEK: f32 = 0.3;

impl TailState {
    fn start(&mut self, p: &Tail, x: f32) {
        *self = TailState { on: true, x, y: TAIL_OUT_Y, t: 0.0, wait: 0.0, warn: p.warn, ..*self };
        (self.in_t, self.hold, self.out_t) = (p.in_t, p.hold, p.out_t);
    }

    /// Todavia avisa: asoma y no ha empezado a subir.
    pub fn warning(&self) -> bool {
        self.on && self.t < TAIL_PEEK + self.warn
    }

    /// `go_cr`. True = acaba de terminar.
    fn step(&mut self, dt: f32) -> bool {
        self.t += dt;
        let in_sine = |p: f32| 1.0 - cosf(p * core::f32::consts::FRAC_PI_2);
        let t = self.t;
        let rise = TAIL_PEEK + self.warn;
        let down = rise + self.in_t + self.hold;
        self.y = if t < TAIL_PEEK {
            TAIL_OUT_Y + (TAIL_PEEK_Y - TAIL_OUT_Y) * sinf(t / TAIL_PEEK * core::f32::consts::FRAC_PI_2)
        } else if t < rise {
            TAIL_PEEK_Y
        } else if t < rise + self.in_t {
            TAIL_PEEK_Y + (TAIL_IN_Y - TAIL_PEEK_Y) * in_sine((t - rise) / self.in_t)
        } else if t < down {
            TAIL_IN_Y
        } else if t < down + self.out_t {
            TAIL_IN_Y + (TAIL_OUT_Y - TAIL_IN_Y) * in_sine((t - down) / self.out_t)
        } else {
            self.on = false;
            TAIL_OUT_Y
        };
        !self.on
    }
}

impl GrimState {
    pub(super) fn sub(&self) -> &'static Sub {
        &self.props().sub[self.sub as usize]
    }

    /// Escribe el ataque que sigue en `script`.
    fn next_attack(&mut self, rng: &mut u32) {
        let sub = self.sub();
        let order = sub.order.as_bytes();
        let kind = order[self.order_at as usize % order.len()];
        self.order_at = self.order_at.wrapping_add(1);
        self.script.clear();
        if kind == b'M' {
            let p = &sub.meteor;
            let line = p.patterns[rand_int(rng, 0, p.patterns.len() as i32) as usize];
            let mut t = METEOR_START;
            for c in line.bytes() {
                t += uwait(p.shot_delay) + METEOR_ANTIC;
                let dir = match c {
                    b'D' => -1.0,
                    b'B' => 2.0,
                    b'F' => 0.0,
                    _ => 1.0,
                };
                self.script.push(t + METEOR_FIRE, EV_METEOR, dir, 0.0);
                t += METEOR_ATTACK;
            }
            self.script.push(t + METEOR_END + uwait(p.hesitate), EV_DONE, 0.0, 0.0);
        } else {
            let p = &sub.peashot;
            let line = p.patterns[rand_int(rng, 0, p.patterns.len() as i32) as usize];
            let mut t = PEA_IN;
            for token in line.split(',') {
                if token == "P" {
                    self.script.push(t, EV_AIM, 0.0, 0.0);
                    for c in p.colors.bytes() {
                        self.script.push(t, EV_RING, f32::from(c == b'P'), 0.0);
                        t += uwait(p.shot_delay);
                    }
                } else {
                    t += uwait(script::num(token));
                }
            }
            self.script.push(t + PEA_OUT + uwait(p.hesitate), EV_DONE, 0.0, 0.0);
        }
    }

    pub(super) fn step_dragon(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        if !self.script.running() {
            self.idle -= dt;
            if self.idle > 0.0 || self.leaving {
                return;
            }
            self.next_attack(&mut state.rng);
        }
        self.script.advance(dt);
        while let Some(ev) = self.script.pop_due() {
            match ev.kind {
                EV_METEOR => {
                    let p = &self.sub().meteor;
                    let dirs = if ev.a == 2.0 { [Some(1.0), Some(-1.0)] } else { [Some(ev.a), None] };
                    for dir in dirs.into_iter().flatten() {
                        self.meteors.add(Meteor::new(p.speed_x, p.time_y, dir));
                    }
                }
                EV_AIM => self.aim = angle_of(player.0 - EYES.0, player.1 - EYES.1),
                EV_RING => {
                    let (vx, vy) = rotate(self.sub().peashot.speed, 0.0, self.aim);
                    let kind = if ev.a > 0.0 { 2 } else { 1 };
                    let ring = Proj { kind, x: EYES.0, y: EYES.1, vx, vy, r: RING_R, ttl: 6.0, ..Proj::default() };
                    self.rings.add(ring);
                }
                _ => {}
            }
        }
    }

    /// `tail_cr`: solo en la fase 1; una cola ya fuera termina aunque cambie la fase.
    pub(super) fn step_tail(&mut self, state: &mut GameState, dt: f32) {
        let p = &self.sub().tail;
        if self.tail.on {
            if self.tail.step(dt) {
                self.tail.wait = uwait(rand_range(&mut state.rng, p.delay.0, p.delay.1));
            }
            return;
        }
        if self.stage != DRAGON_STAGE || self.leaving || !p.active {
            return;
        }
        self.tail.wait -= dt;
        if self.tail.wait <= 0.0 {
            self.tail.start(p, state.x);
        }
    }

    /// Los proyectiles de la fase 1 siguen volando aunque Grim ya se haya ido.
    pub(super) fn step_dragon_shots(&mut self, player: (f32, f32), dt: f32) {
        for m in self.meteors.active_mut().iter_mut().filter(|m| !m.is_free()) {
            m.step(dt);
        }
        for r in self.rings.active_mut().iter_mut().filter(|r| r.kind != 0) {
            r.step(&Motion::Linear, player, 0.0, dt);
            if r.ttl <= 0.0 || r.x.abs() > 760.0 || r.y.abs() > 440.0 {
                r.kind = 0;
            }
        }
    }
}
