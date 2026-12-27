#pragma once
// platforms/psp/pack_wally.py. Include atlas_types.h first.
namespace wally_art {
constexpr int pages = 56;
enum Clip { IntroLoopFeet, IntroLoopHouse, IntroLoopHead, IntroFeet, IntroHouse, IntroHead, IdleFeet, IdleHouse, IdleHead, BlinkFeet, BlinkHouse, BlinkHead, SpitFeet, SpitHouse, SpitHead, LasersFeet, LasersHouse, LasersHead, WhistleFeet, WhistleHouse, WhistleHead, PantFeet, PantHouse, PantHead, PantOutFeet, PantOutHouse, PantOutHead, IntroLoopTop, SpitTop, FeathersInHead, FeathersHead, FeathersOutHead, Death, DeathLeft, DeathBottom, DeathBack, DeathTop, DeathFront, DeathRight, BedIdleHead, BedNineHead, BedMiddleHead, BedEndHead, DumpInHead, DumpHead, DumpTop, DumpPostHead, DumpPostTop, DumpOutHead, HeartInHead, HeartLoopHead, HeartLoopTop, HeartOutHead, BedDeathHead, Salt, Pepper, NurseLThrow, NurseRThrow, NurseL, NurseR, NurseSpit, HeartSpit, Heart, Mouth, MouthAttack, Son, SonTurn, SonShoot, SonDie, SonDead, OrbitEgg, OrbitPop, SonLaser, EggA, EggB, EggC, EggBreak, ShellA, ShellB, ShellC, CannonDust, Feather, Bird, PinkBird, BirdPop, PinkPop, Pill, PinkPill, YellowHalf, BlueHalf, LightHalf, DarkHalf, Apple, Boot, Fish, PinkBoot, SmokeBack, SmokeFront, Cannon, HeartShot, HeartSmoke, HeartPuff, PuffA, PuffB, PuffC, ShrinkFx, Magnet, MagnetZap, MagnetPop, MagnetTrailA, MagnetTrailB, MagnetTrailC, MagnetTrailD, MagnetTrailE, MagnetTrailF, ExSpark, SmallDeathA, SmallDeathB, Bomb, Blast, BlastDust, GrowFx, HitDust, HitSpark, ParrySpark };
inline constexpr SpriteAnimDef clips[] = {
{0,18,24.00000f,true}, // IntroLoopFeet
{18,18,24.00000f,true}, // IntroLoopHouse
{36,18,24.00000f,true}, // IntroLoopHead
{54,34,24.00000f,true}, // IntroFeet
{88,34,24.00000f,true}, // IntroHouse
{122,34,24.00000f,true}, // IntroHead
{156,17,24.00000f,true}, // IdleFeet
{173,17,24.00000f,true}, // IdleHouse
{190,17,24.00000f,true}, // IdleHead
{207,17,24.00000f,true}, // BlinkFeet
{224,17,24.00000f,true}, // BlinkHouse
{241,17,24.00000f,true}, // BlinkHead
{258,17,24.00000f,true}, // SpitFeet
{275,17,24.00000f,true}, // SpitHouse
{292,17,24.00000f,true}, // SpitHead
{309,51,24.00000f,true}, // LasersFeet
{360,51,24.00000f,true}, // LasersHouse
{411,51,24.00000f,true}, // LasersHead
{462,51,24.00000f,true}, // WhistleFeet
{513,51,24.00000f,true}, // WhistleHouse
{564,51,24.00000f,true}, // WhistleHead
{615,17,24.00000f,true}, // PantFeet
{632,17,24.00000f,true}, // PantHouse
{649,17,24.00000f,true}, // PantHead
{666,16,24.00000f,true}, // PantOutFeet
{682,16,24.00000f,true}, // PantOutHouse
{698,16,24.00000f,true}, // PantOutHead
{714,18,24.00000f,true}, // IntroLoopTop
{732,17,24.00000f,true}, // SpitTop
{749,10,24.00000f,true}, // FeathersInHead
{759,9,24.00000f,true}, // FeathersHead
{768,3,24.00000f,true}, // FeathersOutHead
{771,57,24.00000f,true}, // Death
{828,57,24.00000f,true}, // DeathLeft
{885,57,24.00000f,true}, // DeathBottom
{942,57,24.00000f,true}, // DeathBack
{999,57,24.00000f,true}, // DeathTop
{1056,57,24.00000f,true}, // DeathFront
{1113,57,24.00000f,true}, // DeathRight
{1170,8,24.00000f,true}, // BedIdleHead
{1178,1,24.00000f,true}, // BedNineHead
{1179,2,24.00000f,true}, // BedMiddleHead
{1181,5,24.00000f,true}, // BedEndHead
{1186,8,24.00000f,false}, // DumpInHead
{1194,8,24.00000f,true}, // DumpHead
{1202,8,24.00000f,true}, // DumpTop
{1210,8,24.00000f,true}, // DumpPostHead
{1218,8,24.00000f,true}, // DumpPostTop
{1226,7,24.00000f,false}, // DumpOutHead
{1233,18,24.00000f,false}, // HeartInHead
{1251,8,24.00000f,true}, // HeartLoopHead
{1259,8,24.00000f,true}, // HeartLoopTop
{1267,9,24.00000f,true}, // HeartOutHead
{1276,16,24.00000f,true}, // BedDeathHead
{1292,16,24.00000f,true}, // Salt
{1308,16,24.00000f,true}, // Pepper
{1324,22,24.00000f,true}, // NurseLThrow
{1346,22,24.00000f,true}, // NurseRThrow
{1368,16,24.00000f,true}, // NurseL
{1384,16,24.00000f,true}, // NurseR
{1400,9,24.00000f,false}, // NurseSpit
{1409,12,24.00000f,false}, // HeartSpit
{1421,9,24.00000f,true}, // Heart
{1430,9,24.00000f,true}, // Mouth
{1439,10,24.00000f,true}, // MouthAttack
{1449,16,24.00000f,true}, // Son
{1465,6,24.00000f,true}, // SonTurn
{1471,20,24.00000f,true}, // SonShoot
{1491,8,24.00000f,true}, // SonDie
{1499,4,24.00000f,true}, // SonDead
{1503,31,24.00000f,true}, // OrbitEgg
{1534,9,24.00000f,true}, // OrbitPop
{1543,8,24.00000f,true}, // SonLaser
{1551,12,24.00000f,true}, // EggA
{1563,12,24.00000f,true}, // EggB
{1575,12,24.00000f,true}, // EggC
{1587,16,24.00000f,true}, // EggBreak
{1603,3,24.00000f,true}, // ShellA
{1606,3,24.00000f,true}, // ShellB
{1609,3,24.00000f,true}, // ShellC
{1612,12,24.00000f,true}, // CannonDust
{1624,8,24.00000f,true}, // Feather
{1632,16,24.00000f,true}, // Bird
{1648,17,24.00000f,true}, // PinkBird
{1665,11,24.00000f,true}, // BirdPop
{1676,11,24.00000f,true}, // PinkPop
{1687,32,24.00000f,true}, // Pill
{1719,32,24.00000f,true}, // PinkPill
{1751,8,24.00000f,true}, // YellowHalf
{1759,8,24.00000f,true}, // BlueHalf
{1767,8,24.00000f,true}, // LightHalf
{1775,8,24.00000f,true}, // DarkHalf
{1783,8,24.00000f,true}, // Apple
{1791,16,24.00000f,true}, // Boot
{1807,9,24.00000f,true}, // Fish
{1816,16,24.00000f,true}, // PinkBoot
{1832,11,24.00000f,true}, // SmokeBack
{1843,18,24.00000f,true}, // SmokeFront
{1861,6,24.00000f,true}, // Cannon
{1867,8,24.00000f,true}, // HeartShot
{1875,9,24.00000f,true}, // HeartSmoke
{1884,13,24.00000f,true}, // HeartPuff
{1897,7,24.00000f,true}, // PuffA
{1904,7,24.00000f,true}, // PuffB
{1911,7,24.00000f,true}, // PuffC
{1918,4,24.00000f,true}, // ShrinkFx
{1922,20,24.00000f,true}, // Magnet
{1942,20,24.00000f,true}, // MagnetZap
{1962,17,24.00000f,true}, // MagnetPop
{1979,19,24.00000f,false}, // MagnetTrailA
{1998,17,24.00000f,false}, // MagnetTrailB
{2015,19,24.00000f,false}, // MagnetTrailC
{2034,14,24.00000f,false}, // MagnetTrailD
{2048,17,24.00000f,false}, // MagnetTrailE
{2065,16,24.00000f,false}, // MagnetTrailF
{2081,15,24.00000f,false}, // ExSpark
{2096,4,24.00000f,true}, // SmallDeathA
{2100,4,24.00000f,true}, // SmallDeathB
{2104,7,24.00000f,true}, // Bomb
{2111,14,24.00000f,true}, // Blast
{2125,14,24.00000f,true}, // BlastDust
{2139,4,24.00000f,true}, // GrowFx
{2143,11,24.00000f,true}, // HitDust
{2154,9,24.00000f,true}, // HitSpark
{2163,9,24.00000f,true}, // ParrySpark
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace wally_bg {
constexpr int pages = 4;
enum Clip { L8A, L8B, L7A, L7B, L6A, L6B, L5A, L5B, L4A, L4B, L3A, L3B, L2A, L2B, L1A, L1B, Portrait };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // L8A
{1,1,12.00000f,true}, // L8B
{2,1,12.00000f,true}, // L7A
{3,1,12.00000f,true}, // L7B
{4,1,12.00000f,true}, // L6A
{5,1,12.00000f,true}, // L6B
{6,1,12.00000f,true}, // L5A
{7,1,12.00000f,true}, // L5B
{8,1,12.00000f,true}, // L4A
{9,1,12.00000f,true}, // L4B
{10,1,12.00000f,true}, // L3A
{11,1,12.00000f,true}, // L3B
{12,1,12.00000f,true}, // L2A
{13,1,12.00000f,true}, // L2B
{14,1,12.00000f,true}, // L1A
{15,1,12.00000f,true}, // L1B
{16,3,12.00000f,true}, // Portrait
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace wally_plane {
// Primera hoja de cada grupo; las del super, a 1/4, van al final.
constexpr int common = 42, cuphead = 44, mugman = 47, super = 50;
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
namespace wally_tab {
constexpr unsigned bytes = 78568;
// Reparte la memoria donde se leyo assets/wally.tab.
inline void use(const unsigned char* at) {
    wally_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    wally_art::parts = reinterpret_cast<const SpritePart*>(at + 30408);
    wally_art::first = reinterpret_cast<const uint16_t*>(at + 63196);
    wally_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 67540);
    wally_bg::parts = reinterpret_cast<const SpritePart*>(at + 67806);
    wally_bg::first = reinterpret_cast<const uint16_t*>(at + 68870);
    wally_plane::main_frames = reinterpret_cast<const SpriteFrame*>(at + 68908);
    wally_plane::mug_frames = reinterpret_cast<const SpriteFrame*>(at + 72310);
    wally_plane::extra_frames = reinterpret_cast<const SpriteFrame*>(at + 75712);
    wally_plane::parry_frames = reinterpret_cast<const SpriteFrame*>(at + 78526);
}
}
