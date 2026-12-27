#pragma once
// platforms/psp/pack_sally.py. Include atlas_types.h first.
namespace sally_art {
constexpr int pages = 42;
enum Clip { Idle, TakeOff, Up, RollTrans, Roll, Fall, Land, LandTurn, DiveStart, Dive, Kiss, UmbIntro, UmbStart, UmbSpin, UmbEnd, TpOut, TpIn, TpLoop, TpEnd, Intro2, ShadowOut, ShadowIn, Portrait, Die2Start, Die2Ropes, Die2, Die2Hang, Fan, FanStick, FanTilt, FanGone, Heart, HeartIn, IntroWait, Intro1, IntroTop, PriestGone, GroomOhNo, GroomMove, GroomYay, Tada, TadaLoop, GroomCrush, Poof, Crushed, GroomShadow, Priest, Cry, Run, RunEnd, Wave, Drive, MouseRun, MouseHover, MouseLaunch, MouseTrans, MouseSpin, BabyBoy, BabyBoyCry, BabyGirl, BabyGirlCry, Bottle, Ruler, RulerPink, NailDiag, NailUp, PriestSide, PriestUp, NailCry, PriestShake, BottleSmash, RulerBreak, RulerPinkBreak, MouseBreak, MouseSpring, MouseCrank, MouseGear, NunBack, NunDieBack, NunFront, NunDieFront, NunPink, PuppetIdle, PuppetStart, PuppetAttack, PuppetEnd, PuppetDie, AngelIdle, AngelDie, HubbyIdle, HubbyStart, HubbyAttack, HubbyEnd, HubbyDie, BoltA, BoltB, BoltC, Meteor, MeteorSplit, MeteorOpen, Star, StarSpin, SignBolt, SignMeteor, SignWave, Wheel, Trolley, CherubRun, CherubPush, CherubSpin, CherubShadow, Wave3, WaveFeet, WaveShadow, Rose, RosePink, RoseFloor, RoseFloorPink, Brolly, BrollyFloor, BrollyShadow, RoseThrow, RoseThrown, RoseStill, Bird1, Bird2, Bird3, Bird4, Bird5, BoyEnter, BoyBoil, BoyBow, BoyShock, BoyShockBoil, GirlEnter, GirlBoil, GirlBow, GirlShock, GirlShockBoil, FianceEnter, FianceBoil, FianceBow, FianceShock, FianceShockBoil, PriestEnter, PriestBoil, PriestBow, PriestShock, PriestShockBoil, NunEnter, NunBoil, NunBow, NunShock, NunShockBoil };
inline constexpr SpriteAnimDef clips[] = {
{0,12,24.00000f,true}, // Idle
{12,5,24.00000f,true}, // TakeOff
{17,8,24.00000f,true}, // Up
{25,5,24.00000f,true}, // RollTrans
{30,15,24.00000f,true}, // Roll
{45,6,24.00000f,false}, // Fall
{51,7,24.00000f,true}, // Land
{58,7,24.00000f,true}, // LandTurn
{65,3,24.00000f,true}, // DiveStart
{68,4,24.00000f,true}, // Dive
{72,20,24.00000f,true}, // Kiss
{92,9,24.00000f,true}, // UmbIntro
{101,5,24.00000f,true}, // UmbStart
{106,8,24.00000f,true}, // UmbSpin
{114,8,24.00000f,true}, // UmbEnd
{122,21,24.00000f,false}, // TpOut
{143,8,24.00000f,false}, // TpIn
{151,3,24.00000f,true}, // TpLoop
{154,18,24.00000f,false}, // TpEnd
{172,49,24.00000f,true}, // Intro2
{221,7,24.00000f,false}, // ShadowOut
{228,6,24.00000f,false}, // ShadowIn
{234,4,12.00000f,true}, // Portrait
{238,16,24.00000f,false}, // Die2Start
{254,16,24.00000f,false}, // Die2Ropes
{270,8,24.00000f,true}, // Die2
{278,8,24.00000f,true}, // Die2Hang
{286,8,24.00000f,true}, // Fan
{294,16,24.00000f,true}, // FanStick
{310,8,24.00000f,true}, // FanTilt
{318,6,24.00000f,true}, // FanGone
{324,12,30.00000f,true}, // Heart
{336,8,24.00000f,true}, // HeartIn
{344,8,24.00000f,true}, // IntroWait
{352,28,24.00000f,false}, // Intro1
{380,28,24.00000f,false}, // IntroTop
{408,19,24.00000f,false}, // PriestGone
{427,26,24.00000f,true}, // GroomOhNo
{453,19,24.00000f,true}, // GroomMove
{472,14,24.00000f,true}, // GroomYay
{486,12,12.00000f,false}, // Tada
{498,3,12.00000f,true}, // TadaLoop
{501,21,24.00000f,false}, // GroomCrush
{522,28,24.00000f,false}, // Poof
{550,28,24.00000f,false}, // Crushed
{578,3,12.00000f,true}, // GroomShadow
{581,22,12.00000f,true}, // Priest
{603,8,24.00000f,true}, // Cry
{611,36,24.00000f,true}, // Run
{647,10,24.00000f,true}, // RunEnd
{657,6,24.00000f,true}, // Wave
{663,11,24.00000f,false}, // Drive
{674,16,24.00000f,true}, // MouseRun
{690,10,24.00000f,true}, // MouseHover
{700,3,24.00000f,true}, // MouseLaunch
{703,3,24.00000f,true}, // MouseTrans
{706,8,24.00000f,true}, // MouseSpin
{714,15,12.00000f,true}, // BabyBoy
{729,4,12.00000f,true}, // BabyBoyCry
{733,16,24.00000f,true}, // BabyGirl
{749,4,12.00000f,true}, // BabyGirlCry
{753,4,24.00000f,true}, // Bottle
{757,4,24.00000f,true}, // Ruler
{761,4,24.00000f,true}, // RulerPink
{765,37,12.00000f,true}, // NailDiag
{802,36,12.00000f,true}, // NailUp
{838,43,12.00000f,true}, // PriestSide
{881,43,12.00000f,true}, // PriestUp
{924,24,12.00000f,true}, // NailCry
{948,7,12.00000f,true}, // PriestShake
{955,32,24.00000f,false}, // BottleSmash
{987,12,24.00000f,false}, // RulerBreak
{999,12,24.00000f,false}, // RulerPinkBreak
{1011,10,24.00000f,false}, // MouseBreak
{1021,8,24.00000f,true}, // MouseSpring
{1029,4,24.00000f,true}, // MouseCrank
{1033,8,24.00000f,true}, // MouseGear
{1041,20,12.00000f,false}, // NunBack
{1061,17,12.00000f,false}, // NunDieBack
{1078,20,12.00000f,false}, // NunFront
{1098,17,12.00000f,false}, // NunDieFront
{1115,20,12.00000f,false}, // NunPink
{1135,16,12.00000f,true}, // PuppetIdle
{1151,4,12.00000f,true}, // PuppetStart
{1155,2,12.00000f,true}, // PuppetAttack
{1157,3,12.00000f,true}, // PuppetEnd
{1160,16,12.00000f,true}, // PuppetDie
{1176,52,24.00000f,true}, // AngelIdle
{1228,12,24.00000f,true}, // AngelDie
{1240,12,12.00000f,true}, // HubbyIdle
{1252,6,12.00000f,true}, // HubbyStart
{1258,6,12.00000f,true}, // HubbyAttack
{1264,3,12.00000f,true}, // HubbyEnd
{1267,12,12.00000f,true}, // HubbyDie
{1279,12,12.00000f,true}, // BoltA
{1291,12,12.00000f,true}, // BoltB
{1303,12,12.00000f,true}, // BoltC
{1315,18,12.00000f,true}, // Meteor
{1333,5,24.00000f,true}, // MeteorSplit
{1338,12,24.00000f,true}, // MeteorOpen
{1350,4,12.00000f,true}, // Star
{1354,16,12.00000f,true}, // StarSpin
{1370,3,12.00000f,true}, // SignBolt
{1373,3,12.00000f,true}, // SignMeteor
{1376,3,12.00000f,true}, // SignWave
{1379,32,24.00000f,true}, // Wheel
{1411,3,12.00000f,true}, // Trolley
{1414,10,24.00000f,true}, // CherubRun
{1424,38,24.00000f,false}, // CherubPush
{1462,8,24.00000f,true}, // CherubSpin
{1470,10,24.00000f,true}, // CherubShadow
{1480,16,24.00000f,true}, // Wave3
{1496,16,24.00000f,true}, // WaveFeet
{1512,16,24.00000f,true}, // WaveShadow
{1528,8,24.00000f,true}, // Rose
{1536,8,24.00000f,true}, // RosePink
{1544,8,24.00000f,false}, // RoseFloor
{1552,8,24.00000f,false}, // RoseFloorPink
{1560,10,24.00000f,true}, // Brolly
{1570,10,24.00000f,true}, // BrollyFloor
{1580,10,24.00000f,true}, // BrollyShadow
{1590,4,12.00000f,false}, // RoseThrow
{1594,6,12.00000f,false}, // RoseThrown
{1600,1,12.00000f,true}, // RoseStill
{1601,36,24.00000f,true}, // Bird1
{1637,36,24.00000f,true}, // Bird2
{1673,36,24.00000f,true}, // Bird3
{1709,36,24.00000f,true}, // Bird4
{1745,36,24.00000f,true}, // Bird5
{1781,121,24.00000f,false}, // BoyEnter
{1902,3,12.00000f,true}, // BoyBoil
{1905,36,24.00000f,false}, // BoyBow
{1941,4,12.00000f,false}, // BoyShock
{1945,3,12.00000f,true}, // BoyShockBoil
{1948,122,24.00000f,false}, // GirlEnter
{2070,3,12.00000f,true}, // GirlBoil
{2073,37,24.00000f,false}, // GirlBow
{2110,5,12.00000f,false}, // GirlShock
{2115,3,12.00000f,true}, // GirlShockBoil
{2118,117,24.00000f,false}, // FianceEnter
{2235,3,12.00000f,true}, // FianceBoil
{2238,37,24.00000f,false}, // FianceBow
{2275,5,12.00000f,false}, // FianceShock
{2280,3,12.00000f,true}, // FianceShockBoil
{2283,112,24.00000f,false}, // PriestEnter
{2395,3,12.00000f,true}, // PriestBoil
{2398,32,24.00000f,false}, // PriestBow
{2430,4,12.00000f,false}, // PriestShock
{2434,3,12.00000f,true}, // PriestShockBoil
{2437,121,24.00000f,false}, // NunEnter
{2558,3,12.00000f,true}, // NunBoil
{2561,36,24.00000f,false}, // NunBow
{2597,5,12.00000f,false}, // NunShock
{2602,3,12.00000f,true}, // NunShockBoil
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace sally_bg {
constexpr int pages = 8;
enum Clip { Church0, Church1, Church2, ChurchLamp3, ChurchLamp4, ChurchLamp5, ChurchLamp6, Church7, Church8, ChurchLamp9, ChurchLamp10, ChurchLamp11, ChurchLamp12, ChurchLamp13, ChurchLamp14, Church15, House0, House1, House2, Nunnery0, Nunnery1, Nunnery2, Nunnery3, Purgatory0, PurgatoryLamp1, Purgatory2, PurgatoryLamp3, Purgatory4, PurgatoryLamp5, Purgatory6, PurgatoryLamp7, Purgatory8, PurgatoryLamp9, PurgatoryLamp10, Purgatory11, PurgatoryLamp12, Purgatory13, Finale0, FinaleLamp1, Finale2, Curtain0, Wing0, Lights0, CupidLeft, CupidRight, Chandelier, Car, Cloud1, CloudShade1, Cloud2, CloudShade2, Cloud3, CloudShade3, Crowd0, Crowd1, Crowd2, Crowd3, Crowd4 };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // Church0
{1,1,12.00000f,true}, // Church1
{2,1,12.00000f,true}, // Church2
{3,1,12.00000f,true}, // ChurchLamp3
{4,1,12.00000f,true}, // ChurchLamp4
{5,1,12.00000f,true}, // ChurchLamp5
{6,1,12.00000f,true}, // ChurchLamp6
{7,1,12.00000f,true}, // Church7
{8,1,12.00000f,true}, // Church8
{9,1,12.00000f,true}, // ChurchLamp9
{10,1,12.00000f,true}, // ChurchLamp10
{11,1,12.00000f,true}, // ChurchLamp11
{12,1,12.00000f,true}, // ChurchLamp12
{13,1,12.00000f,true}, // ChurchLamp13
{14,1,12.00000f,true}, // ChurchLamp14
{15,1,12.00000f,true}, // Church15
{16,1,12.00000f,true}, // House0
{17,1,12.00000f,true}, // House1
{18,1,12.00000f,true}, // House2
{19,1,12.00000f,true}, // Nunnery0
{20,1,12.00000f,true}, // Nunnery1
{21,1,12.00000f,true}, // Nunnery2
{22,1,12.00000f,true}, // Nunnery3
{23,1,12.00000f,true}, // Purgatory0
{24,1,12.00000f,true}, // PurgatoryLamp1
{25,1,12.00000f,true}, // Purgatory2
{26,1,12.00000f,true}, // PurgatoryLamp3
{27,1,12.00000f,true}, // Purgatory4
{28,1,12.00000f,true}, // PurgatoryLamp5
{29,1,12.00000f,true}, // Purgatory6
{30,1,12.00000f,true}, // PurgatoryLamp7
{31,1,12.00000f,true}, // Purgatory8
{32,1,12.00000f,true}, // PurgatoryLamp9
{33,1,12.00000f,true}, // PurgatoryLamp10
{34,1,12.00000f,true}, // Purgatory11
{35,1,12.00000f,true}, // PurgatoryLamp12
{36,1,12.00000f,true}, // Purgatory13
{37,1,12.00000f,true}, // Finale0
{38,1,12.00000f,true}, // FinaleLamp1
{39,1,12.00000f,true}, // Finale2
{40,1,12.00000f,true}, // Curtain0
{41,1,12.00000f,true}, // Wing0
{42,1,12.00000f,true}, // Lights0
{43,1,12.00000f,true}, // CupidLeft
{44,1,12.00000f,true}, // CupidRight
{45,1,12.00000f,true}, // Chandelier
{46,1,12.00000f,true}, // Car
{47,1,12.00000f,true}, // Cloud1
{48,1,12.00000f,true}, // CloudShade1
{49,1,12.00000f,true}, // Cloud2
{50,1,12.00000f,true}, // CloudShade2
{51,1,12.00000f,true}, // Cloud3
{52,1,12.00000f,true}, // CloudShade3
{53,5,12.00000f,true}, // Crowd0
{58,5,12.00000f,true}, // Crowd1
{63,5,12.00000f,true}, // Crowd2
{68,5,12.00000f,true}, // Crowd3
{73,6,12.00000f,true}, // Crowd4
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
struct Layer { uint16_t clip; float x, y; int8_t layer; uint8_t order, move; };
enum Move { MOON = 250, MOON_SHADE = 251, FLICKER_A = 252, FLICKER_B = 253 };
struct Swing { float x, y; };
static constexpr Swing swings[] = {{154.7f, 399.0f}, {-350.3f, 387.0f}, {-402.3f, 391.0f}, {216.7f, 369.0f}, {337.7f, 376.4f}, {488.7f, 477.0f}, {-478.3f, 477.0f}, {3.7f, 338.0f}, {-134.1f, 407.8f}, {491.4f, 252.8f}, {400.9f, 452.8f}, {277.9f, 371.8f}, {-346.7f, 377.8f}, {-227.1f, 373.8f}, {269.9f, 355.8f}, {-331.0f, 430.0f}, {-235.0f, 481.0f}, {-232.0f, 420.0f}, {18.1f, 331.0f}};
static constexpr Layer church_layers[] = {
    {Church0, 0.0f, 0.0f, -1, 5, 0},
    {Church1, 0.0f, 0.0f, -1, 40, 0},
    {Church2, 0.0f, 0.0f, -1, 50, 0},
    {ChurchLamp3, -402.3f, 391.0f, -1, 51, 3},
    {ChurchLamp4, 154.7f, 399.0f, -1, 51, 1},
    {ChurchLamp5, 157.7f, 196.0f, -1, 52, 1},
    {ChurchLamp6, -400.3f, 179.0f, -1, 52, 3},
    {Church7, 0.0f, 0.0f, -1, 55, 0},
    {Church8, 0.0f, 0.0f, -1, 65, 0},
    {ChurchLamp9, 337.7f, 376.4f, -1, 70, 5},
    {ChurchLamp10, -350.3f, 387.0f, -1, 70, 2},
    {ChurchLamp11, 216.7f, 369.0f, -1, 70, 4},
    {ChurchLamp12, 335.7f, 118.4f, -1, 75, 5},
    {ChurchLamp13, -351.3f, 134.0f, -1, 75, 2},
    {ChurchLamp14, 213.7f, 161.0f, -1, 75, 4},
    {Church15, 0.0f, 0.0f, -1, 100, 0},
};
static constexpr Layer house_layers[] = {
    {House0, 0.0f, 0.0f, -1, 5, 0},
    {House1, 0.0f, 0.0f, -1, 10, 0},
    {House2, 0.0f, 0.0f, -1, 25, 0},
};
static constexpr Layer nunnery_layers[] = {
    {Nunnery0, 0.0f, 0.0f, -1, 6, 0},
    {Nunnery1, 0.0f, 0.0f, -1, 10, 0},
    {Nunnery2, 0.0f, 0.0f, -1, 15, 0},
    {Nunnery3, 0.0f, 0.0f, -1, 40, 0},
};
static constexpr Layer purgatory_layers[] = {
    {Purgatory0, 0.0f, 0.0f, -1, 5, 0},
    {PurgatoryLamp1, 83.9f, 243.8f, -1, 10, MOON_SHADE},
    {Purgatory2, 0.0f, 0.0f, -1, 10, 0},
    {PurgatoryLamp3, 75.9f, 283.8f, -1, 15, MOON},
    {Purgatory4, 0.0f, 0.0f, -1, 30, 0},
    {PurgatoryLamp5, 417.8f, 465.8f, -1, 30, 11},
    {Purgatory6, 0.0f, 0.0f, -1, 110, 0},
    {PurgatoryLamp7, 277.9f, 371.8f, -1, 120, 12},
    {Purgatory8, 0.0f, 0.0f, -1, 125, 0},
    {PurgatoryLamp9, 400.9f, 452.8f, -1, 130, 11},
    {PurgatoryLamp10, 491.4f, 252.8f, -1, 135, 10},
    {Purgatory11, 0.0f, 0.0f, -1, 136, 0},
    {PurgatoryLamp12, -134.1f, 407.8f, -1, 140, 9},
    {Purgatory13, 0.0f, 0.0f, -1, 145, 0},
};
static constexpr Layer finale_layers[] = {
    {Finale0, 0.0f, 0.0f, -1, 70, 0},
    {FinaleLamp1, -232.0f, 420.0f, -1, 75, 18},
    {Finale2, 0.0f, 0.0f, -1, 85, 0},
};
static constexpr Layer curtain_layers[] = {
    {Curtain0, 0.0f, 0.0f, 0, 1, 0},
};
static constexpr Layer frame_layers[] = {
    {Wing0, 0.0f, 0.0f, 0, 10, 0},
    {Lights0, 0.0f, 0.0f, 6, 40, 0},
};
static constexpr Layer crowd_layers[] = {
    {Crowd0, -242.0f, -491.0f, 6, 0, 0},
    {Crowd1, 311.0f, -460.0f, 6, 1, 0},
    {Crowd2, -512.0f, -473.0f, 6, 2, 0},
    {Crowd3, 70.0f, -479.0f, 6, 3, 0},
    {Crowd4, 551.0f, -477.0f, 6, 4, 0},
};
}
namespace sally_tab {
constexpr unsigned bytes = 80310;
// Reparte la memoria donde se leyo assets/sally.tab.
inline void use(const unsigned char* at) {
    sally_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    sally_art::parts = reinterpret_cast<const SpritePart*>(at + 36470);
    sally_art::first = reinterpret_cast<const uint16_t*>(at + 70714);
    sally_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 75924);
    sally_bg::parts = reinterpret_cast<const SpritePart*>(at + 77030);
    sally_bg::first = reinterpret_cast<const uint16_t*>(at + 80152);
}
}
