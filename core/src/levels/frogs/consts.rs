// Valores exactos de LevelProperties.Frogs.GetMode(Level.Mode.Normal) y CreateTimeline.
// Simple (Easy) y Experto (Hard) viven en props.rs.

pub const FROGS_HP: f32 = 1700.0; // timeline.health
pub const ROLL_TRIGGER: f32 = 0.76; // timeline.Event("Roll")
pub const MORPH_TRIGGER: f32 = 0.34; // timeline.Event("Morph")

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum State {
    Main,
    Roll,
    Morph,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Pattern {
    TallFan,
    ShortRage,
    TallFireflies,
    ShortClap,
    Morph,
    RagePlusFireflies,
}

/// Patrones por estado (State.patterns). Main alterna ShortRage y TallFireflies.
pub fn state_patterns(s: State) -> &'static [Pattern] {
    match s {
        State::Main => &[Pattern::ShortRage, Pattern::TallFireflies],
        State::Roll => &[Pattern::ShortClap],
        State::Morph => &[Pattern::Morph],
    }
}

/// Vida (fraccion de la barra) a la que arranca cada estado: State(healthTrigger).
pub fn state_trigger(s: State) -> f32 {
    match s {
        State::Main => 10.0,
        State::Roll => ROLL_TRIGGER,
        State::Morph => MORPH_TRIGGER,
    }
}

pub struct TallFan {
    pub power: f32,
    pub acceleration_time: i32,
    pub duration: (f32, f32),
    pub hesitate: i32,
}
pub const TALL_FAN: TallFan = TallFan { power: -300.0, acceleration_time: 2, duration: (3.0, 4.0), hesitate: 1 };

pub struct TallFireflies {
    pub patterns: &'static [&'static str],
    pub speed: f32,
    pub follow_time: f32,
    pub follow_delay: f32,
    pub follow_distance: f32,
    pub hp: i32,
    pub hesitate: f32,
    pub invincible_duration: f32,
}
pub const TALL_FIREFLIES: TallFireflies = TallFireflies {
    patterns: &[
        "D:1, S:2, D:1, S:2, D:1, S:1, D:1, S:2",
        "D:1, S:2, D:1, S:2, D:1, S:2",
        "D:1, S:2, D:1, S:1, D:1, S:2, D:1, S:2",
        "D:1, S:2, D:1, S:2, D:1, S:1",
    ],
    speed: 1000.0,
    follow_time: 0.4,
    follow_delay: 1.3,
    follow_distance: 210.0,
    hp: 4,
    hesitate: 2.0,
    invincible_duration: 0.15,
};

pub struct ShortRage {
    pub anticipation_delay: f32,
    pub shot_speed: f32,
    pub shot_delay: f32,
    pub shot_count: i32,
    pub parry_patterns: &'static [&'static str],
    pub hesitate: f32,
}
pub const SHORT_RAGE: ShortRage = ShortRage {
    anticipation_delay: 1.0,
    shot_speed: 900.0,
    shot_delay: 0.65,
    shot_count: 9,
    parry_patterns: &["RRP", "PRR", "RPR"],
    hesitate: 1.0,
};

pub struct ShortRoll {
    pub delay: f32,
    pub time: f32,
    pub return_delay: f32,
    pub hesitate: f32,
}
pub const SHORT_ROLL: ShortRoll = ShortRoll { delay: 2.0, time: 1.7, return_delay: 0.8, hesitate: 0.1 };

pub struct ShortClap {
    pub patterns: &'static [&'static str],
    pub angles: &'static [f32],
    pub bullet_speed: f32,
    pub shot_delay: f32,
    pub hesitate: f32,
}
pub const SHORT_CLAP: ShortClap = ShortClap {
    patterns: &["S:1, D:1.5, S:1, D:1.7, S:1", "S:1, D:1.7, S:1, D:1.5, S:1", "S:1, D:1.6, S:1, D:1.6, S:1"],
    angles: &[72.0, 68.0, 70.0, 69.0, 66.0, 71.0, 68.0, 70.0, 67.0],
    bullet_speed: 950.0,
    shot_delay: 0.8,
    hesitate: 2.0,
};

/// MinMax del original: (min, max) tal cual aparece (algunos delays vienen con min > max).
pub struct Morph {
    pub arm_down_delay: f32,
    pub slot_selection_duration_pct: f32,
    pub coin_speed: (f32, f32),
    pub coin_delay: (f32, f32),
    pub coin_min_max_time: f32,
    pub snake_speed: (f32, f32),
    pub snake_delay: (f32, f32),
    pub snake_min_max_time: f32,
    pub snake_duration: f32,
    pub bison_speed: (f32, f32),
    pub bison_delay: (f32, f32),
    pub bison_min_max_time: f32,
    pub bison_small_x: f32,
    pub bison_big_x: f32,
    pub bison_duration: i32,
    pub tiger_speed: f32,
    pub tiger_delay: (f32, f32),
    pub tiger_min_max_time: f32,
    pub tiger_duration: f32,
}
pub const MORPH: Morph = Morph {
    arm_down_delay: 3.0,
    slot_selection_duration_pct: 0.7,
    coin_speed: (700.0, 950.0),
    coin_delay: (1.3, 0.9),
    coin_min_max_time: 7.0,
    snake_speed: (600.0, 900.0),
    snake_delay: (0.6, 0.3),
    snake_min_max_time: 5.0,
    snake_duration: 10.0,
    bison_speed: (500.0, 700.0),
    bison_delay: (1.2, 0.8),
    bison_min_max_time: 5.0,
    bison_small_x: 600.0,
    bison_big_x: 300.0,
    bison_duration: 10,
    tiger_speed: 478.0,
    tiger_delay: (1.3, 0.8),
    tiger_min_max_time: 5.0,
    tiger_duration: 10.0,
};

pub struct Demon {
    pub flame_height: f32,
    pub parry_height: f32,
    pub speed: (f32, f32),
    pub delay: (f32, f32),
    pub max_time: f32,
    pub strings: &'static [&'static str],
}
pub const DEMON: Demon = Demon {
    flame_height: 8.0,
    parry_height: 15.0,
    speed: (480.0, 620.0),
    delay: (1.4, 0.85),
    max_time: 13.0,
    strings: &[
        "S,S,T,S,B,B,S,S,O,S,S,T",
        "S,S,O,S,T,B,S,S,B,B,S,O",
        "S,T,B,S,S,T,S,B,T,S,S,O",
        "S,B,B,S,S,S,T,O,S,S,B,S",
        "S,T,S,O,S,S,S,B,B,B,S,T",
        "S,S,T,S,B,B,S,S,O,S,B,S",
    ],
};

// --- Escena scene_level_frogs.unity (unidades de mundo, origen al centro de la pantalla) ---
pub const SHORT_POS: (f32, f32) = (543.0, -270.0);
pub const TALL_POS: (f32, f32) = (613.0, -233.0);
pub const GROUND_Y: f32 = -245.0; // Level.Ground = -bounds.bottom
pub const CEILING_Y: f32 = 360.0;
// Level.Left/Right = -/+ bounds.left/right (640); LevelPlayerMotor.ClampToBounds resta la mitad del
// ancho del collider de Cuphead (25): Steam 232649/233019/002504 topan en x = -615.
pub const LEFT: f32 = -640.0;
pub const RIGHT: f32 = 640.0;
pub const PLAYER_MIN: f32 = LEFT + 25.0;
pub const PLAYER_MAX: f32 = RIGHT - 25.0;
/// rageRoots (orden del array): Low, Mid, High, Mid; posiciones locales de Frog_Short.
pub const RAGE_ROOTS: [(f32, f32); 4] = [(-324.0, 71.0), (-353.0, 170.0), (-324.0, 263.0), (-353.0, 170.0)];
pub const CLAP_ROOT: (f32, f32) = (-350.0, 195.0);
/// Spit_Root y Firefly_Roots (locales de Frog_Tall, radio 100 cada uno).
pub const SPIT_ROOT: (f32, f32) = (-302.0, 388.0);
pub const FIREFLY_ROOTS: [(f32, f32); 5] =
    [(-1100.0, 504.0), (-800.0, 504.0), (-500.0, 504.0), (-950.0, 419.0), (-650.0, 419.0)];
pub const FIREFLY_ROOT_RADIUS: f32 = 100.0;
pub const SHORT_MORPH_ROOT: (f32, f32) = (-665.0, 34.0); // local de Frog_Tall
pub const TALL_MORPH_END: (f32, f32) = (631.0, -314.0);

// --- Duracion (s) de los clips de animacion (m_StopTime) ---
pub const D_RAGE_START: f32 = 0.875;
pub const D_RAGE_ANTIC_END: f32 = 0.29166666;
pub const D_CLAP_END: f32 = 1.2083333;
pub const D_CLAP_SHOOT_EVENT: f32 = 0.125; // ShootClap se dispara a 0.125 s del clip
pub const D_ROLL_START: f32 = 1.2499998;
pub const D_ROLLING_START: f32 = 0.25;
pub const D_ROLLING_END: f32 = 0.9166668;
pub const D_FAN_START: f32 = 2.1666665;
pub const D_FAN_END: f32 = 1.6666662;
pub const D_SPIT_START: f32 = 0.5833334;
pub const D_SPIT_BUILDUP: f32 = 0.6666667;
pub const D_SPIT_DELAY_END: f32 = 0.125;
pub const D_SPIT_SHOOT: f32 = 0.3333333; // clip en bucle; ShootFirefly a 0.29166666 s
pub const D_SPIT_SHOOT_EVENT: f32 = 0.083333336; // m_Events de anim_level_frogs_tall_spit_shoot (ShootFirefly)
pub const D_SPIT_SHOOT_REPEAT: f32 = 0.125;
pub const D_SPIT_SHOOT_END: f32 = 0.5416666;
pub const D_MORPH_END: f32 = 1.0416667;
pub const D_MORPH_COMPLETE_EVENT: f32 = 1.0; // OnMorphAnimationComplete (m_Events de tall_morph_end)

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn states_trigger_in_order() {
        assert!(state_trigger(State::Main) > state_trigger(State::Roll));
        assert!(state_trigger(State::Roll) > state_trigger(State::Morph));
    }

    #[test]
    fn demon_strings_only_use_known_flames() {
        for s in DEMON.strings {
            assert!(s.split(',').all(|c| matches!(c, "S" | "T" | "B" | "O")));
        }
    }

    #[test]
    fn rage_patterns_have_one_parry_slot() {
        for p in SHORT_RAGE.parry_patterns {
            assert_eq!(p.chars().filter(|&c| c == 'P').count(), 1);
        }
    }
}
