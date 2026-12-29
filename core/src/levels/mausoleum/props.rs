//! LevelProperties.Mausoleum.GetMode: lo que cambia entre el mausoleo de una isla y el de otra.
//! MausoleumLevel.Awake fija el modo por el mapa: isla 1 = Easy, isla 2 = Normal, isla 3 = Hard.

/// Una ola (`State.main`). Cada lista se empieza por un sitio al azar y al acabarse sigue con la siguiente.
pub struct Wave {
    pub delays: &'static [&'static str],
    /// El original escribe cada recorrido muchas veces seguidas: (recorrido, cuantas).
    pub spawns: &'static [(&'static str, u8)],
    /// R normal, S ondulado, C circular, B grande. `R-R` son dos a la vez y `R2`, dos seguidos por el mismo sitio.
    pub types: &'static [&'static str],
}

pub struct Props {
    /// Chalice_Character en la escena: Background_WORLDn (9, -6) + URN_WORLDn + su posicion local.
    pub chalice: (f32, f32),
    /// `main.ghostCount`: contados por ola. De un `R-R` cuenta uno; de un `R2`, los dos.
    pub ghost_count: u8,
    pub reg_speed: f32,
    pub reg_multi_delay: f32,
    /// Se suma por cada fantasma del grupo (R-R: dos veces).
    pub reg_add_delay: f32,
    pub sine_speed: f32,
    pub sine_multi_delay: f32,
    /// Este sustituye a lo acumulado.
    pub sine_add_delay: f32,
    /// Lo que se acerca a la urna por segundo.
    pub circle_speed: f32,
    /// Vueltas por segundo alrededor de la urna.
    pub circle_rate: f32,
    pub big_speed: f32,
    /// Los dos en que se parte el grande.
    pub little_speed: f32,
    pub big_add_delay: f32,
    pub waves: [Wave; 3],
}

/// Recorridos de la primera y la tercera ola, iguales en las tres islas.
const SPAWNS_FIRST: &[(&str, u8)] =
    &[("1,3,4,6,7,9,4,6", 9), ("1,9,3,7,4,6", 18), ("1,4,7,3,6,9", 19), ("7,4,1,9,6,3", 18)];
const SPAWNS_PAIRS: &[(&str, u8)] = &[("1,9", 1), ("7,3", 1), ("4,6", 1), ("1,3", 1), ("7,9", 1), ("4,6", 1)];
const SPAWNS_LAST: &[(&str, u8)] =
    &[("4,6,1,9,3,7", 17), ("6,4,3,7,1,9", 18), ("9,6,3,1,4,7", 19), ("7,4,1,3,6,9", 24)];

pub static ISLE1: Props = Props {
    chalice: (3.0, 25.9),
    ghost_count: 7,
    reg_speed: 160.0,
    reg_multi_delay: 0.8,
    reg_add_delay: 0.6,
    sine_speed: 240.0,
    sine_multi_delay: 0.6,
    sine_add_delay: 0.7,
    circle_speed: 0.0,
    circle_rate: 0.0,
    big_speed: 0.0,
    little_speed: 0.0,
    big_add_delay: 0.0,
    waves: [
        Wave { delays: &["1,1,1.5,1,1,2", "1,1.5,1,1,1,2", "1,1,1,1.5,1,2"], spawns: SPAWNS_FIRST, types: &["R,R"] },
        Wave { delays: &["1.5,1.4,2", "1.4,1.5,2", "1.5,1.5,1.9"], spawns: SPAWNS_PAIRS, types: &["R-R,R,R-R,R,R"] },
        Wave {
            delays: &[
                "1.3,1.3,1.7,1.4,1.4,1.6,1.2,1.2,1.7",
                "1.3,1.2,1.7,1.4,1.3,1.6,1.2,1.4,1.7",
                "1.4,1.2,1.7,1.4,1.3,1.7,1.2,1.3,1.6",
            ],
            spawns: SPAWNS_LAST,
            types: &["R,R,S,R,R,S,R,S", "S,R,R,R,S,R,S,R", "R,S,R,R,S,S,R,R"],
        },
    ],
};

pub static ISLE2: Props = Props {
    chalice: (1.2, 31.2),
    ghost_count: 8,
    reg_speed: 170.0,
    reg_multi_delay: 0.8,
    reg_add_delay: 0.5,
    sine_speed: 250.0,
    sine_multi_delay: 0.6,
    sine_add_delay: 0.7,
    circle_speed: 85.0,
    circle_rate: 0.3,
    big_speed: 0.0,
    little_speed: 0.0,
    big_add_delay: 0.0,
    waves: [
        Wave {
            delays: &["1,0.8,1.3,1,0.8,1.7", "0.8,1.3,0.8,1,1,1.7", "1,1,0.8,1.3,0.8,1.7"],
            spawns: SPAWNS_FIRST,
            types: &["R,R,S,R,R2,S,R,S", "R,S,R,S,R2,R,S,R", "S,R,R,S,R,R,S,R2"],
        },
        Wave {
            delays: &["1.6,1.8,2.2", "1.8,1.6,2.2"],
            spawns: SPAWNS_PAIRS,
            types: &["R-R,S,R,C,R,S,R2,C,R-R", "R,S,R-R,C,R,R2,S,R-R,C", "R,C,S,R,R2,C,R-R,S,R-R"],
        },
        Wave {
            delays: &["1.3,1.3,1.7,1.4,1.4,1.7,1.2,1.2,1.7"],
            spawns: SPAWNS_LAST,
            types: &["C-C,R,R,C,S,R2,S,C,R,R2,C,S,R2,R", "R,C,R,S,C-C,R,R2,C,R2,S,R,C,R2,S"],
        },
    ],
};

pub static ISLE3: Props = Props {
    chalice: (3.2, 33.2),
    ghost_count: 9,
    reg_speed: 190.0,
    reg_multi_delay: 0.7,
    reg_add_delay: 0.2,
    sine_speed: 250.0,
    sine_multi_delay: 0.6,
    sine_add_delay: 0.4,
    circle_speed: 85.0,
    circle_rate: 0.3,
    big_speed: 125.0,
    little_speed: 170.0,
    big_add_delay: 0.1,
    waves: [
        Wave {
            delays: &[
                "1,1,1.5,1,0.8,1.6,0.8,1,1.7",
                "1,1.2,1.2,1,0.8,1.5,0.8,1.2,1.3",
                "1,1,1.4,0.9,0.9,1.6,1.1,1.1,1.4",
            ],
            spawns: SPAWNS_FIRST,
            types: &[
                "R,S,R2,S,R-R-R,R2,S,R,S,R,S-S,R,R,S2",
                "R-S,R,S,S-S,R2,S,R,R,S2,R-R-R,S,R,S2",
                "R-R,S,R2,S-S,S,R,S2,R2,S,R-R-R,S2",
            ],
        },
        Wave {
            delays: &[
                "1.5,1.8,2,1.2,1.5,1.8",
                "1.6,1.7,2,1.3,1.4,1.9",
                "2,1.6,1.9,1.7,1.8,1.9",
                "1.6,1.9,1.5,2,1.6,1.8",
            ],
            spawns: &[("1,9,3,7,4,6", 18)],
            types: &["C-C,R,B,S,R-R,B,C,R2,R,B,C,S", "C,B,R2,S,B,C-C,R,R-R,B,C,S", "R2,B,S,R,R,B,C,S,R-R,B,C-C,R"],
        },
        Wave {
            delays: &[
                "2,1.8,1.6,2,1.8,1.9,1.8,2,1.6,2,1.7",
                "1.8,1.9,2,1.7,2,1.8,1.7,2,1.6,1.9,2",
                "1.7,1.7,1.9,1.6,2,1.8,1.8,1.7,2,1.9",
                "1.9,1.6,2,1.6,2,1.8,1.7,1.8,1.9,2",
            ],
            spawns: SPAWNS_LAST,
            types: &["B,C,B,R-R,S,B,S2,R2,B,S-S,C", "B,S,C,B,S-S,B,R2,B,R-R,S2,C", "B,S-S,C,B,S2,R,S,B,C-C,S,R2"],
        },
    ],
};
