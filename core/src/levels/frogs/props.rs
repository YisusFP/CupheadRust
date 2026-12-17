// LevelProperties.Frogs.GetMode(Easy/Normal/Hard): vida, estados y propiedades de cada estado.
// Normal reutiliza las constantes de consts.rs (identicas en sus tres estados). En Simple y Experto
// la ShortRage del estado Roll es distinta a la de Main, asi que cada estado lleva su grupo.
use super::consts::*;
use crate::types::{DIFF_EASY, DIFF_HARD};

pub struct StateProps {
    pub fan: TallFan,
    pub fireflies: TallFireflies,
    pub rage: ShortRage,
    pub roll: ShortRoll,
    pub clap: ShortClap,
}

pub struct ModeProps {
    pub hp: f32,
    pub roll_trigger: f32,
    /// None = el modo no tiene estado Morph (Simple): las ranas mueren en Roll.
    pub morph_trigger: Option<f32>,
    pub main_patterns: &'static [Pattern],
    pub roll_patterns: &'static [Pattern],
    pub main: StateProps,
    pub roll: StateProps,
    pub morph: Morph,
    pub demon: Demon,
}

const NORMAL_STATE: StateProps =
    StateProps { fan: TALL_FAN, fireflies: TALL_FIREFLIES, rage: SHORT_RAGE, roll: SHORT_ROLL, clap: SHORT_CLAP };

pub static NORMAL: ModeProps = ModeProps {
    hp: FROGS_HP,
    roll_trigger: ROLL_TRIGGER,
    morph_trigger: Some(MORPH_TRIGGER),
    main_patterns: &[Pattern::ShortRage, Pattern::TallFireflies],
    roll_patterns: &[Pattern::ShortClap],
    main: NORMAL_STATE,
    roll: NORMAL_STATE,
    morph: MORPH,
    demon: DEMON,
};

// --- Simple (Level.Mode.Easy) ---
const EASY_FAN: TallFan = TallFan { power: -225.0, acceleration_time: 2, duration: (3.5, 4.5), hesitate: 2 };
const EASY_FIREFLIES: TallFireflies = TallFireflies {
    patterns: &[
        "D:1, S:2, D:1.5, S:1, D:1, S:1",
        "D:1.5, S:1, D:1.5, S:1, D:1, S:2",
        "D:0.5, S:2, D:1, S:1, D:0.5, S:1",
    ],
    speed: 1000.0,
    follow_time: 0.5,
    follow_delay: 1.5,
    follow_distance: 180.0,
    hp: 4,
    hesitate: 2.0,
    invincible_duration: 0.15,
};
const EASY_ROLL: ShortRoll = ShortRoll { delay: 3.0, time: 2.0, return_delay: 0.8, hesitate: 0.1 };
const EASY_CLAP: ShortClap = ShortClap {
    patterns: &["S:1, D:2.8, S:1", "S:1, D:2, S:1", "S:1", "S:1, D:1.8, S:1", "S:1, D:2.5, S:1"],
    angles: &[65.0, 68.0, 66.0, 69.0, 67.0, 67.0, 69.0],
    bullet_speed: 850.0,
    shot_delay: 1.5,
    hesitate: 2.0,
};

pub static EASY: ModeProps = ModeProps {
    hp: 1400.0,
    roll_trigger: 0.61,
    morph_trigger: None,
    main_patterns: &[Pattern::TallFireflies, Pattern::ShortRage],
    roll_patterns: &[Pattern::ShortClap, Pattern::ShortRage],
    main: StateProps {
        fan: EASY_FAN,
        fireflies: EASY_FIREFLIES,
        rage: ShortRage {
            anticipation_delay: 1.0,
            shot_speed: 800.0,
            shot_delay: 0.8,
            shot_count: 5,
            parry_patterns: &["PRPPR", "RPPRP", "PRPRP"],
            hesitate: 1.0,
        },
        roll: EASY_ROLL,
        clap: EASY_CLAP,
    },
    roll: StateProps {
        fan: EASY_FAN,
        fireflies: EASY_FIREFLIES,
        rage: ShortRage {
            anticipation_delay: 1.0,
            shot_speed: 800.0,
            shot_delay: 1.0,
            shot_count: 3,
            parry_patterns: &["PRR", "RPR", "PRR", "RRP", "PRR"],
            hesitate: 2.0,
        },
        roll: EASY_ROLL,
        clap: EASY_CLAP,
    },
    // Easy no tiene estado Morph (sus grupos Morph/Demon vienen en cero en el original).
    morph: MORPH,
    demon: DEMON,
};

// --- Experto (Level.Mode.Hard) ---
const HARD_FAN: TallFan = TallFan { power: -410.0, acceleration_time: 2, duration: (2.5, 3.5), hesitate: 1 };
const HARD_FIREFLIES: TallFireflies = TallFireflies {
    patterns: &[
        "D:1, S:2, D:2.5, S:2, D:1.5, S:1",
        "D:0.5, S:1, D:2, S:1, D:1.5, S:2",
        "D:1, S:2, D:2.2, S:2",
        "D:1, S:2, D:2, S:1, D:1, S:1",
        "D:0.5, S:1, D:2.5, S:2, D:2.1, S:2",
        "D:1.4, S:2, D:2.4, S:2",
        "D:1, S:1, D:1.8, S:2, D:1.5, S:1",
    ],
    speed: 1000.0,
    follow_time: 0.4,
    follow_delay: 1.0,
    follow_distance: 180.0,
    hp: 4,
    hesitate: 2.0,
    invincible_duration: 0.15,
};
const HARD_ROLL: ShortRoll = ShortRoll { delay: 1.5, time: 1.5, return_delay: 0.8, hesitate: 0.1 };
const HARD_CLAP: ShortClap = ShortClap {
    patterns: &[
        "S:1, D:1.5, S:1, D:1.8, S:1",
        "S:1, D:1.7, S:1",
        "S:1, D:1.6, S:1, D:1.7, S:1",
        "S:1, D:2, S:1",
        "S:1, D:1.4, S:1, D:1.9, S:1",
        "S:1, D:2, S:1",
    ],
    angles: &[73.0, 68.0, 70.0, 75.0, 76.0, 69.0, 74.0, 70.0, 67.0, 77.0, 72.0, 67.0],
    bullet_speed: 1030.0,
    shot_delay: 0.8,
    hesitate: 1.0,
};
const HARD_RAGE_ROLL: ShortRage = ShortRage {
    anticipation_delay: 1.0,
    shot_speed: 850.0,
    shot_delay: 0.6,
    shot_count: 3,
    parry_patterns: &["RRP", "PRR", "RPR", "PRR"],
    hesitate: 2.0,
};

pub static HARD: ModeProps = ModeProps {
    hp: 1900.0,
    roll_trigger: 0.74,
    morph_trigger: Some(0.35),
    main_patterns: &[Pattern::RagePlusFireflies],
    roll_patterns: &[
        Pattern::ShortRage,
        Pattern::ShortClap,
        Pattern::ShortRage,
        Pattern::ShortClap,
        Pattern::ShortRage,
        Pattern::ShortClap,
        Pattern::ShortRage,
        Pattern::ShortClap,
        Pattern::ShortClap,
    ],
    main: StateProps {
        fan: HARD_FAN,
        fireflies: HARD_FIREFLIES,
        rage: ShortRage {
            anticipation_delay: 1.0,
            shot_speed: 900.0,
            shot_delay: 0.5,
            shot_count: 5,
            parry_patterns: &["RRPRP", "RPRPR", "PRRRP"],
            hesitate: 2.0,
        },
        roll: HARD_ROLL,
        clap: HARD_CLAP,
    },
    roll: StateProps {
        fan: HARD_FAN,
        fireflies: HARD_FIREFLIES,
        rage: HARD_RAGE_ROLL,
        roll: HARD_ROLL,
        clap: HARD_CLAP,
    },
    morph: Morph {
        arm_down_delay: 3.0,
        slot_selection_duration_pct: 0.7,
        coin_speed: (800.0, 1000.0),
        coin_delay: (0.7, 0.5),
        coin_min_max_time: 5.0,
        snake_speed: (700.0, 1150.0),
        snake_delay: (0.7, 0.3),
        snake_min_max_time: 6.0,
        snake_duration: 10.0,
        bison_speed: (600.0, 920.0),
        bison_delay: (1.0, 0.65),
        bison_min_max_time: 6.0,
        bison_small_x: 600.0,
        bison_big_x: 300.0,
        bison_duration: 10,
        tiger_speed: 488.0,
        tiger_delay: (1.2, 0.7),
        tiger_min_max_time: 6.0,
        tiger_duration: 10.0,
    },
    demon: Demon {
        flame_height: 8.0,
        parry_height: 15.0,
        speed: (530.0, 690.0),
        delay: (1.2, 0.7),
        max_time: 13.0,
        strings: &[
            "S,S,T,S,B,S,S,S,O,S,S,T",
            "S,T,B,S,S,O,S,B,T,S,S,B",
            "S,S,O,S,T,B,S,S,B,T,S,O",
            "S,S,B,S,B,S,S,T,S,O,S,S,B", // 13 balas: el original usa Split(',').Length
            "S,S,T,B,S,S,B,S,O,S,S,B",
            "S,S,T,S,B,O,S,S,B,S,S,T",
            "S,S,T,S,T,S,S,B,O,S,B,S",
            "S,S,O,S,T,S,S,B,B,S,S,O",
        ],
    },
};

/// Propiedades del modo (`GameState.difficulty`: DIFF_EASY / DIFF_NORMAL / DIFF_HARD).
pub fn mode_props(diff: u8) -> &'static ModeProps {
    match diff {
        DIFF_EASY => &EASY,
        DIFF_HARD => &HARD,
        _ => &NORMAL,
    }
}

/// Cantidad de balas de una cadena del demonio ("S,T,B,O,...").
pub fn demon_len(s: &str) -> usize {
    s.split(',').count()
}
