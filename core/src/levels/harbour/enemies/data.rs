// GENERADO por tools/gen_harbour_enemies.py desde scene_level_platforming_3_1F.unity. No editar a mano.
use super::types::*;

/// HarbourPlatformingLevelBarnacle: transform.position.
pub const BARNACLES: [(f32, f32); 5] = [
    (1822.0, 47.0),
    (3442.0, 197.2),
    (5495.027, -549.0),
    (13846.0, -924.0),
    (16745.299, -877.0),
];
/// HarbourPlatformingLevelUrchin: transform.position y Type (0 = A, 1 = B).
pub const URCHINS: [(f32, f32, u8); 7] = [
    (4273.0, -244.0, 0),
    (4911.0, -426.0, 1),
    (6086.0, -800.0, 0),
    (7740.0, -1023.0, 1),
    (9520.0, -1023.0, 0),
    (11927.745, -926.0, 0),
    (18701.0, -860.2, 0),
];
/// HarbourPlatformingLevelCrab: transform.position.
pub const CRABS: [(f32, f32); 3] = [
    (7000.0, -1100.0),
    (8700.0, -1100.0),
    (10400.0, -1100.0),
];
/// HarbourPlatformingLevelFishSpawner.
pub const FISH_SPAWNERS: [FishSpawnerDef; 2] = [
    FishSpawnerDef { start: (446.0, -426.54, 546.0, 694.54), stop: (6246.0, -1366.0, 6346.0, 1634.0), delays: &[1.5, 1.5, 2.0, 2.75], ys: &[-50.0, 100.0, -100.0, 0.0, 50.0, -100.0, 0.0, -100.0, 150.0], left: &[false, false, false, true, false, false, false, false, true], types: &[(2, false), (0, true), (2, false), (3, true), (0, false), (2, false), (0, false)] },
    FishSpawnerDef { start: (6345.2, -1243.0, 6445.2, 157.0), stop: (10793.0, -1243.0, 10893.0, 157.0), delays: &[3.0, 3.5, 4.0, 3.5], ys: &[150.0, 0.0, 100.0, -50.0, 150.0, -100.0], left: &[false, false, false, false, true, false, false, false, false, false, true], types: &[(3, true), (0, false), (2, false), (3, true), (0, true), (2, false)] },
];
/// HarbourPlatformingLevelKrillSpawner.
pub const KRILL_SPAWNER: KrillSpawnerDef = KrillSpawnerDef { start: (23113.0, -1477.0, 23213.0, -477.0), stop: (29013.0, -1477.0, 29113.0, -477.0), delays: &[0.7, 0.6, 0.8, 1.5, 0.6, 0.6, 0.7, 1.4, 0.6, 0.7, 0.6, 0.5, 1.5], xs: &[570.0, 670.0, 905.0, 590.0, 690.0, 760.0, 925.0, 800.0, 640.0, 720.0, 890.0, 500.0, 570.0, 640.0, 925.0, 550.0, 770.0], types: &[(0, 1), (3, 0), (2, 1), (3, 0), (2, 1), (0, 0), (2, 1), (3, 0), (2, 1)] };
/// HarbourPlatformingLevelStarfishSpawner (loopSize 70 en todos).
pub const STAR_SPAWNERS: [StarSpawnerDef; 6] = [
    StarSpawnerDef { x: 11929.0, y: -1450.0, initial: (1.0, 2.0), delay: (3.5, 4.5), speeds: &[1.0, 1.5, 2.0, 1.5], types: &[1, 2, 3, 0, 3, 2, 1, 3, 0], rise: (135.0, 200.0), range: 500.0 },
    StarSpawnerDef { x: 12809.0, y: -1450.0, initial: (1.0, 2.0), delay: (4.5, 5.5), speeds: &[1.5, 2.0, 2.5], types: &[2, 0, 3, 1, 2, 3, 0, 1], rise: (135.0, 180.0), range: 100.0 },
    StarSpawnerDef { x: 13647.0, y: -1450.0, initial: (0.1, 0.3), delay: (5.0, 7.0), speeds: &[1.0, 1.0, 1.5], types: &[1, 3, 0, 2, 3, 0, 3, 1, 2], rise: (100.0, 180.0), range: 100.0 },
    StarSpawnerDef { x: 14388.0, y: -1450.0, initial: (0.8, 1.4), delay: (6.0, 7.0), speeds: &[1.0, 1.0, 1.5], types: &[1, 0, 2, 3, 0, 3, 1, 2], rise: (140.0, 200.0), range: 225.0 },
    StarSpawnerDef { x: 15808.0, y: -1450.0, initial: (0.1, 0.2), delay: (4.0, 4.7), speeds: &[1.0], types: &[0], rise: (290.0, 320.0), range: 40.0 },
    StarSpawnerDef { x: 19470.0, y: -1450.0, initial: (0.2, 0.5), delay: (5.0, 6.5), speeds: &[1.5, 2.0, 2.5, 2.0], types: &[1, 2, 3, 2, 1], rise: (140.0, 210.0), range: 50.0 },
];
/// HarbourPlatformingLevelBuoy: transform.position.
pub const BUOYS: [(f32, f32); 3] = [
    (13205.0, -1113.0),
    (16090.0, -1088.0),
    (20903.0, -1184.0),
];
/// HarbourPlatformingLevelIceberg: posicion y PolygonCollider2D (local).
pub const ICEBERGS: [Iceberg; 4] = [
    Iceberg { x: 23583.0, y: -1334.0, poly: &[(-213.6777, 140.3796), (-150.4609, 204.2849), (-104.0059, 317.2648), (-43.1211, 310.8594), (56.2383, 94.0906), (110.0547, 33.1904), (207.9141, -269.6428), (-281.4785, -259.2432)] },
    Iceberg { x: 25063.0, y: -1138.0, poly: &[(-175.3535, 32.0652), (-12.5176, 135.0534), (142.7402, 68.3349), (289.5176, -157.1331), (332.8906, -308.0229), (-343.0801, -301.7129)] },
    Iceberg { x: 26727.0, y: -1160.0, poly: &[(-238.1699, -189.5937), (-246.9512, -144.5627), (-197.0644, -98.8007), (-220.8496, -71.6448), (-195.3769, -18.1506), (-180.2988, 76.29), (-92.4023, 75.6082), (-10.7188, 147.5433), (270.5742, -264.2215), (-287.0059, -292.309)] },
    Iceberg { x: 28327.156, y: -1232.0, poly: &[(-175.3535, 32.0652), (-12.5176, 135.0534), (142.7402, 68.3349), (289.5176, -157.1331), (332.8906, -308.0229), (-343.0801, -301.7129)] },
];
/// HarbourPlatformingLevelLobster: transform, onTrigger/offTrigger y leftBoundary/rightBoundary (x).
pub const LOBSTER: (f32, f32) = (11724.48, -1744.04);
pub const LOBSTER_ON_X: f32 = 11929.15;
pub const LOBSTER_OFF_X: f32 = 16911.07;
pub const LOBSTER_LEFT_X: f32 = 11207.47;
pub const LOBSTER_RIGHT_X: f32 = 17372.79;
/// HarbourPlatformingLevelClam: transform, offTrigger (x) y ProjectileRoot relativo.
pub const CLAM: (f32, f32) = (22111.0, -1479.5055);
pub const CLAM_OFF_X: f32 = 31811.0;
pub const CLAM_ROOT: (f32, f32) = (19.4617, -29.9227);
/// HarbourPlatformingLevelOctopus: transform, endPosition (x) y projectileRoot relativo.
pub const OCTOPUS: (f32, f32) = (22875.7651, -1259.0);
pub const OCTOPUS_END_X: f32 = 29288.0;
pub const OCTOPUS_ROOT: (f32, f32) = (80.04, -121.44);
