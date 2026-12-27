#pragma once
// platforms/psp/pack_train.py. Include atlas_types.h first.
namespace train_art {
constexpr int pages = 51;
enum Clip { Caboose, CabooseWindows, CabooseWheels, CabooseShadow, Car, CarWindows, CarShadow, CarBrokenA, CarBrokenABack, CarBrokenB, CarBrokenBBack, RiderAA, RiderBA, RiderCA, RiderAB, RiderBB, RiderCB, CarCannons, CarCannonsBack, PlateFront, PlateSideA, PlateSideB, SignA, SignB, CartTop, CartBottom, CartWheels, CartShadow, ValveOn, ValveSpin, ValveLines, SparkA, SparkB, SparkC, Pumpkin, Portrait, PumpkinDie, Brick, BrickFall, BrickDie, ExplodeA, ExplodeB, SpecterIntro, SpecterIdle, SpecterAttackStart, SpecterAttack, SpecterAttackEnd, SpecterDeath, Eye, EyeDie, EyeBounce, HeadIntro, HeadIntroTop, HeadIdle, HeadIdleTop, HeadOut, HeadDeath, HeadDeathLoop, HandIdle, HandIntro, HandSlap, HandSlapTop, HandHold, HandHoldTop, HandOut, HandOutTop, HandDeath, SlapFx, SlapFxBack, GhoulIntro, GhoulIdle, GhoulIdleTop, GhoulStart, GhoulStartTop, GhoulEnd, GhoulEndTop, GhoulCharge, GhoulRelease, GhoulNeck, GhoulHead, GhoulHeadTop, GhoulDieNeck, GhoulDieHead, ZapStart, SineStart, BoltDustStart, ZapLoop, SineLoop, BoltDustLoop, ZapEnd, SineEnd, BoltDustEnd, BoltFlame, BoltSpark, BurstA, BurstB, CannonL, CannonLShoot, CannonM, CannonMShoot, CannonR, CannonRShoot, CannonSmoke, GhostIntro, Ghost, GhostDie, Skull, SkullDie, CarEngine, CarEngineTop, CarEngineWheels, CarEngineBackWheels, CarEngineShadow, RunDustA, RunDustB, RunDustC, CarEngineRage, CarEngineSteam, Run, RunAttack, RunBack, RunBackAttack, RunCover, RunCoverAttack, TailOn, TailOnAttack, TailOff, TailOffAttack, Die, DieBack, DoorOpening, DoorOpen, DoorClosing, DoorClosed, HeartIdle, HeartHit, FireSmallOpen, FireSmall, FireSmallClose, FireLargeOpen, FireLarge, FireLargeClose, FireSpawn, NoseSmoke, Fire, FireDieA, FireTrailA, BombDustA, FireDieB, FireTrailB, BombDustB, Bomb, BombRoll };
inline constexpr SpriteAnimDef clips[] = {
{0,3,12.00000f,true}, // Caboose
{3,3,12.00000f,true}, // CabooseWindows
{6,8,24.00000f,true}, // CabooseWheels
{14,1,12.00000f,true}, // CabooseShadow
{15,3,12.00000f,true}, // Car
{18,3,12.00000f,true}, // CarWindows
{21,1,12.00000f,true}, // CarShadow
{22,3,12.00000f,true}, // CarBrokenA
{25,3,12.00000f,true}, // CarBrokenABack
{28,3,12.00000f,true}, // CarBrokenB
{31,3,12.00000f,true}, // CarBrokenBBack
{34,3,12.00000f,true}, // RiderAA
{37,3,12.00000f,true}, // RiderBA
{40,3,12.00000f,true}, // RiderCA
{43,3,12.00000f,true}, // RiderAB
{46,3,12.00000f,true}, // RiderBB
{49,3,12.00000f,true}, // RiderCB
{52,3,12.00000f,true}, // CarCannons
{55,3,12.00000f,true}, // CarCannonsBack
{58,3,12.00000f,true}, // PlateFront
{61,3,12.00000f,true}, // PlateSideA
{64,3,12.00000f,true}, // PlateSideB
{67,3,12.00000f,true}, // SignA
{70,3,12.00000f,true}, // SignB
{73,8,24.00000f,true}, // CartTop
{81,8,24.00000f,true}, // CartBottom
{89,8,24.00000f,true}, // CartWheels
{97,1,12.00000f,true}, // CartShadow
{98,3,24.00000f,true}, // ValveOn
{101,8,24.00000f,true}, // ValveSpin
{109,9,24.00000f,true}, // ValveLines
{118,26,24.00000f,false}, // SparkA
{144,25,24.00000f,false}, // SparkB
{169,28,24.00000f,false}, // SparkC
{197,11,24.00000f,true}, // Pumpkin
{208,4,12.00000f,true}, // Portrait
{212,10,24.00000f,false}, // PumpkinDie
{222,3,24.00000f,true}, // Brick
{225,8,24.00000f,true}, // BrickFall
{233,9,24.00000f,false}, // BrickDie
{242,14,24.00000f,false}, // ExplodeA
{256,16,24.00000f,false}, // ExplodeB
{272,52,24.00000f,false}, // SpecterIntro
{324,18,24.00000f,true}, // SpecterIdle
{342,7,24.00000f,false}, // SpecterAttackStart
{349,24,24.00000f,true}, // SpecterAttack
{373,7,24.00000f,false}, // SpecterAttackEnd
{380,49,24.00000f,true}, // SpecterDeath
{429,13,24.00000f,true}, // Eye
{442,10,24.00000f,false}, // EyeDie
{452,8,24.00000f,false}, // EyeBounce
{460,62,24.00000f,false}, // HeadIntro
{522,62,24.00000f,false}, // HeadIntroTop
{584,30,24.00000f,true}, // HeadIdle
{614,30,24.00000f,true}, // HeadIdleTop
{644,14,24.00000f,false}, // HeadOut
{658,75,24.00000f,false}, // HeadDeath
{733,5,24.00000f,true}, // HeadDeathLoop
{738,4,24.00000f,true}, // HandIdle
{742,8,24.00000f,false}, // HandIntro
{750,16,24.00000f,false}, // HandSlap
{766,16,24.00000f,false}, // HandSlapTop
{782,1,24.00000f,true}, // HandHold
{783,1,24.00000f,true}, // HandHoldTop
{784,14,24.00000f,false}, // HandOut
{798,14,24.00000f,false}, // HandOutTop
{812,75,24.00000f,false}, // HandDeath
{887,10,24.00000f,false}, // SlapFx
{897,10,24.00000f,false}, // SlapFxBack
{907,11,24.00000f,false}, // GhoulIntro
{918,43,24.00000f,true}, // GhoulIdle
{961,43,24.00000f,true}, // GhoulIdleTop
{1004,36,24.00000f,false}, // GhoulStart
{1040,36,24.00000f,false}, // GhoulStartTop
{1076,27,24.00000f,false}, // GhoulEnd
{1103,27,24.00000f,false}, // GhoulEndTop
{1130,2,24.00000f,true}, // GhoulCharge
{1132,2,24.00000f,true}, // GhoulRelease
{1134,3,24.00000f,true}, // GhoulNeck
{1137,3,24.00000f,true}, // GhoulHead
{1140,3,24.00000f,true}, // GhoulHeadTop
{1143,45,24.00000f,false}, // GhoulDieNeck
{1188,45,24.00000f,false}, // GhoulDieHead
{1233,3,24.00000f,false}, // ZapStart
{1236,6,24.00000f,false}, // SineStart
{1242,5,24.00000f,false}, // BoltDustStart
{1247,5,24.00000f,true}, // ZapLoop
{1252,8,24.00000f,true}, // SineLoop
{1260,8,24.00000f,true}, // BoltDustLoop
{1268,3,24.00000f,false}, // ZapEnd
{1271,4,24.00000f,false}, // SineEnd
{1275,9,24.00000f,false}, // BoltDustEnd
{1284,18,24.00000f,true}, // BoltFlame
{1302,14,24.00000f,true}, // BoltSpark
{1316,28,24.00000f,true}, // BurstA
{1344,28,24.00000f,true}, // BurstB
{1372,13,24.00000f,true}, // CannonL
{1385,13,24.00000f,false}, // CannonLShoot
{1398,13,24.00000f,true}, // CannonM
{1411,13,24.00000f,false}, // CannonMShoot
{1424,13,24.00000f,true}, // CannonR
{1437,13,24.00000f,false}, // CannonRShoot
{1450,16,24.00000f,false}, // CannonSmoke
{1466,3,12.00000f,true}, // GhostIntro
{1469,12,24.00000f,true}, // Ghost
{1481,8,24.00000f,false}, // GhostDie
{1489,16,24.00000f,true}, // Skull
{1505,9,24.00000f,false}, // SkullDie
{1514,8,24.00000f,true}, // CarEngine
{1522,8,24.00000f,true}, // CarEngineTop
{1530,8,24.00000f,true}, // CarEngineWheels
{1538,8,24.00000f,true}, // CarEngineBackWheels
{1546,1,12.00000f,true}, // CarEngineShadow
{1547,8,24.00000f,false}, // RunDustA
{1555,9,24.00000f,false}, // RunDustB
{1564,8,24.00000f,false}, // RunDustC
{1572,12,24.00000f,true}, // CarEngineRage
{1584,12,24.00000f,false}, // CarEngineSteam
{1596,16,24.00000f,true}, // Run
{1612,16,24.00000f,false}, // RunAttack
{1628,16,24.00000f,true}, // RunBack
{1644,16,24.00000f,false}, // RunBackAttack
{1660,16,24.00000f,true}, // RunCover
{1676,16,24.00000f,false}, // RunCoverAttack
{1692,16,24.00000f,true}, // TailOn
{1708,16,24.00000f,false}, // TailOnAttack
{1724,16,24.00000f,true}, // TailOff
{1740,16,24.00000f,false}, // TailOffAttack
{1756,8,24.00000f,true}, // Die
{1764,8,24.00000f,true}, // DieBack
{1772,16,24.00000f,false}, // DoorOpening
{1788,16,24.00000f,true}, // DoorOpen
{1804,16,24.00000f,false}, // DoorClosing
{1820,16,24.00000f,true}, // DoorClosed
{1836,3,12.00000f,true}, // HeartIdle
{1839,3,24.00000f,true}, // HeartHit
{1842,3,24.00000f,false}, // FireSmallOpen
{1845,16,24.00000f,true}, // FireSmall
{1861,8,24.00000f,false}, // FireSmallClose
{1869,3,24.00000f,false}, // FireLargeOpen
{1872,16,24.00000f,true}, // FireLarge
{1888,8,24.00000f,false}, // FireLargeClose
{1896,10,24.00000f,false}, // FireSpawn
{1906,16,24.00000f,false}, // NoseSmoke
{1922,20,30.00000f,true}, // Fire
{1942,18,24.00000f,false}, // FireDieA
{1960,18,30.00000f,false}, // FireTrailA
{1978,13,24.00000f,false}, // BombDustA
{1991,16,24.00000f,false}, // FireDieB
{2007,16,30.00000f,false}, // FireTrailB
{2023,13,24.00000f,false}, // BombDustB
{2036,8,30.00000f,true}, // Bomb
{2044,4,24.00000f,true}, // BombRoll
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace train_bg {
constexpr int pages = 7;
constexpr int half_pages = 6; // Desde esta, a la mitad.
enum Clip { Bg0013, Bg0012, Bg0011, Bg0010, Bg0009, Bg0008, Bg0007b, Bg0007a, Bg0006, TracksBack, TracksFront };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // Bg0013
{1,1,12.00000f,true}, // Bg0012
{2,1,12.00000f,true}, // Bg0011
{3,1,12.00000f,true}, // Bg0010
{4,1,12.00000f,true}, // Bg0009
{5,1,12.00000f,true}, // Bg0008
{6,1,12.00000f,true}, // Bg0007b
{7,1,12.00000f,true}, // Bg0007a
{8,1,12.00000f,true}, // Bg0006
{9,1,12.00000f,true}, // TracksBack
{10,1,12.00000f,true}, // TracksFront
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
struct Layer { uint8_t clip; uint16_t width; float speed; int16_t order; };
inline constexpr Layer layers[] = {
    {Bg0013, 1432, 0.0f, -999},
    {Bg0012, 2120, 100.0f, -998},
    {Bg0011, 3168, 150.0f, -997},
    {Bg0010, 2200, 200.0f, -996},
    {Bg0009, 976, 300.0f, -995},
    {Bg0008, 4368, 400.0f, -994},
    {Bg0007b, 1024, 500.0f, -993},
    {Bg0007a, 6448, 500.0f, -992},
    {Bg0006, 2584, 600.0f, -991},
    {TracksBack, 944, 600.0f, 0},
    {TracksFront, 944, 600.0f, 2},
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace train_tab {
constexpr unsigned bytes = 65340;
// Reparte la memoria donde se leyo assets/train.tab.
inline void use(const unsigned char* at) {
    train_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    train_art::parts = reinterpret_cast<const SpritePart*>(at + 28672);
    train_art::first = reinterpret_cast<const uint16_t*>(at + 60130);
    train_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 64226);
    train_bg::parts = reinterpret_cast<const SpritePart*>(at + 64380);
    train_bg::first = reinterpret_cast<const uint16_t*>(at + 65318);
}
}
