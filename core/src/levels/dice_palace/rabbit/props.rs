//! `LevelProperties.DicePalaceRabbit.GetMode`: Simple, Normal y Experto.

pub struct Props {
    pub hp: f32,
    pub wand: Wand,
    pub parry: Parry,
}

/// `MagicWand`: el circulo de calaveras.
pub struct Wand {
    /// `bulletSpeed`: a cuanto se cierra (px/s).
    pub speed: f32,
    /// `attackDelayRange`: cuanto gira.
    pub spin: (f32, f32),
    pub hesitate: f32,
}

/// `MagicParry`: la fila de cartas.
pub struct Parry {
    /// `attackDelayRange`: lo que tiemblan antes de salir, y lo que tarda cada una en aparecer.
    pub charge: (f32, f32),
    pub speed: f32,
    /// `pinkString`: posiciones rosas de cada tanda, contando desde 1 (0 = ninguna).
    pub pinks: &'static [(u8, u8)],
}

/// Lo que esperan los dos ataques antes de empezar (`initialAttackDelay`).
pub const WAND_DELAY: f32 = 2.0;
pub const PARRY_DELAY: f32 = 1.0;
/// `spinningSpeed` (grados/s) y `circleDiameter`.
pub const SPIN_SPEED: f32 = 500.0;
pub const DIAMETER: f32 = 530.0;
/// `safeZoneString`.
#[rustfmt::skip]
pub const SAFE_ZONES: [u8; 33] = [
    1, 4, 7, 8, 9, 6, 3, 2, 4, 6, 7, 2, 9, 3, 8, 1, 8, 7, 3, 4, 2, 8, 6, 1, 9, 4, 3, 8, 2, 1, 9, 6, 8,
];
/// `GetSafeZone`: hueco del circulo para cada numero de la lista. Los que no estan en su tabla dan 0.
pub const GAPS: [u8; 10] = [0, 5, 4, 3, 6, 0, 2, 7, 0, 1];
/// `magicPositions`, desde el borde izquierdo de la pantalla.
pub const CARDS_X: [f32; 9] = [25.0, 135.0, 245.0, 355.0, 465.0, 575.0, 685.0, 795.0, 905.0];
pub const CARDS_Y_OFFSET: f32 = 100.0;
/// `Pattern`: `true` = cartas (`MagicParry`), `false` = calaveras (`MagicWand`).
#[rustfmt::skip]
pub const PATTERN: [bool; 22] = [
    false, true, false, false, true, false, false, true, false, true, false,
    true, false, false, true, false, false, false, true, false, false, true,
];

#[rustfmt::skip]
const PAIRS: &[(u8, u8)] = &[
    (1, 6), (5, 9), (4, 7), (4, 8), (2, 8), (1, 5), (3, 9), (2, 9), (1, 5), (3, 7), (4, 8), (5, 9), (2, 6), (4, 6),
    (1, 7), (3, 9), (2, 7), (1, 5), (6, 9), (2, 8), (1, 4), (5, 9), (1, 9), (3, 7), (2, 6), (1, 5), (2, 8),
];
/// Experto: una sola rosa por tanda.
#[rustfmt::skip]
const SINGLES: &[(u8, u8)] = &[
    (1, 0), (8, 0), (7, 0), (2, 0), (9, 0), (3, 0), (6, 0), (1, 0), (8, 0), (2, 0), (9, 0), (4, 0), (7, 0), (2, 0),
    (7, 0), (3, 0), (9, 0), (1, 0), (4, 0), (1, 0), (8, 0), (2, 0), (6, 0), (3, 0), (1, 0), (7, 0), (2, 0), (9, 0),
    (4, 0), (9, 0), (1, 0), (7, 0), (1, 0), (8, 0), (3, 0), (7, 0), (9, 0), (4, 0), (9, 0), (2, 0), (8, 0), (3, 0),
    (9, 0), (1, 0), (6, 0), (2, 0), (8, 0), (3, 0), (1, 0), (7, 0), (9, 0), (1, 0), (6, 0),
];

const NORMAL: Props = Props {
    hp: 700.0,
    wand: Wand { speed: 175.0, spin: (1.5, 2.5), hesitate: 1.0 },
    parry: Parry { charge: (2.0, 2.8), speed: 405.0, pinks: PAIRS },
};

/// Simple es identico a Normal.
pub static PROPS: [Props; 3] = [
    NORMAL,
    NORMAL,
    Props {
        hp: 850.0,
        wand: Wand { speed: 245.0, spin: (1.3, 2.4), hesitate: 0.4 },
        parry: Parry { charge: (1.5, 2.0), speed: 465.0, pinks: SINGLES },
    },
];
