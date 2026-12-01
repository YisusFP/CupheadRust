//! Tabla de dificultad de Goopy Le Grande (Level.Mode -> LevelProperties.Slime.GetMode).
//!
//! Referencias:
//! - `LevelProperties.cs` -> `Slime.GetMode(mode)` y `Slime.CreateTimeline(mode)` (Easy/Normal/Hard).
//! - `SlimeLevel.OnStateChanged`: `Generic` (solo Simple) cambia `CurrentPropertyState` del chico sin parar
//!   corrutinas; `BigSlime` -> `Transform()`; `Tombstone` -> `DeathTransform()`.
//! - `SlimeLevelSlime.jump_cr`: `p = CurrentPropertyState.jump` se captura al empezar cada ciclo de saltos;
//!   `Punch()` lee `CurrentPropertyState.punch` en vivo.
//! - `SlimeLevelTombstone`: `CurrentState.tombstone` (igual en BigSlime/Tombstone de cada modo).
//!
//! Simple (Easy) no tiene estado `Tombstone`: al llegar a 0 HP el grande muere con `OnBossDeath -> Die(false)`
//! (GroundDeath/AirDeath) y el combate termina sin lapida.
use super::*;

/// Grupo `Slime.Jump` (sin `numJumps`, que es MinMax(5, 8) en los tres modos).
pub struct JumpProps {
    pub ground_delay: f32,
    pub high_v: f32,
    pub high_h: f32,
    pub high_g: f32,
    pub low_v: f32,
    pub low_h: f32,
    pub low_g: f32,
    pub pattern: &'static str,
    pub big_initial_punch: i32, // bigSlimeInitialJumpPunchCount
}

/// Grupo `Slime.Tombstone` (los campos `tiny*` no se usan: `SlimeLevelSlime.TINIES` es false).
pub struct TombProps {
    pub move_speed: f32,
    pub attack_min: f32,
    pub attack_max: f32,
    pub anticipation_hold: f32,
    pub offsets: &'static [f32],
}

pub struct ModeProps {
    pub hp: f32,
    pub generic_trigger: f32, // 0 = sin estado Generic
    pub big_trigger: f32,
    pub tomb_trigger: f32, // 0 = sin estado Tombstone (Simple)
    pub main: JumpProps,
    pub main_punch: (f32, f32), // Punch(preHold, mainHold)
    pub generic: JumpProps,
    pub generic_punch: (f32, f32),
    pub big: JumpProps,
    pub big_punch: (f32, f32),
    pub tomb: TombProps,
}

// Ids de `jump_state` (CurrentPropertyState). BigSlime y Tombstone tienen las mismas propiedades en cada modo.
pub const JS_MAIN: u8 = 0;
pub const JS_GENERIC: u8 = 1;
pub const JS_BIG: u8 = 2;

const NO_TOMB: TombProps =
    TombProps { move_speed: 0.0, attack_min: 0.0, attack_max: 1.0, anticipation_hold: 0.0, offsets: &[0.0] };

pub static MODE_EASY: ModeProps = ModeProps {
    hp: 1000.0,
    generic_trigger: 0.8,
    big_trigger: 0.56,
    tomb_trigger: 0.0,
    main: JumpProps {
        ground_delay: 0.35,
        high_v: 2300.0,
        high_h: 700.0,
        high_g: 6500.0,
        low_v: 2200.0,
        low_h: 670.0,
        low_g: 6500.0,
        pattern: "LJ,LJ,HJ,LJ,RJ,HJ,LJ,HJ,LJ,HJ",
        big_initial_punch: 4,
    },
    main_punch: (0.85, 0.4),
    generic: JumpProps {
        ground_delay: 0.35,
        high_v: 2350.0,
        high_h: 750.0,
        high_g: 6500.0,
        low_v: 2200.0,
        low_h: 700.0,
        low_g: 6500.0,
        pattern: "HJ,HJ,LJ,HJ,LJ,RJ,HJ,LJ,LJ,HJ,LJ",
        big_initial_punch: 6,
    },
    generic_punch: (0.85, 0.4),
    big: JumpProps {
        ground_delay: 0.45,
        high_v: 2850.0,
        high_h: 820.0,
        high_g: 7500.0,
        low_v: 2320.0,
        low_h: 785.0,
        low_g: 7500.0,
        pattern: "LJ,HJ,RJ,LJ,HJ,RJ,LJ,LJ,HJ,HJ,LJ,HJ,LJ,HJ",
        big_initial_punch: 2,
    },
    big_punch: (0.65, 0.4),
    tomb: NO_TOMB,
};

pub static MODE_NORMAL: ModeProps = ModeProps {
    hp: SLIME_HP,
    generic_trigger: 0.0,
    big_trigger: SLIME_BIG_TRIGGER,
    tomb_trigger: SLIME_TOMB_TRIGGER,
    main: JumpProps {
        ground_delay: 0.2,
        high_v: 2350.0,
        high_h: 840.0,
        high_g: 6500.0,
        low_v: 2000.0,
        low_h: 780.0,
        low_g: 6500.0,
        pattern: PATTERN_MAIN,
        big_initial_punch: 3,
    },
    main_punch: (0.65, 0.4),
    generic: JumpProps {
        ground_delay: 0.2,
        high_v: 2350.0,
        high_h: 840.0,
        high_g: 6500.0,
        low_v: 2000.0,
        low_h: 780.0,
        low_g: 6500.0,
        pattern: PATTERN_MAIN,
        big_initial_punch: 3,
    },
    generic_punch: (0.65, 0.4),
    big: JumpProps {
        ground_delay: 0.3,
        high_v: 2850.0,
        high_h: 820.0,
        high_g: 7500.0,
        low_v: 2250.0,
        low_h: 760.0,
        low_g: 7500.0,
        pattern: PATTERN_BIG,
        big_initial_punch: 2,
    },
    big_punch: (0.65, 0.4),
    tomb: TombProps {
        move_speed: 950.0,
        attack_min: 2.0,
        attack_max: 4.0,
        anticipation_hold: 0.35,
        offsets: &[-130.0, 70.0, 0.0, 130.0, -70.0, 0.0],
    },
};

pub static MODE_HARD: ModeProps = ModeProps {
    hp: 1400.0,
    generic_trigger: 0.0,
    big_trigger: 0.76,
    tomb_trigger: 0.36,
    main: JumpProps {
        ground_delay: 0.001,
        high_v: 2585.0,
        high_h: 840.0,
        high_g: 7150.0,
        low_v: 2200.0,
        low_h: 780.0,
        low_g: 7150.0,
        pattern: PATTERN_MAIN,
        big_initial_punch: 3,
    },
    main_punch: (0.65, 0.4),
    generic: JumpProps {
        ground_delay: 0.001,
        high_v: 2585.0,
        high_h: 840.0,
        high_g: 7150.0,
        low_v: 2200.0,
        low_h: 780.0,
        low_g: 7150.0,
        pattern: PATTERN_MAIN,
        big_initial_punch: 3,
    },
    generic_punch: (0.65, 0.4),
    big: JumpProps {
        ground_delay: 0.05,
        high_v: 2565.0,
        high_h: 738.0,
        high_g: 7200.0,
        low_v: 2025.0,
        low_h: 685.0,
        low_g: 7200.0,
        pattern: "HJ,LJ,HJ,RJ,LJ,LJ,D.5, LJ,RJ,HL,LJ,RJ,HJ,LJ,HJ,LJ,LJ",
        big_initial_punch: 2,
    },
    big_punch: (0.65, 0.4),
    tomb: TombProps {
        move_speed: 1050.0,
        attack_min: 1.5,
        attack_max: 4.0,
        anticipation_hold: 0.35,
        offsets: &[-150.0, 80.0, 0.0, 140.0, -80.0, 0.0, -160.0, 0.0, 150.0, -90.0, 0.0],
    },
};

pub fn mode_props(state: &GameState) -> &'static ModeProps {
    match state.difficulty {
        DIFF_EASY => &MODE_EASY,
        DIFF_HARD => &MODE_HARD,
        _ => &MODE_NORMAL,
    }
}

/// `CurrentPropertyState` del cuerpo activo. El chico deja de actualizarlo al llegar a BigSlime
/// (`reachedBigSlimeState`), asi que en Simple se queda en Generic hasta el morph.
pub fn current_jump_state(state: &GameState, s: &SlimeState) -> u8 {
    if s.mode != MODE_SMALL {
        return JS_BIG;
    }
    let p = mode_props(state);
    if p.generic_trigger > 0.0 && state.enemy.hp / p.hp <= p.generic_trigger { JS_GENERIC } else { JS_MAIN }
}

pub fn jump_props(state: &GameState, js: u8) -> &'static JumpProps {
    let p = mode_props(state);
    match js {
        JS_GENERIC => &p.generic,
        JS_BIG => &p.big,
        _ => &p.main,
    }
}

pub fn punch_props(state: &GameState, js: u8) -> (f32, f32) {
    let p = mode_props(state);
    match js {
        JS_GENERIC => p.generic_punch,
        JS_BIG => p.big_punch,
        _ => p.main_punch,
    }
}

/// Se llama desde `game_set_difficulty` (despues de `init`, todavia en el intro): ajusta la vida del timeline.
/// No consume RNG, asi que en Regular el estado queda identico al de `init`.
pub fn apply_difficulty(state: &mut GameState) {
    let p = mode_props(state);
    state.enemy.hp = p.hp;
    state.enemy.max_hp = p.hp;
    state.slime.jump_state = JS_MAIN;
    // SlimeLevelSlime.LevelInit (estado Main): jumpsBeforeFirstPunch = jump.bigSlimeInitialJumpPunchCount
    state.slime.jumps_before_punch = p.main.big_initial_punch;
    state.slime.ground_delay = p.main.ground_delay;
    let s = &mut state.slime;
    s.pattern_len = parse_pattern(p.main.pattern, &mut s.pattern, &mut s.pattern_delay);
}
