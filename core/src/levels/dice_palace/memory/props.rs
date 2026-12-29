//! `LevelProperties.DicePalaceFlyingMemory.GetMode`: Simple, Normal y Experto.

pub struct Props {
    pub hp: f32,
    /// `angleString`: rumbos (grados) que toma tras cada pareja fallada.
    pub angles: &'static [[f32; 12]],
    /// `bounceSpeed` y `punishSpeed`.
    pub speed: f32,
    pub rush: f32,
    /// `attackAnti`: quieto antes de disparar.
    pub brace: f32,
    /// `shotDelayRange`.
    pub reload: (f32, f32),
    /// `angleAdditionString`: grados que se tuerce cada 2 o 4 rebotes.
    pub drift: &'static [f32],
    /// `patternOrder`: repartos de las 12 cartas, por filas.
    pub decks: &'static [[u8; 12]],
}

/// `bounceCount`.
pub const BOUNCES: [u8; 2] = [2, 4];
/// `directionChangeDelay`: quieto al fallar y al abrirse.
pub const HALT: f32 = 1.3;
/// `punishTime`.
pub const PUNISH: f32 = 6.0;
/// `incrementSpeedBy`, por cuadro dibujado: tambien corre en la pausa del parry.
pub const RAMP: f32 = 5.0;
/// `initialRevealTime`.
pub const REVEAL: f32 = 2.1;
/// `spreadBullets`, `spreadAngle` y `spreadSpeed`: de 0 a 300 grados.
pub const SPREAD: usize = 6;
pub const SPREAD_STEP: f32 = 300.0 / (SPREAD - 1) as f32;
pub const NOTE_SPEED: f32 = 500.0;
/// `musicDeathTimer`.
pub const NOTE_LIFE: f32 = 0.4;

/// "1A,3B,.." -> `DicePalaceFlyingMemoryLevelCard.Card`: 1A Cuphead, 1B fichas, 2A flores, 2B escudo, 3A huso, 3B
/// Mugman.
const fn deck(s: &[u8; 35]) -> [u8; 12] {
    let (mut out, mut i) = ([0; 12], 0);
    while i < 12 {
        out[i] = (s[3 * i] - b'1') * 2 + s[3 * i + 1] - b'A';
        i += 1;
    }
    out
}

const A: [f32; 12] = [220.0, 45.0, 125.0, 325.0, 37.0, 140.0, 305.0, 55.0, 135.0, 235.0, 40.0, 140.0];
const B: [f32; 12] = [215.0, 40.0, 120.0, 320.0, 36.0, 135.0, 300.0, 50.0, 130.0, 230.0, 35.0, 135.0];
const C: [f32; 12] = [225.0, 50.0, 130.0, 330.0, 42.0, 145.0, 310.0, 60.0, 140.0, 240.0, 44.0, 145.0];

/// Los 12 repartos de Normal. Experto usa los mismos en otro orden, que no importa: se elige uno al azar.
const DECKS: [[u8; 12]; 12] = [
    deck(b"1A,3B,2B,3B,1B,3A,1B,2A,1A,2A,3A,2B"),
    deck(b"3B,1B,2B,1B,2A,3A,1A,3B,2B,2A,1A,3A"),
    deck(b"2B,2A,1A,1A,3B,3A,2B,1B,1B,3B,2A,3A"),
    deck(b"3B,2B,1B,1A,2B,3A,1B,2A,1A,2A,3A,3B"),
    deck(b"3A,2A,3A,1A,1A,2B,3B,2A,2B,3B,1B,1B"),
    deck(b"1B,1A,3B,1B,3A,2A,2B,1A,2B,2A,3A,3B"),
    deck(b"2A,3B,1A,1A,2B,3A,3B,1B,1B,3A,2A,2B"),
    deck(b"1A,2B,3B,3A,3B,1A,1B,2A,2A,2B,3A,1B"),
    deck(b"3A,2A,1A,2B,1A,3B,1B,2A,2B,1B,3B,3A"),
    deck(b"2A,1A,1B,3B,1B,3A,2A,2B,1A,3B,2B,3A"),
    deck(b"1B,3A,3A,3B,2A,2B,1B,1A,3B,1A,2B,2A"),
    deck(b"2B,3A,3B,2A,2A,2B,1A,1A,1B,3B,3A,1B"),
];

pub static PROPS: [Props; 3] = [
    Props {
        hp: 800.0,
        angles: &[A, B],
        speed: 530.0,
        rush: 730.0,
        brace: 0.5,
        reload: (1.8, 3.3),
        drift: &[0.0],
        decks: &[DECKS[0], DECKS[3], DECKS[7], DECKS[9], DECKS[11]],
    },
    Props {
        hp: 800.0,
        angles: &[A, B, C],
        speed: 530.0,
        rush: 730.0,
        brace: 0.5,
        reload: (1.8, 3.3),
        drift: &[0.0],
        decks: &DECKS,
    },
    Props {
        hp: 1000.0,
        angles: &[A],
        speed: 600.0,
        rush: 900.0,
        brace: 1.0,
        reload: (1.4, 2.8),
        drift: &[5.0, -3.0, 8.0, -6.0, 7.0, -4.0, 8.0, -6.0, 1.0, -5.0, -5.0],
        decks: &DECKS,
    },
];
