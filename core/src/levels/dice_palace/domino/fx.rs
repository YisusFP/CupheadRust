//! Efectos que dejan la bola y el pajaro (`Effect`): solo dibujo.
use super::*;

/// `Dice_Palace_Domino_Bouncy_Ball_Hit`: tres dibujos, de 8, 6 y 7 cuadros.
pub const HIT: u8 = 1;
/// `Explosion_Small_Light`.
pub const BLAST: u8 = 4;
/// `DicePalaceDomino_Effect_BirdDeath`.
pub const POOF: u8 = 5;
/// Segundos hasta `OnEffectComplete`, por `kind`.
const LAST: [f32; 6] = [0.0, 7.0 / 24.0, 5.0 / 24.0, 6.0 / 24.0, 14.0 / 24.0, 10.0 / 24.0];

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Fx {
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// Grados (`randomRotation`).
    pub rot: f32,
    /// 0 = casilla libre; `HIT` lleva sumado su dibujo.
    pub kind: u8,
    pub flip_x: bool,
    pub flip_y: bool,
}

impl Slot for Fx {
    fn is_free(&self) -> bool {
        self.kind == 0
    }
}

impl Fx {
    /// En el techo sale de cabeza.
    pub fn hit(x: f32, y: f32, flip_y: bool, rng: &mut u32) -> Fx {
        Fx { x, y, kind: HIT + rand_int(rng, 0, 3) as u8, flip_x: rand_bool(rng), flip_y, ..Fx::default() }
    }

    pub fn blast(x: f32, y: f32, rng: &mut u32) -> Fx {
        Fx { x, y, kind: BLAST, rot: rand_range(rng, 0.0, 360.0), ..Fx::default() }
    }

    pub fn poof(x: f32, y: f32, rng: &mut u32) -> Fx {
        Fx { x, y, kind: POOF, flip_x: rand_bool(rng), rot: rand_range(rng, 0.0, 360.0), ..Fx::default() }
    }
}

impl DominoState {
    pub(super) fn step_fx(&mut self, dt: f32) {
        for f in self.fx.active_mut().iter_mut().filter(|f| f.kind != 0) {
            f.t += dt;
            if f.t >= LAST[f.kind as usize] {
                f.kind = 0;
            }
        }
        self.fx.trim();
    }
}
