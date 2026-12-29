//! `LevelProperties.DicePalaceCigar.GetMode`: Simple, Normal y Experto.

pub struct Props {
    pub hp: f32,
    /// `cigar.warningDelay`: antes de irse y otra vez antes de salir del otro cenicero.
    pub warning: f32,
    /// `spiralSmoke`: avance del centro (px/s), giro (rad/s) y radio de la espiral.
    pub drift: f32,
    pub spin: f32,
    pub radius: f32,
    /// `rotationDirectionString`: `true` = "1". Uno por turno.
    pub clockwise: &'static [bool],
    /// `attackCount`: dispara uno mas de los que dice (`counter <= maxCounter`).
    pub shots: &'static [u8],
    /// `hesitateBeforeAttackDelay` (`attackDelay` no se usa).
    pub hesitate: f32,
    /// `cigaretteGhost.attackDelayString`.
    pub ghost_delays: &'static [f32],
}

/// `cigaretteGhost.verticalSpeed`, igual en las tres.
pub const GHOST_SPEED: f32 = 220.0;

const NORMAL: Props = Props {
    hp: 700.0,
    warning: 1.4,
    drift: 145.0,
    spin: 2.8,
    radius: 160.0,
    clockwise: &[true, true, false, true, true, false, false, false],
    shots: &[0, 1, 0, 1, 1, 2, 0, 1],
    hesitate: 1.0,
    ghost_delays: &[2.0, 2.5, 2.6, 2.2, 2.7, 2.1, 2.0, 2.5],
};

/// Simple y Normal son iguales en el original.
pub static PROPS: [Props; 3] = [
    NORMAL,
    NORMAL,
    Props {
        hp: 850.0,
        warning: 0.55,
        drift: 185.0,
        spin: 3.6,
        radius: 205.0,
        clockwise: &[false, false, true, false, false, true, true, true],
        shots: &[1, 0, 2, 1, 2, 0, 2, 2, 1],
        hesitate: 0.5,
        ghost_delays: &[1.8, 2.1, 1.7, 1.9, 2.3, 1.7, 1.7, 2.4, 1.5, 1.9, 2.2],
    },
];
