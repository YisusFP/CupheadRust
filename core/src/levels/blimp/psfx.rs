//! Sonidos del jugador por game_update (`BlimpGame::psfx` -> `BlimpView.psfx`, bits `plane::sfx::PSFX_*`).
use super::game::game;
use crate::types::*;

/// Inicio de game_update: limpia los sonidos del jugador del cuadro anterior.
pub fn begin_frame(state: &mut GameState) {
    game(state).psfx = 0;
}

/// Los avisos de la jefa duran un solo game_update, tambien si el motor esta en pausa.
pub fn clear_sfx(state: &mut GameState) {
    game(state).sfx = 0;
}

/// Final de game_update (tambien en cuadros de pausa): junta los sonidos pendientes del avion (incluye
/// golpes y parries aplicados entre cuadros), elige player_parry_power_up / _full con la barra final
/// (PlayerStatsManager.OnParry: SuperMeter == SuperMeterMax) y LevelHUDPlayerSuper: suena
/// player_parry_power_increment_cuphead cuando se llena una carta nueva (5 cartas de 10) o el super.
pub fn end_frame(state: &mut GameState, dt: f32) {
    use crate::plane::sfx::*;
    let meter = state.super_meter;
    let g = game(state);
    g.incr_playing = (g.incr_playing - dt).max(0.0);
    let mut s = g.psfx | g.plane.take_sfx();
    if s & PSFX_PARRY_POWER != 0 && meter >= SUPER_METER_MAX {
        s = (s & !PSFX_PARRY_POWER) | PSFX_PARRY_POWER_FULL;
    }
    let cards = (meter / (SUPER_METER_MAX / 5.0)).clamp(0.0, 5.0) as u8;
    // `!AudioManager.CheckIfPlaying(...)`: no se repite mientras suena (el clip dura 0.74 s).
    if cards > g.meter_cards && g.incr_playing <= 0.0 {
        s |= PSFX_POWER_INCREMENT;
        g.incr_playing = POWER_INCREMENT_LEN;
    }
    g.meter_cards = cards;
    g.psfx = s;
}
