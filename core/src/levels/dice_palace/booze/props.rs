//! `LevelProperties.DicePalaceBooze.GetMode`: Simple, Normal y Experto.

pub struct Props {
    /// Vida de cada bebida (las tres iguales).
    pub hp: f32,
    /// `beamAppearDelayRange`.
    pub spray: (f32, f32),
    pub tumbler_delays: [f32; 7],
    pub olive_speed: f32,
    /// `olivePositionStringX`, desde el borde izquierdo + 50. Hay tantas aceitunas como listas.
    pub olive_x: &'static [&'static [f32]],
    /// `olivePositionStringY`, desde el suelo.
    pub olive_y: &'static [&'static [f32]],
}

/// `delaySubstractAmount`: cada bebida que cae acorta las esperas de las demas.
pub const HURRY: f32 = 0.3;
pub const DECANTER_DELAYS: [f32; 8] = [2.9, 3.5, 4.2, 3.4, 2.8, 4.2, 3.0, 3.4];
pub const WARNING: f32 = 0.75;
pub const OLIVE_HP: f32 = 8.0;
pub const OLIVE_DELAY: f32 = 3.6;
/// `moveString`: vuelos antes de disparar.
pub const OLIVE_MOVES: [u8; 6] = [3, 5, 4, 3, 3, 4];
pub const OLIVE_STOP: f32 = 1.0;
pub const OLIVE_HESITATE: f32 = 1.0;
pub const BULLET_SPEED: f32 = 350.0;
/// `pinkString`: tiros normales antes de uno rosa.
pub const PINKS: [u8; 2] = [1, 2];

const X_A: &[f32] = &[0.0, 500.0, 700.0, 300.0, 725.0, 150.0, 500.0];
const X_B: &[f32] = &[100.0, 400.0, 600.0, 250.0, 450.0];
const Y_A: &[f32] = &[400.0, 650.0, 375.0, 500.0];
const Y_B: &[f32] = &[600.0, 475.0, 550.0, 450.0];
const SLOW: [f32; 7] = [4.6, 5.0, 5.4, 5.8, 4.1, 5.5, 5.6];

pub static PROPS: [Props; 3] = [
    Props { hp: 215.0, spray: (0.9, 1.2), tumbler_delays: SLOW, olive_speed: 500.0, olive_x: &[X_A], olive_y: &[Y_A] },
    Props {
        hp: 215.0,
        spray: (0.9, 1.2),
        tumbler_delays: SLOW,
        olive_speed: 500.0,
        olive_x: &[X_A, X_B],
        olive_y: &[Y_A, Y_B],
    },
    Props {
        hp: 265.0,
        spray: (0.8, 1.3),
        tumbler_delays: [4.6, 5.0, 4.4, 5.1, 4.1, 5.5, 5.6],
        olive_speed: 530.0,
        olive_x: &[X_A, &[550.0, 200.0, 650.0, 50.0], X_B],
        olive_y: &[&[400.0, 650.0, 375.0, 525.0], &[425.0, 500.0, 625.0], Y_B],
    },
];
