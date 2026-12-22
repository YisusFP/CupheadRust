//! Posiciones, cajas y duraciones de scene_level_flying_genie.unity, sus prefabs y sus clips.

/// Genie (cofre y alfombra) y puntos hijos.
pub const GENIE: (f32, f32) = (218.0, -82.0);
pub const TREASURE_ROOT: (f32, f32) = (131.2, -197.0);
pub const SKULL_ROOT: (f32, f32) = (445.0, 104.0);
/// Cajas (desplazamiento x, y, semiancho, semialto) segun la curva del clip de cada estado.
pub const BOX_CHEST: (f32, f32, f32, f32) = (210.0, 50.0, 105.0, 170.0);
pub const BOX_MORPH: (f32, f32, f32, f32) = (0.0, 140.0, 75.0, 225.0);
pub const BOX_MARIONETTE: (f32, f32, f32, f32) = (51.3, 117.5, 75.0, 175.0);
pub const BOX_GIANT: (f32, f32, f32, f32) = (190.0, -80.0, 175.0, 300.0);
/// Duraciones (s) de los clips que las corrutinas esperan.
pub const INTRO_LEN: f32 = 1.3;
pub const INTRO_END_LEN: f32 = 1.417;
pub const CHEST_INTRO: f32 = 1.542;
pub const CHEST_OUTRO: f32 = 1.333;
pub const SKULL_ANIM: f32 = 2.167;
pub const SKULL_SPIT: f32 = 0.458;
pub const SKULL_SPEED: f32 = 575.0;
/// Skull.prefab: BoxCollider2D (offset, semiejes).
pub const SKULL_BOX: (f32, f32, f32, f32) = (-194.6, 16.7, 76.0, 90.2);

/// Sword.prefab: sube 150 a 600 px/s y luego vuela.
pub const SWORD_RISE: f32 = 150.0;
pub const SWORD_RISE_SPEED: f32 = 600.0;
pub const SWORD_FAST_SPIN: f32 = 0.25;
pub const SWORD_SPIN: f32 = 750.0;
pub const SWORD_BOX: (f32, f32, f32, f32) = (-0.6, 9.1, 64.4, 16.8);
pub const GEM_RISE: f32 = 100.0;
pub const GEM_RISE_SPEED: f32 = 400.0;
pub const GEM_R: f32 = 30.0;
pub const SPHINX_HALF: (f32, f32) = (41.5, 79.7);
pub const HALF_HALF: (f32, f32) = (22.5, 80.0);
pub const SPLIT_DELAY: f32 = 1.0;
pub const SPLIT_EVENT: f32 = 0.25;
pub const MINI_FIRST: f32 = 0.1;
pub const MINI_SPEED: f32 = 200.0;
/// homingRotation 2.4 rad/s.
pub const MINI_TURN: f32 = 137.5;
pub const MINI_R: f32 = 25.0;

/// Obelisk: 5 bloques de sprite de 245 px de alto, separados `alto / 1.95`.
pub const COLUMN_START_X: f32 = 1340.0;
pub const COLUMN_END_X: f32 = -840.0;
pub const BLOCK_STEP: f32 = 245.0 / 1.95;
pub const BLOCK_HALF: (f32, f32) = (93.0, 57.5);
pub const MEDITATE_LEN: f32 = 2.083;
pub const BALL_R: f32 = 27.0;
pub const BALL_CEILING: f32 = 305.0;
pub const BALL_GROUND: f32 = -260.0;

/// Genie_Tomb y su goop.
pub const COFFIN_START: (f32, f32) = (327.0, 704.0);
pub const COFFIN_FLOOR: f32 = -30.0;
pub const COFFIN_FALL: f32 = 800.0;
pub const COFFIN_LEAVE_X: f32 = 1140.0;
pub const COFFIN_LEAVE_SPEED: f32 = 200.0;
pub const COFFIN_OPEN: f32 = 2.584;
pub const COFFIN_CLOSE: f32 = 1.542;
pub const TOMB_BOX: (f32, f32, f32, f32) = (62.6, 50.6, 94.0, 355.0);
pub const GOOP_X: f32 = -83.0;
pub const GOOP_START_Y: f32 = -47.0;
pub const GOOP_RANGE: (f32, f32) = (-260.0, 60.0);
pub const GOOP_BOX: (f32, f32, f32, f32) = (174.5, 36.9, 167.0, 48.5);
pub const HEART_TOP: (f32, f32) = (-83.0, 117.0);
pub const HEART_BOTTOM: (f32, f32) = (-87.0, -32.0);
pub const HEART_ANIM: f32 = 1.458;
pub const HEART_EVENT: f32 = 0.625;
pub const HEART_R: f32 = 20.0;
pub const MUMMY_DX: f32 = 200.0;
pub const MUMMY_BOX: (f32, f32) = (60.6, 38.3);
/// classic_bounce_cr: 2 px por cuadro, angulo a 10 rad/s.
pub const MUMMY_WAVE: (f32, f32) = (12.0, 1.592);
/// Pedido del encargo (en el original ninguna momia es parreable): 1 de cada N sale rosa; 0 = ninguna.
pub const MUMMY_PINK_EVERY: u16 = 4;

/// Transformacion, marioneta y sombrero.
pub const HEADROLL_LEN: f32 = 1.21;
pub const MORPH_POS: (f32, f32) = (382.0, -25.0);
pub const SCAN_TIME: f32 = 1.0;
pub const MORPH_SNAP: f32 = 0.792;
pub const HAT_AT: f32 = 1.0;
pub const MORPH_LEN: f32 = 3.833;
pub const MARIONETTE_INTRO: f32 = 0.958;
pub const ATTACK_START: f32 = 0.917;
pub const SHOOT_ROOT: (f32, f32) = (-232.0, 193.0);
pub const PUPPET_R: f32 = 17.4;
pub const SPREAD_R: f32 = 29.0;
pub const SPREAD_EVERY: f32 = 0.12;
pub const HAT_START_Y: f32 = 820.0;
pub const HAT_R: f32 = 58.0;
pub const HAT_MOUTH: f32 = 60.0;
pub const CHILD_R: f32 = 12.0;

/// Ruta secreta.
pub const PUPPET_RISE: f32 = 1.95;
pub const TINY_OFFSET: (f32, f32) = (-53.3, -842.6);
pub const PUPPET_TOP: f32 = 1071.0;
pub const TINY_BOX: (f32, f32, f32, f32) = (0.0, -145.0, 25.0, 40.0);
pub const PYRAMID_PIVOT: (f32, f32) = (-232.0, 2.0);
pub const TINY_INTRO: f32 = 0.917;
pub const TINY_WARNING: f32 = 1.208;
pub const TINY_SHOOT: f32 = 0.708;
pub const TINY_EVENT: f32 = 0.167;

/// Djimmi gigante.
pub const GIANT_ROOT: (f32, f32) = (330.0, 0.0);
pub const GIANT_OFF_X: f32 = 840.0;
pub const PULL_SPEED: f32 = 700.0;
pub const PULL_TOP: f32 = 960.0;
/// Pyramid.prefab: caja del cuerpo y origen/angulo de cada rayo.
pub const PYRAMID_BOX: (f32, f32, f32, f32) = (1.7, -0.5, 80.0, 72.5);
pub const BEAM_ARMS: [(f32, f32, f32); 4] =
    [(9.0, -38.0, 90.0), (-1.0, 0.0, 270.0), (-17.0, -28.0, 0.0), (13.0, -22.0, 180.0)];
pub const BEAM_LENGTH: f32 = 1162.0;
pub const BEAM_WIDTH: f32 = 18.4;
pub const PYRAMID_FADE: f32 = 2.5;
pub const PYRAMID_OPEN: f32 = 0.292;
pub const PYRAMID_SHOOT_START: f32 = 0.5;
pub const HANDS_LEN: f32 = 3.8;
pub const EYE: (f32, f32) = (0.0, 279.0);
pub const RING_ANIM: f32 = 1.0;
pub const RING_EVENT: f32 = 0.292;
pub const RING_DROP: f32 = 4.0 / 24.0;
pub const RING_HALF: (f32, f32) = (30.2, 77.6);

/// Arranque del avion y margen para descartar proyectiles.
pub const PLANE_START: (f32, f32) = (-500.0, 0.0);
pub const OFFSCREEN: f32 = 200.0;
/// BG_Pillar_Hiero (techo) y BG_Pillar_Brick (suelo) ya dentro: bordes que ve el avion en las columnas.
pub const PILLAR_CEILING: f32 = 339.0;
pub const PILLAR_FLOOR: f32 = -289.0;
