#pragma once
// platforms/psp/pack_bee.py. Include atlas_types.h first.
namespace bee_art {
constexpr int pages = 53;
enum Clip { Trail, Portrait, GuardMove, GuardTurn, GuardAttack, GuardLeave, BombIdle, BombWarn, BombBlast, StingerA, StingerB, StingerC, StingerPinkA, StingerPinkB, StingerPinkC, Grunt, GruntDie, CaseA, CaseB, IntroLoop, Intro, Warning, SpellStart, ChargeLoop, ChargeEnd, AttackStart, AttackLoop, Repeat, AttackEnd, CastFx, WandTrail, Spark, ChainBody, ChainTop, Chain, HeadIdle, HeadStart, HeadPre, HeadDelay, HeadAttack, HeadEnd, HeadEndLoop, Triangle, TriangleShoot, Seed, Follower, Spit, Antic, Toss, Cast, Morph, FlyDown, JetA, JetB, Puff, Plane, PylonL, PylonR, Backer, Prop, Blink, ShootL, ShootLBack, ShootR, ShootRBack, SawStart, SawAnti, SawContinue, SawLoop, SawArm, SawEnd, SawEndArm, DeathStart, Death, DeathHead, Punch };
inline constexpr SpriteAnimDef clips[] = {
{0,14,24.00000f,true}, // Trail
{14,3,12.00000f,true}, // Portrait
{17,14,24.00000f,true}, // GuardMove
{31,7,24.00000f,true}, // GuardTurn
{38,45,24.00000f,true}, // GuardAttack
{83,10,24.00000f,true}, // GuardLeave
{93,3,24.00000f,true}, // BombIdle
{96,3,24.00000f,true}, // BombWarn
{99,11,24.00000f,true}, // BombBlast
{110,6,24.00000f,true}, // StingerA
{116,6,24.00000f,true}, // StingerB
{122,6,24.00000f,true}, // StingerC
{128,6,24.00000f,true}, // StingerPinkA
{134,6,24.00000f,true}, // StingerPinkB
{140,6,24.00000f,true}, // StingerPinkC
{146,16,24.00000f,true}, // Grunt
{162,12,24.00000f,true}, // GruntDie
{174,16,24.00000f,true}, // CaseA
{190,8,24.00000f,true}, // CaseB
{198,16,24.00000f,true}, // IntroLoop
{214,29,24.00000f,true}, // Intro
{243,36,24.00000f,true}, // Warning
{279,12,24.00000f,true}, // SpellStart
{291,8,24.00000f,true}, // ChargeLoop
{299,3,24.00000f,true}, // ChargeEnd
{302,5,24.00000f,true}, // AttackStart
{307,4,24.00000f,true}, // AttackLoop
{311,3,24.00000f,true}, // Repeat
{314,8,24.00000f,true}, // AttackEnd
{322,4,24.00000f,true}, // CastFx
{326,13,24.00000f,true}, // WandTrail
{339,4,24.00000f,true}, // Spark
{343,3,24.00000f,true}, // ChainBody
{346,3,24.00000f,true}, // ChainTop
{349,8,24.00000f,true}, // Chain
{357,3,24.00000f,true}, // HeadIdle
{360,19,24.00000f,true}, // HeadStart
{379,4,24.00000f,true}, // HeadPre
{383,3,24.00000f,true}, // HeadDelay
{386,7,24.00000f,true}, // HeadAttack
{393,4,24.00000f,true}, // HeadEnd
{397,3,24.00000f,true}, // HeadEndLoop
{400,8,24.00000f,true}, // Triangle
{408,4,24.00000f,true}, // TriangleShoot
{412,8,24.00000f,true}, // Seed
{420,8,24.00000f,true}, // Follower
{428,24,24.00000f,true}, // Spit
{452,8,24.00000f,true}, // Antic
{460,28,24.00000f,true}, // Toss
{488,76,24.00000f,true}, // Cast
{564,13,24.00000f,true}, // Morph
{577,4,24.00000f,true}, // FlyDown
{581,4,24.00000f,true}, // JetA
{585,4,24.00000f,true}, // JetB
{589,23,24.00000f,true}, // Puff
{612,28,24.00000f,true}, // Plane
{640,28,24.00000f,true}, // PylonL
{668,28,24.00000f,true}, // PylonR
{696,28,24.00000f,true}, // Backer
{724,28,24.00000f,true}, // Prop
{752,28,24.00000f,true}, // Blink
{780,13,24.00000f,true}, // ShootL
{793,13,24.00000f,true}, // ShootLBack
{806,13,24.00000f,true}, // ShootR
{819,13,24.00000f,true}, // ShootRBack
{832,9,24.00000f,true}, // SawStart
{841,3,24.00000f,true}, // SawAnti
{844,12,24.00000f,true}, // SawContinue
{856,8,24.00000f,true}, // SawLoop
{864,8,24.00000f,true}, // SawArm
{872,22,24.00000f,true}, // SawEnd
{894,22,24.00000f,true}, // SawEndArm
{916,17,24.00000f,true}, // DeathStart
{933,8,24.00000f,true}, // Death
{941,17,24.00000f,true}, // DeathHead
{958,16,24.00000f,true}, // Punch
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace bee_bg {
constexpr int pages = 29;
constexpr int half_pages = 20; // Desde esta, a la mitad.
enum Clip { HiveBack, ColumnA, ColumnB, ColumnC, ColumnD, Back1A, Back1B, Back1C, Back2A, Back2B, Back3A, Back3B, Back4A, Back4B, Front1A, Front1B, Front1C, Front2A, Front2B, Front3A, Front3B, Front4A, Front4B, LightA, LightB, PlatformA, PlatformB, PlatformC, PlatformD, FallAMul, FallAScr, FallB, Drip1AMul, Drip1AScr, Drip1B, Drip2AMul, Drip2AScr, Drip2B, Drip3AMul, Drip3AScr, Drip3B, Drip4AMul, Drip4AScr, Drip4B, Drip5AMul, Drip5AScr, Drip5B, Drip6AMul, Drip6AScr, Drip6B, HoneyAMul, HoneyAScr, HoneyB };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // HiveBack
{1,1,12.00000f,true}, // ColumnA
{2,1,12.00000f,true}, // ColumnB
{3,1,12.00000f,true}, // ColumnC
{4,1,12.00000f,true}, // ColumnD
{5,1,12.00000f,true}, // Back1A
{6,1,12.00000f,true}, // Back1B
{7,1,12.00000f,true}, // Back1C
{8,1,12.00000f,true}, // Back2A
{9,1,12.00000f,true}, // Back2B
{10,1,12.00000f,true}, // Back3A
{11,1,12.00000f,true}, // Back3B
{12,1,12.00000f,true}, // Back4A
{13,1,12.00000f,true}, // Back4B
{14,1,12.00000f,true}, // Front1A
{15,1,12.00000f,true}, // Front1B
{16,1,12.00000f,true}, // Front1C
{17,1,12.00000f,true}, // Front2A
{18,1,12.00000f,true}, // Front2B
{19,1,12.00000f,true}, // Front3A
{20,1,12.00000f,true}, // Front3B
{21,1,12.00000f,true}, // Front4A
{22,1,12.00000f,true}, // Front4B
{23,14,12.00000f,true}, // LightA
{37,14,12.00000f,true}, // LightB
{51,3,12.00000f,true}, // PlatformA
{54,3,12.00000f,true}, // PlatformB
{57,3,12.00000f,true}, // PlatformC
{60,3,12.00000f,true}, // PlatformD
{63,8,12.00000f,true}, // FallAMul
{71,8,12.00000f,true}, // FallAScr
{79,8,12.00000f,true}, // FallB
{87,19,24.00000f,true}, // Drip1AMul
{106,19,24.00000f,true}, // Drip1AScr
{125,19,24.00000f,true}, // Drip1B
{144,15,24.00000f,true}, // Drip2AMul
{159,15,24.00000f,true}, // Drip2AScr
{174,15,24.00000f,true}, // Drip2B
{189,19,24.00000f,true}, // Drip3AMul
{208,19,24.00000f,true}, // Drip3AScr
{227,19,24.00000f,true}, // Drip3B
{246,24,24.00000f,true}, // Drip4AMul
{270,24,24.00000f,true}, // Drip4AScr
{294,24,24.00000f,true}, // Drip4B
{318,28,24.00000f,true}, // Drip5AMul
{346,28,24.00000f,true}, // Drip5AScr
{374,28,24.00000f,true}, // Drip5B
{402,29,24.00000f,true}, // Drip6AMul
{431,29,24.00000f,true}, // Drip6AScr
{460,29,24.00000f,true}, // Drip6B
{489,40,12.00000f,true}, // HoneyAMul
{529,40,12.00000f,true}, // HoneyAScr
{569,40,12.00000f,true}, // HoneyB
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace bee_tab {
constexpr unsigned bytes = 65830;
// Reparte la memoria donde se leyo assets/bee.tab.
inline void use(const unsigned char* at) {
    bee_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    bee_art::parts = reinterpret_cast<const SpritePart*>(at + 13636);
    bee_art::first = reinterpret_cast<const uint16_t*>(at + 38080);
    bee_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 40028);
    bee_bg::parts = reinterpret_cast<const SpritePart*>(at + 48554);
    bee_bg::first = reinterpret_cast<const uint16_t*>(at + 64612);
}
}
