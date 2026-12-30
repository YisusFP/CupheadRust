//! La cadena: el cuerpo baja, saca la cabeza, escupe balas que suben en zigzag y se recoge.
//!
//! Todo se cuenta desde el aviso (222556: aviso f1447, cuerpo f1539, cabeza f1577, `spit_start` f1656, primer disparo
//! f1815 y despues cada 91 cuadros, recogida f2291, ida f2408, aviso siguiente f2469).
use super::*;

pub const N_SPITS: usize = 10;
pub const HEAD_R: f32 = 90.0;
/// Semiejes del cuerpo (`queen_chain_body`), 60 px sobre su posicion.
pub const BODY_HW: f32 = 80.0;
pub const BODY_HH: f32 = 85.0;
pub const SPIT_HW: f32 = 42.5;
pub const SPIT_HH: f32 = 25.0;
const BODY_IN: u16 = WARNING + 1;
const HEAD_IN: u16 = BODY_IN + 38;
const TWEEN: u16 = 36;
/// Empieza la primera espera entre disparos.
const FIRST_WAIT: u16 = 271;
/// Del disparo de `trigger` a la bala.
const FIRE_AFTER: u16 = 6;
const RETURN_AFTER: u16 = 29;
const BODY_OUT_AFTER: u16 = 80;
const GONE_AFTER: u16 = BODY_OUT_AFTER + 37;
const HIGH: f32 = 550.0;
pub(super) const MID: f32 = 300.0;
const LOW: f32 = -100.0;

fn frac(t: u16, from: u16) -> f32 {
    (f32::from(t.saturating_sub(from)) / f32::from(TWEEN)).min(1.0)
}

fn quart_in(k: f32) -> f32 {
    k * k * k * k
}

fn quart_out(k: f32) -> f32 {
    1.0 - quart_in(1.0 - k)
}

/// Cuando la cabeza abre los ojos para escupir y lo que duran sus clips (222556: `spit_start` f1656, recogida ~833).
const HEAD_SPIT: u16 = 209;
const HEAD_PRE: u16 = HEAD_SPIT + 48;
const HEAD_DELAY: u16 = HEAD_PRE + 10;
const HEAD_ATTACK: u16 = 18;
const HEAD_END: u16 = 10;

/// Clip de la cabeza colgante (`queen_chain_head_*`).
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
#[repr(u8)]
pub enum HeadClip {
    Closed,
    SpitStart,
    Pre,
    Delay,
    Attack,
    End,
    EndLoop,
}

/// Bala escupida: avanza girando entre horizontal y vertical.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Spit {
    pub alive: bool,
    pub side: i8,
    pub t: u16,
    pub x: f32,
    pub y: f32,
}

impl Slot for Spit {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

/// Angulo sobre la horizontal de salida: 0 → 90 → 180 → 90 → 0, con tramos rectos de `tx`/`ty` cuadros.
pub fn spit_angle(t: u16, tx: u16, ty: u16) -> f32 {
    const WAIT: u16 = 3;
    const BEND: u16 = 9;
    let Some(t) = t.checked_sub(WAIT) else { return 0.0 };
    let cycle = 2 * (tx + ty) + 4 * BEND;
    let mut left = t % cycle;
    let mut at = 0.0;
    for (hold, to) in [(tx, 90.0), (ty, 180.0), (tx, 90.0), (ty, 0.0)] {
        if left < hold {
            return at;
        }
        left -= hold;
        if left < BEND {
            return at + (to - at) * f32::from(left) / f32::from(BEND);
        }
        left -= BEND;
        at = to;
    }
    at
}

impl BeeState {
    /// Cuadro (desde el aviso) en que la cabeza empieza a subir; con disparos sin fin, nunca.
    fn head_back(&self) -> u16 {
        let p = &self.props().chain;
        if p.count == u8::MAX { u16::MAX } else { FIRST_WAIT + u16::from(p.count) * (p.delay + 1) + RETURN_AFTER }
    }

    /// Altura del transform del cuerpo, si esta en pantalla.
    pub fn chain_body(&self) -> Option<f32> {
        let (t, back) = (self.queen.t, self.head_back());
        if self.queen.act != Act::Chain || t < BODY_IN || t >= back.saturating_add(GONE_AFTER) {
            return None;
        }
        let out = back.saturating_add(BODY_OUT_AFTER);
        Some(if t >= out {
            MID + (HIGH - MID) * quart_in(frac(t, out))
        } else if t >= back {
            LOW + (MID - LOW) * quart_in(frac(t, back))
        } else if t >= HEAD_IN {
            MID + (LOW - MID) * quart_in(frac(t, HEAD_IN))
        } else {
            HIGH + (MID - HIGH) * quart_out(frac(t, BODY_IN))
        })
    }

    /// Posicion del transform de la cabeza mientras cuelga.
    pub fn head(&self) -> Option<(f32, f32)> {
        let (t, back) = (self.queen.t, self.head_back());
        if t < HEAD_IN || t >= back.saturating_add(TWEEN) {
            return None;
        }
        Some((0.0, self.chain_body()?))
    }

    /// La cabeza llega abajo o vuelve al cuerpo: `Shake(20, 0.7)`.
    pub(super) fn head_lands(&self) -> bool {
        let t = self.queen.t;
        self.queen.act == Act::Chain && (t == HEAD_IN + TWEEN || t == self.head_back().saturating_add(TWEEN))
    }

    /// Veces que le falta escupir, contando la que espera (255 = sin fin).
    pub fn spits_left(&self) -> u8 {
        let p = &self.props().chain;
        if p.count == u8::MAX {
            return u8::MAX;
        }
        let done = self.queen.t.saturating_sub(FIRST_WAIT) / (p.delay + 1);
        u16::from(p.count).saturating_sub(done) as u8
    }

    /// Que hace la cabeza mientras cuelga y cuadros que lleva en ello (solo se dibuja).
    pub fn head_clip(&self) -> (HeadClip, u16) {
        let t = self.queen.t;
        let p = &self.props().chain;
        if self.life.dead {
            return (HeadClip::Closed, self.scenery.ko);
        }
        if t < HEAD_SPIT {
            return (HeadClip::Closed, t);
        }
        if t < HEAD_PRE {
            return (HeadClip::SpitStart, t - HEAD_SPIT);
        }
        if t < HEAD_DELAY {
            return (HeadClip::Pre, t - HEAD_PRE);
        }
        let period = p.delay + 1;
        let last = if p.count == u8::MAX { u16::MAX } else { u16::from(p.count) };
        // el escupitajo k empieza en `FIRST_WAIT + k·period` y la bala sale `FIRE_AFTER` despues
        let since_first = t.saturating_sub(FIRST_WAIT);
        let k = (since_first / period).min(last);
        let since = since_first - k * period;
        if k == 0 {
            (HeadClip::Delay, t - HEAD_DELAY)
        } else if since < HEAD_ATTACK {
            (HeadClip::Attack, since)
        } else if k < last {
            (HeadClip::Delay, since - HEAD_ATTACK)
        } else if since < HEAD_ATTACK + HEAD_END {
            (HeadClip::End, since - HEAD_ATTACK)
        } else {
            (HeadClip::EndLoop, since - HEAD_ATTACK - HEAD_END)
        }
    }

    pub(super) fn step_chain(&mut self) {
        let p = &self.props().chain;
        let (t, back) = (self.queen.t, self.head_back());
        // el cuerpo entra en x = 0; el aviso se dibuja a la izquierda
        if t == BODY_IN {
            self.queen.x = 0.0;
        }
        let shot = t.checked_sub(FIRST_WAIT + FIRE_AFTER).filter(|d| *d > 0 && d % (p.delay + 1) == 0);
        let shot = shot.map(|d| d / (p.delay + 1));
        if shot.is_some_and(|k| p.count == u8::MAX || k <= u16::from(p.count)) {
            let side = self.queen.side;
            let (x, y) = (self.queen.x + 117.0 * side, LOW - 122.0 - 6.0);
            self.spits.add(Spit { alive: true, side: side as i8, t: 0, x, y });
            self.queen.side = -side;
        }
        if p.count == u8::MAX && t >= FIRST_WAIT + FIRE_AFTER + 64 * (p.delay + 1) {
            // sin fin: el reloj vuelve atras un multiplo exacto para no desbordar
            self.queen.t -= 32 * (p.delay + 1);
        }
        if t >= back.saturating_add(GONE_AFTER + p.hesitate) {
            self.queen.side = 1.0;
            self.queen.enter(Act::Idle);
        }
    }

    pub(super) fn step_spits(&mut self, dt: f32) {
        let p = &self.props().chain;
        for s in self.spits.active_mut().iter_mut().filter(|s| s.alive) {
            s.t += 1;
            let a = spit_angle(s.t, p.time_x, p.time_y);
            let (ux, uy) = rotate(1.0, 0.0, a);
            s.x += f32::from(s.side) * ux * p.speed * dt;
            s.y += uy * p.speed * dt;
            s.alive = s.y <= 720.0;
        }
        self.spits.trim();
    }
}
