//! Efectos sueltos (`Effect.Create`): nacen en un punto y viven lo que dura su animacion. No tocan el juego (ni
//! siquiera gastan `state.rng`): el nucleo solo dice que efecto, donde y desde cuando, para que todas las
//! plataformas dibujen lo mismo.
use super::*;

pub(super) const N_FX: usize = 40;

/// `PirateFx::kind` (0 = libre).
pub const FX_MUZZLE: u8 = 1;
pub const FX_WHISTLE: u8 = 2;
pub const FX_CANNON_SMOKE: u8 = 3;
pub const FX_BULLET_DIE: u8 = 4;
pub const FX_PINK_DIE: u8 = 5;
pub const FX_BUBBLE_DIE: u8 = 6;
pub const FX_INK_DIE: u8 = 7;
pub const FX_DOG_SPLASH: u8 = 8;
pub const FX_DOG_BOOM: u8 = 9;
pub const FX_BARREL_DUST: u8 = 10;
pub const FX_SPLAT_SMALL: u8 = 11;
pub const FX_SPLAT_LARGE: u8 = 12;

/// Cuadros que dura cada uno (las animaciones van a 24 por segundo).
const LIFE: [i16; 13] = [0, 35, 38, 35, 13, 13, 13, 18, 28, 25, 58, 25, 50];

/// `Pirate_Ink_Overlay.prefab`: tres grupos de manchas (x, y, grande).
#[rustfmt::skip]
const SPLATS: [&[(i16, i16, bool)]; 3] = [
    &[(129, 34, false), (-136, 135, false), (-287, -19, false), (-462, 248, true), (240, -149, true), (89, 239, true),
      (390, 103, true), (-55, -10, true), (-114, -194, false), (-515, 14, false), (-199, 280, false),
      (407, 269, false), (481, -175, false), (-369, -212, false)],
    &[(-163, -161, false), (-311, 141, false), (343, -210, true), (84, 69, true), (-465, 229, true),
      (-512, -293, false), (-423, -70, false), (352, 224, false), (-106, 206, true), (-193, -10, true),
      (476, 20, true), (84, -141, false), (6, -310, false)],
    &[(-449, 257, false), (524, 158, true), (-508, 43, true), (-68, 46, true), (-233, -211, false), (351, 297, true),
      (-460, -174, false), (-527, -298, false), (372, -209, true), (229, 140, true), (-235, 237, true),
      (157, -175, true), (-276, 16, false), (-8, 224, false), (-49, -116, false), (445, -66, false)],
];
/// `DELAY_MAX` pasos de `DELAY_WAIT` (0.025 s = 1.5 cuadros).
const SPLAT_STEPS: u32 = 10;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub(super) struct Fx {
    pub x: f32,
    pub y: f32,
    pub kind: u8,
    /// Variante de la animacion (a, b, c...).
    pub variant: u8,
    /// Cuadros desde que nacio; negativo mientras espera su turno.
    pub t: i16,
}

impl Slot for Fx {
    fn is_free(&self) -> bool {
        self.kind == 0
    }
}

/// Numero barato y repetible para variantes y retardos (no altera el azar de la pelea).
pub(super) fn scramble(a: u32, b: u32) -> u32 {
    let h = a.wrapping_mul(0x9e37_79b9) ^ b.wrapping_mul(0x85eb_ca6b);
    h ^ (h >> 15)
}

impl PirateState {
    pub(super) fn add_fx(&mut self, kind: u8, x: f32, y: f32) {
        self.add_fx_as(kind, x, y, scramble(self.frame, x as i32 as u32 ^ u32::from(kind)) as u8);
    }

    pub(super) fn add_fx_as(&mut self, kind: u8, x: f32, y: f32, variant: u8) {
        self.fx.add(Fx { x, y, kind, variant, t: 0 });
    }

    /// `splats_cr`: un grupo al azar y cada mancha con su retardo.
    pub(super) fn add_splats(&mut self) {
        let group = SPLATS[scramble(self.frame, 7) as usize % SPLATS.len()];
        for (i, &(x, y, large)) in group.iter().enumerate() {
            let h = scramble(self.frame, i as u32 + 11);
            let delay = (h % SPLAT_STEPS * 3 / 2) as i16;
            let kind = if large { FX_SPLAT_LARGE } else { FX_SPLAT_SMALL };
            let variant = (h >> 8) as u8;
            self.fx.add(Fx { x: f32::from(x), y: f32::from(y), kind, variant, t: -delay });
        }
    }

    pub(super) fn step_fx(&mut self) {
        for f in self.fx.active_mut().iter_mut().filter(|f| f.kind != 0) {
            f.t += 1;
            if f.t >= LIFE[f.kind as usize] {
                f.kind = 0;
            }
        }
        self.fx.trim();
    }
}
