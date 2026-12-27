#pragma once
// platforms/psp/pack_pirate.py. Include atlas_types.h first.
namespace pirate_art {
constexpr int pages = 66;
constexpr int half_pages = 65; // Desde esta, a la mitad.
enum Clip { Idle, IdleB, IdleBP, IdleP, Laugh, WhistleStart, WhistleLoop, WhistleEnd, GunStart, GunStartTop, Gun, GunTop, Shoot, ShootTop, GunEnd, GunEndTop, Knockout, Fall, FallSplash, BoatIdle, BoatBlink, Cannon, EasyDeath, Cannonball, SmokeA, SmokeB, PinkA, PinkADie, PeaA, PeaADie, WhistleA, PinkB, PinkBDie, PeaB, PeaBDie, WhistleB, PinkC, PinkCDie, PeaC, PeaCDie, WhistleC, MuzzleA, MuzzleB, Barrel, BarrelFall, BarrelSmash, BarrelDown, BarrelUp, BarrelRise, BarrelSafe, BarrelReady, DustA, ChipsA, DustB, ChipsB, Portrait, Fin, Bite, BiteEnd, Leave, LeaveHurt, SharkSplash, SquidEnter, SquidStart, SquidAttack, SquidDie, SquidExit, SquidSplashA, SquidSplashB, Blob, BlobDie, DogJump, DogSlide, DogDead, DogBoom, DogSplashA, DogSplashB, Scope, SplatLargeA, SplatLargeB, SplatLargeC, SplatSmallA, SplatSmallB, InkScreen, WinceStart, Wince, Transform, TransformSplash, Whale, Jaw, Uvula, UvulaShoot, BeamCharge, BeamDelay, BeamOpen, BeamHold, BeamClose, WhaleDeath, BeamGrow, Beam, BeamFade, BubbleGrow, Bubble, BubbleDie };
inline constexpr SpriteAnimDef clips[] = {
{0,17,24.00000f,true}, // Idle
{17,17,24.00000f,true}, // IdleB
{34,17,24.00000f,true}, // IdleBP
{51,17,24.00000f,true}, // IdleP
{68,77,24.00000f,true}, // Laugh
{145,27,24.00000f,true}, // WhistleStart
{172,15,24.00000f,true}, // WhistleLoop
{187,18,24.00000f,true}, // WhistleEnd
{205,28,24.00000f,true}, // GunStart
{233,28,24.00000f,true}, // GunStartTop
{261,8,24.00000f,true}, // Gun
{269,8,24.00000f,true}, // GunTop
{277,10,24.00000f,true}, // Shoot
{287,10,24.00000f,true}, // ShootTop
{297,20,24.00000f,true}, // GunEnd
{317,20,24.00000f,true}, // GunEndTop
{337,16,24.00000f,false}, // Knockout
{353,4,12.00000f,true}, // Fall
{357,11,24.00000f,false}, // FallSplash
{368,3,12.00000f,true}, // BoatIdle
{371,7,24.00000f,true}, // BoatBlink
{378,45,24.00000f,false}, // Cannon
{423,8,24.00000f,true}, // EasyDeath
{431,4,24.00000f,true}, // Cannonball
{435,14,24.00000f,false}, // SmokeA
{449,14,24.00000f,false}, // SmokeB
{463,4,24.00000f,true}, // PinkA
{467,5,24.00000f,false}, // PinkADie
{472,4,24.00000f,true}, // PeaA
{476,5,24.00000f,false}, // PeaADie
{481,15,24.00000f,false}, // WhistleA
{496,4,24.00000f,true}, // PinkB
{500,5,24.00000f,false}, // PinkBDie
{505,4,24.00000f,true}, // PeaB
{509,5,24.00000f,false}, // PeaBDie
{514,13,24.00000f,false}, // WhistleB
{527,4,24.00000f,true}, // PinkC
{531,5,24.00000f,false}, // PinkCDie
{536,4,24.00000f,true}, // PeaC
{540,5,24.00000f,false}, // PeaCDie
{545,12,24.00000f,false}, // WhistleC
{557,14,24.00000f,false}, // MuzzleA
{571,14,24.00000f,false}, // MuzzleB
{585,22,24.00000f,true}, // Barrel
{607,6,24.00000f,false}, // BarrelFall
{613,3,24.00000f,false}, // BarrelSmash
{616,2,24.00000f,true}, // BarrelDown
{618,3,24.00000f,false}, // BarrelUp
{621,3,24.00000f,true}, // BarrelRise
{624,22,24.00000f,true}, // BarrelSafe
{646,5,24.00000f,false}, // BarrelReady
{651,23,24.00000f,false}, // DustA
{674,12,24.00000f,false}, // ChipsA
{686,23,24.00000f,false}, // DustB
{709,12,24.00000f,false}, // ChipsB
{721,2,12.00000f,true}, // Portrait
{723,3,24.00000f,true}, // Fin
{726,16,24.00000f,false}, // Bite
{742,3,24.00000f,false}, // BiteEnd
{745,8,24.00000f,true}, // Leave
{753,8,24.00000f,true}, // LeaveHurt
{761,22,24.00000f,false}, // SharkSplash
{783,18,24.00000f,false}, // SquidEnter
{801,3,24.00000f,false}, // SquidStart
{804,16,24.00000f,true}, // SquidAttack
{820,22,24.00000f,false}, // SquidDie
{842,29,24.00000f,false}, // SquidExit
{871,13,24.00000f,false}, // SquidSplashA
{884,11,24.00000f,false}, // SquidSplashB
{895,36,24.00000f,true}, // Blob
{931,7,24.00000f,false}, // BlobDie
{938,23,24.00000f,false}, // DogJump
{961,11,24.00000f,true}, // DogSlide
{972,8,24.00000f,true}, // DogDead
{980,10,24.00000f,false}, // DogBoom
{990,11,24.00000f,false}, // DogSplashA
{1001,11,24.00000f,false}, // DogSplashB
{1012,50,24.00000f,false}, // Scope
{1062,16,24.00000f,false}, // SplatLargeA
{1078,20,24.00000f,false}, // SplatLargeB
{1098,16,24.00000f,false}, // SplatLargeC
{1114,9,24.00000f,false}, // SplatSmallA
{1123,10,24.00000f,false}, // SplatSmallB
{1133,1,12.00000f,true}, // InkScreen
{1134,1,24.00000f,true}, // WinceStart
{1135,8,24.00000f,true}, // Wince
{1143,64,24.00000f,false}, // Transform
{1207,64,24.00000f,false}, // TransformSplash
{1271,22,24.00000f,true}, // Whale
{1293,22,24.00000f,true}, // Jaw
{1315,21,24.00000f,true}, // Uvula
{1336,13,24.00000f,false}, // UvulaShoot
{1349,6,24.00000f,false}, // BeamCharge
{1355,3,24.00000f,true}, // BeamDelay
{1358,6,24.00000f,false}, // BeamOpen
{1364,4,24.00000f,true}, // BeamHold
{1368,1,24.00000f,false}, // BeamClose
{1369,22,24.00000f,true}, // WhaleDeath
{1391,3,24.00000f,false}, // BeamGrow
{1394,4,24.00000f,true}, // Beam
{1398,3,24.00000f,false}, // BeamFade
{1401,3,24.00000f,false}, // BubbleGrow
{1404,13,24.00000f,true}, // Bubble
{1417,5,24.00000f,false}, // BubbleDie
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace pirate_bg {
constexpr int pages = 29;
enum Clip { CloudA, CloudB, CloudC, CloudD, DockBack, DockFront, Mast, Rail, Sail, SailFast, WaterA, WaterB, WaterC, WaterD };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // CloudA
{1,1,12.00000f,true}, // CloudB
{2,1,12.00000f,true}, // CloudC
{3,1,12.00000f,true}, // CloudD
{4,1,12.00000f,true}, // DockBack
{5,1,12.00000f,true}, // DockFront
{6,1,12.00000f,true}, // Mast
{7,3,12.00000f,true}, // Rail
{10,18,24.00000f,true}, // Sail
{28,2,24.00000f,true}, // SailFast
{30,50,24.00000f,true}, // WaterA
{80,50,24.00000f,true}, // WaterB
{130,50,24.00000f,true}, // WaterC
{180,50,24.00000f,true}, // WaterD
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace pirate_tab {
constexpr unsigned bytes = 74466;
// Reparte la memoria donde se leyo assets/pirate.tab.
inline void use(const unsigned char* at) {
    pirate_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    pirate_art::parts = reinterpret_cast<const SpritePart*>(at + 19908);
    pirate_art::first = reinterpret_cast<const uint16_t*>(at + 58072);
    pirate_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 60916);
    pirate_bg::parts = reinterpret_cast<const SpritePart*>(at + 64136);
    pirate_bg::first = reinterpret_cast<const uint16_t*>(at + 74006);
}
}
