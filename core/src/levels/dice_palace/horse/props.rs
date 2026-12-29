//! `LevelProperties.DicePalaceFlyingHorse.GetMode`: Simple, Normal y Experto.

pub struct Props {
    pub hp: f32,
    /// `initialSpeed` y `giftDelay` de los regalos.
    pub gift_speed: f32,
    pub gift_delay: f32,
    pub jockey_hp: f32,
    /// `delayString`: segundos entre caballitos.
    pub delays: &'static [&'static [f32]],
    /// `miniTypeString`: 1 y 2 solo corren; el 3 suelta a su jinete.
    pub types: &'static [&'static [u8]],
}

/// `giftPositionStringX`, desde el borde izquierdo.
pub const GIFT_X: [f32; 13] =
    [100.0, 600.0, 350.0, 477.0, 100.0, 285.0, 600.0, 100.0, 550.0, 300.0, 100.0, 480.0, 600.0];
/// `giftPositionStringY`, desde el techo.
pub const GIFT_Y: [f32; 14] =
    [100.0, 360.0, 245.0, 160.0, 360.0, 200.0, 100.0, 345.0, 150.0, 275.0, 360.0, 100.0, 255.0, 180.0];
/// Largo del texto de cualquier entrada de esas dos listas. El original compara el turno con esto y no con el largo de la
/// lista (ver `gifts::next_turn`).
pub const TEXT_LEN: u8 = 3;

const fn three_digits(list: &[f32]) -> bool {
    let mut i = 0;
    while i < list.len() {
        if list[i] < 100.0 || list[i] >= 1000.0 {
            return false;
        }
        i += 1;
    }
    true
}
const _: () = assert!(three_digits(&GIFT_X) && three_digits(&GIFT_Y));

/// `playerAimRange`: regalos entre uno y otro dirigidos al jugador (`RandomInt` no llega al mayor).
pub const AIM: (i32, i32) = (2, 5);
/// `explosionTime`, `explosionSpeed` y cuantas balas salen (`spreadCount`: cada 45 grados).
pub const FUSE: f32 = 1.0;
pub const BULLET_SPEED: f32 = 200.0;
pub const SPREAD: usize = 8;

/// `miniSpeedRange`.
pub const RUN_SPEED: (f32, f32) = (270.0, 450.0);
/// `miniThreeJockeySpeed` y `miniThreeProxString`.
pub const JOCKEY_SPEED: f32 = 600.0;
pub const PROX: [f32; 12] = [0.0, 100.0, 50.0, 0.0, 120.0, 0.0, -50.0, 0.0, 80.0, -20.0, 0.0, 50.0];

const WAIT_A: &[f32] = &[1.0, 1.4, 1.6, 1.0, 1.8, 1.4, 1.0, 1.0, 1.5, 1.2, 1.0, 1.3, 1.4];
const WAIT_B: &[f32] = &[1.0, 1.0, 1.5, 1.5, 1.2, 1.3, 1.0, 1.8, 1.6, 1.4, 1.6, 1.3];
const TYPE_A: &[u8] = &[1, 2, 1, 3, 1, 2, 1, 2, 3, 1, 2, 2, 1, 3, 1, 2, 1, 2, 1, 3];
const TYPE_B: &[u8] = &[1, 2, 1, 2, 1, 3, 1, 2, 3, 1, 2, 1, 2, 2, 3, 2, 1, 2, 1, 3];

pub static PROPS: [Props; 3] = [
    Props { hp: 1000.0, gift_speed: 300.0, gift_delay: 3.0, jockey_hp: 999.0, delays: &[WAIT_A], types: &[TYPE_A] },
    Props {
        hp: 1000.0,
        gift_speed: 300.0,
        gift_delay: 3.0,
        jockey_hp: 999.0,
        delays: &[WAIT_A, WAIT_B],
        types: &[TYPE_A, TYPE_B],
    },
    Props {
        hp: 1200.0,
        gift_speed: 350.0,
        gift_delay: 1.5,
        jockey_hp: 9999.0,
        delays: &[
            &[1.0, 1.3, 1.4, 1.0, 1.5, 1.2, 1.2, 1.3, 1.7, 1.4, 1.3, 1.6],
            // la quinta entrada esta vacia en el original: `FloatTryParse` falla y deja 0
            &[1.0, 1.2, 1.5, 1.0, 0.0, 1.4, 1.6, 1.0, 1.1, 1.3, 1.4, 1.6, 1.2, 1.0],
        ],
        types: &[
            &[1, 2, 1, 3, 1, 2, 1, 1, 3, 1, 2, 3, 1, 2, 3, 1, 2, 2, 3, 2, 2, 1, 1, 3, 1, 1, 2, 1, 3],
            &[1, 2, 3, 1, 2, 2, 1, 3, 1, 2, 3, 1, 2, 1, 1, 3, 1, 2, 3, 1, 2, 2, 1, 3, 1, 2, 2, 3],
        ],
    },
];
