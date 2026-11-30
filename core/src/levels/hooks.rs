//! Tabla de enganches por nivel: el juego (update, armas, combate, jugador) pregunta aqui en vez de
//! tener un `if level_id == X` por nivel. Un nivel nuevo solo agrega su fila en `hooks()`.
//! Devil/Slime/Veggies siguen con sus ramas antiguas; Ranas y Flor usan la tabla.
use crate::types::*;

/// u64 reservados en `GameState.level_data` (buffer unico compartido por los niveles de turno).
pub const LEVEL_WORDS: usize = 464; // BlimpGame (Hilda Berg) ocupa ~3640 bytes

#[derive(Clone, Copy)]
pub struct LevelHooks {
    /// Simulacion de un cuadro de pelea.
    pub update: fn(&mut GameState, f32),
    /// Cuadros de introduccion (tarjetas y aparicion).
    pub update_intro: fn(&mut GameState, f32),
    /// Bala del jugador (circulo) toca algun objetivo.
    pub circle_hits: fn(&mut GameState, f32, f32, f32) -> bool,
    /// Los objetivos reciben dano ahora mismo.
    pub vulnerable: fn(&GameState) -> bool,
    pub apply_damage: fn(&mut GameState, f32),
    /// Parry de algun objeto del nivel (true = el parry se consumio).
    pub try_parry: fn(&mut GameState, f32) -> bool,
    /// El jugador (x, cy, hw, hh) toca algo que lo daña.
    pub hits_player: fn(&mut GameState, f32, f32, f32, f32) -> bool,
    /// Fraccion de dano hecho al jefe, para la barra de la tarjeta de muerte.
    pub death_progress: fn(&GameState) -> f32,
    /// Plataformas moviles antes del paso del jugador.
    pub platforms_before_player: fn(&mut GameState),
    /// Limites horizontales del jugador (la arena de cada nivel).
    pub x_bounds: (f32, f32),
    /// Objetivo de la camara en x (None = formula comun).
    pub camera_x: Option<fn(&GameState) -> f32>,
}

fn none_parry(_: &mut GameState, _: f32) -> bool {
    false
}
fn none_platforms(_: &mut GameState) {}

static FROGS: LevelHooks = LevelHooks {
    update: super::frogs::update,
    update_intro: super::frogs::update_intro,
    circle_hits: super::frogs::circle_hits,
    vulnerable: super::frogs::vulnerable,
    apply_damage: super::frogs::apply_damage,
    try_parry: super::frogs::try_parry,
    hits_player: super::frogs::hits_player,
    death_progress: super::frogs::on_player_death_progress,
    platforms_before_player: super::frogs::platforms_before_player,
    x_bounds: (PLAYER_MIN_X, PLAYER_MAX_X),
    camera_x: None,
};

static FLOWER: LevelHooks = LevelHooks {
    update: super::flower::update,
    update_intro: super::flower::update_intro,
    circle_hits: super::flower::circle_hits,
    vulnerable: super::flower::vulnerable,
    apply_damage: super::flower::apply_damage,
    try_parry: super::flower::try_parry,
    hits_player: super::flower::hits_player,
    death_progress: super::flower::death_progress,
    platforms_before_player: super::flower::platforms_before_player,
    x_bounds: (super::flower::PLAYER_MIN, super::flower::PLAYER_MAX),
    camera_x: Some(super::flower::camera_target),
};

static BLIMP: LevelHooks = LevelHooks {
    update: super::blimp::update,
    update_intro: super::blimp::update_intro,
    circle_hits: super::blimp::circle_hits,
    vulnerable: super::blimp::vulnerable,
    apply_damage: super::blimp::apply_damage,
    try_parry: super::blimp::try_parry,
    hits_player: super::blimp::hits_player,
    death_progress: super::blimp::death_progress,
    platforms_before_player: super::blimp::platforms_before_player,
    x_bounds: super::blimp::X_BOUNDS,
    camera_x: Some(super::blimp::camera_target),
};

pub fn hooks(level_id: u8) -> Option<&'static LevelHooks> {
    match level_id {
        LEVEL_FROGS => Some(&FROGS),
        LEVEL_FLOWER => Some(&FLOWER),
        LEVEL_BLIMP => Some(&BLIMP),
        _ => None,
    }
}

#[allow(dead_code)]
pub(crate) const NO_PARRY: fn(&mut GameState, f32) -> bool = none_parry;
#[allow(dead_code)]
pub(crate) const NO_PLATFORMS: fn(&mut GameState) = none_platforms;
