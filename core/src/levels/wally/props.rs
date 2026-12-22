//! `LevelProperties.FlyingBird` por dificultad: 0 Simple, 1 Regular, 2 Expert. Valores copiados del C#.
//! Las tablas por estado van en el orden de [`MAIN`]..[`REVIVAL`].

/// `LevelProperties.FlyingBird.States`, en el orden en que se recorren.
pub const MAIN: usize = 0;
pub const GENERIC: usize = 1;
pub const WHISTLE: usize = 2;
pub const HOUSE_DEATH: usize = 3;
pub const REVIVAL: usize = 4;

/// `Pattern` de Unity (`Default` es la casilla de la fase del silbato: aqui suelta las plumas).
pub const EGGS: u8 = 0;
pub const LASERS: u8 = 1;
pub const DEFAULT: u8 = 2;
pub const GARBAGE: u8 = 3;
pub const HEART: u8 = 4;

#[derive(Clone, Copy)]
pub struct Floating {
    pub time: f32,
    pub top: f32,
    pub bottom: f32,
    pub delay: (f32, f32),
}

#[derive(Clone, Copy)]
pub struct Eggs {
    pub lines: &'static [&'static str],
    pub shot_delay: f32,
    pub hesitate: f32,
}

/// `Enemies`: parvada de pajaritos (`count` = 0: apagada).
#[derive(Clone, Copy)]
pub struct Flock {
    pub count: u8,
    pub delay: f32,
    pub speed: f32,
    pub group_delay: f32,
    pub first_group_delay: f32,
    pub aim: bool,
}

#[derive(Clone, Copy)]
pub struct Feathers {
    pub lines: &'static [&'static str],
    pub count: u8,
    /// Tambien es la velocidad de los huevos (`FireEgg` usa `feathers.speed`).
    pub speed: f32,
    pub offset: f32,
    pub shot_delay: f32,
    pub first_delay: f32,
    pub hesitate: f32,
}

#[derive(Clone, Copy)]
pub struct Son {
    pub time_x: f32,
    pub time_y: f32,
    pub min_x: f32,
    pub eggs: u8,
    pub range: (f32, f32),
    /// Grados por segundo.
    pub spin: f32,
    pub egg_move: f32,
    pub shot_delay: f32,
    pub shot_speed: f32,
    pub leave: f32,
}

#[derive(Clone, Copy)]
pub struct Nurses {
    pub bullet_speed: f32,
    pub pill_speed: f32,
    pub pill_max_y: f32,
    pub explode_delay: f32,
    pub pink: &'static [&'static str],
    pub repeat_delay: f32,
    pub counts: &'static [u8],
    pub main_delay: f32,
}

#[derive(Clone, Copy)]
pub struct Garbage {
    pub max_y: f32,
    pub speed_y: f32,
    pub speed_x: f32,
    pub speed_x_inc: f32,
    pub shots: (u8, u8),
    pub shot_delay: f32,
    pub hesitate: (f32, f32),
    /// `A` manzana, `B` bota, `F` pez, `P` bota rosa.
    pub types: &'static [&'static str],
}

#[derive(Clone, Copy)]
pub struct Heart {
    pub speed: f32,
    pub shots: u8,
    pub hesitate: (f32, f32),
    pub spread: (f32, f32),
    pub shot_speed: f32,
    pub height: f32,
    pub delays: &'static [&'static str],
    pub counts: &'static [u8],
}

#[derive(Clone, Copy)]
pub struct Props {
    pub hp: f32,
    /// (umbral de vida, estado). El umbral es estricto: `vida / total < umbral`.
    pub states: &'static [(f32, usize)],
    pub patterns: [&'static [u8]; 5],
    pub floating: [Floating; 5],
    pub eggs: [Eggs; 5],
    pub flock: [Flock; 5],
    pub feathers: Feathers,
    pub laser_speed: f32,
    pub laser_hesitate: f32,
    pub son: Son,
    /// `BigBird.speedXTime`.
    pub stretcher_secs: f32,
    pub nurses: Nurses,
    pub garbage: Garbage,
    pub heart: Heart,
}

const fn fl(time: f32, top: f32, lo: f32, hi: f32) -> Floating {
    Floating { time, top, bottom: -120.0, delay: (lo, hi) }
}
const fn eg(lines: &'static [&'static str], shot_delay: f32, hesitate: f32) -> Eggs {
    Eggs { lines, shot_delay, hesitate }
}
const fn fk(count: u8, delay: f32, speed: f32, group_delay: f32, first_group_delay: f32, aim: bool) -> Flock {
    Flock { count, delay, speed, group_delay, first_group_delay, aim }
}
const NO_FLOCK: Flock = fk(0, 0.0, 0.0, 0.0, 0.0, false);

const EASY_EGGS: Eggs = eg(&["P:1,D:1,P:2", "D:0.5,P:2", "P:1,D:0.1,P:1", "P:2,D:1,P:1", "D:0.7,P:2"], 1.35, 1.4);
const NORMAL_EGGS_LATE: Eggs = eg(&["P:1", "D:0.5,P:1"], 1.5, 1.0);
const HARD_EGGS: Eggs = eg(&["P:3", "P:1", "P:2", "P:2", "P:1"], 1.2, 1.0);
const GENERIC_PATTERNS: &[u8] = &[EGGS, EGGS, EGGS, LASERS, EGGS, EGGS, EGGS, EGGS, LASERS];

/// Lista de corazon de Expert.
const HARD_HEART_DELAYS: &[&str] = &[
    "0.6,0.8", "0.8,0.8", "0.5,0.5", "0.7,0.5", "0.6,0.9", "0.9,0.7", "0.7,0.7", "0.6,0.9", "0.8,0.5", "0.7,0.8",
    "0.5,0.6", "0.9,0.7", "0.5,0.9",
];
const NORMAL_HEART: Heart = Heart {
    speed: 425.0,
    shots: 1,
    hesitate: (1.8, 3.4),
    spread: (0.0, 60.0),
    shot_speed: 450.0,
    height: 500.0,
    delays: &["0.6", "1.1", "0.5", "1.5", "0.7", "1.6", "0.8", "1.4"],
    counts: &[3],
};
const NORMAL_NURSES: Nurses = Nurses {
    bullet_speed: 500.0,
    pill_speed: 450.0,
    pill_max_y: 150.0,
    explode_delay: 0.8,
    pink: &["R,R,R,P,R,R,R,R,P"],
    repeat_delay: 3.0,
    counts: &[6, 2, 4, 2, 4, 2],
    main_delay: 4.0,
};
const NORMAL_GARBAGE: Garbage = Garbage {
    max_y: 210.0,
    speed_y: 1020.0,
    speed_x: 160.0,
    speed_x_inc: 200.0,
    shots: (4, 5),
    shot_delay: 0.5,
    hesitate: (1.5, 3.3),
    types: &["F,B,P,F,A,B", "P,F,B,A,A,F", "B,F,A,P,F,A", "F,P,B,F,A,B"],
};

pub static PROPS: [Props; 3] = [
    // Simple: termina al derribar al hijo (no hay BirdRevival).
    Props {
        hp: 2000.0,
        states: &[(1.0, MAIN), (0.85, GENERIC), (0.5, WHISTLE), (0.25, HOUSE_DEATH)],
        patterns: [&[EGGS, LASERS, EGGS, EGGS, LASERS], GENERIC_PATTERNS, &[DEFAULT], &[], &[]],
        floating: [
            fl(2.8, 360.0, 0.5, 2.2),
            fl(2.8, 360.0, 0.5, 2.2),
            fl(2.8, 250.0, 0.2, 2.2),
            fl(2.8, 250.0, 0.2, 2.2),
            fl(2.8, 250.0, 0.2, 2.2),
        ],
        eggs: [EASY_EGGS; 5],
        flock: [NO_FLOCK, fk(3, 0.8, 400.0, 3.3, 1.5, true), NO_FLOCK, NO_FLOCK, NO_FLOCK],
        feathers: Feathers {
            lines: &["P:10"],
            count: 8,
            speed: 680.0,
            offset: 29.0,
            shot_delay: 0.33,
            first_delay: 0.33,
            hesitate: 1.7,
        },
        laser_speed: 750.0,
        laser_hesitate: 1.5,
        son: Son {
            time_x: 3.45,
            time_y: 2.07,
            min_x: -300.0,
            eggs: 4,
            range: (100.0, 470.0),
            spin: 70.0,
            egg_move: 8.0,
            shot_delay: 8.0,
            shot_speed: 700.0,
            leave: 2.0,
        },
        stretcher_secs: 1.0,
        nurses: NORMAL_NURSES,
        garbage: NORMAL_GARBAGE,
        heart: NORMAL_HEART,
    },
    Props {
        hp: 2400.0,
        states: &[(1.0, MAIN), (0.9, GENERIC), (0.75, WHISTLE), (0.52, HOUSE_DEATH), (0.29, REVIVAL)],
        patterns: [&[EGGS, LASERS], GENERIC_PATTERNS, &[DEFAULT], &[], &[GARBAGE, HEART]],
        floating: [
            fl(2.4, 360.0, 0.5, 1.5),
            fl(2.4, 360.0, 0.5, 1.5),
            fl(2.6, 250.0, 1.2, 2.2),
            fl(2.6, 250.0, 1.2, 2.2),
            fl(2.6, 250.0, 1.2, 2.2),
        ],
        eggs: [
            eg(&["D:1,P:1,D:1,P:2,D:1,P:1", "P:1,D:1,P:1,D:1,P:2", "D:1,P:2,D:1,P:1,D:1,P:1"], 1.2, 3.0),
            eg(&["D:0.1,P:1", "D:0.6,P:2", "D:0.5,P:1", "D:0.2,P:2"], 1.3, 1.0),
            NORMAL_EGGS_LATE,
            NORMAL_EGGS_LATE,
            NORMAL_EGGS_LATE,
        ],
        flock: [NO_FLOCK, fk(4, 0.8, 300.0, 4.5, 1.5, false), fk(4, 1.0, 270.0, 4.5, 4.0, false), NO_FLOCK, NO_FLOCK],
        feathers: Feathers {
            lines: &["P:30"],
            count: 9,
            speed: 750.0,
            offset: 23.0,
            shot_delay: 0.25,
            first_delay: 0.25,
            hesitate: 3.4,
        },
        laser_speed: 900.0,
        laser_hesitate: 1.0,
        son: Son {
            time_x: 4.5,
            time_y: 2.3,
            min_x: -300.0,
            eggs: 5,
            range: (100.0, 470.0),
            spin: 80.0,
            egg_move: 3.7,
            shot_delay: 7.0,
            shot_speed: 700.0,
            leave: 2.0,
        },
        stretcher_secs: 7.4,
        nurses: NORMAL_NURSES,
        garbage: NORMAL_GARBAGE,
        heart: NORMAL_HEART,
    },
    Props {
        hp: 2800.0,
        states: &[(1.0, MAIN), (0.75, WHISTLE), (0.5, HOUSE_DEATH), (0.31, REVIVAL)],
        patterns: [
            &[
                EGGS, EGGS, EGGS, LASERS, EGGS, EGGS, LASERS, EGGS, EGGS, EGGS, LASERS, EGGS, EGGS, LASERS, EGGS, EGGS,
                EGGS, EGGS, LASERS,
            ],
            &[],
            &[DEFAULT],
            &[],
            &[HEART, GARBAGE],
        ],
        floating: [
            fl(2.4, 360.0, 0.5, 2.2),
            fl(2.4, 250.0, 1.3, 2.2),
            fl(2.4, 250.0, 1.3, 2.2),
            fl(2.4, 250.0, 1.3, 2.2),
            fl(2.4, 250.0, 1.3, 2.2),
        ],
        eggs: [HARD_EGGS; 5],
        flock: [fk(4, 0.7, 350.0, 4.1, 2.0, true), NO_FLOCK, fk(4, 0.7, 350.0, 4.1, 2.0, true), NO_FLOCK, NO_FLOCK],
        feathers: Feathers {
            lines: &["P:15", "P:20", "P:25", "P:20"],
            count: 10,
            speed: 850.0,
            offset: 22.0,
            shot_delay: 0.23,
            first_delay: 0.23,
            hesitate: 1.4,
        },
        laser_speed: 1050.0,
        laser_hesitate: 0.7,
        son: Son {
            time_x: 3.2,
            time_y: 1.4,
            min_x: -245.0,
            eggs: 6,
            range: (100.0, 545.0),
            spin: 110.0,
            egg_move: 5.0,
            shot_delay: 6.5,
            shot_speed: 700.0,
            leave: 2.0,
        },
        stretcher_secs: 3.7,
        nurses: Nurses {
            bullet_speed: 550.0,
            pill_speed: 450.0,
            pill_max_y: 130.0,
            explode_delay: 0.8,
            pink: &["R,R,R,R,P,R,R,R,R,R,P"],
            repeat_delay: 2.0,
            counts: &[6, 2, 4, 2],
            main_delay: 4.0,
        },
        garbage: Garbage {
            max_y: 210.0,
            speed_y: 1020.0,
            speed_x: 160.0,
            speed_x_inc: 150.0,
            shots: (5, 6),
            shot_delay: 0.2,
            hesitate: (1.5, 3.3),
            types: &["P,F,B,A,B,F", "B,F,A,P,A,B", "A,B,F,P,A,F", "A,P,F,B,F,A"],
        },
        heart: Heart {
            speed: 425.0,
            shots: 2,
            hesitate: (1.8, 3.4),
            spread: (0.0, 60.0),
            shot_speed: 500.0,
            height: 500.0,
            delays: HARD_HEART_DELAYS,
            counts: &[3, 3],
        },
    },
];
