#pragma once
#include "atlas_types.h"
// tools/pack_djimmi_atlas.py
namespace djimmi_art {
constexpr int pages = 53;
enum Clip { PuffA, PuffB, PuffC, ShrinkFx, Magnet, MagnetZap, MagnetPop, MagnetTrailA, MagnetTrailB, MagnetTrailC, MagnetTrailD, MagnetTrailE, MagnetTrailF, Bomb, Blast, BlastDust, GrowFx, HitDust, HitSpark, ParrySpark, Space1, Space2, Space3, Carpet, WaitBody, AppearBody, AppearEndBody, IdleBody, ChestInBody, ChestInBox, ChestInLid, ChestIdleBody, ChestBox, ChestLid, SkullBody, ChestOutBody, ChestOutBox, ChestOutUnder, MeditateBody, Puff, PuffLoop, AppearEndTop, SwordBoil, SwordBoilPink, SwordSpin, SwordSpinPink, SwordAttack, SwordAttackPink, SwordFx, SwordFxPink, Gems, GobletA, GobletB, RingA, RingB, RingC, Blue, Green, Yellow, Rose, Sphinx, SphinxSplit, SphinxFx, SplitLeft, SplitRight, HalfLeft, HalfRight, Cat, CatPink, SkullIn, SkullInFlames, Skull, SkullFlames, BlockA, BlockDarkA, BlockB, BlockDarkB, BlockC, BlockDarkC, BlockD, BlockDarkD, BlockE, BlockDarkE, HeadPop, Saw, SawDark, BaseA, BaseDarkA, BaseB, BaseDarkB, TombIn, TombInUnder, TombOpen, TombClose, TombCry, TombHole, GoopIn, Goop, GoopAttack, GoopStars, GoopDeath, EyeTop, EyeBottom, Classic, ClassicPurple, Chomper, ChomperPurple, Grabby, GrabbyPurple, MummyPop, ConfettiA1, ConfettiA1Purple, ConfettiA2, ConfettiA2Purple, ConfettiB1, ConfettiB1Purple, ConfettiB2, ConfettiB2Purple, ConfettiC1, ConfettiC1Purple, ConfettiC2, ConfettiC2Purple, HeadTurnBody, HeadRollBody, Spiral, MorphBody, MorphTop, MorphUnder, PuppetInBody, PuppetIdleBody, AimInBody, AimBody, AimOutBody, PuppetDeathBody, Spark, HatIdle, HatIn, HatAttack, HatFx, HatBoil, HatOut, Ghost, GhostPink, Stream, StreamTail, ChildA, ChildB, ChildC, ChildFx, HandPuppetBody, HandPuppetLoopBody, StringA, StringB, Dino, Robot, Rock, TinyIn, TinyDance, TinyWarnUp, TinyWarnUpSmokeA, TinyWarnUpSmokeB, TinyWarnDown, TinyWarnDownSmokeA, TinyWarnDownSmokeB, TinyBoil, TinyString, TinyDeath, TinyDead, TinyAim0, TinyAim1, TinyAim2, TinyAim3, TinyAim4, TinyShoot0, TinyShoot1, TinyShoot2, TinyShoot3, TinyShoot4, TinyShootHead0, TinyShootHead1, TinyShootHead2, TinyShootHead3, TinyShootHead4, TinyTurn0, TinyTurn1, TinyTurn2, TinyTurn3, TinyShot, TinyShotPink, TinyShotFx, SparkBlueA, SparkBlueB, SparkRedA, SparkRedB, GiantInBody, GiantSettleBody, GiantIdleBody, GiantAttackBody, GiantDeathBody, GiantPuff, HandBack, HandFront, PyramidIdle, PyramidOpen, PyramidWarn, PyramidShootIn, PyramidShoot, PyramidEnd, StoneIn, Stone, StoneInPink, StonePink, Laser };
static constexpr SpriteAnimDef clips[] = {
    {0, 7, 24.00000f, true}, // PuffA
    {7, 7, 24.00000f, true}, // PuffB
    {14, 7, 24.00000f, true}, // PuffC
    {21, 4, 24.00000f, true}, // ShrinkFx
    {25, 20, 24.00000f, true}, // Magnet
    {45, 20, 24.00000f, true}, // MagnetZap
    {65, 17, 24.00000f, true}, // MagnetPop
    {82, 19, 24.00000f, false}, // MagnetTrailA
    {101, 17, 24.00000f, false}, // MagnetTrailB
    {118, 19, 24.00000f, false}, // MagnetTrailC
    {137, 14, 24.00000f, false}, // MagnetTrailD
    {151, 17, 24.00000f, false}, // MagnetTrailE
    {168, 16, 24.00000f, false}, // MagnetTrailF
    {184, 7, 24.00000f, true}, // Bomb
    {191, 14, 24.00000f, true}, // Blast
    {205, 14, 24.00000f, true}, // BlastDust
    {219, 4, 24.00000f, true}, // GrowFx
    {223, 11, 24.00000f, true}, // HitDust
    {234, 9, 24.00000f, true}, // HitSpark
    {243, 9, 24.00000f, true}, // ParrySpark
    {252, 1, 12.00000f, true}, // Space1
    {253, 1, 12.00000f, true}, // Space2
    {254, 1, 12.00000f, true}, // Space3
    {255, 16, 24.00000f, true}, // Carpet
    {271, 1, 24.00000f, true}, // WaitBody
    {272, 30, 24.00000f, false}, // AppearBody
    {302, 34, 24.00000f, false}, // AppearEndBody
    {336, 32, 24.00000f, true}, // IdleBody
    {368, 37, 24.00000f, false}, // ChestInBody
    {405, 37, 24.00000f, false}, // ChestInBox
    {442, 37, 24.00000f, false}, // ChestInLid
    {479, 12, 24.00000f, true}, // ChestIdleBody
    {491, 11, 24.00000f, true}, // ChestBox
    {502, 11, 24.00000f, true}, // ChestLid
    {513, 52, 24.00000f, false}, // SkullBody
    {565, 32, 24.00000f, false}, // ChestOutBody
    {597, 32, 24.00000f, false}, // ChestOutBox
    {629, 32, 24.00000f, false}, // ChestOutUnder
    {661, 26, 24.00000f, false}, // MeditateBody
    {687, 14, 24.00000f, true}, // Puff
    {701, 8, 24.00000f, true}, // PuffLoop
    {709, 34, 24.00000f, false}, // AppearEndTop
    {743, 3, 12.00000f, true}, // SwordBoil
    {746, 3, 12.00000f, true}, // SwordBoilPink
    {749, 3, 24.00000f, true}, // SwordSpin
    {752, 3, 24.00000f, true}, // SwordSpinPink
    {755, 6, 24.00000f, true}, // SwordAttack
    {761, 4, 24.00000f, true}, // SwordAttackPink
    {765, 9, 24.00000f, false}, // SwordFx
    {774, 9, 24.00000f, false}, // SwordFxPink
    {783, 16, 24.00000f, true}, // Gems
    {799, 16, 24.00000f, true}, // GobletA
    {815, 16, 24.00000f, true}, // GobletB
    {831, 8, 24.00000f, true}, // RingA
    {839, 16, 24.00000f, true}, // RingB
    {855, 17, 24.00000f, true}, // RingC
    {872, 16, 24.00000f, true}, // Blue
    {888, 16, 24.00000f, true}, // Green
    {904, 16, 24.00000f, true}, // Yellow
    {920, 16, 24.00000f, true}, // Rose
    {936, 16, 24.00000f, true}, // Sphinx
    {952, 15, 24.00000f, false}, // SphinxSplit
    {967, 15, 24.00000f, false}, // SphinxFx
    {982, 15, 24.00000f, false}, // SplitLeft
    {997, 15, 24.00000f, false}, // SplitRight
    {1012, 6, 24.00000f, true}, // HalfLeft
    {1018, 6, 24.00000f, true}, // HalfRight
    {1024, 16, 24.00000f, true}, // Cat
    {1040, 16, 24.00000f, true}, // CatPink
    {1056, 7, 24.00000f, true}, // SkullIn
    {1063, 7, 24.00000f, true}, // SkullInFlames
    {1070, 7, 24.00000f, true}, // Skull
    {1077, 7, 24.00000f, true}, // SkullFlames
    {1084, 32, 24.00000f, true}, // BlockA
    {1116, 32, 24.00000f, true}, // BlockDarkA
    {1148, 32, 24.00000f, true}, // BlockB
    {1180, 32, 24.00000f, true}, // BlockDarkB
    {1212, 32, 24.00000f, true}, // BlockC
    {1244, 32, 24.00000f, true}, // BlockDarkC
    {1276, 32, 24.00000f, true}, // BlockD
    {1308, 32, 24.00000f, true}, // BlockDarkD
    {1340, 32, 24.00000f, true}, // BlockE
    {1372, 32, 24.00000f, true}, // BlockDarkE
    {1404, 23, 24.00000f, true}, // HeadPop
    {1427, 5, 24.00000f, true}, // Saw
    {1432, 5, 24.00000f, true}, // SawDark
    {1437, 1, 12.00000f, true}, // BaseA
    {1438, 1, 12.00000f, true}, // BaseDarkA
    {1439, 1, 12.00000f, true}, // BaseB
    {1440, 1, 12.00000f, true}, // BaseDarkB
    {1441, 26, 24.00000f, true}, // TombIn
    {1467, 26, 24.00000f, true}, // TombInUnder
    {1493, 28, 24.00000f, true}, // TombOpen
    {1521, 37, 24.00000f, true}, // TombClose
    {1558, 11, 24.00000f, true}, // TombCry
    {1569, 13, 24.00000f, true}, // TombHole
    {1582, 34, 24.00000f, true}, // GoopIn
    {1616, 16, 24.00000f, true}, // Goop
    {1632, 35, 24.00000f, true}, // GoopAttack
    {1667, 35, 24.00000f, true}, // GoopStars
    {1702, 4, 24.00000f, true}, // GoopDeath
    {1706, 16, 24.00000f, true}, // EyeTop
    {1722, 16, 24.00000f, true}, // EyeBottom
    {1738, 8, 24.00000f, true}, // Classic
    {1746, 8, 24.00000f, true}, // ClassicPurple
    {1754, 8, 24.00000f, true}, // Chomper
    {1762, 8, 24.00000f, true}, // ChomperPurple
    {1770, 16, 24.00000f, true}, // Grabby
    {1786, 16, 24.00000f, true}, // GrabbyPurple
    {1802, 6, 24.00000f, true}, // MummyPop
    {1808, 8, 24.00000f, true}, // ConfettiA1
    {1816, 8, 24.00000f, true}, // ConfettiA1Purple
    {1824, 8, 24.00000f, true}, // ConfettiA2
    {1832, 8, 24.00000f, true}, // ConfettiA2Purple
    {1840, 8, 24.00000f, true}, // ConfettiB1
    {1848, 8, 24.00000f, true}, // ConfettiB1Purple
    {1856, 8, 24.00000f, true}, // ConfettiB2
    {1864, 8, 24.00000f, true}, // ConfettiB2Purple
    {1872, 8, 24.00000f, true}, // ConfettiC1
    {1880, 8, 24.00000f, true}, // ConfettiC1Purple
    {1888, 8, 24.00000f, true}, // ConfettiC2
    {1896, 8, 24.00000f, true}, // ConfettiC2Purple
    {1904, 3, 24.00000f, false}, // HeadTurnBody
    {1907, 24, 24.00000f, true}, // HeadRollBody
    {1931, 24, 24.00000f, true}, // Spiral
    {1955, 92, 24.00000f, false}, // MorphBody
    {2047, 92, 24.00000f, false}, // MorphTop
    {2139, 92, 24.00000f, false}, // MorphUnder
    {2231, 23, 24.00000f, false}, // PuppetInBody
    {2254, 32, 24.00000f, true}, // PuppetIdleBody
    {2286, 22, 24.00000f, true}, // AimInBody
    {2308, 8, 24.00000f, true}, // AimBody
    {2316, 4, 24.00000f, true}, // AimOutBody
    {2320, 16, 24.00000f, true}, // PuppetDeathBody
    {2336, 8, 24.00000f, true}, // Spark
    {2344, 16, 24.00000f, true}, // HatIdle
    {2360, 5, 24.00000f, false}, // HatIn
    {2365, 12, 24.00000f, false}, // HatAttack
    {2377, 12, 24.00000f, false}, // HatFx
    {2389, 2, 12.00000f, true}, // HatBoil
    {2391, 6, 24.00000f, false}, // HatOut
    {2397, 8, 24.00000f, true}, // Ghost
    {2405, 8, 24.00000f, true}, // GhostPink
    {2413, 15, 24.00000f, false}, // Stream
    {2428, 15, 24.00000f, false}, // StreamTail
    {2443, 8, 24.00000f, true}, // ChildA
    {2451, 6, 24.00000f, true}, // ChildB
    {2457, 10, 24.00000f, true}, // ChildC
    {2467, 13, 24.00000f, true}, // ChildFx
    {2480, 6, 24.00000f, true}, // HandPuppetBody
    {2486, 16, 24.00000f, true}, // HandPuppetLoopBody
    {2502, 16, 24.00000f, true}, // StringA
    {2518, 16, 24.00000f, true}, // StringB
    {2534, 16, 24.00000f, true}, // Dino
    {2550, 16, 24.00000f, true}, // Robot
    {2566, 16, 24.00000f, true}, // Rock
    {2582, 22, 24.00000f, false}, // TinyIn
    {2604, 22, 24.00000f, true}, // TinyDance
    {2626, 29, 24.00000f, false}, // TinyWarnUp
    {2655, 29, 24.00000f, false}, // TinyWarnUpSmokeA
    {2684, 29, 24.00000f, false}, // TinyWarnUpSmokeB
    {2713, 29, 24.00000f, false}, // TinyWarnDown
    {2742, 29, 24.00000f, false}, // TinyWarnDownSmokeA
    {2771, 29, 24.00000f, false}, // TinyWarnDownSmokeB
    {2800, 3, 12.00000f, true}, // TinyBoil
    {2803, 17, 24.00000f, false}, // TinyString
    {2820, 24, 24.00000f, true}, // TinyDeath
    {2844, 10, 24.00000f, true}, // TinyDead
    {2854, 3, 12.00000f, true}, // TinyAim0
    {2857, 3, 12.00000f, true}, // TinyAim1
    {2860, 3, 12.00000f, true}, // TinyAim2
    {2863, 3, 12.00000f, true}, // TinyAim3
    {2866, 3, 12.00000f, true}, // TinyAim4
    {2869, 17, 24.00000f, true}, // TinyShoot0
    {2886, 17, 24.00000f, false}, // TinyShoot1
    {2903, 17, 24.00000f, false}, // TinyShoot2
    {2920, 17, 24.00000f, false}, // TinyShoot3
    {2937, 17, 24.00000f, false}, // TinyShoot4
    {2954, 17, 24.00000f, true}, // TinyShootHead0
    {2971, 17, 24.00000f, false}, // TinyShootHead1
    {2988, 17, 24.00000f, false}, // TinyShootHead2
    {3005, 17, 24.00000f, false}, // TinyShootHead3
    {3022, 17, 24.00000f, false}, // TinyShootHead4
    {3039, 3, 24.00000f, false}, // TinyTurn0
    {3042, 3, 24.00000f, false}, // TinyTurn1
    {3045, 3, 24.00000f, false}, // TinyTurn2
    {3048, 3, 24.00000f, false}, // TinyTurn3
    {3051, 7, 30.00000f, true}, // TinyShot
    {3058, 7, 30.00000f, true}, // TinyShotPink
    {3065, 9, 24.00000f, true}, // TinyShotFx
    {3074, 8, 30.00000f, true}, // SparkBlueA
    {3082, 5, 30.00000f, true}, // SparkBlueB
    {3087, 8, 30.00000f, true}, // SparkRedA
    {3095, 5, 30.00000f, true}, // SparkRedB
    {3100, 27, 24.00000f, true}, // GiantInBody
    {3127, 17, 24.00000f, true}, // GiantSettleBody
    {3144, 24, 24.00000f, true}, // GiantIdleBody
    {3168, 24, 24.00000f, true}, // GiantAttackBody
    {3192, 19, 24.00000f, true}, // GiantDeathBody
    {3211, 9, 24.00000f, true}, // GiantPuff
    {3220, 16, 24.00000f, true}, // HandBack
    {3236, 16, 24.00000f, true}, // HandFront
    {3252, 8, 24.00000f, true}, // PyramidIdle
    {3260, 7, 24.00000f, true}, // PyramidOpen
    {3267, 8, 24.00000f, true}, // PyramidWarn
    {3275, 12, 24.00000f, true}, // PyramidShootIn
    {3287, 7, 24.00000f, true}, // PyramidShoot
    {3294, 10, 24.00000f, true}, // PyramidEnd
    {3304, 7, 24.00000f, false}, // StoneIn
    {3311, 16, 24.00000f, true}, // Stone
    {3327, 7, 24.00000f, true}, // StoneInPink
    {3334, 16, 24.00000f, true}, // StonePink
    {3350, 15, 24.00000f, true}, // Laser
};
static constexpr SpriteFrame frames[] = {
    { 0, 929, 1885, 37, 26, -16, -11 }, // schmup_puff_C_0001
    { 0, 1999, 317, 30, 24, -15, -9 }, // schmup_puff_C_0002
    { 0, 1999, 343, 29, 23, -13, -9 }, // schmup_puff_C_0003
    { 0, 1416, 1579, 17, 21, -9, -8 }, // schmup_puff_C_0004
    { 0, 2030, 343, 16, 17, -11, -6 }, // schmup_puff_C_0005
    { 0, 1493, 1000, 8, 8, -8, -1 }, // schmup_puff_C_0006
    { 0, 1431, 1094, 11, 10, -10, -1 }, // schmup_puff_C_0007
    { 0, 2001, 2, 43, 28, -19, -14 }, // schmup_puff_B_0001
    { 0, 2001, 2, 43, 28, -19, -14 }, // schmup_puff_B_0001
    { 0, 1999, 451, 25, 24, -14, -11 }, // schmup_puff_B_0002
    { 0, 1998, 554, 24, 23, -14, -9 }, // schmup_puff_B_0003
    { 0, 1435, 1579, 14, 21, -10, -7 }, // schmup_puff_B_0004
    { 0, 1607, 1623, 7, 15, -9, -3 }, // schmup_puff_B_0005
    { 0, 1467, 2039, 6, 7, -9, 1 }, // schmup_puff_B_0006
    { 0, 505, 1724, 25, 22, -15, -11 }, // schmup_puff_A_0001
    { 0, 2026, 1306, 20, 20, -13, -10 }, // schmup_puff_A_0002
    { 0, 1589, 1623, 16, 16, -13, -9 }, // schmup_puff_A_0003
    { 0, 2008, 2031, 12, 15, -12, -7 }, // schmup_puff_A_0004
    { 0, 2031, 317, 15, 19, -15, -9 }, // schmup_puff_A_0005
    { 0, 1462, 1091, 12, 13, -15, -5 }, // schmup_puff_A_0006
    { 0, 1494, 1059, 7, 8, -14, -2 }, // schmup_puff_A_0007
    { 0, 1085, 110, 329, 63, -174, -37 }, // player_schmup_morph_fx_shrink_0001
    { 0, 1085, 59, 346, 49, -182, -32 }, // player_schmup_morph_fx_shrink_0002
    { 0, 1085, 2, 358, 55, -189, -50 }, // player_schmup_morph_fx_shrink_0003
    { 0, 504, 1885, 362, 23, -189, -17 }, // player_schmup_morph_fx_shrink_0004
    { 0, 1369, 1049, 60, 54, -27, -29 }, // ch_shmup_ex_magnet_0001
    { 0, 1434, 699, 57, 53, -27, -28 }, // ch_shmup_ex_magnet_0002
    { 0, 1374, 699, 58, 50, -28, -27 }, // ch_shmup_ex_magnet_0003
    { 0, 1983, 1056, 60, 47, -27, -27 }, // ch_shmup_ex_magnet_0004
    { 0, 1003, 2006, 58, 36, -28, -21 }, // ch_shmup_ex_magnet_0005
    { 0, 868, 1885, 59, 24, -27, -14 }, // ch_shmup_ex_magnet_0006
    { 0, 1063, 2006, 58, 34, -27, -18 }, // ch_shmup_ex_magnet_0007
    { 0, 1503, 1841, 59, 50, -26, -25 }, // ch_shmup_ex_magnet_0008
    { 0, 1889, 1580, 59, 50, -29, -26 }, // ch_shmup_ex_magnet_0009
    { 0, 1950, 1580, 58, 53, -27, -28 }, // ch_shmup_ex_magnet_0010
    { 0, 1369, 1049, 60, 54, -27, -29 }, // ch_shmup_ex_magnet_0001
    { 0, 1434, 699, 57, 53, -27, -28 }, // ch_shmup_ex_magnet_0002
    { 0, 1374, 699, 58, 50, -28, -27 }, // ch_shmup_ex_magnet_0003
    { 0, 1983, 1056, 60, 47, -27, -27 }, // ch_shmup_ex_magnet_0004
    { 0, 1003, 2006, 58, 36, -28, -21 }, // ch_shmup_ex_magnet_0005
    { 0, 868, 1885, 59, 24, -27, -14 }, // ch_shmup_ex_magnet_0006
    { 0, 1063, 2006, 58, 34, -27, -18 }, // ch_shmup_ex_magnet_0007
    { 0, 1503, 1841, 59, 50, -26, -25 }, // ch_shmup_ex_magnet_0008
    { 0, 1889, 1580, 59, 50, -29, -26 }, // ch_shmup_ex_magnet_0009
    { 0, 1950, 1580, 58, 53, -27, -28 }, // ch_shmup_ex_magnet_0010
    { 0, 1462, 863, 36, 30, -43, -18 }, // shmup_ex_magnet_down_zaps_0001
    { 0, 2008, 2001, 37, 28, -38, -15 }, // shmup_ex_magnet_down_zaps_0002
    { 0, 1123, 2006, 33, 35, -31, -21 }, // shmup_ex_magnet_down_zaps_0003
    { 0, 1462, 932, 35, 33, -26, -22 }, // shmup_ex_magnet_down_zaps_0004
    { 0, 1229, 2006, 34, 33, -22, -22 }, // shmup_ex_magnet_down_zaps_0005
    { 0, 1288, 1841, 34, 42, -16, -25 }, // shmup_ex_magnet_down_zaps_0006
    { 0, 1324, 1841, 34, 42, -12, -23 }, // shmup_ex_magnet_down_zaps_0007
    { 0, 2000, 159, 32, 27, -5, -13 }, // shmup_ex_magnet_down_zaps_0008
    { 0, 1393, 1841, 32, 29, -1, -12 }, // shmup_ex_magnet_down_zaps_0009
    { 0, 2000, 220, 31, 28, 6, -15 }, // shmup_ex_magnet_down_zaps_0010
    { 0, 1999, 286, 31, 29, 9, -13 }, // shmup_ex_magnet_down_zaps_0011
    { 0, 2001, 32, 41, 33, -49, -18 }, // shmup_ex_magnet_down_zaps_0012
    { 0, 2008, 1891, 37, 38, -39, -23 }, // shmup_ex_magnet_down_zaps_0013
    { 0, 1569, 1579, 45, 42, -43, -25 }, // shmup_ex_magnet_down_zaps_0014
    { 0, 2008, 1844, 38, 45, -27, -25 }, // shmup_ex_magnet_down_zaps_0015
    { 0, 1416, 130, 37, 43, -22, -26 }, // shmup_ex_magnet_down_zaps_0016
    { 0, 2008, 1931, 37, 34, -15, -20 }, // shmup_ex_magnet_down_zaps_0017
    { 0, 2001, 67, 41, 30, -9, -22 }, // shmup_ex_magnet_down_zaps_0018
    { 0, 2001, 99, 40, 29, -1, -22 }, // shmup_ex_magnet_down_zaps_0019
    { 0, 1427, 1841, 32, 29, 9, -19 }, // shmup_ex_magnet_down_zaps_0020
    { 0, 1371, 863, 89, 97, -40, -56 }, // shmup_ex_magnet_explosion_0001
    { 0, 1386, 175, 105, 113, -47, -65 }, // shmup_ex_magnet_explosion_0002
    { 0, 1374, 469, 121, 129, -55, -73 }, // shmup_ex_magnet_explosion_0003
    { 0, 1371, 762, 130, 99, -57, -37 }, // shmup_ex_magnet_explosion_0004
    { 0, 1374, 600, 126, 97, -57, -36 }, // shmup_ex_magnet_explosion_0005
    { 0, 2026, 437, 19, 18, -56, -32 }, // shmup_ex_magnet_explosion_0006
    { 0, 2010, 1616, 32, 23, -60, -43 }, // shmup_ex_magnet_explosion_0007
    { 0, 2010, 1616, 32, 23, -60, -43 }, // shmup_ex_magnet_explosion_0007
    { 0, 2010, 1616, 32, 23, -60, -43 }, // shmup_ex_magnet_explosion_0007
    { 0, 2010, 1616, 32, 23, -60, -43 }, // shmup_ex_magnet_explosion_0007
    { 0, 2010, 1616, 32, 23, -60, -43 }, // shmup_ex_magnet_explosion_0007
    { 0, 2010, 1616, 32, 23, -60, -43 }, // shmup_ex_magnet_explosion_0007
    { 0, 2010, 1616, 32, 23, -60, -43 }, // shmup_ex_magnet_explosion_0007
    { 0, 2010, 1616, 32, 23, -60, -43 }, // shmup_ex_magnet_explosion_0007
    { 0, 2010, 1616, 32, 23, -60, -43 }, // shmup_ex_magnet_explosion_0007
    { 0, 2010, 1616, 32, 23, -60, -43 }, // shmup_ex_magnet_explosion_0007
    { 0, 2010, 1616, 32, 23, -60, -43 }, // shmup_ex_magnet_explosion_0007
    { 0, 1999, 424, 25, 25, -12, -11 }, // shmup_ex_magnet_puff_a_0001
    { 0, 1998, 579, 23, 24, -11, -10 }, // shmup_ex_magnet_puff_a_0002
    { 0, 584, 1724, 22, 22, -11, -10 }, // shmup_ex_magnet_puff_a_0003
    { 0, 2023, 579, 23, 22, -11, -10 }, // shmup_ex_magnet_puff_a_0004
    { 0, 2024, 554, 22, 23, -12, -10 }, // shmup_ex_magnet_puff_a_0005
    { 0, 1392, 1579, 22, 20, -10, -9 }, // shmup_ex_magnet_puff_a_0006
    { 0, 2023, 603, 21, 19, -11, -8 }, // shmup_ex_magnet_puff_a_0007
    { 0, 2026, 1328, 20, 20, -11, -9 }, // shmup_ex_magnet_puff_a_0008
    { 0, 2026, 1372, 20, 19, -11, -8 }, // shmup_ex_magnet_puff_a_0009
    { 0, 2026, 457, 19, 18, -10, -7 }, // shmup_ex_magnet_puff_a_0010
    { 0, 1569, 1623, 18, 16, -10, -6 }, // shmup_ex_magnet_puff_a_0011
    { 0, 2025, 537, 15, 14, -7, -5 }, // shmup_ex_magnet_puff_a_0012
    { 0, 1393, 1872, 11, 11, -7, -5 }, // shmup_ex_magnet_puff_a_0013
    { 0, 1393, 1872, 11, 11, -7, -5 }, // shmup_ex_magnet_puff_a_0013
    { 0, 1393, 1872, 11, 11, -7, -5 }, // shmup_ex_magnet_puff_a_0013
    { 0, 1393, 1872, 11, 11, -7, -5 }, // shmup_ex_magnet_puff_a_0013
    { 0, 1393, 1872, 11, 11, -7, -5 }, // shmup_ex_magnet_puff_a_0013
    { 0, 1393, 1872, 11, 11, -7, -5 }, // shmup_ex_magnet_puff_a_0013
    { 0, 1393, 1872, 11, 11, -7, -5 }, // shmup_ex_magnet_puff_a_0013
    { 0, 2026, 1280, 19, 24, -10, -11 }, // shmup_ex_magnet_puff_b_0001
    { 0, 2026, 1350, 20, 20, -10, -8 }, // shmup_ex_magnet_puff_b_0002
    { 0, 2026, 1414, 20, 18, -10, -8 }, // shmup_ex_magnet_puff_b_0003
    { 0, 2026, 396, 20, 18, -10, -7 }, // shmup_ex_magnet_puff_b_0004
    { 0, 2029, 368, 17, 20, -10, -9 }, // shmup_ex_magnet_puff_b_0005
    { 0, 2026, 416, 19, 19, -9, -8 }, // shmup_ex_magnet_puff_b_0006
    { 0, 1998, 605, 19, 17, -10, -8 }, // shmup_ex_magnet_puff_b_0007
    { 0, 1451, 1579, 16, 16, -8, -8 }, // shmup_ex_magnet_puff_b_0008
    { 0, 2026, 498, 18, 18, -9, -8 }, // shmup_ex_magnet_puff_b_0009
    { 0, 2032, 286, 14, 13, -7, -7 }, // shmup_ex_magnet_puff_b_0010
    { 0, 2034, 159, 12, 11, -7, -6 }, // shmup_ex_magnet_puff_b_0011
    { 0, 2034, 159, 12, 11, -7, -6 }, // shmup_ex_magnet_puff_b_0011
    { 0, 2034, 159, 12, 11, -7, -6 }, // shmup_ex_magnet_puff_b_0011
    { 0, 2034, 159, 12, 11, -7, -6 }, // shmup_ex_magnet_puff_b_0011
    { 0, 2034, 159, 12, 11, -7, -6 }, // shmup_ex_magnet_puff_b_0011
    { 0, 2034, 159, 12, 11, -7, -6 }, // shmup_ex_magnet_puff_b_0011
    { 0, 2034, 159, 12, 11, -7, -6 }, // shmup_ex_magnet_puff_b_0011
    { 0, 1999, 477, 25, 24, -12, -12 }, // shmup_ex_magnet_puff_c_0001
    { 0, 1999, 503, 25, 24, -12, -12 }, // shmup_ex_magnet_puff_c_0002
    { 0, 1998, 529, 25, 23, -13, -12 }, // shmup_ex_magnet_puff_c_0003
    { 0, 1999, 396, 24, 26, -11, -12 }, // shmup_ex_magnet_puff_c_0004
    { 0, 532, 1724, 25, 22, -13, -12 }, // shmup_ex_magnet_puff_c_0005
    { 0, 1994, 848, 22, 23, -9, -10 }, // shmup_ex_magnet_puff_c_0006
    { 0, 559, 1724, 23, 22, -11, -11 }, // shmup_ex_magnet_puff_c_0007
    { 0, 1368, 1579, 22, 21, -10, -11 }, // shmup_ex_magnet_puff_c_0008
    { 0, 2026, 1393, 20, 19, -10, -9 }, // shmup_ex_magnet_puff_c_0009
    { 0, 2026, 477, 18, 19, -8, -10 }, // shmup_ex_magnet_puff_c_0010
    { 0, 1416, 110, 15, 15, -9, -7 }, // shmup_ex_magnet_puff_c_0011
    { 0, 2026, 518, 16, 17, -8, -8 }, // shmup_ex_magnet_puff_c_0012
    { 0, 2033, 188, 13, 11, -6, -7 }, // shmup_ex_magnet_puff_c_0013
    { 0, 2033, 188, 13, 11, -6, -7 }, // shmup_ex_magnet_puff_c_0013
    { 0, 2033, 188, 13, 11, -6, -7 }, // shmup_ex_magnet_puff_c_0013
    { 0, 2033, 188, 13, 11, -6, -7 }, // shmup_ex_magnet_puff_c_0013
    { 0, 2033, 188, 13, 11, -6, -7 }, // shmup_ex_magnet_puff_c_0013
    { 0, 2033, 188, 13, 11, -6, -7 }, // shmup_ex_magnet_puff_c_0013
    { 0, 2033, 188, 13, 11, -6, -7 }, // shmup_ex_magnet_puff_c_0013
    { 0, 1334, 2006, 33, 30, -20, -20 }, // shmup_ex_magnet_spiral_zap_a_0001
    { 0, 1404, 2006, 33, 29, -13, -19 }, // shmup_ex_magnet_spiral_zap_a_0002
    { 0, 1462, 1033, 31, 24, -11, -11 }, // shmup_ex_magnet_spiral_zap_a_0003
    { 0, 968, 1885, 33, 26, -15, -7 }, // shmup_ex_magnet_spiral_zap_a_0004
    { 0, 1431, 997, 29, 31, -16, -13 }, // shmup_ex_magnet_spiral_zap_a_0005
    { 0, 1462, 1000, 29, 31, -16, -18 }, // shmup_ex_magnet_spiral_zap_a_0006
    { 0, 1999, 368, 28, 26, -13, -14 }, // shmup_ex_magnet_spiral_zap_a_0007
    { 0, 1462, 1059, 30, 30, -15, -12 }, // shmup_ex_magnet_spiral_zap_a_0008
    { 0, 1265, 2006, 32, 34, -18, -19 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 0, 1265, 2006, 32, 34, -18, -19 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 0, 1265, 2006, 32, 34, -18, -19 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 0, 1265, 2006, 32, 34, -18, -19 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 0, 1265, 2006, 32, 34, -18, -19 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 0, 1265, 2006, 32, 34, -18, -19 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 0, 1431, 1030, 29, 31, -20, -11 }, // shmup_ex_magnet_spiral_zap_b_0001
    { 0, 1455, 130, 40, 29, -23, -9 }, // shmup_ex_magnet_spiral_zap_b_0002
    { 0, 2000, 188, 31, 30, -11, -10 }, // shmup_ex_magnet_spiral_zap_b_0003
    { 0, 1439, 2006, 26, 33, -7, -17 }, // shmup_ex_magnet_spiral_zap_b_0004
    { 0, 1467, 2006, 32, 31, -12, -20 }, // shmup_ex_magnet_spiral_zap_b_0005
    { 0, 1369, 2006, 33, 30, -16, -22 }, // shmup_ex_magnet_spiral_zap_b_0006
    { 0, 1462, 967, 32, 31, -18, -19 }, // shmup_ex_magnet_spiral_zap_b_0007
    { 0, 1431, 1063, 29, 29, -15, -15 }, // shmup_ex_magnet_spiral_zap_b_0008
    { 0, 1461, 1841, 32, 29, -17, -13 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1461, 1841, 32, 29, -17, -13 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1461, 1841, 32, 29, -17, -13 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1461, 1841, 32, 29, -17, -13 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1461, 1841, 32, 29, -17, -13 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1461, 1841, 32, 29, -17, -13 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1461, 1841, 32, 29, -17, -13 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1461, 1841, 32, 29, -17, -13 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1461, 1841, 32, 29, -17, -13 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 2000, 130, 35, 27, -19, -22 }, // shmup_ex_magnet_spiral_zap_c_0001
    { 0, 1462, 895, 34, 35, -22, -21 }, // shmup_ex_magnet_spiral_zap_c_0002
    { 0, 1360, 1841, 31, 41, -23, -19 }, // shmup_ex_magnet_spiral_zap_c_0003
    { 0, 1158, 2006, 35, 33, -19, -10 }, // shmup_ex_magnet_spiral_zap_c_0004
    { 0, 2008, 1967, 37, 32, -18, -10 }, // shmup_ex_magnet_spiral_zap_c_0005
    { 0, 1195, 2006, 32, 35, -9, -18 }, // shmup_ex_magnet_spiral_zap_c_0006
    { 0, 2010, 1580, 36, 34, -13, -21 }, // shmup_ex_magnet_spiral_zap_c_0007
    { 0, 1299, 2006, 33, 31, -14, -18 }, // shmup_ex_magnet_spiral_zap_c_0008
    { 0, 1431, 962, 29, 33, -16, -18 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 0, 1431, 962, 29, 33, -16, -18 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 0, 1431, 962, 29, 33, -16, -18 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 0, 1431, 962, 29, 33, -16, -18 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 0, 1431, 962, 29, 33, -16, -18 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 0, 1431, 962, 29, 33, -16, -18 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 0, 1431, 962, 29, 33, -16, -18 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 0, 1431, 962, 29, 33, -16, -18 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 0, 1994, 741, 52, 32, -26, -17 }, // ch_schmup_bomb_bullet_0001
    { 0, 1994, 775, 51, 33, -26, -17 }, // ch_schmup_bomb_bullet_0002
    { 0, 1997, 624, 49, 34, -25, -18 }, // ch_schmup_bomb_bullet_0003
    { 0, 1997, 660, 49, 34, -26, -17 }, // ch_schmup_bomb_bullet_0004
    { 0, 1999, 250, 47, 34, -26, -19 }, // ch_schmup_bomb_bullet_0005
    { 0, 1994, 810, 50, 36, -25, -19 }, // ch_schmup_bomb_bullet_0006
    { 0, 1997, 696, 49, 34, -25, -18 }, // ch_schmup_bomb_bullet_0007
    { 0, 1386, 290, 100, 99, -53, -48 }, // shmup_bomb_bullet_explode_0001
    { 0, 1889, 1445, 149, 133, -74, -61 }, // shmup_bomb_bullet_explode_0002
    { 1, 1843, 2, 188, 182, -95, -84 }, // shmup_bomb_bullet_explode_0003
    { 0, 1368, 1386, 245, 191, -134, -89 }, // shmup_bomb_bullet_explode_0004
    { 1, 1533, 1002, 230, 213, -114, -99 }, // shmup_bomb_bullet_explode_0005
    { 1, 1313, 764, 244, 227, -121, -108 }, // shmup_bomb_bullet_explode_0006
    { 1, 1082, 259, 263, 240, -130, -111 }, // shmup_bomb_bullet_explode_0007
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 1, 506, 802, 167, 166, -87, -86 }, // shmup_bomb_bullet_dust_0001
    { 1, 1765, 1006, 224, 225, -114, -116 }, // shmup_bomb_bullet_dust_0002
    { 1, 1320, 520, 249, 242, -128, -127 }, // shmup_bomb_bullet_dust_0003
    { 0, 1616, 1106, 273, 259, -137, -135 }, // shmup_bomb_bullet_dust_0004
    { 0, 1005, 1603, 281, 277, -140, -142 }, // shmup_bomb_bullet_dust_0005
    { 0, 1085, 175, 299, 292, -148, -150 }, // shmup_bomb_bullet_dust_0006
    { 0, 1085, 1336, 281, 264, -156, -125 }, // shmup_bomb_bullet_dust_0007
    { 0, 1616, 1367, 271, 272, -144, -128 }, // shmup_bomb_bullet_dust_0008
    { 0, 1085, 1049, 282, 285, -146, -134 }, // shmup_bomb_bullet_dust_0009
    { 0, 1085, 762, 284, 285, -153, -135 }, // shmup_bomb_bullet_dust_0010
    { 0, 1085, 469, 287, 291, -154, -139 }, // shmup_bomb_bullet_dust_0011
    { 0, 1569, 1641, 271, 262, -134, -130 }, // shmup_bomb_bullet_dust_0012
    { 0, 1288, 1602, 279, 237, -135, -119 }, // shmup_bomb_bullet_dust_0013
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 1, 347, 1002, 171, 168, -93, -106 }, // player_schmup_morph_fx_grow_0001
    { 0, 1842, 1641, 198, 201, -111, -122 }, // player_schmup_morph_fx_grow_0002
    { 1, 2, 1458, 221, 223, -121, -129 }, // player_schmup_morph_fx_grow_0003
    { 1, 1559, 768, 227, 232, -126, -132 }, // player_schmup_morph_fx_grow_0004
    { 0, 1983, 984, 59, 70, -38, -33 }, // plane_hit_fx_0001
    { 0, 1503, 1905, 97, 133, -50, -68 }, // plane_hit_fx_0002
    { 0, 1891, 1280, 133, 163, -70, -84 }, // plane_hit_fx_0003
    { 0, 1891, 1106, 140, 172, -72, -90 }, // plane_hit_fx_0004
    { 1, 212, 1225, 158, 188, -85, -98 }, // plane_hit_fx_0005
    { 0, 1842, 1844, 164, 200, -89, -102 }, // plane_hit_fx_0006
    { 1, 2, 1002, 173, 199, -93, -100 }, // plane_hit_fx_0007
    { 1, 168, 802, 174, 197, -92, -100 }, // plane_hit_fx_0008
    { 1, 2, 802, 164, 198, -84, -100 }, // plane_hit_fx_0009
    { 1, 177, 1002, 168, 197, -86, -98 }, // plane_hit_fx_0010
    { 1, 344, 802, 160, 194, -83, -99 }, // plane_hit_fx_0011
    { 0, 1433, 59, 65, 69, -31, -32 }, // plane_hit_fx_b_0001
    { 1, 2, 1683, 159, 154, -83, -72 }, // plane_hit_fx_b_0002
    { 1, 2, 1225, 208, 220, -103, -107 }, // plane_hit_fx_b_0003
    { 1, 1571, 521, 230, 245, -118, -123 }, // plane_hit_fx_b_0004
    { 1, 1347, 267, 242, 251, -121, -123 }, // plane_hit_fx_b_0005
    { 1, 1597, 2, 244, 262, -120, -124 }, // plane_hit_fx_b_0006
    { 1, 1597, 266, 239, 253, -118, -122 }, // plane_hit_fx_b_0007
    { 1, 1803, 766, 230, 238, -114, -114 }, // plane_hit_fx_b_0008
    { 1, 1742, 1233, 224, 223, -110, -116 }, // plane_hit_fx_b_0009
    { 1, 1533, 1217, 207, 225, -101, -119 }, // cuphead_slap_spark_0001
    { 1, 1838, 266, 207, 236, -105, -129 }, // cuphead_slap_spark_0002
    { 1, 1313, 993, 218, 230, -110, -119 }, // cuphead_slap_spark_0003
    { 1, 1803, 521, 230, 243, -116, -125 }, // cuphead_slap_spark_0004
    { 1, 1082, 753, 229, 247, -115, -128 }, // cuphead_slap_spark_0005
    { 1, 1082, 501, 236, 250, -121, -134 }, // cuphead_slap_spark_0006
    { 1, 1082, 2, 263, 255, -145, -134 }, // cuphead_slap_spark_0007
    { 1, 1347, 2, 248, 263, -127, -138 }, // cuphead_slap_spark_0008
    { 0, 1369, 1106, 245, 278, -134, -147 }, // cuphead_slap_spark_0009
    { 0, 2, 803, 1081, 798, -541, -399 }, // genie_space_bg_0001
    { 1, 2, 2, 1078, 798, -541, -399 }, // genie_space_bg_0002
    { 0, 2, 2, 1081, 799, -541, -399 }, // genie_space_bg_0003
    { 0, 1503, 863, 487, 119, -59, 105 }, // genie_ph1_carpet_0001
    { 0, 1503, 741, 489, 120, -59, 105 }, // genie_ph1_carpet_0002
    { 0, 505, 1603, 498, 119, -68, 108 }, // genie_ph1_carpet_0003
    { 0, 1503, 130, 495, 118, -65, 111 }, // genie_ph1_carpet_0004
    { 0, 1003, 1885, 498, 119, -66, 110 }, // genie_ph1_carpet_0005
    { 0, 1503, 387, 494, 124, -66, 113 }, // genie_ph1_carpet_0006
    { 0, 504, 1748, 499, 135, -71, 107 }, // genie_ph1_carpet_0007
    { 0, 2, 1748, 500, 164, -66, 82 }, // genie_ph1_carpet_0008
    { 0, 2, 1603, 501, 143, -68, 95 }, // genie_ph1_carpet_0009
    { 0, 1503, 250, 494, 135, -63, 99 }, // genie_ph1_carpet_0010
    { 0, 503, 1914, 498, 127, -68, 100 }, // genie_ph1_carpet_0011
    { 0, 1503, 2, 496, 126, -67, 98 }, // genie_ph1_carpet_0012
    { 0, 2, 1914, 499, 118, -69, 100 }, // genie_ph1_carpet_0013
    { 0, 1503, 513, 493, 109, -63, 103 }, // genie_ph1_carpet_0014
    { 0, 1503, 624, 492, 115, -63, 102 }, // genie_ph1_carpet_0015
    { 0, 1503, 984, 478, 120, -54, 104 }, // genie_ph1_carpet_0016
    { 2, 1942, 1135, 93, 49, 97, -33 }, // genie_ph1_appear_0011
    { 3, 747, 1696, 112, 48, 94, -19 }, // genie_ph1_appear_0012
    { 2, 1086, 1389, 123, 58, 87, -33 }, // genie_ph1_appear_0013
    { 3, 496, 1968, 133, 74, 78, -49 }, // genie_ph1_appear_0014
    { 8, 1264, 680, 139, 92, 72, -63 }, // genie_ph1_appear_0015
    { 6, 1792, 957, 142, 114, 72, -79 }, // genie_ph1_appear_0016
    { 6, 1733, 1896, 157, 142, 62, -97 }, // genie_ph1_appear_0017
    { 5, 1886, 226, 159, 166, 63, -107 }, // genie_ph1_appear_0018
    { 8, 1876, 524, 170, 198, 57, -128 }, // genie_ph1_appear_0019
    { 4, 1842, 2, 198, 269, 50, -182 }, // genie_ph1_appear_0020
    { 2, 1816, 1230, 228, 292, 48, -183 }, // genie_ph1_appear_0021
    { 3, 1183, 1696, 283, 345, 43, -212 }, // genie_ph1_appear_0022
    { 12, 411, 451, 351, 411, 23, -260 }, // genie_ph1_appear_0023
    { 11, 657, 476, 358, 471, 35, -309 }, // genie_ph1_appear_0024
    { 7, 848, 2, 363, 538, 27, -370 }, // genie_ph1_appear_0025
    { 7, 848, 542, 381, 534, 17, -364 }, // genie_ph1_appear_0026
    { 8, 2, 459, 399, 524, 3, -354 }, // genie_ph1_appear_0027
    { 10, 2, 513, 401, 507, 1, -345 }, // genie_ph1_appear_0028
    { 9, 2, 1561, 408, 485, -7, -335 }, // genie_ph1_appear_0029
    { 8, 971, 1039, 419, 466, -14, -322 }, // genie_ph1_appear_0030
    { 11, 1282, 2, 415, 455, -13, -321 }, // genie_ph1_appear_0031
    { 12, 2, 2, 418, 447, -14, -312 }, // genie_ph1_appear_0032
    { 12, 2, 2, 418, 447, -14, -312 }, // genie_ph1_appear_0032
    { 12, 2, 2, 418, 447, -14, -312 }, // genie_ph1_appear_0032
    { 12, 2, 2, 418, 447, -14, -312 }, // genie_ph1_appear_0032
    { 12, 2, 2, 418, 447, -14, -312 }, // genie_ph1_appear_0032
    { 12, 2, 2, 418, 447, -14, -312 }, // genie_ph1_appear_0032
    { 12, 2, 2, 418, 447, -14, -312 }, // genie_ph1_appear_0032
    { 12, 2, 2, 418, 447, -14, -312 }, // genie_ph1_appear_0032
    { 12, 2, 2, 418, 447, -14, -312 }, // genie_ph1_appear_0032
    { 12, 2, 2, 418, 447, -14, -312 }, // genie_ph1_appear_0032
    { 12, 407, 898, 397, 443, 11, -320 }, // genie_ph1_intro_0001
    { 12, 393, 1345, 384, 444, 19, -320 }, // genie_ph1_intro_0002
    { 12, 2, 1345, 389, 444, 10, -325 }, // genie_ph1_intro_0003
    { 12, 2, 451, 407, 445, -11, -327 }, // genie_ph1_intro_0004
    { 12, 2, 898, 403, 445, -24, -334 }, // genie_ph1_intro_0005
    { 11, 1474, 868, 435, 453, -61, -344 }, // genie_ph1_intro_0006
    { 11, 629, 1444, 467, 451, -92, -343 }, // genie_ph1_intro_0007
    { 8, 1412, 1566, 495, 449, -123, -334 }, // genie_ph1_intro_0008
    { 8, 2, 2, 524, 455, -150, -332 }, // genie_ph1_intro_0009
    { 2, 612, 941, 531, 446, -161, -314 }, // genie_ph1_intro_0010
    { 7, 490, 1620, 508, 421, -144, -285 }, // genie_ph1_intro_0011
    { 7, 1000, 1608, 470, 422, -110, -251 }, // genie_ph1_intro_0012
    { 11, 1017, 473, 455, 416, -108, -245 }, // genie_ph1_intro_0013
    { 7, 1472, 1599, 460, 411, -119, -243 }, // genie_ph1_intro_0014
    { 7, 2, 1628, 462, 413, -126, -245 }, // genie_ph1_intro_0015
    { 7, 1472, 1599, 460, 411, -119, -243 }, // genie_ph1_intro_0014
    { 7, 2, 1628, 462, 413, -126, -245 }, // genie_ph1_intro_0015
    { 7, 1472, 1599, 460, 411, -119, -243 }, // genie_ph1_intro_0014
    { 7, 2, 1628, 462, 413, -126, -245 }, // genie_ph1_intro_0015
    { 7, 1472, 1599, 460, 411, -119, -243 }, // genie_ph1_intro_0014
    { 7, 2, 1628, 462, 413, -126, -245 }, // genie_ph1_intro_0015
    { 7, 1472, 1599, 460, 411, -119, -243 }, // genie_ph1_intro_0014
    { 7, 2, 1628, 462, 413, -126, -245 }, // genie_ph1_intro_0015
    { 7, 1472, 1599, 460, 411, -119, -243 }, // genie_ph1_intro_0014
    { 7, 2, 1628, 462, 413, -126, -245 }, // genie_ph1_intro_0015
    { 7, 1472, 1599, 460, 411, -119, -243 }, // genie_ph1_intro_0014
    { 7, 2, 1628, 462, 413, -126, -245 }, // genie_ph1_intro_0015
    { 11, 1474, 459, 455, 407, -98, -262 }, // genie_ph1_intro_0016
    { 6, 1270, 1636, 461, 397, -93, -276 }, // genie_ph1_intro_0017
    { 11, 1448, 1323, 451, 404, -92, -293 }, // genie_ph1_intro_0018
    { 11, 1012, 949, 434, 455, -100, -309 }, // genie_ph1_intro_0019
    { 10, 1239, 1014, 436, 498, -99, -328 }, // genie_ph1_intro_0020
    { 8, 1412, 1045, 441, 519, -105, -344 }, // genie_ph1_intro_0021
    { 9, 2, 1042, 446, 517, -106, -357 }, // genie_ph1_intro_0022
    { 8, 2, 1510, 440, 523, -98, -373 }, // genie_ph1_idle_0013
    { 7, 1231, 1070, 483, 527, -102, -376 }, // genie_ph1_idle_0014
    { 6, 2, 560, 422, 555, -96, -402 }, // genie_ph1_idle_0015
    { 7, 2, 1087, 486, 539, -111, -384 }, // genie_ph1_idle_0016
    { 7, 490, 1080, 409, 538, -100, -382 }, // genie_ph1_idle_0017
    { 7, 2, 545, 427, 540, -108, -387 }, // genie_ph1_idle_0018
    { 6, 1579, 2, 424, 541, -98, -390 }, // genie_ph1_idle_0019
    { 6, 1308, 1093, 420, 541, -90, -390 }, // genie_ph1_idle_0020
    { 7, 431, 539, 415, 539, -82, -390 }, // genie_ph1_idle_0021
    { 7, 1506, 536, 431, 532, -83, -385 }, // genie_ph1_idle_0022
    { 8, 883, 2, 445, 520, -82, -376 }, // genie_ph1_idle_0023
    { 9, 949, 1034, 452, 509, -86, -366 }, // genie_ph1_idle_0024
    { 10, 297, 1022, 466, 505, -86, -362 }, // genie_ph1_idle_0025
    { 10, 405, 511, 466, 505, -86, -366 }, // genie_ph1_idle_0026
    { 10, 765, 1018, 472, 503, -85, -363 }, // genie_ph1_idle_0027
    { 9, 1403, 1540, 469, 506, -82, -363 }, // genie_ph1_idle_0028
    { 10, 873, 509, 472, 503, -81, -359 }, // genie_ph1_idle_0029
    { 9, 1442, 516, 474, 511, -82, -366 }, // genie_ph1_idle_0030
    { 9, 972, 2, 473, 512, -76, -368 }, // genie_ph1_idle_0031
    { 8, 1412, 2, 474, 520, -75, -373 }, // genie_ph1_idle_0032
    { 8, 403, 459, 478, 523, -79, -374 }, // genie_ph1_idle_0001
    { 8, 927, 1507, 483, 520, -81, -374 }, // genie_ph1_idle_0002
    { 8, 485, 984, 484, 521, -83, -375 }, // genie_ph1_idle_0003
    { 8, 444, 1510, 481, 522, -83, -376 }, // genie_ph1_idle_0004
    { 8, 2, 985, 481, 523, -84, -376 }, // genie_ph1_idle_0005
    { 9, 2, 2, 492, 518, -96, -373 }, // genie_ph1_idle_0006
    { 9, 450, 1042, 497, 516, -105, -373 }, // genie_ph1_idle_0007
    { 9, 948, 519, 492, 513, -111, -371 }, // genie_ph1_idle_0008
    { 9, 474, 522, 472, 516, -95, -371 }, // genie_ph1_idle_0009
    { 9, 496, 2, 474, 515, -109, -371 }, // genie_ph1_idle_0010
    { 9, 2, 522, 470, 518, -108, -373 }, // genie_ph1_idle_0011
    { 8, 1412, 524, 462, 519, -109, -371 }, // genie_ph1_idle_0012
    { 8, 403, 459, 478, 523, -79, -374 }, // genie_ph1_idle_0001
    { 9, 1442, 1029, 459, 509, -107, -332 }, // genie_ph1_chest_intro_0002
    { 10, 886, 1523, 449, 499, -103, -321 }, // genie_ph1_chest_intro_0003
    { 10, 886, 1523, 449, 499, -103, -321 }, // genie_ph1_chest_intro_0003
    { 6, 835, 1108, 433, 545, -97, -317 }, // genie_ph1_chest_intro_0004
    { 11, 2, 2, 382, 482, -75, -305 }, // genie_ph1_chest_intro_0005
    { 10, 1677, 994, 341, 492, -70, -294 }, // genie_ph1_chest_intro_0006
    { 10, 2, 2, 327, 509, -88, -284 }, // genie_ph1_chest_intro_0007
    { 7, 1506, 2, 484, 532, -101, -276 }, // genie_ph1_chest_intro_0008
    { 6, 1308, 548, 482, 543, -177, -279 }, // genie_ph1_chest_intro_0009
    { 5, 1406, 2, 478, 558, -236, -290 }, // genie_ph1_chest_intro_0010
    { 5, 2, 1146, 456, 568, -255, -303 }, // genie_ph1_chest_intro_0011
    { 4, 298, 590, 446, 583, -250, -318 }, // genie_ph1_chest_intro_0012
    { 5, 2, 2, 443, 570, -260, -313 }, // genie_ph1_chest_intro_0013
    { 6, 2, 2, 465, 556, -276, -315 }, // genie_ph1_chest_intro_0014
    { 9, 450, 1560, 368, 486, -170, -317 }, // genie_ph1_chest_intro_0015
    { 11, 2, 486, 358, 481, -151, -317 }, // genie_ph1_chest_intro_0016
    { 11, 328, 969, 388, 473, -168, -310 }, // genie_ph1_chest_intro_0017
    { 11, 679, 2, 306, 469, -80, -304 }, // genie_ph1_chest_intro_0018
    { 11, 2, 1452, 321, 476, -79, -308 }, // genie_ph1_chest_intro_0019
    { 11, 2, 969, 324, 481, -75, -311 }, // genie_ph1_chest_intro_0020
    { 10, 1632, 1514, 313, 486, -59, -310 }, // genie_ph1_chest_intro_0021
    { 10, 1513, 2, 300, 494, -45, -314 }, // genie_ph1_chest_intro_0022
    { 10, 1645, 498, 298, 494, -41, -315 }, // genie_ph1_chest_intro_0023
    { 10, 1347, 504, 296, 496, -37, -315 }, // genie_ph1_chest_intro_0024
    { 10, 922, 2, 294, 503, -32, -320 }, // genie_ph1_chest_intro_0025
    { 10, 2, 1022, 293, 507, -27, -324 }, // genie_chest_idle_0001
    { 10, 2, 1022, 293, 507, -27, -324 }, // genie_chest_idle_0001
    { 10, 593, 1529, 291, 504, -28, -324 }, // genie_chest_idle_0002
    { 10, 298, 1529, 293, 504, -30, -321 }, // genie_chest_idle_0003
    { 9, 949, 1545, 293, 500, -32, -323 }, // genie_chest_idle_0004
    { 10, 2, 1531, 294, 506, -30, -327 }, // genie_chest_idle_0005
    { 10, 2, 1531, 294, 506, -30, -327 }, // genie_chest_idle_0005
    { 10, 2, 1531, 294, 506, -30, -327 }, // genie_chest_idle_0005
    { 9, 949, 1545, 293, 500, -32, -323 }, // genie_chest_idle_0004
    { 10, 298, 1529, 293, 504, -30, -321 }, // genie_chest_idle_0003
    { 10, 593, 1529, 291, 504, -28, -324 }, // genie_chest_idle_0002
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 4, 727, 1757, 331, 206, -296, -43 }, // genie_ph1_chest_treasure_intro_0001
    { 4, 387, 1766, 338, 242, -325, -61 }, // genie_ph1_chest_treasure_intro_0002
    { 4, 1659, 1709, 312, 277, -300, -81 }, // genie_ph1_chest_treasure_intro_0003
    { 12, 422, 2, 354, 408, -291, -135 }, // genie_ph1_chest_treasure_intro_0004
    { 7, 2, 2, 289, 541, -276, -162 }, // genie_ph1_chest_treasure_intro_0005
    { 4, 1038, 583, 290, 579, -264, -174 }, // genie_ph1_chest_treasure_intro_0006
    { 4, 2, 2, 323, 586, -253, -182 }, // genie_ph1_chest_treasure_intro_0007
    { 4, 327, 2, 321, 583, -247, -176 }, // genie_ph1_chest_treasure_intro_0008
    { 4, 1521, 2, 319, 576, -246, -169 }, // genie_ph1_chest_treasure_intro_0009
    { 5, 1036, 2, 368, 560, -295, -163 }, // genie_ph1_chest_treasure_intro_0010
    { 11, 325, 1452, 302, 476, -229, -138 }, // genie_ph1_chest_treasure_intro_0011
    { 8, 528, 2, 281, 418, -223, -114 }, // genie_ph1_chest_treasure_intro_0012
    { 3, 1770, 543, 272, 373, -219, -96 }, // genie_ph1_chest_treasure_intro_0013
    { 3, 1768, 1105, 277, 334, -205, -104 }, // genie_ph1_chest_treasure_intro_0014
    { 4, 1383, 1709, 274, 318, -172, -97 }, // genie_ph1_chest_treasure_intro_0015
    { 12, 1077, 1232, 288, 280, -176, -53 }, // genie_ph1_chest_treasure_intro_0016
    { 11, 1699, 2, 300, 267, -179, -33 }, // genie_ph1_chest_treasure_intro_0017
    { 5, 623, 1709, 305, 260, -178, -25 }, // genie_ph1_chest_treasure_intro_0018
    { 5, 623, 1709, 305, 260, -178, -25 }, // genie_ph1_chest_treasure_intro_0018
    { 11, 1699, 1729, 298, 260, -173, -28 }, // genie_ph1_chest_treasure_idle_0004
    { 12, 778, 2, 297, 260, -171, -26 }, // genie_ph1_chest_treasure_idle_0003
    { 6, 1733, 1636, 302, 258, -176, -20 }, // genie_ph1_chest_treasure_idle_0002
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 3, 1781, 311, 254, 204, -179, 27 }, // genie_ph1_chest_treasure_idle_topper_0004
    { 6, 1792, 545, 254, 204, -179, 30 }, // genie_ph1_chest_treasure_idle_topper_0003
    { 6, 1792, 751, 254, 204, -177, 33 }, // genie_ph1_chest_treasure_idle_topper_0002
    { 10, 2, 1022, 293, 507, -27, -324 }, // genie_chest_idle_0001
    { 10, 2, 1022, 293, 507, -27, -324 }, // genie_chest_idle_0001
    { 10, 593, 1529, 291, 504, -28, -324 }, // genie_chest_idle_0002
    { 10, 298, 1529, 293, 504, -30, -321 }, // genie_chest_idle_0003
    { 9, 949, 1545, 293, 500, -32, -323 }, // genie_chest_idle_0004
    { 10, 2, 1531, 294, 506, -30, -327 }, // genie_chest_idle_0005
    { 10, 2, 1531, 294, 506, -30, -327 }, // genie_chest_idle_0005
    { 10, 2, 1531, 294, 506, -30, -327 }, // genie_chest_idle_0005
    { 10, 2, 1531, 294, 506, -30, -327 }, // genie_chest_idle_0005
    { 9, 949, 1545, 293, 500, -32, -323 }, // genie_chest_idle_0004
    { 10, 298, 1529, 293, 504, -30, -321 }, // genie_chest_idle_0003
    { 10, 593, 1529, 291, 504, -28, -324 }, // genie_chest_idle_0002
    { 6, 2, 1673, 302, 256, -174, -19 }, // genie_ph1_chest_treasure_idle_0001
    { 6, 2, 1673, 302, 256, -174, -19 }, // genie_ph1_chest_treasure_idle_0001
    { 6, 1733, 1636, 302, 258, -176, -20 }, // genie_ph1_chest_treasure_idle_0002
    { 12, 778, 2, 297, 260, -171, -26 }, // genie_ph1_chest_treasure_idle_0003
    { 11, 1699, 1729, 298, 260, -173, -28 }, // genie_ph1_chest_treasure_idle_0004
    { 12, 1075, 1634, 293, 264, -171, -32 }, // genie_ph1_chest_treasure_idle_0005
    { 12, 1075, 1634, 293, 264, -171, -32 }, // genie_ph1_chest_treasure_idle_0005
    { 12, 1075, 1634, 293, 264, -171, -32 }, // genie_ph1_chest_treasure_idle_0005
    { 11, 1699, 1729, 298, 260, -173, -28 }, // genie_ph1_chest_treasure_idle_0004
    { 12, 778, 2, 297, 260, -171, -26 }, // genie_ph1_chest_treasure_idle_0003
    { 6, 1733, 1636, 302, 258, -176, -20 }, // genie_ph1_chest_treasure_idle_0002
    { 7, 1231, 827, 254, 200, -178, 36 }, // genie_ph1_chest_treasure_idle_topper_0001
    { 7, 1231, 827, 254, 200, -178, 36 }, // genie_ph1_chest_treasure_idle_topper_0001
    { 6, 1792, 751, 254, 204, -177, 33 }, // genie_ph1_chest_treasure_idle_topper_0002
    { 6, 1792, 545, 254, 204, -179, 30 }, // genie_ph1_chest_treasure_idle_topper_0003
    { 3, 1781, 311, 254, 204, -179, 27 }, // genie_ph1_chest_treasure_idle_topper_0004
    { 12, 2, 1791, 253, 207, -178, 27 }, // genie_ph1_chest_treasure_idle_topper_0005
    { 12, 2, 1791, 253, 207, -178, 27 }, // genie_ph1_chest_treasure_idle_topper_0005
    { 12, 2, 1791, 253, 207, -178, 27 }, // genie_ph1_chest_treasure_idle_topper_0005
    { 3, 1781, 311, 254, 204, -179, 27 }, // genie_ph1_chest_treasure_idle_topper_0004
    { 6, 1792, 545, 254, 204, -179, 30 }, // genie_ph1_chest_treasure_idle_topper_0003
    { 6, 1792, 751, 254, 204, -177, 33 }, // genie_ph1_chest_treasure_idle_topper_0002
    { 10, 331, 2, 294, 507, -30, -327 }, // genie_chest_skull_attack_body_0001
    { 10, 1218, 2, 293, 500, -32, -323 }, // genie_chest_skull_attack_body_0002
    { 9, 1447, 2, 293, 512, -30, -329 }, // genie_chest_skull_attack_body_0003
    { 8, 971, 524, 291, 513, -28, -333 }, // genie_chest_skull_attack_body_0004
    { 7, 1716, 1070, 293, 525, -27, -343 }, // genie_chest_skull_attack_body_0005
    { 7, 1213, 2, 291, 537, -28, -357 }, // genie_chest_skull_attack_body_0006
    { 6, 762, 2, 293, 548, -30, -365 }, // genie_chest_skull_attack_body_0007
    { 6, 426, 560, 294, 551, -33, -374 }, // genie_chest_skull_attack_body_0008
    { 5, 290, 574, 294, 568, -30, -389 }, // genie_chest_skull_attack_body_0009
    { 4, 936, 2, 291, 579, -30, -400 }, // genie_chest_skull_attack_body_0010
    { 4, 590, 1175, 316, 580, -55, -402 }, // genie_chest_skull_attack_body_0011
    { 3, 892, 1151, 289, 596, -30, -407 }, // genie_chest_skull_attack_body_0012
    { 4, 908, 1169, 291, 579, -31, -403 }, // genie_chest_skull_attack_body_0013
    { 3, 2, 1157, 286, 601, -29, -404 }, // genie_chest_skull_attack_body_0014
    { 4, 650, 2, 284, 583, -29, -408 }, // genie_chest_skull_attack_body_0015
    { 2, 1359, 625, 286, 604, -29, -407 }, // genie_chest_skull_attack_body_0016
    { 4, 297, 1178, 291, 586, -31, -409 }, // genie_chest_skull_attack_body_0017
    { 3, 1478, 1105, 288, 588, -29, -399 }, // genie_chest_skull_attack_body_0018
    { 4, 746, 587, 290, 580, -29, -402 }, // genie_chest_skull_attack_body_0019
    { 4, 1229, 2, 290, 577, -29, -397 }, // genie_chest_skull_attack_body_0020
    { 5, 740, 2, 294, 561, -30, -380 }, // genie_chest_skull_attack_body_0021
    { 10, 627, 2, 293, 505, -32, -327 }, // genie_chest_skull_attack_body_0022
    { 10, 1337, 1514, 293, 493, -30, -310 }, // genie_chest_skull_attack_body_0023
    { 11, 386, 2, 291, 472, -28, -292 }, // genie_chest_skull_attack_body_0024
    { 11, 987, 2, 293, 469, -27, -287 }, // genie_chest_skull_attack_body_0025
    { 11, 718, 949, 292, 465, -28, -285 }, // genie_chest_skull_attack_body_0026
    { 11, 362, 486, 293, 473, -30, -290 }, // genie_chest_skull_attack_body_0027
    { 9, 1742, 2, 293, 512, -32, -335 }, // genie_chest_skull_attack_body_0028
    { 5, 1723, 1121, 294, 555, -30, -375 }, // genie_chest_skull_attack_body_0029
    { 6, 1015, 552, 291, 545, -30, -366 }, // genie_chest_skull_attack_body_0030
    { 5, 753, 1133, 291, 561, -30, -383 }, // genie_chest_skull_attack_body_0031
    { 5, 874, 565, 288, 561, -29, -373 }, // genie_chest_skull_attack_body_0032
    { 6, 469, 2, 291, 551, -31, -375 }, // genie_chest_skull_attack_body_0033
    { 5, 586, 568, 286, 563, -29, -366 }, // genie_chest_skull_attack_body_0034
    { 5, 1406, 562, 284, 558, -29, -383 }, // genie_chest_skull_attack_body_0035
    { 5, 2, 574, 286, 570, -29, -373 }, // genie_chest_skull_attack_body_0036
    { 6, 722, 555, 291, 551, -31, -375 }, // genie_chest_skull_attack_body_0037
    { 5, 1692, 562, 288, 557, -29, -366 }, // genie_chest_skull_attack_body_0038
    { 5, 460, 1144, 291, 563, -30, -383 }, // genie_chest_skull_attack_body_0039
    { 6, 2, 1117, 291, 554, -30, -375 }, // genie_chest_skull_attack_body_0040
    { 4, 1521, 580, 294, 573, -30, -394 }, // genie_chest_skull_attack_body_0041
    { 4, 2, 1178, 293, 586, -32, -409 }, // genie_chest_skull_attack_body_0042
    { 3, 883, 551, 293, 598, -30, -415 }, // genie_chest_skull_attack_body_0043
    { 3, 297, 553, 291, 600, -28, -420 }, // genie_chest_skull_attack_body_0044
    { 3, 2, 553, 293, 602, -27, -420 }, // genie_chest_skull_attack_body_0045
    { 3, 590, 553, 291, 600, -28, -420 }, // genie_chest_skull_attack_body_0046
    { 2, 1647, 625, 293, 603, -30, -420 }, // genie_chest_skull_attack_body_0047
    { 3, 1183, 1105, 293, 589, -32, -412 }, // genie_chest_skull_attack_body_0048
    { 4, 2, 590, 294, 586, -30, -407 }, // genie_chest_skull_attack_body_0049
    { 5, 447, 2, 291, 564, -30, -385 }, // genie_chest_skull_attack_body_0050
    { 6, 1730, 1093, 291, 541, -30, -363 }, // genie_chest_skull_attack_body_0051
    { 7, 901, 1078, 288, 528, -29, -338 }, // genie_chest_skull_attack_body_0052
    { 8, 2, 1510, 440, 523, -98, -373 }, // genie_ph1_idle_0013
    { 7, 1231, 1070, 483, 527, -102, -376 }, // genie_ph1_idle_0014
    { 6, 2, 560, 422, 555, -96, -402 }, // genie_ph1_idle_0015
    { 7, 2, 1087, 486, 539, -111, -384 }, // genie_ph1_idle_0016
    { 7, 490, 1080, 409, 538, -100, -382 }, // genie_ph1_idle_0017
    { 7, 2, 545, 427, 540, -108, -387 }, // genie_ph1_idle_0018
    { 6, 1579, 2, 424, 541, -98, -390 }, // genie_ph1_idle_0019
    { 6, 1308, 1093, 420, 541, -90, -390 }, // genie_ph1_idle_0020
    { 7, 431, 539, 415, 539, -82, -390 }, // genie_ph1_idle_0021
    { 7, 1506, 536, 431, 532, -83, -385 }, // genie_ph1_idle_0022
    { 8, 883, 2, 445, 520, -82, -376 }, // genie_ph1_idle_0023
    { 9, 949, 1034, 452, 509, -86, -366 }, // genie_ph1_idle_0024
    { 10, 297, 1022, 466, 505, -86, -362 }, // genie_ph1_idle_0025
    { 10, 405, 511, 466, 505, -86, -366 }, // genie_ph1_idle_0026
    { 10, 765, 1018, 472, 503, -85, -363 }, // genie_ph1_idle_0027
    { 9, 1403, 1540, 469, 506, -82, -363 }, // genie_ph1_idle_0028
    { 10, 873, 509, 472, 503, -81, -359 }, // genie_ph1_idle_0029
    { 9, 1442, 516, 474, 511, -82, -366 }, // genie_ph1_idle_0030
    { 9, 972, 2, 473, 512, -76, -368 }, // genie_ph1_idle_0031
    { 8, 1412, 2, 474, 520, -75, -373 }, // genie_ph1_idle_0032
    { 8, 403, 459, 478, 523, -79, -374 }, // genie_ph1_idle_0001
    { 8, 927, 1507, 483, 520, -81, -374 }, // genie_ph1_idle_0002
    { 8, 485, 984, 484, 521, -83, -375 }, // genie_ph1_idle_0003
    { 8, 444, 1510, 481, 522, -83, -376 }, // genie_ph1_idle_0004
    { 8, 2, 985, 481, 523, -84, -376 }, // genie_ph1_idle_0005
    { 9, 2, 2, 492, 518, -96, -373 }, // genie_ph1_idle_0006
    { 9, 450, 1042, 497, 516, -105, -373 }, // genie_ph1_idle_0007
    { 9, 948, 519, 492, 513, -111, -371 }, // genie_ph1_idle_0008
    { 9, 474, 522, 472, 516, -95, -371 }, // genie_ph1_idle_0009
    { 9, 496, 2, 474, 515, -109, -371 }, // genie_ph1_idle_0010
    { 9, 2, 522, 470, 518, -108, -373 }, // genie_ph1_idle_0011
    { 8, 1412, 524, 462, 519, -109, -371 }, // genie_ph1_idle_0012
    { 5, 2, 1716, 310, 254, -180, -19 }, // genie_ph1_chest_treasure_outro_0001
    { 6, 609, 1671, 301, 261, -173, -28 }, // genie_ph1_chest_treasure_outro_0002
    { 5, 930, 1696, 304, 268, -180, -35 }, // genie_ph1_chest_treasure_outro_0003
    { 12, 1063, 264, 285, 279, -177, -49 }, // genie_ph1_chest_treasure_outro_0004
    { 3, 1781, 2, 255, 307, -167, -77 }, // genie_ph1_chest_treasure_outro_0005
    { 5, 1236, 1678, 248, 304, -173, -72 }, // genie_ph1_chest_treasure_outro_0006
    { 7, 1231, 541, 260, 284, -195, -54 }, // genie_ph1_chest_treasure_outro_0007
    { 12, 508, 1791, 246, 236, -191, -5 }, // genie_ph1_chest_treasure_outro_0008
    { 12, 257, 1791, 249, 214, -181, -4 }, // genie_ph1_chest_treasure_outro_0009
    { 5, 1791, 1678, 255, 251, -179, -4 }, // genie_ph1_chest_treasure_outro_0010
    { 4, 1060, 1750, 321, 248, -163, 14 }, // genie_ph1_chest_treasure_outro_0011
    { 4, 2, 1766, 383, 216, -153, 44 }, // genie_ph1_chest_treasure_outro_0012
    { 3, 747, 1749, 419, 212, -144, 46 }, // genie_ph1_chest_treasure_outro_0013
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 3, 290, 1696, 455, 179, -130, 80 }, // genie_ph1_chest_treasure_outro_0014
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 2, 1896, 492, 142, -120, 117 }, // genie_ph1_chest_treasure_outro_0015
    { 3, 1207, 2, 572, 539, -87, -380 }, // genie_ph1_meditate_0001
    { 7, 293, 2, 539, 535, -54, -389 }, // genie_ph1_meditate_0002
    { 6, 1057, 2, 520, 544, -35, -394 }, // genie_ph1_meditate_0003
    { 6, 295, 1117, 538, 552, -53, -398 }, // genie_ph1_meditate_0004
    { 5, 1164, 1122, 557, 553, -72, -402 }, // genie_ph1_meditate_0005
    { 4, 1330, 1155, 571, 552, -86, -404 }, // genie_ph1_meditate_0006
    { 3, 1178, 551, 590, 552, -105, -403 }, // genie_ph1_meditate_0007
    { 2, 2, 1472, 603, 556, -118, -408 }, // genie_ph1_meditate_0008
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 2, 1212, 1231, 602, 553, -117, -409 }, // genie_ph1_meditate_0009
    { 3, 606, 2, 599, 547, -114, -403 }, // genie_ph1_meditate_fx_0001
    { 3, 2, 2, 602, 549, -117, -406 }, // genie_ph1_meditate_fx_0002
    { 2, 607, 1472, 603, 544, -118, -405 }, // genie_ph1_meditate_fx_0003
    { 2, 2, 923, 608, 547, -123, -408 }, // genie_ph1_meditate_fx_0004
    { 3, 290, 1157, 600, 537, -115, -405 }, // genie_ph1_meditate_fx_0005
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 3, 1029, 1963, 82, 83, -75, -11 }, // genie_ph1_smokepuff_0001
    { 6, 1936, 957, 100, 106, -86, -24 }, // genie_ph1_smokepuff_0002
    { 8, 1264, 774, 125, 135, -96, -39 }, // genie_ph1_smokepuff_0003
    { 8, 1888, 2, 155, 159, -110, -53 }, // genie_ph1_smokepuff_0004
    { 11, 1699, 271, 186, 186, -123, -71 }, // genie_ph1_smokepuff_0005
    { 12, 1816, 456, 214, 196, -131, -74 }, // genie_ph1_smokepuff_0006
    { 12, 1077, 2, 277, 209, -140, -80 }, // genie_ph1_smokepuff_0007
    { 2, 1787, 1796, 258, 230, -151, -92 }, // genie_ph1_smokepuff_0008
    { 3, 1768, 1441, 277, 249, -160, -103 }, // genie_ph1_smokepuff_0009
    { 12, 1370, 2, 280, 262, -158, -118 }, // genie_ph1_smokepuff_0010
    { 12, 806, 700, 290, 264, -160, -123 }, // genie_ph1_smokepuff_0011
    { 12, 806, 966, 290, 264, -153, -123 }, // genie_ph1_smokepuff_0012
    { 5, 1486, 1678, 303, 269, -156, -128 }, // genie_ph1_smokepuff_0013
    { 5, 314, 1716, 307, 277, -151, -139 }, // genie_ph1_smokepuff_0014
    { 11, 1098, 1729, 299, 289, -155, -150 }, // genie_ph1_smokepuff_0015
    { 12, 779, 1343, 296, 289, -152, -150 }, // genie_ph1_smokepuff_0016
    { 6, 306, 1671, 301, 287, -153, -148 }, // genie_ph1_smokepuff_0017
    { 12, 764, 412, 297, 286, -153, -149 }, // genie_ph1_smokepuff_0018
    { 11, 1399, 1729, 298, 287, -151, -150 }, // genie_ph1_smokepuff_0019
    { 11, 1098, 1406, 297, 289, -153, -151 }, // genie_ph1_smokepuff_0020
    { 6, 912, 1655, 300, 288, -153, -151 }, // genie_ph1_smokepuff_0021
    { 12, 779, 1634, 294, 288, -153, -152 }, // genie_ph1_smokepuff_0022
    { 0, 1416, 127, 1, 1, -225, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, -225, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, -225, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, -225, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, -225, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, -225, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, -225, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, -225, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, -225, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, -225, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, -225, 0 }, // (vacio)
    { 9, 1978, 1266, 65, 71, -112, -33 }, // genie_ph1_smoke_blow_0001
    { 5, 623, 1971, 77, 64, -148, -32 }, // genie_ph1_smoke_blow_0002
    { 3, 1770, 1022, 112, 66, -195, -32 }, // genie_ph1_smoke_blow_0003
    { 6, 1892, 1896, 147, 87, -240, -40 }, // genie_ph1_smoke_blow_0004
    { 2, 785, 1389, 149, 78, -233, -34 }, // genie_ph1_smoke_blow_0005
    { 2, 936, 1389, 148, 65, -241, -30 }, // genie_ph1_smoke_blow_0006
    { 6, 1892, 1896, 147, 87, -228, -40 }, // genie_ph1_smoke_blow_0004
    { 2, 785, 1389, 149, 78, -243, -34 }, // genie_ph1_smoke_blow_0005
    { 3, 496, 1877, 181, 89, -263, -38 }, // genie_ph1_smoke_blow_0007
    { 3, 1803, 1896, 197, 149, -296, -48 }, // genie_ph1_smoke_blow_0008
    { 3, 1770, 918, 177, 102, -295, -48 }, // genie_ph1_smoke_blow_0009
    { 3, 2, 1760, 218, 122, -300, -61 }, // genie_ph1_smoke_blow_0010
    { 8, 1264, 524, 125, 154, -313, -54 }, // genie_ph1_smoke_blow_0011
    { 0, 1416, 127, 1, 1, -178, 1 }, // (vacio)
    { 0, 1416, 127, 1, 1, -178, 1 }, // (vacio)
    { 0, 1416, 127, 1, 1, -178, 1 }, // (vacio)
    { 0, 1416, 127, 1, 1, -178, 1 }, // (vacio)
    { 0, 1416, 127, 1, 1, -178, 1 }, // (vacio)
    { 0, 1416, 127, 1, 1, -178, 1 }, // (vacio)
    { 0, 1416, 127, 1, 1, -178, 1 }, // (vacio)
    { 0, 1416, 127, 1, 1, -178, 1 }, // (vacio)
    { 0, 1416, 127, 1, 1, -178, 1 }, // (vacio)
    { 0, 1416, 127, 1, 1, -178, 1 }, // (vacio)
    { 2, 612, 1389, 171, 79, -87, -35 }, // genie_ph1_scimitar_boil_0001
    { 6, 519, 1960, 170, 82, -86, -38 }, // genie_ph1_scimitar_boil_0002
    { 5, 1486, 1949, 171, 83, -87, -37 }, // genie_ph1_scimitar_boil_0003
    { 3, 679, 1963, 173, 83, -89, -37 }, // genie_ph1_scimitar_boil_pink_0001
    { 5, 1659, 1949, 171, 83, -87, -38 }, // genie_ph1_scimitar_boil_pink_0002
    { 5, 1832, 1931, 171, 82, -87, -38 }, // genie_ph1_scimitar_boil_pink_0003
    { 9, 1244, 1545, 152, 159, -79, -80 }, // genie_ph1_scimitar_spin_0001
    { 8, 1876, 724, 161, 154, -75, -79 }, // genie_ph1_scimitar_spin_0002
    { 9, 1874, 1540, 149, 151, -83, -77 }, // genie_ph1_scimitar_spin_0003
    { 8, 1888, 324, 153, 159, -80, -80 }, // genie_ph1_scimitar_spin_pink_0001
    { 8, 1876, 880, 161, 154, -75, -79 }, // genie_ph1_scimitar_spin_pink_0002
    { 9, 1244, 1867, 150, 151, -84, -77 }, // genie_ph1_scimitar_spin_pink_0003
    { 6, 2, 1960, 171, 82, -87, -38 }, // genie_ph1_scimitar_attack_0001
    { 6, 175, 1960, 170, 86, -86, -40 }, // genie_ph1_scimitar_attack_0002
    { 6, 1033, 1945, 168, 90, -86, -44 }, // genie_ph1_scimitar_attack_0003
    { 6, 691, 1945, 169, 97, -86, -46 }, // genie_ph1_scimitar_attack_0004
    { 6, 1033, 1945, 168, 90, -86, -44 }, // genie_ph1_scimitar_attack_0003
    { 6, 175, 1960, 170, 86, -86, -40 }, // genie_ph1_scimitar_attack_0002
    { 3, 854, 1963, 173, 83, -88, -38 }, // genie_ph1_scimitar_attack_pink_0001
    { 6, 347, 1960, 170, 86, -86, -40 }, // genie_ph1_scimitar_attack_pink_0002
    { 4, 1817, 1026, 171, 94, -86, -45 }, // genie_ph1_scimitar_attack_pink_0003
    { 6, 862, 1945, 169, 96, -86, -46 }, // genie_ph1_scimitar_attack_pink_0004
    { 9, 1244, 1706, 152, 159, -75, -83 }, // genie_ph1_scimitar_fx_0001
    { 8, 1855, 1246, 190, 196, -91, -101 }, // genie_ph1_scimitar_fx_0002
    { 12, 1652, 2, 224, 225, -106, -119 }, // genie_ph1_scimitar_fx_0003
    { 5, 1164, 805, 239, 239, -115, -119 }, // genie_ph1_scimitar_fx_0004
    { 12, 1370, 266, 222, 199, -121, -103 }, // genie_ph1_scimitar_fx_0005
    { 10, 1815, 2, 231, 207, -124, -106 }, // genie_ph1_scimitar_fx_0006
    { 12, 1370, 676, 208, 194, -109, -103 }, // genie_ph1_scimitar_fx_0007
    { 12, 1370, 467, 214, 207, -113, -107 }, // genie_ph1_scimitar_fx_0008
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 8, 1888, 163, 154, 159, -75, -83 }, // genie_ph1_scimitar_fx_pink_0001
    { 8, 1855, 1045, 190, 199, -91, -101 }, // genie_ph1_scimitar_fx_pink_0002
    { 12, 1652, 229, 223, 225, -105, -119 }, // genie_ph1_scimitar_fx_pink_0003
    { 5, 1164, 564, 240, 239, -115, -121 }, // genie_ph1_scimitar_fx_pink_0004
    { 12, 1594, 456, 220, 200, -122, -104 }, // genie_ph1_scimitar_fx_pink_0005
    { 10, 1815, 211, 230, 211, -123, -109 }, // genie_ph1_scimitar_fx_pink_0006
    { 12, 1586, 658, 210, 194, -108, -103 }, // genie_ph1_scimitar_fx_pink_0007
    { 12, 1816, 654, 213, 206, -112, -108 }, // genie_ph1_scimitar_fx_pink_0008
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 8, 883, 524, 82, 91, -37, -47 }, // genie_ph1_treasure_urn_0001
    { 8, 1330, 188, 73, 91, -32, -46 }, // genie_ph1_treasure_urn_0002
    { 7, 1934, 1925, 64, 92, -26, -47 }, // genie_ph1_treasure_urn_0003
    { 8, 1330, 374, 61, 91, -27, -46 }, // genie_ph1_treasure_urn_0004
    { 3, 222, 1760, 65, 92, -29, -46 }, // genie_ph1_treasure_urn_0005
    { 8, 883, 802, 62, 90, -27, -47 }, // genie_ph1_treasure_urn_0006
    { 8, 1330, 281, 66, 91, -26, -45 }, // genie_ph1_treasure_urn_0007
    { 8, 1330, 95, 75, 91, -32, -43 }, // genie_ph1_treasure_urn_0008
    { 8, 1909, 1927, 88, 91, -39, -44 }, // genie_ph1_treasure_urn_0009
    { 8, 1330, 2, 76, 91, -35, -43 }, // genie_ph1_treasure_urn_0010
    { 8, 883, 894, 68, 88, -31, -44 }, // genie_ph1_treasure_urn_0011
    { 4, 1973, 1957, 59, 89, -25, -45 }, // genie_ph1_treasure_urn_0012
    { 8, 883, 617, 61, 91, -24, -47 }, // genie_ph1_treasure_urn_0013
    { 8, 1264, 911, 59, 90, -24, -46 }, // genie_ph1_treasure_urn_0014
    { 8, 811, 326, 62, 92, -27, -48 }, // genie_ph1_treasure_urn_0015
    { 8, 883, 710, 73, 90, -32, -47 }, // genie_ph1_treasure_urn_0016
    { 7, 1992, 2, 54, 72, -25, -39 }, // genie_ph1_treasure_goblet_a_0001
    { 9, 884, 1952, 61, 73, -35, -39 }, // genie_ph1_treasure_goblet_a_0002
    { 11, 1931, 775, 71, 70, -37, -39 }, // genie_ph1_treasure_goblet_a_0003
    { 4, 233, 1984, 74, 61, -38, -37 }, // genie_ph1_treasure_goblet_a_0004
    { 4, 79, 1984, 75, 57, -36, -29 }, // genie_ph1_treasure_goblet_a_0005
    { 4, 1407, 1090, 74, 60, -37, -26 }, // genie_ph1_treasure_goblet_a_0006
    { 11, 1931, 847, 71, 70, -36, -33 }, // genie_ph1_treasure_goblet_a_0007
    { 9, 1984, 815, 62, 73, -33, -38 }, // genie_ph1_treasure_goblet_a_0008
    { 9, 1978, 1191, 56, 73, -25, -36 }, // genie_ph1_treasure_goblet_a_0009
    { 9, 820, 1952, 62, 76, -27, -39 }, // genie_ph1_treasure_goblet_a_0010
    { 9, 1918, 966, 72, 73, -33, -36 }, // genie_ph1_treasure_goblet_a_0011
    { 4, 2, 1984, 75, 62, -36, -28 }, // genie_ph1_treasure_goblet_a_0012
    { 4, 1659, 1988, 77, 56, -38, -29 }, // genie_ph1_treasure_goblet_a_0013
    { 4, 1817, 1988, 75, 58, -36, -33 }, // genie_ph1_treasure_goblet_a_0014
    { 11, 75, 1930, 71, 70, -34, -39 }, // genie_ph1_treasure_goblet_a_0015
    { 9, 1918, 739, 64, 74, -29, -40 }, // genie_ph1_treasure_goblet_a_0016
    { 7, 1992, 76, 54, 71, -25, -38 }, // genie_ph1_treasure_goblet_b_0001
    { 9, 1978, 1116, 61, 73, -35, -39 }, // genie_ph1_treasure_goblet_b_0002
    { 11, 440, 1930, 70, 70, -37, -39 }, // genie_ph1_treasure_goblet_b_0003
    { 4, 309, 1984, 74, 61, -38, -37 }, // genie_ph1_treasure_goblet_b_0004
    { 4, 156, 1984, 75, 57, -36, -29 }, // genie_ph1_treasure_goblet_b_0005
    { 5, 1228, 1984, 74, 57, -37, -25 }, // genie_ph1_treasure_goblet_b_0006
    { 11, 148, 1930, 71, 70, -36, -33 }, // genie_ph1_treasure_goblet_b_0007
    { 9, 1984, 739, 61, 74, -32, -36 }, // genie_ph1_treasure_goblet_b_0008
    { 5, 779, 1971, 56, 75, -25, -38 }, // genie_ph1_treasure_goblet_b_0009
    { 9, 1977, 1041, 62, 73, -27, -39 }, // genie_ph1_treasure_goblet_b_0010
    { 9, 1903, 1041, 72, 73, -33, -36 }, // genie_ph1_treasure_goblet_b_0011
    { 4, 1330, 1090, 75, 63, -36, -28 }, // genie_ph1_treasure_goblet_b_0012
    { 4, 1738, 1988, 77, 56, -38, -29 }, // genie_ph1_treasure_goblet_b_0013
    { 4, 1894, 1988, 75, 58, -36, -33 }, // genie_ph1_treasure_goblet_b_0014
    { 11, 221, 1930, 71, 70, -34, -39 }, // genie_ph1_treasure_goblet_b_0015
    { 9, 1918, 815, 64, 74, -29, -40 }, // genie_ph1_treasure_goblet_b_0016
    { 5, 885, 2002, 42, 34, -21, -15 }, // genie_ph1_treasure_ring_a_0001
    { 4, 1304, 1709, 48, 37, -27, -15 }, // genie_ph1_treasure_ring_a_0002
    { 5, 1353, 1984, 45, 45, -27, -19 }, // genie_ph1_treasure_ring_a_0003
    { 5, 2005, 1931, 40, 45, -23, -20 }, // genie_ph1_treasure_ring_a_0004
    { 5, 1447, 1984, 37, 42, -21, -19 }, // genie_ph1_treasure_ring_a_0005
    { 4, 2009, 938, 37, 44, -21, -20 }, // genie_ph1_treasure_ring_a_0006
    { 4, 1340, 2000, 41, 45, -24, -19 }, // genie_ph1_treasure_ring_a_0007
    { 5, 1982, 1054, 46, 36, -26, -15 }, // genie_ph1_treasure_ring_a_0008
    { 4, 643, 2010, 47, 32, -12, -17 }, // genie_ph1_treasure_ring_b_0001
    { 4, 1144, 2000, 47, 40, -13, -23 }, // genie_ph1_treasure_ring_b_0002
    { 5, 562, 1995, 47, 48, -14, -24 }, // genie_ph1_treasure_ring_b_0003
    { 5, 314, 1995, 47, 51, -13, -25 }, // genie_ph1_treasure_ring_b_0004
    { 5, 363, 1995, 47, 51, -12, -25 }, // genie_ph1_treasure_ring_b_0005
    { 5, 1304, 1984, 47, 48, -13, -25 }, // genie_ph1_treasure_ring_b_0006
    { 4, 1095, 2000, 47, 44, -12, -22 }, // genie_ph1_treasure_ring_b_0007
    { 4, 543, 2010, 48, 34, -12, -17 }, // genie_ph1_treasure_ring_b_0008
    { 5, 1400, 1984, 45, 32, -10, -18 }, // genie_ph1_treasure_ring_b_0009
    { 4, 1193, 2000, 47, 40, -12, -21 }, // genie_ph1_treasure_ring_b_0010
    { 4, 1046, 2000, 47, 45, -13, -24 }, // genie_ph1_treasure_ring_b_0011
    { 5, 463, 1995, 47, 49, -14, -28 }, // genie_ph1_treasure_ring_b_0012
    { 5, 412, 1995, 49, 49, -14, -27 }, // genie_ph1_treasure_ring_b_0013
    { 5, 512, 1995, 48, 48, -14, -28 }, // genie_ph1_treasure_ring_b_0014
    { 2, 1999, 1186, 47, 41, -12, -22 }, // genie_ph1_treasure_ring_b_0015
    { 4, 1242, 2000, 47, 32, -13, -19 }, // genie_ph1_treasure_ring_b_0016
    { 2, 1942, 1186, 55, 30, -22, -19 }, // genie_ph1_treasure_ring_c_0001
    { 5, 2005, 1978, 41, 29, -17, -18 }, // genie_ph1_treasure_ring_c_0002
    { 4, 593, 2010, 48, 30, -20, -19 }, // genie_ph1_treasure_ring_c_0003
    { 4, 385, 2010, 51, 30, -21, -19 }, // genie_ph1_treasure_ring_c_0004
    { 3, 222, 1854, 54, 38, -21, -26 }, // genie_ph1_treasure_ring_c_0005
    { 4, 491, 2010, 50, 29, -18, -19 }, // genie_ph1_treasure_ring_c_0006
    { 4, 1291, 2000, 47, 29, -21, -18 }, // genie_ph1_treasure_ring_c_0007
    { 5, 1927, 2015, 44, 29, -20, -18 }, // genie_ph1_treasure_ring_c_0008
    { 2, 644, 896, 43, 30, -18, -19 }, // genie_ph1_treasure_ring_c_0009
    { 2, 658, 2018, 44, 28, -19, -18 }, // genie_ph1_treasure_ring_c_0010
    { 5, 1832, 2015, 47, 29, -22, -18 }, // genie_ph1_treasure_ring_c_0011
    { 2, 607, 2018, 49, 28, -25, -17 }, // genie_ph1_treasure_ring_c_0012
    { 4, 1817, 1122, 53, 29, -28, -18 }, // genie_ph1_treasure_ring_c_0013
    { 4, 438, 2010, 51, 29, -28, -18 }, // genie_ph1_treasure_ring_c_0014
    { 5, 1881, 2015, 44, 30, -21, -18 }, // genie_ph1_treasure_ring_c_0015
    { 2, 704, 2018, 44, 28, -20, -17 }, // genie_ph1_treasure_ring_c_0016
    { 5, 885, 1971, 43, 29, -19, -18 }, // genie_ph1_treasure_ring_c_0017
    { 5, 1245, 1046, 78, 69, -40, -35 }, // genie_ph1_treasure_gem_blue_0001
    { 9, 1874, 1766, 73, 69, -40, -37 }, // genie_ph1_treasure_gem_blue_0002
    { 10, 1963, 424, 72, 71, -41, -40 }, // genie_ph1_treasure_gem_blue_0003
    { 10, 1963, 497, 71, 72, -39, -41 }, // genie_ph1_treasure_gem_blue_0004
    { 5, 1082, 1966, 71, 77, -37, -40 }, // genie_ph1_treasure_gem_blue_0005
    { 9, 1976, 1409, 70, 72, -37, -37 }, // genie_ph1_treasure_gem_blue_0006
    { 11, 1931, 556, 71, 71, -38, -36 }, // genie_ph1_treasure_gem_blue_0007
    { 11, 1931, 343, 72, 69, -38, -36 }, // genie_ph1_treasure_gem_blue_0008
    { 5, 2, 1972, 77, 67, -39, -34 }, // genie_ph1_treasure_gem_blue_0009
    { 9, 1949, 1693, 73, 70, -35, -35 }, // genie_ph1_treasure_gem_blue_0010
    { 9, 1903, 1190, 73, 71, -36, -35 }, // genie_ph1_treasure_gem_blue_0011
    { 9, 1903, 1263, 73, 71, -35, -36 }, // genie_ph1_treasure_gem_blue_0012
    { 9, 820, 1796, 70, 76, -33, -41 }, // genie_ph1_treasure_gem_blue_0013
    { 9, 1918, 592, 72, 74, -34, -41 }, // genie_ph1_treasure_gem_blue_0014
    { 10, 1947, 1488, 71, 72, -35, -41 }, // genie_ph1_treasure_gem_blue_0015
    { 9, 1874, 1978, 71, 68, -33, -37 }, // genie_ph1_treasure_gem_blue_0016
    { 5, 1325, 1046, 78, 68, -40, -35 }, // genie_ph1_treasure_gem_green_0001
    { 9, 1874, 1837, 73, 69, -40, -37 }, // genie_ph1_treasure_gem_green_0002
    { 10, 1947, 1562, 72, 71, -41, -40 }, // genie_ph1_treasure_gem_green_0003
    { 10, 1947, 1635, 71, 72, -39, -41 }, // genie_ph1_treasure_gem_green_0004
    { 5, 1155, 1966, 71, 77, -37, -40 }, // genie_ph1_treasure_gem_green_0005
    { 10, 1947, 1709, 71, 72, -37, -37 }, // genie_ph1_treasure_gem_green_0006
    { 11, 1931, 629, 71, 71, -38, -36 }, // genie_ph1_treasure_gem_green_0007
    { 11, 1931, 414, 72, 69, -38, -36 }, // genie_ph1_treasure_gem_green_0008
    { 5, 81, 1972, 77, 67, -39, -34 }, // genie_ph1_treasure_gem_green_0009
    { 11, 1931, 271, 72, 70, -35, -35 }, // genie_ph1_treasure_gem_green_0010
    { 9, 1918, 891, 73, 73, -36, -35 }, // genie_ph1_treasure_gem_green_0011
    { 9, 1903, 1336, 73, 71, -35, -36 }, // genie_ph1_treasure_gem_green_0012
    { 5, 930, 1966, 70, 79, -33, -41 }, // genie_ph1_treasure_gem_green_0013
    { 9, 1949, 1908, 72, 72, -34, -41 }, // genie_ph1_treasure_gem_green_0014
    { 10, 1947, 1783, 71, 72, -35, -41 }, // genie_ph1_treasure_gem_green_0015
    { 11, 367, 1930, 71, 68, -34, -38 }, // genie_ph1_treasure_gem_green_0016
    { 5, 1046, 1628, 77, 66, -40, -35 }, // genie_ph1_treasure_gem_yellow_0001
    { 9, 1874, 1908, 73, 68, -40, -37 }, // genie_ph1_treasure_gem_yellow_0002
    { 10, 1947, 1857, 72, 71, -41, -40 }, // genie_ph1_treasure_gem_yellow_0003
    { 9, 820, 1718, 71, 76, -39, -41 }, // genie_ph1_treasure_gem_yellow_0004
    { 8, 1325, 911, 71, 77, -38, -40 }, // genie_ph1_treasure_gem_yellow_0005
    { 10, 1947, 1930, 71, 72, -37, -37 }, // genie_ph1_treasure_gem_yellow_0006
    { 11, 1931, 702, 71, 71, -38, -36 }, // genie_ph1_treasure_gem_yellow_0007
    { 11, 1931, 485, 72, 69, -38, -36 }, // genie_ph1_treasure_gem_yellow_0008
    { 5, 160, 1972, 77, 67, -39, -34 }, // genie_ph1_treasure_gem_yellow_0009
    { 9, 1949, 1765, 73, 70, -35, -35 }, // genie_ph1_treasure_gem_yellow_0010
    { 5, 702, 1971, 75, 71, -38, -35 }, // genie_ph1_treasure_gem_yellow_0011
    { 5, 239, 1972, 73, 74, -35, -36 }, // genie_ph1_treasure_gem_yellow_0012
    { 9, 820, 1560, 70, 77, -33, -40 }, // genie_ph1_treasure_gem_yellow_0013
    { 10, 1815, 424, 72, 72, -34, -41 }, // genie_ph1_treasure_gem_yellow_0014
    { 10, 1945, 571, 71, 72, -35, -41 }, // genie_ph1_treasure_gem_yellow_0015
    { 11, 294, 1930, 71, 69, -34, -38 }, // genie_ph1_treasure_gem_yellow_0016
    { 4, 727, 1965, 81, 69, -40, -35 }, // genie_ph1_treasure_gem_pink_0001
    { 9, 1949, 1837, 73, 69, -40, -37 }, // genie_ph1_treasure_gem_pink_0002
    { 10, 1945, 645, 72, 71, -41, -40 }, // genie_ph1_treasure_gem_pink_0003
    { 9, 1903, 1409, 71, 73, -39, -41 }, // genie_ph1_treasure_gem_pink_0004
    { 9, 820, 1639, 70, 77, -37, -40 }, // genie_ph1_treasure_gem_pink_0005
    { 10, 1945, 718, 71, 72, -37, -37 }, // genie_ph1_treasure_gem_pink_0006
    { 10, 1945, 792, 71, 72, -38, -36 }, // genie_ph1_treasure_gem_pink_0007
    { 9, 1918, 668, 74, 69, -40, -36 }, // genie_ph1_treasure_gem_pink_0008
    { 5, 1164, 1046, 79, 67, -41, -34 }, // genie_ph1_treasure_gem_pink_0009
    { 9, 1903, 1116, 73, 72, -35, -35 }, // genie_ph1_treasure_gem_pink_0010
    { 9, 1918, 516, 73, 74, -36, -35 }, // genie_ph1_treasure_gem_pink_0011
    { 9, 1874, 1693, 73, 71, -35, -36 }, // genie_ph1_treasure_gem_pink_0012
    { 9, 820, 1874, 70, 76, -33, -41 }, // genie_ph1_treasure_gem_pink_0013
    { 10, 1889, 424, 72, 72, -34, -41 }, // genie_ph1_treasure_gem_pink_0014
    { 10, 1945, 866, 71, 72, -35, -41 }, // genie_ph1_treasure_gem_pink_0015
    { 11, 2, 1930, 71, 72, -34, -38 }, // genie_ph1_treasure_gem_pink_0016
    { 4, 1201, 1164, 117, 199, -46, -88 }, // genie_ph1_sphinx_cat_idle_0001
    { 5, 1046, 1295, 88, 165, -43, -90 }, // genie_ph1_sphinx_cat_idle_0002
    { 2, 1942, 965, 86, 168, -40, -91 }, // genie_ph1_sphinx_cat_idle_0003
    { 2, 1942, 625, 93, 168, -41, -92 }, // genie_ph1_sphinx_cat_idle_0004
    { 4, 1201, 1560, 101, 166, -42, -92 }, // genie_ph1_sphinx_cat_idle_0005
    { 5, 1886, 394, 94, 165, -43, -92 }, // genie_ph1_sphinx_cat_idle_0006
    { 4, 1903, 1122, 91, 166, -43, -92 }, // genie_ph1_sphinx_cat_idle_0007
    { 8, 1909, 1607, 89, 159, -45, -89 }, // genie_ph1_sphinx_cat_idle_0008
    { 8, 1909, 1768, 95, 157, -48, -87 }, // genie_ph1_sphinx_cat_idle_0009
    { 8, 1909, 1444, 87, 161, -46, -88 }, // genie_ph1_sphinx_cat_idle_0010
    { 7, 1939, 536, 88, 163, -46, -91 }, // genie_ph1_sphinx_cat_idle_0011
    { 5, 1046, 1128, 90, 165, -49, -91 }, // genie_ph1_sphinx_cat_idle_0012
    { 4, 1903, 1458, 101, 165, -60, -90 }, // genie_ph1_sphinx_cat_idle_0013
    { 2, 1942, 795, 91, 168, -51, -91 }, // genie_ph1_sphinx_cat_idle_0014
    { 3, 1949, 918, 89, 167, -48, -88 }, // genie_ph1_sphinx_cat_idle_0015
    { 5, 1046, 1462, 84, 164, -44, -87 }, // genie_ph1_sphinx_cat_idle_0016
    { 4, 1201, 1164, 117, 199, -46, -88 }, // genie_ph1_sphinx_cat_idle_0001
    { 4, 1201, 1164, 117, 199, -46, -88 }, // genie_ph1_sphinx_cat_idle_0001
    { 4, 1201, 1164, 117, 199, -46, -88 }, // genie_ph1_sphinx_cat_idle_0001
    { 4, 1201, 1164, 117, 199, -46, -88 }, // genie_ph1_sphinx_cat_idle_0001
    { 4, 1201, 1164, 117, 199, -46, -88 }, // genie_ph1_sphinx_cat_idle_0001
    { 4, 1201, 1164, 117, 199, -46, -88 }, // genie_ph1_sphinx_cat_idle_0001
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 4, 1201, 1365, 115, 193, -58, -100 }, // genie_ph1_sphinx_cat_fx_0001
    { 5, 1886, 2, 144, 222, -72, -113 }, // genie_ph1_sphinx_cat_fx_0002
    { 4, 1330, 841, 170, 247, -83, -126 }, // genie_ph1_sphinx_cat_fx_0003
    { 4, 1330, 581, 184, 258, -90, -130 }, // genie_ph1_sphinx_cat_fx_0004
    { 2, 1816, 1524, 189, 270, -91, -136 }, // genie_ph1_sphinx_cat_fx_0005
    { 2, 1145, 941, 190, 276, -89, -138 }, // genie_ph1_sphinx_cat_fx_0006
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 6, 1214, 1820, 52, 163, -31, -87 }, // genie_ph1_sphinx_cat_split_left_0001
    { 6, 1214, 1820, 52, 163, -31, -87 }, // genie_ph1_sphinx_cat_split_left_0001
    { 6, 1214, 1820, 52, 163, -31, -87 }, // genie_ph1_sphinx_cat_split_left_0001
    { 6, 1214, 1820, 52, 163, -31, -87 }, // genie_ph1_sphinx_cat_split_left_0001
    { 6, 1214, 1820, 52, 163, -31, -87 }, // genie_ph1_sphinx_cat_split_left_0001
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 6, 1214, 1820, 52, 163, -31, -87 }, // genie_ph1_sphinx_cat_split_left_0001
    { 7, 1934, 1597, 58, 162, -32, -86 }, // genie_ph1_sphinx_cat_split_left_0002
    { 8, 811, 2, 61, 160, -31, -85 }, // genie_ph1_sphinx_cat_split_left_0003
    { 7, 1939, 701, 64, 162, -31, -87 }, // genie_ph1_sphinx_cat_split_left_0004
    { 5, 1982, 724, 63, 163, -30, -88 }, // genie_ph1_sphinx_cat_split_left_0005
    { 4, 1973, 1792, 66, 163, -29, -88 }, // genie_ph1_sphinx_cat_split_left_0006
    { 4, 1973, 1290, 67, 166, -30, -90 }, // genie_ph1_sphinx_cat_split_left_0007
    { 2, 1145, 1219, 64, 163, -28, -87 }, // genie_ph1_sphinx_cat_split_left_0008
    { 4, 1973, 1625, 68, 165, -28, -88 }, // genie_ph1_sphinx_cat_split_left_0009
    { 6, 1214, 1655, 53, 163, -18, -87 }, // genie_ph1_sphinx_cat_split_right_0001
    { 6, 1214, 1655, 53, 163, -18, -87 }, // genie_ph1_sphinx_cat_split_right_0001
    { 6, 1214, 1655, 53, 163, -18, -87 }, // genie_ph1_sphinx_cat_split_right_0001
    { 6, 1214, 1655, 53, 163, -18, -87 }, // genie_ph1_sphinx_cat_split_right_0001
    { 6, 1214, 1655, 53, 163, -18, -87 }, // genie_ph1_sphinx_cat_split_right_0001
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 6, 1214, 1655, 53, 163, -18, -87 }, // genie_ph1_sphinx_cat_split_right_0001
    { 7, 1934, 1761, 56, 162, -22, -86 }, // genie_ph1_sphinx_cat_split_right_0002
    { 8, 811, 164, 61, 160, -27, -85 }, // genie_ph1_sphinx_cat_split_right_0003
    { 7, 1939, 865, 64, 162, -30, -87 }, // genie_ph1_sphinx_cat_split_right_0004
    { 5, 1982, 889, 63, 163, -30, -88 }, // genie_ph1_sphinx_cat_split_right_0005
    { 5, 1982, 394, 64, 163, -32, -88 }, // genie_ph1_sphinx_cat_split_right_0006
    { 4, 1903, 1290, 67, 166, -34, -90 }, // genie_ph1_sphinx_cat_split_right_0007
    { 5, 1982, 559, 64, 163, -33, -87 }, // genie_ph1_sphinx_cat_split_right_0008
    { 3, 1980, 1692, 66, 165, -35, -88 }, // genie_ph1_sphinx_cat_split_right_0009
    { 4, 1973, 1290, 67, 166, -30, -90 }, // genie_ph1_sphinx_cat_split_left_0007
    { 4, 1973, 1792, 66, 163, -29, -88 }, // genie_ph1_sphinx_cat_split_left_0006
    { 5, 1982, 724, 63, 163, -30, -88 }, // genie_ph1_sphinx_cat_split_left_0005
    { 4, 1973, 1290, 67, 166, -30, -90 }, // genie_ph1_sphinx_cat_split_left_0007
    { 2, 1145, 1219, 64, 163, -28, -87 }, // genie_ph1_sphinx_cat_split_left_0008
    { 4, 1973, 1625, 68, 165, -28, -88 }, // genie_ph1_sphinx_cat_split_left_0009
    { 4, 1903, 1290, 67, 166, -34, -90 }, // genie_ph1_sphinx_cat_split_right_0007
    { 5, 1982, 394, 64, 163, -32, -88 }, // genie_ph1_sphinx_cat_split_right_0006
    { 5, 1982, 889, 63, 163, -30, -88 }, // genie_ph1_sphinx_cat_split_right_0005
    { 4, 1903, 1290, 67, 166, -34, -90 }, // genie_ph1_sphinx_cat_split_right_0007
    { 5, 1982, 559, 64, 163, -33, -87 }, // genie_ph1_sphinx_cat_split_right_0008
    { 3, 1980, 1692, 66, 165, -35, -88 }, // genie_ph1_sphinx_cat_split_right_0009
    { 4, 932, 1965, 57, 80, -29, -39 }, // genie_ph1_scarab_0001
    { 4, 1903, 1625, 52, 80, -26, -39 }, // genie_ph1_scarab_0002
    { 2, 644, 730, 42, 81, -24, -40 }, // genie_ph1_scarab_0003
    { 5, 1002, 1966, 38, 79, -23, -40 }, // genie_ph1_scarab_0004
    { 4, 2009, 775, 34, 80, -20, -39 }, // genie_ph1_scarab_0005
    { 2, 2007, 1607, 38, 81, -22, -40 }, // genie_ph1_scarab_0006
    { 2, 644, 645, 42, 83, -23, -42 }, // genie_ph1_scarab_0007
    { 7, 1994, 1597, 51, 77, -25, -38 }, // genie_ph1_scarab_0008
    { 4, 810, 1965, 59, 80, -30, -39 }, // genie_ph1_scarab_0009
    { 5, 837, 1971, 46, 75, -26, -36 }, // genie_ph1_scarab_0010
    { 4, 1996, 1026, 41, 80, -23, -39 }, // genie_ph1_scarab_0011
    { 4, 2006, 1458, 39, 79, -18, -40 }, // genie_ph1_scarab_0012
    { 4, 2006, 1539, 39, 79, -16, -38 }, // genie_ph1_scarab_0013
    { 3, 631, 1968, 38, 78, -17, -39 }, // genie_ph1_scarab_0014
    { 2, 644, 813, 42, 81, -20, -40 }, // genie_ph1_scarab_0015
    { 7, 1994, 1676, 51, 77, -24, -40 }, // genie_ph1_scarab_0016
    { 3, 679, 1877, 60, 80, -29, -39 }, // genie_ph1_scarab_pink_0001
    { 4, 991, 1965, 53, 80, -27, -39 }, // genie_ph1_scarab_pink_0002
    { 3, 1884, 1022, 42, 81, -24, -40 }, // genie_ph1_scarab_pink_0003
    { 4, 1996, 1108, 39, 79, -23, -40 }, // genie_ph1_scarab_pink_0004
    { 4, 2009, 857, 34, 79, -20, -38 }, // genie_ph1_scarab_pink_0005
    { 2, 2007, 1690, 38, 81, -22, -40 }, // genie_ph1_scarab_pink_0006
    { 3, 1113, 1963, 42, 81, -23, -42 }, // genie_ph1_scarab_pink_0007
    { 7, 1994, 1755, 51, 77, -25, -38 }, // genie_ph1_scarab_pink_0008
    { 4, 871, 1965, 59, 80, -30, -39 }, // genie_ph1_scarab_pink_0009
    { 7, 2000, 1913, 46, 75, -26, -36 }, // genie_ph1_scarab_pink_0010
    { 3, 2002, 1942, 44, 80, -23, -39 }, // genie_ph1_scarab_pink_0011
    { 2, 2007, 1524, 39, 81, -18, -40 }, // genie_ph1_scarab_pink_0012
    { 4, 1996, 1189, 39, 79, -16, -38 }, // genie_ph1_scarab_pink_0013
    { 5, 1042, 1966, 38, 79, -17, -40 }, // genie_ph1_scarab_pink_0014
    { 3, 2002, 1859, 42, 81, -20, -40 }, // genie_ph1_scarab_pink_0015
    { 7, 1992, 1834, 51, 77, -24, -40 }, // genie_ph1_scarab_pink_0016
    { 4, 1842, 524, 194, 249, -290, -134 }, // genie_ph1_skull_boil_0001
    { 4, 1842, 273, 196, 249, -291, -135 }, // genie_ph1_skull_boil_0002
    { 4, 1817, 775, 190, 249, -288, -134 }, // genie_ph1_skull_boil_0003
    { 4, 1842, 524, 194, 249, -290, -134 }, // genie_ph1_skull_boil_0001
    { 4, 1842, 273, 196, 249, -291, -135 }, // genie_ph1_skull_boil_0002
    { 4, 1817, 775, 190, 249, -288, -134 }, // genie_ph1_skull_boil_0003
    { 4, 1842, 524, 194, 249, -290, -134 }, // genie_ph1_skull_boil_0001
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 3, 1468, 1896, 333, 145, -305, -82 }, // genie_ph1_skull_flames_0001
    { 3, 1478, 1695, 500, 199, -318, -109 }, // genie_ph1_skull_flames_0002
    { 2, 1212, 1786, 573, 243, -332, -127 }, // genie_ph1_skull_flames_0003
    { 2, 2, 645, 640, 276, -341, -146 }, // genie_ph1_skull_flames_0004
    { 2, 694, 2, 690, 316, -338, -167 }, // genie_ph1_skull_flames_0005
    { 4, 1842, 273, 196, 249, -291, -135 }, // genie_ph1_skull_boil_0002
    { 4, 1817, 775, 190, 249, -288, -134 }, // genie_ph1_skull_boil_0003
    { 4, 1842, 524, 194, 249, -290, -134 }, // genie_ph1_skull_boil_0001
    { 4, 1842, 273, 196, 249, -291, -135 }, // genie_ph1_skull_boil_0002
    { 4, 1817, 775, 190, 249, -288, -134 }, // genie_ph1_skull_boil_0003
    { 4, 1842, 524, 194, 249, -290, -134 }, // genie_ph1_skull_boil_0001
    { 4, 1842, 273, 196, 249, -291, -135 }, // genie_ph1_skull_boil_0002
    { 2, 689, 623, 668, 316, -331, -162 }, // genie_ph1_skull_flames_0006
    { 2, 2, 326, 685, 317, -338, -168 }, // genie_ph1_skull_flames_0007
    { 2, 2, 2, 690, 322, -334, -167 }, // genie_ph1_skull_flames_0008
    { 2, 1386, 2, 655, 314, -334, -162 }, // genie_ph1_skull_flames_0009
    { 2, 694, 320, 687, 301, -330, -158 }, // genie_ph1_skull_flames_0010
    { 2, 1386, 318, 649, 305, -331, -161 }, // genie_ph1_skull_flames_0011
    { 2, 694, 2, 690, 316, -338, -167 }, // genie_ph1_skull_flames_0005
    { 15, 2, 1122, 244, 180, -124, -87 }, // genie_ph1_pillar_a_0001
    { 15, 248, 1290, 243, 182, -125, -88 }, // genie_ph1_pillar_a_0002
    { 15, 1491, 747, 244, 183, -125, -88 }, // genie_ph1_pillar_a_0003
    { 15, 498, 370, 245, 183, -125, -89 }, // genie_ph1_pillar_a_0004
    { 15, 1743, 376, 246, 184, -125, -88 }, // genie_ph1_pillar_a_0005
    { 15, 747, 184, 246, 183, -126, -88 }, // genie_ph1_pillar_a_0006
    { 15, 251, 2, 247, 180, -128, -87 }, // genie_ph1_pillar_a_0007
    { 15, 995, 553, 246, 181, -126, -88 }, // genie_ph1_pillar_a_0008
    { 15, 250, 553, 245, 183, -125, -88 }, // genie_ph1_pillar_a_0009
    { 15, 2, 1304, 243, 182, -124, -88 }, // genie_ph1_pillar_a_0010
    { 15, 743, 920, 244, 182, -124, -89 }, // genie_ph1_pillar_a_0011
    { 15, 2, 739, 245, 180, -124, -87 }, // genie_ph1_pillar_a_0012
    { 15, 745, 554, 245, 182, -125, -88 }, // genie_ph1_pillar_a_0013
    { 15, 493, 1458, 242, 182, -123, -88 }, // genie_ph1_pillar_a_0014
    { 14, 502, 1598, 247, 183, -123, -88 }, // genie_ph1_pillar_a_0015
    { 14, 2, 1004, 249, 181, -127, -87 }, // genie_ph1_pillar_a_0016
    { 15, 1483, 1104, 243, 181, -123, -87 }, // genie_ph1_pillar_a_0017
    { 15, 500, 2, 247, 180, -124, -87 }, // genie_ph1_pillar_a_0018
    { 15, 995, 369, 246, 182, -126, -88 }, // genie_ph1_pillar_a_0019
    { 14, 1258, 1250, 248, 182, -127, -88 }, // genie_ph1_pillar_a_0020
    { 15, 1744, 2, 246, 185, -126, -88 }, // genie_ph1_pillar_a_0021
    { 14, 1609, 731, 249, 181, -129, -88 }, // genie_ph1_pillar_a_0022
    { 15, 249, 738, 245, 181, -125, -88 }, // genie_ph1_pillar_a_0023
    { 15, 251, 184, 246, 184, -125, -89 }, // genie_ph1_pillar_a_0024
    { 15, 2, 921, 244, 199, -124, -89 }, // genie_ph1_pillar_a_0025
    { 14, 1503, 1634, 247, 181, -127, -87 }, // genie_ph1_pillar_a_0026
    { 14, 751, 1688, 247, 182, -127, -87 }, // genie_ph1_pillar_a_0027
    { 15, 1744, 189, 246, 185, -125, -89 }, // genie_ph1_pillar_a_0028
    { 14, 1752, 1814, 247, 181, -125, -87 }, // genie_ph1_pillar_a_0029
    { 14, 1000, 1833, 247, 182, -127, -87 }, // genie_ph1_pillar_a_0030
    { 14, 252, 1648, 247, 183, -127, -89 }, // genie_ph1_pillar_a_0031
    { 15, 496, 739, 245, 178, -125, -87 }, // genie_ph1_pillar_a_0032
    { 14, 504, 1065, 249, 180, -126, -87 }, // dark_genie_ph1_pillar_a_0001
    { 15, 1239, 911, 244, 183, -125, -88 }, // dark_genie_ph1_pillar_a_0002
    { 15, 1243, 544, 246, 182, -127, -88 }, // dark_genie_ph1_pillar_a_0003
    { 14, 2, 819, 249, 183, -126, -89 }, // dark_genie_ph1_pillar_a_0004
    { 14, 1498, 1817, 247, 181, -126, -88 }, // dark_genie_ph1_pillar_a_0005
    { 15, 1495, 191, 246, 185, -126, -88 }, // dark_genie_ph1_pillar_a_0006
    { 15, 749, 2, 247, 180, -127, -87 }, // dark_genie_ph1_pillar_a_0007
    { 14, 759, 782, 249, 182, -126, -88 }, // dark_genie_ph1_pillar_a_0008
    { 14, 2, 1556, 248, 180, -125, -88 }, // dark_genie_ph1_pillar_a_0009
    { 15, 1491, 563, 246, 182, -126, -88 }, // dark_genie_ph1_pillar_a_0010
    { 14, 1765, 914, 248, 183, -126, -89 }, // dark_genie_ph1_pillar_a_0011
    { 14, 2, 636, 250, 181, -126, -87 }, // dark_genie_ph1_pillar_a_0012
    { 14, 1674, 546, 249, 183, -127, -88 }, // dark_genie_ph1_pillar_a_0013
    { 14, 1263, 897, 249, 181, -125, -88 }, // dark_genie_ph1_pillar_a_0014
    { 14, 2, 1738, 247, 183, -123, -88 }, // dark_genie_ph1_pillar_a_0015
    { 15, 995, 184, 246, 183, -125, -87 }, // dark_genie_ph1_pillar_a_0016
    { 14, 1249, 1833, 247, 182, -125, -87 }, // dark_genie_ph1_pillar_a_0017
    { 14, 251, 1833, 247, 183, -127, -87 }, // dark_genie_ph1_pillar_a_0018
    { 14, 1010, 925, 249, 181, -126, -88 }, // dark_genie_ph1_pillar_a_0019
    { 14, 917, 240, 251, 182, -127, -88 }, // dark_genie_ph1_pillar_a_0020
    { 14, 1358, 712, 249, 183, -126, -88 }, // dark_genie_ph1_pillar_a_0021
    { 14, 505, 881, 249, 182, -126, -88 }, // dark_genie_ph1_pillar_a_0022
    { 14, 1422, 529, 250, 181, -127, -88 }, // dark_genie_ph1_pillar_a_0023
    { 14, 348, 158, 251, 184, -127, -89 }, // dark_genie_ph1_pillar_a_0024
    { 14, 253, 1264, 248, 199, -126, -89 }, // dark_genie_ph1_pillar_a_0025
    { 14, 500, 1833, 247, 183, -125, -87 }, // dark_genie_ph1_pillar_a_0026
    { 14, 1106, 558, 250, 180, -127, -87 }, // dark_genie_ph1_pillar_a_0027
    { 14, 2, 278, 251, 184, -127, -89 }, // dark_genie_ph1_pillar_a_0028
    { 15, 2, 2, 247, 181, -125, -87 }, // dark_genie_ph1_pillar_a_0029
    { 15, 998, 2, 247, 180, -127, -87 }, // dark_genie_ph1_pillar_a_0030
    { 14, 508, 525, 250, 183, -127, -89 }, // dark_genie_ph1_pillar_a_0031
    { 14, 1514, 914, 249, 179, -126, -87 }, // dark_genie_ph1_pillar_a_0032
    { 16, 225, 1864, 221, 167, -113, -88 }, // genie_ph1_pillar_b_0001
    { 16, 2, 1579, 221, 168, -113, -88 }, // genie_ph1_pillar_b_0002
    { 16, 448, 1863, 221, 166, -113, -87 }, // genie_ph1_pillar_b_0003
    { 16, 1400, 679, 226, 193, -115, -87 }, // genie_ph1_pillar_b_0004
    { 17, 1093, 1019, 214, 163, -109, -86 }, // genie_ph1_pillar_b_0005
    { 17, 660, 516, 217, 166, -111, -88 }, // genie_ph1_pillar_b_0006
    { 17, 439, 856, 214, 168, -109, -88 }, // genie_ph1_pillar_b_0007
    { 17, 1764, 2, 218, 168, -111, -88 }, // genie_ph1_pillar_b_0008
    { 17, 217, 1198, 213, 167, -109, -87 }, // genie_ph1_pillar_b_0009
    { 17, 881, 514, 217, 167, -111, -88 }, // genie_ph1_pillar_b_0010
    { 17, 2, 2, 219, 166, -112, -87 }, // genie_ph1_pillar_b_0011
    { 16, 695, 893, 225, 166, -116, -87 }, // genie_ph1_pillar_b_0012
    { 17, 1324, 2, 218, 169, -111, -89 }, // genie_ph1_pillar_b_0013
    { 16, 2, 1407, 223, 170, -114, -89 }, // genie_ph1_pillar_b_0014
    { 16, 1372, 1041, 221, 168, -113, -88 }, // genie_ph1_pillar_b_0015
    { 16, 466, 857, 227, 170, -116, -89 }, // genie_ph1_pillar_b_0016
    { 16, 235, 680, 230, 169, -118, -89 }, // genie_ph1_pillar_b_0017
    { 16, 1661, 171, 234, 169, -121, -89 }, // genie_ph1_pillar_b_0018
    { 15, 246, 1658, 240, 167, -124, -88 }, // genie_ph1_pillar_b_0019
    { 15, 1728, 1286, 242, 167, -126, -88 }, // genie_ph1_pillar_b_0020
    { 15, 488, 1812, 238, 170, -123, -90 }, // genie_ph1_pillar_b_0021
    { 15, 728, 1827, 238, 167, -123, -87 }, // genie_ph1_pillar_b_0022
    { 15, 1226, 1617, 236, 168, -121, -88 }, // genie_ph1_pillar_b_0023
    { 15, 2, 1672, 239, 168, -124, -88 }, // genie_ph1_pillar_b_0024
    { 15, 968, 1827, 237, 169, -123, -89 }, // genie_ph1_pillar_b_0025
    { 15, 1683, 1799, 235, 170, -120, -90 }, // genie_ph1_pillar_b_0026
    { 15, 1711, 1626, 235, 171, -122, -89 }, // genie_ph1_pillar_b_0027
    { 16, 1652, 511, 233, 166, -121, -87 }, // genie_ph1_pillar_b_0028
    { 16, 1652, 342, 233, 167, -120, -87 }, // genie_ph1_pillar_b_0029
    { 16, 947, 173, 233, 168, -122, -88 }, // genie_ph1_pillar_b_0030
    { 16, 939, 681, 228, 166, -117, -88 }, // genie_ph1_pillar_b_0031
    { 16, 463, 1029, 225, 165, -115, -87 }, // genie_ph1_pillar_b_0032
    { 16, 448, 1694, 221, 167, -113, -88 }, // dark_genie_ph1_pillar_b_0001
    { 16, 2, 1749, 221, 168, -113, -88 }, // dark_genie_ph1_pillar_b_0002
    { 16, 1595, 1192, 221, 166, -113, -87 }, // dark_genie_ph1_pillar_b_0003
    { 16, 1169, 848, 226, 191, -115, -88 }, // dark_genie_ph1_pillar_b_0004
    { 17, 874, 1026, 214, 163, -109, -86 }, // dark_genie_ph1_pillar_b_0005
    { 17, 440, 517, 217, 166, -111, -88 }, // dark_genie_ph1_pillar_b_0006
    { 17, 220, 857, 214, 168, -109, -88 }, // dark_genie_ph1_pillar_b_0007
    { 17, 1764, 172, 218, 168, -111, -88 }, // dark_genie_ph1_pillar_b_0008
    { 17, 2, 1364, 213, 167, -109, -87 }, // dark_genie_ph1_pillar_b_0009
    { 17, 1757, 512, 217, 168, -111, -88 }, // dark_genie_ph1_pillar_b_0010
    { 17, 223, 2, 219, 166, -112, -87 }, // dark_genie_ph1_pillar_b_0011
    { 16, 922, 1018, 224, 166, -115, -87 }, // dark_genie_ph1_pillar_b_0012
    { 17, 1544, 2, 218, 169, -111, -89 }, // dark_genie_ph1_pillar_b_0013
    { 16, 916, 1186, 222, 170, -113, -89 }, // dark_genie_ph1_pillar_b_0014
    { 16, 225, 1694, 221, 168, -113, -88 }, // dark_genie_ph1_pillar_b_0015
    { 16, 234, 1021, 227, 170, -116, -89 }, // dark_genie_ph1_pillar_b_0016
    { 16, 470, 514, 230, 170, -118, -89 }, // dark_genie_ph1_pillar_b_0017
    { 16, 476, 173, 234, 169, -121, -89 }, // dark_genie_ph1_pillar_b_0018
    { 15, 491, 1642, 240, 168, -124, -88 }, // dark_genie_ph1_pillar_b_0019
    { 15, 1479, 1287, 242, 167, -126, -88 }, // dark_genie_ph1_pillar_b_0020
    { 15, 243, 1827, 238, 170, -123, -90 }, // dark_genie_ph1_pillar_b_0021
    { 15, 2, 1842, 238, 168, -123, -87 }, // dark_genie_ph1_pillar_b_0022
    { 15, 1207, 1787, 236, 168, -121, -88 }, // dark_genie_ph1_pillar_b_0023
    { 15, 733, 1658, 239, 167, -124, -88 }, // dark_genie_ph1_pillar_b_0024
    { 15, 1723, 1455, 237, 169, -123, -89 }, // dark_genie_ph1_pillar_b_0025
    { 16, 2, 2, 235, 170, -120, -90 }, // dark_genie_ph1_pillar_b_0026
    { 16, 239, 2, 235, 170, -122, -89 }, // dark_genie_ph1_pillar_b_0027
    { 16, 238, 344, 233, 166, -121, -87 }, // dark_genie_ph1_pillar_b_0028
    { 16, 1182, 510, 233, 167, -120, -87 }, // dark_genie_ph1_pillar_b_0029
    { 16, 1182, 340, 233, 168, -122, -88 }, // dark_genie_ph1_pillar_b_0030
    { 16, 699, 725, 228, 166, -117, -88 }, // dark_genie_ph1_pillar_b_0031
    { 16, 231, 1193, 225, 165, -115, -87 }, // dark_genie_ph1_pillar_b_0032
    { 16, 707, 513, 230, 210, -110, -89 }, // genie_ph1_pillar_c_0001
    { 16, 1170, 679, 228, 167, -110, -88 }, // genie_ph1_pillar_c_0002
    { 16, 1424, 2, 235, 167, -112, -88 }, // genie_ph1_pillar_c_0003
    { 14, 755, 1149, 249, 166, -128, -88 }, // genie_ph1_pillar_c_0004
    { 14, 749, 1872, 247, 167, -127, -88 }, // genie_ph1_pillar_c_0005
    { 15, 1229, 1449, 242, 166, -124, -88 }, // genie_ph1_pillar_c_0006
    { 14, 1508, 1280, 248, 167, -125, -89 }, // genie_ph1_pillar_c_0007
    { 14, 2, 464, 251, 170, -127, -90 }, // genie_ph1_pillar_c_0008
    { 15, 1237, 1096, 244, 168, -125, -90 }, // genie_ph1_pillar_c_0009
    { 15, 1485, 932, 244, 170, -125, -91 }, // genie_ph1_pillar_c_0010
    { 15, 496, 919, 245, 169, -124, -89 }, // genie_ph1_pillar_c_0011
    { 14, 1762, 1273, 248, 170, -126, -91 }, // genie_ph1_pillar_c_0012
    { 15, 1737, 929, 244, 171, -125, -91 }, // genie_ph1_pillar_c_0013
    { 16, 712, 173, 233, 169, -126, -90 }, // genie_ph1_pillar_c_0014
    { 15, 1473, 1456, 236, 169, -128, -89 }, // genie_ph1_pillar_c_0015
    { 16, 238, 174, 234, 168, -127, -88 }, // genie_ph1_pillar_c_0016
    { 16, 939, 513, 229, 166, -125, -87 }, // genie_ph1_pillar_c_0017
    { 16, 1417, 510, 233, 167, -126, -87 }, // genie_ph1_pillar_c_0018
    { 16, 2, 728, 230, 169, -125, -87 }, // genie_ph1_pillar_c_0019
    { 16, 2, 345, 232, 169, -123, -88 }, // genie_ph1_pillar_c_0020
    { 16, 929, 849, 225, 167, -119, -88 }, // genie_ph1_pillar_c_0021
    { 16, 1140, 1214, 221, 165, -115, -87 }, // genie_ph1_pillar_c_0022
    { 16, 892, 1871, 219, 168, -114, -88 }, // genie_ph1_pillar_c_0023
    { 16, 1555, 1717, 219, 167, -112, -88 }, // genie_ph1_pillar_c_0024
    { 17, 1097, 685, 215, 165, -110, -87 }, // genie_ph1_pillar_c_0025
    { 17, 884, 174, 218, 167, -111, -88 }, // genie_ph1_pillar_c_0026
    { 16, 684, 1229, 222, 167, -113, -88 }, // genie_ph1_pillar_c_0027
    { 16, 690, 1061, 224, 166, -112, -87 }, // genie_ph1_pillar_c_0028
    { 16, 228, 1360, 224, 163, -109, -86 }, // genie_ph1_pillar_c_0029
    { 16, 236, 512, 232, 166, -112, -87 }, // genie_ph1_pillar_c_0030
    { 16, 473, 344, 232, 168, -112, -88 }, // genie_ph1_pillar_c_0031
    { 16, 234, 851, 230, 168, -111, -88 }, // genie_ph1_pillar_c_0032
    { 16, 2, 516, 231, 210, -110, -89 }, // dark_genie_ph1_pillar_c_0001
    { 16, 707, 344, 231, 167, -110, -88 }, // dark_genie_ph1_pillar_c_0002
    { 16, 1661, 2, 235, 167, -112, -88 }, // dark_genie_ph1_pillar_c_0003
    { 14, 504, 1247, 249, 166, -128, -88 }, // dark_genie_ph1_pillar_c_0004
    { 14, 1007, 1108, 249, 167, -127, -88 }, // dark_genie_ph1_pillar_c_0005
    { 15, 1247, 2, 247, 167, -126, -88 }, // dark_genie_ph1_pillar_c_0006
    { 14, 1520, 359, 251, 168, -128, -89 }, // dark_genie_ph1_pillar_c_0007
    { 14, 1520, 187, 251, 170, -127, -90 }, // dark_genie_ph1_pillar_c_0008
    { 14, 1261, 1080, 249, 168, -127, -90 }, // dark_genie_ph1_pillar_c_0009
    { 14, 760, 610, 250, 170, -127, -91 }, // dark_genie_ph1_pillar_c_0010
    { 14, 507, 710, 250, 169, -126, -89 }, // dark_genie_ph1_pillar_c_0011
    { 14, 1773, 187, 251, 170, -128, -91 }, // dark_genie_ph1_pillar_c_0012
    { 14, 1762, 1099, 248, 172, -126, -91 }, // dark_genie_ph1_pillar_c_0013
    { 16, 2, 174, 234, 169, -127, -90 }, // dark_genie_ph1_pillar_c_0014
    { 16, 476, 2, 235, 169, -127, -89 }, // dark_genie_ph1_pillar_c_0015
    { 15, 1445, 1787, 236, 168, -129, -88 }, // dark_genie_ph1_pillar_c_0016
    { 16, 2, 899, 230, 166, -126, -87 }, // dark_genie_ph1_pillar_c_0017
    { 16, 1424, 171, 235, 167, -128, -87 }, // dark_genie_ph1_pillar_c_0018
    { 16, 467, 686, 230, 169, -125, -87 }, // dark_genie_ph1_pillar_c_0019
    { 16, 947, 343, 233, 168, -124, -88 }, // dark_genie_ph1_pillar_c_0020
    { 16, 2, 1067, 227, 167, -121, -88 }, // dark_genie_ph1_pillar_c_0021
    { 16, 1397, 874, 223, 165, -117, -87 }, // dark_genie_ph1_pillar_c_0022
    { 16, 1776, 1699, 219, 167, -114, -88 }, // dark_genie_ph1_pillar_c_0023
    { 16, 1776, 1868, 219, 167, -112, -88 }, // dark_genie_ph1_pillar_c_0024
    { 17, 1097, 852, 215, 165, -110, -87 }, // dark_genie_ph1_pillar_c_0025
    { 17, 1104, 174, 218, 167, -111, -88 }, // dark_genie_ph1_pillar_c_0026
    { 16, 1628, 850, 223, 167, -114, -88 }, // dark_genie_ph1_pillar_c_0027
    { 16, 458, 1196, 224, 166, -111, -87 }, // dark_genie_ph1_pillar_c_0028
    { 15, 974, 1661, 225, 163, -109, -86 }, // dark_genie_ph1_pillar_c_0029
    { 16, 1187, 172, 235, 166, -112, -87 }, // dark_genie_ph1_pillar_c_0030
    { 16, 1187, 2, 235, 168, -112, -88 }, // dark_genie_ph1_pillar_c_0031
    { 16, 1417, 340, 233, 168, -111, -88 }, // dark_genie_ph1_pillar_c_0032
    { 15, 991, 918, 244, 183, -125, -88 }, // genie_ph1_pillar_d_0001
    { 15, 1243, 359, 246, 183, -126, -89 }, // genie_ph1_pillar_d_0002
    { 15, 985, 1290, 242, 183, -123, -89 }, // genie_ph1_pillar_d_0003
    { 15, 494, 1090, 244, 181, -125, -88 }, // genie_ph1_pillar_d_0004
    { 15, 989, 1103, 243, 185, -125, -89 }, // genie_ph1_pillar_d_0005
    { 15, 740, 1104, 243, 185, -127, -90 }, // genie_ph1_pillar_d_0006
    { 14, 1256, 1434, 247, 185, -128, -90 }, // genie_ph1_pillar_d_0007
    { 15, 992, 736, 245, 180, -124, -87 }, // genie_ph1_pillar_d_0008
    { 14, 1758, 1445, 247, 183, -126, -88 }, // genie_ph1_pillar_d_0009
    { 14, 2, 1369, 248, 185, -125, -89 }, // genie_ph1_pillar_d_0010
    { 15, 1731, 1102, 243, 182, -124, -88 }, // genie_ph1_pillar_d_0011
    { 15, 497, 555, 245, 182, -124, -88 }, // genie_ph1_pillar_d_0012
    { 15, 737, 1476, 241, 180, -121, -87 }, // genie_ph1_pillar_d_0013
    { 15, 247, 1474, 242, 182, -122, -87 }, // genie_ph1_pillar_d_0014
    { 15, 1234, 1266, 243, 181, -121, -88 }, // genie_ph1_pillar_d_0015
    { 15, 248, 921, 244, 184, -122, -89 }, // genie_ph1_pillar_d_0016
    { 14, 1005, 1461, 247, 185, -125, -89 }, // genie_ph1_pillar_d_0017
    { 15, 1247, 171, 246, 186, -124, -89 }, // genie_ph1_pillar_d_0018
    { 15, 1496, 2, 246, 187, -125, -89 }, // genie_ph1_pillar_d_0019
    { 15, 1491, 378, 246, 183, -125, -88 }, // genie_ph1_pillar_d_0020
    { 15, 2, 1488, 242, 182, -123, -88 }, // genie_ph1_pillar_d_0021
    { 17, 662, 175, 218, 166, -111, -88 }, // genie_ph1_pillar_d_0022
    { 15, 1739, 562, 246, 183, -126, -88 }, // genie_ph1_pillar_d_0023
    { 14, 255, 528, 250, 182, -129, -88 }, // genie_ph1_pillar_d_0024
    { 15, 1243, 728, 246, 181, -126, -88 }, // genie_ph1_pillar_d_0025
    { 15, 744, 738, 245, 180, -127, -88 }, // genie_ph1_pillar_d_0026
    { 14, 1012, 740, 249, 183, -127, -90 }, // genie_ph1_pillar_d_0027
    { 14, 1754, 1630, 247, 182, -127, -88 }, // genie_ph1_pillar_d_0028
    { 14, 253, 1082, 249, 180, -128, -87 }, // genie_ph1_pillar_d_0029
    { 14, 503, 1415, 248, 181, -127, -87 }, // genie_ph1_pillar_d_0030
    { 14, 254, 712, 249, 184, -126, -89 }, // genie_ph1_pillar_d_0031
    { 14, 753, 1501, 247, 185, -126, -89 }, // genie_ph1_pillar_d_0032
    { 14, 1505, 1449, 247, 183, -125, -88 }, // dark_genie_ph1_pillar_d_0001
    { 15, 747, 369, 246, 183, -126, -89 }, // dark_genie_ph1_pillar_d_0002
    { 15, 2, 554, 245, 183, -125, -89 }, // dark_genie_ph1_pillar_d_0003
    { 14, 252, 1465, 248, 181, -126, -88 }, // dark_genie_ph1_pillar_d_0004
    { 15, 739, 1291, 242, 183, -124, -89 }, // dark_genie_ph1_pillar_d_0005
    { 15, 983, 1475, 241, 184, -125, -90 }, // dark_genie_ph1_pillar_d_0006
    { 15, 2, 185, 246, 184, -128, -90 }, // dark_genie_ph1_pillar_d_0007
    { 14, 2, 1187, 249, 180, -125, -87 }, // dark_genie_ph1_pillar_d_0008
    { 15, 494, 1273, 243, 183, -126, -88 }, // dark_genie_ph1_pillar_d_0009
    { 14, 1512, 1095, 248, 183, -125, -89 }, // dark_genie_ph1_pillar_d_0010
    { 14, 1006, 1277, 248, 182, -126, -88 }, // dark_genie_ph1_pillar_d_0011
    { 15, 250, 370, 246, 181, -125, -88 }, // dark_genie_ph1_pillar_d_0012
    { 15, 248, 1107, 244, 181, -121, -87 }, // dark_genie_ph1_pillar_d_0013
    { 15, 1737, 747, 244, 180, -124, -87 }, // dark_genie_ph1_pillar_d_0014
    { 14, 755, 1317, 248, 182, -123, -88 }, // dark_genie_ph1_pillar_d_0015
    { 14, 1170, 372, 250, 184, -125, -89 }, // dark_genie_ph1_pillar_d_0016
    { 14, 1254, 1621, 247, 183, -123, -89 }, // dark_genie_ph1_pillar_d_0017
    { 14, 1267, 2, 251, 183, -127, -89 }, // dark_genie_ph1_pillar_d_0018
    { 15, 499, 184, 246, 184, -125, -89 }, // dark_genie_ph1_pillar_d_0019
    { 14, 1520, 2, 251, 183, -127, -88 }, // dark_genie_ph1_pillar_d_0020
    { 14, 1002, 1648, 247, 183, -125, -88 }, // dark_genie_ph1_pillar_d_0021
    { 17, 2, 343, 218, 166, -111, -88 }, // dark_genie_ph1_pillar_d_0022
    { 14, 1773, 2, 251, 183, -128, -88 }, // dark_genie_ph1_pillar_d_0023
    { 14, 661, 157, 254, 182, -130, -88 }, // dark_genie_ph1_pillar_d_0024
    { 14, 601, 341, 251, 182, -128, -88 }, // dark_genie_ph1_pillar_d_0025
    { 14, 253, 898, 249, 182, -127, -88 }, // dark_genie_ph1_pillar_d_0026
    { 14, 1267, 187, 251, 183, -129, -90 }, // dark_genie_ph1_pillar_d_0027
    { 14, 255, 344, 251, 182, -127, -88 }, // dark_genie_ph1_pillar_d_0028
    { 15, 2, 371, 246, 181, -126, -87 }, // dark_genie_ph1_pillar_d_0029
    { 14, 756, 966, 249, 181, -126, -87 }, // dark_genie_ph1_pillar_d_0030
    { 14, 1773, 359, 250, 185, -126, -89 }, // dark_genie_ph1_pillar_d_0031
    { 14, 854, 424, 250, 184, -126, -89 }, // dark_genie_ph1_pillar_d_0032
    { 16, 900, 1529, 219, 169, -112, -89 }, // genie_ph1_pillar_e_0001
    { 17, 1100, 514, 216, 169, -110, -90 }, // genie_ph1_pillar_e_0002
    { 16, 454, 1364, 222, 167, -113, -88 }, // genie_ph1_pillar_e_0003
    { 17, 444, 2, 218, 171, -112, -90 }, // genie_ph1_pillar_e_0004
    { 16, 713, 2, 235, 169, -113, -89 }, // genie_ph1_pillar_e_0005
    { 17, 877, 854, 214, 170, -110, -90 }, // genie_ph1_pillar_e_0006
    { 16, 671, 1569, 219, 169, -112, -89 }, // genie_ph1_pillar_e_0007
    { 16, 1622, 1019, 222, 171, -113, -90 }, // genie_ph1_pillar_e_0008
    { 16, 1628, 679, 223, 169, -114, -89 }, // genie_ph1_pillar_e_0009
    { 17, 2, 170, 218, 171, -112, -90 }, // genie_ph1_pillar_e_0010
    { 17, 221, 516, 217, 169, -111, -89 }, // genie_ph1_pillar_e_0011
    { 16, 1595, 1360, 220, 167, -112, -88 }, // genie_ph1_pillar_e_0012
    { 16, 908, 1358, 220, 169, -113, -89 }, // genie_ph1_pillar_e_0013
    { 17, 1324, 173, 218, 168, -111, -88 }, // genie_ph1_pillar_e_0014
    { 16, 1113, 1700, 219, 168, -112, -89 }, // genie_ph1_pillar_e_0015
    { 17, 884, 2, 218, 170, -111, -90 }, // genie_ph1_pillar_e_0016
    { 17, 1544, 173, 218, 168, -111, -88 }, // genie_ph1_pillar_e_0017
    { 17, 879, 683, 216, 169, -110, -89 }, // genie_ph1_pillar_e_0018
    { 17, 222, 343, 217, 171, -111, -90 }, // genie_ph1_pillar_e_0019
    { 17, 1754, 682, 215, 172, -110, -90 }, // genie_ph1_pillar_e_0020
    { 17, 222, 170, 218, 171, -111, -90 }, // genie_ph1_pillar_e_0021
    { 17, 1535, 683, 215, 168, -110, -89 }, // genie_ph1_pillar_e_0022
    { 17, 2, 1025, 214, 167, -109, -88 }, // genie_ph1_pillar_e_0023
    { 17, 2, 684, 217, 169, -111, -89 }, // genie_ph1_pillar_e_0024
    { 16, 1113, 1870, 219, 168, -112, -88 }, // genie_ph1_pillar_e_0025
    { 17, 1318, 514, 216, 167, -111, -88 }, // genie_ph1_pillar_e_0026
    { 17, 221, 687, 216, 168, -110, -89 }, // genie_ph1_pillar_e_0027
    { 16, 1363, 1379, 220, 166, -112, -88 }, // genie_ph1_pillar_e_0028
    { 17, 2, 1194, 213, 168, -109, -89 }, // genie_ph1_pillar_e_0029
    { 17, 881, 343, 217, 169, -111, -88 }, // genie_ph1_pillar_e_0030
    { 16, 1585, 1529, 219, 168, -112, -89 }, // genie_ph1_pillar_e_0031
    { 16, 1372, 1211, 221, 166, -112, -88 }, // genie_ph1_pillar_e_0032
    { 16, 671, 1740, 219, 169, -112, -89 }, // dark_genie_ph1_pillar_e_0001
    { 17, 659, 684, 216, 169, -110, -90 }, // dark_genie_ph1_pillar_e_0002
    { 16, 227, 1525, 222, 167, -113, -88 }, // dark_genie_ph1_pillar_e_0003
    { 17, 2, 511, 217, 171, -111, -90 }, // dark_genie_ph1_pillar_e_0004
    { 16, 950, 2, 235, 169, -113, -89 }, // dark_genie_ph1_pillar_e_0005
    { 17, 658, 855, 214, 170, -110, -90 }, // dark_genie_ph1_pillar_e_0006
    { 16, 892, 1700, 219, 169, -112, -89 }, // dark_genie_ph1_pillar_e_0007
    { 16, 1148, 1041, 222, 171, -113, -90 }, // dark_genie_ph1_pillar_e_0008
    { 16, 2, 1236, 224, 169, -115, -89 }, // dark_genie_ph1_pillar_e_0009
    { 17, 662, 343, 217, 171, -111, -90 }, // dark_genie_ph1_pillar_e_0010
    { 17, 1100, 343, 217, 169, -111, -89 }, // dark_genie_ph1_pillar_e_0011
    { 16, 1817, 1360, 220, 167, -112, -88 }, // dark_genie_ph1_pillar_e_0012
    { 16, 678, 1398, 220, 169, -113, -89 }, // dark_genie_ph1_pillar_e_0013
    { 17, 1764, 342, 218, 168, -111, -88 }, // dark_genie_ph1_pillar_e_0014
    { 16, 1352, 1547, 219, 168, -112, -89 }, // dark_genie_ph1_pillar_e_0015
    { 17, 1104, 2, 218, 170, -111, -90 }, // dark_genie_ph1_pillar_e_0016
    { 17, 442, 175, 218, 167, -111, -88 }, // dark_genie_ph1_pillar_e_0017
    { 17, 440, 685, 216, 169, -110, -89 }, // dark_genie_ph1_pillar_e_0018
    { 17, 441, 344, 217, 171, -111, -90 }, // dark_genie_ph1_pillar_e_0019
    { 17, 1318, 683, 215, 172, -110, -90 }, // dark_genie_ph1_pillar_e_0020
    { 17, 664, 2, 218, 171, -111, -90 }, // dark_genie_ph1_pillar_e_0021
    { 17, 1535, 853, 215, 168, -110, -89 }, // dark_genie_ph1_pillar_e_0022
    { 17, 1314, 857, 214, 167, -109, -88 }, // dark_genie_ph1_pillar_e_0023
    { 17, 1319, 343, 217, 169, -111, -89 }, // dark_genie_ph1_pillar_e_0024
    { 16, 1806, 1529, 219, 168, -112, -88 }, // dark_genie_ph1_pillar_e_0025
    { 17, 1536, 514, 216, 167, -111, -88 }, // dark_genie_ph1_pillar_e_0026
    { 17, 2, 855, 216, 168, -110, -89 }, // dark_genie_ph1_pillar_e_0027
    { 16, 1130, 1381, 220, 166, -112, -88 }, // dark_genie_ph1_pillar_e_0028
    { 17, 218, 1027, 213, 169, -109, -89 }, // dark_genie_ph1_pillar_e_0029
    { 17, 1538, 343, 217, 169, -111, -88 }, // dark_genie_ph1_pillar_e_0030
    { 16, 1334, 1717, 219, 168, -112, -89 }, // dark_genie_ph1_pillar_e_0031
    { 16, 1818, 1192, 221, 166, -113, -88 }, // dark_genie_ph1_pillar_e_0032
    { 17, 436, 1026, 213, 203, -89, -91 }, // genie_ph1_pillar_face_explode_0001
    { 13, 1761, 1457, 232, 255, -117, -115 }, // genie_ph1_pillar_face_explode_0002
    { 14, 974, 2, 291, 236, -155, -119 }, // genie_ph1_pillar_face_explode_0003
    { 14, 2, 2, 344, 274, -186, -130 }, // genie_ph1_pillar_face_explode_0004
    { 13, 1361, 1457, 398, 319, -220, -144 }, // genie_ph1_pillar_face_explode_0005
    { 13, 970, 2, 436, 352, -238, -151 }, // genie_ph1_pillar_face_explode_0006
    { 13, 482, 2, 486, 391, -266, -159 }, // genie_ph1_pillar_face_explode_0007
    { 13, 1414, 1128, 419, 327, -254, -167 }, // genie_ph1_pillar_face_explode_0008
    { 13, 964, 395, 447, 417, -275, -179 }, // genie_ph1_pillar_face_explode_0009
    { 13, 961, 1366, 398, 386, -214, -175 }, // genie_ph1_pillar_face_explode_0010
    { 13, 1413, 425, 430, 423, -230, -182 }, // genie_ph1_pillar_face_explode_0011
    { 13, 952, 998, 460, 366, -245, -187 }, // genie_ph1_pillar_face_explode_0012
    { 13, 2, 1510, 492, 395, -263, -194 }, // genie_ph1_pillar_face_explode_0013
    { 13, 1414, 2, 457, 421, -274, -198 }, // genie_ph1_pillar_face_explode_0014
    { 13, 483, 998, 467, 419, -282, -201 }, // genie_ph1_pillar_face_explode_0015
    { 13, 483, 700, 475, 296, -288, -199 }, // genie_ph1_pillar_face_explode_0016
    { 13, 482, 395, 480, 303, -291, -199 }, // genie_ph1_pillar_face_explode_0017
    { 13, 496, 1419, 463, 381, -273, -201 }, // genie_ph1_pillar_face_explode_0018
    { 13, 1414, 850, 424, 276, -235, -204 }, // genie_ph1_pillar_face_explode_0019
    { 13, 961, 1778, 352, 268, -165, -204 }, // genie_ph1_pillar_face_explode_0020
    { 13, 496, 1802, 352, 221, -164, -167 }, // genie_ph1_pillar_face_explode_0021
    { 13, 960, 850, 322, 145, -136, -168 }, // genie_ph1_pillar_face_explode_0022
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 13, 2, 2, 92, 752, -40, -45 }, // genie_pillar_sawblade_0001
    { 13, 377, 2, 103, 740, -43, -37 }, // genie_pillar_sawblade_0002
    { 13, 186, 754, 90, 749, -46, -44 }, // genie_pillar_sawblade_0003
    { 13, 278, 752, 93, 747, -48, -43 }, // genie_pillar_sawblade_0004
    { 13, 2, 756, 90, 752, -41, -49 }, // genie_pillar_sawblade_0005
    { 13, 193, 2, 94, 748, -42, -44 }, // dark_genie_pillar_sawblade_0001
    { 13, 373, 751, 108, 743, -45, -37 }, // dark_genie_pillar_sawblade_0002
    { 13, 289, 2, 86, 747, -46, -42 }, // dark_genie_pillar_sawblade_0003
    { 13, 96, 2, 95, 750, -50, -43 }, // dark_genie_pillar_sawblade_0004
    { 13, 94, 756, 90, 751, -43, -49 }, // dark_genie_pillar_sawblade_0005
    { 13, 1315, 1778, 311, 157, -156, -79 }, // genie_bg_pillars_base_a_sunny
    { 13, 1628, 1778, 311, 157, -156, -79 }, // genie_bg_pillars_base_a_shady
    { 14, 348, 2, 311, 154, -156, -77 }, // genie_bg_pillars_base_b_sunny
    { 14, 661, 2, 311, 153, -156, -77 }, // genie_bg_pillars_base_b_shady
    { 19, 2, 1891, 361, 142, -130, 209 }, // genie_ph1_floor_spark_0001
    { 22, 433, 1752, 422, 167, -154, 199 }, // genie_ph1_floor_spark_0002
    { 19, 1180, 1830, 474, 183, -180, 193 }, // genie_ph1_floor_spark_0003
    { 19, 647, 1830, 531, 204, -205, 188 }, // genie_ph1_floor_spark_0004
    { 19, 647, 1581, 584, 224, -235, 179 }, // genie_ph1_floor_spark_0005
    { 19, 1233, 1574, 643, 254, -262, 172 }, // genie_ph1_floor_spark_0006
    { 18, 2, 1636, 649, 269, -270, 167 }, // genie_ph1_floor_spark_0007
    { 24, 920, 2, 485, 716, -192, -358 }, // genie_ph1_tomb_intro_0001
    { 24, 440, 2, 478, 723, -185, -366 }, // genie_ph1_tomb_intro_0002
    { 24, 920, 2, 485, 716, -192, -358 }, // genie_ph1_tomb_intro_0001
    { 24, 440, 2, 478, 723, -185, -366 }, // genie_ph1_tomb_intro_0002
    { 24, 920, 2, 485, 716, -192, -358 }, // genie_ph1_tomb_intro_0001
    { 24, 440, 2, 478, 723, -185, -366 }, // genie_ph1_tomb_intro_0002
    { 21, 1301, 2, 449, 753, -174, -404 }, // genie_ph1_tomb_intro_0003
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 19, 2, 2, 410, 788, -152, -448 }, // genie_ph1_tomb_intro_0005
    { 21, 1301, 2, 449, 753, -174, -404 }, // genie_ph1_tomb_intro_0003
    { 21, 1301, 2, 449, 753, -174, -404 }, // genie_ph1_tomb_intro_0003
    { 21, 1301, 2, 449, 753, -174, -404 }, // genie_ph1_tomb_intro_0003
    { 21, 1301, 2, 449, 753, -174, -404 }, // genie_ph1_tomb_intro_0003
    { 21, 1301, 2, 449, 753, -174, -404 }, // genie_ph1_tomb_intro_0003
    { 21, 1301, 2, 449, 753, -174, -404 }, // genie_ph1_tomb_intro_0003
    { 21, 1301, 2, 449, 753, -174, -404 }, // genie_ph1_tomb_intro_0003
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 19, 1233, 788, 414, 784, -154, -446 }, // genie_ph1_tomb_opening_0001
    { 19, 821, 790, 410, 786, -148, -447 }, // genie_ph1_tomb_opening_0002
    { 19, 833, 2, 430, 784, -149, -446 }, // genie_ph1_tomb_opening_0003
    { 20, 1232, 787, 421, 782, -142, -444 }, // genie_ph1_tomb_opening_0004
    { 19, 1265, 2, 430, 784, -148, -447 }, // genie_ph1_tomb_opening_0005
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 19, 2, 792, 404, 788, -145, -450 }, // genie_ph1_tomb_opening_0007
    { 18, 1031, 808, 405, 793, -142, -452 }, // genie_ph1_tomb_opening_0008
    { 18, 1031, 2, 408, 804, -143, -460 }, // genie_ph1_tomb_opening_0009
    { 18, 553, 2, 476, 812, -213, -460 }, // genie_ph1_tomb_opening_0010
    { 18, 2, 2, 549, 815, -285, -444 }, // genie_ph1_tomb_opening_0011
    { 21, 1301, 757, 598, 744, -333, -432 }, // genie_ph1_tomb_opening_0012
    { 22, 2, 748, 630, 733, -366, -419 }, // genie_ph1_tomb_opening_0013
    { 23, 2, 2, 604, 728, -337, -416 }, // genie_ph1_tomb_opening_0014
    { 22, 1234, 736, 548, 731, -278, -417 }, // genie_ph1_tomb_opening_0015
    { 23, 608, 2, 495, 725, -224, -413 }, // genie_ph1_tomb_opening_0016
    { 23, 1048, 729, 458, 724, -188, -412 }, // genie_ph1_tomb_opening_0017
    { 23, 1602, 2, 438, 725, -167, -413 }, // genie_ph1_tomb_opening_0018
    { 24, 2, 2, 436, 724, -164, -411 }, // genie_ph1_tomb_opening_0019
    { 21, 859, 759, 427, 732, -155, -418 }, // genie_ph1_tomb_opening_0020
    { 24, 2, 2, 436, 724, -164, -411 }, // genie_ph1_tomb_opening_0019
    { 23, 1602, 2, 438, 725, -167, -413 }, // genie_ph1_tomb_opening_0018
    { 23, 1048, 729, 458, 724, -188, -412 }, // genie_ph1_tomb_opening_0017
    { 23, 608, 2, 495, 725, -224, -413 }, // genie_ph1_tomb_opening_0016
    { 22, 1234, 736, 548, 731, -278, -417 }, // genie_ph1_tomb_opening_0015
    { 23, 2, 2, 604, 728, -337, -416 }, // genie_ph1_tomb_opening_0014
    { 22, 2, 748, 630, 733, -366, -419 }, // genie_ph1_tomb_opening_0013
    { 21, 1301, 757, 598, 744, -333, -432 }, // genie_ph1_tomb_opening_0012
    { 18, 2, 2, 549, 815, -285, -444 }, // genie_ph1_tomb_opening_0011
    { 18, 553, 2, 476, 812, -213, -460 }, // genie_ph1_tomb_opening_0010
    { 18, 1031, 2, 408, 804, -143, -460 }, // genie_ph1_tomb_opening_0009
    { 18, 1031, 808, 405, 793, -142, -452 }, // genie_ph1_tomb_opening_0008
    { 20, 825, 2, 426, 783, -145, -445 }, // genie_ph1_tomb_opening_0006
    { 21, 424, 2, 421, 779, -149, -444 }, // genie_ph1_cry_0001
    { 21, 428, 783, 429, 778, -150, -440 }, // genie_ph1_cry_0002
    { 21, 2, 786, 424, 781, -148, -443 }, // genie_ph1_cry_0003
    { 20, 1253, 2, 415, 783, -144, -446 }, // genie_ph1_cry_0004
    { 19, 414, 2, 417, 786, -146, -448 }, // genie_ph1_cry_0005
    { 20, 2, 788, 408, 784, -142, -446 }, // genie_ph1_cry_0006
    { 20, 412, 788, 408, 784, -142, -446 }, // genie_ph1_cry_0007
    { 20, 2, 2, 411, 784, -142, -446 }, // genie_ph1_cry_0008
    { 20, 415, 2, 408, 784, -142, -446 }, // genie_ph1_cry_0009
    { 20, 822, 788, 408, 784, -142, -446 }, // genie_ph1_cry_0010
    { 20, 822, 788, 408, 784, -142, -446 }, // genie_ph1_cry_0010
    { 20, 822, 788, 408, 784, -142, -446 }, // genie_ph1_cry_0010
    { 20, 822, 788, 408, 784, -142, -446 }, // genie_ph1_cry_0010
    { 20, 822, 788, 408, 784, -142, -446 }, // genie_ph1_cry_0010
    { 20, 822, 788, 408, 784, -142, -446 }, // genie_ph1_cry_0010
    { 20, 822, 788, 408, 784, -142, -446 }, // genie_ph1_cry_0010
    { 20, 822, 788, 408, 784, -142, -446 }, // genie_ph1_cry_0010
    { 19, 408, 792, 411, 787, -140, -447 }, // genie_ph1_cry_0015
    { 21, 2, 2, 420, 782, -148, -437 }, // genie_ph1_cry_0014
    { 21, 847, 2, 452, 755, -162, -404 }, // genie_ph1_cry_0013
    { 24, 440, 727, 476, 720, -177, -363 }, // genie_ph1_cry_0012
    { 24, 918, 727, 489, 718, -181, -354 }, // genie_ph1_cry_0011
    { 21, 847, 2, 452, 755, -162, -404 }, // genie_ph1_cry_0013
    { 21, 2, 2, 420, 782, -148, -437 }, // genie_ph1_cry_0014
    { 19, 408, 792, 411, 787, -140, -447 }, // genie_ph1_cry_0015
    { 19, 408, 792, 411, 787, -140, -447 }, // genie_ph1_cry_0015
    { 19, 408, 792, 411, 787, -140, -447 }, // genie_ph1_cry_0015
    { 19, 408, 792, 411, 787, -140, -447 }, // genie_ph1_cry_0015
    { 19, 408, 792, 411, 787, -140, -447 }, // genie_ph1_cry_0015
    { 21, 2, 2, 420, 782, -148, -437 }, // genie_ph1_cry_0014
    { 24, 440, 727, 476, 720, -177, -363 }, // genie_ph1_cry_0012
    { 24, 918, 727, 489, 718, -181, -354 }, // genie_ph1_cry_0011
    { 18, 1438, 808, 405, 793, -142, -452 }, // hueco_genie_ph1_tomb_opening_0008
    { 18, 1441, 2, 408, 804, -143, -460 }, // hueco_genie_ph1_tomb_opening_0009
    { 18, 553, 816, 476, 812, -213, -460 }, // hueco_genie_ph1_tomb_opening_0010
    { 18, 2, 819, 549, 815, -285, -444 }, // hueco_genie_ph1_tomb_opening_0011
    { 22, 2, 2, 598, 744, -333, -432 }, // hueco_genie_ph1_tomb_opening_0012
    { 22, 602, 2, 630, 733, -366, -419 }, // hueco_genie_ph1_tomb_opening_0013
    { 23, 2, 732, 604, 728, -337, -416 }, // hueco_genie_ph1_tomb_opening_0014
    { 22, 634, 737, 548, 731, -278, -417 }, // hueco_genie_ph1_tomb_opening_0015
    { 23, 1105, 2, 495, 725, -224, -413 }, // hueco_genie_ph1_tomb_opening_0016
    { 23, 1508, 729, 458, 724, -188, -412 }, // hueco_genie_ph1_tomb_opening_0017
    { 23, 608, 729, 438, 725, -167, -413 }, // hueco_genie_ph1_tomb_opening_0018
    { 24, 2, 728, 436, 724, -164, -411 }, // hueco_genie_ph1_tomb_opening_0019
    { 22, 1234, 2, 427, 732, -155, -418 }, // hueco_genie_ph1_tomb_opening_0020
    { 25, 1568, 875, 160, 131, 138, -96 }, // genie_ph1_goop_intro_0001
    { 19, 1656, 1830, 330, 155, -22, -105 }, // genie_ph1_goop_intro_0002
    { 21, 1233, 1800, 514, 220, -204, -124 }, // genie_ph1_goop_intro_0003
    { 21, 1233, 1503, 592, 295, -267, -162 }, // genie_ph1_goop_intro_0004
    { 20, 646, 1574, 639, 385, -340, -194 }, // genie_ph1_goop_intro_0006
    { 21, 630, 1563, 601, 344, -316, -176 }, // genie_ph1_goop_intro_0005
    { 20, 1287, 1571, 638, 426, -357, -214 }, // genie_ph1_goop_intro_0009
    { 20, 646, 1574, 639, 385, -340, -194 }, // genie_ph1_goop_intro_0006
    { 20, 2, 1574, 642, 429, -358, -216 }, // genie_ph1_goop_intro_0010
    { 21, 2, 1569, 626, 407, -348, -205 }, // genie_ph1_goop_intro_0007
    { 20, 2, 1574, 642, 429, -358, -216 }, // genie_ph1_goop_intro_0010
    { 18, 1031, 1603, 662, 418, -354, -211 }, // genie_ph1_goop_intro_0008
    { 20, 2, 1574, 642, 429, -358, -216 }, // genie_ph1_goop_intro_0010
    { 20, 1287, 1571, 638, 426, -357, -214 }, // genie_ph1_goop_intro_0009
    { 20, 2, 1574, 642, 429, -358, -216 }, // genie_ph1_goop_intro_0010
    { 20, 1287, 1571, 638, 426, -357, -214 }, // genie_ph1_goop_intro_0009
    { 20, 2, 1574, 642, 429, -358, -216 }, // genie_ph1_goop_intro_0010
    { 20, 1287, 1571, 638, 426, -357, -214 }, // genie_ph1_goop_intro_0009
    { 20, 2, 1574, 642, 429, -358, -216 }, // genie_ph1_goop_intro_0010
    { 18, 1031, 1603, 662, 418, -354, -211 }, // genie_ph1_goop_intro_0008
    { 19, 2, 1582, 643, 307, -304, -160 }, // genie_ph1_goop_intro_0011
    { 23, 2, 1760, 331, 245, -19, -160 }, // genie_ph1_goop_intro_0012
    { 25, 2, 2, 292, 272, 25, -172 }, // genie_ph1_goop_intro_0013
    { 25, 1702, 281, 275, 271, 31, -172 }, // genie_ph1_goop_intro_0014
    { 25, 1702, 2, 258, 277, 40, -174 }, // genie_ph1_goop_intro_0015
    { 25, 578, 280, 279, 278, 42, -176 }, // genie_ph1_goop_intro_0016
    { 25, 578, 280, 279, 278, 42, -176 }, // genie_ph1_goop_intro_0016
    { 25, 578, 280, 279, 278, 42, -176 }, // genie_ph1_goop_intro_0016
    { 25, 1164, 283, 254, 274, 38, -173 }, // genie_ph1_goop_intro_0017
    { 25, 296, 2, 290, 276, 26, -174 }, // genie_ph1_goop_intro_0018
    { 25, 293, 280, 283, 281, 22, -179 }, // genie_ph1_goop_intro_0019
    { 23, 1382, 1763, 314, 281, 4, -182 }, // genie_ph1_goop_intro_0020
    { 24, 2, 1454, 321, 307, -7, -203 }, // genie_ph1_goop_intro_0021
    { 24, 1409, 610, 301, 293, -10, -187 }, // genie_ph1_goop_intro_0022
    { 20, 1655, 1159, 341, 317, -15, -202 }, // genie_ph1_goop_idle_0013
    { 22, 1663, 328, 331, 303, -17, -194 }, // genie_ph1_goop_idle_0014
    { 23, 736, 1752, 325, 290, -21, -183 }, // genie_ph1_goop_idle_0015
    { 20, 1670, 2, 360, 296, -25, -178 }, // genie_ph1_goop_idle_0016
    { 19, 1697, 2, 344, 317, -29, -179 }, // genie_ph1_goop_idle_0001
    { 18, 653, 1630, 372, 308, -33, -183 }, // genie_ph1_goop_idle_0002
    { 20, 1670, 300, 355, 292, -35, -177 }, // genie_ph1_goop_idle_0003
    { 20, 1670, 594, 350, 295, -29, -179 }, // genie_ph1_goop_idle_0004
    { 24, 1407, 305, 314, 303, -16, -177 }, // genie_ph1_goop_idle_0005
    { 24, 1604, 1747, 309, 289, -13, -177 }, // genie_ph1_goop_idle_0006
    { 24, 325, 1454, 321, 303, -10, -194 }, // genie_ph1_goop_idle_0007
    { 24, 1287, 1447, 318, 298, -5, -192 }, // genie_ph1_goop_idle_0008
    { 24, 1723, 579, 302, 299, -3, -193 }, // genie_ph1_goop_idle_0009
    { 24, 648, 1449, 320, 300, -6, -189 }, // genie_ph1_goop_idle_0010
    { 24, 1287, 1747, 315, 299, -10, -195 }, // genie_ph1_goop_idle_0011
    { 23, 1382, 1455, 326, 306, -12, -196 }, // genie_ph1_goop_idle_0012
    { 24, 648, 1751, 312, 270, -9, -177 }, // genie_ph1_goop_shoot_0001
    { 22, 1673, 1751, 337, 274, -1, -176 }, // genie_ph1_goop_shoot_0002
    { 24, 962, 1767, 306, 267, 16, -174 }, // genie_ph1_goop_shoot_0003
    { 24, 2, 1763, 305, 267, 28, -174 }, // genie_ph1_goop_shoot_0004
    { 24, 1712, 880, 300, 273, 31, -177 }, // genie_ph1_goop_shoot_0005
    { 24, 1409, 905, 298, 275, 32, -178 }, // genie_ph1_goop_shoot_0006
    { 24, 1607, 1448, 294, 269, 34, -176 }, // genie_ph1_goop_shoot_0007
    { 24, 1723, 305, 303, 272, 34, -177 }, // genie_ph1_goop_shoot_0008
    { 24, 1723, 305, 303, 272, 34, -177 }, // genie_ph1_goop_shoot_0008
    { 24, 1723, 305, 303, 272, 34, -177 }, // genie_ph1_goop_shoot_0008
    { 25, 588, 2, 288, 276, 24, -177 }, // genie_ph1_goop_shoot_0009
    { 22, 1673, 1469, 337, 280, -12, -179 }, // genie_ph1_goop_shoot_0010
    { 19, 1649, 1298, 355, 271, -49, -184 }, // genie_ph1_goop_shoot_0011
    { 19, 1649, 788, 393, 255, -80, -170 }, // genie_ph1_goop_shoot_0012
    { 22, 1268, 1724, 403, 271, -119, -181 }, // genie_ph1_goop_shoot_0013
    { 22, 2, 1752, 429, 252, -109, -167 }, // genie_ph1_goop_shoot_0014
    { 22, 1049, 1470, 409, 252, -111, -166 }, // genie_ph1_goop_shoot_0015
    { 22, 2, 1483, 431, 267, -112, -170 }, // genie_ph1_goop_shoot_0016
    { 23, 2, 1462, 401, 296, -108, -181 }, // genie_ph1_goop_shoot_0017
    { 22, 634, 1470, 413, 279, -106, -180 }, // genie_ph1_goop_shoot_0018
    { 22, 857, 1751, 409, 254, -99, -169 }, // genie_ph1_goop_shoot_0019
    { 19, 1649, 1045, 377, 251, -74, -169 }, // genie_ph1_goop_shoot_0020
    { 20, 1655, 891, 350, 266, -33, -176 }, // genie_ph1_goop_shoot_0021
    { 25, 1433, 282, 262, 274, 53, -178 }, // genie_ph1_goop_shoot_0022
    { 22, 1784, 633, 240, 280, 57, -182 }, // genie_ph1_goop_shoot_0023
    { 22, 1784, 633, 240, 280, 57, -182 }, // genie_ph1_goop_shoot_0023
    { 22, 1784, 633, 240, 280, 57, -182 }, // genie_ph1_goop_shoot_0023
    { 25, 1164, 2, 267, 279, 59, -179 }, // genie_ph1_goop_shoot_0024
    { 25, 1433, 2, 267, 278, 56, -179 }, // genie_ph1_goop_shoot_0025
    { 22, 1784, 915, 259, 277, 54, -181 }, // genie_ph1_goop_shoot_0026
    { 24, 1709, 1155, 296, 291, 45, -190 }, // genie_ph1_goop_shoot_0027
    { 25, 2, 276, 289, 286, 33, -183 }, // genie_ph1_goop_shoot_0028
    { 24, 325, 1759, 317, 287, 9, -185 }, // genie_ph1_goop_shoot_0029
    { 23, 736, 1456, 329, 294, -3, -182 }, // genie_ph1_goop_shoot_0030
    { 24, 1607, 2, 317, 301, -6, -194 }, // genie_ph1_goop_shoot_0031
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 19, 1878, 1571, 81, 213, -6, -107 }, // genie_ph1_goop_stars_0001
    { 18, 1939, 1316, 101, 266, -35, -132 }, // genie_ph1_goop_stars_0002
    { 21, 1901, 944, 111, 297, -52, -147 }, // genie_ph1_goop_stars_0003
    { 20, 1927, 1478, 116, 316, -63, -158 }, // genie_ph1_goop_stars_0004
    { 21, 1901, 2, 120, 323, -66, -163 }, // genie_ph1_goop_stars_0005
    { 18, 1851, 2, 121, 332, -72, -165 }, // genie_ph1_goop_stars_0006
    { 18, 1851, 336, 121, 325, -73, -165 }, // genie_ph1_goop_stars_0007
    { 18, 1845, 990, 120, 324, -72, -165 }, // genie_ph1_goop_stars_0008
    { 18, 1851, 663, 121, 325, -73, -166 }, // genie_ph1_goop_stars_0009
    { 21, 1901, 327, 108, 307, -63, -146 }, // genie_ph1_goop_stars_0010
    { 21, 1901, 636, 91, 306, -61, -147 }, // genie_ph1_goop_stars_0011
    { 18, 1845, 1316, 92, 268, -63, -108 }, // genie_ph1_goop_stars_0012
    { 18, 1967, 990, 79, 209, -61, -50 }, // genie_ph1_goop_stars_0013
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 23, 1710, 1455, 305, 323, 35, -196 }, // genie_ph1_goop_death_0001
    { 23, 1067, 1455, 313, 327, 28, -194 }, // genie_ph1_goop_death_0002
    { 22, 1663, 2, 335, 324, 22, -191 }, // genie_ph1_goop_death_0003
    { 23, 405, 1462, 329, 329, 24, -190 }, // genie_ph1_goop_death_0004
    { 18, 1974, 406, 59, 66, -29, -33 }, // genie_ph1_goop_evileye_top_0001
    { 18, 1974, 584, 65, 64, -34, -34 }, // genie_ph1_goop_evileye_top_0002
    { 18, 1974, 762, 64, 61, -34, -31 }, // genie_ph1_goop_evileye_top_0003
    { 19, 571, 1891, 73, 60, -37, -30 }, // genie_ph1_goop_evileye_top_0004
    { 18, 1967, 1201, 79, 56, -37, -29 }, // genie_ph1_goop_evileye_top_0005
    { 18, 855, 1993, 80, 52, -39, -27 }, // genie_ph1_goop_evileye_top_0006
    { 18, 688, 1993, 82, 51, -40, -26 }, // genie_ph1_goop_evileye_top_0007
    { 18, 1867, 1957, 84, 49, -41, -25 }, // genie_ph1_goop_evileye_top_0008
    { 18, 937, 1997, 76, 49, -37, -25 }, // genie_ph1_goop_evileye_top_0009
    { 18, 1695, 1957, 84, 50, -42, -26 }, // genie_ph1_goop_evileye_top_0010
    { 18, 689, 1940, 81, 51, -40, -26 }, // genie_ph1_goop_evileye_top_0011
    { 18, 1967, 1259, 78, 51, -39, -26 }, // genie_ph1_goop_evileye_top_0012
    { 19, 1656, 1987, 77, 57, -37, -32 }, // genie_ph1_goop_evileye_top_0013
    { 19, 1735, 1987, 76, 57, -37, -31 }, // genie_ph1_goop_evileye_top_0014
    { 18, 1974, 2, 72, 63, -34, -34 }, // genie_ph1_goop_evileye_top_0015
    { 18, 1974, 517, 65, 65, -32, -34 }, // genie_ph1_goop_evileye_top_0016
    { 18, 604, 1940, 83, 51, -40, -27 }, // genie_ph1_goop_evileye_btm_0001
    { 18, 604, 1993, 82, 52, -43, -27 }, // genie_ph1_goop_evileye_btm_0002
    { 18, 855, 1940, 81, 51, -39, -27 }, // genie_ph1_goop_evileye_btm_0003
    { 18, 772, 1996, 81, 50, -39, -27 }, // genie_ph1_goop_evileye_btm_0004
    { 18, 938, 1940, 80, 55, -38, -30 }, // genie_ph1_goop_evileye_btm_0005
    { 19, 1813, 1987, 76, 57, -38, -31 }, // genie_ph1_goop_evileye_btm_0006
    { 18, 1974, 216, 68, 59, -36, -31 }, // genie_ph1_goop_evileye_btm_0007
    { 18, 1974, 150, 68, 64, -34, -34 }, // genie_ph1_goop_evileye_btm_0008
    { 19, 1961, 1623, 63, 61, -31, -32 }, // genie_ph1_goop_evileye_btm_0009
    { 18, 1974, 342, 67, 62, -35, -32 }, // genie_ph1_goop_evileye_btm_0010
    { 18, 1974, 277, 67, 63, -35, -34 }, // genie_ph1_goop_evileye_btm_0011
    { 19, 571, 1953, 73, 56, -36, -30 }, // genie_ph1_goop_evileye_btm_0012
    { 18, 772, 1940, 81, 54, -41, -31 }, // genie_ph1_goop_evileye_btm_0013
    { 19, 1961, 1571, 80, 50, -39, -27 }, // genie_ph1_goop_evileye_btm_0014
    { 18, 1953, 1957, 83, 52, -42, -27 }, // genie_ph1_goop_evileye_btm_0015
    { 18, 1781, 1957, 84, 50, -41, -26 }, // genie_ph1_goop_evileye_btm_0016
    { 25, 513, 737, 195, 147, -108, -79 }, // genie_ph1_casket_mummies_a_0001
    { 25, 710, 786, 192, 148, -105, -82 }, // genie_ph1_casket_mummies_a_0002
    { 22, 1460, 1469, 203, 150, -109, -82 }, // genie_ph1_casket_mummies_a_0003
    { 24, 1407, 2, 198, 149, -109, -81 }, // genie_ph1_casket_mummies_a_0004
    { 25, 221, 739, 194, 152, -106, -81 }, // genie_ph1_casket_mummies_a_0005
    { 22, 435, 1483, 196, 152, -107, -84 }, // genie_ph1_casket_mummies_a_0006
    { 25, 798, 633, 195, 151, -108, -82 }, // genie_ph1_casket_mummies_a_0007
    { 25, 995, 714, 194, 147, -108, -81 }, // genie_ph1_casket_mummies_a_0008
    { 21, 1827, 1503, 219, 172, -119, -93 }, // purple_genie_ph1_casket_mummies_a_0001
    { 25, 859, 458, 220, 173, -120, -94 }, // purple_genie_ph1_casket_mummies_a_0002
    { 23, 335, 1793, 224, 173, -119, -94 }, // purple_genie_ph1_casket_mummies_a_0003
    { 23, 1698, 1780, 223, 172, -121, -93 }, // purple_genie_ph1_casket_mummies_a_0004
    { 25, 2, 725, 217, 178, -119, -93 }, // purple_genie_ph1_casket_mummies_a_0005
    { 25, 578, 560, 218, 175, -119, -96 }, // purple_genie_ph1_casket_mummies_a_0006
    { 25, 293, 563, 218, 174, -119, -94 }, // purple_genie_ph1_casket_mummies_a_0007
    { 25, 1697, 554, 215, 170, -119, -92 }, // purple_genie_ph1_casket_mummies_a_0008
    { 19, 1697, 661, 163, 125, -63, -63 }, // genie_ph1_casket_mummies_b_0001
    { 25, 1754, 1144, 151, 129, -54, -66 }, // genie_ph1_casket_mummies_b_0002
    { 25, 1754, 1275, 150, 141, -49, -78 }, // genie_ph1_casket_mummies_b_0003
    { 25, 1591, 1287, 150, 138, -45, -76 }, // genie_ph1_casket_mummies_b_0004
    { 25, 973, 1047, 157, 147, -49, -83 }, // genie_ph1_casket_mummies_b_0005
    { 25, 1730, 997, 158, 139, -54, -80 }, // genie_ph1_casket_mummies_b_0006
    { 25, 1439, 1008, 158, 132, -62, -72 }, // genie_ph1_casket_mummies_b_0007
    { 25, 1278, 1033, 158, 128, -63, -67 }, // genie_ph1_casket_mummies_b_0008
    { 25, 2, 905, 185, 150, -75, -77 }, // purple_genie_ph1_casket_mummies_b_0001
    { 23, 561, 1793, 173, 154, -66, -80 }, // purple_genie_ph1_casket_mummies_b_0002
    { 25, 2, 1357, 172, 163, -61, -89 }, // purple_genie_ph1_casket_mummies_b_0003
    { 25, 373, 1203, 174, 163, -58, -90 }, // purple_genie_ph1_casket_mummies_b_0004
    { 25, 1097, 876, 179, 169, -60, -95 }, // purple_genie_ph1_casket_mummies_b_0005
    { 25, 1386, 726, 180, 163, -65, -92 }, // purple_genie_ph1_casket_mummies_b_0006
    { 25, 411, 1044, 183, 157, -76, -86 }, // purple_genie_ph1_casket_mummies_b_0007
    { 25, 2, 1057, 181, 153, -75, -81 }, // purple_genie_ph1_casket_mummies_b_0008
    { 24, 1407, 153, 196, 143, -107, -75 }, // genie_ph1_casket_mummies_c_0001
    { 18, 2, 1907, 201, 136, -108, -71 }, // genie_ph1_casket_mummies_c_0002
    { 18, 205, 1907, 200, 137, -101, -70 }, // genie_ph1_casket_mummies_c_0003
    { 18, 407, 1907, 195, 136, -96, -71 }, // genie_ph1_casket_mummies_c_0004
    { 19, 365, 1891, 204, 142, -105, -69 }, // genie_ph1_casket_mummies_c_0005
    { 21, 811, 1909, 172, 137, -75, -71 }, // genie_ph1_casket_mummies_c_0006
    { 25, 1738, 726, 164, 133, -66, -71 }, // genie_ph1_casket_mummies_c_0007
    { 21, 985, 1909, 166, 130, -67, -73 }, // genie_ph1_casket_mummies_c_0008
    { 21, 630, 1909, 179, 130, -63, -72 }, // genie_ph1_casket_mummies_c_0009
    { 25, 1738, 861, 161, 134, -63, -73 }, // genie_ph1_casket_mummies_c_0010
    { 25, 1278, 891, 159, 140, -61, -75 }, // genie_ph1_casket_mummies_c_0011
    { 25, 1890, 997, 156, 145, -64, -77 }, // genie_ph1_casket_mummies_c_0012
    { 25, 1438, 1142, 151, 149, -64, -77 }, // genie_ph1_casket_mummies_c_0013
    { 25, 1599, 1138, 153, 147, -69, -76 }, // genie_ph1_casket_mummies_c_0014
    { 25, 1568, 726, 168, 147, -77, -76 }, // genie_ph1_casket_mummies_c_0015
    { 25, 2, 1212, 181, 143, -92, -76 }, // genie_ph1_casket_mummies_c_0016
    { 25, 859, 290, 222, 166, -120, -87 }, // purple_genie_ph1_casket_mummies_c_0001
    { 22, 1784, 1194, 227, 161, -120, -85 }, // purple_genie_ph1_casket_mummies_c_0002
    { 23, 1063, 1784, 224, 162, -114, -83 }, // purple_genie_ph1_casket_mummies_c_0003
    { 25, 2, 564, 218, 159, -107, -83 }, // purple_genie_ph1_casket_mummies_c_0004
    { 24, 1409, 1182, 222, 167, -113, -83 }, // purple_genie_ph1_casket_mummies_c_0005
    { 25, 1191, 714, 193, 160, -86, -83 }, // purple_genie_ph1_casket_mummies_c_0006
    { 25, 417, 886, 189, 156, -81, -83 }, // purple_genie_ph1_casket_mummies_c_0007
    { 25, 221, 893, 188, 153, -79, -85 }, // purple_genie_ph1_casket_mummies_c_0008
    { 25, 1081, 559, 199, 153, -75, -84 }, // purple_genie_ph1_casket_mummies_c_0009
    { 25, 189, 1048, 182, 163, -74, -87 }, // purple_genie_ph1_casket_mummies_c_0010
    { 25, 608, 936, 184, 163, -73, -87 }, // purple_genie_ph1_casket_mummies_c_0011
    { 25, 596, 1101, 177, 168, -75, -89 }, // purple_genie_ph1_casket_mummies_c_0012
    { 25, 185, 1213, 172, 172, -75, -89 }, // purple_genie_ph1_casket_mummies_c_0013
    { 25, 794, 1037, 177, 172, -82, -90 }, // purple_genie_ph1_casket_mummies_c_0014
    { 25, 904, 863, 191, 172, -90, -88 }, // purple_genie_ph1_casket_mummies_c_0015
    { 25, 1420, 558, 202, 166, -103, -88 }, // purple_genie_ph1_casket_mummies_c_0016
    { 21, 1749, 1800, 241, 241, -114, -127 }, // genie_ph1_casket_mummies_explode_0001
    { 25, 878, 2, 284, 286, -139, -148 }, // genie_ph1_casket_mummies_explode_0002
    { 24, 970, 1447, 315, 318, -155, -163 }, // genie_ph1_casket_mummies_explode_0003
    { 19, 1697, 321, 341, 338, -166, -173 }, // genie_ph1_casket_mummies_explode_0004
    { 18, 1695, 1603, 351, 352, -174, -176 }, // genie_ph1_casket_mummies_explode_0005
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 19, 1862, 761, 31, 25, -13, -10 }, // genie_ph1_casket_mummies_confetti_a_0001
    { 19, 2013, 1971, 28, 41, -15, -19 }, // genie_ph1_casket_mummies_confetti_a_0002
    { 18, 1917, 2011, 35, 27, -21, -11 }, // genie_ph1_casket_mummies_confetti_a_0003
    { 18, 1974, 976, 31, 12, -19, -3 }, // genie_ph1_casket_mummies_confetti_a_0004
    { 18, 1984, 2011, 31, 30, -17, -14 }, // genie_ph1_casket_mummies_confetti_a_0005
    { 18, 1954, 2011, 28, 32, -15, -16 }, // genie_ph1_casket_mummies_confetti_a_0006
    { 18, 1181, 2023, 36, 18, -22, -8 }, // genie_ph1_casket_mummies_confetti_a_0007
    { 18, 604, 1926, 36, 11, -21, -5 }, // genie_ph1_casket_mummies_confetti_a_0008
    { 19, 1988, 1921, 56, 48, -28, -21 }, // purple_genie_ph1_casket_mummies_confetti_a_0001
    { 19, 1988, 1686, 51, 63, -27, -31 }, // purple_genie_ph1_casket_mummies_confetti_a_0002
    { 19, 1952, 1987, 59, 49, -32, -23 }, // purple_genie_ph1_casket_mummies_confetti_a_0003
    { 18, 1821, 2011, 56, 35, -31, -15 }, // purple_genie_ph1_casket_mummies_confetti_a_0004
    { 19, 1862, 661, 54, 53, -30, -26 }, // purple_genie_ph1_casket_mummies_confetti_a_0005
    { 19, 1988, 1815, 52, 58, -27, -28 }, // purple_genie_ph1_casket_mummies_confetti_a_0006
    { 19, 1878, 1786, 61, 41, -34, -20 }, // purple_genie_ph1_casket_mummies_confetti_a_0007
    { 18, 1759, 2011, 60, 34, -31, -16 }, // purple_genie_ph1_casket_mummies_confetti_a_0008
    { 18, 1984, 2011, 31, 30, -17, -14 }, // genie_ph1_casket_mummies_confetti_a_0005
    { 18, 1954, 2011, 28, 32, -15, -16 }, // genie_ph1_casket_mummies_confetti_a_0006
    { 18, 1181, 2023, 36, 18, -22, -8 }, // genie_ph1_casket_mummies_confetti_a_0007
    { 18, 604, 1926, 36, 11, -21, -5 }, // genie_ph1_casket_mummies_confetti_a_0008
    { 19, 1862, 761, 31, 25, -13, -10 }, // genie_ph1_casket_mummies_confetti_a_0001
    { 19, 2013, 1971, 28, 41, -15, -19 }, // genie_ph1_casket_mummies_confetti_a_0002
    { 18, 1917, 2011, 35, 27, -21, -11 }, // genie_ph1_casket_mummies_confetti_a_0003
    { 18, 1974, 976, 31, 12, -19, -3 }, // genie_ph1_casket_mummies_confetti_a_0004
    { 19, 1862, 661, 54, 53, -30, -26 }, // purple_genie_ph1_casket_mummies_confetti_a_0005
    { 19, 1988, 1815, 52, 58, -27, -28 }, // purple_genie_ph1_casket_mummies_confetti_a_0006
    { 19, 1878, 1786, 61, 41, -34, -20 }, // purple_genie_ph1_casket_mummies_confetti_a_0007
    { 18, 1759, 2011, 60, 34, -31, -16 }, // purple_genie_ph1_casket_mummies_confetti_a_0008
    { 19, 1988, 1921, 56, 48, -28, -21 }, // purple_genie_ph1_casket_mummies_confetti_a_0001
    { 19, 1988, 1686, 51, 63, -27, -31 }, // purple_genie_ph1_casket_mummies_confetti_a_0002
    { 19, 1952, 1987, 59, 49, -32, -23 }, // purple_genie_ph1_casket_mummies_confetti_a_0003
    { 18, 1821, 2011, 56, 35, -31, -15 }, // purple_genie_ph1_casket_mummies_confetti_a_0004
    { 19, 1941, 1786, 31, 41, -16, -18 }, // genie_ph1_casket_mummies_confetti_b_0001
    { 18, 1879, 2011, 36, 31, -19, -14 }, // genie_ph1_casket_mummies_confetti_b_0002
    { 18, 1102, 2023, 39, 18, -21, -7 }, // genie_ph1_casket_mummies_confetti_b_0003
    { 18, 1845, 1586, 38, 15, -18, -6 }, // genie_ph1_casket_mummies_confetti_b_0004
    { 18, 1253, 2023, 31, 18, -17, -9 }, // genie_ph1_casket_mummies_confetti_b_0005
    { 18, 2017, 2011, 28, 27, -15, -11 }, // genie_ph1_casket_mummies_confetti_b_0006
    { 19, 1961, 1686, 25, 39, -13, -19 }, // genie_ph1_casket_mummies_confetti_b_0007
    { 18, 2023, 650, 22, 39, -11, -19 }, // genie_ph1_casket_mummies_confetti_b_0008
    { 18, 1974, 825, 55, 64, -27, -29 }, // purple_genie_ph1_casket_mummies_confetti_b_0001
    { 19, 1891, 1987, 59, 55, -31, -27 }, // purple_genie_ph1_casket_mummies_confetti_b_0002
    { 18, 1974, 933, 62, 41, -33, -19 }, // purple_genie_ph1_casket_mummies_confetti_b_0003
    { 18, 1695, 2009, 62, 37, -30, -17 }, // purple_genie_ph1_casket_mummies_confetti_b_0004
    { 19, 1917, 716, 53, 42, -29, -20 }, // purple_genie_ph1_casket_mummies_confetti_b_0005
    { 19, 1918, 661, 52, 51, -28, -24 }, // purple_genie_ph1_casket_mummies_confetti_b_0006
    { 18, 1974, 650, 47, 65, -25, -31 }, // purple_genie_ph1_casket_mummies_confetti_b_0007
    { 19, 1988, 1751, 45, 62, -23, -31 }, // purple_genie_ph1_casket_mummies_confetti_b_0008
    { 18, 1253, 2023, 31, 18, -17, -9 }, // genie_ph1_casket_mummies_confetti_b_0005
    { 18, 2017, 2011, 28, 27, -15, -11 }, // genie_ph1_casket_mummies_confetti_b_0006
    { 19, 1961, 1686, 25, 39, -13, -19 }, // genie_ph1_casket_mummies_confetti_b_0007
    { 18, 2023, 650, 22, 39, -11, -19 }, // genie_ph1_casket_mummies_confetti_b_0008
    { 19, 1941, 1786, 31, 41, -16, -18 }, // genie_ph1_casket_mummies_confetti_b_0001
    { 18, 1879, 2011, 36, 31, -19, -14 }, // genie_ph1_casket_mummies_confetti_b_0002
    { 18, 1102, 2023, 39, 18, -21, -7 }, // genie_ph1_casket_mummies_confetti_b_0003
    { 18, 1845, 1586, 38, 15, -18, -6 }, // genie_ph1_casket_mummies_confetti_b_0004
    { 19, 1917, 716, 53, 42, -29, -20 }, // purple_genie_ph1_casket_mummies_confetti_b_0005
    { 19, 1918, 661, 52, 51, -28, -24 }, // purple_genie_ph1_casket_mummies_confetti_b_0006
    { 18, 1974, 650, 47, 65, -25, -31 }, // purple_genie_ph1_casket_mummies_confetti_b_0007
    { 19, 1988, 1751, 45, 62, -23, -31 }, // purple_genie_ph1_casket_mummies_confetti_b_0008
    { 18, 1974, 825, 55, 64, -27, -29 }, // purple_genie_ph1_casket_mummies_confetti_b_0001
    { 19, 1891, 1987, 59, 55, -31, -27 }, // purple_genie_ph1_casket_mummies_confetti_b_0002
    { 18, 1974, 933, 62, 41, -33, -19 }, // purple_genie_ph1_casket_mummies_confetti_b_0003
    { 18, 1695, 2009, 62, 37, -30, -17 }, // purple_genie_ph1_casket_mummies_confetti_b_0004
    { 18, 1015, 2023, 42, 20, -16, -8 }, // genie_ph1_casket_mummies_confetti_c_0001
    { 18, 1059, 2023, 41, 18, -19, -9 }, // genie_ph1_casket_mummies_confetti_c_0002
    { 18, 604, 1907, 45, 17, -24, -6 }, // genie_ph1_casket_mummies_confetti_c_0003
    { 18, 1990, 1584, 46, 17, -25, -7 }, // genie_ph1_casket_mummies_confetti_c_0004
    { 18, 1939, 1584, 49, 17, -28, -7 }, // genie_ph1_casket_mummies_confetti_c_0005
    { 18, 1143, 2023, 36, 19, -21, -7 }, // genie_ph1_casket_mummies_confetti_c_0006
    { 18, 1286, 2023, 26, 16, -14, -7 }, // genie_ph1_casket_mummies_confetti_c_0007
    { 18, 1219, 2023, 32, 19, -15, -9 }, // genie_ph1_casket_mummies_confetti_c_0008
    { 18, 1974, 717, 65, 43, -30, -20 }, // purple_genie_ph1_casket_mummies_confetti_c_0001
    { 18, 1974, 891, 64, 40, -31, -20 }, // purple_genie_ph1_casket_mummies_confetti_c_0002
    { 18, 1974, 109, 70, 39, -35, -17 }, // purple_genie_ph1_casket_mummies_confetti_c_0003
    { 18, 1974, 67, 70, 40, -35, -19 }, // purple_genie_ph1_casket_mummies_confetti_c_0004
    { 18, 1974, 474, 66, 41, -35, -20 }, // purple_genie_ph1_casket_mummies_confetti_c_0005
    { 19, 1988, 1875, 58, 44, -32, -19 }, // purple_genie_ph1_casket_mummies_confetti_c_0006
    { 19, 1972, 661, 47, 42, -25, -20 }, // purple_genie_ph1_casket_mummies_confetti_c_0007
    { 19, 1862, 716, 53, 43, -26, -22 }, // purple_genie_ph1_casket_mummies_confetti_c_0008
    { 18, 1939, 1584, 49, 17, -28, -7 }, // genie_ph1_casket_mummies_confetti_c_0005
    { 18, 1143, 2023, 36, 19, -21, -7 }, // genie_ph1_casket_mummies_confetti_c_0006
    { 18, 1286, 2023, 26, 16, -14, -7 }, // genie_ph1_casket_mummies_confetti_c_0007
    { 18, 1219, 2023, 32, 19, -15, -9 }, // genie_ph1_casket_mummies_confetti_c_0008
    { 18, 1015, 2023, 42, 20, -16, -8 }, // genie_ph1_casket_mummies_confetti_c_0001
    { 18, 1059, 2023, 41, 18, -19, -9 }, // genie_ph1_casket_mummies_confetti_c_0002
    { 18, 604, 1907, 45, 17, -24, -6 }, // genie_ph1_casket_mummies_confetti_c_0003
    { 18, 1990, 1584, 46, 17, -25, -7 }, // genie_ph1_casket_mummies_confetti_c_0004
    { 18, 1974, 474, 66, 41, -35, -20 }, // purple_genie_ph1_casket_mummies_confetti_c_0005
    { 19, 1988, 1875, 58, 44, -32, -19 }, // purple_genie_ph1_casket_mummies_confetti_c_0006
    { 19, 1972, 661, 47, 42, -25, -20 }, // purple_genie_ph1_casket_mummies_confetti_c_0007
    { 19, 1862, 716, 53, 43, -26, -22 }, // purple_genie_ph1_casket_mummies_confetti_c_0008
    { 18, 1974, 717, 65, 43, -30, -20 }, // purple_genie_ph1_casket_mummies_confetti_c_0001
    { 18, 1974, 891, 64, 40, -31, -20 }, // purple_genie_ph1_casket_mummies_confetti_c_0002
    { 18, 1974, 109, 70, 39, -35, -17 }, // purple_genie_ph1_casket_mummies_confetti_c_0003
    { 18, 1974, 67, 70, 40, -35, -19 }, // purple_genie_ph1_casket_mummies_confetti_c_0004
    { 33, 2, 2, 552, 547, -113, -401 }, // genie_ph2_head_trans_0001
    { 32, 556, 2, 553, 542, -114, -397 }, // genie_ph2_head_trans_0002
    { 33, 1110, 546, 552, 540, -113, -393 }, // genie_ph2_head_trans_0003
    { 33, 556, 1090, 552, 530, -113, -384 }, // genie_ph2_headroll_0001
    { 33, 1110, 1088, 552, 531, -114, -386 }, // genie_ph2_headroll_0002
    { 32, 556, 546, 553, 528, -114, -381 }, // genie_ph2_headroll_0003
    { 34, 2, 2, 552, 530, -113, -384 }, // genie_ph2_headroll_0004
    { 34, 1110, 2, 552, 528, -114, -383 }, // genie_ph2_headroll_0005
    { 32, 1111, 1075, 553, 528, -114, -381 }, // genie_ph2_headroll_0006
    { 34, 2, 534, 552, 524, -113, -378 }, // genie_ph2_headroll_0007
    { 34, 556, 534, 552, 525, -114, -380 }, // genie_ph2_headroll_0008
    { 34, 1110, 1060, 552, 523, -113, -376 }, // genie_ph2_headroll_0009
    { 32, 2, 1076, 553, 528, -113, -382 }, // genie_ph2_headroll_0010
    { 34, 1110, 532, 552, 526, -114, -381 }, // genie_ph2_headroll_0011
    { 34, 556, 2, 552, 530, -113, -383 }, // genie_ph2_headroll_0012
    { 33, 556, 548, 552, 540, -113, -394 }, // genie_ph2_headroll_0013
    { 33, 1110, 2, 552, 542, -114, -397 }, // genie_ph2_headroll_0014
    { 31, 1451, 1119, 553, 552, -114, -405 }, // genie_ph2_headroll_0015
    { 32, 557, 1076, 552, 550, -113, -404 }, // genie_ph2_headroll_0016
    { 31, 1451, 563, 552, 554, -114, -409 }, // genie_ph2_headroll_0017
    { 32, 2, 2, 552, 553, -113, -406 }, // genie_ph2_headroll_0018
    { 33, 556, 2, 552, 544, -113, -398 }, // genie_ph2_headroll_0019
    { 33, 2, 551, 552, 534, -114, -389 }, // genie_ph2_headroll_0020
    { 32, 1111, 2, 553, 538, -114, -391 }, // genie_ph2_headroll_0021
    { 33, 2, 1087, 552, 532, -113, -386 }, // genie_ph2_headroll_0022
    { 34, 2, 1060, 552, 526, -114, -381 }, // genie_ph2_headroll_0023
    { 32, 1111, 542, 553, 531, -114, -384 }, // genie_ph2_headroll_0024
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 33, 556, 1090, 552, 530, -113, -384 }, // genie_ph2_headroll_0001
    { 33, 1110, 1088, 552, 531, -114, -386 }, // genie_ph2_headroll_0002
    { 32, 556, 546, 553, 528, -114, -381 }, // genie_ph2_headroll_0003
    { 34, 2, 2, 552, 530, -113, -384 }, // genie_ph2_headroll_0004
    { 34, 1110, 2, 552, 528, -114, -383 }, // genie_ph2_headroll_0005
    { 32, 1111, 1075, 553, 528, -114, -381 }, // genie_ph2_headroll_0006
    { 34, 2, 534, 552, 524, -113, -378 }, // genie_ph2_headroll_0007
    { 34, 556, 534, 552, 525, -114, -380 }, // genie_ph2_headroll_0008
    { 34, 1110, 1060, 552, 523, -113, -376 }, // genie_ph2_headroll_0009
    { 32, 2, 1076, 553, 528, -113, -382 }, // genie_ph2_headroll_0010
    { 34, 1110, 532, 552, 526, -114, -381 }, // genie_ph2_headroll_0011
    { 34, 556, 2, 552, 530, -113, -383 }, // genie_ph2_headroll_0012
    { 33, 556, 548, 552, 540, -113, -394 }, // genie_ph2_headroll_0013
    { 33, 1110, 2, 552, 542, -114, -397 }, // genie_ph2_headroll_0014
    { 31, 1451, 1119, 553, 552, -114, -405 }, // genie_ph2_headroll_0015
    { 32, 557, 1076, 552, 550, -113, -404 }, // genie_ph2_headroll_0016
    { 31, 1451, 563, 552, 554, -114, -409 }, // genie_ph2_headroll_0017
    { 32, 2, 2, 552, 553, -113, -406 }, // genie_ph2_headroll_0018
    { 33, 556, 2, 552, 544, -113, -398 }, // genie_ph2_headroll_0019
    { 28, 1106, 1452, 573, 534, -287, -409 }, // genie_ph2_aha_0001
    { 28, 2, 1454, 593, 516, -295, -398 }, // genie_ph2_aha_0002
    { 27, 1119, 1458, 602, 504, -298, -390 }, // genie_ph2_aha_0003
    { 27, 514, 1474, 603, 491, -299, -380 }, // genie_ph2_aha_0004
    { 32, 2, 557, 540, 480, -256, -373 }, // genie_ph2_aha_0005
    { 26, 875, 1638, 429, 396, -204, -295 }, // genie_ph2_aha_0006
    { 26, 875, 1638, 429, 396, -204, -295 }, // genie_ph2_aha_0006
    { 26, 875, 1638, 429, 396, -204, -295 }, // genie_ph2_aha_0006
    { 26, 875, 1638, 429, 396, -204, -295 }, // genie_ph2_aha_0006
    { 26, 875, 1638, 429, 396, -204, -295 }, // genie_ph2_aha_0006
    { 26, 875, 1638, 429, 396, -204, -295 }, // genie_ph2_aha_0006
    { 26, 875, 1638, 429, 396, -204, -295 }, // genie_ph2_aha_0006
    { 26, 875, 1638, 429, 396, -204, -295 }, // genie_ph2_aha_0006
    { 35, 893, 1028, 428, 479, -204, -378 }, // genie_ph2_laugh_0001
    { 35, 456, 539, 439, 487, -207, -384 }, // genie_ph2_laugh_0002
    { 35, 440, 1068, 451, 495, -212, -391 }, // genie_ph2_laugh_0003
    { 35, 2, 2, 465, 535, -218, -430 }, // genie_ph2_laugh_0004
    { 34, 556, 1061, 479, 544, -224, -441 }, // genie_ph2_laugh_0005
    { 35, 2, 539, 452, 527, -212, -423 }, // genie_ph2_laugh_0003a
    { 35, 2, 1068, 436, 520, -207, -416 }, // genie_ph2_laugh_0002a
    { 35, 893, 1028, 428, 479, -204, -378 }, // genie_ph2_laugh_0001
    { 35, 456, 539, 439, 487, -207, -384 }, // genie_ph2_laugh_0002
    { 35, 440, 1068, 451, 495, -212, -391 }, // genie_ph2_laugh_0003
    { 35, 2, 2, 465, 535, -218, -430 }, // genie_ph2_laugh_0004
    { 34, 556, 1061, 479, 544, -224, -441 }, // genie_ph2_laugh_0005
    { 35, 2, 539, 452, 527, -212, -423 }, // genie_ph2_laugh_0003a
    { 35, 2, 1068, 436, 520, -207, -416 }, // genie_ph2_laugh_0002a
    { 35, 893, 1028, 428, 479, -204, -378 }, // genie_ph2_laugh_0001
    { 35, 456, 539, 439, 487, -207, -384 }, // genie_ph2_laugh_0002
    { 35, 440, 1068, 451, 495, -212, -391 }, // genie_ph2_laugh_0003
    { 35, 2, 2, 465, 535, -218, -430 }, // genie_ph2_laugh_0004
    { 34, 556, 1061, 479, 544, -224, -441 }, // genie_ph2_laugh_0005
    { 35, 2, 539, 452, 527, -212, -423 }, // genie_ph2_laugh_0003a
    { 35, 2, 1068, 436, 520, -207, -416 }, // genie_ph2_laugh_0002a
    { 35, 893, 1028, 428, 479, -204, -378 }, // genie_ph2_laugh_0001
    { 35, 456, 539, 439, 487, -207, -384 }, // genie_ph2_laugh_0002
    { 35, 440, 1068, 451, 495, -212, -391 }, // genie_ph2_laugh_0003
    { 35, 2, 2, 465, 535, -218, -430 }, // genie_ph2_laugh_0004
    { 34, 556, 1061, 479, 544, -224, -441 }, // genie_ph2_laugh_0005
    { 35, 2, 539, 452, 527, -212, -423 }, // genie_ph2_laugh_0003a
    { 35, 2, 1068, 436, 520, -207, -416 }, // genie_ph2_laugh_0002a
    { 35, 893, 1028, 428, 479, -204, -378 }, // genie_ph2_laugh_0001
    { 35, 456, 539, 439, 487, -207, -384 }, // genie_ph2_laugh_0002
    { 35, 440, 1068, 451, 495, -212, -391 }, // genie_ph2_laugh_0003
    { 35, 2, 2, 465, 535, -218, -430 }, // genie_ph2_laugh_0004
    { 34, 556, 1061, 479, 544, -224, -441 }, // genie_ph2_laugh_0005
    { 35, 2, 539, 452, 527, -212, -423 }, // genie_ph2_laugh_0003a
    { 35, 2, 1068, 436, 520, -207, -416 }, // genie_ph2_laugh_0002a
    { 35, 893, 1028, 428, 479, -204, -378 }, // genie_ph2_laugh_0001
    { 35, 456, 539, 439, 487, -207, -384 }, // genie_ph2_laugh_0002
    { 35, 440, 1068, 451, 495, -212, -391 }, // genie_ph2_laugh_0003
    { 35, 2, 2, 465, 535, -218, -430 }, // genie_ph2_laugh_0004
    { 34, 556, 1061, 479, 544, -224, -441 }, // genie_ph2_laugh_0005
    { 35, 2, 539, 452, 527, -212, -423 }, // genie_ph2_laugh_0003a
    { 35, 2, 1068, 436, 520, -207, -416 }, // genie_ph2_laugh_0002a
    { 35, 893, 1028, 428, 479, -204, -378 }, // genie_ph2_laugh_0001
    { 35, 469, 2, 455, 469, -201, -369 }, // genie_ph2_aha_morph_0001
    { 34, 2, 1588, 398, 450, -196, -352 }, // genie_ph2_aha_morph_0002
    { 32, 2, 1606, 387, 432, -196, -337 }, // genie_ph2_aha_morph_0003
    { 27, 2, 1622, 376, 420, -199, -317 }, // genie_ph2_aha_morph_0004
    { 32, 783, 1628, 345, 390, -188, -283 }, // genie_ph2_aha_morph_0005
    { 32, 391, 1628, 390, 391, -203, -278 }, // genie_ph2_aha_morph_0006
    { 26, 1306, 1635, 419, 355, -254, -256 }, // genie_ph2_aha_morph_0007
    { 35, 440, 1565, 463, 479, -284, -229 }, // genie_ph2_aha_morph_0008
    { 28, 597, 1452, 507, 590, -317, -273 }, // genie_ph2_aha_morph_0009
    { 31, 598, 646, 504, 628, -305, -220 }, // genie_ph2_aha_morph_0010
    { 30, 1283, 673, 444, 668, -248, -222 }, // genie_ph2_aha_morph_0011
    { 29, 1005, 2, 413, 691, -218, -222 }, // genie_ph2_aha_morph_0012
    { 30, 833, 686, 448, 680, -257, -229 }, // genie_ph2_aha_morph_0013
    { 30, 2, 2, 372, 687, -181, -230 }, // genie_ph2_aha_morph_0014
    { 30, 1385, 1343, 463, 663, -274, -232 }, // genie_ph2_aha_morph_0015
    { 29, 807, 1386, 369, 660, -180, -231 }, // genie_ph2_aha_morph_0016
    { 31, 604, 1276, 370, 623, -180, -231 }, // genie_ph2_aha_morph_0017
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 26, 1727, 1628, 310, 301, -155, -151 }, // genie_ph2_headroll_fx
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 32, 1385, 1828, 247, 214, -124, -439 }, // genie_ph2_bulb_0001
    { 31, 1591, 1673, 259, 221, -129, -443 }, // genie_ph2_bulb_0002
    { 31, 1309, 1673, 280, 245, -141, -457 }, // genie_ph2_bulb_0003
    { 31, 1309, 1673, 280, 245, -141, -457 }, // genie_ph2_bulb_0003
    { 29, 1807, 1781, 198, 185, -97, -410 }, // genie_ph2_bulb_0005
    { 29, 1807, 1781, 198, 185, -97, -410 }, // genie_ph2_bulb_0005
    { 29, 1807, 1781, 198, 185, -97, -410 }, // genie_ph2_bulb_0005
    { 29, 1807, 1781, 198, 185, -97, -410 }, // genie_ph2_bulb_0005
    { 29, 1807, 1781, 198, 185, -97, -410 }, // genie_ph2_bulb_0005
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 29, 1807, 1386, 225, 191, -109, -446 }, // genie_ph2_laugh_fx_0001
    { 32, 1130, 1833, 242, 209, -119, -456 }, // genie_ph2_laugh_fx_0002
    { 32, 1385, 1605, 251, 221, -124, -463 }, // genie_ph2_laugh_fx_0003
    { 32, 1130, 1605, 253, 226, -127, -467 }, // genie_ph2_laugh_fx_0004
    { 29, 1807, 1386, 225, 191, -109, -446 }, // genie_ph2_laugh_fx_0001
    { 32, 1130, 1833, 242, 209, -119, -456 }, // genie_ph2_laugh_fx_0002
    { 32, 1385, 1605, 251, 221, -124, -463 }, // genie_ph2_laugh_fx_0003
    { 32, 1130, 1605, 253, 226, -127, -467 }, // genie_ph2_laugh_fx_0004
    { 29, 1807, 1386, 225, 191, -109, -446 }, // genie_ph2_laugh_fx_0001
    { 32, 1130, 1833, 242, 209, -119, -456 }, // genie_ph2_laugh_fx_0002
    { 32, 1385, 1605, 251, 221, -124, -463 }, // genie_ph2_laugh_fx_0003
    { 32, 1130, 1605, 253, 226, -127, -467 }, // genie_ph2_laugh_fx_0004
    { 29, 1807, 1386, 225, 191, -109, -446 }, // genie_ph2_laugh_fx_0001
    { 32, 1130, 1833, 242, 209, -119, -456 }, // genie_ph2_laugh_fx_0002
    { 32, 1385, 1605, 251, 221, -124, -463 }, // genie_ph2_laugh_fx_0003
    { 32, 1130, 1605, 253, 226, -127, -467 }, // genie_ph2_laugh_fx_0004
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 29, 1807, 1386, 225, 191, -109, -446 }, // genie_ph2_laugh_fx_0001
    { 32, 1130, 1833, 242, 209, -119, -456 }, // genie_ph2_laugh_fx_0002
    { 32, 1385, 1605, 251, 221, -124, -463 }, // genie_ph2_laugh_fx_0003
    { 32, 1130, 1605, 253, 226, -127, -467 }, // genie_ph2_laugh_fx_0004
    { 29, 1807, 1386, 225, 191, -109, -446 }, // genie_ph2_laugh_fx_0001
    { 32, 1130, 1833, 242, 209, -119, -456 }, // genie_ph2_laugh_fx_0002
    { 32, 1385, 1605, 251, 221, -124, -463 }, // genie_ph2_laugh_fx_0003
    { 32, 1130, 1605, 253, 226, -127, -467 }, // genie_ph2_laugh_fx_0004
    { 29, 1807, 1386, 225, 191, -109, -446 }, // genie_ph2_laugh_fx_0001
    { 32, 1130, 1833, 242, 209, -119, -456 }, // genie_ph2_laugh_fx_0002
    { 32, 1385, 1605, 251, 221, -124, -463 }, // genie_ph2_laugh_fx_0003
    { 32, 1130, 1605, 253, 226, -127, -467 }, // genie_ph2_laugh_fx_0004
    { 29, 1807, 1386, 225, 191, -109, -446 }, // genie_ph2_laugh_fx_0001
    { 32, 1130, 1833, 242, 209, -119, -456 }, // genie_ph2_laugh_fx_0002
    { 32, 1385, 1605, 251, 221, -124, -463 }, // genie_ph2_laugh_fx_0003
    { 32, 1130, 1605, 253, 226, -127, -467 }, // genie_ph2_laugh_fx_0004
    { 29, 1807, 1386, 225, 191, -109, -446 }, // genie_ph2_laugh_fx_0001
    { 32, 1130, 1833, 242, 209, -119, -456 }, // genie_ph2_laugh_fx_0002
    { 32, 1385, 1605, 251, 221, -124, -463 }, // genie_ph2_laugh_fx_0003
    { 32, 1130, 1605, 253, 226, -127, -467 }, // genie_ph2_laugh_fx_0004
    { 29, 1807, 1386, 225, 191, -109, -446 }, // genie_ph2_laugh_fx_0001
    { 32, 1130, 1833, 242, 209, -119, -456 }, // genie_ph2_laugh_fx_0002
    { 32, 1385, 1605, 251, 221, -124, -463 }, // genie_ph2_laugh_fx_0003
    { 32, 1130, 1605, 253, 226, -127, -467 }, // genie_ph2_laugh_fx_0004
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 31, 1224, 2, 360, 559, -182, -227 }, // genie_ph2_marionette_intro_0002
    { 31, 1104, 628, 345, 565, -180, -233 }, // genie_ph2_marionette_intro_0003
    { 28, 1716, 1445, 322, 572, -175, -240 }, // genie_ph2_marionette_intro_0004
    { 29, 2, 1416, 317, 630, -167, -298 }, // genie_ph2_marionette_intro_0005
    { 29, 2, 2, 317, 705, -164, -373 }, // genie_ph2_marionette_intro_0006
    { 27, 200, 812, 312, 804, -159, -472 }, // genie_ph2_marionette_intro_0007
    { 26, 2, 903, 312, 898, -159, -566 }, // genie_ph2_marionette_intro_0008
    { 26, 223, 2, 312, 898, -159, -566 }, // genie_ph2_marionette_intro_0009
    { 26, 316, 902, 253, 898, -127, -566 }, // genie_ph2_marionette_intro_0010
    { 26, 2, 2, 219, 899, -127, -567 }, // genie_ph2_marionette_intro_0011
    { 30, 874, 2, 220, 679, -121, -566 }, // genie_ph2_marionette_intro_0012
    { 29, 807, 701, 196, 613, -66, -566 }, // genie_ph2_marionette_intro_0013
    { 27, 1723, 1455, 225, 581, -73, -566 }, // genie_ph2_marionette_intro_0014
    { 32, 1666, 505, 306, 496, -114, -566 }, // genie_ph2_marionette_intro_0015
    { 32, 1666, 1003, 317, 473, -135, -566 }, // genie_ph2_marionette_intro_0016
    { 33, 1664, 2, 343, 453, -142, -566 }, // genie_ph2_marionette_intro_0017
    { 32, 1666, 1478, 347, 457, -160, -566 }, // genie_ph2_marionette_intro_0018
    { 29, 448, 705, 357, 698, -164, -566 }, // genie_ph2_marionette_intro_0019
    { 32, 1666, 2, 357, 501, -160, -566 }, // genie_ph2_marionette_intro_0020
    { 31, 1586, 2, 356, 539, -151, -566 }, // genie_ph2_marionette_intro_0021
    { 31, 976, 1276, 331, 615, -120, -566 }, // genie_ph2_marionette_intro_0022
    { 30, 1729, 666, 306, 653, -119, -566 }, // genie_ph2_marionette_intro_0023
    { 30, 563, 1372, 244, 674, -92, -567 }, // genie_ph2_marionette_intro_0024
    { 29, 524, 2, 232, 698, -72, -590 }, // genie_ph2_marionette_idle_0013
    { 29, 1005, 695, 245, 689, -81, -586 }, // genie_ph2_marionette_idle_0014
    { 30, 239, 691, 322, 685, -110, -589 }, // genie_ph2_marionette_idle_0015
    { 30, 1095, 1368, 288, 670, -113, -587 }, // genie_ph2_marionette_idle_0016
    { 30, 1676, 2, 291, 662, -108, -591 }, // genie_ph2_marionette_idle_0017
    { 31, 2, 656, 284, 652, -98, -589 }, // genie_ph2_marionette_idle_0018
    { 29, 448, 1405, 300, 641, -110, -590 }, // genie_ph2_marionette_idle_0019
    { 31, 317, 2, 304, 642, -113, -587 }, // genie_ph2_marionette_idle_0020
    { 31, 2, 1310, 305, 649, -119, -587 }, // genie_ph2_marionette_idle_0021
    { 30, 1382, 2, 292, 664, -110, -589 }, // genie_ph2_marionette_idle_0022
    { 30, 1096, 2, 284, 669, -103, -581 }, // genie_ph2_marionette_idle_0023
    { 30, 563, 687, 268, 683, -91, -586 }, // genie_ph2_marionette_idle_0024
    { 29, 758, 2, 245, 697, -79, -587 }, // genie_ph2_marionette_idle_0025
    { 29, 1483, 695, 221, 688, -62, -577 }, // genie_ph2_marionette_idle_0026
    { 29, 1712, 694, 207, 690, -43, -580 }, // genie_ph2_marionette_idle_0027
    { 30, 664, 2, 208, 682, -32, -574 }, // genie_ph2_marionette_idle_0028
    { 30, 2, 691, 235, 687, -50, -576 }, // genie_ph2_marionette_idle_0029
    { 30, 833, 1368, 260, 675, -73, -568 }, // genie_ph2_marionette_idle_0030
    { 30, 239, 1378, 286, 668, -92, -565 }, // genie_ph2_marionette_idle_0031
    { 31, 288, 656, 308, 646, -100, -562 }, // genie_ph2_marionette_idle_0032
    { 31, 309, 1304, 293, 640, -78, -575 }, // genie_ph2_marionette_idle_0001
    { 31, 936, 2, 286, 624, -67, -564 }, // genie_ph2_marionette_idle_0002
    { 27, 209, 2, 313, 737, -94, -563 }, // genie_ph2_marionette_idle_0003
    { 31, 623, 2, 311, 626, -89, -560 }, // genie_ph2_marionette_idle_0004
    { 29, 1490, 1386, 315, 653, -94, -563 }, // genie_ph2_marionette_idle_0005
    { 31, 2, 2, 313, 652, -92, -556 }, // genie_ph2_marionette_idle_0006
    { 29, 1178, 1386, 310, 660, -94, -559 }, // genie_ph2_marionette_idle_0007
    { 30, 376, 2, 286, 683, -78, -565 }, // genie_ph2_marionette_idle_0008
    { 29, 1420, 2, 290, 691, -65, -558 }, // genie_ph2_marionette_idle_0009
    { 29, 1252, 695, 229, 689, -54, -558 }, // genie_ph2_marionette_idle_0010
    { 29, 321, 2, 201, 701, -47, -574 }, // genie_ph2_marionette_idle_0011
    { 29, 250, 709, 196, 702, -40, -581 }, // genie_ph2_marionette_idle_0012
    { 29, 1712, 2, 218, 690, -64, -590 }, // genie_marionette_shoot_0001
    { 28, 2, 728, 215, 724, -83, -611 }, // genie_marionette_shoot_0002
    { 28, 1838, 2, 186, 709, -51, -598 }, // genie_marionette_shoot_0003
    { 27, 746, 734, 227, 729, -83, -622 }, // genie_marionette_shoot_0004
    { 27, 514, 741, 230, 731, -88, -625 }, // genie_marionette_shoot_0005
    { 28, 2, 2, 235, 724, -97, -619 }, // genie_marionette_shoot_0006
    { 28, 1481, 726, 233, 720, -98, -615 }, // genie_marionette_shoot_0007
    { 28, 1232, 2, 247, 723, -117, -622 }, // genie_marionette_shoot_0008
    { 27, 1243, 2, 264, 728, -133, -622 }, // genie_marionette_shoot_0009
    { 28, 949, 2, 281, 723, -150, -621 }, // genie_marionette_shoot_0010
    { 28, 939, 727, 302, 723, -172, -621 }, // genie_marionette_shoot_0011
    { 27, 524, 2, 348, 730, -217, -624 }, // genie_marionette_shoot_0012
    { 28, 581, 727, 356, 723, -225, -622 }, // genie_marionette_shoot_0013
    { 28, 239, 2, 358, 723, -228, -622 }, // genie_marionette_shoot_0014
    { 27, 1509, 2, 357, 725, -227, -624 }, // genie_marionette_shoot_0015
    { 27, 1509, 2, 357, 725, -227, -624 }, // genie_marionette_shoot_0015
    { 27, 1509, 729, 369, 724, -238, -621 }, // genie_marionette_shoot_0016
    { 27, 1509, 729, 369, 724, -238, -621 }, // genie_marionette_shoot_0016
    { 27, 975, 732, 358, 724, -227, -623 }, // genie_marionette_shoot_0017
    { 27, 975, 732, 358, 724, -227, -623 }, // genie_marionette_shoot_0017
    { 27, 975, 732, 358, 724, -227, -623 }, // genie_marionette_shoot_0017
    { 27, 975, 732, 358, 724, -227, -623 }, // genie_marionette_shoot_0017
    { 28, 219, 728, 360, 723, -230, -622 }, // genie_marionette_shoot_0018
    { 27, 874, 2, 367, 728, -236, -622 }, // genie_marionette_shoot_0019
    { 28, 1481, 2, 355, 722, -224, -622 }, // genie_marionette_shoot_0020
    { 27, 975, 732, 358, 724, -227, -623 }, // genie_marionette_shoot_0017
    { 28, 219, 728, 360, 723, -230, -622 }, // genie_marionette_shoot_0018
    { 27, 874, 2, 367, 728, -236, -622 }, // genie_marionette_shoot_0019
    { 28, 1481, 2, 355, 722, -224, -622 }, // genie_marionette_shoot_0020
    { 27, 975, 732, 358, 724, -227, -623 }, // genie_marionette_shoot_0017
    { 28, 599, 2, 348, 723, -218, -622 }, // genie_marionette_shoot_0021
    { 28, 1716, 726, 300, 717, -163, -614 }, // genie_marionette_shoot_0022
    { 29, 2, 709, 246, 705, -102, -601 }, // genie_marionette_shoot_0023
    { 28, 1243, 727, 220, 708, -70, -601 }, // genie_marionette_shoot_0024
    { 26, 935, 2, 218, 815, -70, -696 }, // genie_ph2_marionette_death_0001
    { 26, 571, 821, 201, 816, -63, -694 }, // genie_ph2_marionette_death_0002
    { 26, 966, 819, 190, 815, -56, -696 }, // genie_ph2_marionette_death_0003
    { 26, 1589, 816, 185, 809, -53, -693 }, // genie_ph2_marionette_death_0004
    { 26, 1788, 815, 185, 811, -49, -694 }, // genie_ph2_marionette_death_0005
    { 27, 2, 812, 196, 808, -48, -694 }, // genie_ph2_marionette_death_0006
    { 26, 1378, 816, 209, 810, -53, -697 }, // genie_ph2_marionette_death_0007
    { 27, 2, 2, 205, 808, -58, -693 }, // genie_ph2_marionette_death_0008
    { 26, 1344, 2, 240, 812, -75, -694 }, // genie_ph2_marionette_death_0009
    { 26, 1158, 819, 218, 814, -59, -697 }, // genie_ph2_marionette_death_0010
    { 26, 1586, 2, 200, 812, -54, -697 }, // genie_ph2_marionette_death_0011
    { 26, 774, 820, 190, 816, -52, -694 }, // genie_ph2_marionette_death_0012
    { 26, 1155, 2, 187, 815, -58, -692 }, // genie_ph2_marionette_death_0013
    { 26, 537, 2, 196, 817, -68, -697 }, // genie_ph2_marionette_death_0014
    { 26, 1788, 2, 207, 811, -77, -694 }, // genie_ph2_marionette_death_0015
    { 26, 735, 2, 198, 816, -64, -697 }, // genie_ph2_marionette_death_0016
    { 29, 321, 1917, 125, 107, -312, -247 }, // marionette_spark_0002
    { 26, 1862, 1931, 125, 109, -323, -214 }, // marionette_spark_0003
    { 26, 1727, 1931, 133, 101, -310, -268 }, // marionette_spark_0004
    { 27, 1335, 1377, 111, 76, -307, -206 }, // marionette_spark_0005
    { 29, 321, 1917, 125, 107, -311, -246 }, // marionette_spark_0002
    { 26, 1862, 1931, 125, 109, -324, -215 }, // marionette_spark_0003
    { 26, 1727, 1931, 133, 101, -321, -263 }, // marionette_spark_0004
    { 27, 1335, 1377, 111, 76, -308, -206 }, // marionette_spark_0005
    { 29, 321, 1413, 123, 127, -59, -58 }, // genie_ph2_marionette_hat_attack_0001
    { 29, 1921, 946, 123, 121, -59, -52 }, // genie_ph2_marionette_hat_attack_0002
    { 29, 321, 1795, 125, 120, -59, -51 }, // genie_ph2_marionette_hat_attack_0003
    { 27, 1335, 1125, 128, 126, -59, -56 }, // genie_ph2_marionette_hat_attack_0004
    { 27, 1880, 1235, 130, 127, -55, -57 }, // genie_ph2_marionette_hat_attack_0005
    { 27, 1335, 864, 129, 128, -59, -58 }, // genie_ph2_marionette_hat_attack_0006
    { 27, 1880, 1102, 131, 131, -61, -57 }, // genie_ph2_marionette_hat_attack_0007
    { 27, 1335, 994, 126, 129, -60, -56 }, // genie_ph2_marionette_hat_attack_0008
    { 27, 1335, 732, 122, 130, -58, -57 }, // genie_ph2_marionette_hat_attack_0009
    { 29, 321, 1542, 121, 127, -58, -53 }, // genie_ph2_marionette_hat_attack_0010
    { 29, 1921, 820, 121, 124, -60, -52 }, // genie_ph2_marionette_hat_attack_0011
    { 29, 321, 1671, 125, 122, -64, -51 }, // genie_ph2_marionette_hat_attack_0012
    { 27, 1880, 976, 132, 124, -69, -53 }, // genie_ph2_marionette_hat_attack_0013
    { 30, 1850, 1691, 126, 124, -63, -57 }, // genie_ph2_marionette_hat_attack_0014
    { 29, 1921, 1069, 120, 123, -58, -56 }, // genie_ph2_marionette_hat_attack_0015
    { 29, 1921, 694, 123, 124, -59, -57 }, // genie_ph2_marionette_hat_attack_0016
    { 27, 1868, 569, 125, 134, -59, -66 }, // genie_ph2_marionette_hat_attack_0017
    { 26, 729, 1909, 121, 137, -60, -66 }, // genie_ph2_marionette_hat_attack_0018
    { 27, 1880, 288, 124, 140, -61, -67 }, // genie_ph2_marionette_hat_attack_0019
    { 27, 1880, 2, 122, 141, -60, -67 }, // genie_ph2_marionette_hat_attack_0020
    { 27, 380, 1905, 124, 141, -59, -68 }, // genie_ph2_marionette_hat_attack_0021
    { 26, 741, 1639, 128, 142, -60, -69 }, // genie_ph2_marionette_hat_attack_0022
    { 26, 741, 1639, 128, 142, -60, -69 }, // genie_ph2_marionette_hat_attack_0022
    { 27, 1880, 145, 110, 141, -53, -55 }, // genie_ph2_marionette_hat_attack_0023
    { 29, 1932, 2, 103, 126, -51, -39 }, // genie_ph2_marionette_hat_attack_0024
    { 29, 1932, 2, 103, 126, -51, -39 }, // genie_ph2_marionette_hat_attack_0024
    { 29, 1932, 255, 107, 121, -51, -35 }, // genie_ph2_marionette_hat_attack_0025
    { 29, 1932, 378, 108, 117, -53, -33 }, // genie_ph2_marionette_hat_attack_0026
    { 29, 1932, 130, 114, 123, -55, -44 }, // genie_ph2_marionette_hat_attack_0027
    { 27, 1880, 705, 122, 134, -59, -57 }, // genie_ph2_marionette_hat_attack_0028
    { 27, 1880, 430, 121, 137, -59, -63 }, // genie_ph2_marionette_hat_attack_0029
    { 26, 741, 1639, 128, 142, -60, -69 }, // genie_ph2_marionette_hat_attack_0022
    { 26, 741, 1639, 128, 142, -60, -69 }, // genie_ph2_marionette_hat_attack_0022
    { 27, 1335, 1253, 128, 122, -61, -60 }, // genie_ph2_marionette_hat_attack_fx_0001
    { 26, 571, 1639, 168, 162, -82, -78 }, // genie_ph2_marionette_hat_attack_fx_0002
    { 29, 1807, 1579, 206, 200, -102, -101 }, // genie_ph2_marionette_hat_attack_fx_0003
    { 30, 1850, 1321, 195, 187, -98, -94 }, // genie_ph2_marionette_hat_attack_fx_0004
    { 30, 1850, 1510, 183, 179, -95, -90 }, // genie_ph2_marionette_hat_attack_fx_0005
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 27, 380, 1905, 124, 141, -59, -68 }, // genie_ph2_marionette_hat_attack_0021
    { 26, 741, 1639, 128, 142, -60, -69 }, // genie_ph2_marionette_hat_attack_0022
    { 27, 380, 1618, 120, 142, -60, -70 }, // genie_ph2_marionette_hat_attack_0030
    { 27, 380, 1618, 120, 142, -60, -70 }, // genie_ph2_marionette_hat_attack_0030
    { 27, 380, 1618, 120, 142, -60, -70 }, // genie_ph2_marionette_hat_attack_0030
    { 27, 380, 1618, 120, 142, -60, -70 }, // genie_ph2_marionette_hat_attack_0030
    { 27, 380, 1762, 126, 141, -61, -70 }, // genie_ph2_marionette_hat_attack_0031
    { 27, 1880, 841, 123, 133, -60, -66 }, // genie_ph2_marionette_hat_attack_0032
    { 26, 530, 1983, 84, 47, -41, -21 }, // genie_ghost_ball_blue_0001
    { 26, 616, 1983, 76, 46, -41, -20 }, // genie_ghost_ball_blue_0002
    { 26, 1975, 933, 66, 53, -39, -23 }, // genie_ghost_ball_blue_0003
    { 26, 1989, 1931, 57, 57, -39, -28 }, // genie_ghost_ball_blue_0004
    { 26, 1975, 1160, 58, 55, -40, -25 }, // genie_ghost_ball_blue_0005
    { 26, 1975, 933, 66, 53, -39, -23 }, // genie_ghost_ball_blue_0003
    { 26, 616, 1983, 76, 46, -41, -20 }, // genie_ghost_ball_blue_0002
    { 26, 530, 1983, 84, 47, -41, -21 }, // genie_ghost_ball_blue_0001
    { 26, 1565, 1992, 85, 45, -41, -21 }, // genie_ghost_ball_pink_0001
    { 26, 1652, 1992, 73, 49, -41, -22 }, // genie_ghost_ball_pink_0002
    { 26, 1975, 815, 68, 51, -41, -24 }, // genie_ghost_ball_pink_0003
    { 26, 1975, 1047, 60, 57, -39, -28 }, // genie_ghost_ball_pink_0004
    { 26, 1975, 1106, 60, 52, -41, -25 }, // genie_ghost_ball_pink_0005
    { 26, 1975, 815, 68, 51, -41, -24 }, // genie_ghost_ball_pink_0003
    { 26, 1652, 1992, 73, 49, -41, -22 }, // genie_ghost_ball_pink_0002
    { 26, 1565, 1992, 85, 45, -41, -21 }, // genie_ghost_ball_pink_0001
    { 26, 2, 2018, 44, 25, -9, -11 }, // orb_bullet_stream_0001
    { 26, 1459, 1992, 104, 30, 18, -10 }, // orb_bullet_stream_0002
    { 26, 1306, 1992, 151, 35, 154, -14 }, // orb_bullet_stream_0003
    { 26, 2, 1983, 526, 33, 6, -15 }, // orb_bullet_stream_0004
    { 26, 2, 1909, 725, 37, 67, -17 }, // orb_bullet_stream_0005
    { 26, 2, 1869, 841, 38, 198, -16 }, // orb_bullet_stream_0006
    { 26, 2, 1803, 871, 32, 232, -14 }, // orb_bullet_stream_0007
    { 26, 2, 1948, 692, 33, 255, -16 }, // orb_bullet_stream_0008
    { 26, 2, 1837, 843, 30, 271, -16 }, // orb_bullet_stream_0009
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 26, 2, 2018, 44, 25, -9, -11 }, // orb_bullet_stream_0001
    { 26, 1459, 1992, 104, 30, 18, -10 }, // orb_bullet_stream_0002
    { 26, 1306, 1992, 151, 35, 154, -14 }, // orb_bullet_stream_0003
    { 26, 2, 1983, 526, 33, 6, -15 }, // orb_bullet_stream_0004
    { 26, 2, 1909, 725, 37, 67, -17 }, // orb_bullet_stream_0005
    { 26, 2, 1869, 841, 38, 198, -16 }, // orb_bullet_stream_0006
    { 26, 2, 1803, 871, 32, 232, -14 }, // orb_bullet_stream_0007
    { 26, 2, 1948, 692, 33, 255, -16 }, // orb_bullet_stream_0008
    { 26, 2, 1837, 843, 30, 271, -16 }, // orb_bullet_stream_0009
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 26, 1997, 2, 41, 30, -21, -13 }, // blimp_enemy_bullet_a_0001_0
    { 26, 696, 1948, 31, 32, -16, -15 }, // blimp_enemy_bullet_a_0002
    { 26, 845, 1869, 27, 36, -12, -20 }, // blimp_enemy_bullet_a_0003
    { 26, 1997, 549, 32, 31, -13, -18 }, // blimp_enemy_bullet_a_0004
    { 26, 48, 2018, 37, 26, -15, -14 }, // blimp_enemy_bullet_a_0005
    { 26, 1997, 582, 32, 30, -13, -16 }, // blimp_enemy_bullet_a_0006
    { 26, 1997, 259, 29, 37, -11, -23 }, // blimp_enemy_bullet_a_0007
    { 26, 1997, 614, 32, 30, -15, -17 }, // blimp_enemy_bullet_a_0008
    { 26, 694, 1983, 33, 44, -18, -21 }, // blimp_enemy_bullet_b_0001
    { 26, 1997, 223, 37, 34, -17, -14 }, // blimp_enemy_bullet_b_0002
    { 26, 1997, 336, 36, 35, -17, -17 }, // blimp_enemy_bullet_b_0003
    { 26, 537, 821, 27, 42, -12, -21 }, // blimp_enemy_bullet_b_0004
    { 26, 1997, 147, 37, 37, -21, -18 }, // blimp_enemy_bullet_b_0005
    { 26, 1997, 110, 38, 35, -22, -18 }, // blimp_enemy_bullet_b_0006
    { 26, 1997, 34, 40, 33, -21, -14 }, // blimp_enemy_bullet_c_0001
    { 26, 1997, 186, 37, 35, -18, -15 }, // blimp_enemy_bullet_c_0002
    { 26, 1997, 407, 34, 35, -15, -18 }, // blimp_enemy_bullet_c_0003
    { 26, 1997, 444, 35, 33, -14, -16 }, // blimp_enemy_bullet_c_0004
    { 26, 1997, 479, 35, 32, -15, -13 }, // blimp_enemy_bullet_c_0005
    { 26, 1997, 373, 36, 32, -16, -13 }, // blimp_enemy_bullet_c_0006
    { 26, 1997, 298, 36, 36, -19, -17 }, // blimp_enemy_bullet_c_0007_0
    { 26, 537, 865, 31, 35, -16, -16 }, // blimp_enemy_bullet_c_0008
    { 26, 1997, 69, 36, 39, -20, -21 }, // blimp_enemy_bullet_c_0009
    { 26, 1997, 513, 32, 34, -16, -18 }, // blimp_enemy_bullet_c_0010
    { 26, 1989, 1990, 54, 53, -29, -26 }, // blimp_enemy_bullet_fx_a_0001
    { 26, 1975, 988, 61, 57, -32, -28 }, // blimp_enemy_bullet_fx_a_0002
    { 26, 1975, 868, 67, 63, -37, -30 }, // blimp_enemy_bullet_fx_a_0003
    { 27, 298, 741, 72, 69, -41, -35 }, // blimp_enemy_bullet_fx_a_0004
    { 27, 592, 1967, 82, 73, -43, -38 }, // blimp_enemy_bullet_fx_a_0005
    { 27, 506, 1967, 84, 77, -45, -38 }, // blimp_enemy_bullet_fx_a_0006
    { 27, 1950, 1759, 82, 84, -45, -45 }, // blimp_enemy_bullet_fx_a_0007
    { 27, 1950, 1665, 79, 92, -42, -49 }, // blimp_enemy_bullet_fx_a_0008
    { 27, 1950, 1364, 82, 102, -43, -56 }, // blimp_enemy_bullet_fx_a_0009
    { 27, 1950, 1468, 85, 98, -46, -50 }, // blimp_enemy_bullet_fx_a_0010
    { 27, 1950, 1568, 86, 95, -48, -46 }, // blimp_enemy_bullet_fx_a_0011
    { 27, 209, 741, 87, 67, -47, -41 }, // blimp_enemy_bullet_fx_a_0012
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 36, 925, 2, 370, 784, -184, -218 }, // genie_ph2_puppet+hand_intro_0001
    { 36, 1297, 2, 360, 784, -183, -227 }, // genie_ph2_puppet+hand_intro_0002
    { 36, 803, 805, 344, 798, -180, -233 }, // genie_ph2_puppet+hand_intro_0003
    { 36, 602, 2, 321, 801, -175, -240 }, // genie_ph2_puppet+hand_intro_0004
    { 36, 2, 2, 318, 941, -168, -251 }, // genie_ph2_puppet+hand_intro_0005
    { 36, 277, 945, 318, 840, -166, -253 }, // genie_ph2_puppet+hand_intro_0006
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 1249, 1332, 310, 622, -158, -256 }, // genie_ph2_puppet+hand_intro_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 2010, 2, 12, 559, -69, 26 }, // genie_ph2_puppet+hand_intro_string_a_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 36, 1719, 783, 9, 390, 84, -2 }, // genie_ph2_puppet+hand_intro_string_b_0007
    { 38, 147, 1114, 173, 134, -87, -92 }, // genie_puppet_intro_dino_0016
    { 36, 2, 1895, 196, 134, -96, -95 }, // genie_puppet_intro_dino_0001
    { 38, 191, 1555, 172, 136, -82, -97 }, // genie_puppet_intro_dino_0002
    { 38, 483, 1732, 139, 134, -63, -99 }, // genie_puppet_intro_dino_0003
    { 38, 763, 1689, 84, 135, -41, -103 }, // genie_puppet_intro_dino_0004
    { 36, 1487, 930, 62, 137, -29, -103 }, // genie_puppet_intro_dino_0005
    { 38, 834, 1826, 85, 134, -46, -102 }, // genie_puppet_intro_dino_0006
    { 38, 582, 1294, 142, 134, -79, -97 }, // genie_puppet_intro_dino_0007
    { 38, 191, 1693, 172, 133, -91, -95 }, // genie_puppet_intro_dino_0008
    { 37, 1579, 1901, 193, 134, -102, -94 }, // genie_puppet_intro_dino_0009
    { 38, 154, 852, 173, 133, -89, -93 }, // genie_puppet_intro_dino_0010
    { 38, 502, 1154, 142, 138, -65, -86 }, // genie_puppet_intro_dino_0011
    { 38, 647, 964, 85, 140, -45, -89 }, // genie_puppet_intro_dino_0012
    { 36, 1487, 788, 64, 140, -33, -89 }, // genie_puppet_intro_dino_0013
    { 38, 609, 1868, 87, 138, -41, -88 }, // genie_puppet_intro_dino_0014
    { 38, 646, 1154, 141, 136, -71, -90 }, // genie_puppet_intro_dino_0015
    { 38, 340, 266, 98, 159, -48, -63 }, // genie_puppet_intro_robot_0002
    { 38, 243, 562, 94, 162, -43, -61 }, // genie_puppet_intro_robot_0003
    { 38, 365, 1413, 113, 158, -75, -61 }, // genie_puppet_intro_robot_0004
    { 37, 1774, 1798, 88, 163, -48, -62 }, // genie_puppet_intro_robot_0005
    { 38, 256, 266, 82, 162, -43, -62 }, // genie_puppet_intro_robot_0006
    { 38, 464, 1573, 94, 157, -47, -61 }, // genie_puppet_intro_robot_0007
    { 38, 480, 1307, 100, 154, -51, -61 }, // genie_puppet_intro_robot_0008
    { 38, 399, 1150, 101, 155, -51, -61 }, // genie_puppet_intro_robot_0009
    { 38, 365, 1573, 97, 158, -47, -62 }, // genie_puppet_intro_robot_0010
    { 38, 329, 726, 93, 160, -44, -62 }, // genie_puppet_intro_robot_0011
    { 38, 157, 562, 84, 163, -38, -62 }, // genie_puppet_intro_robot_0012
    { 38, 313, 1250, 84, 161, -36, -62 }, // genie_puppet_intro_robot_0013
    { 38, 322, 987, 81, 161, -35, -62 }, // genie_puppet_intro_robot_0014
    { 38, 353, 2, 93, 159, -46, -62 }, // genie_puppet_intro_robot_0015
    { 38, 339, 430, 99, 159, -50, -62 }, // genie_puppet_intro_robot_0016
    { 38, 405, 888, 101, 155, -50, -62 }, // genie_puppet_intro_robot_0001
    { 38, 339, 591, 146, 116, -71, -83 }, // genie_puppet_intro_rock_0008
    { 38, 147, 1250, 157, 110, -74, -84 }, // genie_puppet_intro_rock_0009
    { 38, 480, 1463, 145, 105, -71, -83 }, // genie_puppet_intro_rock_0010
    { 38, 756, 1417, 137, 105, -68, -83 }, // genie_puppet_intro_rock_0011
    { 38, 697, 646, 127, 101, -63, -81 }, // genie_puppet_intro_rock_0012
    { 36, 1665, 1940, 117, 102, -59, -84 }, // genie_puppet_intro_rock_0013
    { 38, 702, 235, 124, 100, -61, -83 }, // genie_puppet_intro_rock_0014
    { 37, 165, 1942, 138, 104, -67, -83 }, // genie_puppet_intro_rock_0015
    { 38, 502, 1045, 143, 107, -72, -83 }, // genie_puppet_intro_rock_0016
    { 38, 154, 987, 154, 111, -79, -85 }, // genie_puppet_intro_rock_0001
    { 38, 157, 727, 147, 117, -77, -85 }, // genie_puppet_intro_rock_0002
    { 38, 840, 1524, 134, 120, -68, -84 }, // genie_puppet_intro_rock_0003
    { 38, 779, 749, 115, 124, -57, -83 }, // genie_puppet_intro_rock_0004
    { 38, 734, 927, 117, 125, -55, -84 }, // genie_puppet_intro_rock_0005
    { 38, 698, 338, 122, 126, -62, -84 }, // genie_puppet_intro_rock_0006
    { 38, 701, 1570, 137, 117, -63, -84 }, // genie_puppet_intro_rock_0007
    { 36, 2, 945, 63, 864, -33, -263 }, // genie_puppet_intro_0001
    { 36, 138, 945, 68, 861, -41, -263 }, // genie_puppet_intro_0002
    { 36, 208, 945, 67, 858, -43, -263 }, // genie_puppet_intro_0003
    { 36, 67, 945, 69, 863, -43, -263 }, // genie_puppet_intro_0004
    { 36, 1659, 2, 70, 779, -48, -261 }, // genie_puppet_intro_0005
    { 36, 322, 2, 71, 821, -46, -233 }, // genie_puppet_intro_0006
    { 36, 1731, 2, 83, 678, -41, -194 }, // genie_puppet_intro_0007
    { 37, 1428, 482, 82, 477, -33, -86 }, // genie_puppet_intro_0008
    { 36, 711, 1620, 86, 402, -34, -92 }, // genie_puppet_intro_0009
    { 36, 1038, 1605, 89, 350, -36, -99 }, // genie_puppet_intro_0010
    { 37, 2, 1655, 99, 289, -40, -95 }, // genie_puppet_intro_0011
    { 38, 2, 296, 121, 281, -58, -97 }, // genie_puppet_intro_0012
    { 38, 125, 296, 129, 264, -65, -94 }, // genie_puppet_intro_0013
    { 36, 420, 1787, 134, 259, -66, -91 }, // genie_puppet_intro_0014
    { 38, 2, 1376, 139, 256, -70, -94 }, // genie_puppet_intro_0015
    { 36, 277, 1787, 141, 259, -68, -94 }, // genie_puppet_intro_0016
    { 38, 2, 1114, 143, 260, -66, -94 }, // genie_puppet_intro_0017
    { 38, 2, 852, 150, 260, -68, -90 }, // genie_puppet_intro_0018
    { 38, 194, 2, 157, 262, -68, -87 }, // genie_puppet_intro_0019
    { 38, 2, 579, 153, 271, -69, -92 }, // genie_puppet_intro_0020
    { 37, 1873, 1721, 148, 318, -69, -89 }, // genie_puppet_intro_0021
    { 37, 1873, 1388, 130, 331, -74, -92 }, // genie_puppet_intro_0022
    { 37, 749, 2, 115, 510, -68, -110 }, // genie_puppet_dance_0019
    { 37, 1301, 2, 112, 480, -67, -81 }, // genie_puppet_dance_0020
    { 37, 1530, 2, 92, 475, -46, -87 }, // genie_puppet_dance_0021
    { 37, 1322, 484, 104, 479, -44, -91 }, // genie_puppet_dance_0022
    { 36, 803, 1605, 114, 433, -45, -48 }, // genie_puppet_dance_0001
    { 36, 597, 1620, 112, 421, -45, -34 }, // genie_puppet_dance_0002
    { 37, 1059, 1005, 115, 488, -47, -100 }, // genie_puppet_dance_0003
    { 37, 1464, 1444, 113, 474, -48, -88 }, // genie_puppet_dance_0004
    { 37, 1415, 2, 113, 478, -49, -89 }, // genie_puppet_dance_0005
    { 37, 940, 1014, 117, 500, -48, -105 }, // genie_puppet_dance_0006
    { 37, 645, 524, 114, 512, -44, -115 }, // genie_puppet_dance_0007
    { 37, 531, 527, 112, 522, -44, -119 }, // genie_puppet_dance_0008
    { 37, 845, 1529, 105, 502, -45, -108 }, // genie_puppet_dance_0009
    { 37, 1512, 482, 94, 476, -48, -91 }, // genie_puppet_dance_0010
    { 37, 502, 1584, 114, 462, -68, -81 }, // genie_puppet_dance_0011
    { 37, 1749, 1388, 122, 408, -75, -29 }, // genie_puppet_dance_0012
    { 37, 370, 1601, 120, 412, -72, -37 }, // genie_puppet_dance_0013
    { 36, 919, 1605, 117, 427, -71, -49 }, // genie_puppet_dance_0014
    { 37, 1402, 965, 121, 477, -72, -102 }, // genie_puppet_dance_0015
    { 37, 1282, 985, 118, 479, -71, -98 }, // genie_puppet_dance_0016
    { 37, 1525, 960, 121, 473, -73, -87 }, // genie_puppet_dance_0017
    { 37, 970, 2, 122, 502, -76, -109 }, // genie_puppet_dance_0018
    { 37, 749, 2, 115, 510, -68, -110 }, // genie_puppet_dance_0019
    { 37, 872, 509, 105, 503, -59, -111 }, // genie_puppet_up_warning_transition_0001
    { 37, 1053, 1516, 99, 493, -47, -103 }, // genie_puppet_up_warning_transition_0002
    { 37, 1106, 501, 104, 487, -45, -98 }, // genie_puppet_up_warning_transition_0003
    { 37, 1359, 1466, 103, 478, -45, -90 }, // genie_puppet_up_warning_transition_0004
    { 37, 1608, 479, 103, 467, -48, -84 }, // genie_puppet_up_warning_transition_0005
    { 37, 631, 1572, 93, 473, -51, -92 }, // genie_puppet_up_warning_transition_0006
    { 37, 1851, 466, 98, 460, -55, -82 }, // genie_puppet_up_warning_boil_0001
    { 37, 1851, 2, 96, 462, -54, -85 }, // genie_puppet_up_warning_shot_0001
    { 37, 1811, 928, 98, 458, -55, -82 }, // genie_puppet_up_warning_shot_0005
    { 37, 1648, 948, 99, 464, -54, -85 }, // genie_puppet_up_warning_shot_0006
    { 37, 1811, 928, 98, 458, -55, -82 }, // genie_puppet_up_warning_shot_0005
    { 37, 1949, 2, 94, 461, -52, -85 }, // genie_puppet_up_warning_shot_0004
    { 37, 1713, 470, 96, 464, -54, -85 }, // genie_puppet_up_warning_shot_0003
    { 37, 1911, 928, 98, 458, -55, -81 }, // genie_puppet_up_warning_shot_0002
    { 37, 1851, 2, 96, 462, -54, -85 }, // genie_puppet_up_warning_shot_0001
    { 37, 1851, 466, 98, 460, -55, -82 }, // genie_puppet_up_warning_boil_0001
    { 37, 1755, 2, 94, 463, -52, -85 }, // genie_puppet_up_warning_boil_0003
    { 37, 1851, 2, 96, 462, -54, -85 }, // genie_puppet_up_warning_shot_0001
    { 37, 1811, 928, 98, 458, -55, -82 }, // genie_puppet_up_warning_shot_0005
    { 37, 1648, 948, 99, 464, -54, -85 }, // genie_puppet_up_warning_shot_0006
    { 37, 1811, 928, 98, 458, -55, -82 }, // genie_puppet_up_warning_shot_0005
    { 37, 1949, 2, 94, 461, -52, -85 }, // genie_puppet_up_warning_shot_0004
    { 37, 1713, 470, 96, 464, -54, -85 }, // genie_puppet_up_warning_shot_0003
    { 37, 1911, 928, 98, 458, -55, -81 }, // genie_puppet_up_warning_shot_0002
    { 37, 1851, 2, 96, 462, -54, -85 }, // genie_puppet_up_warning_shot_0001
    { 37, 1176, 990, 104, 483, -53, -106 }, // genie_puppet_up_shoot_transition_0001
    { 37, 1579, 1435, 121, 464, -58, -88 }, // genie_puppet_up_shoot_transition_0002
    { 37, 1624, 2, 129, 466, -63, -90 }, // genie_puppet_up_shoot_transition_0003
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 36, 1975, 1966, 64, 78, -22, 142 }, // genie_puppet_warning_smoke_0001
    { 37, 127, 1646, 181, 294, -31, -70 }, // genie_puppet_warning_smoke_0002
    { 38, 2, 2, 190, 292, -40, -70 }, // genie_puppet_warning_smoke_0003
    { 38, 624, 1699, 137, 134, -56, 84 }, // genie_puppet_warning_smoke_0004
    { 37, 2, 1946, 161, 84, -67, 79 }, // genie_puppet_warning_smoke_0005
    { 37, 1261, 1957, 192, 86, -86, 65 }, // genie_puppet_warning_smoke_0006
    { 36, 2, 1811, 218, 82, -104, 59 }, // genie_puppet_warning_smoke_0007
    { 36, 322, 825, 228, 81, -106, 53 }, // genie_puppet_warning_smoke_0008
    { 36, 1249, 1956, 236, 76, -110, 51 }, // genie_puppet_warning_smoke_0009
    { 36, 1784, 1910, 233, 54, -103, 47 }, // genie_puppet_warning_smoke_0010
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 36, 1975, 1966, 64, 78, -22, 142 }, // genie_puppet_warning_smoke_0001
    { 37, 127, 1646, 181, 294, -31, -70 }, // genie_puppet_warning_smoke_0002
    { 38, 2, 2, 190, 292, -40, -70 }, // genie_puppet_warning_smoke_0003
    { 38, 624, 1699, 137, 134, -56, 84 }, // genie_puppet_warning_smoke_0004
    { 37, 2, 1946, 161, 84, -67, 79 }, // genie_puppet_warning_smoke_0005
    { 37, 1261, 1957, 192, 86, -86, 65 }, // genie_puppet_warning_smoke_0006
    { 36, 2, 1811, 218, 82, -104, 59 }, // genie_puppet_warning_smoke_0007
    { 36, 322, 825, 228, 81, -106, 53 }, // genie_puppet_warning_smoke_0008
    { 36, 1249, 1956, 236, 76, -110, 51 }, // genie_puppet_warning_smoke_0009
    { 36, 1784, 1910, 233, 54, -103, 47 }, // genie_puppet_warning_smoke_0010
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 37, 749, 2, 115, 510, -68, -110 }, // genie_puppet_dance_0019
    { 37, 143, 561, 124, 535, -65, -128 }, // genie_puppet_down_warning_transition_0001
    { 36, 1149, 788, 125, 540, -61, -136 }, // genie_puppet_down_warning_transition_0002
    { 37, 2, 1109, 123, 544, -57, -138 }, // genie_puppet_down_warning_transition_0003
    { 36, 1377, 788, 108, 539, -47, -136 }, // genie_puppet_down_warning_transition_0004
    { 36, 1935, 1332, 101, 535, -44, -128 }, // genie_puppet_down_warning_transition_0005
    { 36, 1276, 788, 99, 540, -48, -127 }, // genie_puppet_down_warning_transition_0006
    { 37, 282, 2, 128, 530, -77, -111 }, // genie_puppet_down_warning_boil_0001
    { 37, 152, 2, 128, 534, -76, -116 }, // genie_puppet_down_warning_shot_0001
    { 37, 866, 2, 102, 505, -48, -116 }, // genie_puppet_down_warning_shot_0005
    { 37, 952, 1516, 99, 495, -46, -111 }, // genie_puppet_down_warning_shot_0006
    { 37, 866, 2, 102, 505, -48, -116 }, // genie_puppet_down_warning_shot_0005
    { 37, 745, 1038, 98, 507, -47, -116 }, // genie_puppet_down_warning_shot_0004
    { 37, 542, 2, 98, 522, -47, -112 }, // genie_puppet_down_warning_shot_0003
    { 37, 270, 1074, 98, 529, -46, -112 }, // genie_puppet_down_warning_shot_0002
    { 37, 152, 2, 128, 534, -76, -116 }, // genie_puppet_down_warning_shot_0001
    { 37, 282, 2, 128, 530, -77, -111 }, // genie_puppet_down_warning_boil_0001
    { 37, 269, 538, 126, 534, -74, -116 }, // genie_puppet_down_warning_boil_0003
    { 37, 152, 2, 128, 534, -76, -116 }, // genie_puppet_down_warning_shot_0001
    { 37, 866, 2, 102, 505, -48, -116 }, // genie_puppet_down_warning_shot_0005
    { 37, 952, 1516, 99, 495, -46, -111 }, // genie_puppet_down_warning_shot_0006
    { 37, 866, 2, 102, 505, -48, -116 }, // genie_puppet_down_warning_shot_0005
    { 37, 745, 1038, 98, 507, -47, -116 }, // genie_puppet_down_warning_shot_0004
    { 37, 542, 2, 98, 522, -47, -112 }, // genie_puppet_down_warning_shot_0003
    { 37, 270, 1074, 98, 529, -46, -112 }, // genie_puppet_down_warning_shot_0002
    { 37, 152, 2, 128, 534, -76, -116 }, // genie_puppet_down_warning_shot_0001
    { 37, 642, 2, 105, 520, -49, -122 }, // genie_puppet_down_shoot_transition_0001
    { 37, 1094, 2, 117, 497, -57, -121 }, // genie_puppet_down_shoot_transition_0002
    { 37, 979, 506, 125, 497, -62, -123 }, // genie_puppet_down_shoot_transition_0003
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 36, 1975, 1966, 64, 78, -22, 142 }, // genie_puppet_warning_smoke_0001
    { 37, 127, 1646, 181, 294, -31, -70 }, // genie_puppet_warning_smoke_0002
    { 38, 2, 2, 190, 292, -40, -70 }, // genie_puppet_warning_smoke_0003
    { 38, 624, 1699, 137, 134, -56, 84 }, // genie_puppet_warning_smoke_0004
    { 37, 2, 1946, 161, 84, -67, 79 }, // genie_puppet_warning_smoke_0005
    { 37, 1261, 1957, 192, 86, -86, 65 }, // genie_puppet_warning_smoke_0006
    { 36, 2, 1811, 218, 82, -104, 59 }, // genie_puppet_warning_smoke_0007
    { 36, 322, 825, 228, 81, -106, 53 }, // genie_puppet_warning_smoke_0008
    { 36, 1249, 1956, 236, 76, -110, 51 }, // genie_puppet_warning_smoke_0009
    { 36, 1784, 1910, 233, 54, -103, 47 }, // genie_puppet_warning_smoke_0010
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 36, 1975, 1966, 64, 78, -22, 142 }, // genie_puppet_warning_smoke_0001
    { 37, 127, 1646, 181, 294, -31, -70 }, // genie_puppet_warning_smoke_0002
    { 38, 2, 2, 190, 292, -40, -70 }, // genie_puppet_warning_smoke_0003
    { 38, 624, 1699, 137, 134, -56, 84 }, // genie_puppet_warning_smoke_0004
    { 37, 2, 1946, 161, 84, -67, 79 }, // genie_puppet_warning_smoke_0005
    { 37, 1261, 1957, 192, 86, -86, 65 }, // genie_puppet_warning_smoke_0006
    { 36, 2, 1811, 218, 82, -104, 59 }, // genie_puppet_warning_smoke_0007
    { 36, 322, 825, 228, 81, -106, 53 }, // genie_puppet_warning_smoke_0008
    { 36, 1249, 1956, 236, 76, -110, 51 }, // genie_puppet_warning_smoke_0009
    { 36, 1784, 1910, 233, 54, -103, 47 }, // genie_puppet_warning_smoke_0010
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 36, 1038, 1973, 208, 38, -75, 57 }, // genie_puppet_warning_smoke_0011
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 412, 2, 128, 523, -64, -151 }, // genie_puppet_idle_boil_0003
    { 36, 1695, 783, 22, 452, -10, -141 }, // genie_puppet_shoot_string_0001
    { 36, 1695, 783, 22, 452, -10, -141 }, // genie_puppet_shoot_string_0001
    { 36, 1695, 783, 22, 452, -10, -141 }, // genie_puppet_shoot_string_0001
    { 36, 1695, 783, 22, 452, -10, -141 }, // genie_puppet_shoot_string_0001
    { 36, 1695, 783, 22, 452, -10, -141 }, // genie_puppet_shoot_string_0001
    { 36, 1695, 783, 22, 452, -10, -141 }, // genie_puppet_shoot_string_0001
    { 36, 1695, 783, 22, 452, -10, -141 }, // genie_puppet_shoot_string_0001
    { 36, 1663, 783, 18, 545, -12, -243 }, // genie_puppet_shoot_string_0002
    { 36, 2010, 563, 24, 498, -16, -190 }, // genie_puppet_shoot_string_0003
    { 36, 2024, 2, 20, 497, -12, -187 }, // genie_puppet_shoot_string_0004
    { 36, 1683, 783, 10, 456, -5, -148 }, // genie_puppet_shoot_string_0005
    { 36, 2036, 501, 9, 458, -6, -151 }, // genie_puppet_shoot_string_0006
    { 36, 2036, 501, 9, 458, -6, -151 }, // genie_puppet_shoot_string_0006
    { 36, 2036, 501, 9, 458, -6, -151 }, // genie_puppet_shoot_string_0006
    { 36, 2036, 501, 9, 458, -6, -151 }, // genie_puppet_shoot_string_0006
    { 36, 2036, 501, 9, 458, -6, -151 }, // genie_puppet_shoot_string_0006
    { 36, 2036, 501, 9, 458, -6, -151 }, // genie_puppet_shoot_string_0006
    { 37, 845, 1022, 93, 505, -49, -118 }, // genie_puppet_death_a_0001
    { 37, 745, 1547, 85, 496, -44, -112 }, // genie_puppet_death_a_0002
    { 37, 1951, 465, 88, 447, -46, -64 }, // genie_puppet_death_a_0003
    { 37, 845, 1022, 93, 505, -49, -118 }, // genie_puppet_death_a_0001
    { 37, 745, 1547, 85, 496, -44, -112 }, // genie_puppet_death_a_0002
    { 37, 1951, 465, 88, 447, -46, -64 }, // genie_puppet_death_a_0003
    { 37, 845, 1022, 93, 505, -49, -118 }, // genie_puppet_death_a_0001
    { 37, 745, 1547, 85, 496, -44, -112 }, // genie_puppet_death_a_0002
    { 37, 1951, 465, 88, 447, -46, -64 }, // genie_puppet_death_a_0003
    { 37, 845, 1022, 93, 505, -49, -118 }, // genie_puppet_death_a_0001
    { 37, 745, 1547, 85, 496, -44, -112 }, // genie_puppet_death_a_0002
    { 37, 1951, 465, 88, 447, -46, -64 }, // genie_puppet_death_a_0003
    { 37, 1212, 501, 108, 482, -38, -98 }, // genie_puppet_death_b_0001
    { 37, 1213, 2, 86, 481, -40, -92 }, // genie_puppet_death_b_0002
    { 37, 1261, 1475, 96, 480, -47, -87 }, // genie_puppet_death_b_0003
    { 37, 1154, 1495, 105, 486, -53, -84 }, // genie_puppet_death_b_0004
    { 37, 761, 514, 109, 506, -56, -106 }, // genie_puppet_death_b_0005
    { 37, 631, 1051, 112, 519, -55, -117 }, // genie_puppet_death_b_0006
    { 37, 370, 1074, 130, 525, -62, -125 }, // genie_puppet_death_b_0007
    { 37, 127, 1109, 141, 535, -61, -136 }, // genie_puppet_death_b_0008
    { 37, 2, 561, 139, 546, -49, -157 }, // genie_puppet_death_b_0009
    { 37, 2, 2, 148, 557, -57, -155 }, // genie_puppet_death_b_0010
    { 36, 1784, 1332, 149, 576, -63, -142 }, // genie_puppet_death_b_0011
    { 36, 1665, 1332, 117, 606, -60, -152 }, // genie_puppet_death_b_0012
    { 36, 1912, 673, 96, 657, -39, -165 }, // genie_puppet_death_c_0005
    { 36, 1912, 2, 96, 669, -36, -168 }, // genie_puppet_death_c_0006
    { 36, 1816, 2, 94, 675, -34, -170 }, // genie_puppet_death_c_0007
    { 36, 1912, 2, 96, 669, -36, -168 }, // genie_puppet_death_c_0006
    { 36, 1912, 673, 96, 657, -39, -165 }, // genie_puppet_death_c_0005
    { 36, 1149, 1332, 98, 639, -40, -158 }, // genie_puppet_death_c_0004
    { 36, 1731, 682, 102, 628, -44, -158 }, // genie_puppet_death_c_0003
    { 36, 1561, 788, 100, 615, -43, -154 }, // genie_puppet_death_c_0002
    { 36, 1561, 1405, 102, 611, -41, -153 }, // genie_puppet_death_c_0001
    { 36, 1731, 682, 102, 628, -44, -158 }, // genie_puppet_death_c_0003
    { 36, 1487, 1166, 72, 93, -35, 232 }, // genie_puppet_aim_up_0001
    { 36, 1835, 986, 71, 93, -35, 232 }, // genie_puppet_aim_up_0002
    { 36, 1835, 1081, 73, 90, -36, 232 }, // genie_puppet_aim_up_0003
    { 38, 834, 1962, 83, 82, -23, 250 }, // genie_puppet_aim_up_right_0001
    { 38, 734, 1054, 119, 84, -24, 248 }, // genie_puppet_aim_up_right_0002
    { 38, 789, 1140, 82, 83, -22, 249 }, // genie_puppet_aim_up_right_0003
    { 37, 1774, 1963, 94, 81, -17, 260 }, // genie_puppet_aim_right_0001
    { 36, 1880, 1966, 93, 79, -17, 261 }, // genie_puppet_aim_right_0002
    { 36, 1784, 1966, 94, 79, -18, 261 }, // genie_puppet_aim_right_0003
    { 38, 365, 1733, 82, 92, -22, 271 }, // genie_puppet_aim_down_right_0001
    { 38, 256, 430, 81, 92, -22, 271 }, // genie_puppet_aim_down_right_0002
    { 38, 353, 163, 81, 92, -22, 271 }, // genie_puppet_aim_down_right_0003
    { 36, 200, 1895, 74, 106, -36, 273 }, // genie_puppet_aim_down_0001
    { 38, 828, 229, 83, 105, -35, 274 }, // genie_puppet_aim_down_0002
    { 38, 711, 2, 101, 103, -63, 274 }, // genie_puppet_aim_down_0003
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 412, 2, 128, 523, -64, -151 }, // genie_puppet_idle_boil_0003
    { 37, 412, 2, 128, 523, -64, -151 }, // genie_puppet_idle_boil_0003
    { 38, 746, 466, 126, 111, -63, 256 }, // genie_puppet_shoot_up_0005
    { 38, 704, 119, 126, 108, -62, 256 }, // genie_puppet_shoot_up_0006
    { 38, 704, 119, 126, 108, -62, 256 }, // genie_puppet_shoot_up_0006
    { 38, 746, 466, 126, 111, -63, 256 }, // genie_puppet_shoot_up_0005
    { 38, 581, 2, 128, 115, -64, 253 }, // genie_puppet_shoot_up_0004
    { 38, 487, 538, 127, 129, -64, 241 }, // genie_puppet_shoot_up_0003
    { 38, 627, 1430, 127, 138, -63, 234 }, // genie_puppet_shoot_up_0002
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 412, 2, 128, 523, -64, -151 }, // genie_puppet_idle_boil_0003
    { 37, 412, 2, 128, 523, -64, -151 }, // genie_puppet_idle_boil_0003
    { 38, 424, 709, 144, 121, -62, 253 }, // genie_puppet_shoot_up_right_0005
    { 38, 822, 337, 120, 117, -55, 255 }, // genie_puppet_shoot_up_right_0006
    { 38, 822, 337, 120, 117, -55, 255 }, // genie_puppet_shoot_up_right_0006
    { 38, 424, 709, 144, 121, -62, 253 }, // genie_puppet_shoot_up_right_0005
    { 38, 650, 800, 127, 125, -59, 251 }, // genie_puppet_shoot_up_right_0004
    { 38, 182, 1829, 135, 180, -62, 195 }, // genie_puppet_shoot_up_right_0003
    { 38, 448, 2, 131, 125, -67, 249 }, // genie_puppet_shoot_up_right_0002
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 412, 2, 128, 523, -64, -151 }, // genie_puppet_idle_boil_0003
    { 37, 412, 2, 128, 523, -64, -151 }, // genie_puppet_idle_boil_0003
    { 38, 571, 408, 125, 128, -65, 248 }, // genie_puppet_shoot_right_0005
    { 38, 570, 669, 125, 129, -66, 247 }, // genie_puppet_shoot_right_0006
    { 38, 570, 669, 125, 129, -66, 247 }, // genie_puppet_shoot_right_0006
    { 38, 571, 408, 125, 128, -65, 248 }, // genie_puppet_shoot_right_0005
    { 38, 440, 408, 129, 128, -66, 248 }, // genie_puppet_shoot_right_0004
    { 38, 921, 1775, 133, 118, -61, 256 }, // genie_puppet_shoot_right_0003
    { 38, 921, 1895, 133, 116, -60, 255 }, // genie_puppet_shoot_right_0002
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 412, 2, 128, 523, -64, -151 }, // genie_puppet_idle_boil_0003
    { 37, 412, 2, 128, 523, -64, -151 }, // genie_puppet_idle_boil_0003
    { 38, 440, 163, 129, 131, -66, 254 }, // genie_puppet_shoot_down_right_0005
    { 38, 698, 1835, 134, 136, -72, 251 }, // genie_puppet_shoot_down_right_0006
    { 38, 698, 1835, 134, 136, -72, 251 }, // genie_puppet_shoot_down_right_0006
    { 38, 440, 163, 129, 131, -66, 254 }, // genie_puppet_shoot_down_right_0005
    { 38, 849, 1646, 133, 127, -68, 256 }, // genie_puppet_shoot_down_right_0004
    { 38, 440, 296, 131, 110, -67, 268 }, // genie_puppet_shoot_down_right_0003
    { 38, 616, 538, 128, 106, -65, 269 }, // genie_puppet_shoot_down_right_0002
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 412, 2, 128, 523, -64, -151 }, // genie_puppet_idle_boil_0003
    { 37, 412, 2, 128, 523, -64, -151 }, // genie_puppet_idle_boil_0003
    { 38, 560, 1570, 139, 127, -71, 249 }, // genie_puppet_shoot_down_0005
    { 38, 508, 832, 140, 130, -72, 246 }, // genie_puppet_shoot_down_0006
    { 38, 508, 832, 140, 130, -72, 246 }, // genie_puppet_shoot_down_0006
    { 38, 560, 1570, 139, 127, -71, 249 }, // genie_puppet_shoot_down_0005
    { 38, 726, 1292, 138, 123, -70, 253 }, // genie_puppet_shoot_down_0004
    { 38, 571, 129, 131, 104, -66, 271 }, // genie_puppet_shoot_down_0003
    { 38, 573, 235, 127, 101, -63, 274 }, // genie_puppet_shoot_down_0002
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 502, 1059, 127, 523, -64, -151 }, // genie_puppet_idle_boil_0001
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 37, 397, 534, 132, 523, -65, -151 }, // genie_puppet_idle_boil_0002
    { 36, 1487, 1166, 72, 93, -35, 232 }, // genie_puppet_aim_up_0001
    { 36, 1487, 1166, 72, 93, -35, 232 }, // genie_puppet_aim_up_0001
    { 36, 1835, 986, 71, 93, -35, 232 }, // genie_puppet_aim_up_0002
    { 36, 1835, 986, 71, 93, -35, 232 }, // genie_puppet_aim_up_0002
    { 36, 1835, 1081, 73, 90, -36, 232 }, // genie_puppet_aim_up_0003
    { 36, 1835, 1081, 73, 90, -36, 232 }, // genie_puppet_aim_up_0003
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 36, 1487, 1166, 72, 93, -35, 232 }, // genie_puppet_aim_up_0001
    { 36, 1487, 1166, 72, 93, -35, 232 }, // genie_puppet_aim_up_0001
    { 36, 1835, 986, 71, 93, -35, 232 }, // genie_puppet_aim_up_0002
    { 36, 1835, 986, 71, 93, -35, 232 }, // genie_puppet_aim_up_0002
    { 38, 834, 1962, 83, 82, -23, 250 }, // genie_puppet_aim_up_right_0001
    { 38, 834, 1962, 83, 82, -23, 250 }, // genie_puppet_aim_up_right_0001
    { 38, 734, 1054, 119, 84, -24, 248 }, // genie_puppet_aim_up_right_0002
    { 38, 734, 1054, 119, 84, -24, 248 }, // genie_puppet_aim_up_right_0002
    { 38, 789, 1140, 82, 83, -22, 249 }, // genie_puppet_aim_up_right_0003
    { 38, 789, 1140, 82, 83, -22, 249 }, // genie_puppet_aim_up_right_0003
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 38, 834, 1962, 83, 82, -23, 250 }, // genie_puppet_aim_up_right_0001
    { 38, 834, 1962, 83, 82, -23, 250 }, // genie_puppet_aim_up_right_0001
    { 38, 734, 1054, 119, 84, -24, 248 }, // genie_puppet_aim_up_right_0002
    { 38, 734, 1054, 119, 84, -24, 248 }, // genie_puppet_aim_up_right_0002
    { 37, 1774, 1963, 94, 81, -17, 260 }, // genie_puppet_aim_right_0001
    { 37, 1774, 1963, 94, 81, -17, 260 }, // genie_puppet_aim_right_0001
    { 36, 1880, 1966, 93, 79, -17, 261 }, // genie_puppet_aim_right_0002
    { 36, 1880, 1966, 93, 79, -17, 261 }, // genie_puppet_aim_right_0002
    { 36, 1784, 1966, 94, 79, -18, 261 }, // genie_puppet_aim_right_0003
    { 36, 1784, 1966, 94, 79, -18, 261 }, // genie_puppet_aim_right_0003
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 37, 1774, 1963, 94, 81, -17, 260 }, // genie_puppet_aim_right_0001
    { 37, 1774, 1963, 94, 81, -17, 260 }, // genie_puppet_aim_right_0001
    { 36, 1880, 1966, 93, 79, -17, 261 }, // genie_puppet_aim_right_0002
    { 36, 1880, 1966, 93, 79, -17, 261 }, // genie_puppet_aim_right_0002
    { 38, 365, 1733, 82, 92, -22, 271 }, // genie_puppet_aim_down_right_0001
    { 38, 365, 1733, 82, 92, -22, 271 }, // genie_puppet_aim_down_right_0001
    { 38, 256, 430, 81, 92, -22, 271 }, // genie_puppet_aim_down_right_0002
    { 38, 256, 430, 81, 92, -22, 271 }, // genie_puppet_aim_down_right_0002
    { 38, 353, 163, 81, 92, -22, 271 }, // genie_puppet_aim_down_right_0003
    { 38, 353, 163, 81, 92, -22, 271 }, // genie_puppet_aim_down_right_0003
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 38, 365, 1733, 82, 92, -22, 271 }, // genie_puppet_aim_down_right_0001
    { 38, 365, 1733, 82, 92, -22, 271 }, // genie_puppet_aim_down_right_0001
    { 38, 256, 430, 81, 92, -22, 271 }, // genie_puppet_aim_down_right_0002
    { 38, 256, 430, 81, 92, -22, 271 }, // genie_puppet_aim_down_right_0002
    { 36, 200, 1895, 74, 106, -36, 273 }, // genie_puppet_aim_down_0001
    { 36, 200, 1895, 74, 106, -36, 273 }, // genie_puppet_aim_down_0001
    { 38, 828, 229, 83, 105, -35, 274 }, // genie_puppet_aim_down_0002
    { 38, 828, 229, 83, 105, -35, 274 }, // genie_puppet_aim_down_0002
    { 38, 711, 2, 101, 103, -63, 274 }, // genie_puppet_aim_down_0003
    { 38, 711, 2, 101, 103, -63, 274 }, // genie_puppet_aim_down_0003
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 36, 200, 1895, 74, 106, -36, 273 }, // genie_puppet_aim_down_0001
    { 36, 200, 1895, 74, 106, -36, 273 }, // genie_puppet_aim_down_0001
    { 38, 828, 229, 83, 105, -35, 274 }, // genie_puppet_aim_down_0002
    { 38, 828, 229, 83, 105, -35, 274 }, // genie_puppet_aim_down_0002
    { 36, 1487, 1069, 71, 95, -31, 231 }, // genie_puppet_head_rotate_0001
    { 36, 1835, 890, 74, 94, -32, 235 }, // genie_puppet_head_rotate_0002
    { 38, 832, 91, 79, 90, -27, 239 }, // genie_puppet_head_rotate_0003
    { 38, 906, 2, 87, 78, -20, 257 }, // genie_puppet_head_rotate_0004
    { 38, 508, 964, 90, 78, -20, 259 }, // genie_puppet_head_rotate_0005
    { 36, 395, 2, 205, 807, -97, -198 }, // genie_puppet_head_rotate_0006
    { 36, 597, 811, 204, 807, -96, -198 }, // genie_puppet_head_rotate_0007
    { 38, 405, 1045, 91, 83, -21, 266 }, // genie_puppet_head_rotate_0008
    { 38, 814, 2, 90, 87, -24, 267 }, // genie_puppet_head_rotate_0009
    { 38, 399, 1307, 77, 95, -28, 271 }, // genie_puppet_head_rotate_0010
    { 36, 1835, 786, 73, 102, -31, 272 }, // genie_puppet_head_rotate_0011
    { 36, 1835, 679, 73, 105, -36, 273 }, // genie_puppet_head_rotate_0012
    { 36, 552, 811, 42, 44, -29, -21 }, // genie_puppet_bullet_regular_0001
    { 37, 1702, 1798, 69, 67, -36, -34 }, // genie_puppet_bullet_regular_0002
    { 36, 552, 857, 41, 43, -21, -27 }, // genie_puppet_bullet_regular_0003
    { 38, 329, 888, 71, 69, -36, -39 }, // genie_puppet_bullet_regular_0004
    { 37, 1702, 1465, 44, 44, -20, -22 }, // genie_puppet_bullet_regular_0005
    { 38, 573, 338, 67, 67, -34, -30 }, // genie_puppet_bullet_regular_0006
    { 37, 1702, 1649, 42, 42, -23, -21 }, // genie_puppet_bullet_regular_0007
    { 37, 1702, 1511, 44, 44, -29, -23 }, // genie_puppet_bullet_pink_0001
    { 36, 1835, 1173, 71, 70, -36, -36 }, // genie_puppet_bullet_pink_0002
    { 37, 1702, 1557, 44, 44, -23, -27 }, // genie_puppet_bullet_pink_0003
    { 36, 1487, 1261, 72, 68, -37, -39 }, // genie_puppet_bullet_pink_0004
    { 36, 200, 2003, 42, 43, -20, -22 }, // genie_puppet_bullet_pink_0005
    { 36, 1835, 1245, 71, 70, -36, -32 }, // genie_puppet_bullet_pink_0006
    { 37, 1702, 1603, 44, 44, -23, -21 }, // genie_puppet_bullet_pink_0007
    { 36, 222, 1805, 50, 55, -26, -20 }, // genie_puppet_shot_FX_0001
    { 36, 1487, 1956, 65, 76, -31, -35 }, // genie_puppet_shot_FX_0002
    { 37, 1464, 1920, 110, 126, -53, -59 }, // genie_puppet_shot_FX_0003
    { 38, 319, 1828, 162, 167, -84, -83 }, // genie_puppet_shot_FX_0004
    { 38, 143, 1376, 168, 177, -86, -87 }, // genie_puppet_shot_FX_0005
    { 38, 2, 1829, 178, 189, -89, -89 }, // genie_puppet_shot_FX_0006
    { 38, 2, 1634, 187, 193, -96, -93 }, // genie_puppet_shot_FX_0007
    { 38, 483, 1868, 124, 139, -59, -71 }, // genie_puppet_shot_FX_0008
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 36, 1976, 1869, 24, 37, -12, -18 }, // genie_puppet_bullet_blue_spark_0001
    { 36, 1038, 2013, 23, 33, -11, -16 }, // genie_puppet_bullet_blue_spark_0002
    { 36, 222, 1862, 28, 29, -15, -14 }, // genie_puppet_bullet_blue_spark_0003
    { 36, 244, 2003, 31, 31, -15, -15 }, // genie_puppet_bullet_blue_spark_0004
    { 37, 2005, 1388, 41, 42, -19, -16 }, // genie_puppet_bullet_blue_spark_0005
    { 37, 1702, 1414, 45, 49, -23, -21 }, // genie_puppet_bullet_blue_spark_0006
    { 37, 310, 1664, 56, 56, -28, -23 }, // genie_puppet_bullet_blue_spark_0007
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 36, 222, 1862, 28, 29, -15, -14 }, // genie_puppet_bullet_blue_spark_0003
    { 36, 244, 2003, 31, 31, -15, -15 }, // genie_puppet_bullet_blue_spark_0004
    { 37, 1702, 1414, 45, 49, -23, -21 }, // genie_puppet_bullet_blue_spark_0006
    { 37, 310, 1664, 56, 56, -28, -23 }, // genie_puppet_bullet_blue_spark_0007
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 36, 552, 902, 22, 40, -12, -19 }, // genie_puppet_bullet_red_spark_0001
    { 36, 1063, 2013, 22, 32, -10, -16 }, // genie_puppet_bullet_red_spark_0002
    { 36, 2019, 1869, 27, 32, -13, -15 }, // genie_puppet_bullet_red_spark_0003
    { 36, 322, 908, 35, 34, -17, -15 }, // genie_puppet_bullet_red_spark_0004
    { 36, 1935, 1869, 39, 39, -17, -16 }, // genie_puppet_bullet_red_spark_0005
    { 36, 1683, 1241, 46, 51, -23, -20 }, // genie_puppet_bullet_red_spark_0006
    { 37, 310, 1605, 56, 57, -29, -24 }, // genie_puppet_bullet_red_spark_0007
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 36, 2019, 1869, 27, 32, -13, -15 }, // genie_puppet_bullet_red_spark_0003
    { 36, 322, 908, 35, 34, -17, -15 }, // genie_puppet_bullet_red_spark_0004
    { 36, 1683, 1241, 46, 51, -23, -20 }, // genie_puppet_bullet_red_spark_0006
    { 37, 310, 1605, 56, 57, -29, -24 }, // genie_puppet_bullet_red_spark_0007
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 43, 1159, 900, 571, 894, -123, -454 }, // genie_ph3_intro_0001
    { 43, 572, 905, 585, 900, -149, -459 }, // genie_ph3_intro_0002
    { 43, 2, 2, 559, 905, -117, -475 }, // genie_ph3_intro_0003
    { 43, 2, 909, 568, 903, -127, -466 }, // genie_ph3_intro_0004
    { 43, 1159, 900, 571, 894, -123, -454 }, // genie_ph3_intro_0001
    { 43, 572, 905, 585, 900, -149, -459 }, // genie_ph3_intro_0002
    { 43, 2, 2, 559, 905, -117, -475 }, // genie_ph3_intro_0003
    { 43, 2, 909, 568, 903, -127, -466 }, // genie_ph3_intro_0004
    { 43, 1159, 900, 571, 894, -123, -454 }, // genie_ph3_intro_0001
    { 43, 572, 905, 585, 900, -149, -459 }, // genie_ph3_intro_0002
    { 43, 2, 2, 559, 905, -117, -475 }, // genie_ph3_intro_0003
    { 43, 2, 909, 568, 903, -127, -466 }, // genie_ph3_intro_0004
    { 43, 1159, 900, 571, 894, -123, -454 }, // genie_ph3_intro_0001
    { 43, 572, 905, 585, 900, -149, -459 }, // genie_ph3_intro_0002
    { 43, 2, 2, 559, 905, -117, -475 }, // genie_ph3_intro_0003
    { 43, 2, 909, 568, 903, -127, -466 }, // genie_ph3_intro_0004
    { 43, 1159, 900, 571, 894, -123, -454 }, // genie_ph3_intro_0001
    { 45, 692, 881, 593, 874, -146, -445 }, // genie_ph3_intro_0005
    { 45, 2, 2, 590, 887, -147, -450 }, // genie_ph3_intro_0006
    { 43, 563, 2, 581, 901, -153, -458 }, // genie_ph3_intro_0007
    { 44, 2, 897, 609, 893, -169, -463 }, // genie_ph3_intro_0008
    { 45, 1302, 880, 613, 875, -187, -454 }, // genie_ph3_intro_0009
    { 44, 613, 897, 641, 892, -206, -470 }, // genie_ph3_intro_0010
    { 43, 1146, 2, 627, 896, -219, -465 }, // genie_ph3_intro_0011
    { 44, 2, 2, 670, 893, -227, -458 }, // genie_ph3_intro_0012
    { 46, 1341, 2, 605, 870, -236, -463 }, // genie_ph3_intro_0013
    { 46, 2, 877, 583, 873, -244, -463 }, // genie_ph3_intro_0014
    { 49, 2, 861, 650, 855, -256, -480 }, // genie_ph3_idle_0008
    { 49, 1326, 2, 659, 854, -258, -479 }, // genie_ph3_idle_0009
    { 51, 2, 850, 668, 845, -263, -463 }, // genie_ph3_idle_0010
    { 50, 1254, 2, 667, 848, -264, -469 }, // genie_ph3_idle_0011
    { 47, 722, 2, 666, 865, -266, -471 }, // genie_ph3_idle_0012
    { 51, 1241, 2, 671, 837, -275, -469 }, // genie_ph3_idle_0013
    { 49, 650, 2, 674, 854, -270, -469 }, // genie_ph3_idle_0014
    { 48, 664, 863, 669, 858, -265, -470 }, // genie_ph3_idle_0015
    { 48, 2, 865, 660, 860, -258, -480 }, // genie_ph3_idle_0016
    { 49, 2, 2, 646, 857, -245, -479 }, // genie_ph3_idle_0017
    { 47, 1390, 2, 652, 864, -243, -480 }, // genie_ph3_idle_0018
    { 49, 654, 858, 643, 854, -238, -480 }, // genie_ph3_idle_0019
    { 48, 1311, 2, 642, 859, -230, -480 }, // genie_ph3_idle_0020
    { 46, 587, 877, 641, 872, -220, -480 }, // genie_ph3_idle_0021
    { 51, 2, 2, 634, 846, -216, -476 }, // genie_ph3_idle_0022
    { 50, 633, 2, 619, 851, -213, -478 }, // genie_ph3_idle_0023
    { 48, 1335, 863, 626, 858, -212, -480 }, // genie_ph3_idle_0024
    { 49, 1299, 858, 639, 853, -201, -454 }, // genie_ph3_idle_0001
    { 48, 2, 2, 600, 861, -207, -480 }, // genie_ph3_idle_0002
    { 51, 638, 2, 601, 840, -211, -461 }, // genie_ph3_idle_0003
    { 50, 2, 857, 607, 852, -223, -467 }, // genie_ph3_idle_0004
    { 51, 1241, 841, 621, 832, -224, -458 }, // genie_ph3_idle_0005
    { 47, 1390, 868, 632, 864, -238, -480 }, // genie_ph3_idle_0006
    { 50, 2, 2, 629, 853, -241, -474 }, // genie_ph3_idle_0007
    { 49, 2, 861, 650, 855, -256, -480 }, // genie_ph3_idle_0008
    { 49, 1326, 2, 659, 854, -258, -479 }, // genie_ph3_idle_0009
    { 51, 2, 850, 668, 845, -263, -463 }, // genie_ph3_idle_0010
    { 50, 1254, 2, 667, 848, -264, -469 }, // genie_ph3_idle_0011
    { 47, 722, 2, 666, 865, -266, -471 }, // genie_ph3_idle_0012
    { 51, 1241, 2, 671, 837, -275, -469 }, // genie_ph3_idle_0013
    { 49, 650, 2, 674, 854, -270, -469 }, // genie_ph3_idle_0014
    { 48, 664, 863, 669, 858, -265, -470 }, // genie_ph3_idle_0015
    { 48, 2, 865, 660, 860, -258, -480 }, // genie_ph3_idle_0016
    { 49, 2, 2, 646, 857, -245, -479 }, // genie_ph3_idle_0017
    { 47, 1390, 2, 652, 864, -243, -480 }, // genie_ph3_idle_0018
    { 49, 654, 858, 643, 854, -238, -480 }, // genie_ph3_idle_0019
    { 48, 1311, 2, 642, 859, -230, -480 }, // genie_ph3_idle_0020
    { 46, 587, 877, 641, 872, -220, -480 }, // genie_ph3_idle_0021
    { 51, 2, 2, 634, 846, -216, -476 }, // genie_ph3_idle_0022
    { 50, 633, 2, 619, 851, -213, -478 }, // genie_ph3_idle_0023
    { 48, 1335, 863, 626, 858, -212, -480 }, // genie_ph3_idle_0024
    { 49, 1299, 858, 639, 853, -201, -454 }, // genie_ph3_idle_0001
    { 48, 2, 2, 600, 861, -207, -480 }, // genie_ph3_idle_0002
    { 51, 638, 2, 601, 840, -211, -461 }, // genie_ph3_idle_0003
    { 50, 2, 857, 607, 852, -223, -467 }, // genie_ph3_idle_0004
    { 47, 2, 870, 700, 866, -225, -465 }, // genie_ph3_face_attack_0001
    { 39, 1172, 2, 688, 881, -226, -471 }, // genie_ph3_face_attack_0002
    { 46, 643, 2, 696, 871, -232, -468 }, // genie_ph3_face_attack_0003
    { 45, 594, 2, 706, 877, -235, -470 }, // genie_ph3_face_attack_0004
    { 45, 2, 891, 688, 879, -231, -470 }, // genie_ph3_face_attack_0005
    { 44, 1300, 893, 688, 888, -227, -478 }, // genie_ph3_face_attack_0006
    { 50, 611, 857, 686, 851, -238, -473 }, // genie_ph3_face_attack_0007
    { 48, 604, 2, 705, 859, -240, -470 }, // genie_ph3_face_attack_0008
    { 45, 1302, 2, 722, 876, -242, -470 }, // genie_ph3_face_attack_0009
    { 50, 1299, 852, 716, 847, -242, -459 }, // genie_ph3_face_attack_0010
    { 44, 1300, 2, 697, 889, -237, -472 }, // genie_ph3_face_attack_0011
    { 46, 1341, 874, 702, 867, -238, -465 }, // genie_ph3_face_attack_0012
    { 47, 2, 2, 718, 866, -236, -473 }, // genie_ph3_face_attack_0013
    { 47, 704, 870, 663, 866, -228, -471 }, // genie_ph3_face_attack_0014
    { 46, 2, 2, 639, 873, -219, -469 }, // genie_ph3_face_attack_0015
    { 44, 674, 2, 624, 891, -211, -480 }, // genie_ph3_face_attack_0016
    { 46, 587, 877, 641, 872, -220, -480 }, // genie_ph3_idle_0021
    { 51, 2, 2, 634, 846, -216, -476 }, // genie_ph3_idle_0022
    { 50, 633, 2, 619, 851, -213, -478 }, // genie_ph3_idle_0023
    { 48, 1335, 863, 626, 858, -212, -480 }, // genie_ph3_idle_0024
    { 40, 2, 933, 956, 930, -503, -480 }, // genie_ph3_death_0001
    { 39, 2, 964, 959, 929, -503, -480 }, // genie_ph3_death_0003
    { 41, 959, 931, 955, 925, -503, -480 }, // genie_ph3_death_0005
    { 41, 2, 933, 954, 930, -503, -480 }, // genie_ph3_death_0008
    { 40, 962, 2, 957, 929, -503, -480 }, // genie_ph3_death_0007
    { 42, 2, 2, 954, 928, -503, -480 }, // genie_ph3_death_0006
    { 41, 959, 931, 955, 925, -503, -480 }, // genie_ph3_death_0005
    { 39, 1002, 885, 961, 926, -504, -480 }, // genie_ph3_death_0004
    { 39, 2, 964, 959, 929, -503, -480 }, // genie_ph3_death_0003
    { 40, 2, 2, 958, 929, -503, -480 }, // genie_ph3_death_0002
    { 40, 2, 933, 956, 930, -503, -480 }, // genie_ph3_death_0001
    { 42, 2, 932, 954, 927, -503, -480 }, // genie_ph3_death_0010
    { 40, 960, 933, 956, 927, -503, -480 }, // genie_ph3_death_0012
    { 42, 958, 2, 954, 928, -503, -480 }, // genie_ph3_death_0014
    { 42, 958, 932, 954, 925, -503, -480 }, // genie_ph3_death_0013
    { 40, 960, 933, 956, 927, -503, -480 }, // genie_ph3_death_0012
    { 41, 959, 2, 955, 927, -503, -480 }, // genie_ph3_death_0011
    { 42, 2, 932, 954, 927, -503, -480 }, // genie_ph3_death_0010
    { 41, 2, 2, 955, 929, -503, -480 }, // genie_ph3_death_0009
    { 48, 2, 1727, 321, 317, -160, -161 }, // genie_ph3_death_poof_0001
    { 48, 2, 1727, 321, 317, -160, -161 }, // genie_ph3_death_poof_0001
    { 52, 2, 2, 428, 518, -207, -291 }, // genie_ph3_death_poof_0003
    { 52, 320, 1531, 477, 451, -228, -212 }, // genie_ph3_death_poof_0004
    { 52, 432, 2, 516, 459, -246, -214 }, // genie_ph3_death_poof_0005
    { 51, 672, 844, 536, 467, -251, -217 }, // genie_ph3_death_poof_0006
    { 52, 482, 463, 473, 469, -175, -224 }, // genie_ph3_death_poof_0007
    { 52, 785, 934, 471, 471, -167, -227 }, // genie_ph3_death_poof_0008
    { 0, 1416, 127, 1, 1, 0, 0 }, // (vacio)
    { 52, 1445, 445, 227, 418, -111, -192 }, // genie_ph3_hand_back_0009
    { 51, 198, 1697, 260, 348, -159, -124 }, // genie_ph3_hand_back_0010
    { 51, 2, 1697, 194, 349, -122, -126 }, // genie_ph3_hand_back_0011
    { 51, 1477, 1675, 197, 355, -142, -134 }, // genie_ph3_hand_back_0012
    { 51, 1676, 1675, 216, 346, -157, -124 }, // genie_ph3_hand_back_0013
    { 52, 1428, 1326, 216, 375, -154, -155 }, // genie_ph3_hand_back_0014
    { 52, 1450, 865, 211, 395, -144, -175 }, // genie_ph3_hand_back_0015
    { 52, 1754, 417, 203, 411, -134, -192 }, // genie_ph3_hand_back_0016
    { 52, 1258, 901, 190, 423, -116, -204 }, // genie_ph3_hand_back_0001
    { 52, 1511, 2, 241, 416, -142, -197 }, // genie_ph3_hand_back_0002
    { 52, 1754, 2, 235, 413, -104, -193 }, // genie_ph3_hand_back_0003
    { 52, 1674, 830, 263, 399, -103, -181 }, // genie_ph3_hand_back_0004
    { 52, 1663, 1231, 335, 388, -165, -168 }, // genie_ph3_hand_back_0005
    { 51, 1204, 1675, 271, 361, -104, -142 }, // genie_ph3_hand_back_0006
    { 50, 1530, 1701, 279, 338, -127, -120 }, // genie_ph3_hand_back_0007
    { 50, 1299, 1701, 229, 342, -92, -115 }, // genie_ph3_hand_back_0008
    { 43, 1775, 2, 255, 542, -150, -261 }, // genie_ph3_hand_front_0001
    { 43, 1775, 546, 255, 533, -127, -251 }, // genie_ph3_hand_front_0002
    { 43, 1732, 1081, 264, 529, -95, -247 }, // genie_ph3_hand_front_0003
    { 52, 2, 1040, 301, 501, -96, -231 }, // genie_ph3_hand_front_0004
    { 52, 2, 1543, 316, 495, -96, -216 }, // genie_ph3_hand_front_0005
    { 52, 799, 1407, 334, 463, -121, -181 }, // genie_ph3_hand_front_0006
    { 52, 1206, 2, 303, 441, -109, -151 }, // genie_ph3_hand_front_0007
    { 52, 1135, 1407, 291, 441, -117, -150 }, // genie_ph3_hand_front_0008
    { 43, 1732, 1612, 269, 431, -121, -140 }, // genie_ph3_hand_front_0009
    { 52, 957, 456, 235, 448, -106, -158 }, // genie_ph3_hand_front_0010
    { 52, 1194, 456, 249, 443, -155, -162 }, // genie_ph3_hand_front_0011
    { 52, 950, 2, 254, 452, -186, -173 }, // genie_ph3_hand_front_0012
    { 52, 2, 522, 478, 516, -248, -225 }, // genie_ph3_hand_front_0013
    { 52, 305, 1040, 478, 489, -248, -198 }, // genie_ph3_hand_front_0014
    { 51, 935, 1313, 267, 506, -183, -227 }, // genie_ph3_hand_front_0015
    { 51, 672, 1313, 261, 528, -173, -249 }, // genie_ph3_hand_front_0016
    { 39, 1076, 1813, 243, 216, -118, -104 }, // genie_ph3_pyramid_idle_close_0001
    { 45, 1477, 1757, 228, 218, -118, -103 }, // genie_ph3_pyramid_idle_close_0002
    { 44, 1412, 1783, 229, 221, -122, -103 }, // genie_ph3_pyramid_idle_close_0003
    { 43, 241, 1814, 237, 224, -120, -103 }, // genie_ph3_pyramid_idle_close_0004
    { 39, 1321, 1813, 241, 227, -120, -105 }, // genie_ph3_pyramid_idle_close_0005
    { 44, 946, 1791, 231, 225, -112, -104 }, // genie_ph3_pyramid_idle_close_0006
    { 46, 459, 1752, 223, 218, -100, -104 }, // genie_ph3_pyramid_idle_close_0007
    { 46, 1804, 1743, 221, 218, -102, -106 }, // genie_ph3_pyramid_idle_close_0008
    { 44, 1643, 1783, 229, 218, -119, -103 }, // genie_ph3_pyramid_opening_0001
    { 45, 1247, 1757, 228, 222, -120, -105 }, // genie_ph3_pyramid_opening_0002
    { 44, 2, 1792, 236, 225, -122, -104 }, // genie_ph3_pyramid_opening_0003
    { 43, 2, 1814, 237, 227, -119, -105 }, // genie_ph3_pyramid_opening_0004
    { 44, 478, 1792, 232, 225, -113, -104 }, // genie_ph3_pyramid_opening_0005
    { 46, 909, 1751, 221, 222, -100, -106 }, // genie_ph3_pyramid_opening_0006
    { 47, 2, 1738, 221, 217, -103, -103 }, // genie_ph3_pyramid_opening_0007
    { 43, 1427, 1796, 237, 219, -117, -108 }, // genie_ph3_pyramid_idle_open_0001
    { 45, 1016, 1757, 229, 218, -118, -104 }, // genie_ph3_pyramid_idle_open_0002
    { 46, 231, 1752, 226, 221, -119, -104 }, // genie_ph3_pyramid_idle_open_0003
    { 43, 480, 1814, 237, 224, -121, -104 }, // genie_ph3_pyramid_idle_open_0004
    { 39, 1805, 1813, 238, 226, -119, -104 }, // genie_ph3_pyramid_idle_open_0005
    { 44, 1179, 1791, 231, 225, -112, -104 }, // genie_ph3_pyramid_idle_open_0006
    { 46, 1132, 1751, 222, 221, -100, -105 }, // genie_ph3_pyramid_idle_open_0007
    { 46, 1580, 1743, 222, 218, -103, -105 }, // genie_ph3_pyramid_idle_open_0008
    { 44, 240, 1792, 236, 219, -118, -107 }, // genie_ph3_pyramid_shoot_0001
    { 43, 1159, 1796, 266, 247, -130, -124 }, // genie_ph3_pyramid_shoot_0002
    { 45, 317, 1772, 301, 269, -146, -137 }, // genie_ph3_pyramid_shoot_0003
    { 45, 692, 1757, 322, 278, -156, -142 }, // genie_ph3_pyramid_shoot_0004
    { 45, 2, 1772, 313, 272, -153, -140 }, // genie_ph3_pyramid_shoot_0005
    { 45, 317, 1772, 301, 269, -146, -137 }, // genie_ph3_pyramid_shoot_0003
    { 43, 1159, 1796, 266, 247, -130, -124 }, // genie_ph3_pyramid_shoot_0002
    { 44, 240, 1792, 236, 219, -118, -107 }, // genie_ph3_pyramid_shoot_0001
    { 43, 1159, 1796, 266, 247, -130, -124 }, // genie_ph3_pyramid_shoot_0002
    { 45, 317, 1772, 301, 269, -146, -137 }, // genie_ph3_pyramid_shoot_0003
    { 45, 692, 1757, 322, 278, -156, -142 }, // genie_ph3_pyramid_shoot_0004
    { 45, 2, 1772, 313, 272, -153, -140 }, // genie_ph3_pyramid_shoot_0005
    { 45, 317, 1772, 301, 269, -146, -137 }, // genie_ph3_pyramid_shoot_0003
    { 43, 1159, 1796, 266, 247, -130, -124 }, // genie_ph3_pyramid_shoot_0002
    { 44, 240, 1792, 236, 219, -118, -107 }, // genie_ph3_pyramid_shoot_0001
    { 43, 1159, 1796, 266, 247, -130, -124 }, // genie_ph3_pyramid_shoot_0002
    { 45, 317, 1772, 301, 269, -146, -137 }, // genie_ph3_pyramid_shoot_0003
    { 45, 692, 1757, 322, 278, -156, -142 }, // genie_ph3_pyramid_shoot_0004
    { 45, 2, 1772, 313, 272, -153, -140 }, // genie_ph3_pyramid_shoot_0005
    { 45, 317, 1772, 301, 269, -146, -137 }, // genie_ph3_pyramid_shoot_0003
    { 43, 1159, 1796, 266, 247, -130, -124 }, // genie_ph3_pyramid_shoot_0002
    { 44, 240, 1792, 236, 219, -118, -107 }, // genie_ph3_pyramid_shoot_0001
    { 45, 1707, 1757, 228, 218, -119, -103 }, // genie_ph3_pyramid_closing_0001
    { 46, 2, 1752, 227, 221, -120, -104 }, // genie_ph3_pyramid_closing_0002
    { 43, 719, 1807, 237, 223, -122, -102 }, // genie_ph3_pyramid_closing_0003
    { 39, 1564, 1813, 239, 225, -119, -104 }, // genie_ph3_pyramid_closing_0004
    { 44, 712, 1791, 232, 225, -113, -104 }, // genie_ph3_pyramid_closing_0005
    { 46, 684, 1751, 223, 218, -100, -104 }, // genie_ph3_pyramid_closing_0006
    { 46, 1356, 1743, 222, 220, -104, -105 }, // genie_ph3_pyramid_closing_0007
    { 39, 1987, 2, 45, 87, -54, -48 }, // genie_ph3_face_attack_ring_0001
    { 39, 1965, 980, 67, 143, -55, -77 }, // genie_ph3_face_attack_ring_0002
    { 39, 1965, 817, 81, 161, -53, -86 }, // genie_ph3_face_attack_ring_0003
    { 41, 306, 1865, 92, 167, -54, -90 }, // genie_ph3_face_attack_ring_0004
    { 41, 207, 1865, 97, 168, -54, -91 }, // genie_ph3_face_attack_ring_0005
    { 41, 105, 1865, 100, 173, -52, -92 }, // genie_ph3_face_attack_ring_0006
    { 40, 1493, 1862, 101, 175, -50, -93 }, // genie_ph3_face_attack_ring_0007
    { 40, 830, 1865, 103, 176, -52, -92 }, // genie_ph3_face_attack_ring_0008
    { 40, 211, 1865, 103, 177, -52, -92 }, // genie_ph3_face_attack_ring_0009
    { 40, 1184, 1862, 102, 176, -50, -94 }, // genie_ph3_face_attack_ring_0010
    { 40, 1799, 1862, 103, 174, -49, -93 }, // genie_ph3_face_attack_ring_0011
    { 40, 316, 1865, 102, 177, -48, -95 }, // genie_ph3_face_attack_ring_0012
    { 40, 1288, 1862, 101, 176, -50, -94 }, // genie_ph3_face_attack_ring_0013
    { 40, 2, 1865, 104, 179, -53, -94 }, // genie_ph3_face_attack_ring_0014
    { 40, 108, 1865, 101, 179, -50, -93 }, // genie_ph3_face_attack_ring_0015
    { 41, 2, 1865, 101, 174, -50, -93 }, // genie_ph3_face_attack_ring_0016
    { 40, 1596, 1862, 100, 175, -51, -95 }, // genie_ph3_face_attack_ring_0017
    { 40, 524, 1865, 101, 177, -50, -97 }, // genie_ph3_face_attack_ring_0018
    { 40, 1391, 1862, 100, 176, -48, -95 }, // genie_ph3_face_attack_ring_0019
    { 40, 729, 1865, 99, 177, -50, -95 }, // genie_ph3_face_attack_ring_0020
    { 40, 627, 1865, 100, 177, -51, -93 }, // genie_ph3_face_attack_ring_0021
    { 40, 420, 1865, 102, 177, -52, -94 }, // genie_ph3_face_attack_ring_0022
    { 40, 1698, 1862, 99, 175, -48, -95 }, // genie_ph3_face_attack_ring_0023
    { 39, 1982, 422, 60, 99, -61, -56 }, // genie_ph3_face_attack_ring_pink_0001
    { 41, 400, 1865, 84, 157, -64, -84 }, // genie_ph3_face_attack_ring_pink_0002
    { 39, 1862, 222, 123, 198, -87, -115 }, // genie_ph3_face_attack_ring_pink_0003
    { 40, 1076, 1862, 106, 183, -61, -98 }, // genie_ph3_face_attack_ring_pink_0004
    { 40, 960, 1862, 114, 184, -63, -99 }, // genie_ph3_face_attack_ring_pink_0005
    { 41, 958, 1858, 114, 188, -59, -100 }, // genie_ph3_face_attack_ring_pink_0006
    { 41, 1916, 387, 120, 189, -58, -100 }, // genie_ph3_face_attack_ring_pink_0007
    { 40, 1918, 975, 117, 192, -59, -100 }, // genie_ph3_face_attack_ring_pink_0008
    { 40, 1921, 2, 119, 194, -60, -102 }, // genie_ph3_face_attack_ring_pink_0009
    { 40, 1921, 393, 120, 192, -58, -102 }, // genie_ph3_face_attack_ring_pink_0010
    { 41, 1916, 578, 119, 189, -57, -100 }, // genie_ph3_face_attack_ring_pink_0011
    { 40, 1918, 1750, 118, 191, -56, -102 }, // genie_ph3_face_attack_ring_pink_0012
    { 40, 1921, 587, 118, 192, -58, -102 }, // genie_ph3_face_attack_ring_pink_0013
    { 40, 1918, 1557, 119, 191, -60, -101 }, // genie_ph3_face_attack_ring_pink_0014
    { 39, 1862, 620, 117, 195, -58, -100 }, // genie_ph3_face_attack_ring_pink_0015
    { 40, 1918, 1169, 117, 192, -58, -101 }, // genie_ph3_face_attack_ring_pink_0016
    { 41, 1916, 195, 115, 190, -59, -103 }, // genie_ph3_face_attack_ring_pink_0017
    { 40, 1921, 198, 117, 193, -58, -105 }, // genie_ph3_face_attack_ring_pink_0018
    { 40, 1918, 1363, 115, 192, -55, -103 }, // genie_ph3_face_attack_ring_pink_0019
    { 40, 1921, 781, 118, 192, -58, -102 }, // genie_ph3_face_attack_ring_pink_0020
    { 39, 1862, 2, 117, 218, -60, -124 }, // genie_ph3_face_attack_ring_pink_0021
    { 39, 1862, 422, 118, 196, -60, -102 }, // genie_ph3_face_attack_ring_pink_0022
    { 41, 1916, 2, 115, 191, -56, -103 }, // genie_ph3_face_attack_ring_pink_0023
    { 39, 834, 1895, 230, 34, -571, -17 }, // hueco_genie_pyramid_laser_0001
    { 39, 633, 1962, 441, 53, -574, -30 }, // hueco_genie_pyramid_laser_0002
    { 39, 2, 1962, 629, 53, -569, -31 }, // hueco_genie_pyramid_laser_0003
    { 39, 2, 1895, 830, 65, -574, -35 }, // hueco_genie_pyramid_laser_0004
    { 39, 2, 885, 998, 77, -572, -43 }, // hueco_genie_pyramid_laser_0005
    { 39, 2, 104, 1164, 79, -578, -45 }, // hueco_genie_pyramid_laser_0006
    { 39, 2, 508, 1160, 88, -577, -49 }, // hueco_genie_pyramid_laser_0011
    { 39, 2, 259, 1162, 91, -576, -50 }, // hueco_genie_pyramid_laser_0012
    { 39, 2, 598, 1159, 98, -577, -66 }, // hueco_genie_pyramid_laser_0013
    { 39, 2, 2, 1168, 100, -580, -64 }, // hueco_genie_pyramid_laser_0014
    { 39, 2, 352, 1161, 95, -575, -55 }, // hueco_genie_pyramid_laser_0015
    { 39, 2, 789, 1157, 94, -574, -53 }, // hueco_genie_pyramid_laser_0007
    { 39, 2, 698, 1159, 89, -576, -46 }, // hueco_genie_pyramid_laser_0008
    { 39, 2, 185, 1163, 72, -576, -38 }, // hueco_genie_pyramid_laser_0009
    { 39, 2, 449, 1161, 57, -575, -35 }, // hueco_genie_pyramid_laser_0010
};
enum Group { Common, Chest, Pillars, Coffin, Puppet, Tiny, Giant, GROUPS };
static constexpr int group_first[] = {0, 2, 13, 18, 26, 36, 39};
static constexpr int group_count[] = {2, 11, 5, 8, 10, 3, 14};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6};
static constexpr int TombHoleBand = 4;
static constexpr int16_t TombHoleSpans[][3] = {
    {-386, 94, 98}, {-382, 94, 105}, {-378, 95, 109}, {-374, 96, 112}, {-370, 96, 114}, {-366, 96, 115}, {-362, 96, 117}, {-358, 95, 117},
    {-354, 94, 117}, {-350, 92, 117}, {-346, 90, 116}, {-342, 88, 116}, {-338, 85, 114}, {-334, 82, 112}, {-330, 77, 109}, {-326, 77, 104},
    {-322, 76, 97}, {-318, 73, 82}, {-314, 72, 81}, {-310, 72, 81}, {-306, 73, 81}, {-302, 73, 81}, {-298, 74, 82}, {-294, 74, 82},
    {-290, 74, 82}, {-286, 75, 83}, {-282, 75, 83}, {-278, 75, 84}, {-274, 76, 84}, {-270, 76, 85}, {-266, 77, 85}, {-262, 77, 86},
    {-258, 78, 87}, {-254, 78, 87}, {-250, 79, 88}, {-246, 80, 89}, {-242, 80, 90}, {-238, 81, 91}, {-234, 82, 92}, {-190, 174, 177},
    {-186, 175, 181}, {-182, 177, 185}, {-178, 179, 188}, {-174, 180, 191}, {-170, 182, 193}, {-166, 184, 196}, {-162, 186, 197}, {-158, 187, 199},
    {-154, 188, 201}, {-150, 189, 202}, {-146, 190, 204}, {-142, 190, 204}, {-138, 191, 205}, {-134, 190, 206}, {-130, 191, 207}, {-126, 198, 208},
    {-122, 203, 208}, {-118, 205, 208}, {-50, 183, 196}, {-46, 182, 195}, {-42, 180, 194}, {-38, 178, 191}, {-34, 176, 188}, {-30, 173, 186},
    {-26, 171, 183}, {-22, 168, 179}, {-18, 165, 176}, {-14, 162, 172}, {-10, 159, 168}, {-6, 155, 163}, {-2, 154, 158}, {22, 112, 114},
    {26, 107, 114}, {30, 106, 114}, {34, 106, 113}, {38, 105, 113}, {42, 105, 112}, {46, 105, 112}, {50, 105, 112}, {54, 107, 111},
    {78, 105, 107}, {82, 102, 107}, {86, 102, 107}, {90, 103, 107}, {94, 103, 107}, {98, 103, 107}, {102, 103, 107}, {106, 103, 107},
    {110, 103, 107}, {114, 103, 107}, {118, 103, 107}, {122, 103, 107}, {126, 103, 107}, {130, 104, 107}, {134, 104, 108}, {138, 104, 108},
    {142, 104, 108}, {146, 104, 108}, {150, 104, 109}, {154, 104, 109}, {158, 104, 109}, {162, 104, 110}, {166, 104, 110}, {170, 105, 111},
    {174, 105, 111}, {178, 105, 111}, {182, 105, 112}, {186, 106, 112}, {190, 106, 113}, {194, 106, 113}, {198, 106, 114}, {202, 107, 114},
    {206, 107, 115}, {210, 108, 115}, {214, 109, 116}, {218, 110, 117}, {222, 110, 118}, {226, 111, 118}, {230, 112, 119}, {234, 113, 120},
    {238, 113, 121}, {242, 114, 122}, {246, 115, 123}, {250, 115, 124}, {254, 116, 124}, {258, 117, 124}, {262, 117, 121}, {-394, 77, 89},
    {-390, 77, 107}, {-386, 77, 116}, {-382, 78, 121}, {-378, 77, 125}, {-374, 76, 128}, {-370, 75, 130}, {-366, 74, 132}, {-362, 72, 133},
    {-358, 71, 133}, {-354, 70, 133}, {-350, 68, 133}, {-346, 64, 132}, {-342, 61, 131}, {-338, 62, 129}, {-334, 63, 125}, {-330, 60, 121},
    {-326, 59, 116}, {-322, 59, 110}, {-318, 59, 99}, {-314, 60, 97}, {-310, 60, 96}, {-306, 60, 96}, {-302, 60, 96}, {-298, 61, 96},
    {-294, 61, 97}, {-290, 61, 97}, {-286, 61, 97}, {-282, 62, 97}, {-278, 62, 97}, {-274, 62, 97}, {-270, 63, 97}, {-266, 63, 98},
    {-262, 63, 98}, {-258, 63, 98}, {-254, 64, 98}, {-250, 64, 98}, {-246, 64, 99}, {-242, 65, 99}, {-238, 65, 100}, {-234, 90, 100},
    {-206, 132, 136}, {-202, 132, 148}, {-198, 134, 158}, {-194, 136, 164}, {-190, 138, 169}, {-186, 140, 174}, {-182, 141, 178}, {-178, 143, 182},
    {-174, 144, 184}, {-170, 145, 187}, {-166, 147, 189}, {-162, 147, 191}, {-158, 148, 192}, {-154, 149, 194}, {-150, 150, 194}, {-146, 150, 195},
    {-142, 155, 196}, {-138, 161, 197}, {-134, 164, 198}, {-130, 166, 198}, {-126, 167, 198}, {-122, 167, 199}, {-118, 165, 199}, {-114, 164, 200},
    {-110, 166, 200}, {-106, 167, 200}, {-102, 168, 199}, {-98, 167, 198}, {-94, 164, 198}, {-90, 160, 198}, {-86, 160, 197}, {-82, 162, 197},
    {-78, 162, 196}, {-74, 161, 195}, {-70, 160, 195}, {-66, 157, 193}, {-62, 151, 192}, {-58, 141, 191}, {-54, 141, 190}, {-50, 139, 188},
    {-46, 138, 187}, {-42, 137, 185}, {-38, 136, 183}, {-34, 134, 181}, {-30, 133, 179}, {-26, 131, 176}, {-22, 130, 173}, {-18, 128, 170},
    {-14, 125, 166}, {-10, 123, 161}, {-6, 120, 157}, {-2, 117, 152}, {2, 113, 146}, {6, 110, 139}, {10, 106, 129}, {14, 102, 120},
    {18, 98, 113}, {22, 93, 112}, {26, 88, 111}, {30, 81, 110}, {34, 80, 109}, {38, 79, 109}, {42, 79, 108}, {46, 78, 108},
    {50, 77, 107}, {54, 77, 106}, {58, 76, 106}, {62, 76, 105}, {66, 75, 105}, {70, 77, 105}, {74, 80, 104}, {78, 81, 104},
    {82, 80, 103}, {86, 80, 103}, {90, 77, 103}, {94, 74, 102}, {98, 72, 102}, {102, 71, 102}, {106, 71, 102}, {110, 70, 102},
    {114, 70, 102}, {118, 70, 101}, {122, 69, 101}, {126, 69, 101}, {130, 69, 101}, {134, 69, 101}, {138, 69, 101}, {142, 69, 101},
    {146, 68, 101}, {150, 68, 101}, {154, 68, 101}, {158, 68, 101}, {162, 68, 101}, {166, 68, 101}, {170, 68, 101}, {174, 69, 101},
    {178, 69, 101}, {182, 69, 102}, {186, 69, 102}, {190, 69, 102}, {194, 69, 103}, {198, 70, 103}, {202, 70, 104}, {206, 70, 104},
    {210, 71, 105}, {214, 71, 105}, {218, 72, 105}, {222, 72, 106}, {226, 72, 106}, {230, 72, 107}, {234, 73, 107}, {238, 73, 108},
    {242, 74, 108}, {246, 75, 108}, {250, 75, 108}, {254, 76, 109}, {258, 76, 108}, {262, 77, 107}, {266, 78, 105}, {270, 86, 101},
    {-390, 71, 97}, {-386, 54, 111}, {-382, 45, 119}, {-378, 39, 125}, {-374, 34, 128}, {-370, 30, 130}, {-366, 27, 132}, {-362, 24, 134},
    {-358, 23, 135}, {-354, 21, 135}, {-350, 21, 135}, {-346, 21, 135}, {-342, 22, 133}, {-338, 23, 132}, {-334, 25, 131}, {-330, 27, 128},
    {-326, 29, 125}, {-322, 32, 120}, {-318, 37, 113}, {-314, 43, 103}, {-310, 51, 102}, {-306, 51, 102}, {-302, 51, 102}, {-298, 51, 101},
    {-294, 50, 101}, {-290, 50, 101}, {-286, 50, 100}, {-282, 50, 100}, {-278, 49, 100}, {-274, 49, 100}, {-270, 49, 100}, {-266, 48, 100},
    {-262, 48, 100}, {-258, 48, 100}, {-254, 47, 101}, {-250, 47, 101}, {-246, 46, 101}, {-242, 46, 101}, {-238, 45, 101}, {-234, 45, 101},
    {-230, 44, 102}, {-226, 44, 102}, {-222, 43, 103}, {-218, 43, 103}, {-214, 42, 104}, {-210, 41, 105}, {-206, 29, 110}, {-202, 9, 131},
    {-198, -2, 147}, {-194, -3, 157}, {-190, -3, 164}, {-186, -3, 169}, {-182, -3, 175}, {-178, -3, 178}, {-174, 6, 181}, {-170, 14, 183},
    {-166, 18, 185}, {-162, 21, 186}, {-158, 22, 188}, {-154, 22, 189}, {-150, 21, 191}, {-146, 18, 191}, {-142, 17, 192}, {-138, 20, 192},
    {-134, 22, 193}, {-130, 23, 194}, {-126, 22, 194}, {-122, 21, 194}, {-118, 19, 194}, {-114, 19, 194}, {-110, 22, 194}, {-106, 22, 194},
    {-102, 22, 193}, {-98, 20, 192}, {-94, 17, 192}, {-90, -5, -3}, {-90, 10, 192}, {-86, -6, 191}, {-82, -6, 191}, {-78, -7, 190},
    {-74, -7, 189}, {-70, -8, 188}, {-66, -9, 187}, {-62, -9, 186}, {-58, -10, 185}, {-54, -11, 183}, {-50, -11, 182}, {-46, -11, 180},
    {-42, -12, 179}, {-38, -12, 177}, {-34, -13, 176}, {-30, -14, 174}, {-26, -14, 172}, {-22, -15, 169}, {-18, -16, 167}, {-14, -17, 164},
    {-10, -17, 161}, {-6, -18, 158}, {-2, -20, 153}, {2, -19, 149}, {6, -13, 144}, {10, -4, 137}, {14, 10, 129}, {18, 13, 117},
    {22, 14, 106}, {26, 15, 105}, {30, 16, 104}, {34, 17, 103}, {38, 18, 103}, {42, 18, 102}, {46, 19, 101}, {50, 19, 101},
    {54, 20, 100}, {58, 20, 99}, {62, 21, 99}, {66, 22, 98}, {70, 22, 98}, {74, 23, 97}, {78, 23, 97}, {82, 24, 96},
    {86, 24, 96}, {90, 24, 95}, {94, 25, 94}, {98, 25, 94}, {102, 25, 93}, {106, 25, 93}, {110, 25, 93}, {114, 25, 93},
    {118, 26, 92}, {122, 26, 92}, {126, 26, 91}, {130, 26, 91}, {134, 26, 91}, {138, 26, 91}, {142, 26, 91}, {146, 26, 91},
    {150, 26, 90}, {154, 26, 90}, {158, 26, 90}, {162, 26, 90}, {166, 26, 90}, {170, 25, 90}, {174, 25, 89}, {178, 25, 90},
    {182, 25, 90}, {186, 24, 90}, {190, 24, 90}, {194, 24, 90}, {198, 23, 90}, {202, 23, 90}, {206, 22, 90}, {210, 22, 90},
    {214, 22, 90}, {218, 21, 90}, {222, 21, 91}, {226, 20, 91}, {230, 20, 91}, {234, 19, 92}, {238, 18, 92}, {242, 18, 93},
    {246, 17, 93}, {250, 17, 93}, {254, 17, 93}, {258, 17, 93}, {262, 20, 93}, {266, 26, 93}, {270, 40, 91}, {-413, -104, -97},
    {-409, -109, -91}, {-405, -111, -88}, {-401, -112, -86}, {-397, -113, -84}, {-393, -113, -82}, {-389, -113, -81}, {-385, -113, -79}, {-385, 64, 119},
    {-381, -112, -78}, {-381, 55, 127}, {-377, -111, -78}, {-377, 48, 133}, {-373, -110, -77}, {-373, 45, 137}, {-369, -109, -76}, {-369, 42, 140},
    {-365, -108, -76}, {-365, 39, 141}, {-361, -106, -75}, {-361, 38, 142}, {-357, -104, -75}, {-357, 36, 143}, {-353, -102, -75}, {-353, 35, 143},
    {-349, -102, -75}, {-349, 34, 142}, {-345, -102, -76}, {-345, 34, 142}, {-341, -103, -77}, {-341, 34, 141}, {-337, -103, -79}, {-337, 35, 140},
    {-333, -103, -86}, {-333, 36, 138}, {-329, -104, -88}, {-329, 38, 135}, {-325, -104, -89}, {-325, 41, 131}, {-321, -104, -89}, {-321, 45, 127},
    {-317, -104, -89}, {-317, 51, 119}, {-313, -104, -89}, {-313, 59, 108}, {-309, -104, -89}, {-309, 61, 108}, {-305, -105, -90}, {-305, 61, 107},
    {-301, -105, -90}, {-301, 61, 107}, {-297, -105, -90}, {-297, 61, 107}, {-293, -105, -90}, {-293, 61, 107}, {-289, -105, -90}, {-289, 60, 106},
    {-285, -105, -90}, {-285, 60, 106}, {-281, -106, -91}, {-281, 60, 106}, {-277, -106, -91}, {-277, 59, 106}, {-273, -106, -91}, {-273, 59, 106},
    {-269, -107, -91}, {-269, 58, 106}, {-265, -107, -91}, {-265, 58, 106}, {-261, -108, -92}, {-261, 57, 105}, {-257, -108, -92}, {-257, 56, 105},
    {-253, -108, -92}, {-253, 56, 105}, {-249, -108, -92}, {-249, 55, 105}, {-245, -109, -92}, {-245, 55, 105}, {-241, -109, -92}, {-241, 54, 105},
    {-237, -110, -92}, {-237, 53, 106}, {-233, -115, -92}, {-233, 53, 106}, {-229, -122, -92}, {-229, 52, 106}, {-225, -126, -92}, {-225, 51, 107},
    {-221, -129, -91}, {-221, 51, 107}, {-217, -131, -87}, {-217, 50, 107}, {-213, -133, -83}, {-213, 48, 108}, {-209, -135, -81}, {-209, 41, 114},
    {-205, -136, -80}, {-205, 26, 132}, {-201, -138, -79}, {-201, 13, 148}, {-197, -139, -78}, {-197, 4, 157}, {-193, -140, -77}, {-193, -3, 163},
    {-189, -141, -76}, {-189, -11, 168}, {-185, -142, -76}, {-185, -17, 172}, {-181, -142, -75}, {-181, -22, 176}, {-177, -140, -75}, {-177, -26, 179},
    {-173, -134, -74}, {-173, -29, 182}, {-169, -131, -73}, {-169, -32, 183}, {-165, -128, -73}, {-165, -35, 185}, {-161, -126, -73}, {-161, -38, 187},
    {-157, -126, -73}, {-157, -40, 188}, {-153, -126, -72}, {-153, -42, 188}, {-149, -128, -73}, {-149, -44, 190}, {-145, -128, -73}, {-145, -46, 190},
    {-141, -126, -73}, {-141, -47, 191}, {-137, -126, -73}, {-137, -48, 192}, {-133, -125, -73}, {-133, -50, 192}, {-129, -125, -73}, {-129, -51, 193},
    {-125, -127, -73}, {-125, -52, 193}, {-121, -130, -73}, {-121, -52, 193}, {-117, -131, -74}, {-117, -53, 193}, {-113, -131, -74}, {-113, -53, 193},
    {-109, -130, -75}, {-109, -54, 193}, {-105, -131, -75}, {-105, -54, 193}, {-101, -133, -75}, {-101, -55, 193}, {-97, -137, -76}, {-97, -55, 192},
    {-93, -152, -76}, {-93, -55, 191}, {-89, -152, -77}, {-89, -55, 190}, {-85, -152, -77}, {-85, -55, 190}, {-81, -152, -77}, {-81, -55, 189},
    {-77, -152, -78}, {-77, -55, 188}, {-73, -151, -78}, {-73, -54, 187}, {-69, -151, -79}, {-69, -53, 185}, {-65, -150, -80}, {-65, -53, 185},
    {-61, -150, -80}, {-61, -52, 183}, {-57, -150, -81}, {-57, -51, 182}, {-53, -150, -82}, {-53, -50, 181}, {-49, -149, -82}, {-49, -49, 179},
    {-45, -149, -83}, {-45, -47, 178}, {-41, -149, -84}, {-41, -46, 176}, {-37, -148, -85}, {-37, -44, 174}, {-33, -147, -86}, {-33, -42, 172},
    {-29, -146, -87}, {-29, -40, 169}, {-25, -145, -89}, {-25, -38, 166}, {-21, -145, -90}, {-21, -35, 164}, {-17, -144, -91}, {-17, -31, 161},
    {-13, -142, -93}, {-13, -27, 157}, {-9, -140, -94}, {-9, -22, 154}, {-5, -139, -97}, {-5, -17, 149}, {-1, -138, -99}, {-1, -11, 144},
    {3, -136, -101}, {3, -5, 139}, {7, -134, -105}, {7, 8, 132}, {11, -132, -109}, {11, 11, 120}, {15, -130, -110}, {15, 12, 101},
    {19, -128, -110}, {19, 13, 100}, {23, -129, -110}, {23, 13, 100}, {27, -129, -111}, {27, 14, 99}, {31, -130, -111}, {31, 15, 98},
    {35, -130, -111}, {35, 15, 98}, {39, -130, -111}, {39, 16, 97}, {43, -130, -112}, {43, 16, 96}, {47, -131, -112}, {47, 17, 95},
    {51, -131, -112}, {51, 17, 95}, {55, -131, -112}, {55, 17, 94}, {59, -131, -113}, {59, 17, 93}, {63, -132, -113}, {63, 18, 93},
    {67, -132, -113}, {67, 18, 92}, {71, -132, -113}, {71, 19, 92}, {75, -132, -114}, {75, 19, 91}, {79, -132, -114}, {79, 19, 91},
    {83, -132, -115}, {83, 19, 90}, {87, -133, -115}, {87, 20, 89}, {91, -133, -115}, {91, 20, 89}, {95, -133, -116}, {95, 20, 88},
    {99, -134, -116}, {99, 20, 88}, {103, -134, -116}, {103, 20, 87}, {107, -135, -117}, {107, 20, 87}, {111, -135, -117}, {111, 20, 86},
    {115, -135, -117}, {115, 21, 86}, {119, -136, -118}, {119, 21, 86}, {123, -136, -118}, {123, 21, 85}, {127, -136, -119}, {127, 21, 85},
    {131, -137, -119}, {131, 21, 84}, {135, -137, -119}, {135, 20, 84}, {139, -137, -119}, {139, 20, 83}, {143, -137, -119}, {143, 20, 83},
    {147, -137, -120}, {147, 20, 82}, {151, -137, -120}, {151, 20, 82}, {155, -138, -120}, {155, 20, 82}, {159, -138, -120}, {159, 19, 81},
    {163, -138, -120}, {163, 19, 81}, {167, -138, -120}, {167, 19, 80}, {171, -139, -120}, {171, 18, 80}, {175, -139, -120}, {175, 18, 80},
    {179, -139, -121}, {179, 17, 80}, {183, -140, -121}, {183, 17, 80}, {187, -140, -121}, {187, 16, 80}, {191, -140, -120}, {191, 16, 80},
    {195, -140, -120}, {195, 16, 80}, {199, -141, -120}, {199, 15, 80}, {203, -141, -120}, {203, 15, 80}, {207, -142, -120}, {207, 14, 80},
    {211, -142, -121}, {211, 13, 80}, {215, -143, -121}, {215, 13, 80}, {219, -143, -121}, {219, 12, 80}, {223, -144, -121}, {223, 11, 81},
    {227, -144, -122}, {227, 10, 81}, {231, -145, -121}, {231, 10, 81}, {235, -145, -122}, {235, 9, 82}, {239, -146, -122}, {239, 8, 82},
    {243, -147, -122}, {243, 6, 82}, {247, -147, -123}, {247, 5, 83}, {251, -148, -126}, {251, 6, 83}, {255, -148, -129}, {255, 8, 83},
    {259, -149, -133}, {259, 17, 83}, {263, -149, -137}, {263, 37, 82}, {267, -149, -141}, {267, 63, 79}, {-394, -158, -141}, {-390, -166, -129},
    {-386, -170, -122}, {-386, 74, 119}, {-382, -172, -117}, {-382, 63, 129}, {-378, -174, -112}, {-378, 56, 135}, {-374, -176, -109}, {-374, 50, 139},
    {-370, -176, -106}, {-370, 46, 142}, {-366, -177, -104}, {-366, 44, 144}, {-362, -177, -102}, {-362, 42, 145}, {-358, -176, -101}, {-358, 40, 146},
    {-354, -176, -100}, {-354, 40, 146}, {-350, -175, -99}, {-350, 39, 145}, {-346, -174, -100}, {-346, 39, 145}, {-342, -172, -100}, {-342, 39, 144},
    {-338, -170, -101}, {-338, 40, 142}, {-334, -167, -102}, {-334, 41, 140}, {-330, -165, -103}, {-330, 42, 137}, {-326, -165, -106}, {-326, 45, 134},
    {-322, -165, -109}, {-322, 48, 130}, {-318, -166, -115}, {-318, 52, 118}, {-314, -166, -121}, {-314, 56, 112}, {-310, -167, -121}, {-310, 62, 111},
    {-306, -167, -122}, {-306, 67, 111}, {-302, -168, -122}, {-302, 68, 110}, {-298, -168, -123}, {-298, 68, 109}, {-294, -169, -124}, {-294, 67, 109},
    {-290, -169, -124}, {-290, 67, 108}, {-286, -170, -124}, {-286, 67, 108}, {-282, -170, -125}, {-282, 66, 108}, {-278, -171, -125}, {-278, 65, 107},
    {-274, -171, -126}, {-274, 65, 107}, {-270, -172, -126}, {-270, 64, 106}, {-266, -172, -126}, {-266, 63, 106}, {-262, -173, -126}, {-262, 62, 106},
    {-258, -173, -126}, {-258, 62, 106}, {-254, -174, -127}, {-254, 61, 105}, {-250, -174, -127}, {-250, 60, 105}, {-246, -175, -127}, {-246, 59, 105},
    {-242, -176, -127}, {-242, 58, 105}, {-238, -177, -127}, {-238, 57, 105}, {-234, -177, -127}, {-234, 56, 105}, {-230, -178, -127}, {-230, 55, 105},
    {-226, -179, -127}, {-226, 54, 105}, {-222, -199, -127}, {-222, 53, 105}, {-218, -209, -127}, {-218, 52, 105}, {-214, -216, -122}, {-214, 50, 106},
    {-210, -221, -113}, {-210, 49, 110}, {-206, -226, -107}, {-206, 36, 126}, {-202, -230, -101}, {-202, 21, 135}, {-198, -234, -96}, {-198, 11, 143},
    {-194, -236, -92}, {-194, 4, 151}, {-190, -239, -89}, {-190, -2, 157}, {-186, -241, -86}, {-186, -7, 161}, {-182, -243, -83}, {-182, -12, 165},
    {-178, -245, -80}, {-178, -16, 168}, {-174, -244, -78}, {-174, -21, 171}, {-170, -238, -77}, {-170, -25, 174}, {-166, -234, -75}, {-166, -27, 177},
    {-162, -233, -74}, {-162, -30, 179}, {-158, -231, -72}, {-158, -33, 181}, {-154, -231, -71}, {-154, -34, 182}, {-150, -233, -70}, {-150, -36, 184},
    {-146, -234, -70}, {-146, -38, 185}, {-142, -232, -70}, {-142, -39, 185}, {-138, -231, -69}, {-138, -41, 186}, {-134, -231, -69}, {-134, -42, 186},
    {-130, -234, -69}, {-130, -43, 187}, {-126, -237, -69}, {-126, -44, 188}, {-122, -237, -69}, {-122, -44, 188}, {-118, -237, -69}, {-118, -45, 188},
    {-114, -238, -70}, {-114, -45, 188}, {-110, -240, -70}, {-110, -46, 188}, {-106, -244, -70}, {-106, -46, 188}, {-102, -256, -71}, {-102, -46, 187},
    {-98, -256, -72}, {-98, -47, 186}, {-94, -256, -73}, {-94, -47, 186}, {-90, -255, -74}, {-90, -47, 186}, {-86, -255, -75}, {-86, -47, 185},
    {-82, -254, -77}, {-82, -47, 184}, {-78, -253, -77}, {-78, -47, 184}, {-74, -253, -78}, {-74, -47, 183}, {-70, -252, -79}, {-70, -47, 182},
    {-66, -250, -81}, {-66, -47, 181}, {-62, -249, -82}, {-62, -46, 179}, {-58, -248, -83}, {-58, -46, 178}, {-54, -246, -85}, {-54, -45, 176},
    {-50, -245, -87}, {-50, -44, 175}, {-46, -243, -89}, {-46, -43, 173}, {-42, -241, -91}, {-42, -42, 171}, {-38, -238, -93}, {-38, -41, 169},
    {-34, -236, -96}, {-34, -39, 166}, {-30, -233, -99}, {-30, -37, 164}, {-26, -229, -103}, {-26, -35, 161}, {-22, -227, -107}, {-22, -32, 157},
    {-18, -223, -113}, {-18, -28, 154}, {-14, -220, -119}, {-14, -24, 151}, {-10, -215, -128}, {-10, -21, 148}, {-6, -211, -142}, {-6, -16, 143},
    {-2, -206, -145}, {-2, -12, 137}, {2, -202, -146}, {2, -7, 131}, {6, -201, -147}, {6, 0, 124}, {10, -201, -147}, {10, 8, 115},
    {14, -202, -149}, {14, 10, 104}, {18, -202, -149}, {18, 11, 93}, {22, -202, -150}, {22, 12, 92}, {26, -202, -151}, {26, 12, 91},
    {30, -202, -151}, {30, 13, 90}, {34, -202, -152}, {34, 13, 89}, {38, -203, -153}, {38, 13, 88}, {42, -203, -153}, {42, 14, 88},
    {46, -203, -154}, {46, 14, 87}, {50, -203, -155}, {50, 14, 86}, {54, -203, -155}, {54, 15, 85}, {58, -203, -156}, {58, 15, 84},
    {62, -204, -156}, {62, 15, 83}, {66, -204, -157}, {66, 15, 83}, {70, -204, -157}, {70, 16, 82}, {74, -205, -157}, {74, 16, 81},
    {78, -205, -157}, {78, 16, 81}, {82, -206, -158}, {82, 16, 80}, {86, -206, -158}, {86, 16, 80}, {90, -206, -158}, {90, 16, 79},
    {94, -207, -158}, {94, 16, 78}, {98, -207, -158}, {98, 16, 78}, {102, -208, -158}, {102, 16, 77}, {106, -208, -158}, {106, 16, 77},
    {110, -209, -159}, {110, 15, 76}, {114, -209, -159}, {114, 15, 76}, {118, -210, -159}, {118, 15, 76}, {122, -210, -159}, {122, 15, 76},
    {126, -211, -159}, {126, 15, 75}, {130, -211, -159}, {130, 15, 75}, {134, -212, -158}, {134, 15, 75}, {138, -213, -159}, {138, 14, 75},
    {142, -213, -159}, {142, 14, 74}, {146, -214, -159}, {146, 14, 74}, {150, -215, -159}, {150, 13, 74}, {154, -216, -159}, {154, 13, 74},
    {158, -217, -159}, {158, 13, 73}, {162, -217, -159}, {162, 13, 73}, {166, -218, -159}, {166, 12, 73}, {170, -219, -159}, {170, 12, 72},
    {174, -220, -159}, {174, 12, 72}, {178, -220, -159}, {178, 12, 72}, {182, -221, -159}, {182, 11, 71}, {186, -222, -159}, {186, 11, 71},
    {190, -223, -159}, {190, 11, 71}, {194, -224, -158}, {194, 10, 71}, {198, -225, -158}, {198, 9, 71}, {202, -226, -158}, {202, 9, 71},
    {206, -227, -158}, {206, 8, 71}, {210, -228, -158}, {210, 7, 71}, {214, -229, -157}, {214, 6, 71}, {218, -231, -157}, {218, 6, 71},
    {222, -232, -159}, {222, 5, 71}, {226, -232, -162}, {226, 4, 71}, {230, -232, -170}, {230, 3, 71}, {234, -232, -184}, {234, 2, 71},
    {238, -229, -201}, {238, 1, 71}, {242, 0, 71}, {246, 0, 71}, {250, 0, 71}, {254, 0, 71}, {258, 6, 71}, {262, 17, 71},
    {266, 30, 69}, {-384, 90, 121}, {-380, 76, 134}, {-376, 65, 140}, {-372, -169, -157}, {-372, 59, 143}, {-368, -187, -135}, {-368, 55, 146},
    {-364, -195, -126}, {-364, 52, 148}, {-360, -200, -120}, {-360, 50, 149}, {-356, -204, -116}, {-356, 49, 149}, {-352, -206, -113}, {-352, 49, 149},
    {-348, -207, -112}, {-348, 48, 149}, {-344, -207, -111}, {-344, 48, 149}, {-340, -208, -111}, {-340, 48, 148}, {-336, -207, -110}, {-336, 49, 147},
    {-332, -207, -110}, {-332, 50, 146}, {-328, -206, -111}, {-328, 51, 144}, {-324, -203, -112}, {-324, 53, 140}, {-320, -200, -113}, {-320, 56, 135},
    {-316, -196, -116}, {-316, 60, 126}, {-312, -191, -120}, {-312, 66, 117}, {-308, -190, -127}, {-308, 73, 117}, {-304, -191, -133}, {-304, 74, 116},
    {-300, -191, -134}, {-300, 74, 115}, {-296, -192, -135}, {-296, 74, 114}, {-292, -192, -136}, {-292, 73, 113}, {-288, -193, -136}, {-288, 73, 112},
    {-284, -194, -137}, {-284, 72, 112}, {-280, -194, -138}, {-280, 71, 111}, {-276, -195, -138}, {-276, 71, 111}, {-272, -196, -138}, {-272, 70, 110},
    {-268, -197, -138}, {-268, 70, 110}, {-264, -198, -138}, {-264, 69, 110}, {-260, -199, -139}, {-260, 68, 109}, {-256, -200, -139}, {-256, 68, 109},
    {-252, -201, -139}, {-252, 67, 109}, {-248, -202, -139}, {-248, 66, 108}, {-244, -204, -139}, {-244, 65, 108}, {-240, -204, -139}, {-240, 64, 108},
    {-236, -206, -139}, {-236, 63, 107}, {-232, -207, -138}, {-232, 62, 107}, {-228, -208, -138}, {-228, 60, 107}, {-224, -209, -137}, {-224, 59, 106},
    {-220, -210, -137}, {-220, 58, 106}, {-216, -213, -136}, {-216, 57, 106}, {-212, -249, -135}, {-212, 55, 107}, {-208, -257, -133}, {-208, 53, 110},
    {-204, -264, -123}, {-204, 39, 122}, {-200, -269, -110}, {-200, 24, 135}, {-196, -274, -103}, {-196, 15, 144}, {-192, -278, -97}, {-192, 7, 152},
    {-188, -281, -92}, {-188, 1, 158}, {-184, -284, -87}, {-184, -4, 162}, {-180, -287, -83}, {-180, -8, 165}, {-176, -289, -80}, {-176, -12, 168},
    {-172, -291, -77}, {-172, -16, 171}, {-168, -292, -74}, {-168, -18, 173}, {-164, -289, -73}, {-164, -21, 175}, {-160, -284, -72}, {-160, -23, 176},
    {-156, -282, -70}, {-156, -26, 177}, {-152, -281, -69}, {-152, -28, 178}, {-148, -282, -69}, {-148, -30, 180}, {-144, -284, -68}, {-144, -32, 180},
    {-140, -284, -68}, {-140, -34, 181}, {-136, -283, -68}, {-136, -35, 181}, {-132, -284, -67}, {-132, -36, 181}, {-128, -285, -67}, {-128, -37, 181},
    {-124, -286, -67}, {-124, -38, 181}, {-120, -284, -67}, {-120, -39, 181}, {-116, -283, -67}, {-116, -40, 180}, {-112, -283, -68}, {-112, -41, 180},
    {-108, -286, -68}, {-108, -42, 180}, {-104, -292, -69}, {-104, -42, 179}, {-100, -298, -69}, {-100, -43, 179}, {-96, -298, -70}, {-96, -43, 178},
    {-92, -297, -70}, {-92, -44, 177}, {-88, -297, -71}, {-88, -44, 177}, {-84, -296, -72}, {-84, -44, 176}, {-80, -294, -73}, {-80, -44, 175},
    {-76, -293, -74}, {-76, -44, 174}, {-72, -291, -76}, {-72, -43, 174}, {-68, -289, -78}, {-68, -43, 173}, {-64, -287, -79}, {-64, -43, 171},
    {-60, -284, -81}, {-60, -43, 170}, {-56, -282, -83}, {-56, -42, 168}, {-52, -279, -86}, {-52, -41, 167}, {-48, -276, -88}, {-48, -40, 165},
    {-44, -273, -91}, {-44, -39, 163}, {-40, -268, -95}, {-40, -38, 161}, {-36, -263, -100}, {-36, -37, 159}, {-32, -255, -105}, {-32, -35, 157},
    {-28, -246, -111}, {-28, -33, 154}, {-24, -244, -117}, {-24, -31, 151}, {-20, -243, -125}, {-20, -29, 148}, {-16, -243, -138}, {-16, -26, 144},
    {-12, -243, -156}, {-12, -23, 140}, {-8, -242, -157}, {-8, -20, 136}, {-4, -242, -158}, {-4, -16, 131}, {0, -242, -159}, {0, -11, 126},
    {4, -241, -160}, {4, -4, 120}, {8, -242, -161}, {8, 4, 111}, {12, -242, -162}, {12, 9, 100}, {16, -242, -163}, {16, 9, 86},
    {20, -242, -164}, {20, 10, 85}, {24, -242, -165}, {24, 10, 83}, {28, -242, -166}, {28, 11, 83}, {32, -242, -167}, {32, 11, 82},
    {36, -243, -167}, {36, 11, 81}, {40, -243, -168}, {40, 11, 80}, {44, -243, -168}, {44, 12, 79}, {48, -243, -169}, {48, 12, 78},
    {52, -244, -170}, {52, 12, 77}, {56, -244, -170}, {56, 12, 76}, {60, -244, -171}, {60, 12, 75}, {64, -244, -171}, {64, 12, 75},
    {68, -245, -172}, {68, 12, 74}, {72, -245, -172}, {72, 12, 73}, {76, -246, -173}, {76, 12, 72}, {80, -246, -173}, {80, 11, 71},
    {84, -246, -173}, {84, 11, 71}, {88, -246, -174}, {88, 11, 70}, {92, -247, -174}, {92, 11, 70}, {96, -247, -174}, {96, 10, 69},
    {100, -248, -175}, {100, 10, 69}, {104, -248, -175}, {104, 10, 68}, {108, -249, -176}, {108, 10, 67}, {112, -249, -177}, {112, 9, 67},
    {116, -250, -177}, {116, 9, 66}, {120, -250, -177}, {120, 9, 66}, {124, -251, -178}, {124, 8, 65}, {128, -252, -178}, {128, 8, 65},
    {132, -253, -179}, {132, 8, 64}, {136, -254, -179}, {136, 8, 64}, {140, -255, -179}, {140, 7, 63}, {144, -256, -179}, {144, 7, 63},
    {148, -257, -180}, {148, 6, 63}, {152, -258, -180}, {152, 6, 62}, {156, -259, -180}, {156, 5, 62}, {160, -261, -180}, {160, 5, 61},
    {164, -262, -180}, {164, 5, 61}, {168, -263, -180}, {168, 4, 61}, {172, -264, -180}, {172, 3, 60}, {176, -265, -180}, {176, 3, 60},
    {180, -265, -180}, {180, 3, 60}, {184, -263, -180}, {184, 2, 59}, {188, -259, -180}, {188, 2, 59}, {192, -246, -181}, {192, 1, 59},
    {196, -229, -182}, {196, 0, 59}, {200, -205, -187}, {200, -1, 58}, {204, -1, 58}, {208, -2, 58}, {212, -3, 58}, {216, -4, 58},
    {220, -4, 58}, {224, -5, 57}, {228, -6, 57}, {232, -7, 57}, {236, -8, 57}, {240, -10, 58}, {244, -12, 58}, {248, -12, 58},
    {252, -9, 58}, {256, -4, 58}, {260, 6, 58}, {264, 18, 57}, {268, 32, 54}, {-385, 109, 116}, {-381, 94, 133}, {-377, 87, 141},
    {-373, 81, 146}, {-369, 77, 150}, {-365, 73, 153}, {-361, 71, 156}, {-357, -153, -111}, {-357, 69, 157}, {-353, -161, -102}, {-353, 67, 157},
    {-349, -166, -97}, {-349, 66, 157}, {-345, -170, -94}, {-345, 65, 157}, {-341, -173, -92}, {-341, 64, 156}, {-337, -175, -91}, {-337, 64, 154},
    {-333, -176, -91}, {-333, 65, 152}, {-329, -176, -91}, {-329, 66, 149}, {-325, -176, -92}, {-325, 68, 146}, {-321, -176, -92}, {-321, 70, 141},
    {-317, -176, -94}, {-317, 72, 133}, {-313, -175, -96}, {-313, 76, 122}, {-309, -172, -100}, {-309, 81, 121}, {-305, -169, -106}, {-305, 87, 120},
    {-301, -165, -119}, {-301, 86, 120}, {-297, -165, -119}, {-297, 86, 119}, {-293, -166, -119}, {-293, 85, 118}, {-289, -168, -119}, {-289, 84, 117},
    {-285, -169, -120}, {-285, 83, 117}, {-281, -170, -120}, {-281, 83, 116}, {-277, -171, -121}, {-277, 82, 115}, {-273, -172, -121}, {-273, 81, 115},
    {-269, -173, -121}, {-269, 81, 114}, {-265, -174, -122}, {-265, 80, 114}, {-261, -174, -122}, {-261, 79, 113}, {-257, -175, -122}, {-257, 78, 113},
    {-253, -176, -123}, {-253, 77, 113}, {-249, -177, -123}, {-249, 76, 112}, {-245, -178, -123}, {-245, 75, 112}, {-241, -179, -123}, {-241, 74, 112},
    {-237, -180, -123}, {-237, 73, 111}, {-233, -181, -123}, {-233, 72, 111}, {-229, -182, -123}, {-229, 71, 111}, {-225, -183, -122}, {-225, 69, 111},
    {-221, -184, -122}, {-221, 68, 111}, {-217, -185, -122}, {-217, 66, 111}, {-213, -207, -122}, {-213, 65, 111}, {-209, -221, -122}, {-209, 63, 111},
    {-205, -231, -121}, {-205, 60, 114}, {-201, -237, -112}, {-201, 42, 127}, {-197, -241, -100}, {-197, 31, 139}, {-193, -245, -93}, {-193, 23, 146},
    {-189, -249, -87}, {-189, 16, 153}, {-185, -252, -82}, {-185, 10, 159}, {-181, -255, -77}, {-181, 4, 163}, {-177, -257, -73}, {-177, 0, 166},
    {-173, -259, -70}, {-173, -4, 168}, {-169, -261, -67}, {-169, -7, 171}, {-165, -263, -65}, {-165, -11, 173}, {-161, -263, -63}, {-161, -14, 174},
    {-157, -263, -62}, {-157, -16, 176}, {-153, -257, -61}, {-153, -18, 177}, {-149, -254, -60}, {-149, -21, 178}, {-145, -252, -59}, {-145, -23, 179},
    {-141, -252, -59}, {-141, -25, 179}, {-137, -253, -59}, {-137, -26, 180}, {-133, -254, -58}, {-133, -28, 180}, {-129, -254, -58}, {-129, -29, 180},
    {-125, -254, -58}, {-125, -31, 180}, {-121, -255, -58}, {-121, -31, 180}, {-117, -256, -58}, {-117, -32, 180}, {-113, -256, -58}, {-113, -33, 180},
    {-109, -254, -59}, {-109, -34, 179}, {-105, -255, -59}, {-105, -35, 179}, {-101, -258, -60}, {-101, -36, 178}, {-97, -264, -61}, {-97, -36, 177},
    {-93, -265, -62}, {-93, -36, 176}, {-89, -264, -63}, {-89, -37, 175}, {-85, -262, -64}, {-85, -37, 174}, {-81, -261, -65}, {-81, -37, 173},
    {-77, -259, -66}, {-77, -37, 172}, {-73, -257, -68}, {-73, -37, 171}, {-69, -255, -70}, {-69, -37, 169}, {-65, -253, -71}, {-65, -36, 168},
    {-61, -250, -73}, {-61, -36, 166}, {-57, -247, -75}, {-57, -35, 164}, {-53, -243, -78}, {-53, -35, 162}, {-49, -239, -81}, {-49, -34, 160},
    {-45, -234, -84}, {-45, -33, 158}, {-41, -228, -88}, {-41, -32, 156}, {-37, -220, -92}, {-37, -30, 154}, {-33, -216, -97}, {-33, -28, 151},
    {-29, -215, -104}, {-29, -26, 148}, {-25, -215, -112}, {-25, -24, 145}, {-21, -215, -124}, {-21, -21, 143}, {-17, -215, -140}, {-17, -18, 139},
    {-13, -215, -147}, {-13, -14, 136}, {-9, -215, -148}, {-9, -10, 131}, {-5, -215, -149}, {-5, -6, 127}, {-1, -215, -150}, {-1, 0, 122},
    {3, -215, -151}, {3, 4, 116}, {7, -215, -153}, {7, 10, 108}, {11, -215, -153}, {11, 11, 97}, {15, -215, -155}, {15, 11, 81},
    {19, -216, -155}, {19, 11, 79}, {23, -216, -156}, {23, 11, 78}, {27, -216, -157}, {27, 11, 77}, {31, -217, -158}, {31, 11, 76},
    {35, -217, -159}, {35, 11, 75}, {39, -218, -160}, {39, 11, 74}, {43, -218, -160}, {43, 12, 73}, {47, -219, -161}, {47, 12, 72},
    {51, -219, -162}, {51, 12, 71}, {55, -220, -163}, {55, 12, 70}, {59, -220, -163}, {59, 11, 69}, {63, -221, -164}, {63, 11, 69},
    {67, -221, -164}, {67, 11, 68}, {71, -222, -165}, {71, 11, 68}, {75, -223, -166}, {75, 11, 67}, {79, -223, -166}, {79, 11, 66},
    {83, -224, -167}, {83, 10, 66}, {87, -224, -167}, {87, 10, 66}, {91, -225, -168}, {91, 10, 65}, {95, -226, -168}, {95, 9, 65},
    {99, -226, -169}, {99, 9, 64}, {103, -227, -169}, {103, 9, 64}, {107, -228, -170}, {107, 9, 63}, {111, -228, -170}, {111, 9, 62},
    {115, -229, -171}, {115, 8, 62}, {119, -230, -171}, {119, 8, 61}, {123, -231, -171}, {123, 7, 61}, {127, -232, -172}, {127, 7, 60},
    {131, -232, -173}, {131, 6, 60}, {135, -233, -173}, {135, 6, 59}, {139, -234, -173}, {139, 5, 59}, {143, -235, -173}, {143, 4, 58},
    {147, -236, -173}, {147, 4, 58}, {151, -237, -173}, {151, 3, 57}, {155, -238, -173}, {155, 2, 57}, {159, -239, -173}, {159, 1, 57},
    {163, -238, -173}, {163, 0, 57}, {167, -235, -173}, {167, 0, 56}, {171, -227, -173}, {171, -1, 56}, {175, -215, -173}, {175, -2, 55},
    {179, -205, -174}, {179, -3, 55}, {183, -193, -176}, {183, -3, 54}, {187, -4, 54}, {191, -5, 54}, {195, -6, 53}, {199, -7, 53},
    {203, -8, 53}, {207, -9, 53}, {211, -9, 52}, {215, -10, 52}, {219, -12, 51}, {223, -12, 51}, {227, -13, 51}, {231, -14, 51},
    {235, -16, 51}, {239, -17, 51}, {243, -17, 50}, {247, -17, 50}, {251, -12, 50}, {255, -3, 50}, {259, 8, 49}, {263, 20, 48},
    {267, 34, 43}, {-380, 113, 137}, {-376, 100, 147}, {-372, 93, 153}, {-368, 88, 157}, {-364, 84, 159}, {-360, 81, 161}, {-356, 79, 162},
    {-352, 77, 162}, {-348, 75, 162}, {-344, 75, 162}, {-340, -101, -77}, {-340, 74, 161}, {-336, -109, -70}, {-336, 74, 160}, {-332, -113, -66},
    {-332, 75, 159}, {-328, -117, -64}, {-328, 75, 156}, {-324, -119, -63}, {-324, 77, 154}, {-320, -121, -63}, {-320, 78, 150}, {-316, -122, -63},
    {-316, 80, 144}, {-312, -123, -64}, {-312, 83, 131}, {-308, -123, -64}, {-308, 87, 129}, {-304, -123, -67}, {-304, 94, 128}, {-300, -121, -70},
    {-300, 94, 127}, {-296, -117, -76}, {-296, 93, 126}, {-292, -115, -82}, {-292, 93, 126}, {-288, -115, -84}, {-288, 92, 125}, {-284, -115, -85},
    {-284, 91, 124}, {-280, -117, -86}, {-280, 90, 123}, {-276, -118, -87}, {-276, 89, 122}, {-272, -119, -88}, {-272, 88, 121}, {-268, -119, -89},
    {-268, 88, 120}, {-264, -120, -89}, {-264, 87, 119}, {-260, -121, -90}, {-260, 86, 118}, {-256, -123, -90}, {-256, 84, 117}, {-252, -124, -91},
    {-252, 83, 116}, {-248, -125, -91}, {-248, 82, 115}, {-244, -126, -91}, {-244, 81, 115}, {-240, -127, -92}, {-240, 79, 115}, {-236, -128, -92},
    {-236, 78, 114}, {-232, -129, -93}, {-232, 77, 114}, {-228, -130, -94}, {-228, 76, 114}, {-224, -132, -94}, {-224, 74, 113}, {-220, -133, -95},
    {-220, 73, 113}, {-216, -134, -95}, {-216, 72, 113}, {-212, -135, -96}, {-212, 70, 112}, {-208, -137, -96}, {-208, 69, 112}, {-204, -146, -97},
    {-204, 68, 119}, {-200, -167, -96}, {-200, 52, 131}, {-196, -175, -86}, {-196, 38, 139}, {-192, -180, -79}, {-192, 29, 146}, {-188, -185, -73},
    {-188, 23, 151}, {-184, -189, -68}, {-184, 18, 155}, {-180, -192, -65}, {-180, 13, 159}, {-176, -195, -62}, {-176, 8, 163}, {-172, -198, -59},
    {-172, 4, 166}, {-168, -200, -57}, {-168, 1, 169}, {-164, -203, -54}, {-164, -2, 172}, {-160, -205, -52}, {-160, -5, 173}, {-156, -207, -51},
    {-156, -8, 174}, {-152, -208, -50}, {-152, -10, 175}, {-148, -209, -49}, {-148, -13, 176}, {-144, -207, -48}, {-144, -15, 178}, {-140, -203, -48},
    {-140, -16, 178}, {-136, -202, -48}, {-136, -18, 178}, {-132, -202, -48}, {-132, -19, 178}, {-128, -202, -47}, {-128, -21, 178}, {-124, -202, -47},
    {-124, -22, 178}, {-120, -201, -47}, {-120, -23, 177}, {-116, -201, -48}, {-116, -24, 176}, {-112, -202, -48}, {-112, -25, 176}, {-108, -203, -48},
    {-108, -25, 175}, {-104, -202, -49}, {-104, -26, 174}, {-100, -202, -50}, {-100, -27, 174}, {-96, -204, -51}, {-96, -27, 173}, {-92, -210, -52},
    {-92, -28, 172}, {-88, -210, -53}, {-88, -28, 171}, {-84, -208, -54}, {-84, -29, 170}, {-80, -207, -56}, {-80, -29, 168}, {-76, -205, -57},
    {-76, -29, 167}, {-72, -204, -59}, {-72, -29, 166}, {-68, -202, -61}, {-68, -29, 165}, {-64, -200, -63}, {-64, -29, 163}, {-60, -196, -66},
    {-60, -29, 162}, {-56, -193, -68}, {-56, -29, 160}, {-52, -189, -72}, {-52, -28, 159}, {-48, -185, -75}, {-48, -28, 156}, {-44, -180, -78},
    {-44, -27, 154}, {-40, -175, -82}, {-40, -25, 152}, {-36, -171, -87}, {-36, -24, 149}, {-32, -169, -92}, {-32, -22, 146}, {-28, -169, -98},
    {-28, -20, 143}, {-24, -169, -105}, {-24, -18, 140}, {-20, -170, -123}, {-20, -16, 136}, {-16, -170, -124}, {-16, -13, 133}, {-12, -171, -125},
    {-12, -10, 129}, {-8, -171, -126}, {-8, -6, 124}, {-4, -172, -127}, {-4, -2, 119}, {0, -172, -128}, {0, 4, 112}, {4, -172, -129},
    {4, 8, 106}, {8, -173, -130}, {8, 12, 98}, {12, -174, -131}, {12, 13, 79}, {16, -174, -132}, {16, 13, 76}, {20, -175, -132},
    {20, 14, 75}, {24, -175, -133}, {24, 14, 73}, {28, -176, -134}, {28, 14, 72}, {32, -176, -135}, {32, 14, 71}, {36, -177, -136},
    {36, 14, 70}, {40, -178, -137}, {40, 14, 69}, {44, -178, -137}, {44, 14, 67}, {48, -179, -138}, {48, 14, 66}, {52, -179, -139},
    {52, 14, 65}, {56, -180, -140}, {56, 14, 64}, {60, -181, -140}, {60, 13, 63}, {64, -181, -141}, {64, 13, 62}, {68, -182, -142},
    {68, 12, 61}, {72, -183, -143}, {72, 12, 61}, {76, -183, -144}, {76, 11, 60}, {80, -184, -144}, {80, 11, 59}, {84, -185, -145},
    {84, 10, 59}, {88, -185, -146}, {88, 10, 58}, {92, -186, -146}, {92, 9, 58}, {96, -187, -147}, {96, 9, 57}, {100, -188, -148},
    {100, 8, 56}, {104, -189, -149}, {104, 8, 55}, {108, -190, -149}, {108, 7, 55}, {112, -191, -150}, {112, 7, 54}, {116, -192, -151},
    {116, 6, 53}, {120, -193, -151}, {120, 5, 52}, {124, -194, -152}, {124, 4, 52}, {128, -195, -152}, {128, 4, 51}, {132, -196, -152},
    {132, 3, 51}, {136, -198, -153}, {136, 2, 50}, {140, -199, -153}, {140, 1, 50}, {144, -200, -153}, {144, 0, 49}, {148, -200, -154},
    {148, -1, 49}, {152, -200, -154}, {152, -2, 48}, {156, -199, -154}, {156, -3, 48}, {160, -195, -154}, {160, -4, 47}, {164, -188, -154},
    {164, -5, 46}, {168, -180, -154}, {168, -6, 46}, {172, -171, -155}, {172, -7, 45}, {176, -163, -160}, {176, -8, 44}, {180, -9, 44},
    {184, -10, 43}, {188, -11, 43}, {192, -12, 42}, {196, -13, 42}, {200, -15, 41}, {204, -16, 41}, {208, -17, 41}, {212, -19, 40},
    {216, -20, 40}, {220, -21, 40}, {224, -22, 40}, {228, -23, 39}, {232, -24, 38}, {236, -24, 38}, {240, -24, 38}, {244, -23, 39},
    {248, -19, 39}, {252, -13, 39}, {256, -4, 38}, {260, 8, 37}, {264, 21, 34}, {-376, 127, 148}, {-372, 115, 160}, {-368, 109, 165},
    {-364, 104, 168}, {-360, 100, 169}, {-356, 97, 169}, {-352, 95, 169}, {-348, 93, 169}, {-344, 92, 168}, {-340, 91, 167}, {-336, 91, 166},
    {-332, 91, 164}, {-328, -50, -35}, {-328, 91, 162}, {-324, -58, -28}, {-324, 92, 159}, {-320, -64, -26}, {-320, 92, 154}, {-316, -67, -25},
    {-316, 94, 150}, {-312, -69, -25}, {-312, 96, 144}, {-308, -71, -25}, {-308, 98, 137}, {-304, -72, -26}, {-304, 101, 134}, {-300, -72, -28},
    {-300, 104, 133}, {-296, -71, -30}, {-296, 103, 132}, {-292, -70, -34}, {-292, 102, 131}, {-288, -69, -39}, {-288, 101, 131}, {-284, -67, -45},
    {-284, 100, 130}, {-280, -63, -47}, {-280, 99, 129}, {-276, -62, -49}, {-276, 98, 128}, {-272, -63, -49}, {-272, 97, 128}, {-268, -64, -50},
    {-268, 96, 127}, {-264, -65, -51}, {-264, 95, 126}, {-260, -66, -51}, {-260, 94, 125}, {-256, -67, -52}, {-256, 93, 124}, {-252, -68, -53},
    {-252, 92, 123}, {-248, -70, -53}, {-248, 91, 122}, {-244, -71, -54}, {-244, 90, 121}, {-240, -72, -55}, {-240, 88, 120}, {-236, -74, -56},
    {-236, 87, 119}, {-232, -75, -56}, {-232, 86, 119}, {-228, -77, -57}, {-228, 85, 118}, {-224, -78, -58}, {-224, 84, 117}, {-220, -80, -58},
    {-220, 82, 116}, {-216, -82, -59}, {-216, 81, 115}, {-212, -84, -60}, {-212, 79, 115}, {-208, -85, -60}, {-208, 78, 117}, {-204, -87, -61},
    {-204, 76, 124}, {-200, -100, -59}, {-200, 66, 134}, {-196, -112, -55}, {-196, 48, 141}, {-192, -118, -49}, {-192, 41, 147}, {-188, -123, -45},
    {-188, 34, 152}, {-184, -127, -43}, {-184, 29, 155}, {-180, -131, -41}, {-180, 24, 159}, {-176, -135, -39}, {-176, 20, 161}, {-172, -138, -38},
    {-172, 16, 163}, {-168, -141, -37}, {-168, 13, 166}, {-164, -143, -36}, {-164, 10, 167}, {-160, -145, -35}, {-160, 7, 168}, {-156, -147, -35},
    {-156, 5, 170}, {-152, -148, -34}, {-152, 3, 170}, {-148, -149, -34}, {-148, 1, 171}, {-144, -150, -34}, {-144, -2, 172}, {-140, -151, -34},
    {-140, -3, 172}, {-136, -151, -34}, {-136, -5, 172}, {-132, -146, -34}, {-132, -7, 172}, {-128, -142, -35}, {-128, -9, 172}, {-124, -140, -35},
    {-124, -10, 172}, {-120, -140, -35}, {-120, -11, 172}, {-116, -141, -36}, {-116, -12, 171}, {-112, -141, -37}, {-112, -13, 171}, {-108, -141, -37},
    {-108, -14, 170}, {-104, -143, -37}, {-104, -15, 170}, {-100, -145, -38}, {-100, -16, 169}, {-96, -144, -39}, {-96, -17, 168}, {-92, -145, -40},
    {-92, -17, 167}, {-88, -149, -41}, {-88, -17, 166}, {-84, -155, -42}, {-84, -18, 165}, {-80, -154, -44}, {-80, -18, 164}, {-76, -154, -45},
    {-76, -19, 163}, {-72, -153, -46}, {-72, -19, 161}, {-68, -152, -48}, {-68, -19, 160}, {-64, -151, -49}, {-64, -19, 158}, {-60, -149, -52},
    {-60, -19, 156}, {-56, -147, -54}, {-56, -19, 154}, {-52, -146, -56}, {-52, -18, 153}, {-48, -143, -59}, {-48, -17, 150}, {-44, -140, -61},
    {-44, -17, 148}, {-40, -136, -65}, {-40, -16, 145}, {-36, -133, -69}, {-36, -14, 143}, {-32, -129, -74}, {-32, -13, 140}, {-28, -126, -80},
    {-28, -12, 137}, {-24, -125, -91}, {-24, -11, 133}, {-20, -126, -98}, {-20, -9, 130}, {-16, -127, -99}, {-16, -7, 126}, {-12, -127, -100},
    {-12, -5, 122}, {-8, -128, -101}, {-8, -1, 118}, {-4, -129, -102}, {-4, 1, 112}, {0, -130, -103}, {0, 5, 106}, {4, -130, -104},
    {4, 10, 97}, {8, -131, -104}, {8, 12, 86}, {12, -132, -105}, {12, 13, 73}, {16, -133, -106}, {16, 13, 70}, {20, -134, -107},
    {20, 13, 69}, {24, -134, -108}, {24, 12, 68}, {28, -135, -109}, {28, 12, 66}, {32, -136, -110}, {32, 12, 65}, {36, -137, -110},
    {36, 12, 64}, {40, -138, -111}, {40, 11, 63}, {44, -139, -112}, {44, 11, 61}, {48, -139, -112}, {48, 10, 60}, {52, -140, -113},
    {52, 10, 59}, {56, -141, -114}, {56, 9, 58}, {60, -143, -115}, {60, 9, 56}, {64, -144, -116}, {64, 8, 55}, {68, -145, -117},
    {68, 7, 54}, {72, -146, -118}, {72, 7, 53}, {76, -147, -118}, {76, 6, 52}, {80, -148, -119}, {80, 6, 51}, {84, -149, -120},
    {84, 5, 50}, {88, -149, -121}, {88, 5, 50}, {92, -150, -122}, {92, 4, 49}, {96, -151, -122}, {96, 4, 48}, {100, -152, -123},
    {100, 3, 47}, {104, -153, -124}, {104, 3, 46}, {108, -154, -125}, {108, 2, 45}, {112, -154, -126}, {112, 1, 44}, {116, -155, -127},
    {116, 0, 43}, {120, -156, -128}, {120, 0, 43}, {124, -157, -128}, {124, -1, 42}, {128, -158, -129}, {128, -2, 41}, {132, -159, -130},
    {132, -3, 40}, {136, -159, -130}, {136, -4, 40}, {140, -159, -130}, {140, -5, 39}, {144, -158, -131}, {144, -6, 38}, {148, -156, -131},
    {148, -7, 38}, {152, -152, -131}, {152, -8, 37}, {156, -149, -131}, {156, -9, 37}, {160, -146, -132}, {160, -10, 36}, {164, -142, -132},
    {164, -11, 36}, {168, -12, 35}, {172, -13, 35}, {176, -14, 34}, {180, -15, 34}, {184, -17, 33}, {188, -17, 33}, {192, -19, 33},
    {196, -20, 32}, {200, -21, 32}, {204, -22, 31}, {208, -24, 30}, {212, -25, 30}, {216, -26, 29}, {220, -27, 29}, {224, -28, 28},
    {228, -30, 28}, {232, -30, 27}, {236, -29, 27}, {240, -27, 26}, {244, -23, 26}, {248, -15, 26}, {252, -8, 25}, {256, 0, 24},
    {260, 9, 22}, {-377, 133, 156}, {-373, 121, 164}, {-369, 115, 167}, {-365, 110, 170}, {-361, 105, 170}, {-357, 101, 171}, {-353, 99, 171},
    {-349, 97, 171}, {-345, 96, 170}, {-341, 95, 170}, {-337, 95, 168}, {-333, 95, 167}, {-329, 95, 164}, {-325, -33, -19}, {-325, 95, 161},
    {-321, -40, -16}, {-321, 95, 156}, {-317, -45, -14}, {-317, 96, 151}, {-313, -48, -14}, {-313, 98, 145}, {-309, -51, -15}, {-309, 100, 140},
    {-305, -52, -16}, {-305, 103, 135}, {-301, -53, -18}, {-301, 107, 133}, {-297, -53, -20}, {-297, 106, 132}, {-293, -53, -23}, {-293, 105, 131},
    {-289, -52, -26}, {-289, 104, 130}, {-285, -51, -31}, {-285, 102, 129}, {-281, -49, -35}, {-281, 101, 128}, {-277, -46, -36}, {-277, 100, 127},
    {-273, -46, -37}, {-273, 99, 126}, {-269, -47, -38}, {-269, 98, 125}, {-265, -48, -39}, {-265, 97, 124}, {-261, -48, -39}, {-261, 96, 123},
    {-257, -49, -40}, {-257, 95, 122}, {-253, -50, -41}, {-253, 93, 121}, {-249, -51, -42}, {-249, 92, 121}, {-245, -52, -42}, {-245, 91, 120},
    {-241, -53, -43}, {-241, 90, 119}, {-237, -54, -44}, {-237, 89, 118}, {-233, -56, -45}, {-233, 88, 118}, {-229, -57, -46}, {-229, 87, 117},
    {-225, -58, -46}, {-225, 86, 116}, {-221, -59, -47}, {-221, 85, 115}, {-217, -60, -48}, {-217, 84, 114}, {-213, -62, -49}, {-213, 83, 113},
    {-209, -63, -49}, {-209, 81, 113}, {-205, -64, -50}, {-205, 80, 114}, {-201, -65, -50}, {-201, 79, 123}, {-197, -67, -50}, {-197, 55, 133},
    {-193, -82, -45}, {-193, 47, 140}, {-189, -89, -39}, {-189, 41, 145}, {-185, -94, -36}, {-185, 35, 149}, {-181, -98, -33}, {-181, 30, 153},
    {-177, -102, -32}, {-177, 25, 156}, {-173, -105, -31}, {-173, 21, 159}, {-169, -108, -29}, {-169, 17, 161}, {-165, -110, -29}, {-165, 14, 163},
    {-161, -112, -29}, {-161, 11, 165}, {-157, -115, -29}, {-157, 8, 166}, {-153, -117, -29}, {-153, 5, 167}, {-149, -118, -29}, {-149, 3, 167},
    {-145, -120, -29}, {-145, 0, 168}, {-141, -122, -29}, {-141, -2, 168}, {-137, -123, -29}, {-137, -4, 168}, {-133, -124, -30}, {-133, -5, 169},
    {-129, -124, -30}, {-129, -7, 169}, {-125, -119, -31}, {-125, -8, 169}, {-121, -116, -31}, {-121, -10, 168}, {-117, -115, -32}, {-117, -11, 168},
    {-113, -115, -32}, {-113, -12, 168}, {-109, -115, -33}, {-109, -14, 167}, {-105, -114, -33}, {-105, -14, 167}, {-101, -113, -34}, {-101, -15, 166},
    {-97, -115, -35}, {-97, -16, 165}, {-93, -117, -36}, {-93, -17, 164}, {-89, -116, -37}, {-89, -17, 163}, {-85, -118, -37}, {-85, -17, 162},
    {-81, -126, -39}, {-81, -18, 161}, {-77, -130, -40}, {-77, -18, 160}, {-73, -130, -41}, {-73, -19, 158}, {-69, -129, -43}, {-69, -19, 157},
    {-65, -129, -44}, {-65, -19, 155}, {-61, -128, -46}, {-61, -19, 153}, {-57, -127, -48}, {-57, -18, 151}, {-53, -126, -51}, {-53, -18, 149},
    {-49, -124, -53}, {-49, -18, 147}, {-45, -123, -55}, {-45, -17, 145}, {-41, -120, -58}, {-41, -16, 142}, {-37, -118, -61}, {-37, -15, 139},
    {-33, -115, -65}, {-33, -15, 136}, {-29, -112, -69}, {-29, -13, 132}, {-25, -110, -73}, {-25, -11, 129}, {-21, -109, -81}, {-21, -9, 125},
    {-17, -109, -88}, {-17, -7, 121}, {-13, -110, -90}, {-13, -5, 116}, {-9, -111, -91}, {-9, -3, 110}, {-5, -112, -92}, {-5, 0, 104},
    {-1, -113, -93}, {-1, 3, 97}, {3, -114, -94}, {3, 8, 91}, {7, -115, -94}, {7, 11, 81}, {11, -116, -95}, {11, 11, 68},
    {15, -116, -97}, {15, 11, 66}, {19, -117, -97}, {19, 11, 65}, {23, -118, -98}, {23, 10, 63}, {27, -119, -99}, {27, 10, 62},
    {31, -120, -100}, {31, 10, 61}, {35, -121, -101}, {35, 9, 59}, {39, -122, -102}, {39, 9, 58}, {43, -122, -103}, {43, 8, 57},
    {47, -123, -104}, {47, 8, 55}, {51, -124, -105}, {51, 7, 54}, {55, -125, -106}, {55, 6, 53}, {59, -126, -107}, {59, 5, 52},
    {63, -127, -108}, {63, 5, 50}, {67, -127, -109}, {67, 4, 49}, {71, -128, -109}, {71, 3, 48}, {75, -129, -110}, {75, 3, 47},
    {79, -130, -111}, {79, 2, 46}, {83, -131, -111}, {83, 1, 45}, {87, -132, -112}, {87, 0, 44}, {91, -133, -113}, {91, 0, 43},
    {95, -134, -113}, {95, -1, 43}, {99, -135, -114}, {99, -2, 42}, {103, -136, -114}, {103, -3, 41}, {107, -137, -115}, {107, -3, 40},
    {111, -137, -115}, {111, -4, 39}, {115, -139, -116}, {115, -5, 38}, {119, -140, -116}, {119, -6, 38}, {123, -141, -117}, {123, -7, 37},
    {127, -142, -117}, {127, -7, 36}, {131, -143, -118}, {131, -8, 35}, {135, -145, -118}, {135, -9, 35}, {139, -146, -119}, {139, -10, 34},
    {143, -146, -119}, {143, -10, 33}, {147, -145, -120}, {147, -12, 33}, {151, -142, -120}, {151, -13, 32}, {155, -139, -121}, {155, -13, 32},
    {159, -135, -122}, {159, -15, 31}, {163, -131, -123}, {163, -16, 30}, {167, -17, 30}, {171, -18, 29}, {175, -19, 28}, {179, -20, 28},
    {183, -21, 28}, {187, -22, 27}, {191, -23, 26}, {195, -24, 26}, {199, -26, 25}, {203, -27, 25}, {207, -28, 25}, {211, -30, 24},
    {215, -32, 24}, {219, -33, 23}, {223, -35, 23}, {227, -36, 23}, {231, -36, 22}, {235, -35, 22}, {239, -34, 21}, {243, -31, 21},
    {247, -26, 21}, {251, -19, 20}, {255, -9, 20}, {259, 1, 18}, {-376, 134, 155}, {-372, 126, 163}, {-368, 121, 168}, {-364, 116, 172},
    {-360, 111, 175}, {-356, 108, 177}, {-352, 106, 177}, {-348, 103, 177}, {-344, 102, 175}, {-340, 100, 174}, {-336, 99, 173}, {-332, 99, 171},
    {-328, 99, 169}, {-324, -21, -9}, {-324, 99, 166}, {-320, -28, -6}, {-320, 100, 163}, {-316, -32, -4}, {-316, 101, 157}, {-312, -35, -4},
    {-312, 103, 151}, {-308, -37, -4}, {-308, 107, 142}, {-304, -39, -5}, {-304, 111, 140}, {-300, -40, -6}, {-300, 112, 139}, {-296, -41, -7},
    {-296, 111, 138}, {-292, -41, -10}, {-292, 110, 137}, {-288, -41, -13}, {-288, 109, 135}, {-284, -40, -18}, {-284, 108, 135}, {-280, -37, -21},
    {-280, 107, 134}, {-276, -34, -22}, {-276, 106, 132}, {-272, -33, -23}, {-272, 105, 131}, {-268, -34, -24}, {-268, 103, 130}, {-264, -35, -25},
    {-264, 102, 129}, {-260, -36, -26}, {-260, 101, 128}, {-256, -37, -27}, {-256, 100, 127}, {-252, -38, -28}, {-252, 99, 126}, {-248, -39, -29},
    {-248, 98, 125}, {-244, -40, -29}, {-244, 97, 125}, {-240, -41, -30}, {-240, 96, 124}, {-236, -42, -32}, {-236, 95, 123}, {-232, -43, -33},
    {-232, 93, 122}, {-228, -44, -33}, {-228, 91, 122}, {-224, -45, -34}, {-224, 90, 121}, {-220, -47, -35}, {-220, 89, 120}, {-216, -48, -36},
    {-216, 87, 119}, {-212, -49, -37}, {-212, 86, 119}, {-208, -51, -38}, {-208, 84, 119}, {-204, -52, -39}, {-204, 82, 123}, {-200, -53, -40},
    {-200, 64, 134}, {-196, -56, -39}, {-196, 55, 142}, {-192, -66, -36}, {-192, 47, 147}, {-188, -72, -32}, {-188, 41, 152}, {-184, -77, -30},
    {-184, 37, 156}, {-180, -81, -28}, {-180, 33, 159}, {-176, -83, -27}, {-176, 29, 162}, {-172, -86, -26}, {-172, 25, 164}, {-168, -89, -25},
    {-168, 22, 166}, {-164, -92, -24}, {-164, 19, 168}, {-160, -94, -23}, {-160, 16, 169}, {-156, -96, -23}, {-156, 14, 170}, {-152, -97, -23},
    {-152, 11, 171}, {-148, -99, -23}, {-148, 9, 172}, {-144, -100, -23}, {-144, 7, 172}, {-140, -102, -23}, {-140, 5, 173}, {-136, -103, -24},
    {-136, 4, 173}, {-132, -104, -24}, {-132, 2, 173}, {-128, -105, -25}, {-128, 1, 172}, {-124, -105, -25}, {-124, -1, 172}, {-120, -101, -26},
    {-120, -2, 172}, {-116, -96, -27}, {-116, -4, 171}, {-112, -95, -27}, {-112, -5, 171}, {-108, -97, -28}, {-108, -6, 170}, {-104, -99, -29},
    {-104, -7, 169}, {-100, -97, -29}, {-100, -8, 169}, {-96, -98, -30}, {-96, -9, 168}, {-92, -101, -31}, {-92, -9, 166}, {-88, -100, -32},
    {-88, -10, 165}, {-84, -99, -33}, {-84, -10, 163}, {-80, -103, -34}, {-80, -11, 162}, {-76, -112, -35}, {-76, -11, 160}, {-72, -112, -36},
    {-72, -12, 159}, {-68, -112, -38}, {-68, -12, 157}, {-64, -112, -39}, {-64, -12, 155}, {-60, -112, -41}, {-60, -12, 153}, {-56, -111, -42},
    {-56, -12, 151}, {-52, -111, -44}, {-52, -11, 149}, {-48, -110, -45}, {-48, -11, 147}, {-44, -109, -48}, {-44, -10, 144}, {-40, -108, -50},
    {-40, -10, 142}, {-36, -106, -53}, {-36, -9, 139}, {-32, -104, -57}, {-32, -8, 136}, {-28, -101, -61}, {-28, -7, 133}, {-24, -98, -67},
    {-24, -6, 129}, {-20, -95, -73}, {-20, -5, 125}, {-16, -95, -80}, {-16, -3, 120}, {-12, -96, -81}, {-12, -1, 116}, {-8, -97, -81},
    {-8, 1, 111}, {-4, -97, -82}, {-4, 5, 105}, {0, -98, -83}, {0, 9, 98}, {4, -99, -84}, {4, 14, 90}, {8, -100, -85},
    {8, 14, 71}, {12, -101, -85}, {12, 14, 68}, {16, -102, -86}, {16, 14, 67}, {20, -104, -87}, {20, 14, 65}, {24, -105, -88},
    {24, 14, 64}, {28, -106, -89}, {28, 14, 63}, {32, -107, -91}, {32, 13, 62}, {36, -108, -92}, {36, 13, 61}, {40, -109, -93},
    {40, 13, 60}, {44, -110, -94}, {44, 12, 59}, {48, -111, -95}, {48, 12, 58}, {52, -113, -96}, {52, 11, 56}, {56, -114, -97},
    {56, 11, 55}, {60, -115, -98}, {60, 10, 54}, {64, -116, -99}, {64, 10, 53}, {68, -117, -100}, {68, 9, 52}, {72, -118, -101},
    {72, 8, 51}, {76, -119, -102}, {76, 8, 50}, {80, -120, -102}, {80, 8, 49}, {84, -121, -104}, {84, 7, 48}, {88, -122, -104},
    {88, 6, 48}, {92, -123, -105}, {92, 5, 47}, {96, -124, -106}, {96, 5, 46}, {100, -125, -107}, {100, 4, 45}, {104, -126, -108},
    {104, 3, 44}, {108, -127, -108}, {108, 2, 43}, {112, -128, -109}, {112, 1, 43}, {116, -129, -109}, {116, 0, 42}, {120, -130, -110},
    {120, -1, 41}, {124, -131, -111}, {124, -2, 39}, {128, -133, -112}, {128, -3, 39}, {132, -134, -112}, {132, -4, 38}, {136, -136, -112},
    {136, -4, 37}, {140, -137, -113}, {140, -5, 36}, {144, -137, -114}, {144, -7, 35}, {148, -136, -114}, {148, -8, 34}, {152, -134, -114},
    {152, -9, 33}, {156, -131, -115}, {156, -10, 32}, {160, -127, -115}, {160, -12, 32}, {164, -123, -116}, {164, -13, 31}, {168, -14, 30},
    {172, -16, 29}, {176, -17, 29}, {180, -19, 28}, {184, -20, 28}, {188, -21, 27}, {192, -23, 27}, {196, -25, 26}, {200, -27, 25},
    {204, -28, 25}, {208, -29, 24}, {212, -31, 24}, {216, -33, 23}, {220, -34, 23}, {224, -35, 22}, {228, -35, 22}, {232, -35, 22},
    {236, -35, 21}, {240, -31, 21}, {244, -24, 21}, {248, -18, 21}, {252, -11, 21}, {256, -4, 20}, {260, 4, 17}, {-376, 141, 159},
    {-372, 128, 166}, {-368, 121, 172}, {-364, 116, 175}, {-360, 112, 177}, {-356, 109, 177}, {-352, 106, 177}, {-348, 104, 177}, {-344, 102, 176},
    {-340, 101, 175}, {-336, 101, 174}, {-332, 101, 172}, {-328, 101, 169}, {-324, -21, -7}, {-324, 102, 166}, {-320, -26, -4}, {-320, 103, 162},
    {-316, -31, -3}, {-316, 105, 157}, {-312, -34, -2}, {-312, 107, 151}, {-308, -36, -3}, {-308, 110, 145}, {-304, -37, -3}, {-304, 113, 141},
    {-300, -38, -5}, {-300, 113, 140}, {-296, -39, -8}, {-296, 112, 138}, {-292, -39, -10}, {-292, 111, 137}, {-288, -38, -14}, {-288, 110, 136},
    {-284, -37, -18}, {-284, 109, 135}, {-280, -35, -20}, {-280, 108, 134}, {-276, -33, -21}, {-276, 107, 133}, {-272, -31, -22}, {-272, 106, 131},
    {-268, -32, -23}, {-268, 105, 131}, {-264, -33, -24}, {-264, 104, 129}, {-260, -34, -25}, {-260, 103, 128}, {-256, -34, -26}, {-256, 101, 127},
    {-252, -36, -27}, {-252, 100, 126}, {-248, -37, -28}, {-248, 99, 126}, {-244, -38, -29}, {-244, 98, 125}, {-240, -39, -30}, {-240, 96, 124},
    {-236, -40, -31}, {-236, 95, 123}, {-232, -41, -32}, {-232, 93, 123}, {-228, -42, -33}, {-228, 92, 122}, {-224, -43, -34}, {-224, 91, 122},
    {-220, -44, -35}, {-220, 90, 121}, {-216, -45, -36}, {-216, 88, 120}, {-212, -47, -37}, {-212, 86, 120}, {-208, -48, -38}, {-208, 85, 119},
    {-204, -49, -39}, {-204, 83, 119}, {-200, -50, -39}, {-200, 63, 125}, {-196, -54, -40}, {-196, 53, 138}, {-192, -64, -36}, {-192, 46, 146},
    {-188, -71, -32}, {-188, 40, 152}, {-184, -75, -29}, {-184, 36, 156}, {-180, -79, -27}, {-180, 31, 160}, {-176, -82, -26}, {-176, 27, 163},
    {-172, -84, -25}, {-172, 24, 164}, {-168, -87, -25}, {-168, 21, 166}, {-164, -89, -24}, {-164, 18, 168}, {-160, -91, -24}, {-160, 15, 169},
    {-156, -93, -24}, {-156, 12, 171}, {-152, -95, -24}, {-152, 10, 171}, {-148, -96, -24}, {-148, 8, 172}, {-144, -98, -24}, {-144, 6, 172},
    {-140, -99, -25}, {-140, 4, 173}, {-136, -101, -25}, {-136, 2, 173}, {-132, -102, -25}, {-132, 1, 172}, {-128, -102, -26}, {-128, 0, 172},
    {-124, -100, -27}, {-124, -2, 172}, {-120, -95, -28}, {-120, -3, 171}, {-116, -91, -29}, {-116, -4, 171}, {-112, -91, -29}, {-112, -5, 171},
    {-108, -94, -30}, {-108, -6, 170}, {-104, -94, -30}, {-104, -7, 169}, {-100, -92, -31}, {-100, -8, 168}, {-96, -92, -32}, {-96, -9, 167},
    {-92, -95, -32}, {-92, -10, 166}, {-88, -96, -33}, {-88, -11, 165}, {-84, -95, -34}, {-84, -12, 163}, {-80, -97, -35}, {-80, -12, 162},
    {-76, -109, -36}, {-76, -13, 160}, {-72, -110, -38}, {-72, -13, 159}, {-68, -110, -39}, {-68, -14, 157}, {-64, -110, -40}, {-64, -14, 155},
    {-60, -110, -42}, {-60, -15, 153}, {-56, -109, -44}, {-56, -15, 151}, {-52, -109, -45}, {-52, -14, 149}, {-48, -109, -47}, {-48, -14, 147},
    {-44, -108, -49}, {-44, -13, 144}, {-40, -107, -52}, {-40, -13, 141}, {-36, -105, -55}, {-36, -12, 139}, {-32, -104, -58}, {-32, -11, 135},
    {-28, -102, -63}, {-28, -10, 132}, {-24, -99, -67}, {-24, -9, 129}, {-20, -97, -72}, {-20, -7, 125}, {-16, -95, -79}, {-16, -6, 121},
    {-12, -96, -82}, {-12, -4, 116}, {-8, -96, -83}, {-8, -1, 111}, {-4, -97, -84}, {-4, 3, 105}, {0, -98, -85}, {0, 7, 98},
    {4, -99, -85}, {4, 11, 91}, {8, -100, -86}, {8, 12, 81}, {12, -100, -87}, {12, 12, 69}, {16, -101, -88}, {16, 12, 67},
    {20, -102, -88}, {20, 12, 65}, {24, -103, -89}, {24, 11, 64}, {28, -103, -90}, {28, 10, 63}, {32, -104, -91}, {32, 10, 62},
    {36, -105, -92}, {36, 9, 60}, {40, -106, -93}, {40, 9, 59}, {44, -107, -94}, {44, 8, 58}, {48, -108, -95}, {48, 8, 56},
    {52, -109, -96}, {52, 7, 55}, {56, -110, -97}, {56, 7, 54}, {60, -111, -98}, {60, 6, 53}, {64, -112, -98}, {64, 6, 52},
    {68, -113, -99}, {68, 6, 50}, {72, -114, -100}, {72, 5, 50}, {76, -115, -101}, {76, 5, 48}, {80, -116, -102}, {80, 4, 48},
    {84, -117, -103}, {84, 3, 46}, {88, -118, -104}, {88, 2, 46}, {92, -119, -105}, {92, 1, 45}, {96, -120, -105}, {96, 1, 44},
    {100, -121, -106}, {100, 0, 43}, {104, -122, -107}, {104, -1, 41}, {108, -123, -108}, {108, -2, 40}, {112, -124, -109}, {112, -3, 39},
    {116, -125, -109}, {116, -4, 38}, {120, -127, -110}, {120, -4, 37}, {124, -128, -111}, {124, -5, 36}, {128, -129, -112}, {128, -6, 35},
    {132, -131, -112}, {132, -7, 34}, {136, -133, -113}, {136, -8, 33}, {140, -134, -114}, {140, -9, 32}, {144, -135, -115}, {144, -10, 31},
    {148, -135, -115}, {148, -11, 30}, {152, -134, -116}, {152, -12, 30}, {156, -131, -116}, {156, -13, 29}, {160, -128, -117}, {160, -14, 28},
    {164, -125, -118}, {164, -15, 27}, {168, -16, 27}, {172, -17, 26}, {176, -18, 26}, {180, -19, 25}, {184, -21, 24}, {188, -22, 24},
    {192, -24, 23}, {196, -25, 23}, {200, -26, 23}, {204, -28, 22}, {208, -29, 22}, {212, -31, 22}, {216, -32, 21}, {220, -34, 21},
    {224, -35, 21}, {228, -36, 20}, {232, -36, 20}, {236, -36, 20}, {240, -33, 20}, {244, -29, 19}, {248, -23, 19}, {252, -16, 18},
    {256, -9, 16}, {260, 0, 12}, {-373, 136, 153}, {-369, 125, 163}, {-365, 119, 167}, {-361, 114, 171}, {-357, 110, 173}, {-353, 107, 174},
    {-349, 104, 175}, {-345, 102, 175}, {-341, 100, 174}, {-337, 99, 173}, {-333, 99, 171}, {-329, 99, 169}, {-325, 99, 167}, {-321, -16, -2},
    {-321, 100, 164}, {-317, -21, 0}, {-317, 102, 161}, {-313, -24, 1}, {-313, 104, 156}, {-309, -28, 1}, {-309, 107, 149}, {-305, -30, 0},
    {-305, 112, 141}, {-301, -32, -1}, {-301, 112, 139}, {-297, -33, -3}, {-297, 111, 138}, {-293, -33, -5}, {-293, 110, 137}, {-289, -33, -7},
    {-289, 110, 136}, {-285, -33, -10}, {-285, 109, 135}, {-281, -31, -13}, {-281, 108, 133}, {-277, -28, -15}, {-277, 107, 133}, {-273, -25, -16},
    {-273, 106, 132}, {-269, -26, -17}, {-269, 105, 131}, {-265, -26, -18}, {-265, 104, 130}, {-261, -27, -19}, {-261, 103, 129}, {-257, -28, -20},
    {-257, 101, 128}, {-253, -29, -21}, {-253, 100, 127}, {-249, -30, -22}, {-249, 99, 127}, {-245, -31, -23}, {-245, 98, 126}, {-241, -32, -25},
    {-241, 96, 125}, {-237, -34, -26}, {-237, 95, 124}, {-233, -35, -26}, {-233, 93, 123}, {-229, -36, -28}, {-229, 92, 122}, {-225, -37, -29},
    {-225, 90, 121}, {-221, -38, -30}, {-221, 89, 120}, {-217, -39, -31}, {-217, 88, 119}, {-213, -40, -32}, {-213, 86, 118}, {-209, -41, -34},
    {-209, 84, 117}, {-205, -43, -35}, {-205, 82, 117}, {-201, -44, -36}, {-201, 79, 127}, {-197, -45, -36}, {-197, 56, 135}, {-193, -49, -35},
    {-193, 47, 141}, {-189, -61, -31}, {-189, 41, 146}, {-185, -66, -27}, {-185, 36, 149}, {-181, -70, -25}, {-181, 32, 153}, {-177, -73, -24},
    {-177, 28, 155}, {-173, -76, -23}, {-173, 24, 157}, {-169, -78, -22}, {-169, 21, 160}, {-165, -80, -22}, {-165, 18, 162}, {-161, -82, -22},
    {-161, 15, 163}, {-157, -84, -22}, {-157, 13, 165}, {-153, -86, -22}, {-153, 11, 166}, {-149, -87, -23}, {-149, 9, 167}, {-145, -89, -23},
    {-145, 7, 168}, {-141, -90, -23}, {-141, 6, 168}, {-137, -91, -24}, {-137, 4, 168}, {-133, -93, -24}, {-133, 2, 168}, {-129, -94, -25},
    {-129, 0, 168}, {-125, -94, -25}, {-125, -1, 168}, {-121, -94, -26}, {-121, -2, 167}, {-117, -88, -27}, {-117, -4, 167}, {-113, -85, -27},
    {-113, -5, 167}, {-109, -83, -28}, {-109, -7, 166}, {-105, -84, -29}, {-105, -8, 166}, {-101, -85, -30}, {-101, -9, 165}, {-97, -85, -31},
    {-97, -10, 164}, {-93, -85, -32}, {-93, -11, 163}, {-89, -86, -33}, {-89, -12, 162}, {-85, -88, -34}, {-85, -12, 160}, {-81, -88, -35},
    {-81, -13, 159}, {-77, -89, -36}, {-77, -13, 157}, {-73, -94, -38}, {-73, -13, 156}, {-69, -102, -39}, {-69, -13, 154}, {-65, -103, -40},
    {-65, -13, 153}, {-61, -103, -42}, {-61, -13, 151}, {-57, -103, -44}, {-57, -13, 149}, {-53, -103, -45}, {-53, -13, 148}, {-49, -103, -47},
    {-49, -13, 146}, {-45, -103, -49}, {-45, -13, 143}, {-41, -102, -50}, {-41, -13, 141}, {-37, -100, -53}, {-37, -12, 138}, {-33, -99, -56},
    {-33, -11, 136}, {-29, -96, -59}, {-29, -10, 133}, {-25, -94, -63}, {-25, -9, 129}, {-21, -91, -67}, {-21, -7, 125}, {-17, -89, -73},
    {-17, -6, 121}, {-13, -89, -75}, {-13, -3, 117}, {-9, -90, -77}, {-9, -1, 112}, {-5, -91, -78}, {-5, 2, 107}, {-1, -92, -79},
    {-1, 5, 101}, {3, -93, -81}, {3, 10, 95}, {7, -94, -81}, {7, 12, 85}, {11, -95, -82}, {11, 12, 74}, {15, -95, -83},
    {15, 12, 63}, {19, -96, -84}, {19, 12, 61}, {23, -97, -85}, {23, 11, 60}, {27, -99, -86}, {27, 11, 59}, {31, -99, -87},
    {31, 11, 58}, {35, -100, -88}, {35, 10, 57}, {39, -101, -89}, {39, 9, 55}, {43, -102, -90}, {43, 9, 54}, {47, -103, -91},
    {47, 8, 53}, {51, -103, -92}, {51, 8, 52}, {55, -104, -93}, {55, 7, 51}, {59, -105, -94}, {59, 7, 50}, {63, -106, -95},
    {63, 6, 49}, {67, -107, -96}, {67, 5, 48}, {71, -108, -97}, {71, 5, 47}, {75, -109, -98}, {75, 4, 46}, {79, -110, -99},
    {79, 3, 45}, {83, -111, -100}, {83, 2, 44}, {87, -112, -101}, {87, 2, 43}, {91, -113, -102}, {91, 1, 42}, {95, -114, -103},
    {95, 0, 41}, {99, -115, -104}, {99, -1, 40}, {103, -116, -105}, {103, -1, 39}, {107, -118, -106}, {107, -2, 39}, {111, -119, -107},
    {111, -3, 38}, {115, -120, -107}, {115, -4, 37}, {119, -121, -108}, {119, -5, 36}, {123, -122, -108}, {123, -6, 35}, {127, -123, -109},
    {127, -6, 35}, {131, -125, -110}, {131, -8, 34}, {135, -127, -110}, {135, -8, 33}, {139, -129, -111}, {139, -9, 32}, {143, -130, -111},
    {143, -10, 31}, {147, -130, -112}, {147, -11, 30}, {151, -128, -112}, {151, -12, 30}, {155, -126, -112}, {155, -13, 29}, {159, -124, -113},
    {159, -15, 28}, {163, -122, -115}, {163, -16, 27}, {167, -17, 27}, {171, -18, 26}, {175, -20, 25}, {179, -21, 24}, {183, -22, 23},
    {187, -24, 22}, {191, -25, 21}, {195, -27, 21}, {199, -28, 20}, {203, -30, 20}, {207, -32, 19}, {211, -34, 19}, {215, -36, 18},
    {219, -38, 18}, {223, -39, 18}, {227, -39, 17}, {231, -39, 17}, {235, -37, 17}, {239, -33, 16}, {243, -28, 16}, {247, -23, 15},
    {251, -17, 14}, {255, -11, 13}, {259, -1, 9},
};
static constexpr uint16_t TombHoleFirst[] = {0, 127, 288, 455, 790, 1113, 1421, 1721, 2013, 2297, 2580, 2863, 3146, 3427};
static constexpr int LIP_TOP = 461;
static constexpr int16_t LIP[][2] = {
    {164, 166}, {163, 164}, {162, 163}, {161, 162}, {161, 162}, {161, 162}, {161, 162}, {123, 162}, {113, 162}, {107, 161}, {105, 157}, {104, 148},
    {105, 144}, {107, 146}, {107, 147}, {103, 146}, {97, 142}, {92, 136}, {88, 129}, {85, 123}, {83, 120}, {81, 117}, {79, 115}, {77, 113},
    {75, 111}, {73, 109}, {72, 108}, {70, 106}, {69, 104}, {68, 103}, {67, 102}, {66, 101}, {66, 102}, {67, 103}, {69, 107}, {72, 114},
    {76, 123}, {82, 129}, {90, 134}, {97, 136}, {101, 138}, {103, 139}, {104, 139}, {103, 139}, {102, 138}, {101, 137}, {99, 135}, {96, 133},
    {93, 130}, {89, 127}, {85, 124}, {77, 120}, {61, 115}, {36, 110}, {24, 102}, {16, 92}, {11, 75}, {8, 51}, {5, 43}, {2, 39},
    {1, 36}, {-2, 34}, {-3, 33}, {-6, 31}, {-8, 29}, {-9, 27}, {-12, 25}, {-13, 23}, {-15, 21}, {-17, 19}, {-19, 17}, {-20, 16},
    {-22, 14}, {-23, 13}, {-25, 11}, {-26, 10}, {-27, 8}, {-29, 7}, {-30, 6}, {-32, 4}, {-33, 3}, {-35, 1}, {-36, -1}, {-39, -2},
    {-42, -4}, {-46, -8}, {-50, -11}, {-52, -15}, {-54, -17}, {-54, -18}, {-53, -15}, {-50, -4}, {-46, 5}, {-40, 4}, {-32, 3}, {-21, 5},
    {1, 2}, {-3, -2}, {-7, -5}, {-9, -8}, {-11, -10}, {-14, -13}, {-17, -15}, {-19, -18}, {-23, -21}, {-26, -24}, {-29, -28}, {-33, -32},
    {-36, -35}, {-40, -38}, {-43, -41}, {-46, -44}, {-48, -47}, {-51, -49}, {-53, -52}, {-57, -55},
};
static constexpr float SPIRAL_AT[][2] = {{118.9f, 267.0f}, {117.8f, 264.5f}, {118.2f, 260.6f}, {119.4f, 262.5f}, {124.5f, 255.6f}, {126.9f, 247.4f}, {133.3f, 246.9f}, {142.6f, 246.0f}, {156.8f, 250.7f}, {171.5f, 259.4f}, {192.6f, 265.7f}, {206.0f, 271.9f}, {211.5f, 282.9f}, {211.5f, 285.0f}, {211.6f, 290.6f}, {211.1f, 289.4f}, {207.5f, 289.9f}, {204.0f, 288.9f}, {201.2f, 289.8f}, {184.7f, 291.8f}, {167.6f, 292.3f}, {151.0f, 288.4f}, {130.5f, 278.4f}, {120.6f, 276.7f}};
static constexpr int LaserBand = 10;
static constexpr int16_t LaserSpans[][3] = {
    {-524, -2, 1}, {-514, -2, 1}, {-504, -1, 2}, {-494, 0, 3}, {-484, 0, 4}, {-474, 0, 4}, {-464, 0, 5}, {-454, 1, 6},
    {-444, 0, 6}, {-434, 1, 6}, {-424, 1, 5}, {-414, 1, 4}, {-404, 1, 4}, {-394, 1, 4}, {-384, 0, 3}, {-374, 0, 2},
    {-536, -7, -5}, {-526, -7, -5}, {-516, -7, -5}, {-506, -8, -4}, {-496, -8, -3}, {-486, -8, -2}, {-476, -8, -2}, {-466, -8, -1},
    {-456, -8, -1}, {-446, -7, 0}, {-436, -7, 0}, {-426, -6, 1}, {-416, -6, 2}, {-406, -5, 3}, {-396, -4, 4}, {-386, -3, 5},
    {-376, -2, 6}, {-366, -1, 7}, {-356, 0, 8}, {-346, 0, 9}, {-336, 1, 9}, {-326, 1, 10}, {-316, 2, 10}, {-306, 2, 10},
    {-296, 2, 11}, {-286, 2, 10}, {-276, 2, 10}, {-266, 2, 10}, {-256, 2, 9}, {-246, 2, 9}, {-236, 2, 9}, {-226, 1, 9},
    {-216, 1, 8}, {-206, 1, 8}, {-196, 1, 8}, {-186, 0, 7}, {-176, 0, 5}, {-166, 0, 3}, {-536, -10, -8}, {-526, -11, -9},
    {-516, -12, -9}, {-506, -13, -9}, {-496, -13, -9}, {-486, -14, -8}, {-476, -14, -9}, {-466, -14, -9}, {-456, -15, -9}, {-446, -15, -8},
    {-436, -15, -8}, {-426, -15, -7}, {-416, -15, -7}, {-406, -15, -7}, {-396, -15, -6}, {-386, -15, -6}, {-376, -14, -5}, {-366, -14, -5},
    {-356, -13, -4}, {-346, -12, -3}, {-336, -11, -2}, {-326, -11, -1}, {-316, -10, 0}, {-306, -9, 1}, {-296, -8, 2}, {-286, -7, 3},
    {-276, -6, 4}, {-266, -5, 5}, {-256, -5, 6}, {-246, -4, 6}, {-236, -4, 7}, {-226, -3, 7}, {-216, -3, 7}, {-206, -2, 8},
    {-196, -2, 8}, {-186, -1, 8}, {-176, -1, 9}, {-166, -1, 9}, {-156, 0, 9}, {-146, 0, 9}, {-136, 0, 9}, {-126, 0, 9},
    {-116, -1, 9}, {-106, -1, 8}, {-96, -2, 8}, {-86, -2, 7}, {-76, -2, 7}, {-66, -2, 6}, {-56, -3, 5}, {-46, -3, 5},
    {-36, -3, 4}, {-26, -3, 3}, {-16, -3, 3}, {-6, -4, 2}, {4, -4, 1}, {14, -4, 0}, {24, -5, -1}, {34, -5, -3},
    {-554, -9, -6}, {-544, -11, -7}, {-534, -12, -7}, {-524, -13, -8}, {-514, -14, -9}, {-504, -15, -9}, {-494, -16, -10}, {-484, -17, -11},
    {-474, -18, -11}, {-464, -19, -11}, {-454, -19, -10}, {-444, -20, -9}, {-434, -21, -9}, {-424, -22, -8}, {-414, -22, -8}, {-404, -22, -8},
    {-394, -22, -8}, {-384, -22, -8}, {-374, -21, -8}, {-364, -21, -8}, {-354, -20, -7}, {-344, -20, -6}, {-334, -20, -5}, {-324, -19, -4},
    {-314, -19, -3}, {-304, -18, -1}, {-294, -18, -1}, {-284, -17, 0}, {-274, -16, 1}, {-264, -15, 1}, {-254, -14, 2}, {-244, -13, 3},
    {-234, -12, 4}, {-224, -11, 5}, {-214, -10, 6}, {-204, -9, 7}, {-194, -7, 7}, {-184, -6, 8}, {-174, -6, 8}, {-164, -5, 9},
    {-154, -4, 9}, {-144, -3, 9}, {-134, -2, 10}, {-124, -2, 10}, {-114, -1, 11}, {-104, -1, 12}, {-94, -1, 13}, {-84, -1, 14},
    {-74, 0, 14}, {-64, 0, 15}, {-54, 0, 15}, {-44, 0, 15}, {-34, 1, 16}, {-24, 2, 16}, {-14, 2, 16}, {-4, 3, 16},
    {6, 3, 16}, {16, 4, 16}, {26, 4, 16}, {36, 3, 16}, {46, 3, 16}, {56, 3, 15}, {66, 3, 15}, {76, 3, 15},
    {86, 3, 14}, {96, 3, 14}, {106, 3, 14}, {116, 3, 14}, {126, 3, 13}, {136, 3, 12}, {146, 2, 11}, {156, 2, 10},
    {166, 2, 10}, {176, 2, 9}, {186, 2, 8}, {196, 1, 8}, {206, 1, 7}, {216, 1, 6}, {226, 0, 4}, {236, 0, 2},
    {-528, -8, -5}, {-518, -8, -5}, {-508, -9, -5}, {-498, -10, -5}, {-488, -11, -4}, {-478, -12, -3}, {-468, -13, -3}, {-458, -14, -3},
    {-448, -15, -3}, {-438, -16, -3}, {-428, -17, -3}, {-418, -18, -3}, {-408, -19, -3}, {-398, -21, -4}, {-388, -22, -4}, {-378, -23, -5},
    {-368, -24, -5}, {-358, -25, -6}, {-348, -26, -6}, {-338, -27, -7}, {-328, -27, -8}, {-318, -28, -8}, {-308, -29, -9}, {-298, -29, -10},
    {-288, -29, -11}, {-278, -29, -11}, {-268, -29, -12}, {-258, -29, -12}, {-248, -29, -12}, {-238, -29, -12}, {-228, -29, -11}, {-218, -29, -11},
    {-208, -29, -11}, {-198, -28, -11}, {-188, -27, -10}, {-178, -27, -10}, {-168, -26, -10}, {-158, -26, -9}, {-148, -25, -9}, {-138, -25, -8},
    {-128, -24, -7}, {-118, -23, -6}, {-108, -22, -5}, {-98, -21, -4}, {-88, -20, -3}, {-78, -19, -2}, {-68, -18, -1}, {-58, -17, 0},
    {-48, -16, 1}, {-38, -15, 2}, {-28, -15, 3}, {-18, -14, 4}, {-8, -13, 4}, {2, -12, 5}, {12, -12, 6}, {22, -10, 7},
    {32, -9, 7}, {42, -8, 8}, {52, -6, 9}, {62, -5, 10}, {72, -4, 11}, {82, -3, 11}, {92, -3, 12}, {102, -2, 13},
    {112, -1, 14}, {122, -1, 15}, {132, 0, 15}, {142, 0, 16}, {152, 1, 16}, {162, 1, 16}, {172, 2, 17}, {182, 2, 17},
    {192, 3, 18}, {202, 3, 19}, {212, 4, 19}, {222, 5, 19}, {232, 5, 20}, {242, 6, 20}, {252, 6, 20}, {262, 7, 20},
    {272, 7, 20}, {282, 7, 19}, {292, 7, 19}, {302, 7, 19}, {312, 7, 18}, {322, 7, 18}, {332, 7, 17}, {342, 7, 17},
    {352, 7, 16}, {362, 6, 15}, {372, 7, 14}, {382, 7, 13}, {392, 6, 11}, {402, 5, 8}, {-512, -5, -3}, {-502, -5, -2},
    {-492, -5, -2}, {-482, -5, -1}, {-472, -6, -1}, {-462, -7, 0}, {-452, -7, 0}, {-442, -8, 1}, {-432, -9, 1}, {-422, -9, 1},
    {-412, -9, 1}, {-402, -10, 1}, {-392, -10, 1}, {-382, -11, 1}, {-372, -12, 1}, {-362, -13, 0}, {-352, -14, 0}, {-342, -16, -1},
    {-332, -17, -1}, {-322, -18, -2}, {-312, -19, -3}, {-302, -20, -3}, {-292, -21, -4}, {-282, -23, -5}, {-272, -24, -6}, {-262, -25, -7},
    {-252, -26, -8}, {-242, -27, -9}, {-232, -28, -10}, {-222, -28, -11}, {-212, -29, -12}, {-202, -30, -13}, {-192, -31, -13}, {-182, -31, -14},
    {-172, -31, -14}, {-162, -31, -15}, {-152, -31, -15}, {-142, -31, -15}, {-132, -31, -14}, {-122, -31, -14}, {-112, -30, -14}, {-102, -30, -14},
    {-92, -29, -13}, {-82, -29, -13}, {-72, -28, -13}, {-62, -27, -12}, {-52, -27, -11}, {-42, -26, -10}, {-32, -26, -9}, {-22, -25, -8},
    {-12, -24, -7}, {-2, -24, -6}, {8, -23, -5}, {18, -22, -4}, {28, -21, -3}, {38, -20, -2}, {48, -18, -2}, {58, -17, -1},
    {68, -16, 0}, {78, -16, 1}, {88, -15, 1}, {98, -14, 2}, {108, -13, 3}, {118, -12, 4}, {128, -12, 5}, {138, -11, 6},
    {148, -10, 7}, {158, -9, 8}, {168, -8, 10}, {178, -7, 11}, {188, -6, 11}, {198, -5, 12}, {208, -4, 13}, {218, -3, 13},
    {228, -1, 14}, {238, 0, 15}, {248, 1, 15}, {258, 2, 16}, {268, 3, 16}, {278, 3, 17}, {288, 4, 18}, {298, 4, 18},
    {308, 4, 19}, {318, 4, 20}, {328, 5, 20}, {338, 5, 21}, {348, 5, 21}, {358, 5, 22}, {368, 5, 22}, {378, 5, 21},
    {388, 4, 21}, {398, 5, 20}, {408, 5, 19}, {418, 5, 19}, {428, 5, 18}, {438, 4, 18}, {448, 4, 17}, {458, 4, 16},
    {468, 3, 15}, {478, 3, 14}, {488, 2, 13}, {498, 2, 11}, {508, 0, 10}, {518, -2, 8}, {528, -4, 6}, {538, -5, 4},
    {548, -7, 3}, {558, -9, 0}, {568, -9, -2}, {-557, -6, -2}, {-547, -6, 0}, {-537, -6, 1}, {-527, -6, 3}, {-517, -6, 4},
    {-507, -6, 5}, {-497, -5, 7}, {-487, -6, 8}, {-477, -6, 9}, {-467, -7, 10}, {-457, -7, 10}, {-447, -8, 10}, {-437, -9, 11},
    {-427, -9, 12}, {-417, -10, 12}, {-407, -11, 12}, {-397, -11, 12}, {-387, -12, 12}, {-377, -12, 11}, {-367, -12, 11}, {-357, -13, 11},
    {-347, -14, 10}, {-337, -15, 10}, {-327, -16, 9}, {-317, -17, 9}, {-307, -18, 8}, {-297, -19, 8}, {-287, -20, 8}, {-277, -21, 7},
    {-267, -22, 6}, {-257, -24, 5}, {-247, -25, 4}, {-237, -26, 3}, {-227, -27, 1}, {-217, -28, 0}, {-207, -29, -2}, {-197, -30, -2},
    {-187, -31, -3}, {-177, -32, -4}, {-167, -33, -5}, {-157, -34, -5}, {-147, -34, -6}, {-137, -35, -7}, {-127, -35, -8}, {-117, -36, -9},
    {-107, -36, -9}, {-97, -36, -9}, {-87, -36, -9}, {-77, -36, -9}, {-67, -35, -10}, {-57, -35, -9}, {-47, -35, -9}, {-37, -35, -9},
    {-27, -36, -9}, {-17, -36, -8}, {-7, -36, -8}, {3, -36, -8}, {13, -36, -7}, {23, -36, -7}, {33, -36, -7}, {43, -36, -6},
    {53, -35, -6}, {63, -34, -5}, {73, -33, -5}, {83, -32, -5}, {93, -31, -4}, {103, -30, -4}, {113, -29, -3}, {123, -29, -3},
    {133, -28, -2}, {143, -27, -1}, {153, -27, 0}, {163, -26, 1}, {173, -25, 1}, {183, -25, 2}, {193, -25, 3}, {203, -24, 4},
    {213, -23, 5}, {223, -22, 6}, {233, -22, 6}, {243, -21, 7}, {253, -20, 8}, {263, -19, 10}, {273, -17, 10}, {283, -16, 12},
    {293, -15, 13}, {303, -14, 13}, {313, -13, 14}, {323, -12, 15}, {333, -11, 16}, {343, -10, 17}, {353, -10, 18}, {363, -9, 18},
    {373, -9, 19}, {383, -9, 19}, {393, -9, 20}, {403, -8, 20}, {413, -8, 21}, {423, -7, 21}, {433, -7, 21}, {443, -7, 21},
    {453, -7, 22}, {463, -6, 22}, {473, -6, 22}, {483, -5, 22}, {493, -6, 22}, {503, -6, 22}, {513, -6, 22}, {523, -6, 21},
    {533, -6, 21}, {543, -6, 20}, {553, -8, 18}, {563, -9, 17}, {-558, -8, -5}, {-548, -10, -5}, {-538, -11, -5}, {-528, -12, -4},
    {-518, -12, -3}, {-508, -13, -2}, {-498, -13, -2}, {-488, -13, -1}, {-478, -13, 0}, {-468, -13, 1}, {-458, -13, 2}, {-448, -13, 3},
    {-438, -13, 5}, {-428, -13, 6}, {-418, -13, 8}, {-408, -13, 9}, {-398, -13, 10}, {-388, -12, 11}, {-378, -12, 12}, {-368, -11, 13},
    {-358, -10, 14}, {-348, -10, 15}, {-338, -10, 16}, {-328, -9, 16}, {-318, -9, 17}, {-308, -9, 18}, {-298, -8, 19}, {-288, -8, 19},
    {-278, -8, 19}, {-268, -8, 19}, {-258, -8, 18}, {-248, -9, 19}, {-238, -9, 19}, {-228, -10, 18}, {-218, -10, 18}, {-208, -10, 18},
    {-198, -11, 17}, {-188, -12, 17}, {-178, -13, 15}, {-168, -13, 15}, {-158, -14, 14}, {-148, -14, 13}, {-138, -15, 12}, {-128, -16, 10},
    {-118, -17, 9}, {-108, -18, 8}, {-98, -19, 7}, {-88, -20, 6}, {-78, -21, 5}, {-68, -22, 4}, {-58, -23, 3}, {-48, -24, 2},
    {-38, -25, 1}, {-28, -26, 1}, {-18, -27, 0}, {-8, -28, -1}, {2, -28, -1}, {12, -29, -2}, {22, -30, -3}, {32, -31, -3},
    {42, -31, -4}, {52, -32, -5}, {62, -32, -5}, {72, -32, -5}, {82, -32, -6}, {92, -32, -6}, {102, -33, -6}, {112, -33, -6},
    {122, -34, -6}, {132, -34, -6}, {142, -34, -6}, {152, -34, -6}, {162, -34, -6}, {172, -34, -6}, {182, -34, -6}, {192, -34, -6},
    {202, -33, -6}, {212, -33, -6}, {222, -32, -6}, {232, -32, -5}, {242, -31, -5}, {252, -31, -5}, {262, -31, -4}, {272, -30, -4},
    {282, -30, -3}, {292, -29, -3}, {302, -29, -2}, {312, -28, -1}, {322, -27, -1}, {332, -26, 0}, {342, -25, 1}, {352, -24, 2},
    {362, -23, 3}, {372, -22, 4}, {382, -21, 5}, {392, -20, 6}, {402, -19, 7}, {412, -18, 8}, {422, -17, 9}, {432, -16, 11},
    {442, -15, 12}, {452, -14, 13}, {462, -13, 14}, {472, -12, 15}, {482, -11, 16}, {492, -10, 17}, {502, -10, 18}, {512, -10, 19},
    {522, -11, 19}, {532, -11, 19}, {542, -12, 18}, {552, -13, 16}, {562, -13, 15}, {-534, -10, -6}, {-524, -12, -6}, {-514, -13, -6},
    {-504, -14, -7}, {-494, -15, -6}, {-484, -16, -6}, {-474, -17, -5}, {-464, -17, -5}, {-454, -17, -4}, {-444, -18, -3}, {-434, -18, -2},
    {-424, -18, -1}, {-414, -19, 0}, {-404, -19, 1}, {-394, -19, 2}, {-384, -19, 3}, {-374, -19, 4}, {-364, -18, 5}, {-354, -17, 6},
    {-344, -17, 7}, {-334, -16, 8}, {-324, -15, 9}, {-314, -15, 10}, {-304, -14, 10}, {-294, -14, 12}, {-284, -13, 12}, {-274, -12, 13},
    {-264, -12, 14}, {-254, -11, 15}, {-244, -11, 15}, {-234, -10, 16}, {-224, -10, 17}, {-214, -9, 18}, {-204, -9, 18}, {-194, -8, 19},
    {-184, -8, 19}, {-174, -8, 19}, {-164, -8, 19}, {-154, -8, 19}, {-144, -8, 18}, {-134, -9, 18}, {-124, -9, 18}, {-114, -9, 18},
    {-104, -9, 18}, {-94, -9, 18}, {-84, -9, 18}, {-74, -10, 18}, {-64, -10, 17}, {-54, -10, 17}, {-44, -11, 17}, {-34, -12, 16},
    {-24, -12, 15}, {-14, -13, 15}, {-4, -13, 14}, {6, -14, 14}, {16, -14, 13}, {26, -15, 12}, {36, -15, 12}, {46, -16, 11},
    {56, -16, 11}, {66, -17, 10}, {76, -17, 9}, {86, -18, 9}, {96, -19, 8}, {106, -20, 8}, {116, -20, 7}, {126, -21, 7},
    {136, -22, 6}, {146, -22, 5}, {156, -23, 4}, {166, -23, 4}, {176, -24, 3}, {186, -24, 3}, {196, -25, 3}, {206, -25, 2},
    {216, -25, 1}, {226, -26, 1}, {236, -27, 0}, {246, -27, -1}, {256, -28, -1}, {266, -28, -1}, {276, -29, -2}, {286, -30, -2},
    {296, -31, -2}, {306, -32, -3}, {316, -32, -4}, {326, -33, -5}, {336, -33, -6}, {346, -33, -6}, {356, -32, -6}, {366, -32, -6},
    {376, -31, -6}, {386, -31, -6}, {396, -31, -6}, {406, -30, -5}, {416, -30, -4}, {426, -29, -3}, {436, -28, -2}, {446, -27, -2},
    {456, -26, -1}, {466, -24, 0}, {476, -23, 2}, {486, -23, 3}, {496, -22, 4}, {506, -21, 5}, {516, -21, 6}, {526, -20, 8},
    {536, -20, 9}, {546, -19, 10}, {556, -19, 11}, {566, -19, 5}, {-558, -9, -5}, {-548, -11, -5}, {-538, -13, -5}, {-528, -14, -6},
    {-518, -16, -6}, {-508, -17, -5}, {-498, -18, -5}, {-488, -19, -5}, {-478, -20, -5}, {-468, -21, -4}, {-458, -22, -3}, {-448, -23, -3},
    {-438, -24, -3}, {-428, -25, -3}, {-418, -25, -3}, {-408, -26, -3}, {-398, -26, -3}, {-388, -27, -2}, {-378, -27, -2}, {-368, -27, -2},
    {-358, -27, -2}, {-348, -27, -1}, {-338, -27, -1}, {-328, -26, 0}, {-318, -25, 1}, {-308, -25, 2}, {-298, -24, 3}, {-288, -23, 3},
    {-278, -22, 4}, {-268, -21, 5}, {-258, -21, 7}, {-248, -20, 7}, {-238, -19, 8}, {-228, -18, 9}, {-218, -17, 10}, {-208, -16, 11},
    {-198, -15, 12}, {-188, -14, 13}, {-178, -13, 14}, {-168, -12, 14}, {-158, -12, 15}, {-148, -11, 16}, {-138, -10, 16}, {-128, -10, 17},
    {-118, -9, 17}, {-108, -9, 18}, {-98, -8, 18}, {-88, -8, 19}, {-78, -8, 19}, {-68, -7, 20}, {-58, -7, 20}, {-48, -7, 21},
    {-38, -7, 21}, {-28, -6, 22}, {-18, -6, 22}, {-8, -6, 22}, {2, -6, 23}, {12, -5, 23}, {22, -5, 23}, {32, -4, 23},
    {42, -4, 23}, {52, -4, 23}, {62, -4, 23}, {72, -5, 22}, {82, -5, 22}, {92, -5, 22}, {102, -5, 22}, {112, -5, 22},
    {122, -6, 22}, {132, -6, 22}, {142, -7, 21}, {152, -8, 21}, {162, -8, 21}, {172, -9, 20}, {182, -9, 20}, {192, -10, 19},
    {202, -10, 18}, {212, -11, 18}, {222, -12, 17}, {232, -13, 16}, {242, -14, 16}, {252, -14, 15}, {262, -15, 14}, {272, -16, 14},
    {282, -17, 13}, {292, -17, 12}, {302, -18, 11}, {312, -19, 10}, {322, -20, 8}, {332, -22, 7}, {342, -23, 6}, {352, -24, 5},
    {362, -24, 4}, {372, -25, 3}, {382, -26, 3}, {392, -27, 2}, {402, -28, 2}, {412, -29, 1}, {422, -30, 1}, {432, -30, 0},
    {442, -30, 0}, {452, -31, -1}, {462, -31, -2}, {472, -31, -2}, {482, -32, -3}, {492, -33, -3}, {502, -34, -3}, {512, -35, -4},
    {522, -35, -5}, {532, -35, -6}, {542, -35, -7}, {552, -34, -9}, {562, -35, -10}, {572, -35, -12}, {-551, -5, -2}, {-541, -6, -2},
    {-531, -8, -1}, {-521, -10, -1}, {-511, -11, -1}, {-501, -13, 0}, {-491, -14, 0}, {-481, -15, 1}, {-471, -17, 1}, {-461, -18, 2},
    {-451, -19, 2}, {-441, -20, 2}, {-431, -21, 2}, {-421, -22, 2}, {-411, -24, 2}, {-401, -25, 2}, {-391, -26, 2}, {-381, -27, 2},
    {-371, -28, 1}, {-361, -29, 0}, {-351, -30, 0}, {-341, -30, -1}, {-331, -31, -2}, {-321, -32, -2}, {-311, -32, -3}, {-301, -33, -4},
    {-291, -33, -5}, {-281, -34, -5}, {-271, -35, -6}, {-261, -35, -6}, {-251, -35, -6}, {-241, -35, -6}, {-231, -35, -6}, {-221, -35, -6},
    {-211, -35, -5}, {-201, -34, -5}, {-191, -34, -4}, {-181, -34, -4}, {-171, -33, -3}, {-161, -33, -2}, {-151, -32, -2}, {-141, -31, -1},
    {-131, -31, -1}, {-121, -30, 0}, {-111, -29, 1}, {-101, -28, 1}, {-91, -27, 2}, {-81, -27, 3}, {-71, -26, 3}, {-61, -25, 4},
    {-51, -24, 5}, {-41, -23, 6}, {-31, -22, 7}, {-21, -22, 8}, {-11, -21, 9}, {-1, -20, 10}, {9, -19, 11}, {19, -18, 13},
    {29, -17, 14}, {39, -16, 15}, {49, -15, 16}, {59, -14, 18}, {69, -14, 18}, {79, -13, 19}, {89, -12, 20}, {99, -11, 21},
    {109, -10, 21}, {119, -9, 22}, {129, -9, 22}, {139, -8, 23}, {149, -8, 24}, {159, -8, 24}, {169, -7, 24}, {179, -7, 25},
    {189, -6, 25}, {199, -6, 26}, {209, -6, 26}, {219, -6, 26}, {229, -6, 26}, {239, -6, 27}, {249, -5, 27}, {259, -5, 27},
    {269, -5, 27}, {279, -5, 27}, {289, -4, 26}, {299, -4, 26}, {309, -4, 26}, {319, -4, 26}, {329, -5, 26}, {339, -6, 25},
    {349, -6, 25}, {359, -6, 25}, {369, -6, 25}, {379, -7, 24}, {389, -7, 23}, {399, -8, 23}, {409, -8, 21}, {419, -9, 21},
    {429, -10, 20}, {439, -11, 19}, {449, -12, 18}, {459, -13, 17}, {469, -14, 16}, {479, -15, 15}, {489, -17, 14}, {499, -18, 13},
    {509, -20, 12}, {519, -22, 10}, {529, -24, 9}, {539, -26, 7}, {549, -27, 6}, {559, -29, 4}, {569, -29, 1}, {-551, -6, -3},
    {-541, -7, -2}, {-531, -7, -1}, {-521, -7, 0}, {-511, -7, 1}, {-501, -8, 1}, {-491, -8, 2}, {-481, -9, 3}, {-471, -9, 4},
    {-461, -10, 5}, {-451, -11, 6}, {-441, -11, 6}, {-431, -12, 6}, {-421, -13, 7}, {-411, -14, 7}, {-401, -15, 7}, {-391, -16, 6},
    {-381, -17, 6}, {-371, -18, 5}, {-361, -20, 5}, {-351, -21, 4}, {-341, -22, 4}, {-331, -23, 4}, {-321, -24, 3}, {-311, -25, 2},
    {-301, -26, 1}, {-291, -27, 0}, {-281, -28, 0}, {-271, -30, -1}, {-261, -31, -2}, {-251, -31, -2}, {-241, -32, -3}, {-231, -33, -4},
    {-221, -34, -4}, {-211, -35, -5}, {-201, -36, -6}, {-191, -36, -6}, {-181, -37, -7}, {-171, -37, -7}, {-161, -37, -7}, {-151, -37, -7},
    {-141, -37, -8}, {-131, -36, -8}, {-121, -36, -8}, {-111, -35, -7}, {-101, -34, -7}, {-91, -34, -7}, {-81, -33, -7}, {-71, -33, -6},
    {-61, -32, -5}, {-51, -32, -5}, {-41, -31, -4}, {-31, -31, -3}, {-21, -30, -2}, {-11, -29, -1}, {-1, -29, 0}, {9, -28, 0},
    {19, -27, 1}, {29, -27, 2}, {39, -26, 3}, {49, -25, 4}, {59, -24, 5}, {69, -23, 6}, {79, -22, 7}, {89, -21, 8},
    {99, -20, 8}, {109, -19, 10}, {119, -18, 11}, {129, -17, 12}, {139, -16, 13}, {149, -14, 14}, {159, -13, 15}, {169, -12, 17},
    {179, -11, 18}, {189, -10, 19}, {199, -10, 19}, {209, -9, 20}, {219, -8, 20}, {229, -8, 21}, {239, -7, 22}, {249, -7, 23},
    {259, -6, 23}, {269, -6, 24}, {279, -5, 24}, {289, -5, 25}, {299, -4, 25}, {309, -4, 25}, {319, -4, 26}, {329, -4, 26},
    {339, -4, 26}, {349, -4, 27}, {359, -3, 27}, {369, -3, 27}, {379, -3, 27}, {389, -3, 28}, {399, -3, 28}, {409, -4, 28},
    {419, -4, 28}, {429, -4, 28}, {439, -5, 28}, {449, -6, 28}, {459, -6, 27}, {469, -7, 26}, {479, -8, 25}, {489, -9, 24},
    {499, -10, 23}, {509, -12, 21}, {519, -13, 20}, {529, -15, 18}, {539, -16, 17}, {549, -18, 15}, {559, -20, 13}, {569, -19, -4},
    {-541, -6, -3}, {-531, -5, -1}, {-521, -5, 0}, {-511, -5, 0}, {-501, -4, 1}, {-491, -4, 2}, {-481, -4, 2}, {-471, -4, 3},
    {-461, -4, 4}, {-451, -4, 4}, {-441, -4, 5}, {-431, -5, 5}, {-421, -5, 5}, {-411, -6, 6}, {-401, -6, 6}, {-391, -7, 5},
    {-381, -8, 5}, {-371, -9, 5}, {-361, -10, 4}, {-351, -11, 4}, {-341, -12, 3}, {-331, -13, 3}, {-321, -13, 3}, {-311, -14, 2},
    {-301, -15, 1}, {-291, -16, 1}, {-281, -17, 0}, {-271, -18, -1}, {-261, -18, -2}, {-251, -19, -3}, {-241, -20, -5}, {-231, -20, -5},
    {-221, -21, -6}, {-211, -22, -8}, {-201, -23, -9}, {-191, -24, -10}, {-181, -25, -11}, {-171, -26, -12}, {-161, -27, -13}, {-151, -28, -14},
    {-141, -29, -14}, {-131, -30, -15}, {-121, -31, -15}, {-111, -31, -16}, {-101, -32, -16}, {-91, -32, -17}, {-81, -33, -17}, {-71, -33, -18},
    {-61, -33, -18}, {-51, -33, -18}, {-41, -33, -17}, {-31, -33, -17}, {-21, -33, -17}, {-11, -33, -16}, {-1, -33, -16}, {9, -33, -16},
    {19, -32, -15}, {29, -32, -14}, {39, -31, -14}, {49, -31, -13}, {59, -31, -13}, {69, -30, -12}, {79, -30, -12}, {89, -29, -11},
    {99, -28, -11}, {109, -28, -11}, {119, -27, -10}, {129, -26, -10}, {139, -26, -9}, {149, -25, -9}, {159, -23, -8}, {169, -22, -8},
    {179, -21, -7}, {189, -20, -6}, {199, -19, -5}, {209, -18, -4}, {219, -17, -3}, {229, -16, -2}, {239, -15, 0}, {249, -14, 1},
    {259, -14, 2}, {269, -13, 3}, {279, -12, 4}, {289, -11, 4}, {299, -10, 5}, {309, -9, 5}, {319, -8, 6}, {329, -7, 7},
    {339, -6, 8}, {349, -5, 8}, {359, -5, 10}, {369, -4, 10}, {379, -4, 11}, {389, -3, 12}, {399, -3, 13}, {409, -2, 14},
    {419, -1, 14}, {429, -1, 14}, {439, 0, 15}, {449, 0, 15}, {459, 0, 16}, {469, 0, 16}, {479, 0, 16}, {489, 0, 16},
    {499, 0, 16}, {509, 1, 15}, {519, 1, 14}, {529, 1, 14}, {539, 0, 13}, {549, -1, 12}, {559, -3, 10}, {-479, -7, -5},
    {-469, -7, -4}, {-459, -7, -3}, {-449, -7, -2}, {-439, -6, -1}, {-429, -6, 0}, {-419, -5, 1}, {-409, -4, 2}, {-399, -4, 3},
    {-389, -3, 5}, {-379, -3, 6}, {-369, -2, 6}, {-359, -2, 7}, {-349, -1, 8}, {-339, 0, 9}, {-329, 0, 9}, {-319, 1, 9},
    {-309, 1, 10}, {-299, 2, 10}, {-289, 2, 10}, {-279, 2, 11}, {-269, 2, 11}, {-259, 2, 11}, {-249, 2, 11}, {-239, 1, 11},
    {-229, 0, 11}, {-219, 0, 11}, {-209, -1, 10}, {-199, -2, 10}, {-189, -2, 9}, {-179, -3, 8}, {-169, -4, 7}, {-159, -4, 6},
    {-149, -5, 6}, {-139, -6, 5}, {-129, -7, 3}, {-119, -8, 2}, {-109, -9, 1}, {-99, -10, 0}, {-89, -11, -1}, {-79, -12, -2},
    {-69, -13, -3}, {-59, -14, -4}, {-49, -15, -5}, {-39, -16, -6}, {-29, -16, -7}, {-19, -17, -8}, {-9, -17, -8}, {1, -18, -9},
    {11, -19, -10}, {21, -19, -11}, {31, -20, -11}, {41, -21, -12}, {51, -21, -12}, {61, -22, -13}, {71, -22, -13}, {81, -22, -14},
    {91, -23, -14}, {101, -23, -14}, {111, -24, -14}, {121, -25, -14}, {131, -25, -14}, {141, -25, -14}, {151, -25, -13}, {161, -24, -13},
    {171, -24, -13}, {181, -23, -13}, {191, -23, -12}, {201, -22, -12}, {211, -22, -11}, {221, -22, -11}, {231, -22, -11}, {241, -21, -10},
    {251, -21, -10}, {261, -21, -9}, {271, -20, -8}, {281, -20, -8}, {291, -19, -7}, {301, -18, -7}, {311, -17, -7}, {321, -15, -6},
    {331, -15, -6}, {341, -14, -5}, {351, -13, -4}, {361, -13, -3}, {371, -12, -2}, {381, -11, -1}, {391, -10, 0}, {401, -9, 1},
    {411, -8, 3}, {421, -7, 4}, {431, -6, 5}, {441, -5, 6}, {451, -4, 7}, {461, -3, 7}, {471, -2, 8}, {481, -2, 9},
    {491, -1, 9}, {501, -2, 9}, {511, -2, 9}, {521, -2, 9}, {531, -2, 9}, {541, -2, 9}, {551, -1, 9}, {561, -2, 9},
    {571, -2, 8}, {-513, -11, -8}, {-503, -11, -8}, {-493, -12, -8}, {-483, -12, -8}, {-473, -13, -8}, {-463, -13, -8}, {-453, -13, -8},
    {-443, -13, -8}, {-433, -13, -8}, {-423, -12, -8}, {-413, -12, -8}, {-403, -12, -7}, {-393, -12, -6}, {-383, -11, -6}, {-373, -10, -5},
    {-363, -10, -4}, {-353, -8, -3}, {-343, -7, -2}, {-333, -6, -1}, {-323, -6, 0}, {-313, -5, 1}, {-303, -4, 2}, {-293, -3, 2},
    {-283, -3, 3}, {-273, -2, 3}, {-263, -2, 4}, {-253, -1, 5}, {-243, 0, 6}, {-233, 1, 7}, {-223, 1, 8}, {-213, 2, 8},
    {-203, 2, 8}, {-193, 2, 8}, {-183, 2, 8}, {-173, 2, 8}, {-163, 3, 8}, {-153, 3, 8}, {-143, 3, 8}, {-133, 3, 8},
    {-123, 4, 8}, {-113, 3, 8}, {-103, 3, 8}, {-93, 2, 7}, {-83, 1, 6}, {-73, 1, 6}, {-63, 0, 5}, {-53, 0, 5},
    {-43, 0, 4}, {-33, -1, 3}, {-23, -2, 3}, {-13, -3, 2}, {-3, -3, 1}, {7, -4, 0}, {17, -5, 0}, {27, -6, 0},
    {37, -6, -1}, {47, -7, -1}, {57, -7, -2}, {67, -8, -3}, {77, -8, -4}, {87, -9, -5}, {97, -10, -5}, {107, -11, -6},
    {117, -11, -6}, {127, -12, -6}, {137, -13, -7}, {147, -13, -8}, {157, -14, -8}, {167, -15, -9}, {177, -15, -9}, {187, -16, -10},
    {197, -17, -10}, {207, -17, -11}, {217, -17, -11}, {227, -18, -12}, {237, -18, -12}, {247, -19, -13}, {257, -20, -14}, {267, -20, -15},
    {277, -21, -15}, {287, -21, -16}, {297, -22, -16}, {307, -22, -16}, {317, -22, -16}, {327, -22, -16}, {337, -22, -16}, {347, -22, -16},
    {357, -21, -16}, {367, -21, -15}, {377, -21, -15}, {387, -21, -14}, {397, -20, -14}, {407, -20, -13}, {417, -19, -13}, {427, -19, -12},
    {437, -18, -11}, {447, -17, -10}, {457, -16, -9}, {467, -15, -8}, {477, -14, -7}, {487, -13, -6}, {497, -11, -5}, {507, -10, -5},
    {517, -10, -4}, {527, -9, -3}, {537, -8, -3}, {547, -7, -2}, {557, -6, -1}, {567, -4, -1},
};
static constexpr uint16_t LaserFirst[] = {0, 16, 54, 112, 192, 286, 395, 508, 621, 732, 846, 959, 1072, 1183, 1289, 1398};
}
