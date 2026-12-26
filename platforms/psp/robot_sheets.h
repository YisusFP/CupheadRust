#pragma once
// platforms/psp/pack_robot.py. Include atlas_types.h first.
namespace robot_art {
constexpr int pages = 61;
constexpr int half_pages = 43; // Desde esta, a la mitad.
enum Clip { SmokeA, SmokeB, PuffA, PuffB, PuffC, ShrinkFx, PlaneMagnet, MagnetZap, MagnetPop, MagnetTrailA, MagnetTrailB, MagnetTrailC, MagnetTrailD, MagnetTrailE, MagnetTrailF, ExSpark, SmallDeathA, SmallDeathB, PlaneBomb, Blast, BlastDust, GrowFx, HitDust, HitSpark, ParrySpark, Bomb, BombBlast, BoilA, BoilB, Ignition, GumHold, IntroEnd, Gum, ManBrow, ManHide, WalkWaist, WalkTorso, WalkTorsoTop, WalkHose, WalkHead, WalkHeadTop, FrWalk, FrTrans, FrPanic, FrExtend, FrSlow, FrFast, BkWalk, BkTrans, BkPanic, BkExtend, BkSlow, BkFast, PortIdle, PortClose, PortOpen, PortDamTop, PortDam, HatchOpen, HatchClose, HatchA, HatchB, HatchC, HatchDamTop, HatchDam, HeadAngry, HeadTrans, HeadIdle, HeadShoot, HeadDeath, CannonSmoke, CannonSmokeBack, BeamCharge, BeamWarnStart, BeamWarn, BeamStart, Beam, BeamFade, HeartIntro, Heart, HeartBreak, DeathDance, DeathFall, HeliSmall, HitTop, HitLow, Magnet, MagnetLines, TwistEnter, TwistExit, TwistShootA, TwistShootB, TwistyShot, Bolt, Nut, Bot, BotPoof, BotPieceA, BotPieceB, BotPieceC, OrbBack, OrbTop, OrbPinkBack, OrbPinkTop, SparkTopIn, SparkBtmIn, SparkTop, SparkBtm, OrbLaserIn, OrbLaser, OrbLaserB, OrbLaserOut, Heli, InvIntro, InvEyeSpin, InvPause, InvIntroEnd, InvIdle, InvAttack, RedStart, RedEnd, RedGem, RedFxIntro, RedFxLoop, RedFxEnd, BlueStart, BlueEnd, BlueGem, BlueFxIntro, BlueFxLoop, BlueFxEnd, ShotRed, ShotBlue, ShotPink, InvDeath, InvDeathGem, InvDeathLoop, Wall, WallFlame, WallZap };
inline constexpr SpriteAnimDef clips[] = {
{0,21,24.00000f,true}, // SmokeA
{21,18,24.00000f,true}, // SmokeB
{39,7,24.00000f,true}, // PuffA
{46,7,24.00000f,true}, // PuffB
{53,7,24.00000f,true}, // PuffC
{60,4,24.00000f,true}, // ShrinkFx
{64,20,24.00000f,true}, // PlaneMagnet
{84,20,24.00000f,true}, // MagnetZap
{104,17,24.00000f,true}, // MagnetPop
{121,19,24.00000f,false}, // MagnetTrailA
{140,17,24.00000f,false}, // MagnetTrailB
{157,19,24.00000f,false}, // MagnetTrailC
{176,14,24.00000f,false}, // MagnetTrailD
{190,17,24.00000f,false}, // MagnetTrailE
{207,16,24.00000f,false}, // MagnetTrailF
{223,15,24.00000f,false}, // ExSpark
{238,4,24.00000f,true}, // SmallDeathA
{242,4,24.00000f,true}, // SmallDeathB
{246,7,24.00000f,true}, // PlaneBomb
{253,14,24.00000f,true}, // Blast
{267,14,24.00000f,true}, // BlastDust
{281,4,24.00000f,true}, // GrowFx
{285,11,24.00000f,true}, // HitDust
{296,9,24.00000f,true}, // HitSpark
{305,9,24.00000f,true}, // ParrySpark
{314,4,24.00000f,true}, // Bomb
{318,15,24.00000f,false}, // BombBlast
{333,3,12.00000f,true}, // BoilA
{336,3,12.00000f,true}, // BoilB
{339,11,24.00000f,false}, // Ignition
{350,3,12.00000f,true}, // GumHold
{353,4,24.00000f,false}, // IntroEnd
{357,16,24.00000f,true}, // Gum
{373,28,24.00000f,true}, // ManBrow
{401,5,24.00000f,true}, // ManHide
{406,3,12.00000f,true}, // WalkWaist
{409,24,24.00000f,true}, // WalkTorso
{433,24,24.00000f,true}, // WalkTorsoTop
{457,24,24.00000f,true}, // WalkHose
{481,24,24.00000f,true}, // WalkHead
{505,24,24.00000f,true}, // WalkHeadTop
{529,24,24.00000f,true}, // FrWalk
{553,3,24.00000f,true}, // FrTrans
{556,48,24.00000f,true}, // FrPanic
{604,8,24.00000f,true}, // FrExtend
{612,8,24.00000f,true}, // FrSlow
{620,4,24.00000f,true}, // FrFast
{624,24,24.00000f,true}, // BkWalk
{648,3,24.00000f,true}, // BkTrans
{651,48,24.00000f,true}, // BkPanic
{699,8,24.00000f,true}, // BkExtend
{707,8,24.00000f,true}, // BkSlow
{715,4,24.00000f,true}, // BkFast
{719,24,24.00000f,true}, // PortIdle
{743,5,24.00000f,false}, // PortClose
{748,7,24.00000f,false}, // PortOpen
{755,24,24.00000f,true}, // PortDamTop
{779,24,24.00000f,true}, // PortDam
{803,7,24.00000f,false}, // HatchOpen
{810,7,24.00000f,false}, // HatchClose
{817,24,24.00000f,true}, // HatchA
{841,24,24.00000f,true}, // HatchB
{865,24,24.00000f,true}, // HatchC
{889,24,24.00000f,true}, // HatchDamTop
{913,24,24.00000f,true}, // HatchDam
{937,35,24.00000f,true}, // HeadAngry
{972,7,24.00000f,true}, // HeadTrans
{979,12,24.00000f,true}, // HeadIdle
{991,10,24.00000f,true}, // HeadShoot
{1001,5,24.00000f,true}, // HeadDeath
{1006,18,24.00000f,true}, // CannonSmoke
{1024,18,24.00000f,true}, // CannonSmokeBack
{1042,12,24.00000f,true}, // BeamCharge
{1054,6,24.00000f,true}, // BeamWarnStart
{1060,3,24.00000f,true}, // BeamWarn
{1063,3,24.00000f,true}, // BeamStart
{1066,24,24.00000f,true}, // Beam
{1090,24,24.00000f,true}, // BeamFade
{1114,24,24.00000f,true}, // HeartIntro
{1138,24,24.00000f,true}, // Heart
{1162,24,24.00000f,true}, // HeartBreak
{1186,4,24.00000f,true}, // DeathDance
{1190,14,24.00000f,false}, // DeathFall
{1204,16,24.00000f,true}, // HeliSmall
{1220,1,12.00000f,true}, // HitTop
{1221,1,12.00000f,true}, // HitLow
{1222,17,24.00000f,true}, // Magnet
{1239,12,24.00000f,true}, // MagnetLines
{1251,16,24.00000f,true}, // TwistEnter
{1267,16,24.00000f,true}, // TwistExit
{1283,6,24.00000f,true}, // TwistShootA
{1289,6,24.00000f,true}, // TwistShootB
{1295,6,24.00000f,true}, // TwistyShot
{1301,16,24.00000f,true}, // Bolt
{1317,8,24.00000f,true}, // Nut
{1325,8,24.00000f,true}, // Bot
{1333,17,24.00000f,true}, // BotPoof
{1350,8,24.00000f,true}, // BotPieceA
{1358,8,24.00000f,true}, // BotPieceB
{1366,8,24.00000f,true}, // BotPieceC
{1374,16,24.00000f,true}, // OrbBack
{1390,16,24.00000f,true}, // OrbTop
{1406,16,24.00000f,true}, // OrbPinkBack
{1422,16,24.00000f,true}, // OrbPinkTop
{1438,4,24.00000f,true}, // SparkTopIn
{1442,4,24.00000f,true}, // SparkBtmIn
{1446,4,24.00000f,true}, // SparkTop
{1450,4,24.00000f,true}, // SparkBtm
{1454,4,24.00000f,true}, // OrbLaserIn
{1458,8,24.00000f,true}, // OrbLaser
{1466,8,24.00000f,true}, // OrbLaserB
{1474,3,24.00000f,true}, // OrbLaserOut
{1477,16,24.00000f,true}, // Heli
{1493,6,24.00000f,true}, // InvIntro
{1499,14,24.00000f,true}, // InvEyeSpin
{1513,6,24.00000f,true}, // InvPause
{1519,4,24.00000f,true}, // InvIntroEnd
{1523,16,24.00000f,true}, // InvIdle
{1539,16,24.00000f,true}, // InvAttack
{1555,9,24.00000f,true}, // RedStart
{1564,9,24.00000f,true}, // RedEnd
{1573,8,24.00000f,true}, // RedGem
{1581,3,24.00000f,false}, // RedFxIntro
{1584,16,24.00000f,true}, // RedFxLoop
{1600,5,24.00000f,false}, // RedFxEnd
{1605,9,24.00000f,true}, // BlueStart
{1614,9,24.00000f,true}, // BlueEnd
{1623,8,24.00000f,true}, // BlueGem
{1631,3,24.00000f,false}, // BlueFxIntro
{1634,16,24.00000f,true}, // BlueFxLoop
{1650,5,24.00000f,false}, // BlueFxEnd
{1655,20,24.00000f,true}, // ShotRed
{1675,20,24.00000f,true}, // ShotBlue
{1695,20,24.00000f,true}, // ShotPink
{1715,24,24.00000f,false}, // InvDeath
{1739,24,24.00000f,false}, // InvDeathGem
{1763,7,24.00000f,true}, // InvDeathLoop
{1770,18,24.00000f,true}, // Wall
{1788,18,24.00000f,true}, // WallFlame
{1806,18,24.00000f,true}, // WallZap
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace robot_bg {
constexpr int pages = 7;
constexpr int half_pages = 6; // Desde esta, a la mitad.
enum Clip { Sky, Clouds4, Clouds3, Clouds2, Clouds1, Hills, Fence, FarFog, CraneFront, MauveFog, MidPiles, FgCrane, FarCity, MidCity, CloseCity, CraneBack, Junk, FgFog, FgMisc, Portrait };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // Sky
{1,1,12.00000f,true}, // Clouds4
{2,1,12.00000f,true}, // Clouds3
{3,1,12.00000f,true}, // Clouds2
{4,1,12.00000f,true}, // Clouds1
{5,1,12.00000f,true}, // Hills
{6,1,12.00000f,true}, // Fence
{7,1,12.00000f,true}, // FarFog
{8,1,12.00000f,true}, // CraneFront
{9,1,12.00000f,true}, // MauveFog
{10,1,12.00000f,true}, // MidPiles
{11,1,12.00000f,true}, // FgCrane
{12,4,12.00000f,true}, // FarCity
{16,4,12.00000f,true}, // MidCity
{20,4,12.00000f,true}, // CloseCity
{24,1,12.00000f,true}, // CraneBack
{25,6,12.00000f,true}, // Junk
{31,2,12.00000f,true}, // FgFog
{33,8,12.00000f,true}, // FgMisc
{41,3,12.00000f,true}, // Portrait
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace robot_plane {
// Primera hoja de cada grupo; las del super, a 1/4, van al final.
constexpr int common = 47, cuphead = 49, mugman = 52, super = 55;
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
namespace robot_tab {
constexpr unsigned bytes = 72616;
// Reparte la memoria donde se leyo assets/robot.tab.
inline void use(const unsigned char* at) {
    robot_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    robot_art::parts = reinterpret_cast<const SpritePart*>(at + 25536);
    robot_art::first = reinterpret_cast<const uint16_t*>(at + 56588);
    robot_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 60236);
    robot_bg::parts = reinterpret_cast<const SpritePart*>(at + 60852);
    robot_bg::first = reinterpret_cast<const uint16_t*>(at + 62868);
    robot_plane::main_frames = reinterpret_cast<const SpriteFrame*>(at + 62956);
    robot_plane::mug_frames = reinterpret_cast<const SpriteFrame*>(at + 66358);
    robot_plane::extra_frames = reinterpret_cast<const SpriteFrame*>(at + 69760);
    robot_plane::parry_frames = reinterpret_cast<const SpriteFrame*>(at + 72574);
}
}
