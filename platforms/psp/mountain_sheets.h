#pragma once
#include <cstdint>
// GENERADO por platforms/psp/pack_mountain.py. No editar a mano.
// Rugged Ridge en PSP: lo mismo que shared/mountain_atlas.h, con sus hojas a la medida de la pantalla. Las tablas largas
// se leen de assets/mountain.tab.
namespace mountain_art
{
constexpr int pages = 55;
// Un trozo: rectangulo en texeles, esquina respecto al pivote y unidades por texel. `more`: le sigue otro del mismo dibujo.
struct Image { uint8_t page, more; int16_t x, y, w, h; float left, top, ux, uy; };
struct Key { float t; int16_t spr; float x, y; };
struct Track { uint16_t first, count; int16_t order; uint8_t layer; float sx, sy; };
struct Clip { float len, end; bool loop; uint8_t tracks; uint16_t first; };
struct Decor { uint16_t spr; float x, y, speed, speed_y, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer, mode; int8_t link, drift; uint8_t clip; float lo, hi; };
static_assert(sizeof(Image) == 28 && sizeof(Key) == 16 && sizeof(Track) == 16 && sizeof(Decor) == 52, "mountain.tab");

enum ClipId : uint16_t
{
    Miner_RopeHold = 0,
    Miner_JumpLoop = 1,
    Miner_JumpEnd = 2,
    Miner_Idle = 3,
    Miner_Attack = 4,
    Miner_Catch = 5,
    Miner_Turn = 6,
    Miner_JumpStart = 7,
    Rope_False = 8,
    Rope_Pull = 9,
    Rope_Jump = 10,
    Pickaxe_animplatforminglevelminerpickaxe = 11,
    Satyr_Intro = 12,
    Satyr_IntroContinue = 13,
    Satyr_Skip = 14,
    Satyr_Skip2 = 15,
    Satyr_Turn = 16,
    Satyr_TurnEnd = 17,
    MudSmall_False = 18,
    MudSmall_Idle = 19,
    MudSmall_Outro = 20,
    MudSmall_Intro = 21,
    MudLarge_False = 22,
    MudLarge_Walk = 23,
    MudLarge_Outro = 24,
    MudLarge_Intro = 25,
    SplashSmall_Pick = 26,
    SplashSmall_SplashB = 27,
    SplashSmall_SplashA = 28,
    SplashLarge_Pick = 29,
    SplashLarge_SplashB = 30,
    SplashLarge_SplashA = 31,
    Dragon_Idle = 32,
    Dragon_Shoot = 33,
    Dragon_FlyUp = 34,
    DragonTail_False = 35,
    DragonTail_Tail = 36,
    DragonSide_Idle = 37,
    DragonSide_Shoot = 38,
    DragonSide_FlyUp = 39,
    Fire_animplatforminglevelbabydragonfireball = 40,
    Fire_animplatforminglevelbabydragonfireballpink = 41,
    FireTrail_NewState = 42,
    FireTrail_PuffB = 43,
    FireTrail_A = 44,
    FireTrail_PuffA = 45,
    Muzzle_A = 46,
    Muzzle_B = 47,
    Flamer_FlameAppearLoop = 48,
    Flamer_FlameAppear = 49,
    Flamer_False = 50,
    FlamerFlamer_False = 51,
    FlamerFlamer_FlameFace = 52,
    Fan_False = 53,
    Fan_Roar = 54,
    Fan_Death = 55,
    Fan_Intro = 56,
    Fan_RoarEnd = 57,
    FanWind_False = 58,
    FanWind_Windloop = 59,
    FanWind_WindIntro = 60,
    FanWind_WindOutro = 61,
    Wall_False = 62,
    Wall_WallIdle = 63,
    Wall_WallDeath = 64,
    Wall_WallDeathBoil = 65,
    Wall_WallIntro = 66,
    WallShield_False = 67,
    WallShield_ShieldIdle = 68,
    WallFace_False = 69,
    WallFace_FaceDeath = 70,
    WallFace_FaceAttack = 71,
    WallFace_FaceDeathLoop = 72,
    WallFace_FaceIdle = 73,
    Oil_Boil = 74,
    Oil_Hit = 75,
    Oil_animplatforminglevelmountainwallprojectileboilpink = 76,
    Oil_animplatforminglevelmountainwallprojectilehitgroundpink = 77,
    OilPink_animplatforminglevelmountainwallprojectileboilpink = 78,
    OilPink_Boil = 79,
    OilPink_Hit = 80,
    Spit_animplatforminglevelmountainwallprojectileeffect = 81,
    Spit_animplatforminglevelmountainwallprojectileeffectpink = 82,
    Cyclops_False = 83,
    Cyclops_Fall = 84,
    Cyclops_Run = 85,
    Peek_PeekIdle = 86,
    PeekEyelid_False = 87,
    PeekEyelid_PeekBlink = 88,
    PeekPupil_PupilLeft = 89,
    PeekPupil_PupilCenterToRight = 90,
    PeekPupil_PupilCentre = 91,
    PeekPupil_PupilLeftToCenter = 92,
    PeekPupil_PupilRight = 93,
    PeekPupil_PupilCenterToLeft = 94,
    PeekPupil_PupilRightToCenter = 95,
    Scale_ScaleIdle = 96,
    Scale_DownStart = 97,
    Scale_DownLoop = 98,
    Scale_DownEnd = 99,
    Scale_UpStart = 100,
    Scale_UpLoop = 101,
    Scale_UpEnd = 102,
    GiantA_animplatforminglevelmountaingiantplatformaanim = 103,
    GiantB_animplatforminglevelmountaingiantplatformb = 104,
    GiantC_animplatforminglevelmountaingiantplatformc = 105,
    GiantD_animplatforminglevelmountaingiantplatformd = 106,
    GiantE_animplatforminglevelmountaingiantplatforme = 107,
    SmallA_animplatforminglevelmountainsmallplatforma = 108,
    SmallB_animplatforminglevelmountainsmallplatformb = 109,
    SmallC_animplatforminglevelmountainsmallplatformc = 110,
    PieceB_animplatforminglevelmountaingiantplatpieceb = 111,
    PieceC_animplatforminglevelmountaingiantplatpiecec = 112,
    PieceD_animplatforminglevelmountaingiantplatpieced = 113,
    PieceE_animplatforminglevelmountaingiantplatpiecee = 114,
    PieceF_animplatforminglevelmountaingiantplatpiecef = 115,
    PieceG_animplatforminglevelmountaingiantplatpieceg = 116,
    PieceH_animplatforminglevelmountaingiantplatpieceh = 117,
    PieceI_animplatforminglevelmountaingiantplatpiecei = 118,
    PieceJ_animplatforminglevelmountaingiantplatpiecej = 119,
    PieceK_animplatforminglevelmountaingiantplatpiecek = 120,
    PieceL_animplatforminglevelmountaingiantplatpiecel = 121,
    PieceM_animplatforminglevelmountaingiantplatpiecem = 122,
    Break_A = 123,
    Break_B = 124,
    Break_C = 125,
    BreakFast_A = 126,
    BreakFast_B = 127,
    BreakFast_C = 128,
    Propeller_animplatforminglevelpropellor = 129,
    Coin_animlevelcoinidle = 130,
    Coin_animlevelcoindeath = 131,
    Coin_animlevelcoindeathreverse = 132,
    SmallBang_A = 133,
    SmallBang_B = 134,
    SmallBang_C = 135,
    SmallZap_A = 136,
    SmallStars_A = 137,
    SmallStars_B = 138,
    BigBang_A = 139,
    BigBang_B = 140,
    BigBang_C = 141,
    BigZap_A = 142,
    BigStars_A = 143,
    BigStars_B = 144,
    SatyrShadow_Idle = 145,
    CLIPS
};
/// Primer estado de cada capa de cada Animator (el core cuenta los estados desde ahi).
constexpr uint16_t MinerBase = 0;
constexpr uint16_t RopeBase = 8;
constexpr uint16_t PickaxeBase = 11;
constexpr uint16_t SatyrBase = 12;
constexpr uint16_t MudSmallBase = 18;
constexpr uint16_t MudLargeBase = 22;
constexpr uint16_t SplashSmallBase = 26;
constexpr uint16_t SplashLargeBase = 29;
constexpr uint16_t DragonBase = 32;
constexpr uint16_t DragonTailBase = 35;
constexpr uint16_t DragonSideBase = 37;
constexpr uint16_t FireBase = 40;
constexpr uint16_t FireTrailBase = 42;
constexpr uint16_t MuzzleBase = 46;
constexpr uint16_t FlamerBase = 48;
constexpr uint16_t FlamerFlamerBase = 51;
constexpr uint16_t FanBase = 53;
constexpr uint16_t FanWindBase = 58;
constexpr uint16_t WallBase = 62;
constexpr uint16_t WallShieldBase = 67;
constexpr uint16_t WallFaceBase = 69;
constexpr uint16_t OilBase = 74;
constexpr uint16_t OilPinkBase = 78;
constexpr uint16_t SpitBase = 81;
constexpr uint16_t CyclopsBase = 83;
constexpr uint16_t PeekBase = 86;
constexpr uint16_t PeekEyelidBase = 87;
constexpr uint16_t PeekPupilBase = 89;
constexpr uint16_t ScaleBase = 96;
constexpr uint16_t GiantABase = 103;
constexpr uint16_t GiantBBase = 104;
constexpr uint16_t GiantCBase = 105;
constexpr uint16_t GiantDBase = 106;
constexpr uint16_t GiantEBase = 107;
constexpr uint16_t SmallABase = 108;
constexpr uint16_t SmallBBase = 109;
constexpr uint16_t SmallCBase = 110;
constexpr uint16_t PieceBBase = 111;
constexpr uint16_t PieceCBase = 112;
constexpr uint16_t PieceDBase = 113;
constexpr uint16_t PieceEBase = 114;
constexpr uint16_t PieceFBase = 115;
constexpr uint16_t PieceGBase = 116;
constexpr uint16_t PieceHBase = 117;
constexpr uint16_t PieceIBase = 118;
constexpr uint16_t PieceJBase = 119;
constexpr uint16_t PieceKBase = 120;
constexpr uint16_t PieceLBase = 121;
constexpr uint16_t PieceMBase = 122;
constexpr uint16_t BreakBase = 123;
constexpr uint16_t BreakFastBase = 126;
constexpr uint16_t PropellerBase = 129;
constexpr uint16_t CoinBase = 130;
constexpr uint16_t SmallBangBase = 133;
constexpr uint16_t SmallZapBase = 136;
constexpr uint16_t SmallStarsBase = 137;
constexpr uint16_t BigBangBase = 139;
constexpr uint16_t BigZapBase = 142;
constexpr uint16_t BigStarsBase = 143;
constexpr uint16_t SatyrShadowBase = 145;

inline constexpr Clip clips[] = {
    {0.3333f, 0.3333f, true, 1, 0}, // Miner_RopeHold
    {0.2083f, 0.2083f, true, 1, 1}, // Miner_JumpLoop
    {0.2917f, 0.2917f, true, 1, 2}, // Miner_JumpEnd
    {0.5f, 0.5f, true, 3, 3}, // Miner_Idle
    {1.2083f, 1.2083f, false, 3, 6}, // Miner_Attack
    {0.25f, 0.25f, true, 3, 9}, // Miner_Catch
    {0.5833f, 0.5833f, true, 3, 12}, // Miner_Turn
    {0.2917f, 0.2917f, true, 1, 15}, // Miner_JumpStart
    {0.0f, 0.0f, false, 0, 16}, // Rope_False
    {0.2917f, 0.2917f, false, 1, 16}, // Rope_Pull
    {0.2917f, 0.2917f, false, 1, 17}, // Rope_Jump
    {0.125f, 0.125f, true, 1, 18}, // Pickaxe_animplatforminglevelminerpickaxe
    {0.4167f, 0.4167f, true, 1, 19}, // Satyr_Intro
    {0.375f, 0.375f, true, 1, 20}, // Satyr_IntroContinue
    {1.0f, 1.0f, true, 1, 21}, // Satyr_Skip
    {0.0417f, 0.0417f, true, 1, 22}, // Satyr_Skip2
    {0.1667f, 0.1667f, true, 1, 23}, // Satyr_Turn
    {1.0417f, 1.0417f, true, 1, 24}, // Satyr_TurnEnd
    {0.0f, 0.0f, false, 0, 25}, // MudSmall_False
    {1.3333f, 1.3333f, true, 1, 25}, // MudSmall_Idle
    {0.75f, 0.75f, true, 1, 26}, // MudSmall_Outro
    {1.0417f, 1.0417f, true, 1, 27}, // MudSmall_Intro
    {0.0f, 0.0f, false, 0, 28}, // MudLarge_False
    {1.3333f, 1.3333f, true, 1, 28}, // MudLarge_Walk
    {0.7917f, 0.7917f, true, 1, 29}, // MudLarge_Outro
    {1.0833f, 1.0833f, true, 1, 30}, // MudLarge_Intro
    {0.0f, 0.0f, false, 0, 31}, // SplashSmall_Pick
    {0.5f, 0.4583f, true, 1, 31}, // SplashSmall_SplashB
    {0.4167f, 0.375f, true, 1, 32}, // SplashSmall_SplashA
    {0.0f, 0.0f, false, 0, 33}, // SplashLarge_Pick
    {0.5f, 0.4583f, true, 1, 33}, // SplashLarge_SplashB
    {0.4167f, 0.375f, true, 1, 34}, // SplashLarge_SplashA
    {0.7917f, 0.7917f, true, 1, 35}, // Dragon_Idle
    {1.125f, 1.125f, true, 1, 36}, // Dragon_Shoot
    {0.2083f, 0.2083f, true, 1, 37}, // Dragon_FlyUp
    {0.0f, 0.0f, false, 0, 38}, // DragonTail_False
    {0.3333f, 0.3333f, true, 1, 38}, // DragonTail_Tail
    {0.4167f, 0.4167f, true, 1, 39}, // DragonSide_Idle
    {0.8333f, 0.8333f, true, 1, 40}, // DragonSide_Shoot
    {0.2083f, 0.2083f, true, 1, 41}, // DragonSide_FlyUp
    {0.8333f, 0.8333f, true, 1, 42}, // Fire_animplatforminglevelbabydragonfireball
    {0.8333f, 0.8333f, true, 1, 43}, // Fire_animplatforminglevelbabydragonfireballpink
    {0.0f, 0.0f, false, 0, 44}, // FireTrail_NewState
    {0.5333f, 0.4667f, false, 1, 44}, // FireTrail_PuffB
    {0.0f, 0.0f, false, 0, 45}, // FireTrail_A
    {0.6f, 0.5333f, false, 1, 45}, // FireTrail_PuffA
    {0.5833f, 0.5833f, true, 1, 46}, // Muzzle_A
    {0.5833f, 0.5833f, true, 1, 47}, // Muzzle_B
    {0.0833f, 0.0833f, true, 1, 48}, // Flamer_FlameAppearLoop
    {0.25f, 0.25f, false, 1, 49}, // Flamer_FlameAppear
    {0.0f, 0.0f, false, 0, 50}, // Flamer_False
    {0.0f, 0.0f, false, 0, 50}, // FlamerFlamer_False
    {1.25f, 1.25f, true, 2, 50}, // FlamerFlamer_FlameFace
    {0.0f, 0.0f, false, 0, 52}, // Fan_False
    {0.1667f, 0.1667f, true, 1, 52}, // Fan_Roar
    {0.9167f, 0.9167f, false, 4, 53}, // Fan_Death
    {0.9583f, 0.9583f, false, 1, 57}, // Fan_Intro
    {0.4583f, 0.4583f, false, 1, 58}, // Fan_RoarEnd
    {0.0f, 0.0f, false, 0, 59}, // FanWind_False
    {0.25f, 0.25f, true, 1, 59}, // FanWind_Windloop
    {0.2083f, 0.2083f, true, 1, 60}, // FanWind_WindIntro
    {0.25f, 0.25f, true, 1, 61}, // FanWind_WindOutro
    {0.0f, 0.0f, false, 0, 62}, // Wall_False
    {0.375f, 0.375f, true, 3, 62}, // Wall_WallIdle
    {0.4167f, 0.4167f, false, 2, 65}, // Wall_WallDeath
    {0.25f, 0.25f, true, 2, 67}, // Wall_WallDeathBoil
    {0.5417f, 0.5417f, false, 1, 69}, // Wall_WallIntro
    {0.0f, 0.0f, false, 0, 70}, // WallShield_False
    {0.25f, 0.25f, true, 1, 70}, // WallShield_ShieldIdle
    {0.0f, 0.0f, false, 0, 71}, // WallFace_False
    {0.4167f, 0.4167f, false, 1, 71}, // WallFace_FaceDeath
    {0.9583f, 0.9583f, true, 1, 72}, // WallFace_FaceAttack
    {0.2917f, 0.2917f, true, 1, 73}, // WallFace_FaceDeathLoop
    {0.25f, 0.25f, true, 1, 74}, // WallFace_FaceIdle
    {0.25f, 0.25f, true, 1, 75}, // Oil_Boil
    {0.2917f, 0.2917f, false, 1, 76}, // Oil_Hit
    {0.25f, 0.25f, true, 1, 77}, // Oil_animplatforminglevelmountainwallprojectileboilpink
    {0.2917f, 0.2917f, true, 1, 78}, // Oil_animplatforminglevelmountainwallprojectilehitgroundpink
    {0.25f, 0.25f, true, 1, 79}, // OilPink_animplatforminglevelmountainwallprojectileboilpink
    {0.25f, 0.25f, true, 1, 80}, // OilPink_Boil
    {0.2917f, 0.2917f, true, 1, 81}, // OilPink_Hit
    {0.25f, 0.2083f, true, 1, 82}, // Spit_animplatforminglevelmountainwallprojectileeffect
    {0.25f, 0.25f, false, 1, 83}, // Spit_animplatforminglevelmountainwallprojectileeffectpink
    {0.0f, 0.0f, false, 0, 84}, // Cyclops_False
    {1.0417f, 1.0417f, false, 1, 84}, // Cyclops_Fall
    {0.8571f, 0.8571f, true, 2, 85}, // Cyclops_Run
    {0.3333f, 0.3333f, true, 2, 87}, // Peek_PeekIdle
    {0.0f, 0.0f, false, 0, 89}, // PeekEyelid_False
    {0.4167f, 0.4167f, true, 1, 89}, // PeekEyelid_PeekBlink
    {0.25f, 0.25f, true, 1, 90}, // PeekPupil_PupilLeft
    {0.2083f, 0.2083f, true, 1, 91}, // PeekPupil_PupilCenterToRight
    {0.3333f, 0.3333f, true, 1, 92}, // PeekPupil_PupilCentre
    {0.2083f, 0.2083f, true, 1, 93}, // PeekPupil_PupilLeftToCenter
    {0.25f, 0.25f, true, 1, 94}, // PeekPupil_PupilRight
    {0.2083f, 0.2083f, true, 1, 95}, // PeekPupil_PupilCenterToLeft
    {0.2083f, 0.2083f, true, 1, 96}, // PeekPupil_PupilRightToCenter
    {0.25f, 0.25f, true, 2, 97}, // Scale_ScaleIdle
    {0.125f, 0.125f, true, 2, 99}, // Scale_DownStart
    {0.3333f, 0.3333f, true, 2, 101}, // Scale_DownLoop
    {0.1667f, 0.1667f, true, 2, 103}, // Scale_DownEnd
    {0.125f, 0.125f, true, 2, 105}, // Scale_UpStart
    {0.3333f, 0.3333f, true, 2, 107}, // Scale_UpLoop
    {0.1667f, 0.1667f, true, 2, 109}, // Scale_UpEnd
    {0.25f, 0.25f, true, 1, 111}, // GiantA_animplatforminglevelmountaingiantplatformaanim
    {0.25f, 0.25f, true, 1, 112}, // GiantB_animplatforminglevelmountaingiantplatformb
    {0.25f, 0.25f, true, 1, 113}, // GiantC_animplatforminglevelmountaingiantplatformc
    {0.25f, 0.25f, true, 1, 114}, // GiantD_animplatforminglevelmountaingiantplatformd
    {0.25f, 0.25f, true, 1, 115}, // GiantE_animplatforminglevelmountaingiantplatforme
    {0.25f, 0.25f, true, 1, 116}, // SmallA_animplatforminglevelmountainsmallplatforma
    {0.25f, 0.25f, true, 1, 117}, // SmallB_animplatforminglevelmountainsmallplatformb
    {0.25f, 0.25f, true, 1, 118}, // SmallC_animplatforminglevelmountainsmallplatformc
    {0.3333f, 0.3333f, true, 1, 119}, // PieceB_animplatforminglevelmountaingiantplatpieceb
    {0.3333f, 0.3333f, true, 1, 120}, // PieceC_animplatforminglevelmountaingiantplatpiecec
    {0.3333f, 0.3333f, true, 1, 121}, // PieceD_animplatforminglevelmountaingiantplatpieced
    {0.3333f, 0.3333f, true, 1, 122}, // PieceE_animplatforminglevelmountaingiantplatpiecee
    {0.3333f, 0.3333f, true, 1, 123}, // PieceF_animplatforminglevelmountaingiantplatpiecef
    {0.3333f, 0.3333f, true, 1, 124}, // PieceG_animplatforminglevelmountaingiantplatpieceg
    {0.3333f, 0.3333f, true, 1, 125}, // PieceH_animplatforminglevelmountaingiantplatpieceh
    {0.3333f, 0.3333f, true, 1, 126}, // PieceI_animplatforminglevelmountaingiantplatpiecei
    {0.3333f, 0.3333f, true, 1, 127}, // PieceJ_animplatforminglevelmountaingiantplatpiecej
    {0.3333f, 0.3333f, true, 1, 128}, // PieceK_animplatforminglevelmountaingiantplatpiecek
    {0.3333f, 0.3333f, true, 1, 129}, // PieceL_animplatforminglevelmountaingiantplatpiecel
    {0.3333f, 0.3333f, true, 1, 130}, // PieceM_animplatforminglevelmountaingiantplatpiecem
    {0.75f, 0.7083f, false, 1, 131}, // Break_A
    {0.875f, 0.8333f, false, 1, 132}, // Break_B
    {0.8333f, 0.7917f, false, 1, 133}, // Break_C
    {0.75f, 0.7083f, false, 1, 134}, // BreakFast_A
    {0.875f, 0.8333f, false, 1, 135}, // BreakFast_B
    {0.8333f, 0.7917f, false, 1, 136}, // BreakFast_C
    {0.375f, 0.375f, true, 1, 137}, // Propeller_animplatforminglevelpropellor
    {0.6667f, 0.6667f, true, 1, 138}, // Coin_animlevelcoinidle
    {0.7083f, 0.6667f, true, 1, 139}, // Coin_animlevelcoindeath
    {0.7083f, 0.7083f, false, 1, 140}, // Coin_animlevelcoindeathreverse
    {0.75f, 0.7083f, false, 1, 141}, // SmallBang_A
    {0.875f, 0.8333f, false, 1, 142}, // SmallBang_B
    {0.8333f, 0.7917f, false, 1, 143}, // SmallBang_C
    {0.7917f, 0.4583f, false, 1, 144}, // SmallZap_A
    {0.9167f, 0.625f, false, 1, 145}, // SmallStars_A
    {0.875f, 0.5833f, false, 1, 146}, // SmallStars_B
    {1.0833f, 0.8333f, false, 1, 147}, // BigBang_A
    {0.875f, 0.5833f, false, 1, 148}, // BigBang_B
    {1.2083f, 0.9583f, false, 1, 149}, // BigBang_C
    {0.8333f, 0.4583f, false, 1, 150}, // BigZap_A
    {0.9583f, 0.625f, false, 1, 151}, // BigStars_A
    {0.9583f, 0.5833f, false, 1, 152}, // BigStars_B
    {1.0f, 1.0f, false, 1, 153}, // SatyrShadow_Idle
};
/// Animados que no son enemigos: helices y plataformas (`giant`: su bit en MountainView.giant_gone).
struct Prop { uint16_t clip; int8_t mover, giant; float x, y, sx, sy; int16_t order; };
inline constexpr Prop props[] = {
    {PropellerBase, 1, -1, 1.2f, -69.9f, 0.625f, 1.0f, 0},
    {PropellerBase, 0, -1, -1.3f, -69.1f, 0.625f, 1.0f, -2},
    {SmallCBase, -1, 0, 19447.252f, 215.0f, 1.0f, 1.0f, 0},
    {GiantABase, -1, 1, 19778.0f, 331.2353f, 1.0f, 1.0f, 0},
    {GiantEBase, -1, 2, 20437.0684f, 425.0f, 1.0f, 1.0f, 0},
    {SmallABase, -1, 3, 20996.496f, 184.0019f, 1.0f, 1.0f, 0},
    {SmallBBase, -1, 4, 21379.3008f, 308.0f, 1.0f, 1.0f, 0},
    {GiantBBase, -1, 5, 21897.5605f, 431.3524f, 1.0f, 1.0f, 0},
    {SmallCBase, -1, 6, 22033.0137f, 195.7805f, 1.0f, 1.0f, 0},
    {SmallABase, -1, 7, 22245.0f, 643.0f, 1.0f, 1.0f, 0},
    {GiantDBase, -1, 8, 22757.8555f, 185.1076f, 1.0f, 1.0f, 0},
    {GiantEBase, -1, 9, 23208.051f, 361.0f, 1.0f, 1.0f, 0},
    {SmallCBase, -1, 10, 23450.8066f, 587.0f, 1.0f, 1.0f, 0},
    {SmallABase, 2, 11, 0.0f, 0.0f, 1.0f, 1.0f, 0},
    {SmallCBase, -1, 12, 24129.0f, 174.0f, 1.0f, 1.0f, 0},
    {SmallBBase, -1, 13, 24421.824f, 220.0f, 1.0f, 1.0f, 0},
    {SmallBBase, -1, 14, 24482.0f, 220.0f, 1.0f, 1.0f, -1},
    {GiantABase, -1, 15, 24563.0f, 409.0f, 1.0f, 1.0f, 0},
    {GiantEBase, -1, 16, 24655.75f, 620.0f, 1.0f, 1.0f, 0},
    {SmallABase, -1, 17, 25437.0f, 280.0f, 1.0f, 1.0f, 0},
    {SmallCBase, -1, 18, 25637.8223f, 469.0f, 1.0f, 1.0f, 0},
    {SmallBBase, -1, 19, 25816.0f, 624.0f, 1.0f, 1.0f, 0},
    {SmallBBase, -1, 20, 26131.1875f, 257.0f, 1.0f, 1.0f, 0},
    {GiantBBase, -1, 21, 26201.0f, 642.0f, 1.0f, 1.0f, 0},
    {SmallBBase, -1, 22, 26511.0f, 167.4529f, 1.0f, 1.0f, 0},
    {GiantEBase, -1, 23, 26719.0f, 655.0f, 1.0f, 1.0f, 0},
    {SmallCBase, -1, 24, 26901.0f, 277.0f, 1.0f, 1.0f, 0},
    {GiantABase, -1, 25, 27288.367f, 455.0f, 1.0f, 1.0f, 0},
    {SmallABase, -1, 26, 27647.719f, 684.0f, 1.0f, 1.0f, 0},
    {SmallBBase, -1, 27, 27876.0f, 268.0f, 1.0f, 1.0f, 0},
    {GiantDBase, -1, 28, 28025.668f, 678.0f, 1.0f, 1.0f, 0},
    {SmallCBase, -1, 29, 28272.969f, 300.0f, 1.0f, 1.0f, 0},
    {SmallCBase, -1, 30, 28346.0f, 300.0f, 1.0f, 1.0f, -1},
    {SmallBBase, -1, 31, 28486.0f, 485.0f, 1.0f, 1.0f, 0},
    {SmallBBase, -1, 32, 28564.0f, 485.0f, 1.0f, 1.0f, -1},
    {SmallCBase, -1, 33, 28754.0f, 314.0f, 1.0f, 1.0f, 0},
    {GiantBBase, -1, 34, 28856.949f, 670.0f, 1.0f, 1.0f, 0},
    {GiantCBase, -1, 35, 29249.0f, 452.0f, 1.0f, 1.0f, 0},
    {SmallABase, -1, 36, 29422.16f, 239.9829f, 1.0f, 1.0f, 0},
    {SmallBBase, -1, 37, 29724.451f, 610.0f, 1.0f, 1.0f, 0},
    {GiantEBase, -1, 38, 30133.299f, 776.0f, 1.0f, 1.0f, 0},
    {GiantABase, -1, 39, 30287.453f, 251.0f, 1.0f, 1.0f, 0},
    {SmallABase, -1, 40, 30790.156f, 413.0f, 1.0f, 1.0f, 0},
    {GiantDBase, -1, 41, 31178.895f, 490.0f, 1.0f, 1.0f, 0},
    {SmallCBase, -1, 42, 31253.0f, 701.0f, 1.0f, 1.0f, 0},
    {SmallCBase, -1, 43, 31320.0f, 701.0f, 1.0f, 1.0f, -1},
    {SmallBBase, -1, 44, 31921.0f, 229.0f, 1.0f, 1.0f, 0},
    {GiantCBase, -1, 45, 32298.0f, 602.0f, 1.0f, 1.0f, 0},
    {GiantBBase, -1, 46, 32307.93f, 379.0f, 1.0f, 1.0f, 0},
    {SmallBBase, -1, 47, 32706.23f, 689.0f, 1.0f, 1.0f, 0},
    {SmallBBase, -1, 48, 32746.0f, 689.0f, 1.0f, 1.0f, -1},
    {SmallCBase, -1, 49, 33391.0f, 324.0f, 1.0f, 1.0f, 0},
};
/// Trozos (SpriteDeathParts) que suelta cada tipo de plataforma.
struct Shards { uint16_t platform; uint8_t count; uint16_t piece[14]; };
inline constexpr Shards shards[] = {
    {GiantABase, 14, {PieceBBase, PieceFBase, PieceDBase, PieceCBase, PieceEBase, PieceJBase, PieceKBase, PieceMBase, PieceCBase, PieceDBase, PieceFBase, PieceGBase, PieceIBase, PieceKBase}},
    {GiantBBase, 14, {PieceBBase, PieceLBase, PieceCBase, PieceDBase, PieceEBase, PieceGBase, PieceKBase, PieceMBase, PieceMBase, PieceIBase, PieceJBase, PieceLBase, PieceDBase, PieceFBase}},
    {GiantCBase, 14, {PieceHBase, PieceFBase, PieceLBase, PieceKBase, PieceGBase, PieceDBase, PieceCBase, PieceEBase, PieceEBase, PieceCBase, PieceDBase, PieceGBase, PieceLBase, PieceMBase}},
    {GiantDBase, 14, {PieceHBase, PieceFBase, PieceLBase, PieceCBase, PieceDBase, PieceKBase, PieceJBase, PieceEBase, PieceEBase, PieceBBase, PieceCBase, PieceDBase, PieceFBase, PieceHBase}},
    {GiantEBase, 14, {PieceHBase, PieceFBase, PieceLBase, PieceKBase, PieceCBase, PieceDBase, PieceEBase, PieceGBase, PieceGBase, PieceGBase, PieceGBase, PieceGBase, PieceGBase, PieceGBase}},
    {SmallABase, 11, {PieceFBase, PieceEBase, PieceDBase, PieceKBase, PieceBBase, PieceFBase, PieceIBase, PieceLBase, PieceDBase, PieceEBase, PieceMBase}},
    {SmallBBase, 11, {PieceLBase, PieceJBase, PieceGBase, PieceDBase, PieceFBase, PieceHBase, PieceBBase, PieceLBase, PieceGBase, PieceDBase, PieceCBase}},
    {SmallCBase, 11, {PieceLBase, PieceMBase, PieceEBase, PieceCBase, PieceFBase, PieceHBase, PieceIBase, PieceLBase, PieceGBase, PieceCBase, PieceMBase}},
};
/// Cajas por las que se ve el bosque del castillo: izquierda, arriba, derecha, abajo.
inline constexpr float holes[][4] = {{17711.0f, 976.0f, 18663.0f, 542.0f}, {18680.0f, 990.0f, 18857.0f, 812.0f}, {18812.0f, 794.0f, 18975.0f, 517.0f}, {19169.0f, 1077.0f, 19683.0f, 635.0f}, {19894.0f, 873.0f, 20130.0f, 446.0f}, {20182.0f, 1010.0f, 20257.0f, 819.0f}, {20232.0f, 982.0f, 20520.0f, 543.0f}, {21009.0f, 646.0f, 21192.0f, 531.0f}, {21392.0f, 948.0f, 21569.0f, 770.0f}, {21638.0f, 976.0f, 21982.0f, 598.0f}, {22247.0f, 877.0f, 22482.0f, 450.0f}, {22492.0f, 991.0f, 22693.0f, 788.0f}, {23156.0f, 1077.0f, 23670.0f, 635.0f}, {23796.0f, 1097.0f, 23871.0f, 906.0f}, {23903.0f, 867.0f, 24064.0f, 766.0f}, {24103.0f, 770.0f, 24265.0f, 493.0f}, {24982.0f, 976.0f, 25326.0f, 598.0f}, {25438.0f, 649.0f, 25621.0f, 534.0f}, {26311.0f, 873.0f, 26547.0f, 446.0f}, {27225.0f, 649.0f, 27408.0f, 534.0f}, {27702.0f, 770.0f, 27864.0f, 493.0f}, {28437.0f, 1085.0f, 28725.0f, 646.0f}, {29195.0f, 952.0f, 29372.0f, 774.0f}, {29386.0f, 774.0f, 29469.0f, 563.0f}, {29877.0f, 1269.0f, 30391.0f, 827.0f}, {30341.0f, 877.0f, 30576.0f, 450.0f}, {30716.0f, 999.0f, 31060.0f, 621.0f}, {31742.0f, 770.0f, 31904.0f, 493.0f}, {32552.0f, 642.0f, 32725.0f, 533.0f}, {32590.0f, 1027.0f, 32767.0f, 849.0f}, {32861.0f, 873.0f, 33097.0f, 446.0f}, {33399.0f, 949.0f, 34924.0f, 180.0f}};
/// Lo mismo para el muro del elevador; `drag`: la caja viaja con Drag_Ruins.
struct Stone { bool drag; float left, top, right, bottom; };
inline constexpr Stone stones[] = {{true, 11340.813f, -1981.2715f, 12059.813f, -2593.2715f}, {true, 11494.813f, -2150.2715f, 12213.813f, -2762.2715f}, {false, 9116.3564f, 218.3823f, 9835.3564f, -393.6177f}, {true, 11150.813f, -1784.2715f, 11869.813f, -2396.2715f}, {false, 9301.3564f, -16.6177f, 10020.3564f, -628.6177f}};
/// ScrollingSprite: velocidad hacia la izquierda, ancho de la vuelta y copias a cada lado.
struct Drift { float speed, size; int count; };
inline constexpr Drift drifts[] = {{25.0f, 2840.4108f, 2}, {50.0f, 4271.96f, 4}, {75.0f, 2797.6128f, 4}, {125.0f, 4175.0f, 2}, {25.0f, 4869.1407f, 1}, {50.0f, 2839.0232f, 2}, {20.0f, 1961.0f, 4}, {45.0f, 1938.0f, 4}, {100.0f, 2809.134f, 4}};
/// ScrollingBackgroundElevator, relativos a su posicion en la escena: velocidad respecto al elevador, de donde
/// vuelve a salir y donde da la vuelta.
struct Loop { float rate, start_x, start_y, end_x, end_y; };
inline constexpr Loop loops[] = {{1.0f, -4.9497f, 4.9497f, -659.0235f, 657.6093f}, {1.0f, -565.6854f, 565.6854f, -1831.0f, 1894.0171f}, {1.25f, -565.6854f, 565.6854f, -4769.0f, 4642.0f}, {1.25f, -565.6854f, 565.6854f, -6218.2974f, 7034.2979f}, {0.75f, -1262.0f, 1731.0f, -3115.0f, 3027.0f}};
/// x donde empieza la caja que tapa las nubes de la montana.
constexpr float cloud_edge = 8996.84f;
/// MountainPlatformingLevelCyclopsPeek: posicion con parallax.
constexpr float peek_x = 17338.23f, peek_y = 678.25f, peek_speed = 0.05f, peek_speed_y = 0.05f;
constexpr int decor_count = 364;
constexpr int decor_front = 262;
constexpr uint16_t mugshot = 1615;
constexpr int mugshot_page = 38;
// En que tramos de la camara se usa cada hoja: bit k = de -576 + 576 k en adelante.
constexpr int zone_size = 576, zone_first = -576, zone_count = 61;
inline constexpr uint64_t sheet_zones[] = {
    0xfffffffffffull, 0x1fffffffffffffffull, 0xfffffbe001fffffull, 0x1ffffffffffe0000ull, 0x1fffffffffffe3ffull,
    0xffffffull, 0x7fffffffull, 0xffffffull, 0xffffffull, 0x1e3ffull,
    0x1e3ffull, 0x1ffffull, 0x1fffffull, 0x1fffffull, 0x1fe3ffull,
    0x1fe3ffull, 0xfffbffull, 0xf0000ffffffeull, 0x1e00f0007fffffe0ull, 0x7c000f80ull,
    0x7c000f80ull, 0x3fcffff80ull, 0x3effff80ull, 0x3ffc00ull, 0x7fffffff800ull,
    0x1f000001f8ff8000ull, 0xff0000ull, 0xffe0000ull, 0x1e0000ull, 0x1e0000ull,
    0x1e0000ull, 0x1fffe0000ull, 0x1fffe0000ull, 0x7fff80000ull, 0x7fff80000ull,
    0x1f1e00000ull, 0x1f1e00000ull, 0x1f1e00000ull, 0x1e000003ff800000ull, 0xff8000000ull,
    0x1ffffffff8000000ull, 0x1ffffffff0000000ull, 0x1fc0000fc0000000ull, 0x1fffffffc0000000ull, 0x1fffffff80000000ull,
    0x1fffffff00000000ull, 0x1fffffff00000000ull, 0x1fffffff00000000ull, 0x1fffffff00000000ull, 0x1fffffff00000000ull,
    0x1fffffff00000000ull, 0x1e00000000000000ull, 0x1e00000000000000ull, 0x1e00000000000000ull, 0x1e00000000000000ull,
};
inline const Image *sprites;
inline const Key *keys;
inline const Track *tracks;
inline const Decor *decor;
}
namespace mountain_tab {
constexpr unsigned bytes = 92592;
// Reparte la memoria donde se leyo assets/mountain.tab.
inline void use(const unsigned char *at)
{
    mountain_art::sprites = reinterpret_cast<const mountain_art::Image *>(at + 0);
    mountain_art::keys = reinterpret_cast<const mountain_art::Key *>(at + 45248);
    mountain_art::tracks = reinterpret_cast<const mountain_art::Track *>(at + 71200);
    mountain_art::decor = reinterpret_cast<const mountain_art::Decor *>(at + 73664);
}
}
