//! `BaronessLevelJawbreaker` (el caramelo rompemuelas): persigue girando despacio; las bolas chicas siguen su estela.
use super::anim::{CLIP_FRAME, Facing};
use super::boxes::{BoxList, ball};
use super::tail::Tail;
use super::*;

const RADIUS: f32 = 84.44;
pub const MINI_RADIUS: f32 = 24.21;
/// `followPoint` del prefab, que gira con el: detras y un poco abajo.
const FOLLOW: (f32, f32) = (74.0, -9.0);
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
    tails: [Tail; MAX_MINIS],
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
            tails: [Tail::new(start); MAX_MINIS],
        }
    }

    /// `player`: el centro del jugador en el cuadro anterior (su `FixedUpdate` corre despues). `held`: un golpe de super
    /// lo para, pero las bolas chicas siguen hasta el.
    pub fn step(&mut self, p: &props::Jawbreaker, player: (f32, f32), held: bool, dt: f32) {
        self.t += dt;
        for tail in &mut self.tails {
            tail.step(p.speed, p.mini_space, dt);
        }
        if !held {
            self.chase(p, player, dt);
        }
        // `minis_cr`: una bola cada `miniSpace / homingSpeed`; la primera sigue al grande y la segunda a la primera
        let mut ahead = self.follow_point();
        let look = |from: f32, to: f32| if to < from { 1.0 } else { -1.0 };
        for (i, (tail, face)) in self.tails.iter_mut().zip(&mut self.facing).enumerate().take(p.minis as usize) {
            if self.t < p.mini_space / p.speed * (i + 1) as f32 {
                break;
            }
            tail.follow(ahead);
            face.step(look(tail.x, ahead.0), MINI_ANIM, dt);
            ahead = (tail.x, tail.y);
        }
        if !held {
            self.body.step(look(self.x, player.0), BODY_ANIM, dt);
        }
    }

    fn follow_point(&self) -> (f32, f32) {
        // `transform.right` apunta al reves de su rumbo
        let (rx, ry) = (-cosf(self.heading * DEG), -sinf(self.heading * DEG));
        (self.x + FOLLOW.0 * rx - FOLLOW.1 * ry, self.y + FOLLOW.0 * ry + FOLLOW.1 * rx)
    }

    fn chase(&mut self, p: &props::Jawbreaker, player: (f32, f32), dt: f32) {
        let (dx, dy) = (cosf(self.heading * DEG), sinf(self.heading * DEG));
        self.x += dx * p.speed * dt;
        self.y += dy * p.speed * dt;
        // `Quaternion.Slerp(actual, hacia el jugador, rotationSpeed * dt)`
        let mut diff = wrap_degrees(angle_of(player.0 - self.x, player.1 - self.y) - self.heading);
        if diff > 180.0 {
            diff -= 360.0;
        }
        self.heading += diff * (p.rotation * dt).min(1.0);
    }

    /// Las bolas chicas que ya salieron, de la primera a la ultima.
    pub fn minis(&self) -> impl Iterator<Item = (f32, f32)> + '_ {
        self.tails.iter().take_while(|t| t.out()).map(|t| (t.x, t.y))
    }

    pub fn boxes(&self, out: &mut BoxList) {
        out.push(ball(self.x, self.y, RADIUS, HitRole::Both));
    }
}
