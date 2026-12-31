//! Posiciones, cajas y duraciones de scene_level_flying_genie.unity, sus prefabs y sus clips.

/// Genie (cofre y alfombra) y puntos hijos.
pub const GENIE: (f32, f32) = (218.0, -82.0);
pub const TREASURE_ROOT: (f32, f32) = (131.2, -197.0);
pub const SKULL_ROOT: (f32, f32) = (445.0, 104.0);
/// Cajas (desplazamiento x, y, semiancho, semialto) segun la curva del clip de cada estado.
pub const BOX_CHEST: (f32, f32, f32, f32) = (210.0, 50.0, 105.0, 170.0);
/// 213639 f4138: la cabeza dando vueltas, y f4259: el globo de la transformacion.
pub const BOX_HEADROLL: (f32, f32, f32, f32) = (200.0, 55.0, 100.0, 200.0);
pub const BOX_MORPH: (f32, f32, f32, f32) = (0.0, 140.0, 75.0, 225.0);
pub const BOX_MARIONETTE: (f32, f32, f32, f32) = (51.3, 117.5, 75.0, 175.0);
/// Steam 213639/213900/214623 (654 muestras): [520, -80, 175, 300] desde GIANT_ROOT (330, 0).
pub const BOX_GIANT: (f32, f32, f32, f32) = (190.0, -80.0, 175.0, 300.0);
/// Duraciones (s) de los clips que las corrutinas esperan.
/// Steam: `chest_intro` empieza en el cuadro 109 con `introHesitate` = 1 s; este es el resto (clips de entrada).
pub const INTRO_LEN: f32 = 109.0 / 60.0 - 1.0;
pub const CHEST_INTRO: f32 = 1.542;
pub const CHEST_OUTRO: f32 = 1.333;
/// Vuelta de `genie_chest_idle`.
pub const CHEST_LOOP: f32 = 0.5;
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
/// (radio, desfase x, desfase y) del CircleCollider2D que pone el clip de cada `Variation`; el desfase gira con la
/// joya: jarron, dos copas, tres anillos, gema azul, verde, amarilla y la rosa.
pub const GEM_SHAPES: [(f32, f32, f32); 10] = [
    (41.3, 4.5, 2.3),
    (32.3, 0.0, 2.3),
    (33.6, 0.0, 1.8),
    (18.9, -2.3, 0.0),
    (22.7, 10.0, 0.0),
    (16.9, 1.4, 1.8),
    (20.9, -1.4, 1.4),
    (20.9, -1.4, 1.4),
    (20.9, -1.4, 1.4),
    (20.9, -1.4, 1.4),
];
pub const GEM_PINK: u8 = 9;
pub const SPHINX_HALF: (f32, f32) = (41.5, 79.7);
pub const HALF_HALF: (f32, f32) = (22.5, 80.0);
pub const SPLIT_DELAY: f32 = 1.0;
pub const SPLIT_EVENT: f32 = 14.0 / 60.0;
/// El disparador `Split` espera a que acabe la vuelta del clip de la esfinge (40 cuadros).
pub const SPHINX_LOOP: f32 = 40.0 / 60.0;
pub const MINI_FIRST: f32 = 0.1;
pub const MINI_SPEED: f32 = 200.0;
/// HomingProjectile: cada cuadro gira `homingRotation * dt` de lo que le falta (Slerp), no un angulo fijo.
pub const MINI_TURN_RATE: f32 = 2.4;
pub const MINI_R: f32 = 25.0;

/// Obelisk: 5 bloques de sprite de 245 px de alto, separados `alto / 1.95`.
pub const COLUMN_START_X: f32 = 1340.0;
pub const COLUMN_END_X: f32 = -840.0;
pub const BLOCK_STEP: f32 = 245.0 / 1.95;
pub const BLOCK_HALF: (f32, f32) = (93.0, 57.5);
/// Desde que acaba Chest_Outro hasta la primera columna (222 cuadros: reposo, meditacion y aparicion).
pub const MEDITATE_LEN: f32 = 222.0 / 60.0 - CHEST_OUTRO;
/// Las columnas salen cada 179-180 cuadros con `obeliskAppearDelay` = 2.95 s.
pub const COLUMN_LAG: f32 = 2.0 / 60.0;
pub const BALL_R: f32 = 27.0;
/// Centro del rebotador en el rebote (collider de techo/suelo menos el radio).
pub const BALL_CEILING: f32 = 278.0;
pub const BALL_GROUND: f32 = -233.0;
/// Pared derecha y punto de salida, relativos a la columna.
pub const BALL_RIGHT: f32 = -141.0;
pub const BALL_START_X: f32 = -396.0;

/// Genie_Tomb y su goop.
pub const COFFIN_START: (f32, f32) = (327.0, 704.0);
pub const COFFIN_FLOOR: f32 = -42.4;
pub const COFFIN_FALL: f32 = 800.0;
pub const COFFIN_LEAVE_X: f32 = 1140.0;
pub const COFFIN_LEAVE_SPEED: f32 = 200.0;
/// Del sarcofago en el suelo a `goop_intro` (139 cuadros).
pub const COFFIN_OPEN: f32 = 139.0 / 60.0;
/// Muerte del goop hasta que el sarcofago se mueve: 0.5 + esto = 102 cuadros.
pub const COFFIN_CLOSE: f32 = 1.2;
pub const GOOP_INTRO: f32 = 85.0 / 60.0;
/// Primera momia tras `goop_intro` y margen que suma cada espera del corazon.
pub const MUMMY_FIRST: f32 = 86.0 / 60.0;
pub const HEART_LAG: f32 = 0.4;
pub const TOMB_BOX: (f32, f32, f32, f32) = (62.6, 50.6, 94.0, 355.0);
pub const GOOP_X: f32 = -83.0;
pub const GOOP_START_Y: f32 = -17.0;
pub const GOOP_RANGE: (f32, f32) = (-220.0, 103.5);
#[allow(dead_code)]
pub const GOOP_BOX: (f32, f32, f32, f32) = (174.5, 36.9, 167.0, 48.5);
pub const HEART_TOP: (f32, f32) = (-83.0, 117.0);
pub const HEART_BOTTOM: (f32, f32) = (-87.0, -32.0);
pub const HEART_ANIM: f32 = 1.458;
pub const HEART_EVENT: f32 = 0.625;
pub const HEART_R: f32 = 20.0;
pub const MUMMY_DX: f32 = 200.0;
/// Collider de la momia: (desfase x, y, semiancho, semialto).
pub const MUMMY_BOX: (f32, f32, f32, f32) = (13.1, -2.1, 60.6, 38.3);
/// classic_bounce_cr: (px por cuadro, rad/s); el desvio va en la normal que saca CalculateSin.
pub const MUMMY_WAVE: (f32, f32) = (2.0, 10.0);
/// 1 de cada N sale rosa; 0 = ninguna, como en Steam.
pub const MUMMY_PINK_EVERY: u16 = 0;

/// Transformacion, marioneta y sombrero.
/// Genie_Meditate_Headroll_Start: 6 cuadros antes del bucle (el escaneo).
pub const HEADROLL_LEN: f32 = 0.1;
/// 213639 f4248: `morphRoot`; desde ahi se miden las cajas y la boca de la marioneta.
pub const MORPH_POS: (f32, f32) = (382.0, -100.0);
pub const SCAN_TIME: f32 = 1.0;
pub const MORPH_SNAP: f32 = 0.792;
pub const HAT_AT: f32 = 1.0;
pub const MORPH_LEN: f32 = 3.833;
pub const MARIONETTE_INTRO: f32 = 0.958;
pub const ATTACK_START: f32 = 0.917;
pub const SHOOT_ROOT: (f32, f32) = (-232.0, 193.0);
/// Vuelta del clip de reposo de la marioneta: el ataque solo arranca al cerrar una.
pub const MARIONETTE_LOOP: f32 = 80.0 / 60.0;
/// Balas grandes (ShotProjectile) y las del titere pequeño (PuppetProjectile).
pub const SHOT_R: f32 = 24.0;
pub const PUPPET_R: f32 = 17.4;
/// GeminiProjectile: caja, cadencia y vida (hacia abajo 165 px, hacia arriba 136 px).
pub const SPREAD_HALF: (f32, f32) = (10.5, 34.3);
pub const SPREAD_EVERY: f32 = 8.0 / 60.0;
pub const SPREAD_LIFE_DOWN: f32 = 17.0 / 60.0;
pub const SPREAD_LIFE_UP: f32 = 14.0 / 60.0;
pub const HAT_START_Y: f32 = 820.0;
pub const HAT_R: f32 = 58.0;
pub const HAT_MOUTH: f32 = 32.0;
pub const CHILD_R: f32 = 12.0;

/// Ruta secreta.
/// Genie_Morph_Puppet antes de que el titere suba.
pub const MORPH_PUPPET: f32 = 0.25;
pub const PUPPET_RISE: f32 = 1.7;
pub const TINY_OFFSET: (f32, f32) = (-53.3, -842.6);
pub const PUPPET_TOP: f32 = 1071.0;
pub const TINY_BOX: (f32, f32, f32, f32) = (0.0, -145.0, 25.0, 40.0);
pub const PYRAMID_PIVOT: (f32, f32) = (-232.0, 2.0);
pub const TINY_INTRO: f32 = 0.917;
pub const TINY_WARNING: f32 = 1.208;
pub const TINY_EVENT: f32 = 0.167;
/// Entre disparos pasan 62-66 cuadros: `shootDelay` mas esto.
pub const TINY_LAG: f32 = 3.5 / 60.0;
/// Donde se detiene, respecto a PYRAMID_PIVOT.
pub const TINY_STOP: (f32, f32) = (4.8, 146.5);
/// `bounce_marionette_cr`: al soltarse rebota 100 px hacia arriba en 0.5 s.
pub const TINY_BOUNCE: (f32, f32) = (100.0, 0.5);
/// `dead_move_cr`: se hunde 50 px y sale por arriba, medio segundo cada cosa.
pub const TINY_SINK: f32 = 50.0;
pub const TINY_EXIT_Y: f32 = 660.0;
pub const TINY_EXIT_LEG: f32 = 0.5;
/// Boca respecto al titere en cada una de las 8 direcciones (0 = derecha, +45 grados).
pub const TINY_MUZZLE: [(f32, f32); 8] = [
    (72.3, -139.1),
    (49.3, -90.1),
    (-3.7, -70.1),
    (-49.3, -90.1),
    (-72.3, -139.1),
    (-44.3, -188.1),
    (-1.7, -203.1),
    (44.3, -188.1),
];

/// Djimmi gigante.
pub const GIANT_ROOT: (f32, f32) = (330.0, 0.0);
/// 213639: el primer cuadro visible esta en x = 809.7, un paso despues de salir.
pub const GIANT_OFF_X: f32 = 818.0;
pub const PULL_SPEED: f32 = 700.0;
pub const PULL_TOP: f32 = 960.0;
/// Pyramid.prefab: PolygonCollider2D triangular (0,100), (80,-45), (-80,-45) con offset (1.69,-28.37):
/// (offset_x, y_base, y_punta, semiancho_base).
pub const PYRAMID_TRI: (f32, f32, f32, f32) = (1.69, -73.37, 71.63, 80.0);
/// Pyramid.prefab: caja ajustada al cuerpo triangular (sin esquinas vacias arriba).
pub const PYRAMID_BOX: (f32, f32, f32, f32) = (1.7, -14.0, 58.0, 56.0);
pub const BEAM_ARMS: [(f32, f32, f32); 4] =
    [(9.0, -38.0, 90.0), (-1.0, 0.0, 270.0), (-17.0, -28.0, 0.0), (13.0, -22.0, 180.0)];
pub const BEAM_LENGTH: f32 = 1162.0;
pub const BEAM_WIDTH: f32 = 18.4;
pub const PYRAMID_FADE: f32 = 2.5;
pub const PYRAMID_OPEN: f32 = 0.292;
pub const PYRAMID_SHOOT_START: f32 = 0.5;
/// `pyramid_open_end`.
pub const PYRAMID_CLOSE: f32 = 10.0 / 24.0;
pub const HANDS_LEN: f32 = 3.8;
pub const EYE: (f32, f32) = (0.0, 279.0);
/// Vuelta de `genie_giant_idle`.
pub const GIANT_LOOP: f32 = 1.0;
pub const RING_ANIM: f32 = 1.0;
pub const RING_EVENT: f32 = 0.292;
/// Cada piedra que deja se borra en 20 pasos de un cuadro de clip.
pub const RING_FADE: f32 = 20.0 / 24.0;
/// El ojo deja una piedra quieta cada 13.8 cuadros.
pub const RING_DROP: f32 = 13.8 / 60.0;
pub const RING_HALF: (f32, f32) = (30.2, 77.6);

/// Arranque del avion y margen para descartar proyectiles.
pub const PLANE_START: (f32, f32) = (-500.0, 0.0);
pub const OFFSCREEN: f32 = 200.0;
/// Borde de los colliders de BG_Pillar_Hiero (techo) y BG_Pillar_Brick (suelo) respecto a su `transform`.
pub const HIERO_EDGE: f32 = -0.7;
pub const BRICK_EDGE: f32 = 31.0;
