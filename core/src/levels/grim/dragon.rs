//! Fase 1: Grim a la derecha. Meteoros (`DragonLevelMeteor`), anillos de los ojos (`peashot_cr`) y la cola.
//!
//! Las duraciones salen de los `.anim`; un clip que repite solo suelta al acabar la vuelta (`anim::whole_laps`), y por eso
//! los ataques caen en multiplos de la vuelta de `Idle`.
use super::anim::{Clip, whole_laps};
use super::props::{Sub, Tail};
use super::*;
use crate::math::sinf;

/// `Dragon` en la escena.
pub const DRAGON: (f32, f32) = (276.0, -25.0);
const MOUTH: (f32, f32) = (312.0, 70.0);
/// `PeashotRoot` en el cuadro en que dispara.
const EYES: (f32, f32) = (427.0, 255.4);
pub const METEOR_R: f32 = 60.0;
/// `Dragon_Peashot`: radio 45 con escala 0.9.
pub const RING_R: f32 = 40.5;
pub const N_METEORS: usize = 8;
pub const N_RINGS: usize = 16;

// duraciones en cuadros de 60 Hz (215844)
const fn frames(n: f32) -> f32 {
    n / 60.0
}
const METEOR_START: f32 = frames(20.0);
/// `meteor_anticipation_loop`: se sale al terminar una vuelta.
const METEOR_LOOP: f32 = frames(20.0);
const METEOR_ANTIC: f32 = frames(10.0);
/// Marca de disparo dentro de `meteor_attack`.
const METEOR_FIRE: f32 = frames(16.0);
const METEOR_ATTACK: f32 = frames(22.5);
const METEOR_BACK: f32 = frames(17.5);
const METEOR_END: f32 = frames(20.0);
const PEA_IN: f32 = frames(40.0);
/// `peashot_idle`, `peashot_out` y `dragon_idle` duran lo mismo.
const LAP: f32 = frames(40.0);
/// Cuadros que las corrutinas tardan en pedir el siguiente ataque.
const ASK: f32 = frames(2.0);

const EV_METEOR: u8 = 1;
const EV_AIM: u8 = 2;
const EV_RING: u8 = 3;
/// `a` = segundos quieto antes del siguiente ataque.
const EV_DONE: u8 = 4;
/// `a` = clip que empieza.
const EV_CLIP: u8 = 5;
/// `a` = 1 si los ojos empiezan a girar (`Peashot_Zinger`), 0 si paran.
const EV_EYES: u8 = 6;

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
    pub(super) fn new(speed: f32, time_y: f32, dir: f32) -> Self {
        let body = Proj { kind: 1, x: MOUTH.0, y: MOUTH.1, vx: -speed, r: METEOR_R, ..Proj::default() };
        let dur = if dir == 0.0 { 0.0 } else { time_y * 0.5 };
        // el primer tramo empieza un cuadro tarde
        Meteor { body, from: MOUTH.1, to: 300.0 * dir, t: -frames(1.0), dur, time_y, first: true }
    }

    pub(super) fn step(&mut self, dt: f32) {
        self.body.x += self.body.vx * dt;
        self.body.t += dt;
        let before = self.body.y;
        if self.dur > 0.0 {
            self.t += dt;
            if self.t >= self.dur - 1e-4 {
                // entre tramos la corrutina pierde dos cuadros la primera vez y uno despues
                self.t -= self.dur + frames(if self.first { 2.0 } else { 1.0 });
                (self.from, self.to) = (self.to, -self.to);
                (self.dur, self.first) = (self.time_y, false);
            }
            let p = (self.t / self.dur).max(0.0);
            let k = if self.first { Ease::OutSine.apply(p) } else { Ease::InOutSine.apply(p) };
            self.body.y = self.from + (self.to - self.from) * k;
            self.body.vy = (self.body.y - before) / dt;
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
    /// Reloj de `tail_idle`, que no para aunque la cola este escondida: mueve el collider y el dibujo.
    pub sway: f32,
}

/// Offset X del collider cada 1/24 s (traza 215844/215715, ciclo de 0.5 s).
const TAIL_SWAY: [f32; 12] = [-55.0, -44.0, -34.0, -25.5, -21.2, -30.2, -44.8, -52.5, -57.6, -59.4, -60.0, -60.0];
const TAIL_SWAY_SECS: f32 = 0.5;

/// Offset X de la caja `secs` segundos despues de empezar el nivel.
pub(super) fn tail_dx(secs: f32) -> f32 {
    let u = (secs % TAIL_SWAY_SECS) * 24.0 + 0.2;
    let (i, f) = (u as usize, u - (u as usize) as f32);
    let (a, b) = (TAIL_SWAY[i % 12], TAIL_SWAY[(i + 1) % 12]);
    a + (b - a) * f
}

const TAIL_OUT_Y: f32 = -1210.0;
const TAIL_PEEK_Y: f32 = -1045.0;
const TAIL_IN_Y: f32 = -465.0;
const TAIL_PEEK: f32 = 0.3;
/// Cuadros que las corrutinas pierden tras el aviso y tras la espera arriba.
const TAIL_GAP_RISE: f32 = 2.0 / 60.0;
const TAIL_GAP_DOWN: f32 = 1.0 / 60.0;

impl TailState {
    pub fn dx(&self) -> f32 {
        tail_dx(self.sway)
    }

    pub(super) fn start(&mut self, p: &Tail, x: f32) {
        *self = TailState { on: true, x, y: TAIL_OUT_Y, t: 0.0, wait: 0.0, warn: p.warn, ..*self };
        (self.in_t, self.hold, self.out_t) = (p.in_t, p.hold, p.out_t);
    }

    /// Todavia avisa: asoma y no ha empezado a subir.
    #[cfg(test)]
    pub fn warning(&self) -> bool {
        self.on && self.t < TAIL_PEEK + self.warn + TAIL_GAP_RISE
    }

    /// Llego arriba en este cuadro.
    fn slammed(&self, dt: f32) -> bool {
        let top = TAIL_PEEK + self.warn + TAIL_GAP_RISE + self.in_t;
        self.t >= top && self.t - dt < top
    }

    /// `go_cr`. True = acaba de terminar.
    pub(super) fn step(&mut self, dt: f32) -> bool {
        self.t += dt;
        let in_sine = |p: f32| Ease::InSine.apply(p);
        let t = self.t;
        let rise = TAIL_PEEK + self.warn + TAIL_GAP_RISE;
        let down = rise + self.in_t + self.hold + TAIL_GAP_DOWN;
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

    fn push_clip(&mut self, t: f32, clip: Clip) {
        self.script.push(t, EV_CLIP, f32::from(clip as u8), 0.0);
    }

    /// `Idle` empieza en `idle_at` y la corrutina queda libre en `ready`: pide otro ataque y espera el fin de la vuelta.
    fn push_done(&mut self, idle_at: f32, ready: f32) {
        self.push_clip(idle_at, Clip::Idle);
        let next = idle_at + whole_laps(ready + ASK - idle_at, LAP);
        self.script.push(ready, EV_DONE, next - ready, 0.0);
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
            let wait = whole_laps(p.shot_delay, METEOR_LOOP);
            self.push_clip(0.0, Clip::MeteorStart);
            let mut t = METEOR_START;
            for (i, c) in line.bytes().enumerate() {
                self.push_clip(t, Clip::MeteorLoop);
                t += wait;
                self.push_clip(t, Clip::MeteorEnd);
                t += METEOR_ANTIC;
                let dir = match c {
                    b'D' => -1.0,
                    b'B' => 2.0,
                    b'F' => 0.0,
                    _ => 1.0,
                };
                self.push_clip(t, Clip::MeteorAttack);
                self.script.push(t + METEOR_FIRE, EV_METEOR, dir, 0.0);
                t += METEOR_ATTACK;
                if i + 1 < line.len() {
                    self.push_clip(t, Clip::MeteorBack);
                    t += METEOR_BACK;
                }
            }
            self.push_clip(t, Clip::MeteorOut);
            t += METEOR_END;
            self.push_done(t, t + uwait(p.hesitate));
        } else {
            let p = &sub.peashot;
            let line = p.patterns[rand_int(rng, 0, p.patterns.len() as i32) as usize];
            self.push_clip(0.0, Clip::PeashotIn);
            self.push_clip(PEA_IN, Clip::PeashotIdle);
            self.script.push(PEA_IN, EV_EYES, 1.0, 0.0);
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
            self.script.push(t, EV_EYES, 0.0, 0.0);
            t = PEA_IN + whole_laps(t - PEA_IN, LAP);
            self.push_clip(t, Clip::PeashotOut);
            self.push_done(t + LAP, t + uwait(p.hesitate).max(LAP));
        }
    }

    pub(super) fn step_dragon(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        if self.clip == Clip::Intro as u8 && self.clip_t >= anim::INTRO_SECS - 1e-4 {
            self.play(Clip::Idle);
        }
        if self.eyes_t >= 0.0 {
            self.eyes_t += dt;
        }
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
                EV_CLIP => (self.clip, self.clip_t) = (ev.a as u8, self.script.t - ev.t),
                EV_EYES => self.eyes_t = if ev.a > 0.0 { self.script.t - ev.t } else { -1.0 },
                EV_DONE => self.idle = ev.a,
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
        self.tail.sway = (self.tail.sway + dt) % TAIL_SWAY_SECS;
        if self.tail.on {
            let done = self.tail.step(dt);
            if self.tail.slammed(dt) {
                crate::vfx::trigger_shake(state, 20.0, 0.4);
            }
            if done {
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
