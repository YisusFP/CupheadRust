//! Tablas por dificultad de Cagney (LevelProperties.Flower.GetMode): estados, vida y linea de tiempo.
use super::*;

/// Estados de LevelProperties.Flower.GetMode(mode).
pub fn states(mode: u8) -> &'static [State] {
    match mode {
        crate::types::DIFF_EASY => &super::super::props_modes::STATES_EASY,
        crate::types::DIFF_HARD => &super::super::props_modes::STATES_HARD,
        _ => &STATES,
    }
}

/// Vida inicial del jefe (LevelProperties.Flower: Easy 1000, Normal 1300, Hard 1500).
pub fn max_hp(mode: u8) -> f32 {
    match mode {
        crate::types::DIFF_EASY => super::super::props_modes::HP_EASY as f32,
        crate::types::DIFF_HARD => super::super::props_modes::HP_HARD as f32,
        _ => HP as f32,
    }
}

/// Vida total de la linea de tiempo (Level.timeline).
pub fn timeline_health(mode: u8) -> f32 {
    match mode {
        crate::types::DIFF_EASY => super::super::props_modes::TIMELINE_HEALTH_EASY,
        crate::types::DIFF_HARD => super::super::props_modes::TIMELINE_HEALTH_HARD,
        _ => TIMELINE_HEALTH,
    }
}
