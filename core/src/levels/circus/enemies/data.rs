//! Datos de escena (scene_level_platforming_2_1F), prefabs y Resources/enemydatabase/data_enemies.asset.

/// PlatformingLevelPathMovementEnemy en PingPong: posicion de escena y path de dos puntos.
#[derive(Clone, Copy)]
pub struct PathDef {
    pub x: f32,
    pub y: f32,
    pub p0: (f32, f32),
    pub p1: (f32, f32),
    pub r: f32,
}

/// CircusPlatformingLevelBell: Spiker (11), (30) y (29), por x. `r` = CircleCollider2D.
pub const BELLS: [PathDef; 3] = [
    PathDef { x: 9979.0, y: 229.0, p0: (0.0, -199.0), p1: (0.0, 76.0), r: 28.0 },
    PathDef { x: 16740.0, y: 217.0, p0: (0.0, -199.0), p1: (0.0, 76.0), r: 45.1 },
    PathDef { x: 18500.0, y: 217.0, p0: (0.0, -199.0), p1: (0.0, 76.0), r: 45.1 },
];
/// EnemyProperties "Spiker".MoveSpeed y Bell.coolDown.
pub const BELL_SPEED: f32 = 500.0;
pub const BELL_COOLDOWN: f32 = 0.4;

/// CircusPlatformingLevelBallRunner: BallRunner, (1), (4) y (3), por x.
pub const RUNNERS: [PathDef; 4] = [
    PathDef { x: 8275.0, y: 45.0, p0: (-227.0, 0.0), p1: (437.590_82, 0.0), r: 0.0 },
    PathDef { x: 9223.0, y: 47.0, p0: (-208.382_81, 0.0), p1: (559.0, 0.0), r: 0.0 },
    PathDef { x: 17027.0, y: 46.0, p0: (-78.0, -3.0), p1: (327.410_16, 1.0), r: 0.0 },
    PathDef { x: 17927.0, y: 47.0, p0: (-258.462_9, 0.0), p1: (377.0, 0.0), r: 0.0 },
];
pub const RUNNER_SPEED: f32 = 400.0;
pub const RUNNER_HP: f32 = 4.0;
/// BoxCollider2D del corredor (centro relativo y semiejes).
pub const RUNNER_BOX: (f32, f32, f32, f32) = (-0.5, 20.0, 25.0, 70.0);
/// CircusPlatformingLevelBallRunnerBall: velocidad y CircleCollider2D.
pub const BALL_SPEED: f32 = 705.0;
pub const BALL: (f32, f32, f32) = (-3.46, -105.18, 53.0);

/// CircusPlatformingLevelMagician: startPos.x, endPos.x y puntos de spawnPointHolder.
pub struct MagicianDef {
    pub start: f32,
    pub end: f32,
    pub points: &'static [(f32, f32)],
}
pub const MAGICIANS: [MagicianDef; 4] = [
    MagicianDef { start: -166.0, end: 1803.0, points: &[(697.0, 334.0), (916.0, 451.0), (1135.0, 333.0)] },
    MagicianDef { start: 6543.0, end: 8274.0, points: &[(7155.0, 431.0), (7475.0, 431.0)] },
    MagicianDef { start: 15001.0, end: 15939.0, points: &[(15530.0, 396.042_05)] },
    MagicianDef { start: 16997.0, end: 18689.0, points: &[(17977.0, 435.042_05), (18169.0, 435.042_05)] },
];
pub const MAGICIAN_HP: f32 = 16.0;
pub const MAGICIAN_COL: (f32, f32, f32) = (-7.753_7, 34.460_426, 114.399_77);
pub const MAGICIAN_DELAY: (f32, f32) = (1.0, 1.4);
pub const MAGICIAN_BULLET_SPEED: f32 = 500.0;

/// CircusPlatformingLevelPoleHandler: poleRoot.
pub const POLES: [(f32, f32); 2] = [(12611.0, -35.0), (14043.0, -34.0)];
pub const POLE_BOTS: usize = 10;
pub const POLE_HP: f32 = 11.0;
/// BoxCollider2D del prefab PoleBot (centro relativo y semiejes).
pub const POLE_BOX: (f32, f32, f32, f32) = (5.544_433_6, 1.662_017_8, 51.763_916, 60.248_352);
/// Separacion entre munecos: size.y * 1.38.
pub const POLE_STEP: f32 = 120.496_704 * 1.38;

/// CircusPlatformingLevelDunkPlatform: centro del blanco (BoxCollider2D trigger), en el orden de DUNK_COLS.
pub const DUNKS: [(f32, f32); 12] = [
    (11180.0 + TARGET.0, -116.0 + TARGET.1),
    (11562.0 + TARGET.0, -352.0 + TARGET.1),
    (11894.0 + TARGET.0, -116.0 + TARGET.1),
    (12188.0 + TARGET.0, 116.0 + TARGET.1),
    (12347.0 + TARGET.0, -342.0 + TARGET.1),
    (12929.0 + TARGET.0, -116.0 + TARGET.1),
    (13315.0 + TARGET.0, 116.0 + TARGET.1),
    (13391.0 + TARGET.0, -352.0 + TARGET.1),
    (13789.0 + TARGET.0, -116.0 + TARGET.1),
    (14374.0 + TARGET.0, 116.0 + TARGET.1),
    (14457.0 + TARGET.0, -352.0 + TARGET.1),
    (14744.0 + TARGET.0, -116.0 + TARGET.1),
];
const TARGET: (f32, f32) = (-83.006_226, 377.899_08);
pub const TARGET_HALF: (f32, f32) = (32.535_828, 53.246_674);

/// PretzelNew/Entity: mover del que cuelga (Platform_Floating_A1, S1, T1 y A2) y posicion relativa a el.
pub const PRETZELS: [(usize, f32, f32); 4] = [(10, 5.0, 264.0), (3, 5.0, 271.0), (7, 5.0, 264.0), (2, 5.0, 264.0)];
pub const PRETZEL_HP: f32 = 50.0;
