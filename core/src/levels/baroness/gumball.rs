//! `BaronessLevelGumball`: cruza de lado a lado y, con la tapa abierta, escupe chicles en parabola.
use super::anim::{GumAnim, GumClip};
use super::boxes::{BoxList, ball, rect};
use super::shots::{self, Shots};
use super::*;

/// `ProjectileRoot` del prefab (Steam 212544 f2983: el chicle nace 19.8 a la izquierda).
const ROOT: (f32, f32) = (-19.8, 151.9);
/// El C# gasta dos cuadros de mas en cada extremo: 140 cuadros por cruce con 2.3 s (212544).
const HOLD: f32 = 1.5 / 60.0;

/// `move_cr`: cruces con `easeInOutSine` de un tope al otro.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Roll {
    from: f32,
    to: f32,
    cross: f32,
}

impl Roll {
    fn new(p: &props::Gumball) -> Self {
        Roll { from: EMERGE.0, to: -640.0 + p.offset_x.0, cross: 0.0 }
    }

    pub fn step(&mut self, p: &props::Gumball, dt: f32) -> f32 {
        self.cross += dt;
        let k = Ease::InOutSine.apply((self.cross / p.move_secs).min(1.0));
        let x = self.from + (self.to - self.from) * k;
        if self.cross >= p.move_secs + HOLD {
            let next = if self.to < self.from { 640.0 - p.offset_x.1 } else { -640.0 + p.offset_x.0 };
            *self = Roll { from: self.to, to: next, cross: 0.0 };
        }
        x
    }

    /// Pasado el 80 % del cruce pide darse la vuelta.
    pub fn far(&self, p: &props::Gumball) -> bool {
        self.cross > 0.8 * p.move_secs
    }

    /// Vencido, sigue su cruce hasta pasar el 80 % yendo a la izquierda.
    pub fn may_leave(&self, p: &props::Gumball) -> bool {
        self.to < self.from && self.cross > 0.8 * p.move_secs
    }
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Gumball {
    pub x: f32,
    pub y: f32,
    pub t: f32,
    pub roll: Roll,
    /// Bool `Open`, y `State.On`: escupiendo, desde que la tapa empieza a abrirse.
    pub open: bool,
    pub on: bool,
    pub anim: GumAnim,
    phase: f32,
    fire: f32,
}

impl Gumball {
    pub fn new(p: &props::Gumball, rng: &mut u32) -> Self {
        let (x, y) = (EMERGE.0, EMERGE.1 + 100.0);
        let phase = rand_range(rng, p.off.0, p.off.1);
        Gumball { x, y, t: 0.0, roll: Roll::new(p), open: false, on: false, anim: GumAnim::default(), phase, fire: 0.0 }
    }

    /// `held`: un golpe de super apago su Animator; rueda y escupe igual.
    pub fn step(&mut self, p: &props::Gumball, shots: &mut Shots, held: bool, rng: &mut u32, dt: f32) {
        self.t += dt;
        self.x = self.roll.step(p, dt);
        if !held {
            self.anim.step(self.open, self.roll.far(p), dt);
        }
        if !self.open {
            self.phase -= dt;
            if self.phase <= 0.0 {
                self.open = true;
                self.phase = rand_range(rng, p.on.0, p.on.1);
                self.fire = 0.0;
            }
            return;
        }
        // `on_cr` espera a que empiece `Run_Open_Trans`: la tapa solo se abre al volver a `Run_Body_Start`
        if !self.on {
            self.on = self.anim.clip == GumClip::OpenTrans;
            return;
        }
        self.phase -= dt;
        // `if (t > rate) dispara; else t += dt`: con 0.23 s sale uno cada 15 cuadros
        if self.fire > p.rate {
            self.fire = 0.0;
            let vy = rand_range(rng, p.vel_y.0, p.vel_y.1);
            // `movingLeft` nunca cambia en el C#: el empuje es siempre hacia la izquierda
            let vx = rand_range(rng, p.vel_x.0, p.vel_x.1) - 200.0;
            shots::gumball(shots, self.x + ROOT.0, self.y + ROOT.1, vx, vy);
        } else {
            self.fire += dt;
        }
        if self.phase <= 0.0 {
            (self.open, self.on) = (false, false);
            self.phase = rand_range(rng, p.off.0, p.off.1);
        }
    }

    pub fn boxes(&self, out: &mut BoxList) {
        out.push(rect(self.x + 0.4, self.y - 58.6, 80.0, 189.4, HitRole::Both));
        out.push(ball(self.x, self.y + 90.0, 54.81, HitRole::Both));
    }
}
