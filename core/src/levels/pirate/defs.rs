//! Tipos de `LevelProperties.Pirate` (los valores estan en `props.rs`). Tiempos en segundos, como en el C#.

pub struct Props {
    pub hp: f32,
    pub squid: Squid,
    pub shark: Shark,
    pub dog: Dog,
    pub barrel: Barrel,
    /// Simple no tiene transformacion: la pelea acaba con el pirata.
    pub boat: Option<Boat>,
    pub states: &'static [State],
}

/// `LevelProperties.Pirate.State`: rige mientras `vida / total < trigger`.
pub struct State {
    pub trigger: f32,
    /// `patterns`: al entrar se sortea una lista y el lugar. P, H (tiburon), Q (pulpo), D (perros), B (barco).
    pub lists: &'static [&'static [u8]],
    /// `DogFish.startSpeed` / `endSpeed` (lo unico de los perros que cambia entre estados).
    pub dog_speed: (f32, f32),
    pub gun: Gun,
    pub cannon: Option<Cannon>,
}

pub struct Gun {
    pub start_delay: f32,
    pub end_delay: f32,
    pub speed: f32,
    pub shot_delay: f32,
    /// `shotType` sin comas: P = rosa (parry), R = normal.
    pub shots: &'static [u8],
    pub patterns: &'static [&'static str],
}

pub struct Cannon {
    pub speed: f32,
    pub delay: (f32, f32),
}

pub struct Squid {
    pub start_delay: f32,
    pub end_delay: f32,
    pub hp: (f32, f32),
    pub max_time: f32,
    pub x: (f32, f32),
    pub ink_add: f32,
    pub ink_add_time: f32,
    pub ink_hold: f32,
    pub ink_fade: f32,
    pub blob_delay: f32,
    pub gravity: f32,
    pub vx: (f32, f32),
    pub vy: (f32, f32),
}

pub struct Shark {
    pub start_delay: f32,
    pub end_delay: f32,
    pub fin_time: f32,
    pub exit_speed: f32,
    pub shot_speed: f32,
    pub attack_delay: f32,
    pub x: f32,
}

pub struct Dog {
    pub start_delay: f32,
    pub end_delay: f32,
    pub falloff: f32,
    pub hp: f32,
    pub count: u8,
    pub delay: (f32, f32),
    pub death_speed: f32,
}

pub struct Barrel {
    pub move_time: f32,
    pub fall_time: f32,
    pub rise_time: f32,
    pub safe_time: f32,
    pub hold: f32,
}

pub struct Boat {
    pub wince: f32,
    pub attack_delay: f32,
    pub bullet_speed: f32,
    pub bullet_spin: f32,
    pub count: u8,
    pub post_bullets: f32,
    pub beam_delay: f32,
    pub beam_time: f32,
    pub post_beam: f32,
}
