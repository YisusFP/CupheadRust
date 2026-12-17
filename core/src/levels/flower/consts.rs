//! Coordenadas y constantes de scene_level_flower.unity (mundo de Unity: la arena no esta centrada en 0).
pub const GROUND_Y: f32 = -200.0; // Level.Ground = -bounds.bottom
pub const CEILING_Y: f32 = 360.0;
pub const LEFT: f32 = -720.0; // Level.Left = -bounds.left
pub const RIGHT: f32 = 400.0;
pub const HEIGHT: f32 = CEILING_Y - GROUND_Y;
pub const WIDTH: f32 = RIGHT - LEFT;
/// Limites del jugador (mismo margen de 25 que PLAYER_MIN_X/MAX_X respecto a Level.Left/Right).
pub const PLAYER_MIN: f32 = LEFT + 25.0;
pub const PLAYER_MAX: f32 = RIGHT - 25.0;
pub const PLAYER_START: (f32, f32) = (-410.0, GROUND_Y);

pub const FLOWER_POS: (f32, f32) = (358.0, -208.0);
pub const TOP_SPAWN: (f32, f32) = (237.0, 178.0);
// TopProjectileSpawnPoint at launchPollen (spit_start, t=0.375).
pub const POLLEN_SPAWN: (f32, f32) = (FLOWER_POS.0 - 17.0, FLOWER_POS.1 + 293.0);
pub const BOTTOM_SPAWN: (f32, f32) = (237.0, -72.0);
pub const ATTACK_POINT: (f32, f32) = (409.0, 199.0);
// objetos hijos de FlowerMan (mundo): receptor extra y regiones de dano (manos, pies, enredadera principal)
pub const ADR_POS: (f32, f32) = (411.0, 188.0);
pub const LHAND_POS: (f32, f32) = (76.0, 386.0);
pub const RHAND_POS: (f32, f32) = (331.0, -221.0);
pub const LFOOT_POS: (f32, f32) = (390.0, -237.0);
pub const RFOOT_POS: (f32, f32) = (328.0, -220.0);
pub const VINE_POS: (f32, f32) = (247.0, -204.0);

// camara Relative: Left = -bounds.left + 640, Right = bounds.right - 640 (camera.bounds 720 / 670)
pub const CAM_MIN: f32 = -80.0;
pub const CAM_MAX: f32 = 30.0;
pub const CAM_START: f32 = -51.8;

// plataformas (FlowerLevelPlatform): x de B, C, A; estados iniciales segun la escena (B Down, C Up, A Down)
pub const PLAT_X: [f32; 3] = [-530.0, -265.0, 0.0];
pub const PLAT_START_DOWN: [bool; 3] = [true, false, true];
pub const PLAT_Y_UP: f32 = 0.0;
pub const PLAT_Y_DOWN: f32 = PLAT_Y_UP - 30.0;
pub const PLAT_Y_FALL: f32 = PLAT_Y_UP - 35.0;
pub const PLAT_TIME: f32 = 3.0;
pub const PLAT_FALL_TIME: f32 = 0.13;
pub const PLAT_BOUNCE_TIME: f32 = 0.12;
pub const PLAT_HALF_W: f32 = 70.0;
/// cara superior respecto a la posicion de la plataforma (offset 4.6125 + media altura 10)
pub const PLAT_TOP: f32 = 14.6125;
/// Cara superior por plataforma (orden PLAT_X: B, C, A): BoxCollider2D 140x20 con offset y propio
/// en scene_level_flower.unity (B 4.9525, C 4.6125, A 5.0625; las trazas de Steam dan los decimales que el YAML redondea) -> offset + 10.
pub const PLAT_TOPS: [f32; 3] = [14.9525, 14.6125, 15.0625];
/// Alto del BoxCollider2D (140x20): LevelPlayerMotor.HandleRaycasts aterriza con los pies hasta 20 bajo la cara superior.
pub const PLAT_BOX_H: f32 = 20.0;

// manos de enredadera (Flower_VineHandFront): x de las 3 plataformas y altura de aparicion
pub const VINE_X: [f32; 3] = [-526.0, -263.0, 3.0];
pub const VINE_Y: f32 = -270.0;

pub const FIXED_DT: f32 = 1.0 / 60.0;
