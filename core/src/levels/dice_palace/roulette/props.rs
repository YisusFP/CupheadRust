//! `LevelProperties.DicePalaceRoulette.GetMode`: Simple, Normal y Experto.

pub struct Props {
    pub hp: f32,
    /// `platformOpenDuration`.
    pub open: f32,
    /// `twirl.movementSpeed`; cada `twirl_vary_speed_cr` cambia la velocidad en un cincuentavo de esto por cuadro.
    pub speed: f32,
    /// Primer numero de cada lista de `twirlAmount`: `index` nunca avanza, asi que los demas no se usan.
    pub crosses: &'static [u8],
    pub marble_speed: f32,
    /// `marblePositionStrings`: que canicas de cada paso de `STEPS` caen.
    pub lists: &'static [&'static [u8]],
    pub delay: f32,
    /// `marbleInitalDelay`.
    pub first: f32,
    /// `marbleDrop.hesitate`.
    pub hesitate: f32,
}

/// Las dos distancias al borde de cada paso, de afuera hacia el centro. Todas las listas del original siguen este orden y
/// solo cambian si cae la pareja (`B`), la de menos (`L`) o la de mas (`H`).
pub const STEPS: [(f32, f32); 11] = [
    (25.0, 1050.0),
    (100.0, 1000.0),
    (150.0, 950.0),
    (200.0, 900.0),
    (250.0, 850.0),
    (300.0, 800.0),
    (350.0, 750.0),
    (400.0, 700.0),
    (450.0, 650.0),
    (500.0, 600.0),
    (550.0, 550.0),
];

/// Distancias al borde de las canicas del paso `i` de una lista (la segunda, solo en las parejas).
pub fn drops(list: &[u8], i: usize) -> Option<(f32, Option<f32>)> {
    let kind = list.get(i)?;
    let (low, high) = STEPS[i];
    Some(match kind {
        b'B' => (low, Some(high)),
        b'L' => (low, None),
        _ => (high, None),
    })
}

pub static PROPS: [Props; 3] = [
    Props {
        hp: 650.0,
        open: 2.2,
        speed: 800.0,
        crosses: &[5],
        marble_speed: 990.0,
        lists: &[b"BBBBBBBHHBL", b"BBBBBBBLLBL", b"BBBBBBLLBBL", b"BBBBBBBBHHL"],
        delay: 0.257,
        first: 1.3,
        hesitate: 2.0,
    },
    Props {
        hp: 650.0,
        open: 2.2,
        speed: 800.0,
        crosses: &[4, 5],
        marble_speed: 990.0,
        lists: &[
            b"BBBBBBBHHBL",
            b"BBBBBBBLLBL",
            b"BBBBBBLLBBL",
            b"BBBBBBBBHHL",
            b"BBBBBBBBBL",
            b"BBBBBBHHBBL",
            b"BBBBBBLLBBL",
            b"BBBBBBBHHBL",
            b"BBBBBBBLLBL",
            b"BBBBBBLLBBL",
            b"BBBBBBBHHBL",
            b"BBBBBBBBLLL",
        ],
        delay: 0.27,
        first: 1.3,
        hesitate: 2.0,
    },
    Props {
        hp: 800.0,
        open: 1.8,
        speed: 950.0,
        crosses: &[5],
        marble_speed: 1200.0,
        lists: &[
            b"BBBBBLBBBBL",
            b"BBBBBBBHBBL",
            b"BBBBBBHBBBL",
            b"BBBBBBBLBBL",
            b"BBBBBBBBBHL",
            b"BBBBBHBBBBL",
            b"BBBBBBBBLBL",
            b"BBBBBBBBHBL",
            b"BBBBBBBBLBL",
            b"BBBBBLBBBBL",
            b"BBBBBBHBBBL",
            b"BBBBBBHBBBL",
            b"BBBBBBLBBBL",
            b"BBBBBBBHBBL",
            b"BBBBBBBBHBL",
            b"BBBBBBLBBBL",
        ],
        delay: 0.24,
        first: 1.0,
        hesitate: 1.6,
    },
];
