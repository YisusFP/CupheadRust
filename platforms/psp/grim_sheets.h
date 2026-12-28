#pragma once
// platforms/psp/pack_grim.py. Include atlas_types.h first.
namespace grim_art {
constexpr int pages = 52;
enum Clip { Intro, Idle, PeashotIn, PeashotIdle, PeashotOut, MeteorStart, MeteorLoop, MeteorEnd, MeteorAttack, MeteorBack, MeteorOut, SideFly, SideLand, SideMain, SideBurn, Heads, HeadsBurn, HeadTop, HeadLow, Zinger, EyeRings, EyeSmokeA, EyeSmokeB, Dash, Tail, Meteor, MeteorSmoke, Ring, PinkRing, LandTop, MainTop, BurnTop, BurnBack, TongueIn, Tongue, FireStart, FireLoop, FireEnd, SmokeStart, SmokeLoop, SmokeEnd, Leader, MarcherA, MarcherB, MarcherC, CrouchStart, CrouchLoop, CrouchEnd, JumpStart, JumpLoop, Body, LowShotUp, LowShotDown, TopShotUp, TopShotDown, WarnOneIn, WarnOne, BlowOneIn, BlowOne, WarnTwoIn, WarnTwo, BlowTwoIn, BlowTwo, TorchOut, FlameStart, Flame, FlameEnd, Spittle, OrbStart, Orb, OrbPop, Spark, CloudAUp, CloudAOn, CloudAOnTop, CloudAOff, CloudAOffTop, CloudADown, CloudADownTop, CloudBUp, CloudBOn, CloudBOnTop, CloudBOff, CloudBOffTop, CloudBDown, CloudBDownTop, CloudCUp, CloudCOn, CloudCOnTop, CloudCOff, CloudCOffTop, CloudCDown, CloudCDownTop };
inline constexpr SpriteAnimDef clips[] = {
{1,50,24.00000f,true}, // Intro
{51,16,24.00000f,true}, // Idle
{67,16,24.00000f,true}, // PeashotIn
{83,16,24.00000f,true}, // PeashotIdle
{99,16,24.00000f,true}, // PeashotOut
{115,8,24.00000f,true}, // MeteorStart
{123,8,24.00000f,true}, // MeteorLoop
{131,4,24.00000f,true}, // MeteorEnd
{135,9,24.00000f,true}, // MeteorAttack
{144,7,24.00000f,true}, // MeteorBack
{151,8,24.00000f,true}, // MeteorOut
{159,10,24.00000f,true}, // SideFly
{169,15,24.00000f,false}, // SideLand
{184,10,24.00000f,true}, // SideMain
{194,8,24.00000f,true}, // SideBurn
{202,36,24.00000f,true}, // Heads
{238,8,24.00000f,true}, // HeadsBurn
{246,36,24.00000f,true}, // HeadTop
{282,36,24.00000f,true}, // HeadLow
{318,13,24.00000f,true}, // Zinger
{331,13,24.00000f,true}, // EyeRings
{344,11,24.00000f,true}, // EyeSmokeA
{355,10,24.00000f,true}, // EyeSmokeB
{365,8,24.00000f,true}, // Dash
{373,12,24.00000f,true}, // Tail
{385,8,24.00000f,true}, // Meteor
{393,35,24.00000f,true}, // MeteorSmoke
{428,8,24.00000f,true}, // Ring
{436,8,24.00000f,true}, // PinkRing
{444,15,24.00000f,false}, // LandTop
{459,10,24.00000f,true}, // MainTop
{469,8,24.00000f,true}, // BurnTop
{477,8,24.00000f,true}, // BurnBack
{485,22,24.00000f,false}, // TongueIn
{507,3,12.00000f,true}, // Tongue
{510,6,24.00000f,false}, // FireStart
{516,6,24.00000f,true}, // FireLoop
{522,7,24.00000f,false}, // FireEnd
{529,6,24.00000f,false}, // SmokeStart
{535,8,24.00000f,true}, // SmokeLoop
{543,7,24.00000f,false}, // SmokeEnd
{550,16,24.00000f,true}, // Leader
{566,20,24.00000f,true}, // MarcherA
{586,16,24.00000f,true}, // MarcherB
{602,12,24.00000f,true}, // MarcherC
{614,6,24.00000f,false}, // CrouchStart
{620,4,24.00000f,true}, // CrouchLoop
{624,2,24.00000f,false}, // CrouchEnd
{626,2,24.00000f,false}, // JumpStart
{628,8,24.00000f,true}, // JumpLoop
{636,19,24.00000f,true}, // Body
{655,14,24.00000f,false}, // LowShotUp
{669,14,24.00000f,false}, // LowShotDown
{683,14,24.00000f,false}, // TopShotUp
{697,14,24.00000f,false}, // TopShotDown
{711,41,24.00000f,false}, // WarnOneIn
{752,2,24.00000f,true}, // WarnOne
{754,28,24.00000f,true}, // BlowOneIn
{782,2,24.00000f,true}, // BlowOne
{784,16,24.00000f,true}, // WarnTwoIn
{800,2,24.00000f,true}, // WarnTwo
{802,24,24.00000f,true}, // BlowTwoIn
{826,2,24.00000f,true}, // BlowTwo
{828,35,24.00000f,false}, // TorchOut
{863,4,24.00000f,false}, // FlameStart
{867,4,24.00000f,true}, // Flame
{871,9,24.00000f,false}, // FlameEnd
{880,17,24.00000f,false}, // Spittle
{897,18,24.00000f,false}, // OrbStart
{915,14,24.00000f,true}, // Orb
{929,8,24.00000f,false}, // OrbPop
{937,16,24.00000f,true}, // Spark
{953,3,12.00000f,true}, // CloudAUp
{956,2,24.00000f,true}, // CloudAOn
{958,2,24.00000f,true}, // CloudAOnTop
{960,7,24.00000f,true}, // CloudAOff
{967,7,24.00000f,true}, // CloudAOffTop
{974,3,12.00000f,true}, // CloudADown
{977,3,12.00000f,true}, // CloudADownTop
{980,3,12.00000f,true}, // CloudBUp
{983,2,24.00000f,true}, // CloudBOn
{985,2,24.00000f,true}, // CloudBOnTop
{987,7,24.00000f,true}, // CloudBOff
{994,7,24.00000f,true}, // CloudBOffTop
{1001,3,12.00000f,true}, // CloudBDown
{1004,3,12.00000f,true}, // CloudBDownTop
{1007,3,12.00000f,true}, // CloudCUp
{1010,2,24.00000f,true}, // CloudCOn
{1012,2,24.00000f,true}, // CloudCOnTop
{1014,7,24.00000f,true}, // CloudCOff
{1021,7,24.00000f,true}, // CloudCOffTop
{1028,3,12.00000f,true}, // CloudCDown
{1031,3,12.00000f,true}, // CloudCDownTop
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace grim_bg {
constexpr int pages = 32;
enum Clip { Grow, SkyA, SkyB, Far5A, Far5B, Far4A, Far4B, Far3A, Far3B, Far2A, Far2B, Far1A, Far1B, Near3A, Near3B, Near2A, Near2B, Near1A, Near1B, NightSkyA, NightSkyB, NightSkyFlashOneA, NightSkyFlashOneB, NightSkyFlashTwoA, NightSkyFlashTwoB, NightFar4A, NightFar4B, NightFar4FlashOneA, NightFar4FlashOneB, NightFar4FlashTwoA, NightFar4FlashTwoB, NightFar5A, NightFar5B, NightFar5FlashOneA, NightFar5FlashOneB, NightFar5FlashTwoA, NightFar5FlashTwoB, NightNear3A, NightNear3B, NightNear3FlashOneA, NightNear3FlashOneB, NightNear3FlashTwoA, NightNear3FlashTwoB, NightNear2A, NightNear2B, NightNear2FlashOneA, NightNear2FlashOneB, NightNear2FlashTwoA, NightNear2FlashTwoB, NightNear1A, NightNear1B, NightNear1FlashOneA, NightNear1FlashOneB, NightNear1FlashTwoA, NightNear1FlashTwoB, SpireA, SpireB, SpireC, SpireD, DarkSpireA, DarkSpireB, DarkSpireC, DarkSpireD, RainBack, RainFront, RainNear, BoltA, BoltB, BoltC, BoltD, BoltE, BoltF, BoltG, BoltH, BoltI, BoltJ, Portrait };
inline constexpr SpriteAnimDef clips[] = {
{1,63,24.00000f,true}, // Grow
{64,1,12.00000f,true}, // SkyA
{65,1,12.00000f,true}, // SkyB
{66,1,12.00000f,true}, // Far5A
{67,1,12.00000f,true}, // Far5B
{68,1,12.00000f,true}, // Far4A
{69,1,12.00000f,true}, // Far4B
{70,1,12.00000f,true}, // Far3A
{71,1,12.00000f,true}, // Far3B
{72,1,12.00000f,true}, // Far2A
{73,1,12.00000f,true}, // Far2B
{74,1,12.00000f,true}, // Far1A
{75,1,12.00000f,true}, // Far1B
{76,1,12.00000f,true}, // Near3A
{77,1,12.00000f,true}, // Near3B
{78,1,12.00000f,true}, // Near2A
{79,1,12.00000f,true}, // Near2B
{80,1,12.00000f,true}, // Near1A
{81,1,12.00000f,true}, // Near1B
{82,1,12.00000f,true}, // NightSkyA
{83,1,12.00000f,true}, // NightSkyB
{0,1,12.00000f,true}, // NightSkyFlashOneA
{0,1,12.00000f,true}, // NightSkyFlashOneB
{0,1,12.00000f,true}, // NightSkyFlashTwoA
{0,1,12.00000f,true}, // NightSkyFlashTwoB
{84,1,12.00000f,true}, // NightFar4A
{85,1,12.00000f,true}, // NightFar4B
{0,1,12.00000f,true}, // NightFar4FlashOneA
{0,1,12.00000f,true}, // NightFar4FlashOneB
{0,1,12.00000f,true}, // NightFar4FlashTwoA
{0,1,12.00000f,true}, // NightFar4FlashTwoB
{86,1,12.00000f,true}, // NightFar5A
{87,1,12.00000f,true}, // NightFar5B
{0,1,12.00000f,true}, // NightFar5FlashOneA
{0,1,12.00000f,true}, // NightFar5FlashOneB
{0,1,12.00000f,true}, // NightFar5FlashTwoA
{0,1,12.00000f,true}, // NightFar5FlashTwoB
{88,1,12.00000f,true}, // NightNear3A
{89,1,12.00000f,true}, // NightNear3B
{0,1,12.00000f,true}, // NightNear3FlashOneA
{0,1,12.00000f,true}, // NightNear3FlashOneB
{0,1,12.00000f,true}, // NightNear3FlashTwoA
{0,1,12.00000f,true}, // NightNear3FlashTwoB
{90,1,12.00000f,true}, // NightNear2A
{91,1,12.00000f,true}, // NightNear2B
{0,1,12.00000f,true}, // NightNear2FlashOneA
{0,1,12.00000f,true}, // NightNear2FlashOneB
{0,1,12.00000f,true}, // NightNear2FlashTwoA
{0,1,12.00000f,true}, // NightNear2FlashTwoB
{92,1,12.00000f,true}, // NightNear1A
{93,1,12.00000f,true}, // NightNear1B
{0,1,12.00000f,true}, // NightNear1FlashOneA
{0,1,12.00000f,true}, // NightNear1FlashOneB
{0,1,12.00000f,true}, // NightNear1FlashTwoA
{0,1,12.00000f,true}, // NightNear1FlashTwoB
{94,180,12.00000f,true}, // SpireA
{274,180,12.00000f,true}, // SpireB
{454,180,12.00000f,true}, // SpireC
{634,180,12.00000f,true}, // SpireD
{0,1,12.00000f,true}, // DarkSpireA
{0,1,12.00000f,true}, // DarkSpireB
{0,1,12.00000f,true}, // DarkSpireC
{0,1,12.00000f,true}, // DarkSpireD
{814,7,24.00000f,true}, // RainBack
{0,1,24.00000f,true}, // RainFront
{821,7,24.00000f,true}, // RainNear
{828,1,24.00000f,true}, // BoltA
{829,1,24.00000f,true}, // BoltB
{830,1,24.00000f,true}, // BoltC
{831,4,24.00000f,true}, // BoltD
{835,2,24.00000f,true}, // BoltE
{837,2,24.00000f,true}, // BoltF
{839,3,24.00000f,true}, // BoltG
{842,1,24.00000f,true}, // BoltH
{843,11,24.00000f,true}, // BoltI
{854,8,24.00000f,true}, // BoltJ
{862,3,12.00000f,true}, // Portrait
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
// DarkSpire; las capas de noche (Sky, Far4, Far5, Near3, Near2, Near1) con el primer destello y con el segundo.
inline constexpr PaletteTone night_tones[] = {
{{{0.3634f,0.2335f,0.2112f,-74.8242f},{0.1700f,0.4159f,0.2235f,-74.7647f},{0.1611f,0.2272f,0.4188f,-74.6603f}}}, // la torre de noche
{{{0.6329f,0.1621f,-0.0093f,33.3377f},{0.1692f,0.6144f,0.0240f,28.6172f},{-0.0055f,-0.0007f,0.8024f,50.2227f}}}, // NightSky con FlashOne
{{{0.2880f,0.2478f,0.2534f,37.6568f},{0.2196f,0.2360f,0.3263f,33.8688f},{0.1902f,0.1938f,0.4312f,51.7347f}}}, // NightFar4 con FlashOne
{{{0.2820f,0.2860f,0.2207f,36.9902f},{0.2634f,0.4178f,0.1010f,35.4124f},{0.1937f,0.1255f,0.4819f,53.3774f}}}, // NightFar5 con FlashOne
{{{0.0540f,0.0532f,0.0532f,18.2325f},{0.0868f,0.0873f,0.0873f,-3.7906f},{0.1077f,0.1086f,0.1086f,-18.5984f}}}, // NightNear3 con FlashOne
{{{0.0448f,0.0490f,0.0490f,19.7499f},{0.0974f,0.0943f,0.0943f,-8.5860f},{0.1259f,0.1140f,0.1140f,-22.1013f}}}, // NightNear2 con FlashOne
{{{0.3398f,0.3220f,0.3220f,2.2256f},{0.3325f,0.3254f,0.3254f,2.3138f},{0.3325f,0.3254f,0.3254f,2.3138f}}}, // NightNear1 con FlashOne
{{{0.3942f,0.1013f,-0.0040f,83.3708f},{0.1071f,0.3813f,0.0170f,71.7905f},{0.0006f,-0.0060f,0.5034f,125.4650f}}}, // NightSky con FlashTwo
{{{0.2457f,0.1891f,0.2526f,57.1305f},{0.1951f,0.2048f,0.2805f,51.8610f},{0.1711f,0.1713f,0.3738f,77.5378f}}}, // NightFar4 con FlashTwo
{{{0.2575f,0.2363f,0.1950f,56.4574f},{0.2246f,0.3705f,0.0915f,52.5952f},{0.1790f,0.1278f,0.3944f,79.1005f}}}, // NightFar5 con FlashTwo
{{{0.0313f,0.0311f,0.0311f,5.8354f},{0.0433f,0.0433f,0.0433f,-2.7856f},{0.0558f,0.0564f,0.0564f,-11.2017f}}}, // NightNear3 con FlashTwo
{{{0.0481f,0.0457f,0.0457f,-1.4851f},{0.0480f,0.0451f,0.0451f,-4.5299f},{0.0582f,0.0423f,0.0423f,-6.5172f}}}, // NightNear2 con FlashTwo
{{{0.0129f,0.0238f,0.0238f,7.8476f},{0.0296f,0.0287f,0.0287f,2.8843f},{0.0528f,0.0626f,0.0626f,-8.9471f}}}, // NightNear1 con FlashTwo
};
}
namespace grim_tab {
constexpr unsigned bytes = 77410;
// Reparte la memoria donde se leyo assets/grim.tab.
inline void use(const unsigned char* at) {
    grim_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    grim_art::parts = reinterpret_cast<const SpritePart*>(at + 14476);
    grim_art::first = reinterpret_cast<const uint16_t*>(at + 43386);
    grim_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 45454);
    grim_bg::parts = reinterpret_cast<const SpritePart*>(at + 57564);
    grim_bg::first = reinterpret_cast<const uint16_t*>(at + 75680);
}
}
