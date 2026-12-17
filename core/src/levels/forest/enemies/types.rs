//! Tipos de las tablas generadas (gen.rs, tools/gen_forest_enemies.py).

/// Clase de enemigo de tierra (PlatformingLevelGroundMovementEnemy).
pub const GK_BLOB: u8 = 0;
pub const GK_GRUNT: u8 = 1;

pub struct AcornMakerDef {
    pub x: f32,
    pub y: f32,
    pub spawn: (f32, f32),
    pub range: f32,
    pub initial_delay: (f32, f32),
}

/// PlatformingLevelEnemySpawner: posicion, startTrigger/stopTrigger (centro relativo + tamano), spawnDelay e
/// initalSpawnDelay.
pub struct SpawnerDef {
    pub x: f32,
    pub y: f32,
    pub start: (f32, f32, f32, f32),
    pub stop: (f32, f32, f32, f32),
    pub delay: (f32, f32),
    pub initial: (f32, f32),
}

pub struct GroundDef {
    pub kind: u8,
    pub x: f32,
    pub y: f32,
    pub dir: i8,
}

pub struct GruntSpawnerDef {
    pub sp: SpawnerDef,
    pub random_side: bool,
    pub pattern: &'static [u8],
}

pub struct FloatSpawnerDef {
    pub x: f32,
    pub y: f32,
    pub x_range: f32,
    pub initial: (f32, f32),
    pub every: (f32, f32),
}

pub struct JumpTriggerDef {
    pub x: f32,
    pub y: f32,
    pub hw: f32,
    pub hh: f32,
    pub dir: i8,
}

pub struct ChomperDef {
    pub x: f32,
    pub y: f32,
    pub speed: f32,
    pub g_up: f32,
    pub g_down: f32,
    pub initial: (f32, f32),
    pub main: (f32, f32),
    pub start_delay: f32,
}

pub struct ChomperSpawnerDef {
    pub x: f32,
    pub y: f32,
    pub rect: (f32, f32, f32, f32),
    pub x_var: f32,
    pub mask: u8,
}

pub struct ShooterDef {
    pub x: f32,
    pub y: f32,
    /// ProjectileRoot local (con escala 1).
    pub root: (f32, f32),
    pub initial: (f32, f32),
    pub arc_extra: f32,
    pub pad: f32,
}

pub struct SpikerDef {
    pub x: f32,
    pub y: f32,
    pub p0: (f32, f32),
    pub p1: (f32, f32),
    pub start: f32,
}
