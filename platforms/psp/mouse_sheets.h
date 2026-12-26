#pragma once
// platforms/psp/pack_mouse.py. Include atlas_types.h first.
namespace mouse_art {
constexpr int pages = 75;
enum Clip { MugMain, MugBroken, MugCat, Puff, SpringFlip, SpringLand, SpringBoil, SpringLaunch, SpringDeath, Peek, CanUp, CanBack, CanShade, Drop, DropBack, DropShade, CanIdle, Move, MoveBack, MoveShade, Dash, DashBack, DashShade, DashFist, DashLoop, DashEnd, DashEndBack, DashEndShade, Swell, SwellBack, SwellShade, SwellRat, Boom, Intro, CannonStart, CannonIdle, CannonShoot, CannonEnd, Catapult, Pump, CatapultPump, PumpPump, CatapultLoop, CatapultShoot, PumpShoot, Wheels, Cherry, CherryBurst, FireIntro, FireLeft, FireRight, Cloud, BallBolt, BallNut, BallGum, BallCap, BallCoin, Cart, CartShade, CartIdle, CartIdleShade, TinFront, TinBack, Cannon, ScissorUp, ScissorDown, RatDown, RatUpStart, RatUpLoop, RatUpEnd, RatUp, RatDownStart, RatDownLoop, RatDownEnd, RatDying, FlameCharge, FlameStart, FlameLoop, FlameEnd, SawA, SawB, SawC, SawD, SawE, SawF, SawHotA, SawHotB, SawHotC, SawHotD, SawHotE, SawHotF, StickA, StickB, StickC, StickD, StickE, StickF, StickG, StickH, CatRise, CatEnter, CatBreakL, CatBreakR, WallBurstL, WallBurstR, WallPiecesL, WallPiecesR, Body, ArmL, ArmR, HeadIdle, HeadBack, Blink, BlinkBack, ClawStart, Claw, ClawEnd, JailStart, JailLoop, JailEnd, TailIdle, TailSwitch, PawRaise, PawSlap, PawHit, PawLeaveStart, PawLeave, DeadBody, DeadHead, DeadFront, DeadDust, DeadLoop, GhostIntro, GhostIdleA, GhostIdleB, GhostDeath, BlueStart, BlueLoop, BlueFire, BlueBallIntro, BlueBall, BlueBallDeath, PinkStart, PinkLoop, PinkFire, PinkBallIntro, PinkBall, PinkBallDeath, WoodA, WoodB, WoodC, WoodDeathA, WoodDeathB, WoodDeathC };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // MugMain
{1,1,12.00000f,true}, // MugBroken
{2,1,12.00000f,true}, // MugCat
{3,8,24.00000f,true}, // Puff
{11,6,24.00000f,true}, // SpringFlip
{17,11,24.00000f,false}, // SpringLand
{28,4,12.00000f,true}, // SpringBoil
{32,7,24.00000f,false}, // SpringLaunch
{39,15,24.00000f,false}, // SpringDeath
{54,75,24.00000f,true}, // Peek
{129,3,12.00000f,true}, // CanUp
{132,3,12.00000f,true}, // CanBack
{135,3,12.00000f,true}, // CanShade
{138,3,24.00000f,false}, // Drop
{141,3,24.00000f,false}, // DropBack
{144,3,24.00000f,false}, // DropShade
{147,3,12.00000f,true}, // CanIdle
{150,24,24.00000f,true}, // Move
{174,24,24.00000f,true}, // MoveBack
{198,24,24.00000f,true}, // MoveShade
{222,63,24.00000f,false}, // Dash
{285,63,24.00000f,false}, // DashBack
{348,63,24.00000f,false}, // DashShade
{411,63,24.00000f,false}, // DashFist
{474,4,24.00000f,true}, // DashLoop
{478,50,24.00000f,false}, // DashEnd
{528,50,24.00000f,false}, // DashEndBack
{578,50,24.00000f,false}, // DashEndShade
{628,69,24.00000f,true}, // Swell
{697,69,24.00000f,true}, // SwellBack
{766,69,24.00000f,true}, // SwellShade
{835,69,24.00000f,true}, // SwellRat
{904,69,24.00000f,true}, // Boom
{973,50,24.00000f,true}, // Intro
{1023,16,24.00000f,true}, // CannonStart
{1039,20,24.00000f,true}, // CannonIdle
{1059,6,24.00000f,true}, // CannonShoot
{1065,16,24.00000f,true}, // CannonEnd
{1081,3,24.00000f,true}, // Catapult
{1084,3,24.00000f,true}, // Pump
{1087,9,24.00000f,true}, // CatapultPump
{1096,9,24.00000f,true}, // PumpPump
{1105,4,24.00000f,true}, // CatapultLoop
{1109,10,24.00000f,true}, // CatapultShoot
{1119,10,24.00000f,true}, // PumpShoot
{1129,12,12.00000f,true}, // Wheels
{1141,7,24.00000f,true}, // Cherry
{1148,7,24.00000f,true}, // CherryBurst
{1155,3,24.00000f,false}, // FireIntro
{1158,6,24.00000f,true}, // FireLeft
{1164,6,24.00000f,true}, // FireRight
{1170,14,24.00000f,true}, // Cloud
{1184,4,24.00000f,true}, // BallBolt
{1188,4,24.00000f,true}, // BallNut
{1192,4,24.00000f,true}, // BallGum
{1196,4,24.00000f,true}, // BallCap
{1200,4,24.00000f,true}, // BallCoin
{1204,12,12.00000f,false}, // Cart
{1216,12,12.00000f,false}, // CartShade
{1228,3,12.00000f,false}, // CartIdle
{1231,3,12.00000f,false}, // CartIdleShade
{1234,3,12.00000f,true}, // TinFront
{1237,3,12.00000f,true}, // TinBack
{1240,3,12.00000f,true}, // Cannon
{1243,12,24.00000f,false}, // ScissorUp
{1255,15,24.00000f,false}, // ScissorDown
{1270,2,24.00000f,true}, // RatDown
{1272,5,24.00000f,false}, // RatUpStart
{1277,2,12.00000f,true}, // RatUpLoop
{1279,3,24.00000f,false}, // RatUpEnd
{1282,2,24.00000f,true}, // RatUp
{1284,4,24.00000f,false}, // RatDownStart
{1288,2,12.00000f,false}, // RatDownLoop
{1290,3,24.00000f,false}, // RatDownEnd
{1293,8,24.00000f,true}, // RatDying
{1301,6,24.00000f,true}, // FlameCharge
{1307,7,24.00000f,true}, // FlameStart
{1314,4,24.00000f,true}, // FlameLoop
{1318,5,24.00000f,false}, // FlameEnd
{1323,3,12.00000f,true}, // SawA
{1326,3,12.00000f,true}, // SawB
{1329,3,12.00000f,true}, // SawC
{1332,3,12.00000f,true}, // SawD
{1335,3,12.00000f,true}, // SawE
{1338,3,12.00000f,true}, // SawF
{1341,4,24.00000f,true}, // SawHotA
{1345,4,24.00000f,true}, // SawHotB
{1349,4,24.00000f,true}, // SawHotC
{1353,4,24.00000f,true}, // SawHotD
{1357,4,24.00000f,true}, // SawHotE
{1361,4,24.00000f,true}, // SawHotF
{1365,3,12.00000f,true}, // StickA
{1368,3,12.00000f,true}, // StickB
{1371,3,12.00000f,true}, // StickC
{1374,3,12.00000f,true}, // StickD
{1377,3,12.00000f,true}, // StickE
{1380,3,12.00000f,true}, // StickF
{1383,3,12.00000f,true}, // StickG
{1386,3,12.00000f,true}, // StickH
{1389,9,24.00000f,false}, // CatRise
{1398,75,24.00000f,false}, // CatEnter
{1473,75,24.00000f,false}, // CatBreakL
{1548,75,24.00000f,false}, // CatBreakR
{1623,75,24.00000f,false}, // WallBurstL
{1698,75,24.00000f,false}, // WallBurstR
{1773,75,24.00000f,false}, // WallPiecesL
{1848,75,24.00000f,false}, // WallPiecesR
{1923,10,12.00000f,true}, // Body
{1933,10,12.00000f,true}, // ArmL
{1943,10,12.00000f,true}, // ArmR
{1953,11,24.00000f,false}, // HeadIdle
{1964,8,24.00000f,false}, // HeadBack
{1972,11,24.00000f,false}, // Blink
{1983,8,24.00000f,false}, // BlinkBack
{1991,10,24.00000f,false}, // ClawStart
{2001,10,24.00000f,true}, // Claw
{2011,10,24.00000f,false}, // ClawEnd
{2021,12,24.00000f,false}, // JailStart
{2033,10,24.00000f,true}, // JailLoop
{2043,12,24.00000f,false}, // JailEnd
{2055,3,12.00000f,true}, // TailIdle
{2058,15,24.00000f,false}, // TailSwitch
{2073,6,24.00000f,false}, // PawRaise
{2079,4,24.00000f,false}, // PawSlap
{2083,2,12.00000f,true}, // PawHit
{2085,2,24.00000f,false}, // PawLeaveStart
{2087,5,24.00000f,true}, // PawLeave
{2092,5,24.00000f,true}, // DeadBody
{2097,20,24.00000f,false}, // DeadHead
{2117,20,24.00000f,false}, // DeadFront
{2137,20,24.00000f,false}, // DeadDust
{2157,3,12.00000f,true}, // DeadLoop
{2160,26,24.00000f,false}, // GhostIntro
{2186,12,24.00000f,false}, // GhostIdleA
{2198,4,24.00000f,false}, // GhostIdleB
{2202,33,24.00000f,false}, // GhostDeath
{2235,5,24.00000f,false}, // BlueStart
{2240,8,24.00000f,true}, // BlueLoop
{2248,10,24.00000f,false}, // BlueFire
{2258,3,24.00000f,false}, // BlueBallIntro
{2261,4,24.00000f,true}, // BlueBall
{2265,5,24.00000f,false}, // BlueBallDeath
{2270,5,24.00000f,false}, // PinkStart
{2275,8,24.00000f,true}, // PinkLoop
{2283,10,24.00000f,false}, // PinkFire
{2293,3,24.00000f,false}, // PinkBallIntro
{2296,4,24.00000f,true}, // PinkBall
{2300,5,24.00000f,false}, // PinkBallDeath
{2305,8,24.00000f,true}, // WoodA
{2313,8,24.00000f,true}, // WoodB
{2321,8,24.00000f,true}, // WoodC
{2329,7,24.00000f,true}, // WoodDeathA
{2336,7,24.00000f,true}, // WoodDeathB
{2343,5,24.00000f,true}, // WoodDeathC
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
namespace mouse_bg {
constexpr int pages = 9;
enum Clip { Room, Wall1, Wall2, Wall3A, Wall3B, FloorFront, FrontA, FrontB1, FrontB2, Broken3A, Broken3B1, Broken3B2, BulletA, BulletB, BulletC, BulletD, Die, BlueSpool, Table, ThimbleA, ThimbleB, RedSpool, Shelf };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // Room
{1,1,12.00000f,true}, // Wall1
{2,1,12.00000f,true}, // Wall2
{3,1,12.00000f,true}, // Wall3A
{4,1,12.00000f,true}, // Wall3B
{5,1,12.00000f,true}, // FloorFront
{6,1,12.00000f,true}, // FrontA
{7,1,12.00000f,true}, // FrontB1
{8,1,12.00000f,true}, // FrontB2
{9,1,12.00000f,true}, // Broken3A
{10,1,12.00000f,true}, // Broken3B1
{11,1,12.00000f,true}, // Broken3B2
{12,1,12.00000f,true}, // BulletA
{13,1,12.00000f,true}, // BulletB
{14,1,12.00000f,true}, // BulletC
{15,1,12.00000f,true}, // BulletD
{16,1,12.00000f,true}, // Die
{17,1,12.00000f,true}, // BlueSpool
{18,1,12.00000f,true}, // Table
{19,1,12.00000f,true}, // ThimbleA
{20,1,12.00000f,true}, // ThimbleB
{21,1,12.00000f,true}, // RedSpool
{22,9,12.00000f,true}, // Shelf
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace mouse_tab {
constexpr unsigned bytes = 80302;
// Reparte la memoria donde se leyo assets/mouse.tab.
inline void use(const unsigned char* at) {
    mouse_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    mouse_art::parts = reinterpret_cast<const SpritePart*>(at + 32872);
    mouse_art::first = reinterpret_cast<const uint16_t*>(at + 74214);
    mouse_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 78910);
    mouse_bg::parts = reinterpret_cast<const SpritePart*>(at + 79344);
    mouse_bg::first = reinterpret_cast<const uint16_t*>(at + 80240);
}
}
