//! `LevelProperties.DicePalaceChips.GetMode`: Simple, Normal y Experto.

pub struct Props {
    pub hp: f32,
    /// `chipAttackString`: cada lista es un ciclo y cada numero una tanda, con las fichas que salen juntas (`278` = 2, 7 y 8).
    /// El numero es el hijo de `Chips_Stack` (`GetChild(n - 1)`), que en la escena coincide con el nombre `Chip_n`.
    pub waves: &'static [&'static [u32]],
    /// `chipAttackDelay`.
    pub delay: f32,
    /// `attackCycleDelay`.
    pub rest: (f32, f32),
}

/// `initialAttackDelay`.
pub const FIRST_DELAY: f32 = 3.0;
/// `chipSpeedMultiplier`: cruces de pantalla por segundo.
pub const SPEED: f32 = 0.8;

pub static PROPS: [Props; 3] = [
    Props {
        hp: 450.0,
        waves: &[&[1234, 5678], &[18, 27, 3456], &[345, 12678], &[5678, 1234], &[567, 128, 34]],
        delay: 1.0,
        rest: (2.0, 3.0),
    },
    Props {
        hp: 450.0,
        waves: &[
            &[1234, 5678],
            &[18, 27, 3456],
            &[345, 12678],
            &[5678, 1234],
            &[567, 128, 34],
            &[123456, 78],
            &[128, 76, 345],
            &[2345, 1678],
            &[85, 234, 167],
            &[18, 2345, 67],
            &[345, 167, 28],
            &[678, 345, 12],
            &[567, 18, 234],
            &[1278, 3456],
        ],
        delay: 1.0,
        rest: (2.0, 3.0),
    },
    Props {
        hp: 575.0,
        waves: &[
            &[128, 345, 67],
            &[12, 38, 4567],
            &[1234, 5678],
            &[2461, 38, 57],
            &[178, 23, 456],
            &[238, 156, 47],
            &[3456, 1278],
            &[4567, 1238],
            &[5678, 1234],
            &[2381, 4567],
            &[345, 12678],
            &[18, 345, 267],
            &[456, 12378],
            &[5678, 1234],
            &[234, 15678],
            &[3456, 18, 27],
            &[1238, 4567],
        ],
        delay: 0.8,
        rest: (1.5, 2.5),
    },
];

/// Fichas de una tanda, como indices de `Pile::chips`.
pub fn members(mut wave: u32) -> impl Iterator<Item = usize> {
    core::iter::from_fn(move || {
        let digit = wave % 10;
        wave /= 10;
        (digit > 0).then(|| digit as usize - 1)
    })
}
