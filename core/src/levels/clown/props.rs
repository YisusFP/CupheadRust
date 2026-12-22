//! `LevelProperties.Clown.GetMode`: los valores de Unity por dificultad. Las listas van como el mismo texto del
//! original (`Cue` las lee), asi se pueden comparar a simple vista con el C#.

pub struct CarProps {
    pub speed: f32,
    pub dash_speed: f32,
    pub dash_delay: &'static [&'static str],
    /// `bumperDashWarning`.
    pub warning: f32,
}

pub struct DuckProps {
    /// `duckYHeightRange`: cuanto baja cada pato desde el riel.
    pub dip: (f32, f32),
    pub start: &'static [&'static str],
    /// R = normal, B = con foco, P = rosa.
    pub kinds: &'static [&'static str],
    pub every: f32,
    pub spin_secs: f32,
}

pub struct BalloonProps {
    pub dog_hp: f32,
    pub dog_speed: f32,
    pub delay: &'static [&'static str],
    pub kinds: &'static [&'static str],
    /// Tubos (1..=6) de los que sale cada tanda; `-` separa los que salen a la vez.
    pub order: &'static [&'static str],
}

pub struct HorseProps {
    pub speed: f32,
    /// Cuanto asoma desde el techo en cada ataque.
    pub wave_y: &'static [f32],
    pub drop_y: f32,
    pub wave_count: u8,
    pub wave_repeat: u8,
    pub wave_speed: f32,
    pub wave_freq: f32,
    pub wave_delay: f32,
    /// `WavePinkString` en una sola lista (se empieza al principio de una tanda).
    pub wave_pink: &'static [&'static str],
    pub drop_speed: f32,
    pub drop_delay: f32,
    pub drop_fall: f32,
    pub drop_after: f32,
    pub drop_hesitate: f32,
    /// Columnas de cada tanda dorada: las que faltan son el hueco.
    pub drop_cols: &'static [&'static str],
}

pub struct CoasterProps {
    pub first_delay: (f32, f32),
    pub loop_delay: (f32, f32),
    pub speed: f32,
    /// `coasterBackToFrontDelay`.
    pub gap: f32,
    /// F = vagon con dos pasajeros, E = vacio.
    pub cars: &'static str,
}

pub struct SwingProps {
    pub speed: f32,
    pub enemy_hp: f32,
    pub enemy_speed: f32,
    pub first_attack: f32,
    pub attack: (f32, f32),
    /// Adonde rueda cada pinguino de la tanda (px desde -640).
    pub waves: &'static [&'static str],
}

pub struct Props {
    pub hp: f32,
    pub thresholds: &'static [f32],
    pub car: CarProps,
    pub duck: DuckProps,
    pub balloon: BalloonProps,
    pub horse: HorseProps,
    /// Tren de las fases 2, 3 y 4 (`None` = `coasterOn` apagado: en Simple no hay montana rusa).
    pub coaster: [Option<CoasterProps>; 3],
    pub swing: SwingProps,
}

/// Iguales en las tres dificultades.
pub const CAR_STEPS: &[&str] = &["F,F,B,B,F,B,F,B,B,F,B,F,F,B,F,B"];
pub const HORSE_TYPES: &[&str] = &["W,D,D,W,D,W,W,D"];
pub const WAVE_HESITATE: f32 = 1.0;
pub const BALL_SPEED: f32 = 500.0;
pub const SWING_SPAWN_DELAY: f32 = 0.8;

const SOME_RIDERS: &str = "E,E,F,E,E,E,F,E,E";
const MORE_RIDERS: &str = "E,F,E,E,F,E,E,F,E";
const MANY_RIDERS: &str = "F,E,F,E,F,E,F,E,F";

const fn train(first: (f32, f32), again: (f32, f32), speed: f32, gap: f32, cars: &'static str) -> Option<CoasterProps> {
    Some(CoasterProps { first_delay: first, loop_delay: again, speed, gap, cars })
}

/// En Simple la pelea termina con el caballo: no hay columpios.
const NO_SWING: SwingProps =
    SwingProps { speed: 0.0, enemy_hp: 0.0, enemy_speed: 0.0, first_attack: 0.0, attack: (0.0, 0.0), waves: &["0"] };

pub static PROPS: [Props; 3] = [
    Props {
        hp: 1200.0,
        thresholds: &[0.7, 0.35],
        car: CarProps {
            speed: 475.0,
            dash_speed: 1200.0,
            dash_delay: &["3.3,1.8,3.5,3,1.5,2.7,3,2,1.5"],
            warning: 1.0,
        },
        duck: DuckProps {
            dip: (90.0, 140.0),
            start: &["0,10,20,30,40,50"],
            kinds: &["R,R,P,R,R,R,R,P"],
            every: 3.0,
            spin_secs: 10.0,
        },
        balloon: BalloonProps {
            dog_hp: 10.0,
            dog_speed: 430.0,
            delay: &["1,1.3,1,1.5,0.8,0.9,1.6,1.8,1.5,1,1.7,1.8"],
            kinds: &["R,R,R,R,P,R,R,R,R,R,P"],
            order: &["6,4,3,1,5,2", "1,3,4,6,2,5", "1,2,3,4,5,6", "1,3,2,5,3,4", "3,4,5,2,6,1", "6,5,4,3,2,1"],
        },
        horse: HorseProps {
            speed: 450.0,
            wave_y: &[205.0],
            drop_y: 235.0,
            wave_count: 1,
            wave_repeat: 3,
            wave_speed: 350.0,
            wave_freq: 4.6,
            wave_delay: 1.4,
            wave_pink: &["P,R,R,P,R"],
            drop_speed: 1200.0,
            drop_delay: 1.0,
            drop_fall: 800.0,
            drop_after: 2.0,
            drop_hesitate: 0.5,
            drop_cols: &[
                "400-500-800-900-1000-1100-1200-1300",
                "400-500-600-700-800-900-1200-1300",
                "400-700-800-900-1000-1100-1200-1300",
                "400-500-600-700-1000-1100-1200-1300",
                "400-500-600-900-1000-1100-1200-1300",
                "400-500-600-700-800-900-1000-1300",
                "400-500-800-900-1000-1100-1200-1300",
                "400-500-600-700-800-1100-1200-1300",
            ],
        },
        coaster: [None, None, None],
        swing: NO_SWING,
    },
    Props {
        hp: 1550.0,
        thresholds: &[0.83, 0.63, 0.45],
        car: CarProps {
            speed: 500.0,
            dash_speed: 1300.0,
            dash_delay: &["3.3,2.4,3.5,3,1.5,3.5,3,3.8,2,1.5"],
            warning: 1.0,
        },
        duck: DuckProps {
            dip: (110.0, 160.0),
            start: &["0,10,20,30,40,50"],
            kinds: &["R,B,R,R,R,B,R,P", "R,R,B,P,R,R,B,R"],
            every: 2.8,
            spin_secs: 12.0,
        },
        balloon: BalloonProps {
            dog_hp: 5.3,
            dog_speed: 300.0,
            delay: &["0.7,1,0.9,2,1.4,0.8,1.3,1.5,0.9,1.4,1.2"],
            kinds: &["R,R,R,R,P,R,R,R,R,R,P"],
            order: &[
                "1,3,5,6,4,3,1,6,2,4,1,5,6,2,1,3,6,1,4,2,6,4,3,5,2",
                "1,2,4,3,5,6,3,4,1,3,2,5,6,1,3,4,2,1,3,5,2,6",
            ],
        },
        horse: HorseProps {
            speed: 375.0,
            wave_y: &[105.0, 100.0],
            drop_y: 75.0,
            wave_count: 2,
            wave_repeat: 2,
            wave_speed: 320.0,
            wave_freq: 4.0,
            wave_delay: 3.0,
            wave_pink: &["P,R,R,R,R,P,R,R"],
            drop_speed: 1600.0,
            drop_delay: 1.1,
            drop_fall: 1000.0,
            drop_after: 2.5,
            drop_hesitate: 1.0,
            drop_cols: &[
                "400-800-900-1000-1100-1200-1300",
                "400-500-600-700-800-1200-1300",
                "400-500-600-1000-1100-1200-1300",
                "400-500-600-700-800-900-1300",
                "400-500-900-1000-1100-1200-1300",
                "400-500-600-700-1100-1200-1300",
                "400-500-600-700-800-900-1300",
                "400-800-900-1000-1100-1200-1300",
                "400-500-600-700-1100-1200-1300",
            ],
        },
        coaster: [
            train((4.0, 6.0), (1.0, 2.0), 425.0, 1.0, SOME_RIDERS),
            train((1.5, 3.0), (1.0, 2.0), 475.0, 0.8, SOME_RIDERS),
            train((0.01, 0.1), (6.0, 8.0), 1050.0, 0.3, MANY_RIDERS),
        ],
        swing: SwingProps {
            speed: 300.0,
            enemy_hp: 13.0,
            enemy_speed: 700.0,
            first_attack: 0.01,
            attack: (2.4, 4.8),
            waves: &[
                "0,400,800,1200",
                "1150-775-375-50",
                "100-500-1100",
                "0,150,1050,1200",
                "50,500,700,1150",
                "1200,800,400,0",
                "1100-700-100",
                "0,200,1000,1200",
            ],
        },
    },
    Props {
        hp: 1850.0,
        thresholds: &[0.83, 0.63, 0.45],
        car: CarProps {
            speed: 525.0,
            dash_speed: 1400.0,
            dash_delay: &["3.3,3.6,2.2,3.5,3,1.5,3.5,2,3.8,2,1.5"],
            warning: 0.8,
        },
        duck: DuckProps {
            dip: (120.0, 160.0),
            start: &["0,10,20,30,40"],
            kinds: &["R,B,R,R,B,R,P,B", "R,R,B,P,R,B,R,B"],
            every: 2.6,
            spin_secs: 12.0,
        },
        balloon: BalloonProps {
            dog_hp: 7.0,
            dog_speed: 300.0,
            delay: &["2.5,2.5,2.8,2.5,2.5,2.5,2.8", "2.5,2.5,2.6,2.7,2.5,2.5,2.8"],
            kinds: &[
                "R,R,R,R,P,R,R,R,R,R,P,R,R,R,P",
                "R,R,R,R,P,R,R,R,R,P,R,R,R,R,R,P",
                "R,R,R,R,R,R,P,R,R,R,R,P,R,R,R,R,R,P",
            ],
            order: &[
                "1-2-3,3-4,4-5-6,1-3,3-4,4-6",
                "2-3,4-5,3-4,1-2,5-6,2-3,4-5,3-4,1-2,5-6,1-3-4-6",
                "1-2,5-6,2-3,4-5,3-4,1-2,5-6,2-3,4-5,3-4,1-3-4-6",
                "3-6,4-1,2-5,3-6,4-1,2-5,1-3-4-6",
                "4-1,3-6,5-2,4-1,3-6,5-2,1-3-4-6",
                "1-6,2-5,3-4,1-6,2-5,3-4,1-3-4-6",
                "3-4,2-5,1-6,3-4,2-5,1-6,1-3-4-6",
            ],
        },
        horse: HorseProps {
            speed: 400.0,
            wave_y: &[105.0, 100.0],
            drop_y: 75.0,
            wave_count: 3,
            wave_repeat: 2,
            wave_speed: 320.0,
            wave_freq: 4.0,
            wave_delay: 3.0,
            wave_pink: &["P,R,R,R,R,R,R,R,P,R,R,R"],
            drop_speed: 1600.0,
            drop_delay: 0.9,
            drop_fall: 1000.0,
            drop_after: 2.5,
            drop_hesitate: 1.0,
            drop_cols: &[
                "400-800-900-1000-1100-1200-1300",
                "400-500-600-700-800-900-1300",
                "400-500-600-700-800-1200-1300",
                "400-500-900-1000-1100-1200-1300",
                "400-500-600-700-1100-1200-1300",
                "400-800-900-1000-1100-1200-1300",
                "400-500-600-700-800-1200-1300",
                "400-500-600-700-800-900-1300",
                "400-800-900-1000-1100-1200-1300",
                "400-500-600-1000-1100-1200-1300",
            ],
        },
        coaster: [
            train((2.0, 3.0), (0.8, 1.6), 450.0, 1.0, MORE_RIDERS),
            train((1.5, 2.5), (1.0, 1.6), 500.0, 0.8, MORE_RIDERS),
            train((0.01, 0.01), (6.0, 8.0), 1200.0, 0.3, MANY_RIDERS),
        ],
        swing: SwingProps {
            speed: 360.0,
            enemy_hp: 13.0,
            enemy_speed: 800.0,
            first_attack: 0.0,
            attack: (1.5, 3.5),
            waves: &[
                "0,200,1000,1200",
                "100-500-1100",
                "1200,800,400,0",
                "0,150,1050,1200",
                "50,500,700,1150",
                "1100-700-100",
                "1150-775-375-50",
                "0,400,800,1200",
                "0,150,1050,1200",
            ],
        },
    },
];
