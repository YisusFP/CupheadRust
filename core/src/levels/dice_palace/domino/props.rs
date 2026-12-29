//! `LevelProperties.DicePalaceDomino.GetMode`: Simple, Normal y Experto.

pub struct Props {
    pub hp: f32,
    /// `floorSpeed`: el piso, los picos y la fuerza sobre el jugador.
    pub floor_speed: f32,
    pub ball_speed: f32,
    /// `angleString`: grados bajo (o sobre) la horizontal.
    pub angles: &'static [f32],
    /// `upDownString`: `true` = sale hacia arriba.
    pub ups: &'static [bool],
    /// `projectileTypeString`: `true` = rosa.
    pub pinks: &'static [bool],
    pub ball_delay: (f32, f32),
    pub bird_speed: f32,
    pub bird_delay: (f32, f32),
    /// `initialAttackDelay`, igual en la bola y en el pajaro.
    pub warning: f32,
}

pub const SWING_SPEED: f32 = 1.3;
pub const SWING_REACH: f32 = 80.0;
pub const BIRD_HP: f32 = 20.0;
/// `Pattern[7]`: `true` = pajaro.
pub const PATTERN: [bool; 7] = [false, false, true, false, false, false, true];

const U: bool = true;
const D: bool = false;
const P: bool = true;
const R: bool = false;

const ANGLES: &[f32] = &[70.0, 72.0, 68.0, 66.0, 68.0, 65.0, 70.0, 67.0, 65.0, 69.0, 66.0];
const UPS: &[bool] = &[U, U, D, U, D, D, D, U, D, U, U, D, U, D, D];

pub static PROPS: [Props; 3] = [
    Props {
        hp: 600.0,
        floor_speed: 270.0,
        ball_speed: 575.0,
        angles: ANGLES,
        ups: UPS,
        pinks: &[R, R, R, P, R, R, R, P],
        ball_delay: (1.0, 1.0),
        bird_speed: 350.0,
        bird_delay: (1.0, 1.5),
        warning: 2.0,
    },
    Props {
        hp: 600.0,
        floor_speed: 300.0,
        ball_speed: 575.0,
        angles: ANGLES,
        ups: UPS,
        pinks: &[R, R, P, R, P, R, R, P],
        ball_delay: (1.0, 1.5),
        bird_speed: 350.0,
        bird_delay: (1.0, 1.5),
        warning: 2.0,
    },
    Props {
        hp: 750.0,
        floor_speed: 360.0,
        ball_speed: 650.0,
        angles: &[71.0, 76.0, 72.0, 70.0, 75.0, 76.0, 73.0, 75.0, 72.0, 74.0, 69.0],
        ups: &[D, U, U, U, D, D, U, D, U, D, D, U, U],
        pinks: &[R, R, R, P, R, R, P],
        ball_delay: (0.1, 0.5),
        bird_speed: 400.0,
        bird_delay: (0.1, 0.5),
        warning: 1.0,
    },
];
