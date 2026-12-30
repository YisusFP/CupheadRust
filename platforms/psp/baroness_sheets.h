#pragma once
// platforms/psp/pack_baroness.py. Include atlas_types.h first.
namespace baroness_art {
constexpr int pages = 26;
enum Clip { GumBody0, GumLid0, GumBody1, GumLid1, GumBody2, GumLid2, GumBody3, GumLid3, GumBody4, GumLid4, GumBody5, GumLid5, GumBody6, GumLid6, GumBody7, GumLid7, GumBody8, GumLid8, GumBody9, GumLid9, GumBody10, GumLid10, GumLegs, GumShadow, GumDust, GumBroken, GumBrokenTurn, GumSpark, GumHead, WaffleFlap, WaffleTurn, WaffleTuck, WaffleTuckLoop, WaffleBurst, WaffleReturn, WaffleMouth, WafflePart0, WafflePart1, WafflePart2, WafflePart3, WafflePart4, WafflePart5, WafflePart6, WafflePart7, WaffleDead, WaffleDeadMouth, WaffleSplit, WaffleReform, CornTurnA, CornBetween, CornTurnB, CornTurnEnd, CornDeathStart, CornDeath, TinyAppear, Tiny, TinyDeath, CakeStart, CakeUp, CakeCurl, CakeFall, CakeFlat, CakeHold, CakeDeath, SplashA, SplashB, SplashC, Jaw, JawTurn, JawDeath, JawGhost, MiniBlue, MiniBlueTurn, MiniBlueDie, MiniBlueDie2, MiniRed, MiniRedTurn, MiniRedDie, MiniRedDie2, Bean, BeanDie, PinkBean, PinkBeanDie, Pop0, PopFx0, Pop1, PopFx1, Pop2, PopFx2, Ball0, BallDie0, Ball1, BallDie1, Ball2, BallDie2, Ball3, BallDie3, Ball4, BallDie4, Ball5, BallDie5, BallTrail, Head, Mint, MintShine, MintShadow, Platform, FlapL, FlapR, FlapFastL, FlapFastR, Sweat, WafflePain, WaffleTrail, WaffleTrailDie, BeanDieB, PinkBeanDieB, Poof };
inline constexpr SpriteAnimDef clips[] = {
{0,1,24.00000f,false}, // GumBody0
{1,1,24.00000f,false}, // GumLid0
{2,3,24.00000f,false}, // GumBody1
{5,3,24.00000f,false}, // GumLid1
{8,2,24.00000f,true}, // GumBody2
{10,2,24.00000f,true}, // GumLid2
{12,5,24.00000f,false}, // GumBody3
{17,5,24.00000f,false}, // GumLid3
{22,10,24.00000f,false}, // GumBody4
{32,10,24.00000f,false}, // GumLid4
{42,3,24.00000f,false}, // GumBody5
{45,3,24.00000f,false}, // GumLid5
{48,4,24.00000f,false}, // GumBody6
{52,4,24.00000f,false}, // GumLid6
{56,2,24.00000f,true}, // GumBody7
{58,2,24.00000f,true}, // GumLid7
{60,5,24.00000f,false}, // GumBody8
{65,5,24.00000f,false}, // GumLid8
{70,3,24.00000f,false}, // GumBody9
{73,3,24.00000f,false}, // GumLid9
{76,10,24.00000f,false}, // GumBody10
{86,10,24.00000f,false}, // GumLid10
{96,7,24.00000f,true}, // GumLegs
{103,7,24.00000f,true}, // GumShadow
{110,11,24.00000f,true}, // GumDust
{121,11,24.00000f,true}, // GumBroken
{132,9,24.00000f,false}, // GumBrokenTurn
{141,8,24.00000f,true}, // GumSpark
{149,19,24.00000f,false}, // GumHead
{168,9,24.00000f,true}, // WaffleFlap
{177,10,24.00000f,false}, // WaffleTurn
{187,9,24.00000f,false}, // WaffleTuck
{196,2,24.00000f,true}, // WaffleTuckLoop
{198,5,24.00000f,false}, // WaffleBurst
{203,15,24.00000f,false}, // WaffleReturn
{218,9,24.00000f,true}, // WaffleMouth
{227,9,24.00000f,true}, // WafflePart0
{236,9,24.00000f,true}, // WafflePart1
{245,3,12.00000f,true}, // WafflePart2
{248,3,12.00000f,true}, // WafflePart3
{251,3,12.00000f,true}, // WafflePart4
{254,3,12.00000f,true}, // WafflePart5
{257,3,12.00000f,true}, // WafflePart6
{260,3,12.00000f,true}, // WafflePart7
{263,21,24.00000f,false}, // WaffleDead
{284,21,24.00000f,false}, // WaffleDeadMouth
{305,11,24.00000f,false}, // WaffleSplit
{316,13,24.00000f,false}, // WaffleReform
{329,32,24.00000f,false}, // CornTurnA
{361,7,24.00000f,false}, // CornBetween
{368,4,24.00000f,false}, // CornTurnB
{372,7,24.00000f,false}, // CornTurnEnd
{379,12,24.00000f,false}, // CornDeathStart
{391,24,24.00000f,true}, // CornDeath
{415,10,24.00000f,false}, // TinyAppear
{425,21,24.00000f,true}, // Tiny
{446,17,24.00000f,false}, // TinyDeath
{463,3,24.00000f,false}, // CakeStart
{466,8,24.00000f,false}, // CakeUp
{474,16,24.00000f,false}, // CakeCurl
{490,5,24.00000f,false}, // CakeFall
{495,6,24.00000f,false}, // CakeFlat
{501,2,24.00000f,true}, // CakeHold
{503,45,24.00000f,false}, // CakeDeath
{548,12,24.00000f,false}, // SplashA
{560,11,24.00000f,false}, // SplashB
{571,11,24.00000f,false}, // SplashC
{582,12,24.00000f,true}, // Jaw
{594,10,24.00000f,false}, // JawTurn
{604,156,24.00000f,false}, // JawDeath
{760,3,24.00000f,true}, // JawGhost
{763,3,12.00000f,true}, // MiniBlue
{766,5,12.00000f,false}, // MiniBlueTurn
{771,5,24.00000f,false}, // MiniBlueDie
{776,5,12.00000f,false}, // MiniBlueDie2
{781,3,12.00000f,true}, // MiniRed
{784,5,12.00000f,false}, // MiniRedTurn
{789,5,24.00000f,false}, // MiniRedDie
{794,5,12.00000f,false}, // MiniRedDie2
{799,7,24.00000f,true}, // Bean
{806,4,24.00000f,false}, // BeanDie
{810,7,24.00000f,true}, // PinkBean
{817,4,24.00000f,false}, // PinkBeanDie
{821,28,24.00000f,true}, // Pop0
{849,28,24.00000f,true}, // PopFx0
{877,28,24.00000f,true}, // Pop1
{905,28,24.00000f,true}, // PopFx1
{933,28,24.00000f,true}, // Pop2
{961,28,24.00000f,true}, // PopFx2
{989,3,12.00000f,true}, // Ball0
{992,10,24.00000f,false}, // BallDie0
{1002,3,12.00000f,true}, // Ball1
{1005,10,24.00000f,false}, // BallDie1
{1015,3,12.00000f,true}, // Ball2
{1018,8,24.00000f,false}, // BallDie2
{1026,3,12.00000f,true}, // Ball3
{1029,8,24.00000f,false}, // BallDie3
{1037,3,12.00000f,true}, // Ball4
{1040,8,24.00000f,false}, // BallDie4
{1048,3,12.00000f,true}, // Ball5
{1051,7,24.00000f,false}, // BallDie5
{1058,7,24.00000f,false}, // BallTrail
{1065,5,24.00000f,true}, // Head
{1070,31,24.00000f,true}, // Mint
{1101,3,24.00000f,true}, // MintShine
{1104,3,24.00000f,true}, // MintShadow
{1107,3,12.00000f,true}, // Platform
{1110,7,24.00000f,true}, // FlapL
{1117,7,24.00000f,true}, // FlapR
{1124,5,24.00000f,true}, // FlapFastL
{1129,5,24.00000f,true}, // FlapFastR
{1134,10,24.00000f,false}, // Sweat
{1144,14,24.00000f,true}, // WafflePain
{1158,15,24.00000f,true}, // WaffleTrail
{1173,3,24.00000f,true}, // WaffleTrailDie
{1176,4,24.00000f,false}, // BeanDieB
{1180,4,24.00000f,false}, // PinkBeanDieB
{1184,14,24.00000f,false}, // Poof
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
inline constexpr int16_t gum_body[11] = {0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
inline constexpr int16_t gum_lid[11] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21};
inline constexpr int16_t waffle_part[8] = {36, 37, 38, 39, 40, 41, 42, 43};
inline constexpr int16_t pop_ball[3] = {83, 85, 87};
inline constexpr int16_t pop_fx[3] = {84, 86, 88};
inline constexpr int16_t gum_ball[6] = {89, 91, 93, 95, 97, 99};
inline constexpr int16_t gum_die[6] = {90, 92, 94, 96, 98, 100};
}
namespace baroness_bg {
constexpr int pages = 58;
enum Clip { Sky, Far, Near, Fence, Floor, HillsA, HillsB, Cloud1, Cloud2, Cloud3, Cloud4, Cloud5, Candy1, Candy2, Candy3, Candy4, Low, Mid, Lantern, FarLantern, Ground, FloorFix, FloorEnd, Border, FenceEnd, WallFix, Wing1, Wing2, C0_MAIN, C0_BLACK, C0_WALL, C0_TOP, C0_BLINK, C1_MAIN, C1_BLACK, C2_MAIN, C2_BLACK, C2_TOP, C2_BOTTOM, C3_MAIN, C3_BLACK, C4_MAIN, C4_LADY, C5_MAIN, C5_LADY, C5_WALL, C6_MAIN, C6_LADY, C6_LADY_TOP, C6_WALL, C7_MAIN, C7_LADY, C7_WALL, C8_MAIN, C8_LADY, C8_WALL, C9_MAIN, C9_LADY, C9_WALL, C10_MAIN, C10_LADY, C10_LADY_TOP, C10_WALL, C10_ARM_L, C10_ARM_R, C11_MAIN, C11_LADY, C11_LADY_TOP, C11_ARM_L, C11_ARM_R, C12_MAIN, C12_BLACK, C12_WALL, C12_TOP, C12_BOTTOM, C12_TEETH, C12_LADY, C12_LADY_TOP, C13_MAIN, C13_BLACK, C13_WALL, C13_TOP, C13_BOTTOM, C13_TEETH, C13_LADY, C13_LADY_TOP, C14_MAIN, C14_WALL, C15_MAIN, C15_WALL, WallStill, BlackStill, ArmChaseL, ArmChaseR, ArmDeathL, ArmDeathR, TeethOpen, TeethClose, Eyes, EyesTop, Defeat, Lady1, Lady2, Lady3, Lady4, Lady5, Lady6, Lady7, Lady8, Lady9, Lady10, Lady11, Lady12, Lady13, Lady14, Lady15, Cane, Portrait };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // Sky
{1,1,12.00000f,true}, // Far
{2,1,12.00000f,true}, // Near
{3,1,12.00000f,true}, // Fence
{4,1,12.00000f,true}, // Floor
{5,1,12.00000f,true}, // HillsA
{6,1,12.00000f,true}, // HillsB
{7,1,12.00000f,true}, // Cloud1
{8,1,12.00000f,true}, // Cloud2
{9,1,12.00000f,true}, // Cloud3
{10,1,12.00000f,true}, // Cloud4
{11,1,12.00000f,true}, // Cloud5
{12,1,12.00000f,true}, // Candy1
{13,1,12.00000f,true}, // Candy2
{14,1,12.00000f,true}, // Candy3
{15,1,12.00000f,true}, // Candy4
{16,1,12.00000f,true}, // Low
{17,1,12.00000f,true}, // Mid
{18,1,12.00000f,true}, // Lantern
{19,1,12.00000f,true}, // FarLantern
{20,1,12.00000f,true}, // Ground
{21,1,12.00000f,true}, // FloorFix
{22,1,12.00000f,true}, // FloorEnd
{23,1,12.00000f,true}, // Border
{24,1,12.00000f,true}, // FenceEnd
{25,1,12.00000f,true}, // WallFix
{26,1,12.00000f,true}, // Wing1
{27,1,12.00000f,true}, // Wing2
{28,21,24.00000f,true}, // C0_MAIN
{49,21,24.00000f,true}, // C0_BLACK
{70,21,24.00000f,true}, // C0_WALL
{91,21,24.00000f,true}, // C0_TOP
{112,21,24.00000f,true}, // C0_BLINK
{133,10,24.00000f,false}, // C1_MAIN
{143,10,24.00000f,false}, // C1_BLACK
{153,3,12.00000f,true}, // C2_MAIN
{156,3,12.00000f,true}, // C2_BLACK
{159,3,12.00000f,true}, // C2_TOP
{162,3,12.00000f,true}, // C2_BOTTOM
{165,10,24.00000f,false}, // C3_MAIN
{175,10,24.00000f,false}, // C3_BLACK
{185,1,24.00000f,false}, // C4_MAIN
{186,1,24.00000f,false}, // C4_LADY
{187,1,24.00000f,false}, // C5_MAIN
{188,1,24.00000f,false}, // C5_LADY
{189,1,24.00000f,false}, // C5_WALL
{190,6,24.00000f,true}, // C6_MAIN
{196,6,24.00000f,true}, // C6_LADY
{202,6,24.00000f,true}, // C6_LADY_TOP
{208,6,24.00000f,true}, // C6_WALL
{214,1,24.00000f,false}, // C7_MAIN
{215,1,24.00000f,false}, // C7_LADY
{216,1,24.00000f,false}, // C7_WALL
{217,13,24.00000f,false}, // C8_MAIN
{230,13,24.00000f,false}, // C8_LADY
{243,13,24.00000f,false}, // C8_WALL
{256,1,24.00000f,false}, // C9_MAIN
{257,1,24.00000f,false}, // C9_LADY
{258,1,24.00000f,false}, // C9_WALL
{259,21,24.00000f,false}, // C10_MAIN
{280,21,24.00000f,false}, // C10_LADY
{301,21,24.00000f,false}, // C10_LADY_TOP
{322,21,24.00000f,false}, // C10_WALL
{343,21,24.00000f,false}, // C10_ARM_L
{364,21,24.00000f,false}, // C10_ARM_R
{385,5,24.00000f,false}, // C11_MAIN
{390,5,24.00000f,false}, // C11_LADY
{395,5,24.00000f,false}, // C11_LADY_TOP
{400,5,24.00000f,false}, // C11_ARM_L
{405,5,24.00000f,false}, // C11_ARM_R
{410,21,24.00000f,true}, // C12_MAIN
{431,21,24.00000f,true}, // C12_BLACK
{452,21,24.00000f,true}, // C12_WALL
{473,21,24.00000f,true}, // C12_TOP
{494,21,24.00000f,true}, // C12_BOTTOM
{515,21,24.00000f,true}, // C12_TEETH
{536,21,24.00000f,true}, // C12_LADY
{557,21,24.00000f,true}, // C12_LADY_TOP
{578,42,24.00000f,false}, // C13_MAIN
{620,42,24.00000f,false}, // C13_BLACK
{662,42,24.00000f,false}, // C13_WALL
{704,42,24.00000f,false}, // C13_TOP
{746,42,24.00000f,false}, // C13_BOTTOM
{788,42,24.00000f,false}, // C13_TEETH
{830,42,24.00000f,false}, // C13_LADY
{872,42,24.00000f,false}, // C13_LADY_TOP
{914,24,24.00000f,true}, // C14_MAIN
{938,24,24.00000f,true}, // C14_WALL
{962,3,12.00000f,true}, // C15_MAIN
{965,3,12.00000f,true}, // C15_WALL
{968,1,12.00000f,true}, // WallStill
{969,1,12.00000f,true}, // BlackStill
{970,23,24.00000f,true}, // ArmChaseL
{993,23,24.00000f,true}, // ArmChaseR
{1016,20,24.00000f,true}, // ArmDeathL
{1036,20,24.00000f,true}, // ArmDeathR
{1056,6,24.00000f,false}, // TeethOpen
{1062,5,24.00000f,false}, // TeethClose
{1067,12,24.00000f,true}, // Eyes
{1079,12,24.00000f,true}, // EyesTop
{1091,24,24.00000f,true}, // Defeat
{1115,1,24.00000f,true}, // Lady1
{1116,70,24.00000f,false}, // Lady2
{1186,18,24.00000f,false}, // Lady3
{1204,4,12.00000f,true}, // Lady4
{1208,10,24.00000f,false}, // Lady5
{1218,10,24.00000f,false}, // Lady6
{1228,13,24.00000f,false}, // Lady7
{1241,8,24.00000f,true}, // Lady8
{1249,12,24.00000f,false}, // Lady9
{1261,14,24.00000f,false}, // Lady10
{1275,6,12.00000f,true}, // Lady11
{1281,6,24.00000f,false}, // Lady12
{1287,3,12.00000f,true}, // Lady13
{1290,8,24.00000f,false}, // Lady14
{1298,23,24.00000f,true}, // Lady15
{1321,12,24.00000f,false}, // Cane
{1333,6,12.00000f,true}, // Portrait
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
enum CastlePart { MAIN, BLACK, WALL, TOP, BOTTOM, TEETH, LADY, LADY_TOP, ARM_L, ARM_R, BLINK, PARTS };
inline constexpr int16_t castle_part[16][11] = {
    {28, 29, 30, 31, -1, -1, -1, -1, -1, -1, 32},
    {33, 34, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {35, 36, -1, 37, 38, -1, -1, -1, -1, -1, -1},
    {39, 40, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {41, -1, -1, -1, -1, -1, 42, -1, -1, -1, -1},
    {43, -1, 45, -1, -1, -1, 44, -1, -1, -1, -1},
    {46, -1, 49, -1, -1, -1, 47, 48, -1, -1, -1},
    {50, -1, 52, -1, -1, -1, 51, -1, -1, -1, -1},
    {53, -1, 55, -1, -1, -1, 54, -1, -1, -1, -1},
    {56, -1, 58, -1, -1, -1, 57, -1, -1, -1, -1},
    {59, -1, 62, -1, -1, -1, 60, 61, 63, 64, -1},
    {65, -1, -1, -1, -1, -1, 66, 67, 68, 69, -1},
    {70, 71, 72, 73, 74, 75, 76, 77, -1, -1, -1},
    {78, 79, 80, 81, 82, 83, 84, 85, -1, -1, -1},
    {86, -1, 87, -1, -1, -1, -1, -1, -1, -1, -1},
    {88, -1, 89, -1, -1, -1, -1, -1, -1, -1, -1}
};
inline constexpr int16_t lady_clip[16] = {-1, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115};
}
namespace baroness_tab {
constexpr unsigned bytes = 69152;
// Reparte la memoria donde se leyo assets/baroness.tab.
inline void use(const unsigned char* at) {
    baroness_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    baroness_art::parts = reinterpret_cast<const SpritePart*>(at + 16772);
    baroness_art::first = reinterpret_cast<const uint16_t*>(at + 31430);
    baroness_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 33826);
    baroness_bg::parts = reinterpret_cast<const SpritePart*>(at + 52572);
    baroness_bg::first = reinterpret_cast<const uint16_t*>(at + 66474);
}
}
