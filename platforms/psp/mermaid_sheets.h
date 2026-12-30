#pragma once
// platforms/psp/pack_mermaid.py. Include atlas_types.h first.
namespace mermaid_art {
constexpr int pages = 84, boss_pages = 70;
constexpr int half_pages = 67; // Desde esta, a la mitad.
enum Clip { SplashSmallA, SplashSmallB, SplashMediumA, SplashMediumB, HipSplashL, HipSplashR, Wake, LargeBottom1, LargeBottom2, LargeBottom3, LargeTop1, LargeTop2, LargeTop3, MediumBottom1, MediumBottom2, MediumTop1, MediumTop2, PuffA, PuffB, PuffC, ShrinkFx, Magnet, MagnetZap, MagnetPop, MagnetTrailA, MagnetTrailB, MagnetTrailC, MagnetTrailD, MagnetTrailE, MagnetTrailF, Bomb, BombBlast, BombDust, ExSpark, SmallDeathA, SmallDeathB, GrowFx, HitDust, HitSpark, ParrySpark, StoneCuphead, ShakeCuphead, CrackCuphead, StoneMugman, ShakeMugman, CrackMugman, StoneFlash, StonePoofA, StonePoofB, StonePoofC, StoneBreak, StoneBreakTop, Portrait, Intro, Idle, YellStart, AnticipationLoop, AnticipationEnd, YellAttack, YellBack, YellEnd, SummonStart, SummonLoop, SummonEnd, Tuckdown, TuckdownLoop, Transform, YellTop, Blink, TransformLeft, SinkLeft, TransformRight, SinkRight, SpreadIdle, SpreadStart, SpreadAttack, SpreadRepeat, SpreadLaunchLoop, SpreadLaunch, SpreadLoopTop, SpreadLaunchTop, HomerIdle, HomerStart, HomerAttack, HomerRepeat, HomerLaunchLoop, HomerLaunch, HomerLoopTop, HomerLaunchTop, FishBody, SpitFx, YellWave, GhostA, GhostFlyA, GhostTurnA, GhostB, GhostFlyB, GhostTurnB, GhostC, GhostFlyC, GhostTurnC, GhostTail, SpreadA, SpreadPinkA, SpreadFxA, SpreadB, SpreadPinkB, SpreadFxB, HomerSlow, HomerTurn, HomerFast, HomerSpark, JumpSpread, JumpHomer, SeaIntro, SeaIntroLoop, SeaSpitStart, SeaSpit, SeaDeath, SeaDeathFx, SprayStart, Spray, SprayEnd, SprayHitA, SprayHitB, SprayHitC, PufferA, PufferB, PufferC, PufferD, PufferDieA, PufferDieB, PufferDieC, PufferDieD, PufferPoof, TurtleIntro, TurtleIntroLoop, TurtleIdle, TurtleShootA, TurtleShootB, TurtleDeath, TurtleDeathLoop, Cannonball, CannonBoom, ShootFxFront, ShootFxBack, Spiral, SpiralFlame, MerdusaInit, MerdusaIntro, MerdusaIdle, ZapStart, ZapLoop, ZapEnd, Beam, MerdusaEasyDeath, MerdusaBlink, BeamBottom, EelIntro, EelRise, EelIdle, EelAttack, EelRecover, EelLeave, EelSink, EelSegmentA, EelSegmentB, EelHead, EelShot, EelShotPink, EelSpark, EelSparkPink, HeadIdle, HeadSkull, HeadBlastAttack, HeadBoth, HeadDeath, HeadDeathLoop, Body, LeftArm, RightArm, Skull, SkullPop, SkullDrop, BubbleA, BubbleB, BubbleC, BubbleD, BlastStart, Blast, PillarTopA, PillarTopB, PillarBottom, PillarPlain, PillarSingle };
inline constexpr SpriteAnimDef clips[] = {
{0,22,24.00000f,false}, // SplashSmallA
{22,24,24.00000f,true}, // SplashSmallB
{46,22,24.00000f,false}, // SplashMediumA
{68,15,24.00000f,true}, // SplashMediumB
{83,14,24.00000f,true}, // HipSplashL
{97,14,24.00000f,true}, // HipSplashR
{111,16,24.00000f,true}, // Wake
{127,32,24.00000f,false}, // LargeBottom1
{159,32,24.00000f,false}, // LargeBottom2
{191,32,24.00000f,false}, // LargeBottom3
{223,32,24.00000f,false}, // LargeTop1
{255,32,24.00000f,false}, // LargeTop2
{287,32,24.00000f,false}, // LargeTop3
{319,34,24.00000f,false}, // MediumBottom1
{353,34,24.00000f,false}, // MediumBottom2
{387,34,24.00000f,false}, // MediumTop1
{421,34,24.00000f,false}, // MediumTop2
{455,7,24.00000f,true}, // PuffA
{462,7,24.00000f,true}, // PuffB
{469,7,24.00000f,true}, // PuffC
{476,4,24.00000f,true}, // ShrinkFx
{480,20,24.00000f,true}, // Magnet
{500,20,24.00000f,true}, // MagnetZap
{520,17,24.00000f,true}, // MagnetPop
{537,19,24.00000f,false}, // MagnetTrailA
{556,17,24.00000f,false}, // MagnetTrailB
{573,19,24.00000f,false}, // MagnetTrailC
{592,14,24.00000f,false}, // MagnetTrailD
{606,17,24.00000f,false}, // MagnetTrailE
{623,16,24.00000f,false}, // MagnetTrailF
{639,7,24.00000f,true}, // Bomb
{646,14,24.00000f,true}, // BombBlast
{660,14,24.00000f,true}, // BombDust
{674,15,24.00000f,false}, // ExSpark
{689,4,24.00000f,true}, // SmallDeathA
{693,4,24.00000f,true}, // SmallDeathB
{697,4,24.00000f,true}, // GrowFx
{701,11,24.00000f,true}, // HitDust
{712,9,24.00000f,true}, // HitSpark
{721,9,24.00000f,true}, // ParrySpark
{730,3,12.00000f,true}, // StoneCuphead
{733,5,24.00000f,false}, // ShakeCuphead
{738,2,24.00000f,false}, // CrackCuphead
{740,3,12.00000f,true}, // StoneMugman
{743,5,24.00000f,false}, // ShakeMugman
{748,2,24.00000f,false}, // CrackMugman
{750,8,24.00000f,false}, // StoneFlash
{758,13,24.00000f,true}, // StonePoofA
{771,13,24.00000f,true}, // StonePoofB
{784,13,24.00000f,true}, // StonePoofC
{797,24,24.00000f,false}, // StoneBreak
{821,24,24.00000f,false}, // StoneBreakTop
{845,2,12.00000f,true}, // Portrait
{847,64,24.00000f,false}, // Intro
{911,32,24.00000f,true}, // Idle
{943,17,24.00000f,false}, // YellStart
{960,2,24.00000f,true}, // AnticipationLoop
{962,3,24.00000f,false}, // AnticipationEnd
{965,4,24.00000f,true}, // YellAttack
{969,3,24.00000f,false}, // YellBack
{972,28,20.00000f,false}, // YellEnd
{1000,7,24.00000f,false}, // SummonStart
{1007,4,24.00000f,true}, // SummonLoop
{1011,7,24.00000f,false}, // SummonEnd
{1018,20,24.00000f,false}, // Tuckdown
{1038,8,24.00000f,true}, // TuckdownLoop
{1046,137,24.00000f,false}, // Transform
{1183,4,24.00000f,true}, // YellTop
{1187,32,24.00000f,true}, // Blink
{1219,137,24.00000f,false}, // TransformLeft
{1356,2,12.00000f,true}, // SinkLeft
{1358,137,24.00000f,false}, // TransformRight
{1495,2,12.00000f,true}, // SinkRight
{1497,9,24.00000f,true}, // SpreadIdle
{1506,4,24.00000f,false}, // SpreadStart
{1510,3,24.00000f,false}, // SpreadAttack
{1513,4,24.00000f,false}, // SpreadRepeat
{1517,3,24.00000f,true}, // SpreadLaunchLoop
{1520,42,24.00000f,false}, // SpreadLaunch
{1562,3,24.00000f,true}, // SpreadLoopTop
{1565,42,24.00000f,false}, // SpreadLaunchTop
{1607,9,24.00000f,true}, // HomerIdle
{1616,4,24.00000f,false}, // HomerStart
{1620,3,24.00000f,false}, // HomerAttack
{1623,4,24.00000f,false}, // HomerRepeat
{1627,3,24.00000f,true}, // HomerLaunchLoop
{1630,42,24.00000f,false}, // HomerLaunch
{1672,3,24.00000f,true}, // HomerLoopTop
{1675,42,24.00000f,false}, // HomerLaunchTop
{1717,42,24.00000f,false}, // FishBody
{1759,19,24.00000f,false}, // SpitFx
{1778,12,24.00000f,false}, // YellWave
{1790,3,24.00000f,true}, // GhostA
{1793,9,24.00000f,true}, // GhostFlyA
{1802,2,24.00000f,false}, // GhostTurnA
{1804,3,24.00000f,true}, // GhostB
{1807,9,24.00000f,true}, // GhostFlyB
{1816,2,24.00000f,false}, // GhostTurnB
{1818,3,24.00000f,true}, // GhostC
{1821,9,24.00000f,true}, // GhostFlyC
{1830,2,24.00000f,false}, // GhostTurnC
{1832,11,60.00000f,true}, // GhostTail
{1843,8,24.00000f,true}, // SpreadA
{1851,8,24.00000f,true}, // SpreadPinkA
{1859,24,24.00000f,false}, // SpreadFxA
{1883,8,24.00000f,true}, // SpreadB
{1891,8,24.00000f,true}, // SpreadPinkB
{1899,21,24.00000f,false}, // SpreadFxB
{1920,17,24.00000f,true}, // HomerSlow
{1937,10,24.00000f,false}, // HomerTurn
{1947,4,24.00000f,true}, // HomerFast
{1951,10,24.00000f,false}, // HomerSpark
{1961,4,24.00000f,true}, // JumpSpread
{1965,4,24.00000f,true}, // JumpHomer
{1969,55,24.00000f,false}, // SeaIntro
{2024,2,24.00000f,true}, // SeaIntroLoop
{2026,8,24.00000f,false}, // SeaSpitStart
{2034,8,24.00000f,true}, // SeaSpit
{2042,8,24.00000f,true}, // SeaDeath
{2050,20,24.00000f,false}, // SeaDeathFx
{2070,8,24.00000f,false}, // SprayStart
{2078,8,24.00000f,true}, // Spray
{2086,10,24.00000f,false}, // SprayEnd
{2096,16,24.00000f,false}, // SprayHitA
{2112,16,24.00000f,false}, // SprayHitB
{2128,17,24.00000f,false}, // SprayHitC
{2145,12,24.00000f,true}, // PufferA
{2157,16,24.00000f,true}, // PufferB
{2173,10,24.00000f,true}, // PufferC
{2183,12,24.00000f,true}, // PufferD
{2195,8,24.00000f,true}, // PufferDieA
{2203,8,24.00000f,true}, // PufferDieB
{2211,8,24.00000f,true}, // PufferDieC
{2219,8,24.00000f,true}, // PufferDieD
{2227,18,24.00000f,true}, // PufferPoof
{2245,8,24.00000f,false}, // TurtleIntro
{2253,2,24.00000f,true}, // TurtleIntroLoop
{2255,8,24.00000f,true}, // TurtleIdle
{2263,9,24.00000f,false}, // TurtleShootA
{2272,17,24.00000f,false}, // TurtleShootB
{2289,4,24.00000f,false}, // TurtleDeath
{2293,10,24.00000f,true}, // TurtleDeathLoop
{2303,8,24.00000f,true}, // Cannonball
{2311,22,24.00000f,false}, // CannonBoom
{2333,28,24.00000f,false}, // ShootFxFront
{2361,28,24.00000f,false}, // ShootFxBack
{2389,8,24.00000f,true}, // Spiral
{2397,12,24.00000f,true}, // SpiralFlame
{2409,2,12.00000f,true}, // MerdusaInit
{2411,18,24.00000f,false}, // MerdusaIntro
{2429,20,24.00000f,true}, // MerdusaIdle
{2449,15,24.00000f,false}, // ZapStart
{2464,4,24.00000f,true}, // ZapLoop
{2468,22,24.00000f,false}, // ZapEnd
{2490,20,24.00000f,false}, // Beam
{2510,4,24.00000f,true}, // MerdusaEasyDeath
{2514,20,24.00000f,true}, // MerdusaBlink
{2534,20,24.00000f,false}, // BeamBottom
{2554,16,24.00000f,false}, // EelIntro
{2570,8,24.00000f,true}, // EelRise
{2578,16,24.00000f,true}, // EelIdle
{2594,11,24.00000f,false}, // EelAttack
{2605,8,24.00000f,false}, // EelRecover
{2613,15,24.00000f,false}, // EelLeave
{2628,8,24.00000f,true}, // EelSink
{2636,8,24.00000f,true}, // EelSegmentA
{2644,8,24.00000f,true}, // EelSegmentB
{2652,16,24.00000f,true}, // EelHead
{2668,12,24.00000f,true}, // EelShot
{2680,12,24.00000f,true}, // EelShotPink
{2692,12,24.00000f,true}, // EelSpark
{2704,12,24.00000f,true}, // EelSparkPink
{2716,16,24.00000f,true}, // HeadIdle
{2732,32,24.00000f,false}, // HeadSkull
{2764,34,24.00000f,false}, // HeadBlastAttack
{2798,15,24.00000f,true}, // HeadBoth
{2813,20,24.00000f,false}, // HeadDeath
{2833,9,24.00000f,true}, // HeadDeathLoop
{2842,3,24.00000f,true}, // Body
{2845,3,24.00000f,true}, // LeftArm
{2848,3,24.00000f,true}, // RightArm
{2851,8,24.00000f,true}, // Skull
{2859,5,24.00000f,false}, // SkullPop
{2864,3,24.00000f,true}, // SkullDrop
{2867,8,24.00000f,false}, // BubbleA
{2875,8,24.00000f,false}, // BubbleB
{2883,8,24.00000f,false}, // BubbleC
{2891,8,24.00000f,false}, // BubbleD
{2899,5,24.00000f,true}, // BlastStart
{2904,4,24.00000f,true}, // Blast
{2908,12,24.00000f,true}, // PillarTopA
{2920,12,24.00000f,true}, // PillarTopB
{2932,12,24.00000f,true}, // PillarBottom
{2944,12,24.00000f,true}, // PillarPlain
{2956,12,24.00000f,true}, // PillarSingle
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace mermaid_bg {
constexpr int pages = 14;
enum Clip { Sky, Cloud1, Cloud2, Cloud3, Cloud4, Cloud5, BackA, BackB, BackC, BackD, FrontA, FrontB, FarIslands, Islands, MidIslands, Debris, CloseShips, ForeShips, ForeRocks, CaveWall, CoralFg, CoralDarkFg, Coral };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // Sky
{1,1,12.00000f,true}, // Cloud1
{2,1,12.00000f,true}, // Cloud2
{3,1,12.00000f,true}, // Cloud3
{4,1,12.00000f,true}, // Cloud4
{5,1,12.00000f,true}, // Cloud5
{6,16,24.00000f,true}, // BackA
{22,16,24.00000f,true}, // BackB
{38,16,24.00000f,true}, // BackC
{54,16,12.00000f,true}, // BackD
{70,16,24.00000f,true}, // FrontA
{86,16,12.00000f,true}, // FrontB
{102,6,1.00000f,false}, // FarIslands
{108,4,1.00000f,false}, // Islands
{112,7,1.00000f,false}, // MidIslands
{119,4,1.00000f,false}, // Debris
{123,2,1.00000f,false}, // CloseShips
{125,2,1.00000f,false}, // ForeShips
{127,4,1.00000f,false}, // ForeRocks
{131,3,1.00000f,false}, // CaveWall
{134,4,1.00000f,false}, // CoralFg
{138,4,1.00000f,false}, // CoralDarkFg
{142,21,1.00000f,false}, // Coral
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
struct Piece { uint8_t frame; int16_t x, y; float sx, sy, angle; int8_t layer; uint8_t order; };
inline constexpr Piece coral[] = {
    { 11, 907, -26, 0.8600f, 0.8600f, 0.00f, -1, 110 },
    { 10, 2890, -77, 0.7917f, 0.7917f, -10.61f, -1, 110 },
    { 12, 1766, 119, 1.0000f, 1.0000f, 0.00f, -1, 111 },
    { 2, 2726, 127, 1.0000f, 1.0000f, 0.00f, -1, 111 },
    { 4, 1061, 79, 1.0000f, 1.0000f, 0.00f, -1, 112 },
    { 3, 1889, -20, 1.0000f, 1.0000f, 0.00f, -1, 112 },
    { 15, 2843, 134, 1.0000f, -1.0000f, 0.00f, -1, 112 },
    { 1, 2897, -215, 1.0000f, 1.0000f, 0.00f, -1, 112 },
    { 14, 1839, -142, 1.0000f, -1.0000f, 0.00f, -1, 113 },
    { 0, 2348, -46, 1.0000f, -1.0000f, 0.00f, -1, 113 },
    { 0, 3384, 42, 1.0000f, 1.0000f, 0.00f, -1, 113 },
    { 8, 1135, -159, 1.0000f, -1.0000f, 0.00f, -1, 114 },
    { 5, 1454, 179, 1.0000f, -1.0000f, 0.99f, -1, 114 },
    { 7, 1600, -304, 1.0000f, 1.0000f, 0.00f, -1, 114 },
    { 6, 2135, 188, 1.0000f, 1.0000f, 0.00f, -1, 114 },
    { 5, 2580, -241, 1.0000f, 1.0000f, 0.99f, -1, 114 },
    { 9, 3221, 232, 1.0000f, 1.0000f, -7.48f, -1, 114 },
    { 16, 3491, -141, 1.0000f, 1.0000f, 0.00f, -1, 114 },
    { 13, 833, 270, -1.0000f, 1.0000f, 0.00f, -1, 115 },
    { 19, 916, -209, 1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 19, 918, -205, -1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 20, 971, 355, 1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 19, 1170, -263, 1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 20, 1249, 381, -1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 19, 1397, -314, -1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 19, 1684, -309, -1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 20, 1701, 257, 1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 19, 1834, -282, -1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 19, 2005, -266, 1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 20, 2151, 313, 1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 20, 2279, 279, -1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 19, 2375, -302, 1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 20, 2659, 232, -1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 19, 2683, -356, 1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 19, 2857, -341, 1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 20, 2934, 300, -1.0000f, 1.0000f, 0.00f, 1, 0 },
    { 18, 812, 388, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 17, 813, -196, -1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 1034, 380, -1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 17, 1042, -293, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 1158, 321, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 17, 1272, -316, -1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 1353, 255, -1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 1544, 235, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 17, 1785, -331, -1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 1823, 268, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 1994, 294, -1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 17, 2152, -266, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 17, 2244, -274, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 2419, 264, -1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 17, 2460, -320, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 2608, 222, -1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 2771, 247, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 17, 2884, -333, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 17, 3105, -298, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 3137, 320, -1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 3311, 345, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 17, 3312, -259, -1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 18, 3447, 388, 1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 17, 3482, -217, -1.0000f, 1.0000f, 0.00f, 3, 0 },
    { 0, 1100, 495, -1.1689f, -1.1689f, -90.71f, 6, 0 },
    { 0, 2117, 443, -1.0000f, -1.0000f, 97.88f, 6, 0 },
    { 0, 2990, 424, -1.0000f, -1.0000f, -118.74f, 6, 0 },
    { 1, 919, -316, 1.0000f, 1.0000f, 0.00f, 6, 1 },
    { 2, 1559, 369, 1.4190f, 1.4190f, 0.00f, 6, 1 },
    { 2, 2218, -328, -1.1100f, -1.1100f, 0.00f, 6, 1 },
    { 1, 2534, 374, -1.5793f, -1.1261f, 0.00f, 6, 1 },
    { 1, 3570, 536, 1.5000f, -1.1260f, 0.00f, 6, 1 },
    { 2, 3386, -316, 1.1100f, -1.1100f, 0.00f, 6, 2 },
};
}
namespace mermaid_plane {
// Primera hoja de cada grupo; las del super, a 1/4, van al final.
constexpr int common = 70, cuphead = 72, mugman = 75, super = 78;
inline constexpr SpriteAnimDef main_clips[] = {
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,4,24.0f,true},
{4,9,24.0f,true},
{13,9,24.0f,true},
{22,4,24.0f,true},
{26,4,24.0f,true},
{30,4,24.0f,true},
{34,4,24.0f,true},
{38,9,30.0f,true},
{47,4,30.0f,true},
{51,4,30.0f,true},
{55,11,24.0f,true},
{66,11,24.0f,true},
{77,10,24.0f,true},
{87,11,30.0f,true},
{98,3,12.0f,true},
{101,1,24.0f,true},
{102,2,24.0f,true},
{104,1,24.0f,false},
{105,1,24.0f,false},
{106,1,24.0f,false},
{107,1,24.0f,false},
{108,43,24.0f,true},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{151,7,24.0f,true},
{158,24,24.0f,true},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{182,3,24.0f,true},
{185,3,24.0f,true},
{188,15,24.0f,true},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{203,3,24.0f,true},
{206,4,24.0f,true},
{210,6,24.0f,true},
{216,6,24.0f,true},
{222,4,24.0f,true},
{226,4,24.0f,true},
{230,4,24.0f,true},
{234,4,24.0f,true},
{238,0,24.0f,false},
{238,0,24.0f,false},
{238,0,24.0f,false},
{238,0,24.0f,false},
{238,0,24.0f,false},
{238,0,24.0f,false},
{238,1,12.0f,true},
{239,0,24.0f,false},
{239,0,24.0f,false},
{239,0,24.0f,false},
{239,0,24.0f,false},
{239,0,24.0f,false},
{239,0,24.0f,false},
{239,0,24.0f,false},
{239,0,24.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{239,4,24.0f,true},
};
inline constexpr SpriteAnimDef extra_clips[] = {
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,7,24.0f,true},
{7,7,24.0f,true},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{14,34,24.0f,false},
{48,35,24.0f,false},
{83,35,24.0f,false},
{118,5,24.0f,false},
{123,24,24.0f,true},
{147,5,24.0f,false},
{152,4,24.0f,true},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{156,4,24.0f,true},
{160,12,24.0f,false},
{172,10,24.0f,false},
{182,4,24.0f,true},
{186,4,24.0f,true},
{190,6,24.0f,false},
{196,5,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
{201,0,24.0f,false},
};
inline constexpr SpriteAnimDef parry_clips[] = {
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,0,1.0f,false},
{0,2,24.0f,false},
{2,1,24.0f,false},
};
inline const SpriteFrame* main_frames;
inline const SpriteFrame* mug_frames;
inline const SpriteFrame* extra_frames;
inline const SpriteFrame* parry_frames;
}
namespace mermaid_tab {
constexpr unsigned bytes = 109372;
// Reparte la memoria donde se leyo assets/mermaid.tab.
inline void use(const unsigned char* at) {
    mermaid_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    mermaid_art::parts = reinterpret_cast<const SpritePart*>(at + 41552);
    mermaid_art::first = reinterpret_cast<const uint16_t*>(at + 87108);
    mermaid_plane::main_frames = reinterpret_cast<const SpriteFrame*>(at + 93044);
    mermaid_plane::mug_frames = reinterpret_cast<const SpriteFrame*>(at + 96446);
    mermaid_plane::extra_frames = reinterpret_cast<const SpriteFrame*>(at + 99848);
    mermaid_plane::parry_frames = reinterpret_cast<const SpriteFrame*>(at + 102662);
    mermaid_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 102704);
    mermaid_bg::parts = reinterpret_cast<const SpritePart*>(at + 104986);
    mermaid_bg::first = reinterpret_cast<const uint16_t*>(at + 109046);
}
}
