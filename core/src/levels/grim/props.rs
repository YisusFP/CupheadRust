//! Valores de `LevelProperties.Dragon.GetMode` (Simple / Regular / Expert), copiados tal cual.
//!
//! Unity tiene hasta 5 estados; aqui las 3 fases grandes van en `thresholds` (`BossLife`) y los cambios de ajustes
//! dentro de la fase 1 (Main -> Generic) en `subs`. Las listas de texto se leen como en el C#.

/// `LevelProperties.Dragon.Meteor`.
#[derive(Clone, Copy)]
pub struct Meteor {
    pub patterns: &'static [&'static str],
    pub speed_x: f32,
    pub time_y: f32,
    pub shot_delay: f32,
    pub hesitate: f32,
}

/// `LevelProperties.Dragon.Tail`.
#[derive(Clone, Copy)]
pub struct Tail {
    pub active: bool,
    pub warn: f32,
    pub in_t: f32,
    pub out_t: f32,
    pub hold: f32,
    pub delay: (f32, f32),
}

/// `LevelProperties.Dragon.Peashot` (los rayos de los ojos).
#[derive(Clone, Copy)]
pub struct Peashot {
    pub patterns: &'static [&'static str],
    pub shot_delay: f32,
    pub speed: f32,
    /// Un anillo por letra; los `P` son rosas.
    pub colors: &'static str,
    pub hesitate: f32,
}

/// Ajustes de un tramo de la fase 1.
#[derive(Clone, Copy)]
pub struct Sub {
    /// Orden de ataques: `M` meteoros, `P` rayos.
    pub order: &'static str,
    pub meteor: Meteor,
    pub tail: Tail,
    pub peashot: Peashot,
}

/// `LevelProperties.Dragon.FireMarchers`.
#[derive(Clone, Copy)]
pub struct Marchers {
    pub speed: f32,
    pub spawn_delay: f32,
    pub jump_delay: (f32, f32),
    pub crouch: f32,
    pub gravity: f32,
    pub jump_speed: (f32, f32),
    pub jump_angle: (f32, f32),
    pub jump_x: (f32, f32),
}

/// `Potions` + `Blowtorch`.
#[derive(Clone, Copy)]
pub struct Heads {
    pub ball_speed: f32,
    pub spit_speed: f32,
    pub ball_hp: f32,
    pub shots: &'static [&'static str],
    pub counts: &'static str,
    pub repeat_delay: f32,
    pub main_delay: f32,
    pub torch_delays: &'static str,
    /// `warningDurationOne` / `Two`, en cuadros de 24 Hz.
    pub warn_one: u8,
    pub warn_two: u8,
}

#[derive(Clone, Copy)]
pub struct Clouds {
    pub lines: &'static [&'static str; 7],
    pub speed: f32,
    pub moving_right: bool,
    pub delay: f32,
}

pub struct Props {
    pub hp: f32,
    /// Fracciones de vida donde empiezan las fases 2 y 3.
    pub thresholds: &'static [f32],
    /// Fracciones de vida donde la fase 1 cambia de tramo.
    pub subs: &'static [f32],
    pub sub: &'static [Sub],
    pub marchers: Marchers,
    /// `None` en Simple: termina en la fase 2.
    pub heads: Option<Heads>,
    pub clouds: Clouds,
    /// Nubes del estado ThreeHeads (solo cambian en Expert).
    pub clouds_heads: Clouds,
}

const EASY_METEOR: Meteor = Meteor {
    patterns: &["UD", "DUD", "UD", "UDU", "DD", "DUD", "UD", "UDU", "UU", "DUD"],
    speed_x: 360.0,
    time_y: 1.2,
    shot_delay: 2.3,
    hesitate: 2.0,
};
const EASY_PEA: Peashot = Peashot {
    patterns: &["0.5,P,1.5,P", "1,P,2,P", "0.5,P", "1,P,1,P", "1,P"],
    shot_delay: 0.25,
    speed: 600.0,
    colors: "OBP",
    hesitate: 2.0,
};

const NORMAL_METEOR_A: Meteor =
    Meteor { patterns: &["UDUD", "DUD", "DUDU", "UDU"], speed_x: 400.0, time_y: 1.0, shot_delay: 1.5, hesitate: 2.0 };
const NORMAL_TAIL_A: Tail = Tail { active: false, warn: 1.0, in_t: 0.15, out_t: 2.0, hold: 4.0, delay: (2.5, 4.0) };
const NORMAL_PEA_A: Peashot = Peashot {
    patterns: &["0.5,P,0.8,P,1,P", "0.5,P,1,P", "0.5,P,0.8,P"],
    shot_delay: 0.2,
    speed: 650.0,
    colors: "OBP",
    hesitate: 2.0,
};

const HARD_PEA: Peashot = Peashot {
    patterns: &["0.4,P,0.7,P", "0.7,P,0.4,P", "0.4,P,0.7,P,0.6,P"],
    shot_delay: 0.18,
    speed: 865.0,
    colors: "OBP",
    hesitate: 2.0,
};

const EASY_CLOUDS: Clouds = Clouds {
    lines: &[
        "205,D0.2,620,D0.7,415,D0.4,235,580,D1,505,D0.6,345,D0.2,150,D0.5,565,D0.4,375,D0.8",
        "560,D0.2,265,D0.8,405,D0.4,150,570,D0.9,250,540,D0.8,370,D0.8",
        "445,D0.6,290,D0.6,565,D0.6,150,D1",
        "226,D0.3,630,D0.5,374,D1,525,245,D0.5,394,D0.7,580,D0.1,285,D0.5,410,D0.9",
        "500,205,D1,422,D0.9",
        "180,520,D0.8,600,320,D0.8,220,D0.3,490,D0.6,350,D0.9",
        "575,D0.3,228,D0.7,335,D1",
    ],
    speed: 135.0,
    moving_right: false,
    delay: 0.71,
};

const NORMAL_CLOUDS: Clouds = Clouds {
    lines: &[
        "500,205,D1,405,D0.8",
        "180,520,D0.8,600,320,D0.8,220,D0.3,490,D0.6,350,D0.8",
        "560,D0.2,265,D0.8,405,D0.4,190,570,D0.9,250,540,D0.8,370,D0.6",
        "575,D0.3,228,D0.7,335,D0.9",
        "205,D0.2,620,D0.7,415,D0.4,235,580,D1,505,D0.6,345,D0.2,160,D0.5,565,D0.4,375,D0.7",
        "226,D0.3,630,D0.5,374,D1,525,245,D0.5,394,D0.7,580,D0.1,285,D0.5,410,D0.8",
        "445,D0.6,290,D0.6,565,D0.6,150,D0.7,330,D0.7",
    ],
    speed: 210.0,
    moving_right: false,
    delay: 0.37,
};

const HARD_CLOUDS: Clouds = Clouds {
    lines: &[
        "445,D0.6,290,D0.6,565,D0.3,190,D0.5,330,D0.6",
        "180,485,D0.8,560,310,D0.8,240,D0.3,570,D0.6,350,D0.7",
        "505,D0.3,218,480,D0.7,305,D0.8",
        "205,D0.2,580,D0.7,415,D0.4,235,560,D0.8,505,D0.6,345,D0.2,150,D0.5,565,D0.4,375,D0.7",
        "560,D0.2,285,D0.8,425,D0.6,170,500,D0.9,250,530,D0.7,380,D0.8",
        "495,235,D0.7,402,D0.6",
        "246,D0.3,550,D0.6,394,D0.8,525,295,D0.6,394,D0.6,515,D0.1,265,D0.5,370,D0.7",
    ],
    speed: 225.0,
    moving_right: true,
    delay: 0.36,
};

const HARD_CLOUDS_HEADS: Clouds = Clouds {
    lines: &[
        "180,485,D0.8,560,310,D0.8,190,D0.3,570,D0.6,350,D0.6",
        "585,D0.3,200,480,D0.7,305,D0.7",
        "445,D0.6,250,D0.6,575,D0.3,180,D0.5,330,D0.6",
        "195,D0.2,600,D0.7,415,D0.4,175,600,D0.8,475,D0.6,345,D0.2,150,D0.5,565,D0.4,375,D0.7",
        "535,215,D0.7,402,D0.6",
        "620,D0.2,285,D0.8,425,D0.6,170,550,D0.9,220,600,D0.7,380,D0.6",
        "176,D0.3,550,D0.6,394,D0.8,575,295,D0.6,394,D0.6,515,D0.1,205,D0.5,370,D0.7",
    ],
    ..HARD_CLOUDS
};

pub static PROPS: [Props; 3] = [
    Props {
        hp: 1200.0,
        thresholds: &[0.45],
        subs: &[0.75],
        sub: &[
            Sub {
                order: "PMPPMPMPPPM",
                meteor: EASY_METEOR,
                tail: Tail { active: false, warn: 1.0, in_t: 0.15, out_t: 2.0, hold: 1.0, delay: (2.5, 4.0) },
                peashot: EASY_PEA,
            },
            Sub {
                order: "PMPPMPMPPM",
                meteor: EASY_METEOR,
                tail: Tail { active: true, warn: 1.0, in_t: 0.5, out_t: 1.4, hold: 1.0, delay: (2.9, 4.3) },
                peashot: EASY_PEA,
            },
        ],
        marchers: Marchers {
            speed: 285.0,
            spawn_delay: 0.75,
            jump_delay: (1.5, 2.5),
            crouch: 0.5,
            gravity: 2000.0,
            jump_speed: (0.0, 1600.0),
            jump_angle: (45.0, 75.0),
            jump_x: (150.0, 650.0),
        },
        heads: None,
        clouds: EASY_CLOUDS,
        clouds_heads: EASY_CLOUDS,
    },
    Props {
        hp: 1700.0,
        thresholds: &[0.63, 0.33],
        subs: &[0.92, 0.82],
        sub: &[
            Sub { order: "P", meteor: NORMAL_METEOR_A, tail: NORMAL_TAIL_A, peashot: NORMAL_PEA_A },
            Sub { order: "M", meteor: NORMAL_METEOR_A, tail: NORMAL_TAIL_A, peashot: NORMAL_PEA_A },
            Sub {
                order: "MP",
                meteor: Meteor {
                    patterns: &["UB", "BD", "DB", "BU"],
                    speed_x: 500.0,
                    time_y: 1.0,
                    shot_delay: 1.5,
                    hesitate: 2.0,
                },
                tail: Tail { active: true, warn: 1.5, in_t: 0.15, out_t: 1.0, hold: 0.5, delay: (3.5, 5.5) },
                peashot: Peashot {
                    patterns: &["1,P,1,P", "1,P", "1,P"],
                    shot_delay: 0.15,
                    speed: 750.0,
                    colors: "OBOP",
                    hesitate: 1.5,
                },
            },
        ],
        marchers: Marchers {
            speed: 350.0,
            spawn_delay: 0.5,
            jump_delay: (1.3, 2.4),
            crouch: 0.5,
            gravity: 2100.0,
            jump_speed: (0.0, 1650.0),
            jump_angle: (45.0, 70.0),
            jump_x: (150.0, 650.0),
        },
        heads: Some(Heads {
            ball_speed: 400.0,
            spit_speed: 580.0,
            ball_hp: 5.0,
            shots: &[
                "T:A,T:C,B:A,B:C,T:A,T:C",
                "T:A,B:A,T:C,B:C,T:A,B:A",
                "B:C,B:A,T:C,T:A,B:C,B:A",
                "B:A,T:A,B:C,T:C,B:A,T:A",
            ],
            counts: "6,8,8,6,10,8,6,6,8,10",
            repeat_delay: 0.0,
            main_delay: 1.8,
            torch_delays: "10,14,8,13,11,10,15,10,8,13,12,15",
            warn_one: 12,
            warn_two: 20,
        }),
        clouds: NORMAL_CLOUDS,
        clouds_heads: NORMAL_CLOUDS,
    },
    Props {
        hp: 1900.0,
        thresholds: &[0.64, 0.35],
        subs: &[0.9],
        sub: &[
            Sub {
                order: "PM",
                meteor: Meteor {
                    patterns: &["UD", "DUD", "DU", "UD", "UDU"],
                    speed_x: 350.0,
                    time_y: 0.85,
                    shot_delay: 1.1,
                    hesitate: 2.0,
                },
                tail: Tail { active: false, warn: 1.0, in_t: 0.25, out_t: 1.0, hold: 0.5, delay: (2.5, 4.0) },
                peashot: HARD_PEA,
            },
            Sub {
                order: "MP",
                meteor: Meteor {
                    // la coma cuenta como un tiro `Up`: `meteor_cr` recorre caracter por caracter
                    patterns: &["U,D", "D,U", "D,B", "U,D", "D,U"],
                    speed_x: 350.0,
                    time_y: 0.9,
                    shot_delay: 1.2,
                    hesitate: 2.0,
                },
                tail: Tail { active: true, warn: 1.3, in_t: 0.25, out_t: 1.0, hold: 0.5, delay: (3.0, 4.5) },
                peashot: HARD_PEA,
            },
        ],
        marchers: Marchers {
            speed: 360.0,
            spawn_delay: 0.46,
            jump_delay: (0.9, 2.0),
            crouch: 0.5,
            gravity: 2200.0,
            jump_speed: (200.0, 1700.0),
            jump_angle: (45.0, 70.0),
            jump_x: (150.0, 800.0),
        },
        heads: Some(Heads {
            ball_speed: 460.0,
            spit_speed: 700.0,
            ball_hp: 5.0,
            shots: &[
                "T:A,T:C,B:A,B:C,T:A,T:C",
                "B:A,T:A,T:C,B:A,T:A,T:C",
                "B:A,B:C,T:A,T:C,B:A,B:C",
                "T:C,B:C,B:A,T:C,B:C,B:A",
            ],
            counts: "12,6,8,10,6,10,12,8",
            repeat_delay: 0.0,
            main_delay: 1.5,
            torch_delays: "11,14,8,13,11,8,15,10,8,12,14",
            warn_one: 12,
            warn_two: 20,
        }),
        clouds: HARD_CLOUDS,
        clouds_heads: HARD_CLOUDS_HEADS,
    },
];
