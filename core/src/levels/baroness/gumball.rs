//! `BaronessLevelGumball`: cruza de lado a lado y, con la tapa abierta, escupe chicles en parabola.
use super::boxes::{BoxList, ball, rect};
use super::shots::{self, Shots};
use super::*;

/// `ProjectileRoot` del prefab.
const ROOT: (f32, f32) = (20.2, 151.9);

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Gumball {
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// Cruce en curso: de `from` a `to` con `easeInOutSine`.
    from: f32,
    to: f32,
    cross: f32,
    right: bool,
    pub open: bool,
    phase: f32,
    fire: f32,
}

impl Gumball {
    pub fn new(p: &props::Gumball, rng: &mut u32) -> Self {
        let (x, y) = (EMERGE.0, EMERGE.1 + 100.0);
        let mut g =
            Gumball { x, y, t: 0.0, from: x, to: x, cross: 0.0, right: false, open: false, phase: 0.0, fire: 0.0 };
        g.to = g.end(p);
        g.phase = rand_range(rng, p.off.0, p.off.1);
        g
    }

    fn end(&self, p: &props::Gumball) -> f32 {
        if self.right { 640.0 - p.offset_x.1 } else { -640.0 + p.offset_x.0 }
    }

    pub fn step(&mut self, p: &props::Gumball, shots: &mut Shots, rng: &mut u32, dt: f32) {
        self.t += dt;
        self.cross += dt;
        let k = Ease::InOutSine.apply((self.cross / p.move_secs).min(1.0));
        self.x = self.from + (self.to - self.from) * k;
        if self.cross >= p.move_secs {
            self.right = !self.right;
            (self.from, self.to, self.cross) = (self.x, self.end(p), 0.0);
        }
        self.phase -= dt;
        if !self.open {
            if self.phase <= 0.0 {
                self.open = true;
                self.phase = rand_range(rng, p.on.0, p.on.1);
                self.fire = 0.0;
            }
            return;
        }
        self.fire -= dt;
        if self.fire <= 0.0 {
            self.fire += p.rate;
            let vy = rand_range(rng, p.vel_y.0, p.vel_y.1);
            // `movingLeft` nunca cambia en el C#: el empuje es siempre hacia la izquierda
            let vx = rand_range(rng, p.vel_x.0, p.vel_x.1) - 200.0;
            shots::gumball(shots, self.x + ROOT.0, self.y + ROOT.1, vx, vy);
        }
        if self.phase <= 0.0 {
            self.open = false;
            self.phase = rand_range(rng, p.off.0, p.off.1);
        }
    }

    pub fn boxes(&self, out: &mut BoxList) {
        out.push(rect(self.x + 0.4, self.y - 58.6, 80.0, 189.4, HitRole::Both));
        out.push(ball(self.x, self.y + 90.0, 54.81, HitRole::Both));
    }
}
