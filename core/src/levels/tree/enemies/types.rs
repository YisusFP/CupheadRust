//! Tipos de los datos de escena de los enemigos del arbol (los rellena `data.rs`, generado).

/// TreePlatformingLevelWoodpecker puesto en la escena.
#[derive(Clone, Copy, Debug)]
pub struct WoodpeckerDef {
    /// Nombre del GameObject (el que graba BossCapture).
    pub name: &'static str,
    pub x: f32,
    pub y: f32,
    /// Giro z (grados) y escala en mundo del transform.
    pub rot: f32,
    pub sx: f32,
    pub sy: f32,
    /// setEndPos (mundo).
    pub end: (f32, f32),
    /// TriggerVolumeProperties (caja, espacio relativo): centro relativo y tamano.
    pub vol: (f32, f32, f32, f32),
    /// _initialShotDelay (MinMax).
    pub initial: (f32, f32),
    /// BoxCollider2D: m_Size y m_Offset (locales).
    pub size: (f32, f32),
    pub off: (f32, f32),
}

/// TreePlatformingLevelBeetleSpawner (PlatformingLevelEnemySpawner).
#[derive(Clone, Copy, Debug)]
pub struct BeetleSpawnerDef {
    pub x: f32,
    pub y: f32,
    /// startTrigger / stopTrigger: centro relativo y tamano.
    pub start: (f32, f32, f32, f32),
    pub stop: (f32, f32, f32, f32),
    /// initalSpawnDelay y spawnDelay (MinMax).
    pub initial: (f32, f32),
    pub delay: (f32, f32),
}

/// TreePlatformingLevelBeetle (PlatformingLevelPathMovementEnemy en modo DelayAtPoint).
#[derive(Clone, Copy, Debug)]
pub struct BeetleDef {
    pub name: &'static str,
    /// transform.position (_offset del path).
    pub x: f32,
    pub y: f32,
    /// Indice en BEETLE_PATHS.
    pub path: usize,
    /// loopRepeatDelay y startPosition.
    pub delay: f32,
    pub start: f32,
    /// CircleCollider2D.
    pub r: f32,
    pub off: (f32, f32),
}

/// TreePlatformingLevelLogHandler.
#[derive(Clone, Copy, Debug)]
pub struct LogHandlerDef {
    pub name: &'static str,
    pub x: f32,
    pub y: f32,
    pub max_hp: f32,
    pub facing_right: bool,
    /// logOrder: indices de LOG_TYPES, de abajo arriba.
    pub order: &'static [u8],
}

/// Prefab Logstacker_A..F (TreePlatformingLevelLog).
#[derive(Clone, Copy, Debug)]
pub struct LogTypeDef {
    pub name: &'static str,
    /// BoxCollider2D de la raiz.
    pub size: (f32, f32),
    pub off: (f32, f32),
    pub can_shoot: bool,
    pub shoot_delay: f32,
    /// ROOT del proyectil (local, sin reflejar).
    pub root: (f32, f32),
    /// pinkString: true = proyectil rosa.
    pub pink: &'static [bool],
}

/// TreePlatformingLevelLadybugSpawner (PlatformingLevelEnemySpawner).
#[derive(Clone, Copy, Debug)]
pub struct LadybugSpawnerDef {
    pub x: f32,
    pub y: f32,
    /// startTrigger / stopTrigger: centro relativo y tamano.
    pub start: (f32, f32, f32, f32),
    pub stop: (f32, f32, f32, f32),
    /// initalSpawnDelay y spawnDelay (MinMax).
    pub initial: (f32, f32),
    pub delay: (f32, f32),
    /// typeString (TreePlatformingLevelLadyBug.Type) y sideString (true = 'L').
    pub types: &'static [u8],
    pub sides: &'static [bool],
}

/// TreePlatformingLevelButterflySpawner: x de startButterflies (antes no suelta) e y de endButterflies (encima espera).
#[derive(Clone, Copy, Debug)]
pub struct ButterflySpawnerDef {
    pub start_x: f32,
    pub end_y: f32,
}
