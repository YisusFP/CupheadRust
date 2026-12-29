//! Los fantasmas (recto, ondulado, circular y grande) y el sombrero que suelta el ondulado.
use super::super::consts::*;
use super::super::props::Props;
use super::MausoleumGame;
use crate::levels::common::{rand_int, rand_range, rand01};
use crate::math::{atan2f, cosf, sinf, sqrtf};

pub const MAX_GHOSTS: usize = 24;
pub const MAX_HATS: usize = 4;

#[derive(Clone, Copy, Default)]
pub struct Ghost {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    /// Ondulado: direccion en que ondula. Circular: sitio respecto a la urna antes de girar (`localPosition`).
    pub norm_x: f32,
    pub norm_y: f32,
    /// Ondulado: fase de la onda. Circular: giro acumulado alrededor de la urna (`rotationBase`), en radianes.
    pub sine_angle: f32,
    pub anim_t: f32,
    /// Giro del transform (rad): BasicProjectile apunta el sprite y su collider hacia la urna.
    pub angle: f32,
    /// Radianes por segundo que gira el circular; 0 en los demas.
    pub spin: f32,
    pub kind: u8,
    /// MausoleumLevelRegularGhost.IsA: dos dibujos distintos para el mismo fantasma.
    pub variant: u8,
    pub flip_y: bool,
    pub active: bool,
    /// Nacido en la pausa de un parry: gasta quieto el primer cuadro al reanudar (Steam 114639 f1451).
    pub still: bool,
}

impl Ghost {
    /// `ccw`: MausoleumLevelCircleGhost sortea para que lado gira (`Rand.Bool`: true gira a +360).
    pub fn at((x, y): (f32, f32), kind: u8, p: &Props, ccw: bool) -> Self {
        let angle = atan2f(URN_POS.1 - y, URN_POS.0 - x);
        let (ca, sa) = (cosf(angle), sinf(angle));
        let speed = match kind {
            KIND_SINE => p.sine_speed,
            KIND_CIRCLE => p.circle_speed,
            KIND_BIG => p.big_speed,
            KIND_SMALL => p.little_speed,
            _ => p.reg_speed,
        };
        let mut g = Ghost {
            x,
            y,
            vx: ca * speed,
            vy: sa * speed,
            norm_x: 0.0,
            norm_y: 0.0,
            sine_angle: 0.0,
            anim_t: 0.0,
            angle,
            spin: 0.0,
            kind,
            variant: 0,
            flip_y: x > 0.0,
            active: true,
            still: kind == KIND_SMALL,
        };
        match kind {
            KIND_SINE => {
                (g.norm_x, g.norm_y) = sine_normal(x, y, ca, sa);
                g.fly(1.0 / 60.0); // move_cr da su primer paso en Start.
            }
            KIND_CIRCLE => {
                (g.norm_x, g.norm_y) = (x - URN_POS.0, y - URN_POS.1);
                g.spin = p.circle_rate * core::f32::consts::TAU * if ccw { 1.0 } else { -1.0 };
                g.flip_y = ccw;
            }
            _ => {}
        }
        g
    }

    /// Sitio donde nace un chico: `root` + un punto al azar, con el giro del grande (MausoleumLevelBigGhost.OnParry).
    pub(super) fn small_root(&self, root: (f32, f32), off: (f32, f32)) -> (f32, f32) {
        let (c, s) = (cosf(self.angle), sinf(self.angle));
        (self.x + root.0 * c - root.1 * s + off.0, self.y + root.0 * s + root.1 * c + off.1)
    }

    pub fn fly(&mut self, dt: f32) {
        if core::mem::take(&mut self.still) {
            return;
        }
        if self.kind == KIND_CIRCLE {
            // MausoleumLevelCircleGhost.Move: avanza recto hacia la urna y todo gira alrededor de ella.
            self.norm_x += self.vx * dt;
            self.norm_y += self.vy * dt;
            self.sine_angle += self.spin * dt;
            self.angle += self.spin * dt;
            let (c, s) = (cosf(self.sine_angle), sinf(self.sine_angle));
            self.x = URN_POS.0 + self.norm_x * c - self.norm_y * s;
            self.y = URN_POS.1 + self.norm_x * s + self.norm_y * c;
            return;
        }
        if self.kind == KIND_SINE {
            self.sine_angle += SINE_WAVE_SPEED * dt;
            let wave = sinf(self.sine_angle + SINE_WAVE_AMOUNT) * (SINE_WAVE_AMOUNT * 0.5);
            self.x += self.norm_x * wave;
            self.y += self.norm_y * wave;
        }
        self.x += self.vx * dt;
        self.y += self.vy * dt;
    }

    /// Donde esta cuando la fisica mira los contactos del cuadro. Todos menos el ondulado se mueven en FixedUpdate, un
    /// paso por delante de lo que guarda el estado; el ondulado, en Update (Steam 221426 f337 y f1504).
    pub(super) fn at_physics(&self) -> Self {
        let mut next = *self;
        if self.kind != KIND_SINE {
            next.fly(1.0 / 60.0);
        }
        next
    }

    /// Circulo del parry contra el BoxCollider2D, que gira con el sprite.
    pub(super) fn touches(&self, px: f32, py: f32, r: f32) -> bool {
        let (ox, oy, hw, hh) = match self.kind {
            KIND_SINE => (SINE_PARRY_OFF_X, SINE_PARRY_OFF_Y, SINE_PARRY_HW, SINE_PARRY_HH),
            KIND_CIRCLE => (CIRCLE_PARRY_OFF_X, CIRCLE_PARRY_OFF_Y, CIRCLE_PARRY_HW, CIRCLE_PARRY_HH),
            KIND_BIG => (BIG_PARRY_OFF_X, BIG_PARRY_OFF_Y, BIG_PARRY_HW, BIG_PARRY_HH),
            KIND_SMALL => (
                REG_PARRY_OFF_X * SMALL_SCALE,
                REG_PARRY_OFF_Y * SMALL_SCALE,
                REG_PARRY_HW * SMALL_SCALE,
                REG_PARRY_HH * SMALL_SCALE,
            ),
            _ => (REG_PARRY_OFF_X, REG_PARRY_OFF_Y, REG_PARRY_HW, REG_PARRY_HH),
        };
        let (c, s) = (cosf(self.angle), sinf(self.angle));
        let (dx, dy) = (px - self.x, py - self.y);
        crate::levels::common::circle_box(dx * c + dy * s, dy * c - dx * s, r, ox, oy, hw, hh)
    }
}

/// CalculateSin() de MausoleumLevelSineGhost.cs
fn sine_normal(x: f32, y: f32, ca: f32, sa: f32) -> (f32, f32) {
    let (hx, hy) = (ca * 0.5, sa * 0.5);
    let denom = hy - y;
    if denom.abs() > 1e-4 {
        let slope = -(hx - x) / denom;
        let len = sqrtf(1.0 + slope * slope);
        (1.0 / len, slope / len)
    } else {
        (-sa, ca)
    }
}

/// Mausoleum_Sine_Ghost_Hat (SpriteDeathParts): el sombrero que suelta el ondulado al morir.
#[derive(Clone, Copy, Default)]
pub struct Hat {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub t: f32,
    /// `HatA`: cual de las dos animaciones.
    pub variant: u8,
    pub active: bool,
}

impl Hat {
    pub(super) fn step(&mut self, dt: f32) {
        self.x += self.vx * dt;
        self.y += self.vy * dt;
        self.vy += HAT_GRAVITY; // Por cuadro, no por segundo.
        self.t += dt;
        self.active = self.y >= HAT_GONE_Y;
    }
}

/// MausoleumLevelBigGhost.OnParry: en su lugar salen dos chicos, que no cuentan para la ola.
pub(super) fn split_big(g: &mut MausoleumGame, big: &Ghost) {
    for root in SMALL_ROOTS {
        let mut side = || rand01(&mut g.rng) * if rand_int(&mut g.rng, 0, 2) == 1 { 1.0 } else { -1.0 };
        let (x, y) = (side(), side());
        let r = SMALL_RADIUS * rand01(&mut g.rng) / sqrtf(x * x + y * y).max(1e-5);
        let mut small = Ghost::at(big.small_root(root, (x * r, y * r)), KIND_SMALL, g.props(), false);
        small.variant = rand_int(&mut g.rng, 0, 2) as u8;
        if let Some(slot) = g.ghosts.iter_mut().find(|s| !s.active) {
            *slot = small;
        }
    }
}

/// MausoleumLevelSineGhost.Die
pub(super) fn drop_hat(g: &mut MausoleumGame, x: f32, y: f32) {
    let hat = Hat {
        x,
        y,
        vx: rand_range(&mut g.rng, HAT_VX.0, HAT_VX.1),
        vy: rand_range(&mut g.rng, HAT_VY.0, HAT_VY.1),
        t: 0.0,
        variant: rand_int(&mut g.rng, 0, 2) as u8,
        active: true,
    };
    if let Some(slot) = g.hats.iter_mut().find(|h| !h.active) {
        *slot = hat;
    }
}
