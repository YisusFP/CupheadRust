//! `BaronessLevelJawbreaker` (el caramelo rompemuelas): persigue girando despacio; las bolas chicas siguen su estela.
use super::anim::{CLIP_FRAME, Facing};
use super::boxes::{BoxList, ball};
use super::*;

const RADIUS: f32 = 84.44;
pub const MINI_RADIUS: f32 = 24.21;
/// Steam: cada bola va `miniSpace` + 135 px de estela atras (380 px en Regular: 86 cuadros, 212544).
const LAG_EXTRA: f32 = 135.0;
/// Un punto de estela cada 10 px: 80 cubren las dos bolas de Expert.
const STEP: f32 = 10.0;
const TRAIL: usize = 80;
pub const MAX_MINIS: usize = 2;
/// Bucle, giro y evento `Turn` del grande (12 y 10 cuadros) y de las bolas chicas (3 a 12 fps y 5 a 12 fps).
const BODY_ANIM: (f32, f32, f32) = (12.0 * CLIP_FRAME, 10.0 * CLIP_FRAME, 5.0 * CLIP_FRAME);
const MINI_ANIM: (f32, f32, f32) = (6.0 * CLIP_FRAME, 10.0 * CLIP_FRAME, 6.0 * CLIP_FRAME);
/// `killminis_cr`.
pub const MINI_DEATH_GAP: f32 = 0.8;

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Jaw {
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// Rumbo en grados; arranca hacia la izquierda.
    pub heading: f32,
    pub body: Facing,
    /// Hacia donde mira cada bola chica: a la que va delante.
    pub facing: [Facing; MAX_MINIS],
    trail: [(f32, f32); TRAIL],
    newest: u8,
    len: u8,
}

impl Jaw {
    pub fn new() -> Self {
        let start = (EMERGE.0, EMERGE.1 + 10.0);
        Jaw {
            x: start.0,
            y: start.1,
            t: 0.0,
            heading: 180.0,
            body: Facing::default(),
            facing: [Facing::default(); MAX_MINIS],
            trail: [start; TRAIL],
            newest: 0,
            len: 1,
        }
    }

    pub fn step(&mut self, p: &props::Jawbreaker, player: (f32, f32), dt: f32) {
        self.t += dt;
        let (dx, dy) = (cosf(self.heading * DEG), sinf(self.heading * DEG));
        self.x += dx * p.speed * dt;
        self.y += dy * p.speed * dt;
        // `Quaternion.Slerp(actual, hacia el jugador, rotationSpeed * dt)`
        let mut diff = wrap_degrees(angle_of(player.0 - self.x, player.1 - self.y) - self.heading);
        if diff > 180.0 {
            diff -= 360.0;
        }
        self.heading += diff * (p.rotation * dt).min(1.0);
        let last = self.trail[self.newest as usize];
        if (self.x - last.0) * (self.x - last.0) + (self.y - last.1) * (self.y - last.1) >= STEP * STEP {
            self.newest = (self.newest + 1) % TRAIL as u8;
            self.trail[self.newest as usize] = (self.x, self.y);
            self.len = (self.len + 1).min(TRAIL as u8);
        }
        let look = |from: f32, to: f32| if to < from { 1.0 } else { -1.0 };
        self.body.step(look(self.x, player.0), BODY_ANIM, dt);
        let mut ahead = self.x;
        let mut at = [None; MAX_MINIS];
        for (slot, (x, _)) in at.iter_mut().zip(self.minis(p)) {
            *slot = Some(x);
        }
        for (f, x) in self.facing.iter_mut().zip(at) {
            let Some(x) = x else { break };
            f.step(look(x, ahead), MINI_ANIM, dt);
            ahead = x;
        }
    }

    /// El punto de la estela a `dist` px por detras.
    fn behind(&self, dist: f32) -> (f32, f32) {
        let (mut from, mut left) = ((self.x, self.y), dist);
        for k in 0..self.len as usize {
            let to = self.trail[(self.newest as usize + TRAIL - k) % TRAIL];
            let seg = sqrtf((to.0 - from.0) * (to.0 - from.0) + (to.1 - from.1) * (to.1 - from.1));
            if seg >= left && seg > 0.0 {
                let f = left / seg;
                return (from.0 + (to.0 - from.0) * f, from.1 + (to.1 - from.1) * f);
            }
            left -= seg;
            from = to;
        }
        from
    }

    /// Las bolas chicas que ya salieron, de la primera a la ultima.
    pub fn minis(&self, p: &props::Jawbreaker) -> impl Iterator<Item = (f32, f32)> + '_ {
        let gap = p.mini_space;
        let out = (floorf(self.t / (gap / p.speed)) as usize).min(p.minis as usize);
        (0..out).map(move |i| self.behind((gap + LAG_EXTRA) * (i + 1) as f32))
    }

    pub fn boxes(&self, out: &mut BoxList) {
        out.push(ball(self.x, self.y, RADIUS, HitRole::Both));
    }
}
