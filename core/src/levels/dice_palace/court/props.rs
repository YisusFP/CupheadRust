//! `LevelProperties.DicePalaceMain.GetMode`: Simple, Normal y Experto.

pub struct Props {
    pub hp: f32,
    /// `cards.cardString`: `R` normal, `P` rosa.
    pub cards: &'static [&'static [u8]],
}

/// `dice.movementSpeed` (radianes por segundo).
pub const DICE_SPEED: f32 = 1.5;
pub const REVEAL_DELAY: f32 = 2.0;
pub const PAUSE_WHEN_ROLLED: f32 = 1.0;
pub const CARD_SPEED: f32 = 410.0;
/// `cardDelay` es 0,3 s; en Steam sale una carta cada 18 o 19 cuadros (18,5 de media en 120 cartas).
pub const CARD_FRAMES: f32 = 18.5;
pub const HESITATE: f32 = 3.0;
/// `cardSideOrder` (`true` = desde la izquierda).
pub const SIDES: [bool; 12] = [true, false, true, false, true, true, false, true, false, true, false, false];

pub static PROPS: [Props; 3] = [
    Props { hp: 600.0, cards: &[b"RRPRPRRRPRRP", b"RRRPRPRRPRRP", b"RRPRRRPRPRRP", b"RRRPRRPRRPRP"] },
    Props {
        hp: 600.0,
        cards: &[
            b"RRPRPRRRPRRP",
            b"RRRPRPRRPRRP",
            b"RRPRRPRPRRPR",
            b"RRRPRRPRRPRP",
            b"RPRRRPRPRRPR",
            b"RRPRRRPRPRRP",
            b"RRRPRPRRPRPR",
            b"RPRRPRPRRPRR",
            b"RRRPRRPRRPRP",
            b"RPRRRPRPRRPR",
            b"RRPRRPRRRPRR",
        ],
    },
    Props {
        hp: 750.0,
        cards: &[
            b"RPRRRPRPRRRRPRRP",
            b"RRPRRRRPRPRRRPRR",
            b"RRRPRRRPRRRPRPRR",
            b"RRPRRPRPRRRRPRRP",
            b"RPRRPRRRPRRPRRRR",
            b"RRRPRPRRRPRRRPRR",
            b"RPRRRRPRRRPRRPRP",
            b"RRPRPRRRPRRRRPRR",
            b"RPRPRRRRPRRPRRRP",
            b"RRRPRPRRPRPRRPRR",
            b"RRPRRPRRPRRRRPRR",
            b"RRPRPRRRPRRRRPRP",
            b"RRPRRPRPRRRPRRRR",
        ],
    },
];
