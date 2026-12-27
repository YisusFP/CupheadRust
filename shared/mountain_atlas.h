#pragma once
#include <cstdint>
// GENERADO por tools/pack_mountain_atlas.py. No editar a mano.
// Rugged Ridge (scene_level_platforming_3_2F): sprites, clips de los Animator y decorado.
namespace mountain_art
{
constexpr int pages = 56;
/// left/top: esquina respecto al pivote (y hacia arriba); unit: unidades de mundo por texel.
struct Image { uint8_t page; int16_t x, y, w, h; float left, top, unit; };
/// x, y: posicion del hijo respecto a la raiz desde t.
struct Key { float t; int16_t spr; float x, y; };
/// Un SpriteRenderer de un clip: escala, capa y orden.
struct Track { uint16_t first, count; int16_t order; uint8_t layer; float sx, sy; };
/// end: evento con el que se destruye el efecto, o la duracion.
struct Clip { float len, end; bool loop; uint8_t tracks; uint16_t first; };
/// Posicion segun `mode`: 0 (x, y) + camara * speed; 1 relativa a MountainView.mover[link]; 2 fondo de arriba del
/// elevador; 3 fondo de abajo; 4 vueltas del elevador (loops[link]). drift: fila de `drifts`. clip: 1 por los
/// agujeros del castillo, 2 por las cajas del muro del elevador, 3 nubes de la montana. Se ve entre lo y hi.
struct Decor { uint16_t spr; float x, y, speed, speed_y, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer, mode; int8_t link, drift; uint8_t clip; float lo, hi; };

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

static constexpr Clip clips[] = {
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
static constexpr Track tracks[] = {
    {0, 8, 2, 2, 1.0f, 1.0f}, // Straight
    {8, 5, 2, 2, 1.0f, 1.0f}, // Straight
    {13, 7, 2, 2, 1.0f, 1.0f}, // Straight
    {20, 12, 1, 2, 1.0f, 1.0f}, // Down
    {32, 12, 2, 2, 1.0f, 1.0f}, // Straight
    {44, 12, 0, 2, 1.0f, 1.0f}, // Up
    {56, 27, 1, 2, 1.0f, 1.0f}, // Down
    {83, 27, 2, 2, 1.0f, 1.0f}, // Straight
    {110, 27, 0, 2, 1.0f, 1.0f}, // Up
    {137, 6, 1, 2, 1.0f, 1.0f}, // Down
    {143, 6, 2, 2, 1.0f, 1.0f}, // Straight
    {149, 6, 0, 2, 1.0f, 1.0f}, // Up
    {155, 14, 1, 2, 1.0f, 1.0f}, // Down
    {169, 14, 2, 2, 1.0f, 1.0f}, // Straight
    {183, 14, 0, 2, 1.0f, 1.0f}, // Up
    {197, 7, 2, 2, 1.0f, 1.0f}, // Straight
    {204, 7, -1, 1, 1.0f, 1.0f}, // (raiz)
    {211, 7, -1, 1, 1.0f, 1.0f}, // (raiz)
    {218, 3, 0, 5, 1.0f, 1.0f}, // (raiz)
    {221, 10, -1, 1, 1.0f, 1.0f}, // (raiz)
    {231, 9, -1, 1, 1.0f, 1.0f}, // (raiz)
    {240, 23, -1, 1, 1.0f, 1.0f}, // (raiz)
    {263, 1, -1, 1, 1.0f, 1.0f}, // (raiz)
    {264, 4, -1, 1, 1.0f, 1.0f}, // (raiz)
    {268, 21, -1, 1, 1.0f, 1.0f}, // (raiz)
    {289, 32, 5, 2, 1.0f, 1.0f}, // (raiz)
    {321, 18, 5, 2, 1.0f, 1.0f}, // (raiz)
    {339, 25, 5, 2, 1.0f, 1.0f}, // (raiz)
    {364, 32, 4, 2, 1.0f, 1.0f}, // (raiz)
    {396, 19, 4, 2, 1.0f, 1.0f}, // (raiz)
    {415, 26, 4, 2, 1.0f, 1.0f}, // (raiz)
    {441, 12, 1, 6, 1.0f, 1.0f}, // (raiz)
    {453, 10, 1, 6, 1.0f, 1.0f}, // (raiz)
    {463, 12, 1, 6, 1.0f, 1.0f}, // (raiz)
    {475, 10, 1, 6, 1.0f, 1.0f}, // (raiz)
    {485, 19, 1, 1, 1.0f, 1.0f}, // (raiz)
    {504, 27, 1, 1, 1.0f, 1.0f}, // (raiz)
    {531, 5, 1, 1, 1.0f, 1.0f}, // (raiz)
    {536, 8, 0, 1, 1.0f, 1.0f}, // Tail
    {544, 10, 2, 1, 1.0f, 1.0f}, // (raiz)
    {554, 20, 2, 1, 1.0f, 1.0f}, // (raiz)
    {574, 5, 2, 1, 1.0f, 1.0f}, // (raiz)
    {579, 20, 0, 5, -1.0f, 1.0f}, // (raiz)
    {599, 20, 0, 5, -1.0f, 1.0f}, // (raiz)
    {619, 16, -1, 5, 1.0f, 1.0f}, // (raiz)
    {635, 18, -1, 5, 1.0f, 1.0f}, // (raiz)
    {653, 14, 0, 6, 1.0f, 1.0f}, // (raiz)
    {667, 14, 0, 6, 1.0f, 1.0f}, // (raiz)
    {681, 2, 2, 2, 1.0f, 1.0f}, // (raiz)
    {683, 6, 2, 2, 1.0f, 1.0f}, // (raiz)
    {689, 30, 0, 2, 1.0f, 1.0f}, // Bottom
    {719, 25, 1, 2, 1.0f, 1.0f}, // Top
    {744, 4, 1, 2, 1.0f, 1.0f}, // (raiz)
    {748, 1, 1, 2, 1.0f, 1.0f}, // (raiz)
    {749, 1, 0, 1, 1.0f, 1.0f}, // Bottom
    {750, 22, 10, 4, 1.0f, 1.0f}, // Front
    {772, 1, 0, 4, 1.0f, 1.0f}, // Middle
    {773, 23, 1, 2, 1.0f, 1.0f}, // (raiz)
    {796, 11, 1, 2, 1.0f, 1.0f}, // (raiz)
    {807, 6, 0, 5, 1.0f, 1.0f}, // Wind
    {813, 5, 0, 5, 1.0f, 1.0f}, // Wind
    {818, 6, 0, 5, 1.0f, 1.0f}, // Wind
    {824, 9, 0, 2, 1.0f, 1.0f}, // (raiz)
    {833, 9, -50, 6, 1.0f, 1.0f}, // WallForeground
    {842, 9, -49, 6, 1.0f, 1.0f}, // WallForeground/Fire
    {851, 10, 0, 2, 1.0f, 1.0f}, // (raiz)
    {861, 10, -50, 6, 1.0f, 1.0f}, // WallForeground
    {871, 3, 0, 2, 1.0f, 1.0f}, // (raiz)
    {874, 3, -50, 6, 1.0f, 1.0f}, // WallForeground
    {877, 13, 0, 2, 1.0f, 1.0f}, // (raiz)
    {890, 3, 3, 2, 1.0f, 1.0f}, // Head/Shield
    {893, 10, 5, 2, 1.0f, 1.0f}, // Head
    {903, 17, 5, 2, 1.0f, 1.0f}, // Head
    {920, 7, 5, 2, 1.0f, 1.0f}, // Head
    {927, 3, 5, 2, 1.0f, 1.0f}, // Head
    {930, 3, 1, 5, 1.0f, 1.0f}, // (raiz)
    {933, 7, 1, 5, 1.0f, 1.0f}, // (raiz)
    {940, 3, 1, 5, 1.0f, 1.0f}, // (raiz)
    {943, 7, 1, 5, 1.0f, 1.0f}, // (raiz)
    {950, 3, 1, 5, 1.0f, 1.0f}, // (raiz)
    {953, 3, 1, 5, 1.0f, 1.0f}, // (raiz)
    {956, 7, 1, 5, 1.0f, 1.0f}, // (raiz)
    {963, 6, 0, 5, 1.0f, 1.0f}, // (raiz)
    {969, 6, 0, 5, 1.0f, 1.0f}, // (raiz)
    {975, 25, -100, 1, 1.0f, 1.0f}, // (raiz)
    {1000, 30, -100, 1, 1.0f, 1.0f}, // (raiz)
    {1030, 9, 1, 1, 1.0f, 1.0f}, // Blink
    {1039, 4, -37, 0, 1.0f, 1.0f}, // Brow
    {1043, 4, -40, 0, 1.0f, 1.0f}, // Main
    {1047, 9, -38, 0, 1.0f, 1.0f}, // Eyelid
    {1056, 3, -39, 0, 1.0f, 1.0f}, // Pupil
    {1059, 5, -39, 0, 1.0f, 1.0f}, // Pupil
    {1064, 4, -39, 0, 1.0f, 1.0f}, // Pupil
    {1068, 5, -39, 0, 1.0f, 1.0f}, // Pupil
    {1073, 3, -39, 0, 1.0f, 1.0f}, // Pupil
    {1076, 5, -39, 0, 1.0f, 1.0f}, // Pupil
    {1081, 5, -39, 0, 1.0f, 1.0f}, // Pupil
    {1086, 3, 5, 1, 1.0f, 1.0f}, // SpriteBack
    {1089, 3, 0, 4, 1.0f, 1.0f}, // SpriteFront
    {1092, 2, 5, 1, 1.0f, 1.0f}, // SpriteBack
    {1094, 2, 0, 4, 1.0f, 1.0f}, // SpriteFront
    {1096, 4, 5, 1, 1.0f, 1.0f}, // SpriteBack
    {1100, 4, 0, 4, 1.0f, 1.0f}, // SpriteFront
    {1104, 2, 5, 1, 1.0f, 1.0f}, // SpriteBack
    {1106, 2, 0, 4, 1.0f, 1.0f}, // SpriteFront
    {1108, 2, 5, 1, 1.0f, 1.0f}, // SpriteBack
    {1110, 2, 0, 4, 1.0f, 1.0f}, // SpriteFront
    {1112, 4, 5, 1, 1.0f, 1.0f}, // SpriteBack
    {1116, 4, 0, 4, 1.0f, 1.0f}, // SpriteFront
    {1120, 2, 5, 1, 1.0f, 1.0f}, // SpriteBack
    {1122, 2, 0, 4, 1.0f, 1.0f}, // SpriteFront
    {1124, 3, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1127, 3, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1130, 3, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1133, 3, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1136, 3, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1139, 3, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1142, 3, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1145, 3, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1148, 8, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1156, 8, 1, 1, 1.0f, 1.0f}, // (raiz)
    {1164, 8, 2, 1, 1.0f, 1.0f}, // (raiz)
    {1172, 8, 3, 1, 1.0f, 1.0f}, // (raiz)
    {1180, 8, 4, 1, 1.0f, 1.0f}, // (raiz)
    {1188, 8, 3, 1, 1.0f, 1.0f}, // (raiz)
    {1196, 8, 6, 1, 1.0f, 1.0f}, // (raiz)
    {1204, 8, 7, 1, 1.0f, 1.0f}, // (raiz)
    {1212, 8, 8, 1, 1.0f, 1.0f}, // (raiz)
    {1220, 8, 9, 1, 1.0f, 1.0f}, // (raiz)
    {1228, 8, 10, 1, 1.0f, 1.0f}, // (raiz)
    {1236, 8, 11, 1, 1.0f, 1.0f}, // (raiz)
    {1244, 18, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1262, 20, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1282, 19, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1301, 18, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1319, 20, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1339, 19, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1358, 9, 2, 1, 1.0f, 1.0f}, // (raiz)
    {1367, 16, 2, 1, 1.0f, 1.0f}, // (raiz)
    {1383, 17, 2, 1, 1.0f, 1.0f}, // (raiz)
    {1400, 17, 2, 1, 1.0f, 1.0f}, // (raiz)
    {1417, 18, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1435, 20, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1455, 19, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1474, 11, 1, 6, 1.0f, 1.0f}, // (raiz)
    {1485, 15, 2, 6, 1.0f, 1.0f}, // (raiz)
    {1500, 14, 2, 6, 1.0f, 1.0f}, // (raiz)
    {1514, 20, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1534, 14, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1548, 23, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1571, 11, 1, 6, 1.0f, 1.0f}, // (raiz)
    {1582, 15, 2, 6, 1.0f, 1.0f}, // (raiz)
    {1597, 14, 2, 6, 1.0f, 1.0f}, // (raiz)
    {1611, 11, 0, 1, 1.0f, 1.0f}, // (raiz)
};
static constexpr Key keys[] = {
    {0.0f, 178, 14.0f, 170.0f},
    {0.0417f, 179, 14.0f, 170.0f},
    {0.0833f, 180, 14.0f, 170.0f},
    {0.125f, 181, 14.0f, 170.0f},
    {0.1667f, 182, 14.0f, 170.0f},
    {0.2083f, 181, 14.0f, 170.0f},
    {0.25f, 180, 14.0f, 170.0f},
    {0.2917f, 179, 14.0f, 170.0f},
    {0.0f, 183, 14.0f, 170.0f},
    {0.0417f, 184, 14.0f, 170.0f},
    {0.0833f, 185, 14.0f, 170.0f},
    {0.125f, 184, 14.0f, 170.0f},
    {0.1667f, 183, 14.0f, 170.0f},
    {0.0f, 186, 14.0f, 170.0f},
    {0.0417f, 187, 14.0f, 170.0f},
    {0.0833f, 188, 14.0f, 170.0f},
    {0.125f, 189, 14.0f, 170.0f},
    {0.1667f, 190, 14.0f, 170.0f},
    {0.2083f, 191, 14.0f, 170.0f},
    {0.25f, 192, 14.0f, 170.0f},
    {0.0f, 193, 14.0f, 170.0f},
    {0.0417f, 194, 14.0f, 170.0f},
    {0.0833f, 195, 14.0f, 170.0f},
    {0.125f, 196, 14.0f, 170.0f},
    {0.1667f, 197, 14.0f, 170.0f},
    {0.2083f, 198, 14.0f, 170.0f},
    {0.25f, 199, 14.0f, 170.0f},
    {0.2917f, 198, 14.0f, 170.0f},
    {0.3333f, 197, 14.0f, 170.0f},
    {0.375f, 196, 14.0f, 170.0f},
    {0.4167f, 195, 14.0f, 170.0f},
    {0.4583f, 194, 14.0f, 170.0f},
    {0.0f, 200, 14.0f, 170.0f},
    {0.0417f, 201, 14.0f, 170.0f},
    {0.0833f, 202, 14.0f, 170.0f},
    {0.125f, 203, 14.0f, 170.0f},
    {0.1667f, 204, 14.0f, 170.0f},
    {0.2083f, 205, 14.0f, 170.0f},
    {0.25f, 206, 14.0f, 170.0f},
    {0.2917f, 205, 14.0f, 170.0f},
    {0.3333f, 204, 14.0f, 170.0f},
    {0.375f, 203, 14.0f, 170.0f},
    {0.4167f, 202, 14.0f, 170.0f},
    {0.4583f, 201, 14.0f, 170.0f},
    {0.0f, 207, 14.0f, 170.0f},
    {0.0417f, 208, 14.0f, 170.0f},
    {0.0833f, 209, 14.0f, 170.0f},
    {0.125f, 210, 14.0f, 170.0f},
    {0.1667f, 211, 14.0f, 170.0f},
    {0.2083f, 212, 14.0f, 170.0f},
    {0.25f, 213, 14.0f, 170.0f},
    {0.2917f, 212, 14.0f, 170.0f},
    {0.3333f, 211, 14.0f, 170.0f},
    {0.375f, 210, 14.0f, 170.0f},
    {0.4167f, 209, 14.0f, 170.0f},
    {0.4583f, 208, 14.0f, 170.0f},
    {0.0f, 214, 14.0f, 170.0f},
    {0.0417f, 215, 14.0f, 170.0f},
    {0.0833f, 216, 14.0f, 170.0f},
    {0.125f, 217, 14.0f, 170.0f},
    {0.1667f, 218, 14.0f, 170.0f},
    {0.2083f, 219, 14.0f, 170.0f},
    {0.25f, 220, 14.0f, 170.0f},
    {0.2917f, 221, 14.0f, 170.0f},
    {0.3333f, 222, 14.0f, 170.0f},
    {0.375f, 223, 14.0f, 170.0f},
    {0.4167f, 224, 14.0f, 170.0f},
    {0.4583f, 225, 14.0f, 170.0f},
    {0.5f, 226, 14.0f, 170.0f},
    {0.5417f, 227, 14.0f, 170.0f},
    {0.5833f, 228, 14.0f, 170.0f},
    {0.625f, 229, 14.0f, 170.0f},
    {0.6667f, 230, 14.0f, 170.0f},
    {0.7083f, 231, 14.0f, 170.0f},
    {0.75f, 232, 14.0f, 170.0f},
    {0.7917f, 233, 14.0f, 170.0f},
    {0.9167f, 234, 14.0f, 170.0f},
    {0.9583f, 235, 14.0f, 170.0f},
    {1.0f, 236, 14.0f, 170.0f},
    {1.0417f, 237, 14.0f, 170.0f},
    {1.0833f, 238, 14.0f, 170.0f},
    {1.125f, 239, 14.0f, 170.0f},
    {1.1667f, 240, 14.0f, 170.0f},
    {0.0f, 241, 14.0f, 170.0f},
    {0.0417f, 242, 14.0f, 170.0f},
    {0.0833f, 243, 14.0f, 170.0f},
    {0.125f, 244, 14.0f, 170.0f},
    {0.1667f, 245, 14.0f, 170.0f},
    {0.2083f, 246, 14.0f, 170.0f},
    {0.25f, 247, 14.0f, 170.0f},
    {0.2917f, 248, 14.0f, 170.0f},
    {0.3333f, 249, 14.0f, 170.0f},
    {0.375f, 250, 14.0f, 170.0f},
    {0.4167f, 251, 14.0f, 170.0f},
    {0.4583f, 252, 14.0f, 170.0f},
    {0.5f, 253, 14.0f, 170.0f},
    {0.5417f, 254, 14.0f, 170.0f},
    {0.5833f, 255, 14.0f, 170.0f},
    {0.625f, 256, 14.0f, 170.0f},
    {0.6667f, 257, 14.0f, 170.0f},
    {0.7083f, 258, 14.0f, 170.0f},
    {0.75f, 259, 14.0f, 170.0f},
    {0.7917f, 260, 14.0f, 170.0f},
    {0.9167f, 261, 14.0f, 170.0f},
    {0.9583f, 262, 14.0f, 170.0f},
    {1.0f, 263, 14.0f, 170.0f},
    {1.0417f, 264, 14.0f, 170.0f},
    {1.0833f, 265, 14.0f, 170.0f},
    {1.125f, 266, 14.0f, 170.0f},
    {1.1667f, 267, 14.0f, 170.0f},
    {0.0f, 268, 14.0f, 170.0f},
    {0.0417f, 269, 14.0f, 170.0f},
    {0.0833f, 270, 14.0f, 170.0f},
    {0.125f, 271, 14.0f, 170.0f},
    {0.1667f, 272, 14.0f, 170.0f},
    {0.2083f, 273, 14.0f, 170.0f},
    {0.25f, 274, 14.0f, 170.0f},
    {0.2917f, 275, 14.0f, 170.0f},
    {0.3333f, 276, 14.0f, 170.0f},
    {0.375f, 277, 14.0f, 170.0f},
    {0.4167f, 278, 14.0f, 170.0f},
    {0.4583f, 279, 14.0f, 170.0f},
    {0.5f, 280, 14.0f, 170.0f},
    {0.5417f, 281, 14.0f, 170.0f},
    {0.5833f, 282, 14.0f, 170.0f},
    {0.625f, 283, 14.0f, 170.0f},
    {0.6667f, 284, 14.0f, 170.0f},
    {0.7083f, 285, 14.0f, 170.0f},
    {0.75f, 286, 14.0f, 170.0f},
    {0.7917f, 287, 14.0f, 170.0f},
    {0.9167f, 288, 14.0f, 170.0f},
    {0.9583f, 289, 14.0f, 170.0f},
    {1.0f, 290, 14.0f, 170.0f},
    {1.0417f, 291, 14.0f, 170.0f},
    {1.0833f, 292, 14.0f, 170.0f},
    {1.125f, 293, 14.0f, 170.0f},
    {1.1667f, 294, 14.0f, 170.0f},
    {0.0f, 295, 14.0f, 170.0f},
    {0.0417f, 296, 14.0f, 170.0f},
    {0.0833f, 297, 14.0f, 170.0f},
    {0.125f, 298, 14.0f, 170.0f},
    {0.1667f, 299, 14.0f, 170.0f},
    {0.2083f, 300, 14.0f, 170.0f},
    {0.0f, 301, 14.0f, 170.0f},
    {0.0417f, 302, 14.0f, 170.0f},
    {0.0833f, 303, 14.0f, 170.0f},
    {0.125f, 304, 14.0f, 170.0f},
    {0.1667f, 305, 14.0f, 170.0f},
    {0.2083f, 306, 14.0f, 170.0f},
    {0.0f, 307, 14.0f, 170.0f},
    {0.0417f, 308, 14.0f, 170.0f},
    {0.0833f, 309, 14.0f, 170.0f},
    {0.125f, 310, 14.0f, 170.0f},
    {0.1667f, 311, 14.0f, 170.0f},
    {0.2083f, 312, 14.0f, 170.0f},
    {0.0f, 313, 14.0f, 170.0f},
    {0.0417f, 314, 14.0f, 170.0f},
    {0.0833f, 315, 14.0f, 170.0f},
    {0.125f, 316, 14.0f, 170.0f},
    {0.1667f, 317, 14.0f, 170.0f},
    {0.2083f, 318, 14.0f, 170.0f},
    {0.25f, 319, 14.0f, 170.0f},
    {0.2917f, 320, 14.0f, 170.0f},
    {0.3333f, 321, 14.0f, 170.0f},
    {0.375f, 322, 14.0f, 170.0f},
    {0.4167f, 323, 14.0f, 170.0f},
    {0.4583f, 324, 14.0f, 170.0f},
    {0.5f, 325, 14.0f, 170.0f},
    {0.5417f, 326, 14.0f, 170.0f},
    {0.0f, 313, 14.0f, 170.0f},
    {0.0417f, 314, 14.0f, 170.0f},
    {0.0833f, 315, 14.0f, 170.0f},
    {0.125f, 316, 14.0f, 170.0f},
    {0.1667f, 317, 14.0f, 170.0f},
    {0.2083f, 318, 14.0f, 170.0f},
    {0.25f, 319, 14.0f, 170.0f},
    {0.2917f, 320, 14.0f, 170.0f},
    {0.3333f, 321, 14.0f, 170.0f},
    {0.375f, 322, 14.0f, 170.0f},
    {0.4167f, 323, 14.0f, 170.0f},
    {0.4583f, 324, 14.0f, 170.0f},
    {0.5f, 325, 14.0f, 170.0f},
    {0.5417f, 326, 14.0f, 170.0f},
    {0.0f, 313, 14.0f, 170.0f},
    {0.0417f, 314, 14.0f, 170.0f},
    {0.0833f, 315, 14.0f, 170.0f},
    {0.125f, 316, 14.0f, 170.0f},
    {0.1667f, 317, 14.0f, 170.0f},
    {0.2083f, 318, 14.0f, 170.0f},
    {0.25f, 319, 14.0f, 170.0f},
    {0.2917f, 320, 14.0f, 170.0f},
    {0.3333f, 321, 14.0f, 170.0f},
    {0.375f, 322, 14.0f, 170.0f},
    {0.4167f, 323, 14.0f, 170.0f},
    {0.4583f, 324, 14.0f, 170.0f},
    {0.5f, 325, 14.0f, 170.0f},
    {0.5417f, 326, 14.0f, 170.0f},
    {0.0f, 327, 14.0f, 170.0f},
    {0.0417f, 328, 14.0f, 170.0f},
    {0.0833f, 329, 14.0f, 170.0f},
    {0.125f, 330, 14.0f, 170.0f},
    {0.1667f, 183, 14.0f, 170.0f},
    {0.2083f, 184, 14.0f, 170.0f},
    {0.25f, 185, 14.0f, 170.0f},
    {0.0f, 331, 0.0f, 0.0f},
    {0.0417f, 332, 0.0f, 0.0f},
    {0.0833f, 333, 0.0f, 0.0f},
    {0.125f, 334, 0.0f, 0.0f},
    {0.1667f, 335, 0.0f, 0.0f},
    {0.2083f, 336, 0.0f, 0.0f},
    {0.25f, 337, 0.0f, 0.0f},
    {0.0f, 338, 0.0f, 0.0f},
    {0.0417f, 339, 0.0f, 0.0f},
    {0.0833f, 340, 0.0f, 0.0f},
    {0.125f, 341, 0.0f, 0.0f},
    {0.1667f, 342, 0.0f, 0.0f},
    {0.2083f, 343, 0.0f, 0.0f},
    {0.25f, 344, 0.0f, 0.0f},
    {0.0f, 345, 0.0f, 0.0f},
    {0.0417f, 346, 0.0f, 0.0f},
    {0.0833f, 347, 0.0f, 0.0f},
    {0.0f, 348, 0.0f, 0.0f},
    {0.0417f, 349, 0.0f, 0.0f},
    {0.0833f, 350, 0.0f, 0.0f},
    {0.125f, 351, 0.0f, 0.0f},
    {0.1667f, 352, 0.0f, 0.0f},
    {0.2083f, 353, 0.0f, 0.0f},
    {0.25f, 354, 0.0f, 0.0f},
    {0.2917f, 355, 0.0f, 0.0f},
    {0.3333f, 356, 0.0f, 0.0f},
    {0.375f, 357, 0.0f, 0.0f},
    {0.0f, 358, 0.0f, 0.0f},
    {0.0417f, 359, 0.0f, 0.0f},
    {0.0833f, 360, 0.0f, 0.0f},
    {0.125f, 361, 0.0f, 0.0f},
    {0.1667f, 362, 0.0f, 0.0f},
    {0.2083f, 363, 0.0f, 0.0f},
    {0.25f, 364, 0.0f, 0.0f},
    {0.2917f, 365, 0.0f, 0.0f},
    {0.3333f, 366, 0.0f, 0.0f},
    {0.0f, 367, 0.0f, 0.0f},
    {0.0417f, 368, 0.0f, 0.0f},
    {0.0833f, 369, 0.0f, 0.0f},
    {0.125f, 370, 0.0f, 0.0f},
    {0.1667f, 371, 0.0f, 0.0f},
    {0.2083f, 372, 0.0f, 0.0f},
    {0.25f, 373, 0.0f, 0.0f},
    {0.3333f, 374, 0.0f, 0.0f},
    {0.375f, 375, 0.0f, 0.0f},
    {0.4167f, 376, 0.0f, 0.0f},
    {0.4583f, 377, 0.0f, 0.0f},
    {0.5f, 378, 0.0f, 0.0f},
    {0.5417f, 379, 0.0f, 0.0f},
    {0.5833f, 380, 0.0f, 0.0f},
    {0.625f, 381, 0.0f, 0.0f},
    {0.6667f, 382, 0.0f, 0.0f},
    {0.7083f, 383, 0.0f, 0.0f},
    {0.75f, 384, 0.0f, 0.0f},
    {0.7917f, 385, 0.0f, 0.0f},
    {0.8333f, 386, 0.0f, 0.0f},
    {0.875f, 387, 0.0f, 0.0f},
    {0.9167f, 388, 0.0f, 0.0f},
    {0.9583f, 389, 0.0f, 0.0f},
    {0.0f, 390, 0.0f, 0.0f},
    {0.0f, 391, 0.0f, 0.0f},
    {0.0417f, 392, 0.0f, 0.0f},
    {0.0833f, 393, 0.0f, 0.0f},
    {0.125f, 394, 0.0f, 0.0f},
    {0.0f, 390, 0.0f, 0.0f},
    {0.1667f, 371, 0.0f, 0.0f},
    {0.2083f, 372, 0.0f, 0.0f},
    {0.25f, 373, 0.0f, 0.0f},
    {0.3333f, 374, 0.0f, 0.0f},
    {0.375f, 375, 0.0f, 0.0f},
    {0.4167f, 376, 0.0f, 0.0f},
    {0.4583f, 377, 0.0f, 0.0f},
    {0.5f, 378, 0.0f, 0.0f},
    {0.5417f, 379, 0.0f, 0.0f},
    {0.5833f, 380, 0.0f, 0.0f},
    {0.625f, 381, 0.0f, 0.0f},
    {0.6667f, 382, 0.0f, 0.0f},
    {0.7083f, 383, 0.0f, 0.0f},
    {0.75f, 384, 0.0f, 0.0f},
    {0.7917f, 385, 0.0f, 0.0f},
    {0.8333f, 386, 0.0f, 0.0f},
    {0.875f, 387, 0.0f, 0.0f},
    {0.9167f, 388, 0.0f, 0.0f},
    {0.9583f, 389, 0.0f, 0.0f},
    {1.0f, 390, 0.0f, 0.0f},
    {0.0f, 395, 0.0f, 0.0f},
    {0.0417f, 396, 0.0f, 0.0f},
    {0.0833f, 397, 0.0f, 0.0f},
    {0.125f, 398, 0.0f, 0.0f},
    {0.1667f, 399, 0.0f, 0.0f},
    {0.2083f, 400, 0.0f, 0.0f},
    {0.25f, 401, 0.0f, 0.0f},
    {0.2917f, 402, 0.0f, 0.0f},
    {0.3333f, 403, 0.0f, 0.0f},
    {0.375f, 404, 0.0f, 0.0f},
    {0.4167f, 405, 0.0f, 0.0f},
    {0.4583f, 406, 0.0f, 0.0f},
    {0.5f, 407, 0.0f, 0.0f},
    {0.5417f, 408, 0.0f, 0.0f},
    {0.5833f, 409, 0.0f, 0.0f},
    {0.625f, 410, 0.0f, 0.0f},
    {0.6667f, 411, 0.0f, 0.0f},
    {0.7083f, 412, 0.0f, 0.0f},
    {0.75f, 413, 0.0f, 0.0f},
    {0.7917f, 414, 0.0f, 0.0f},
    {0.8333f, 415, 0.0f, 0.0f},
    {0.875f, 416, 0.0f, 0.0f},
    {0.9167f, 417, 0.0f, 0.0f},
    {0.9583f, 418, 0.0f, 0.0f},
    {1.0f, 419, 0.0f, 0.0f},
    {1.0417f, 420, 0.0f, 0.0f},
    {1.0833f, 421, 0.0f, 0.0f},
    {1.125f, 422, 0.0f, 0.0f},
    {1.1667f, 423, 0.0f, 0.0f},
    {1.2083f, 424, 0.0f, 0.0f},
    {1.25f, 425, 0.0f, 0.0f},
    {1.2917f, 426, 0.0f, 0.0f},
    {0.0f, 427, 0.0f, 0.0f},
    {0.0417f, 428, 0.0f, 0.0f},
    {0.0833f, 429, 0.0f, 0.0f},
    {0.125f, 430, 0.0f, 0.0f},
    {0.1667f, 431, 0.0f, 0.0f},
    {0.2083f, 432, 0.0f, 0.0f},
    {0.25f, 433, 0.0f, 0.0f},
    {0.2917f, 434, 0.0f, 0.0f},
    {0.3333f, 435, 0.0f, 0.0f},
    {0.375f, 436, 0.0f, 0.0f},
    {0.4167f, 437, 0.0f, 0.0f},
    {0.4583f, 438, 0.0f, 0.0f},
    {0.5f, 439, 0.0f, 0.0f},
    {0.5417f, 440, 0.0f, 0.0f},
    {0.5833f, 441, 0.0f, 0.0f},
    {0.625f, 442, 0.0f, 0.0f},
    {0.6667f, 443, 0.0f, 0.0f},
    {0.7083f, -1, 0.0f, 0.0f},
    {0.0f, 443, 0.0f, 0.0f},
    {0.0417f, 442, 0.0f, 0.0f},
    {0.0833f, 441, 0.0f, 0.0f},
    {0.125f, 440, 0.0f, 0.0f},
    {0.1667f, 439, 0.0f, 0.0f},
    {0.2083f, 438, 0.0f, 0.0f},
    {0.25f, 437, 0.0f, 0.0f},
    {0.2917f, 436, 0.0f, 0.0f},
    {0.3333f, 444, 0.0f, 0.0f},
    {0.375f, 445, 0.0f, 0.0f},
    {0.4167f, 435, 0.0f, 0.0f},
    {0.4583f, 446, 0.0f, 0.0f},
    {0.5f, 445, 0.0f, 0.0f},
    {0.5417f, 434, 0.0f, 0.0f},
    {0.5833f, 446, 0.0f, 0.0f},
    {0.625f, 447, 0.0f, 0.0f},
    {0.6667f, 434, 0.0f, 0.0f},
    {0.7083f, 447, 0.0f, 0.0f},
    {0.75f, 433, 0.0f, 0.0f},
    {0.7917f, 432, 0.0f, 0.0f},
    {0.8333f, 431, 0.0f, 0.0f},
    {0.875f, 430, 0.0f, 0.0f},
    {0.9167f, 429, 0.0f, 0.0f},
    {0.9583f, 428, 0.0f, 0.0f},
    {1.0f, 427, 0.0f, 0.0f},
    {0.0f, 448, 0.0f, 0.0f},
    {0.0417f, 449, 0.0f, 0.0f},
    {0.0833f, 450, 0.0f, 0.0f},
    {0.125f, 451, 0.0f, 0.0f},
    {0.1667f, 452, 0.0f, 0.0f},
    {0.2083f, 453, 0.0f, 0.0f},
    {0.25f, 454, 0.0f, 0.0f},
    {0.2917f, 455, 0.0f, 0.0f},
    {0.3333f, 456, 0.0f, 0.0f},
    {0.375f, 457, 0.0f, 0.0f},
    {0.4167f, 458, 0.0f, 0.0f},
    {0.4583f, 459, 0.0f, 0.0f},
    {0.5f, 460, 0.0f, 0.0f},
    {0.5417f, 461, 0.0f, 0.0f},
    {0.5833f, 462, 0.0f, 0.0f},
    {0.625f, 463, 0.0f, 0.0f},
    {0.6667f, 464, 0.0f, 0.0f},
    {0.7083f, 465, 0.0f, 0.0f},
    {0.75f, 466, 0.0f, 0.0f},
    {0.7917f, 467, 0.0f, 0.0f},
    {0.8333f, 468, 0.0f, 0.0f},
    {0.875f, 469, 0.0f, 0.0f},
    {0.9167f, 470, 0.0f, 0.0f},
    {0.9583f, 471, 0.0f, 0.0f},
    {1.0f, 472, 0.0f, 0.0f},
    {1.0417f, 473, 0.0f, 0.0f},
    {1.0833f, 474, 0.0f, 0.0f},
    {1.125f, 475, 0.0f, 0.0f},
    {1.1667f, 476, 0.0f, 0.0f},
    {1.2083f, 477, 0.0f, 0.0f},
    {1.25f, 478, 0.0f, 0.0f},
    {1.2917f, 479, 0.0f, 0.0f},
    {0.0f, 480, 0.0f, 0.0f},
    {0.0417f, 481, 0.0f, 0.0f},
    {0.0833f, 482, 0.0f, 0.0f},
    {0.125f, 483, 0.0f, 0.0f},
    {0.1667f, 484, 0.0f, 0.0f},
    {0.2083f, 485, 0.0f, 0.0f},
    {0.25f, 486, 0.0f, 0.0f},
    {0.2917f, 487, 0.0f, 0.0f},
    {0.3333f, 488, 0.0f, 0.0f},
    {0.375f, 489, 0.0f, 0.0f},
    {0.4167f, 490, 0.0f, 0.0f},
    {0.4583f, 491, 0.0f, 0.0f},
    {0.5f, 492, 0.0f, 0.0f},
    {0.5417f, 493, 0.0f, 0.0f},
    {0.5833f, 494, 0.0f, 0.0f},
    {0.625f, 495, 0.0f, 0.0f},
    {0.6667f, 496, 0.0f, 0.0f},
    {0.7083f, 497, 0.0f, 0.0f},
    {0.75f, -1, 0.0f, 0.0f},
    {0.0f, 497, 0.0f, 0.0f},
    {0.0417f, 496, 0.0f, 0.0f},
    {0.0833f, 495, 0.0f, 0.0f},
    {0.125f, 494, 0.0f, 0.0f},
    {0.1667f, 493, 0.0f, 0.0f},
    {0.2083f, 492, 0.0f, 0.0f},
    {0.25f, 491, 0.0f, 0.0f},
    {0.2917f, 490, 0.0f, 0.0f},
    {0.3333f, 498, 0.0f, 0.0f},
    {0.375f, 499, 0.0f, 0.0f},
    {0.4167f, 489, 0.0f, 0.0f},
    {0.4583f, 500, 0.0f, 0.0f},
    {0.5f, 499, 0.0f, 0.0f},
    {0.5417f, 488, 0.0f, 0.0f},
    {0.5833f, 500, 0.0f, 0.0f},
    {0.625f, 501, 0.0f, 0.0f},
    {0.6667f, 488, 0.0f, 0.0f},
    {0.7083f, 501, 0.0f, 0.0f},
    {0.75f, 487, 0.0f, 0.0f},
    {0.7917f, 486, 0.0f, 0.0f},
    {0.8333f, 485, 0.0f, 0.0f},
    {0.875f, 484, 0.0f, 0.0f},
    {0.9167f, 483, 0.0f, 0.0f},
    {0.9583f, 482, 0.0f, 0.0f},
    {1.0f, 481, 0.0f, 0.0f},
    {1.0417f, 480, 0.0f, 0.0f},
    {0.0f, 502, 0.0f, 0.0f},
    {0.0417f, 503, 0.0f, 0.0f},
    {0.0833f, 504, 0.0f, 0.0f},
    {0.125f, 505, 0.0f, 0.0f},
    {0.1667f, 506, 0.0f, 0.0f},
    {0.2083f, 507, 0.0f, 0.0f},
    {0.25f, 508, 0.0f, 0.0f},
    {0.2917f, 509, 0.0f, 0.0f},
    {0.3333f, 510, 0.0f, 0.0f},
    {0.375f, 511, 0.0f, 0.0f},
    {0.4167f, 512, 0.0f, 0.0f},
    {0.4583f, 513, 0.0f, 0.0f},
    {0.0f, 514, 0.0f, 0.0f},
    {0.0417f, 515, 0.0f, 0.0f},
    {0.0833f, 516, 0.0f, 0.0f},
    {0.125f, 517, 0.0f, 0.0f},
    {0.1667f, 518, 0.0f, 0.0f},
    {0.2083f, 519, 0.0f, 0.0f},
    {0.25f, 520, 0.0f, 0.0f},
    {0.2917f, 521, 0.0f, 0.0f},
    {0.3333f, 522, 0.0f, 0.0f},
    {0.375f, 523, 0.0f, 0.0f},
    {0.0f, 524, 0.0f, 0.0f},
    {0.0417f, 525, 0.0f, 0.0f},
    {0.0833f, 526, 0.0f, 0.0f},
    {0.125f, 527, 0.0f, 0.0f},
    {0.1667f, 528, 0.0f, 0.0f},
    {0.2083f, 529, 0.0f, 0.0f},
    {0.25f, 530, 0.0f, 0.0f},
    {0.2917f, 531, 0.0f, 0.0f},
    {0.3333f, 532, 0.0f, 0.0f},
    {0.375f, 533, 0.0f, 0.0f},
    {0.4167f, 534, 0.0f, 0.0f},
    {0.4583f, 535, 0.0f, 0.0f},
    {0.0f, 536, 0.0f, 0.0f},
    {0.0417f, 537, 0.0f, 0.0f},
    {0.0833f, 538, 0.0f, 0.0f},
    {0.125f, 539, 0.0f, 0.0f},
    {0.1667f, 540, 0.0f, 0.0f},
    {0.2083f, 541, 0.0f, 0.0f},
    {0.25f, 542, 0.0f, 0.0f},
    {0.2917f, 543, 0.0f, 0.0f},
    {0.3333f, 544, 0.0f, 0.0f},
    {0.375f, 545, 0.0f, 0.0f},
    {0.0f, 546, 0.0f, 0.0f},
    {0.0417f, 547, 0.0f, 0.0f},
    {0.0833f, 548, 0.0f, 0.0f},
    {0.125f, 549, 0.0f, 0.0f},
    {0.1667f, 550, 0.0f, 0.0f},
    {0.2083f, 551, 0.0f, 0.0f},
    {0.25f, 552, 0.0f, 0.0f},
    {0.2917f, 553, 0.0f, 0.0f},
    {0.3333f, 554, 0.0f, 0.0f},
    {0.375f, 555, 0.0f, 0.0f},
    {0.4167f, 556, 0.0f, 0.0f},
    {0.4583f, 557, 0.0f, 0.0f},
    {0.5f, 558, 0.0f, 0.0f},
    {0.5417f, 559, 0.0f, 0.0f},
    {0.5833f, 560, 0.0f, 0.0f},
    {0.625f, 561, 0.0f, 0.0f},
    {0.6667f, 562, 0.0f, 0.0f},
    {0.7083f, 563, 0.0f, 0.0f},
    {0.75f, 564, 0.0f, 0.0f},
    {0.0f, 565, 0.0f, 0.0f},
    {0.0417f, 566, 0.0f, 0.0f},
    {0.0833f, 567, 0.0f, 0.0f},
    {0.125f, 568, 0.0f, 0.0f},
    {0.1667f, 569, 0.0f, 0.0f},
    {0.2083f, 570, 0.0f, 0.0f},
    {0.25f, 571, 0.0f, 0.0f},
    {0.2917f, 572, 0.0f, 0.0f},
    {0.3333f, 573, 0.0f, 0.0f},
    {0.375f, 574, 0.0f, 0.0f},
    {0.4167f, 575, 0.0f, 0.0f},
    {0.4583f, 576, 0.0f, 0.0f},
    {0.5f, 577, 0.0f, 0.0f},
    {0.5417f, 578, 0.0f, 0.0f},
    {0.5833f, 579, 0.0f, 0.0f},
    {0.625f, 580, 0.0f, 0.0f},
    {0.6667f, 581, 0.0f, 0.0f},
    {0.7083f, 582, 0.0f, 0.0f},
    {0.75f, 583, 0.0f, 0.0f},
    {0.7917f, 584, 0.0f, 0.0f},
    {0.8333f, 585, 0.0f, 0.0f},
    {0.875f, 586, 0.0f, 0.0f},
    {0.9167f, 587, 0.0f, 0.0f},
    {0.9583f, 588, 0.0f, 0.0f},
    {1.0f, 589, 0.0f, 0.0f},
    {1.0417f, 590, 0.0f, 0.0f},
    {1.0833f, 591, 0.0f, 0.0f},
    {0.0f, 592, 0.0f, 0.0f},
    {0.0417f, 593, 0.0f, 0.0f},
    {0.0833f, 594, 0.0f, 0.0f},
    {0.125f, 595, 0.0f, 0.0f},
    {0.1667f, 596, 0.0f, 0.0f},
    {0.0f, 597, 0.0f, 0.0f},
    {0.0417f, 598, 0.0f, 0.0f},
    {0.0833f, 599, 0.0f, 0.0f},
    {0.125f, 600, 0.0f, 0.0f},
    {0.1667f, 601, 0.0f, 0.0f},
    {0.2083f, 602, 0.0f, 0.0f},
    {0.25f, 603, 0.0f, 0.0f},
    {0.2917f, 604, 0.0f, 0.0f},
    {0.0f, 605, 0.0f, 0.0f},
    {0.0417f, 606, 0.0f, 0.0f},
    {0.0833f, 607, 0.0f, 0.0f},
    {0.125f, 608, 0.0f, 0.0f},
    {0.1667f, 609, 0.0f, 0.0f},
    {0.2083f, 610, 0.0f, 0.0f},
    {0.25f, 611, 0.0f, 0.0f},
    {0.2917f, 612, 0.0f, 0.0f},
    {0.3333f, 613, 0.0f, 0.0f},
    {0.375f, 614, 0.0f, 0.0f},
    {0.0f, 615, 0.0f, 0.0f},
    {0.0417f, 616, 0.0f, 0.0f},
    {0.0833f, 617, 0.0f, 0.0f},
    {0.125f, 618, 0.0f, 0.0f},
    {0.1667f, 619, 0.0f, 0.0f},
    {0.2083f, 620, 0.0f, 0.0f},
    {0.25f, 621, 0.0f, 0.0f},
    {0.2917f, 622, 0.0f, 0.0f},
    {0.3333f, 623, 0.0f, 0.0f},
    {0.375f, 624, 0.0f, 0.0f},
    {0.4167f, 625, 0.0f, 0.0f},
    {0.4583f, 626, 0.0f, 0.0f},
    {0.5f, 627, 0.0f, 0.0f},
    {0.5417f, 628, 0.0f, 0.0f},
    {0.5833f, 629, 0.0f, 0.0f},
    {0.625f, 630, 0.0f, 0.0f},
    {0.6667f, 631, 0.0f, 0.0f},
    {0.7083f, 632, 0.0f, 0.0f},
    {0.75f, 633, 0.0f, 0.0f},
    {0.7917f, 634, 0.0f, 0.0f},
    {0.0f, 635, 0.0f, 0.0f},
    {0.0417f, 636, 0.0f, 0.0f},
    {0.0833f, 637, 0.0f, 0.0f},
    {0.125f, 638, 0.0f, 0.0f},
    {0.1667f, 639, 0.0f, 0.0f},
    {0.0f, 640, 0.0f, 0.0f},
    {0.0417f, 641, 0.0f, 0.0f},
    {0.0833f, 642, 0.0f, 0.0f},
    {0.125f, 643, 0.0f, 0.0f},
    {0.1667f, 644, 0.0f, 0.0f},
    {0.2083f, 645, 0.0f, 0.0f},
    {0.25f, 646, 0.0f, 0.0f},
    {0.2917f, 647, 0.0f, 0.0f},
    {0.3333f, 648, 0.0f, 0.0f},
    {0.375f, 649, 0.0f, 0.0f},
    {0.4167f, 650, 0.0f, 0.0f},
    {0.4583f, 651, 0.0f, 0.0f},
    {0.5f, 652, 0.0f, 0.0f},
    {0.5417f, 653, 0.0f, 0.0f},
    {0.5833f, 654, 0.0f, 0.0f},
    {0.625f, 655, 0.0f, 0.0f},
    {0.6667f, 656, 0.0f, 0.0f},
    {0.7083f, 657, 0.0f, 0.0f},
    {0.75f, 658, 0.0f, 0.0f},
    {0.7917f, 659, 0.0f, 0.0f},
    {0.0f, 660, 0.0f, 0.0f},
    {0.0417f, 661, 0.0f, 0.0f},
    {0.0833f, 662, 0.0f, 0.0f},
    {0.125f, 663, 0.0f, 0.0f},
    {0.1667f, 664, 0.0f, 0.0f},
    {0.2083f, 665, 0.0f, 0.0f},
    {0.25f, 666, 0.0f, 0.0f},
    {0.2917f, 667, 0.0f, 0.0f},
    {0.3333f, 668, 0.0f, 0.0f},
    {0.375f, 669, 0.0f, 0.0f},
    {0.4167f, 670, 0.0f, 0.0f},
    {0.4583f, 671, 0.0f, 0.0f},
    {0.5f, 672, 0.0f, 0.0f},
    {0.5417f, 673, 0.0f, 0.0f},
    {0.5833f, 674, 0.0f, 0.0f},
    {0.625f, 675, 0.0f, 0.0f},
    {0.6667f, 676, 0.0f, 0.0f},
    {0.7083f, 677, 0.0f, 0.0f},
    {0.75f, 678, 0.0f, 0.0f},
    {0.7917f, 679, 0.0f, 0.0f},
    {0.0f, 680, 0.0f, 0.0f},
    {0.0333f, 681, 0.0f, 0.0f},
    {0.0667f, 682, 0.0f, 0.0f},
    {0.1f, 683, 0.0f, 0.0f},
    {0.1333f, 684, 0.0f, 0.0f},
    {0.1667f, 685, 0.0f, 0.0f},
    {0.2f, 686, 0.0f, 0.0f},
    {0.2333f, 687, 0.0f, 0.0f},
    {0.2667f, 688, 0.0f, 0.0f},
    {0.3f, 689, 0.0f, 0.0f},
    {0.3333f, 690, 0.0f, 0.0f},
    {0.3667f, 691, 0.0f, 0.0f},
    {0.4f, 692, 0.0f, 0.0f},
    {0.4333f, 693, 0.0f, 0.0f},
    {0.4667f, 694, 0.0f, 0.0f},
    {0.5f, -1, 0.0f, 0.0f},
    {0.0f, 695, 0.0f, 0.0f},
    {0.0333f, 696, 0.0f, 0.0f},
    {0.0667f, 697, 0.0f, 0.0f},
    {0.1f, 698, 0.0f, 0.0f},
    {0.1333f, 699, 0.0f, 0.0f},
    {0.1667f, 700, 0.0f, 0.0f},
    {0.2f, 701, 0.0f, 0.0f},
    {0.2333f, 702, 0.0f, 0.0f},
    {0.2667f, 703, 0.0f, 0.0f},
    {0.3f, 704, 0.0f, 0.0f},
    {0.3333f, 705, 0.0f, 0.0f},
    {0.3667f, 706, 0.0f, 0.0f},
    {0.4f, 707, 0.0f, 0.0f},
    {0.4333f, 708, 0.0f, 0.0f},
    {0.4667f, 709, 0.0f, 0.0f},
    {0.5f, 710, 0.0f, 0.0f},
    {0.5333f, 711, 0.0f, 0.0f},
    {0.5667f, -1, 0.0f, 0.0f},
    {0.0f, 712, 0.0f, 0.0f},
    {0.0417f, 713, 0.0f, 0.0f},
    {0.0833f, 714, 0.0f, 0.0f},
    {0.125f, 715, 0.0f, 0.0f},
    {0.1667f, 716, 0.0f, 0.0f},
    {0.2083f, 717, 0.0f, 0.0f},
    {0.25f, 718, 0.0f, 0.0f},
    {0.2917f, 719, 0.0f, 0.0f},
    {0.3333f, 720, 0.0f, 0.0f},
    {0.375f, 721, 0.0f, 0.0f},
    {0.4167f, 722, 0.0f, 0.0f},
    {0.4583f, 723, 0.0f, 0.0f},
    {0.5f, 724, 0.0f, 0.0f},
    {0.5417f, 725, 0.0f, 0.0f},
    {0.0f, 726, 0.0f, 0.0f},
    {0.0417f, 727, 0.0f, 0.0f},
    {0.0833f, 728, 0.0f, 0.0f},
    {0.125f, 729, 0.0f, 0.0f},
    {0.1667f, 730, 0.0f, 0.0f},
    {0.2083f, 731, 0.0f, 0.0f},
    {0.25f, 732, 0.0f, 0.0f},
    {0.2917f, 733, 0.0f, 0.0f},
    {0.3333f, 734, 0.0f, 0.0f},
    {0.375f, 735, 0.0f, 0.0f},
    {0.4167f, 736, 0.0f, 0.0f},
    {0.4583f, 737, 0.0f, 0.0f},
    {0.5f, 738, 0.0f, 0.0f},
    {0.5417f, 739, 0.0f, 0.0f},
    {0.0f, 740, 0.0f, 0.0f},
    {0.0417f, 741, 0.0f, 0.0f},
    {0.0f, 742, 0.0f, 0.0f},
    {0.0417f, 743, 0.0f, 0.0f},
    {0.0833f, 744, 0.0f, 0.0f},
    {0.125f, 745, 0.0f, 0.0f},
    {0.1667f, 746, 0.0f, 0.0f},
    {0.2083f, 747, 0.0f, 0.0f},
    {0.0f, 748, 0.0f, 0.0f},
    {0.0417f, 749, 0.0f, 0.0f},
    {0.0833f, 750, 0.0f, 0.0f},
    {0.125f, 751, 0.0f, 0.0f},
    {0.1667f, 752, 0.0f, 0.0f},
    {0.2083f, 753, 0.0f, 0.0f},
    {0.25f, 754, 0.0f, 0.0f},
    {0.2917f, 755, 0.0f, 0.0f},
    {0.3333f, 756, 0.0f, 0.0f},
    {0.375f, 757, 0.0f, 0.0f},
    {0.4167f, 758, 0.0f, 0.0f},
    {0.4583f, 759, 0.0f, 0.0f},
    {0.5f, 760, 0.0f, 0.0f},
    {0.5417f, 761, 0.0f, 0.0f},
    {0.5833f, 762, 0.0f, 0.0f},
    {0.625f, 763, 0.0f, 0.0f},
    {0.6667f, 750, 0.0f, 0.0f},
    {0.7083f, 751, 0.0f, 0.0f},
    {0.75f, 752, 0.0f, 0.0f},
    {0.7917f, 753, 0.0f, 0.0f},
    {0.8333f, 754, 0.0f, 0.0f},
    {0.875f, 755, 0.0f, 0.0f},
    {0.9167f, 756, 0.0f, 0.0f},
    {0.9583f, 757, 0.0f, 0.0f},
    {1.0f, 758, 0.0f, 0.0f},
    {1.0417f, 759, 0.0f, 0.0f},
    {1.0833f, 760, 0.0f, 0.0f},
    {1.125f, 761, 0.0f, 0.0f},
    {1.1667f, 762, 0.0f, 0.0f},
    {1.2083f, 763, 0.0f, 0.0f},
    {0.0f, 764, 0.0f, 0.0f},
    {0.0833f, 765, 0.0f, 0.0f},
    {0.125f, 766, 0.0f, 0.0f},
    {0.1667f, 767, 0.0f, 0.0f},
    {0.2083f, 768, 0.0f, 0.0f},
    {0.25f, 769, 0.0f, 0.0f},
    {0.2917f, 770, 0.0f, 0.0f},
    {0.3333f, 771, 0.0f, 0.0f},
    {0.375f, 772, 0.0f, 0.0f},
    {0.4167f, 773, 0.0f, 0.0f},
    {0.4583f, 774, 0.0f, 0.0f},
    {0.5f, 775, 0.0f, 0.0f},
    {0.5417f, 776, 0.0f, 0.0f},
    {0.7083f, 775, 0.0f, 0.0f},
    {0.75f, 774, 0.0f, 0.0f},
    {0.7917f, 773, 0.0f, 0.0f},
    {0.8333f, 772, 0.0f, 0.0f},
    {0.875f, 771, 0.0f, 0.0f},
    {0.9167f, 770, 0.0f, 0.0f},
    {0.9583f, 769, 0.0f, 0.0f},
    {1.0f, 768, 0.0f, 0.0f},
    {1.0417f, 767, 0.0f, 0.0f},
    {1.0833f, 766, 0.0f, 0.0f},
    {1.125f, 765, 0.0f, 0.0f},
    {1.1667f, 764, 0.0f, 0.0f},
    {0.0f, 777, 0.0f, 0.0f},
    {0.0417f, 778, 0.0f, 0.0f},
    {0.0833f, 777, 0.0f, 0.0f},
    {0.125f, 779, 0.0f, 0.0f},
    {0.0f, -1, 0.0f, 0.0f},
    {0.0f, 780, -1.0f, -25.0f},
    {0.0f, 781, 0.0f, 0.0f},
    {0.0417f, 782, 0.0f, 0.0f},
    {0.0833f, 783, 0.0f, 0.0f},
    {0.125f, 784, 0.0f, 0.0f},
    {0.1667f, 785, 0.0f, 0.0f},
    {0.2083f, 786, 0.0f, 0.0f},
    {0.25f, 787, 0.0f, 0.0f},
    {0.2917f, 788, 0.0f, 0.0f},
    {0.3333f, 789, 0.0f, 0.0f},
    {0.375f, 790, 0.0f, 0.0f},
    {0.4167f, 791, 0.0f, 0.0f},
    {0.4583f, 792, 0.0f, 0.0f},
    {0.5f, 793, 0.0f, 0.0f},
    {0.5417f, 794, 0.0f, 0.0f},
    {0.5833f, 795, 0.0f, 0.0f},
    {0.625f, 796, 0.0f, 0.0f},
    {0.6667f, 797, 0.0f, 0.0f},
    {0.7083f, 798, 0.0f, 0.0f},
    {0.75f, 799, 0.0f, 0.0f},
    {0.7917f, 800, 0.0f, 0.0f},
    {0.8333f, 801, 0.0f, 0.0f},
    {0.875f, -1, 0.0f, 0.0f},
    {0.0f, 802, 7.0f, -6.0f},
    {0.0f, 803, 0.0f, 0.0f},
    {0.0417f, 804, 0.0f, 0.0f},
    {0.0833f, 803, 0.0f, 0.0f},
    {0.125f, 804, 0.0f, 0.0f},
    {0.1667f, 805, 0.0f, 0.0f},
    {0.2083f, 804, 0.0f, 0.0f},
    {0.25f, 805, 0.0f, 0.0f},
    {0.2917f, 806, 0.0f, 0.0f},
    {0.3333f, 805, 0.0f, 0.0f},
    {0.375f, 806, 0.0f, 0.0f},
    {0.4167f, 807, 0.0f, 0.0f},
    {0.4583f, 808, 0.0f, 0.0f},
    {0.5f, 809, 0.0f, 0.0f},
    {0.5417f, 810, 0.0f, 0.0f},
    {0.5833f, 779, 0.0f, 0.0f},
    {0.625f, 777, 0.0f, 0.0f},
    {0.6667f, 778, 0.0f, 0.0f},
    {0.7083f, 779, 0.0f, 0.0f},
    {0.75f, 777, 0.0f, 0.0f},
    {0.7917f, 778, 0.0f, 0.0f},
    {0.8333f, 779, 0.0f, 0.0f},
    {0.875f, 777, 0.0f, 0.0f},
    {0.9167f, 778, 0.0f, 0.0f},
    {0.0f, 778, 0.0f, 0.0f},
    {0.0417f, 777, 0.0f, 0.0f},
    {0.0833f, 779, 0.0f, 0.0f},
    {0.125f, 810, 0.0f, 0.0f},
    {0.1667f, 809, 0.0f, 0.0f},
    {0.2083f, 808, 0.0f, 0.0f},
    {0.25f, 807, 0.0f, 0.0f},
    {0.2917f, 806, 0.0f, 0.0f},
    {0.3333f, 805, 0.0f, 0.0f},
    {0.375f, 804, 0.0f, 0.0f},
    {0.4167f, 803, 0.0f, 0.0f},
    {0.0f, 811, -392.5513f, -24.2031f},
    {0.0417f, 812, -392.5513f, -24.2031f},
    {0.0833f, 813, -392.5513f, -24.2031f},
    {0.125f, 814, -392.5513f, -24.2031f},
    {0.1667f, 815, -392.5513f, -24.2031f},
    {0.2083f, 816, -392.5513f, -24.2031f},
    {0.0f, 817, -392.5513f, -24.2031f},
    {0.0417f, 818, -392.5513f, -24.2031f},
    {0.0833f, 819, -392.5513f, -24.2031f},
    {0.125f, 820, -392.5513f, -24.2031f},
    {0.1667f, 821, -392.5513f, -24.2031f},
    {0.0f, 822, -392.5513f, -24.2031f},
    {0.0417f, 823, -392.5513f, -24.2031f},
    {0.0833f, 824, -392.5513f, -24.2031f},
    {0.125f, 825, -392.5513f, -24.2031f},
    {0.1667f, 826, -392.5513f, -24.2031f},
    {0.2083f, 827, -392.5513f, -24.2031f},
    {0.0f, 828, 0.0f, 0.0f},
    {0.0417f, 829, 0.0f, 0.0f},
    {0.0833f, 830, 0.0f, 0.0f},
    {0.125f, 831, 0.0f, 0.0f},
    {0.1667f, 832, 0.0f, 0.0f},
    {0.2083f, 833, 0.0f, 0.0f},
    {0.25f, 834, 0.0f, 0.0f},
    {0.2917f, 835, 0.0f, 0.0f},
    {0.3333f, 836, 0.0f, 0.0f},
    {0.0f, 837, 0.0f, 0.0f},
    {0.0417f, 838, 0.0f, 0.0f},
    {0.0833f, 839, 0.0f, 0.0f},
    {0.125f, 840, 0.0f, 0.0f},
    {0.1667f, 841, 0.0f, 0.0f},
    {0.2083f, 842, 0.0f, 0.0f},
    {0.25f, 843, 0.0f, 0.0f},
    {0.2917f, 844, 0.0f, 0.0f},
    {0.3333f, 845, 0.0f, 0.0f},
    {0.0f, 846, 0.0f, 0.0f},
    {0.0417f, 847, 0.0f, 0.0f},
    {0.0833f, 848, 0.0f, 0.0f},
    {0.125f, 849, 0.0f, 0.0f},
    {0.1667f, 850, 0.0f, 0.0f},
    {0.2083f, 851, 0.0f, 0.0f},
    {0.25f, 852, 0.0f, 0.0f},
    {0.2917f, 853, 0.0f, 0.0f},
    {0.3333f, 854, 0.0f, 0.0f},
    {0.0f, 855, 0.0f, 0.0f},
    {0.0417f, 856, 0.0f, 0.0f},
    {0.0833f, 857, 0.0f, 0.0f},
    {0.125f, 858, 0.0f, 0.0f},
    {0.1667f, 859, 0.0f, 0.0f},
    {0.2083f, 860, 0.0f, 0.0f},
    {0.25f, 861, 0.0f, 0.0f},
    {0.2917f, 862, 0.0f, 0.0f},
    {0.3333f, 863, 0.0f, 0.0f},
    {0.375f, 864, 0.0f, 0.0f},
    {0.0f, 865, 0.0f, 0.0f},
    {0.0417f, 866, 0.0f, 0.0f},
    {0.0833f, 867, 0.0f, 0.0f},
    {0.125f, 868, 0.0f, 0.0f},
    {0.1667f, 869, 0.0f, 0.0f},
    {0.2083f, 870, 0.0f, 0.0f},
    {0.25f, 871, 0.0f, 0.0f},
    {0.2917f, 872, 0.0f, 0.0f},
    {0.3333f, 873, 0.0f, 0.0f},
    {0.375f, 874, 0.0f, 0.0f},
    {0.0f, 875, 0.0f, 0.0f},
    {0.0833f, 876, 0.0f, 0.0f},
    {0.1667f, 877, 0.0f, 0.0f},
    {0.0f, 878, 0.0f, 0.0f},
    {0.0833f, 879, 0.0f, 0.0f},
    {0.1667f, 880, 0.0f, 0.0f},
    {0.0f, 881, 0.0f, 0.0f},
    {0.0417f, 882, 0.0f, 0.0f},
    {0.0833f, 883, 0.0f, 0.0f},
    {0.125f, 884, 0.0f, 0.0f},
    {0.1667f, 885, 0.0f, 0.0f},
    {0.2083f, 886, 0.0f, 0.0f},
    {0.25f, 887, 0.0f, 0.0f},
    {0.2917f, 888, 0.0f, 0.0f},
    {0.3333f, 889, 0.0f, 0.0f},
    {0.375f, 890, 0.0f, 0.0f},
    {0.4167f, 891, 0.0f, 0.0f},
    {0.4583f, 892, 0.0f, 0.0f},
    {0.5f, 893, 0.0f, 0.0f},
    {0.0f, 894, 8.0f, -27.0f},
    {0.0833f, 895, 8.0f, -27.0f},
    {0.1667f, 896, 8.0f, -27.0f},
    {0.0f, 897, 8.0f, -27.0f},
    {0.0417f, 898, 8.0f, -27.0f},
    {0.0833f, 899, 8.0f, -27.0f},
    {0.125f, 900, 8.0f, -27.0f},
    {0.1667f, 901, 8.0f, -27.0f},
    {0.2083f, 902, 8.0f, -27.0f},
    {0.25f, 903, 8.0f, -27.0f},
    {0.2917f, 901, 8.0f, -27.0f},
    {0.3333f, 900, 8.0f, -27.0f},
    {0.375f, 898, 8.0f, -27.0f},
    {0.0f, 904, 8.0f, -27.0f},
    {0.0417f, 905, 8.0f, -27.0f},
    {0.0833f, 906, 8.0f, -27.0f},
    {0.125f, 907, 8.0f, -27.0f},
    {0.1667f, 908, 8.0f, -27.0f},
    {0.2083f, 909, 8.0f, -27.0f},
    {0.25f, 910, 8.0f, -27.0f},
    {0.4167f, 911, 8.0f, -27.0f},
    {0.4583f, 912, 8.0f, -27.0f},
    {0.5f, 913, 8.0f, -27.0f},
    {0.6667f, 914, 8.0f, -27.0f},
    {0.7083f, 915, 8.0f, -27.0f},
    {0.75f, 916, 8.0f, -27.0f},
    {0.7917f, 917, 8.0f, -27.0f},
    {0.8333f, 918, 8.0f, -27.0f},
    {0.875f, 919, 8.0f, -27.0f},
    {0.9167f, 920, 8.0f, -27.0f},
    {0.0f, 897, 8.0f, -27.0f},
    {0.0417f, 898, 8.0f, -27.0f},
    {0.0833f, 899, 8.0f, -27.0f},
    {0.125f, 900, 8.0f, -27.0f},
    {0.1667f, 901, 8.0f, -27.0f},
    {0.2083f, 902, 8.0f, -27.0f},
    {0.25f, 903, 8.0f, -27.0f},
    {0.0f, 921, 8.0f, -27.0f},
    {0.0833f, 922, 8.0f, -27.0f},
    {0.1667f, 923, 8.0f, -27.0f},
    {0.0f, 924, 0.0f, 0.0f},
    {0.0833f, 925, 0.0f, 0.0f},
    {0.1667f, 926, 0.0f, 0.0f},
    {0.0f, 927, 0.0f, 0.0f},
    {0.0417f, 928, 0.0f, 0.0f},
    {0.0833f, 929, 0.0f, 0.0f},
    {0.125f, 930, 0.0f, 0.0f},
    {0.1667f, 931, 0.0f, 0.0f},
    {0.2083f, 932, 0.0f, 0.0f},
    {0.25f, 924, 0.0f, 0.0f},
    {0.0f, 933, 0.0f, 0.0f},
    {0.0833f, 934, 0.0f, 0.0f},
    {0.1667f, 935, 0.0f, 0.0f},
    {0.0f, 936, 0.0f, 0.0f},
    {0.0417f, 937, 0.0f, 0.0f},
    {0.0833f, 938, 0.0f, 0.0f},
    {0.125f, 939, 0.0f, 0.0f},
    {0.1667f, 940, 0.0f, 0.0f},
    {0.2083f, 941, 0.0f, 0.0f},
    {0.25f, 933, 0.0f, 0.0f},
    {0.0f, 933, 0.0f, 0.0f},
    {0.0833f, 934, 0.0f, 0.0f},
    {0.1667f, 935, 0.0f, 0.0f},
    {0.0f, 924, 0.0f, 0.0f},
    {0.0833f, 925, 0.0f, 0.0f},
    {0.1667f, 926, 0.0f, 0.0f},
    {0.0f, 936, 0.0f, 0.0f},
    {0.0417f, 937, 0.0f, 0.0f},
    {0.0833f, 938, 0.0f, 0.0f},
    {0.125f, 939, 0.0f, 0.0f},
    {0.1667f, 940, 0.0f, 0.0f},
    {0.2083f, 941, 0.0f, 0.0f},
    {0.25f, 933, 0.0f, 0.0f},
    {0.0f, 942, 0.0f, 0.0f},
    {0.0417f, 943, 0.0f, 0.0f},
    {0.0833f, 944, 0.0f, 0.0f},
    {0.125f, 945, 0.0f, 0.0f},
    {0.1667f, 946, 0.0f, 0.0f},
    {0.2083f, -1, 0.0f, 0.0f},
    {0.0f, 947, 0.0f, 0.0f},
    {0.0417f, 948, 0.0f, 0.0f},
    {0.0833f, 949, 0.0f, 0.0f},
    {0.125f, 950, 0.0f, 0.0f},
    {0.1667f, 951, 0.0f, 0.0f},
    {0.2083f, -1, 0.0f, 0.0f},
    {0.0f, 952, 0.0f, 0.0f},
    {0.0417f, 953, 0.0f, 0.0f},
    {0.0833f, 954, 0.0f, 0.0f},
    {0.125f, 955, 0.0f, 0.0f},
    {0.1667f, 956, 0.0f, 0.0f},
    {0.2083f, 957, 0.0f, 0.0f},
    {0.25f, 958, 0.0f, 0.0f},
    {0.2917f, 959, 0.0f, 0.0f},
    {0.3333f, 960, 0.0f, 0.0f},
    {0.375f, 961, 0.0f, 0.0f},
    {0.4167f, 962, 0.0f, 0.0f},
    {0.4583f, 963, 0.0f, 0.0f},
    {0.5f, 964, 0.0f, 0.0f},
    {0.5417f, 965, 0.0f, 0.0f},
    {0.5833f, 966, 0.0f, 0.0f},
    {0.625f, 967, 0.0f, 0.0f},
    {0.6667f, 968, 0.0f, 0.0f},
    {0.7083f, 969, 0.0f, 0.0f},
    {0.75f, 970, 0.0f, 0.0f},
    {0.7917f, 971, 0.0f, 0.0f},
    {0.8333f, 972, 0.0f, 0.0f},
    {0.875f, 973, 0.0f, 0.0f},
    {0.9167f, 974, 0.0f, 0.0f},
    {0.9583f, 975, 0.0f, 0.0f},
    {1.0f, 976, 0.0f, 0.0f},
    {0.0f, 977, 0.0f, 0.0f},
    {0.0286f, 978, 0.0f, 0.0f},
    {0.0571f, 979, 0.0f, 0.0f},
    {0.0857f, 980, 0.0f, 0.0f},
    {0.1143f, 981, 0.0f, 0.0f},
    {0.1429f, 982, 0.0f, 0.0f},
    {0.1714f, 983, 0.0f, 0.0f},
    {0.2f, 984, 0.0f, 0.0f},
    {0.2286f, 985, 0.0f, 0.0f},
    {0.2571f, 986, 0.0f, 0.0f},
    {0.2857f, 987, 0.0f, 0.0f},
    {0.3143f, 988, 0.0f, 0.0f},
    {0.3429f, 989, 0.0f, 0.0f},
    {0.3714f, 990, 0.0f, 0.0f},
    {0.4f, 991, 0.0f, 0.0f},
    {0.4286f, 992, 0.0f, 0.0f},
    {0.4571f, 993, 0.0f, 0.0f},
    {0.4857f, 994, 0.0f, 0.0f},
    {0.5143f, 995, 0.0f, 0.0f},
    {0.5429f, 996, 0.0f, 0.0f},
    {0.5714f, 997, 0.0f, 0.0f},
    {0.6f, 998, 0.0f, 0.0f},
    {0.6286f, 999, 0.0f, 0.0f},
    {0.6571f, 1000, 0.0f, 0.0f},
    {0.6857f, 1001, 0.0f, 0.0f},
    {0.7143f, 1002, 0.0f, 0.0f},
    {0.7429f, 1003, 0.0f, 0.0f},
    {0.7714f, 1004, 0.0f, 0.0f},
    {0.8f, 1005, 0.0f, 0.0f},
    {0.8286f, 1006, 0.0f, 0.0f},
    {0.0f, 1007, 0.0f, 0.0f},
    {0.0286f, 1008, 0.0f, 0.0f},
    {0.0571f, 1009, 0.0f, 0.0f},
    {0.0857f, 1010, 0.0f, 0.0f},
    {0.1143f, 1011, 0.0f, 0.0f},
    {0.1429f, 1012, 0.0f, 0.0f},
    {0.1714f, 1013, 0.0f, 0.0f},
    {0.2f, 1014, 0.0f, 0.0f},
    {0.2286f, -1, 0.0f, 0.0f},
    {0.0f, 1015, 0.0f, 0.0f},
    {0.0833f, 1016, 0.0f, 0.0f},
    {0.1667f, 1017, 0.0f, 0.0f},
    {0.25f, 1018, 0.0f, 0.0f},
    {0.0f, 1019, 0.0f, 0.0f},
    {0.0833f, 1020, 0.0f, 0.0f},
    {0.1667f, 1021, 0.0f, 0.0f},
    {0.25f, 1022, 0.0f, 0.0f},
    {0.0f, 1023, 0.0f, 0.0f},
    {0.0417f, 1024, 0.0f, 0.0f},
    {0.0833f, 1025, 0.0f, 0.0f},
    {0.125f, 1026, 0.0f, 0.0f},
    {0.1667f, 1027, 0.0f, 0.0f},
    {0.25f, 1026, 0.0f, 0.0f},
    {0.2917f, 1025, 0.0f, 0.0f},
    {0.3333f, 1024, 0.0f, 0.0f},
    {0.375f, 1023, 0.0f, 0.0f},
    {0.0f, 1028, 0.0f, 0.0f},
    {0.0833f, 1029, 0.0f, 0.0f},
    {0.1667f, 1030, 0.0f, 0.0f},
    {0.0f, 1031, 0.0f, 0.0f},
    {0.0417f, 1032, 0.0f, 0.0f},
    {0.0833f, 1033, 0.0f, 0.0f},
    {0.125f, 1034, 0.0f, 0.0f},
    {0.1667f, 1035, 0.0f, 0.0f},
    {0.0f, 1036, 0.0f, 0.0f},
    {0.0833f, 1037, 0.0f, 0.0f},
    {0.1667f, 1038, 0.0f, 0.0f},
    {0.25f, 1039, 0.0f, 0.0f},
    {0.0f, 1040, 0.0f, 0.0f},
    {0.0417f, 1041, 0.0f, 0.0f},
    {0.0833f, 1042, 0.0f, 0.0f},
    {0.125f, 1043, 0.0f, 0.0f},
    {0.1667f, 1044, 0.0f, 0.0f},
    {0.0f, 1045, 0.0f, 0.0f},
    {0.0833f, 1046, 0.0f, 0.0f},
    {0.1667f, 1047, 0.0f, 0.0f},
    {0.0f, 1040, 0.0f, 0.0f},
    {0.0417f, 1041, 0.0f, 0.0f},
    {0.0833f, 1042, 0.0f, 0.0f},
    {0.125f, 1043, 0.0f, 0.0f},
    {0.1667f, 1044, 0.0f, 0.0f},
    {0.0f, 1031, 0.0f, 0.0f},
    {0.0417f, 1032, 0.0f, 0.0f},
    {0.0833f, 1033, 0.0f, 0.0f},
    {0.125f, 1034, 0.0f, 0.0f},
    {0.1667f, 1035, 0.0f, 0.0f},
    {0.0f, 1048, 0.0f, 0.0f},
    {0.0833f, 1049, 0.0f, 0.0f},
    {0.1667f, 1050, 0.0f, 0.0f},
    {0.0f, 1051, 0.0f, 0.0f},
    {0.0833f, 1052, 0.0f, 0.0f},
    {0.1667f, 1053, 0.0f, 0.0f},
    {0.0f, 1054, 0.0f, 0.0f},
    {0.0833f, 1055, 0.0f, 0.0f},
    {0.0f, 1056, 0.0f, 0.0f},
    {0.0833f, 1057, 0.0f, 0.0f},
    {0.0f, 1058, 0.0f, 0.0f},
    {0.0833f, 1059, 0.0f, 0.0f},
    {0.1667f, 1060, 0.0f, 0.0f},
    {0.25f, 1059, 0.0f, 0.0f},
    {0.0f, 1061, 0.0f, 0.0f},
    {0.0833f, 1062, 0.0f, 0.0f},
    {0.1667f, 1063, 0.0f, 0.0f},
    {0.25f, 1062, 0.0f, 0.0f},
    {0.0f, 1055, 0.0f, 0.0f},
    {0.125f, 1054, 0.0f, 0.0f},
    {0.0f, 1057, 0.0f, 0.0f},
    {0.125f, 1056, 0.0f, 0.0f},
    {0.0f, 1064, 0.0f, 0.0f},
    {0.0833f, 1065, 0.0f, 0.0f},
    {0.0f, 1066, 0.0f, 0.0f},
    {0.0833f, 1067, 0.0f, 0.0f},
    {0.0f, 1068, 0.0f, 0.0f},
    {0.0833f, 1069, 0.0f, 0.0f},
    {0.1667f, 1070, 0.0f, 0.0f},
    {0.25f, 1069, 0.0f, 0.0f},
    {0.0f, 1071, 0.0f, 0.0f},
    {0.0833f, 1072, 0.0f, 0.0f},
    {0.1667f, 1073, 0.0f, 0.0f},
    {0.25f, 1072, 0.0f, 0.0f},
    {0.0f, 1065, 0.0f, 0.0f},
    {0.125f, 1064, 0.0f, 0.0f},
    {0.0f, 1057, 0.0f, 0.0f},
    {0.125f, 1056, 0.0f, 0.0f},
    {0.0f, 1074, 0.0f, 0.0f},
    {0.0833f, 1075, 0.0f, 0.0f},
    {0.1667f, 1076, 0.0f, 0.0f},
    {0.0f, 1077, 0.0f, 0.0f},
    {0.0833f, 1078, 0.0f, 0.0f},
    {0.1667f, 1079, 0.0f, 0.0f},
    {0.0f, 1080, 0.0f, 0.0f},
    {0.0833f, 1081, 0.0f, 0.0f},
    {0.1667f, 1082, 0.0f, 0.0f},
    {0.0f, 1083, 0.0f, 0.0f},
    {0.0833f, 1084, 0.0f, 0.0f},
    {0.1667f, 1085, 0.0f, 0.0f},
    {0.0f, 1086, 0.0f, 0.0f},
    {0.0833f, 1087, 0.0f, 0.0f},
    {0.1667f, 1088, 0.0f, 0.0f},
    {0.0f, 1089, 0.0f, 0.0f},
    {0.0833f, 1090, 0.0f, 0.0f},
    {0.1667f, 1091, 0.0f, 0.0f},
    {0.0f, 1092, 0.0f, 0.0f},
    {0.0833f, 1093, 0.0f, 0.0f},
    {0.1667f, 1094, 0.0f, 0.0f},
    {0.0f, 1095, 0.0f, 0.0f},
    {0.0833f, 1096, 0.0f, 0.0f},
    {0.1667f, 1097, 0.0f, 0.0f},
    {0.0f, 1098, 0.0f, 0.0f},
    {0.0417f, 1099, 0.0f, 0.0f},
    {0.0833f, 1100, 0.0f, 0.0f},
    {0.125f, 1101, 0.0f, 0.0f},
    {0.1667f, 1102, 0.0f, 0.0f},
    {0.2083f, 1103, 0.0f, 0.0f},
    {0.25f, 1104, 0.0f, 0.0f},
    {0.2917f, 1105, 0.0f, 0.0f},
    {0.0f, 1106, 0.0f, 0.0f},
    {0.0417f, 1107, 0.0f, 0.0f},
    {0.0833f, 1108, 0.0f, 0.0f},
    {0.125f, 1109, 0.0f, 0.0f},
    {0.1667f, 1110, 0.0f, 0.0f},
    {0.2083f, 1111, 0.0f, 0.0f},
    {0.25f, 1112, 0.0f, 0.0f},
    {0.2917f, 1113, 0.0f, 0.0f},
    {0.0f, 1114, 0.0f, 0.0f},
    {0.0417f, 1115, 0.0f, 0.0f},
    {0.0833f, 1116, 0.0f, 0.0f},
    {0.125f, 1117, 0.0f, 0.0f},
    {0.1667f, 1118, 0.0f, 0.0f},
    {0.2083f, 1119, 0.0f, 0.0f},
    {0.25f, 1120, 0.0f, 0.0f},
    {0.2917f, 1121, 0.0f, 0.0f},
    {0.0f, 1122, 0.0f, 0.0f},
    {0.0417f, 1123, 0.0f, 0.0f},
    {0.0833f, 1124, 0.0f, 0.0f},
    {0.125f, 1125, 0.0f, 0.0f},
    {0.1667f, 1126, 0.0f, 0.0f},
    {0.2083f, 1127, 0.0f, 0.0f},
    {0.25f, 1128, 0.0f, 0.0f},
    {0.2917f, 1129, 0.0f, 0.0f},
    {0.0f, 1130, 0.0f, 0.0f},
    {0.0417f, 1131, 0.0f, 0.0f},
    {0.0833f, 1132, 0.0f, 0.0f},
    {0.125f, 1133, 0.0f, 0.0f},
    {0.1667f, 1134, 0.0f, 0.0f},
    {0.2083f, 1135, 0.0f, 0.0f},
    {0.25f, 1136, 0.0f, 0.0f},
    {0.2917f, 1137, 0.0f, 0.0f},
    {0.0f, 1138, 0.0f, 0.0f},
    {0.0417f, 1139, 0.0f, 0.0f},
    {0.0833f, 1140, 0.0f, 0.0f},
    {0.125f, 1141, 0.0f, 0.0f},
    {0.1667f, 1142, 0.0f, 0.0f},
    {0.2083f, 1143, 0.0f, 0.0f},
    {0.25f, 1144, 0.0f, 0.0f},
    {0.2917f, 1145, 0.0f, 0.0f},
    {0.0f, 1146, 0.0f, 0.0f},
    {0.0417f, 1147, 0.0f, 0.0f},
    {0.0833f, 1148, 0.0f, 0.0f},
    {0.125f, 1149, 0.0f, 0.0f},
    {0.1667f, 1150, 0.0f, 0.0f},
    {0.2083f, 1151, 0.0f, 0.0f},
    {0.25f, 1152, 0.0f, 0.0f},
    {0.2917f, 1153, 0.0f, 0.0f},
    {0.0f, 1154, 0.0f, 0.0f},
    {0.0417f, 1155, 0.0f, 0.0f},
    {0.0833f, 1156, 0.0f, 0.0f},
    {0.125f, 1157, 0.0f, 0.0f},
    {0.1667f, 1158, 0.0f, 0.0f},
    {0.2083f, 1159, 0.0f, 0.0f},
    {0.25f, 1160, 0.0f, 0.0f},
    {0.2917f, 1161, 0.0f, 0.0f},
    {0.0f, 1162, 0.0f, 0.0f},
    {0.0417f, 1163, 0.0f, 0.0f},
    {0.0833f, 1164, 0.0f, 0.0f},
    {0.125f, 1165, 0.0f, 0.0f},
    {0.1667f, 1166, 0.0f, 0.0f},
    {0.2083f, 1167, 0.0f, 0.0f},
    {0.25f, 1168, 0.0f, 0.0f},
    {0.2917f, 1169, 0.0f, 0.0f},
    {0.0f, 1170, 0.0f, 0.0f},
    {0.0417f, 1171, 0.0f, 0.0f},
    {0.0833f, 1172, 0.0f, 0.0f},
    {0.125f, 1173, 0.0f, 0.0f},
    {0.1667f, 1174, 0.0f, 0.0f},
    {0.2083f, 1175, 0.0f, 0.0f},
    {0.25f, 1176, 0.0f, 0.0f},
    {0.2917f, 1177, 0.0f, 0.0f},
    {0.0f, 1178, 0.0f, 0.0f},
    {0.0417f, 1179, 0.0f, 0.0f},
    {0.0833f, 1180, 0.0f, 0.0f},
    {0.125f, 1181, 0.0f, 0.0f},
    {0.1667f, 1182, 0.0f, 0.0f},
    {0.2083f, 1183, 0.0f, 0.0f},
    {0.25f, 1184, 0.0f, 0.0f},
    {0.2917f, 1185, 0.0f, 0.0f},
    {0.0f, 1186, 0.0f, 0.0f},
    {0.0417f, 1187, 0.0f, 0.0f},
    {0.0833f, 1188, 0.0f, 0.0f},
    {0.125f, 1189, 0.0f, 0.0f},
    {0.1667f, 1190, 0.0f, 0.0f},
    {0.2083f, 1191, 0.0f, 0.0f},
    {0.25f, 1192, 0.0f, 0.0f},
    {0.2917f, 1193, 0.0f, 0.0f},
    {0.0f, 1194, 0.0f, 0.0f},
    {0.0417f, 1195, 0.0f, 0.0f},
    {0.0833f, 1196, 0.0f, 0.0f},
    {0.125f, 1197, 0.0f, 0.0f},
    {0.1667f, 1198, 0.0f, 0.0f},
    {0.2083f, 1199, 0.0f, 0.0f},
    {0.25f, 1200, 0.0f, 0.0f},
    {0.2917f, 1201, 0.0f, 0.0f},
    {0.3333f, 1202, 0.0f, 0.0f},
    {0.375f, 1203, 0.0f, 0.0f},
    {0.4167f, 1204, 0.0f, 0.0f},
    {0.4583f, 1205, 0.0f, 0.0f},
    {0.5f, 1206, 0.0f, 0.0f},
    {0.5417f, 1207, 0.0f, 0.0f},
    {0.5833f, 1208, 0.0f, 0.0f},
    {0.625f, 1209, 0.0f, 0.0f},
    {0.6667f, 1210, 0.0f, 0.0f},
    {0.7083f, -1, 0.0f, 0.0f},
    {0.0f, 1211, 0.0f, 0.0f},
    {0.0417f, 1212, 0.0f, 0.0f},
    {0.0833f, 1213, 0.0f, 0.0f},
    {0.125f, 1214, 0.0f, 0.0f},
    {0.1667f, 1215, 0.0f, 0.0f},
    {0.2083f, 1216, 0.0f, 0.0f},
    {0.25f, 1217, 0.0f, 0.0f},
    {0.2917f, 1218, 0.0f, 0.0f},
    {0.3333f, 1219, 0.0f, 0.0f},
    {0.375f, 1220, 0.0f, 0.0f},
    {0.4167f, 1221, 0.0f, 0.0f},
    {0.4583f, 1222, 0.0f, 0.0f},
    {0.5f, 1223, 0.0f, 0.0f},
    {0.5417f, 1224, 0.0f, 0.0f},
    {0.5833f, 1225, 0.0f, 0.0f},
    {0.625f, 1226, 0.0f, 0.0f},
    {0.6667f, 1227, 0.0f, 0.0f},
    {0.7083f, 1228, 0.0f, 0.0f},
    {0.75f, 1229, 0.0f, 0.0f},
    {0.7917f, 1230, 0.0f, 0.0f},
    {0.0f, 1231, 0.0f, 0.0f},
    {0.0417f, 1232, 0.0f, 0.0f},
    {0.0833f, 1233, 0.0f, 0.0f},
    {0.125f, 1234, 0.0f, 0.0f},
    {0.1667f, 1235, 0.0f, 0.0f},
    {0.2083f, 1236, 0.0f, 0.0f},
    {0.25f, 1237, 0.0f, 0.0f},
    {0.2917f, 1238, 0.0f, 0.0f},
    {0.3333f, 1239, 0.0f, 0.0f},
    {0.375f, 1240, 0.0f, 0.0f},
    {0.4167f, 1241, 0.0f, 0.0f},
    {0.4583f, 1242, 0.0f, 0.0f},
    {0.5f, 1243, 0.0f, 0.0f},
    {0.5417f, 1244, 0.0f, 0.0f},
    {0.5833f, 1245, 0.0f, 0.0f},
    {0.625f, 1246, 0.0f, 0.0f},
    {0.6667f, 1247, 0.0f, 0.0f},
    {0.7083f, 1248, 0.0f, 0.0f},
    {0.75f, 1249, 0.0f, 0.0f},
    {0.0f, 1194, 0.0f, 0.0f},
    {0.0417f, 1195, 0.0f, 0.0f},
    {0.0833f, 1196, 0.0f, 0.0f},
    {0.125f, 1197, 0.0f, 0.0f},
    {0.1667f, 1198, 0.0f, 0.0f},
    {0.2083f, 1199, 0.0f, 0.0f},
    {0.25f, 1200, 0.0f, 0.0f},
    {0.2917f, 1201, 0.0f, 0.0f},
    {0.3333f, 1202, 0.0f, 0.0f},
    {0.375f, 1203, 0.0f, 0.0f},
    {0.4167f, 1204, 0.0f, 0.0f},
    {0.4583f, 1205, 0.0f, 0.0f},
    {0.5f, 1206, 0.0f, 0.0f},
    {0.5417f, 1207, 0.0f, 0.0f},
    {0.5833f, 1208, 0.0f, 0.0f},
    {0.625f, 1209, 0.0f, 0.0f},
    {0.6667f, 1210, 0.0f, 0.0f},
    {0.7083f, -1, 0.0f, 0.0f},
    {0.0f, 1211, 0.0f, 0.0f},
    {0.0417f, 1212, 0.0f, 0.0f},
    {0.0833f, 1213, 0.0f, 0.0f},
    {0.125f, 1214, 0.0f, 0.0f},
    {0.1667f, 1215, 0.0f, 0.0f},
    {0.2083f, 1216, 0.0f, 0.0f},
    {0.25f, 1217, 0.0f, 0.0f},
    {0.2917f, 1218, 0.0f, 0.0f},
    {0.3333f, 1219, 0.0f, 0.0f},
    {0.375f, 1220, 0.0f, 0.0f},
    {0.4167f, 1221, 0.0f, 0.0f},
    {0.4583f, 1222, 0.0f, 0.0f},
    {0.5f, 1223, 0.0f, 0.0f},
    {0.5417f, 1224, 0.0f, 0.0f},
    {0.5833f, 1225, 0.0f, 0.0f},
    {0.625f, 1226, 0.0f, 0.0f},
    {0.6667f, 1227, 0.0f, 0.0f},
    {0.7083f, 1228, 0.0f, 0.0f},
    {0.75f, 1229, 0.0f, 0.0f},
    {0.7917f, 1230, 0.0f, 0.0f},
    {0.0f, 1231, 0.0f, 0.0f},
    {0.0417f, 1232, 0.0f, 0.0f},
    {0.0833f, 1233, 0.0f, 0.0f},
    {0.125f, 1234, 0.0f, 0.0f},
    {0.1667f, 1235, 0.0f, 0.0f},
    {0.2083f, 1236, 0.0f, 0.0f},
    {0.25f, 1237, 0.0f, 0.0f},
    {0.2917f, 1238, 0.0f, 0.0f},
    {0.3333f, 1239, 0.0f, 0.0f},
    {0.375f, 1240, 0.0f, 0.0f},
    {0.4167f, 1241, 0.0f, 0.0f},
    {0.4583f, 1242, 0.0f, 0.0f},
    {0.5f, 1243, 0.0f, 0.0f},
    {0.5417f, 1244, 0.0f, 0.0f},
    {0.5833f, 1245, 0.0f, 0.0f},
    {0.625f, 1246, 0.0f, 0.0f},
    {0.6667f, 1247, 0.0f, 0.0f},
    {0.7083f, 1248, 0.0f, 0.0f},
    {0.75f, 1249, 0.0f, 0.0f},
    {0.0f, 1250, 0.0f, 0.0f},
    {0.0417f, 1251, 0.0f, 0.0f},
    {0.0833f, 1252, 0.0f, 0.0f},
    {0.125f, 1253, 0.0f, 0.0f},
    {0.1667f, 1254, 0.0f, 0.0f},
    {0.2083f, 1255, 0.0f, 0.0f},
    {0.25f, 1256, 0.0f, 0.0f},
    {0.2917f, 1257, 0.0f, 0.0f},
    {0.3333f, 1258, 0.0f, 0.0f},
    {0.0f, 1259, 0.0f, 0.0f},
    {0.0417f, 1260, 0.0f, 0.0f},
    {0.0833f, 1261, 0.0f, 0.0f},
    {0.125f, 1262, 0.0f, 0.0f},
    {0.1667f, 1263, 0.0f, 0.0f},
    {0.2083f, 1264, 0.0f, 0.0f},
    {0.25f, 1265, 0.0f, 0.0f},
    {0.2917f, 1266, 0.0f, 0.0f},
    {0.3333f, 1267, 0.0f, 0.0f},
    {0.375f, 1268, 0.0f, 0.0f},
    {0.4167f, 1269, 0.0f, 0.0f},
    {0.4583f, 1270, 0.0f, 0.0f},
    {0.5f, 1271, 0.0f, 0.0f},
    {0.5417f, 1272, 0.0f, 0.0f},
    {0.5833f, 1273, 0.0f, 0.0f},
    {0.625f, 1274, 0.0f, 0.0f},
    {0.0f, 1275, 0.0f, 0.0f},
    {0.0417f, 1276, 0.0f, 0.0f},
    {0.0833f, 1277, 0.0f, 0.0f},
    {0.125f, 1278, 0.0f, 0.0f},
    {0.1667f, 1279, 0.0f, 0.0f},
    {0.2083f, 1280, 0.0f, 0.0f},
    {0.25f, 1281, 0.0f, 0.0f},
    {0.2917f, 1282, 0.0f, 0.0f},
    {0.3333f, 1283, 0.0f, 0.0f},
    {0.375f, 1284, 0.0f, 0.0f},
    {0.4167f, 1285, 0.0f, 0.0f},
    {0.4583f, 1286, 0.0f, 0.0f},
    {0.5f, 1287, 0.0f, 0.0f},
    {0.5417f, 1288, 0.0f, 0.0f},
    {0.5833f, 1289, 0.0f, 0.0f},
    {0.625f, 1290, 0.0f, 0.0f},
    {0.6667f, 1291, 0.0f, 0.0f},
    {0.0f, 1291, 0.0f, 0.0f},
    {0.0417f, 1290, 0.0f, 0.0f},
    {0.0833f, 1289, 0.0f, 0.0f},
    {0.125f, 1288, 0.0f, 0.0f},
    {0.1667f, 1287, 0.0f, 0.0f},
    {0.2083f, 1286, 0.0f, 0.0f},
    {0.25f, 1285, 0.0f, 0.0f},
    {0.2917f, 1284, 0.0f, 0.0f},
    {0.3333f, 1283, 0.0f, 0.0f},
    {0.375f, 1282, 0.0f, 0.0f},
    {0.4167f, 1281, 0.0f, 0.0f},
    {0.4583f, 1280, 0.0f, 0.0f},
    {0.5f, 1279, 0.0f, 0.0f},
    {0.5417f, 1278, 0.0f, 0.0f},
    {0.5833f, 1277, 0.0f, 0.0f},
    {0.625f, 1276, 0.0f, 0.0f},
    {0.6667f, 1275, 0.0f, 0.0f},
    {0.0f, 1194, 0.0f, 0.0f},
    {0.0417f, 1195, 0.0f, 0.0f},
    {0.0833f, 1196, 0.0f, 0.0f},
    {0.125f, 1197, 0.0f, 0.0f},
    {0.1667f, 1198, 0.0f, 0.0f},
    {0.2083f, 1199, 0.0f, 0.0f},
    {0.25f, 1200, 0.0f, 0.0f},
    {0.2917f, 1201, 0.0f, 0.0f},
    {0.3333f, 1202, 0.0f, 0.0f},
    {0.375f, 1203, 0.0f, 0.0f},
    {0.4167f, 1204, 0.0f, 0.0f},
    {0.4583f, 1205, 0.0f, 0.0f},
    {0.5f, 1206, 0.0f, 0.0f},
    {0.5417f, 1207, 0.0f, 0.0f},
    {0.5833f, 1208, 0.0f, 0.0f},
    {0.625f, 1209, 0.0f, 0.0f},
    {0.6667f, 1210, 0.0f, 0.0f},
    {0.7083f, -1, 0.0f, 0.0f},
    {0.0f, 1211, 0.0f, 0.0f},
    {0.0417f, 1212, 0.0f, 0.0f},
    {0.0833f, 1213, 0.0f, 0.0f},
    {0.125f, 1214, 0.0f, 0.0f},
    {0.1667f, 1215, 0.0f, 0.0f},
    {0.2083f, 1216, 0.0f, 0.0f},
    {0.25f, 1217, 0.0f, 0.0f},
    {0.2917f, 1218, 0.0f, 0.0f},
    {0.3333f, 1219, 0.0f, 0.0f},
    {0.375f, 1220, 0.0f, 0.0f},
    {0.4167f, 1221, 0.0f, 0.0f},
    {0.4583f, 1222, 0.0f, 0.0f},
    {0.5f, 1223, 0.0f, 0.0f},
    {0.5417f, 1224, 0.0f, 0.0f},
    {0.5833f, 1225, 0.0f, 0.0f},
    {0.625f, 1226, 0.0f, 0.0f},
    {0.6667f, 1227, 0.0f, 0.0f},
    {0.7083f, 1228, 0.0f, 0.0f},
    {0.75f, 1229, 0.0f, 0.0f},
    {0.7917f, 1230, 0.0f, 0.0f},
    {0.0f, 1231, 0.0f, 0.0f},
    {0.0417f, 1232, 0.0f, 0.0f},
    {0.0833f, 1233, 0.0f, 0.0f},
    {0.125f, 1234, 0.0f, 0.0f},
    {0.1667f, 1235, 0.0f, 0.0f},
    {0.2083f, 1236, 0.0f, 0.0f},
    {0.25f, 1237, 0.0f, 0.0f},
    {0.2917f, 1238, 0.0f, 0.0f},
    {0.3333f, 1239, 0.0f, 0.0f},
    {0.375f, 1240, 0.0f, 0.0f},
    {0.4167f, 1241, 0.0f, 0.0f},
    {0.4583f, 1242, 0.0f, 0.0f},
    {0.5f, 1243, 0.0f, 0.0f},
    {0.5417f, 1244, 0.0f, 0.0f},
    {0.5833f, 1245, 0.0f, 0.0f},
    {0.625f, 1246, 0.0f, 0.0f},
    {0.6667f, 1247, 0.0f, 0.0f},
    {0.7083f, 1248, 0.0f, 0.0f},
    {0.75f, 1249, 0.0f, 0.0f},
    {0.0f, 1292, 0.0f, 0.0f},
    {0.0417f, 1293, 0.0f, 0.0f},
    {0.0833f, 1294, 0.0f, 0.0f},
    {0.125f, 1295, 0.0f, 0.0f},
    {0.1667f, 1296, 0.0f, 0.0f},
    {0.2083f, 1297, 0.0f, 0.0f},
    {0.25f, 1298, 0.0f, 0.0f},
    {0.2917f, 1299, 0.0f, 0.0f},
    {0.3333f, 1300, 0.0f, 0.0f},
    {0.375f, 1301, 0.0f, 0.0f},
    {0.4167f, 1302, 0.0f, 0.0f},
    {0.0f, 1303, 0.0f, 0.0f},
    {0.0417f, 1304, 0.0f, 0.0f},
    {0.0833f, 1305, 0.0f, 0.0f},
    {0.125f, 1306, 0.0f, 0.0f},
    {0.1667f, 1307, 0.0f, 0.0f},
    {0.2083f, 1308, 0.0f, 0.0f},
    {0.25f, 1309, 0.0f, 0.0f},
    {0.2917f, 1310, 0.0f, 0.0f},
    {0.3333f, 1311, 0.0f, 0.0f},
    {0.375f, 1312, 0.0f, 0.0f},
    {0.4167f, 1313, 0.0f, 0.0f},
    {0.4583f, 1314, 0.0f, 0.0f},
    {0.5f, 1315, 0.0f, 0.0f},
    {0.5417f, 1316, 0.0f, 0.0f},
    {0.5833f, 1317, 0.0f, 0.0f},
    {0.0f, 1318, 0.0f, 0.0f},
    {0.0417f, 1319, 0.0f, 0.0f},
    {0.0833f, 1320, 0.0f, 0.0f},
    {0.125f, 1321, 0.0f, 0.0f},
    {0.1667f, 1322, 0.0f, 0.0f},
    {0.2083f, 1323, 0.0f, 0.0f},
    {0.25f, 1324, 0.0f, 0.0f},
    {0.2917f, 1325, 0.0f, 0.0f},
    {0.3333f, 1326, 0.0f, 0.0f},
    {0.375f, 1327, 0.0f, 0.0f},
    {0.4167f, 1328, 0.0f, 0.0f},
    {0.4583f, 1329, 0.0f, 0.0f},
    {0.5f, 1330, 0.0f, 0.0f},
    {0.5417f, 1331, 0.0f, 0.0f},
    {0.0f, 1332, 0.0f, 0.0f},
    {0.0417f, 1333, 0.0f, 0.0f},
    {0.0833f, 1334, 0.0f, 0.0f},
    {0.125f, 1335, 0.0f, 0.0f},
    {0.1667f, 1336, 0.0f, 0.0f},
    {0.2083f, 1337, 0.0f, 0.0f},
    {0.25f, 1338, 0.0f, 0.0f},
    {0.2917f, 1339, 0.0f, 0.0f},
    {0.3333f, 1340, 0.0f, 0.0f},
    {0.375f, 1341, 0.0f, 0.0f},
    {0.4167f, 1342, 0.0f, 0.0f},
    {0.4583f, 1343, 0.0f, 0.0f},
    {0.5f, 1344, 0.0f, 0.0f},
    {0.5417f, 1345, 0.0f, 0.0f},
    {0.5833f, 1346, 0.0f, 0.0f},
    {0.625f, 1347, 0.0f, 0.0f},
    {0.6667f, 1348, 0.0f, 0.0f},
    {0.7083f, 1349, 0.0f, 0.0f},
    {0.75f, 1350, 0.0f, 0.0f},
    {0.7917f, 1351, 0.0f, 0.0f},
    {0.0f, 1352, 0.0f, 0.0f},
    {0.0417f, 1353, 0.0f, 0.0f},
    {0.0833f, 1354, 0.0f, 0.0f},
    {0.125f, 1355, 0.0f, 0.0f},
    {0.1667f, 1356, 0.0f, 0.0f},
    {0.2083f, 1357, 0.0f, 0.0f},
    {0.25f, 1358, 0.0f, 0.0f},
    {0.2917f, 1359, 0.0f, 0.0f},
    {0.3333f, 1360, 0.0f, 0.0f},
    {0.375f, 1361, 0.0f, 0.0f},
    {0.4167f, 1362, 0.0f, 0.0f},
    {0.4583f, 1363, 0.0f, 0.0f},
    {0.5f, 1364, 0.0f, 0.0f},
    {0.5417f, 1365, 0.0f, 0.0f},
    {0.0f, 1366, 0.0f, 0.0f},
    {0.0417f, 1367, 0.0f, 0.0f},
    {0.0833f, 1368, 0.0f, 0.0f},
    {0.125f, 1369, 0.0f, 0.0f},
    {0.1667f, 1370, 0.0f, 0.0f},
    {0.2083f, 1371, 0.0f, 0.0f},
    {0.25f, 1372, 0.0f, 0.0f},
    {0.2917f, 1373, 0.0f, 0.0f},
    {0.3333f, 1374, 0.0f, 0.0f},
    {0.375f, 1375, 0.0f, 0.0f},
    {0.4167f, 1376, 0.0f, 0.0f},
    {0.4583f, 1377, 0.0f, 0.0f},
    {0.5f, 1378, 0.0f, 0.0f},
    {0.5417f, 1379, 0.0f, 0.0f},
    {0.5833f, 1380, 0.0f, 0.0f},
    {0.625f, 1381, 0.0f, 0.0f},
    {0.6667f, 1382, 0.0f, 0.0f},
    {0.7083f, 1383, 0.0f, 0.0f},
    {0.75f, 1384, 0.0f, 0.0f},
    {0.7917f, 1385, 0.0f, 0.0f},
    {0.8333f, 1386, 0.0f, 0.0f},
    {0.875f, 1387, 0.0f, 0.0f},
    {0.9167f, 1388, 0.0f, 0.0f},
    {0.0f, 1389, 0.0f, 0.0f},
    {0.0417f, 1390, 0.0f, 0.0f},
    {0.0833f, 1391, 0.0f, 0.0f},
    {0.125f, 1392, 0.0f, 0.0f},
    {0.1667f, 1393, 0.0f, 0.0f},
    {0.2083f, 1394, 0.0f, 0.0f},
    {0.25f, 1395, 0.0f, 0.0f},
    {0.2917f, 1396, 0.0f, 0.0f},
    {0.3333f, 1397, 0.0f, 0.0f},
    {0.375f, 1398, 0.0f, 0.0f},
    {0.4167f, 1399, 0.0f, 0.0f},
    {0.0f, 1400, 0.0f, 0.0f},
    {0.0417f, 1401, 0.0f, 0.0f},
    {0.0833f, 1402, 0.0f, 0.0f},
    {0.125f, 1403, 0.0f, 0.0f},
    {0.1667f, 1404, 0.0f, 0.0f},
    {0.2083f, 1405, 0.0f, 0.0f},
    {0.25f, 1406, 0.0f, 0.0f},
    {0.2917f, 1407, 0.0f, 0.0f},
    {0.3333f, 1408, 0.0f, 0.0f},
    {0.375f, 1409, 0.0f, 0.0f},
    {0.4167f, 1410, 0.0f, 0.0f},
    {0.4583f, 1411, 0.0f, 0.0f},
    {0.5f, 1412, 0.0f, 0.0f},
    {0.5417f, 1413, 0.0f, 0.0f},
    {0.5833f, 1414, 0.0f, 0.0f},
    {0.0f, 1415, 0.0f, 0.0f},
    {0.0417f, 1416, 0.0f, 0.0f},
    {0.0833f, 1417, 0.0f, 0.0f},
    {0.125f, 1418, 0.0f, 0.0f},
    {0.1667f, 1419, 0.0f, 0.0f},
    {0.2083f, 1420, 0.0f, 0.0f},
    {0.25f, 1421, 0.0f, 0.0f},
    {0.2917f, 1422, 0.0f, 0.0f},
    {0.3333f, 1423, 0.0f, 0.0f},
    {0.375f, 1424, 0.0f, 0.0f},
    {0.4167f, 1425, 0.0f, 0.0f},
    {0.4583f, 1426, 0.0f, 0.0f},
    {0.5f, 1427, 0.0f, 0.0f},
    {0.5417f, 1428, 0.0f, 0.0f},
    {0.0f, 1429, 0.0f, 0.0f},
    {0.0909f, 1430, 0.0f, 0.0f},
    {0.1818f, 1431, 0.0f, 0.0f},
    {0.2727f, 1432, 0.0f, 0.0f},
    {0.3636f, 1433, 0.0f, 0.0f},
    {0.4545f, 1434, 0.0f, 0.0f},
    {0.5455f, 1435, 0.0f, 0.0f},
    {0.6364f, 1436, 0.0f, 0.0f},
    {0.7273f, 1437, 0.0f, 0.0f},
    {0.8182f, 1438, 0.0f, 0.0f},
    {0.9091f, 1439, 0.0f, 0.0f},
};
static constexpr Image sprites[] = {
    {48, 1051, 1711, 536, 281, -268.0f, 140.5f, 1.0f}, // mg_castle_ground_right_edge
    {40, 1637, 0, 340, 510, -170.0f, 252.0f, 1.0f}, // mg_castle_hole_large_1
    {7, 0, 184, 1024, 194, -1420.0f, 268.5f, 2.7738f}, // bg_mount_white_clouds_loop_1
    {22, 0, 1436, 406, 563, -203.0f, 279.5f, 1.0f}, // fg_leaning_pillar
    {19, 0, 753, 960, 294, -480.0f, 147.0f, 1.0f}, // mg_castle_ground_loop
    {0, 0, 1012, 1023, 100, -2134.9999f, 209.0f, 4.1759f}, // bg_mount_misty_clouds_1
    {18, 1637, 729, 320, 753, -160.0f, 375.5f, 1.0f}, // fg_castle_knight_1
    {14, 0, 1493, 626, 283, -313.0f, 140.5f, 1.0f}, // fg_round_rock_1
    {0, 0, 0, 1443, 241, -721.5f, 121.0f, 1.0f}, // bg_ruins_forest_loop_far
    {6, 263, 677, 133, 858, -65.5f, 424.5f, 1.0f}, // mg_arch_3_back
    {31, 0, 0, 982, 982, -545.0f, 437.0f, 1.0f}, // mg_elevator_stone_wall_loop 1@1.00,1.00,-45,217
    {7, 0, 0, 1025, 182, -1397.5f, 248.5f, 2.7294f}, // fg_mauve_clouds_loop
    {44, 1613, 751, 393, 748, -196.5f, 374.0f, 1.0f}, // fg_statue_archer
    {49, 1412, 755, 401, 557, -200.5f, 277.0f, 1.0f}, // bg_ruins_wall_broken
    {4, 0, 384, 1651, 1005, -824.4239f, 501.5f, 1.0f}, // bg_mount_mountain_large
    {49, 0, 452, 302, 865, -151.0f, 430.0f, 1.0f}, // mg_castle_entrance_back_1
    {26, 1479, 1491, 485, 485, -242.5f, 242.5f, 1.0f}, // mg_elevator_ramp_base_loop
    {4, 707, 1515, 644, 451, -322.0f, 224.5f, 1.0f}, // fg_rock_slab
    {49, 832, 801, 267, 421, -133.5f, 210.5f, 1.0f}, // bg_statue_old_kettle
    {21, 1166, 735, 712, 729, -356.0f, 364.0f, 1.0f}, // mg_single_platform_large_3
    {42, 0, 1302, 430, 408, -214.5f, 204.0f, 1.0f}, // mg_castle_hole_large_3
    {21, 1359, 1466, 297, 567, -296.5f, 566.0f, 2.0f}, // fg-tree_closest_03
    {18, 0, 729, 1635, 726, -817.5f, 362.0f, 1.0f}, // mg_castle_pit_loop
    {34, 1786, 882, 202, 140, -101.0f, 70.0f, 1.0f}, // mg_castle_hole_small_3
    {26, 0, 0, 1303, 1250, -652.0f, 626.5f, 1.0f}, // mg_elevator_ramp_front_stones_loop
    {5, 1329, 448, 639, 291, -319.5f, 144.0f, 1.0f}, // bg_rock
    {28, 0, 0, 1090, 1090, -545.0f, 545.0f, 1.0f}, // mg_elevator_stone_wall_loop 1@1.00,1.00,-45,1083
    {32, 271, 1268, 200, 620, -100.0f, 310.0f, 1.0f}, // fg_statue_column
    {4, 0, 1515, 705, 509, -352.5f, 253.0f, 1.0f}, // fg_boulder
    {33, 1905, 1730, 97, 157, -51.0f, 76.5f, 1.0f}, // mg_castle_torch_2
    {0, 0, 1370, 286, 638, -143.0f, 319.0f, 1.0f}, // bg_ruins_tree_1
    {9, 1226, 578, 611, 611, -305.5f, 305.0f, 1.0f}, // fg_round_rock_2
    {33, 1082, 1652, 96, 158, -46.5f, 78.0f, 1.0f}, // mg_castle_torch_1
    {19, 0, 0, 1589, 751, -794.5f, 375.5f, 1.0f}, // mg_castle_back_wall_loop
    {38, 1444, 1566, 548, 477, -274.0f, 238.5f, 1.0f}, // mg_castle_hole_large_2
    {55, 0, 1575, 463, 204, -231.5f, 100.5f, 1.0f}, // fg_castle_wall_start_piece
    {43, 495, 1824, 233, 184, -116.5f, 90.0f, 1.0f}, // mg_floating_platform_2
    {19, 962, 753, 840, 405, -420.0f, 200.0761f, 1.0f}, // mg_castle_thick_beige_fabric_skinny
    {49, 304, 452, 389, 271, -194.5f, 136.0f, 1.0f}, // mg_castle_entrance_back_2
    {6, 1082, 337, 363, 571, -181.5f, 285.0f, 1.0f}, // bg_ruins_tree_5
    {42, 432, 1302, 265, 398, -132.5f, 199.0f, 1.0f}, // mg_castle_stone_window_2
    {49, 0, 1319, 328, 609, -164.0f, 304.5f, 1.0f}, // fg_statue_spoonlady
    {0, 1028, 718, 929, 650, -928.5f, 650.0f, 2.0f}, // sky_mauve_btm_section_loop
    {33, 1822, 1495, 170, 233, -85.0f, 114.0f, 1.0f}, // mg_castle_hole_small_1
    {32, 0, 604, 269, 900, -131.0f, 449.0f, 1.0f}, // mg_arch_1_front
    {4, 0, 0, 2048, 382, -1181.3027f, 219.9736f, 1.1536f}, // bg_mount_close_mountains_loop
    {48, 0, 1711, 1049, 205, -524.5f, 101.0f, 1.0f}, // fg_castle_wall_end_piece
    {25, 0, 0, 1480, 1156, -740.0f, 570.5f, 1.0f}, // mg_elevator_base
    {22, 0, 0, 699, 724, -349.5f, 359.5f, 1.0f}, // mg_single_platform_large_1
    {14, 1633, 0, 369, 714, -185.0f, 356.0f, 1.0f}, // fg_tree_3
    {44, 391, 1530, 703, 508, -351.5f, 252.5f, 1.0f}, // bg_ruins_boulder
    {19, 0, 1049, 672, 216, -336.0f, 108.0f, 1.0f}, // mg_castle_thick_red_fabric_thick_2
    {15, 1591, 0, 449, 712, -224.5f, 355.5f, 1.0f}, // fg_tree_5
    {22, 0, 726, 408, 708, -204.0f, 353.0f, 1.0f}, // mg_single_platform_medium_1
    {0, 0, 911, 1024, 99, -1524.0f, 145.1914f, 2.9766f}, // bg_mount_mountains_far_loop-001
    {22, 688, 726, 637, 684, -318.5f, 341.5f, 1.0f}, // mg_single_platform_large_2
    {55, 0, 1468, 915, 105, -457.5f, 52.5f, 1.0f}, // mg_castle_rubble_end
    {49, 0, 0, 996, 450, -497.0f, 225.0f, 1.0f}, // mg_castle_hole_big_start_1
    {34, 1763, 1028, 284, 480, -142.0f, 240.0f, 1.0f}, // mg_castle_stained_glass_2
    {55, 1539, 0, 302, 597, -176.0f, 294.0f, 1.0f}, // bg_ruins_tree_2@1.00,1.00,-7
    {5, 0, 0, 1327, 925, -662.4239f, 462.5f, 1.0f}, // bg_mount_mountain_waterfalls
    {29, 0, 0, 1090, 1090, -545.0f, 545.0f, 1.0f}, // mg_elevator_stone_wall_loop 1@1.00,1.00,-45,1077
    {26, 1305, 595, 580, 324, -290.0f, 160.5f, 1.0f}, // bg_ruins_rock_1
    {5, 1329, 0, 642, 446, -321.0f, 222.5f, 1.0f}, // bg_rock_slab
    {22, 410, 726, 276, 701, -138.0f, 350.5f, 1.0f}, // mg_single_platform_6
    {5, 0, 927, 883, 846, -441.4436f, 423.0f, 1.0f}, // bg_mount_mountain_skull
    {46, 1121, 1342, 231, 260, -115.5f, 128.5f, 1.0f}, // bg_ruins_square_pillar
    {4, 1653, 384, 339, 764, -169.5f, 382.0f, 1.0f}, // fg_tree_1
    {7, 0, 513, 1024, 71, -2087.5f, 143.939f, 4.0771f}, // fg_dark_clouds_1_loop
    {7, 1623, 1301, 397, 573, -198.5f, 286.0f, 1.0f}, // bg_leaning_pillar
    {48, 0, 0, 2012, 326, -1006.0f, 161.5f, 1.0f}, // bg_ruins_grassy_1
    {33, 0, 1652, 722, 276, -361.5f, 138.5f, 1.0f}, // fg_castle_roof_rubble
    {32, 271, 604, 132, 662, -66.0f, 330.5f, 1.0f}, // mg_arch_1_back
    {19, 1591, 0, 302, 367, -151.0f, 182.0f, 1.0f}, // mg_castle_shield
    {21, 789, 749, 280, 744, -144.0f, 369.5f, 1.0f}, // mg_single_platform_3
    {40, 734, 637, 332, 269, -166.0f, 136.0761f, 1.0f}, // fg_castle_chains
    {21, 1166, 0, 409, 733, -210.0f, 364.0f, 1.0f}, // mg_single_platform_medium_2
    {49, 1815, 0, 184, 425, -92.0f, 212.5f, 1.0f}, // bg_statue_preistess_plate
    {21, 0, 880, 787, 726, -393.5f, 362.5f, 1.0f}, // mg_single_platform_large_4
    {22, 701, 528, 218, 175, -111.5f, 88.5f, 1.0f}, // mg_floating_platform_3
    {48, 1891, 1588, 142, 285, -71.0f, 142.5f, 1.0f}, // bg_statue_rubble_pillar
    {32, 405, 604, 293, 595, -146.5f, 297.0f, 1.0f}, // bg_ruins_tree_2
    {41, 1714, 1422, 292, 470, -146.0f, 235.0f, 1.0f}, // mg_castle_stained_glass_1
    {19, 1804, 369, 214, 235, -107.0f, 117.5f, 1.0f}, // mg_castle_hole_small_2
    {18, 0, 0, 2031, 727, -1015.5f, 363.5f, 1.0f}, // mg_castle_forest_background_loop
    {32, 0, 0, 1985, 602, -992.5f, 301.0f, 1.0f}, // mg_mossy_ground_loop
    {48, 0, 537, 1064, 1172, -532.0f, 585.5f, 1.0f}, // mg_castle_entrance_front
    {6, 0, 677, 261, 889, -132.0f, 443.0f, 1.0f}, // mg_arch_3_front
    {0, 288, 1370, 259, 614, -129.5f, 305.5f, 1.0f}, // bg_ruins_mossy_wall_tall
    {5, 1329, 741, 562, 313, -281.0f, 156.0f, 1.0f}, // fg_rock_ruins
    {4, 0, 1391, 1024, 122, -2434.0001f, 281.7349f, 4.755f}, // bg_mount_misty_clouds_2
    {43, 0, 1913, 493, 126, -246.5f, 59.0f, 1.0f}, // mg_arch_rubble
    {43, 1157, 840, 479, 790, -239.5f, 395.0f, 1.0f}, // fg_statue_discus_thrower
    {30, 0, 0, 1090, 1090, -545.0f, 545.0f, 1.0f}, // mg_elevator_stone_wall_loop 1@1.00,1.00,-45,1080
    {0, 0, 742, 1025, 167, -1623.6695f, 258.3216f, 3.1696f}, // bg_mount_mountains_far_loop
    {43, 0, 510, 1035, 466, -517.5f, 231.5f, 1.0f}, // fg_grassy_ruins_2
    {21, 891, 0, 273, 737, -136.5f, 368.0f, 1.0f}, // mg_single_platform_1
    {31, 984, 0, 982, 982, -545.0f, 437.0f, 1.0f}, // mg_elevator_stone_wall_loop 1@1.00,1.00,-45,216
    {55, 715, 1575, 369, 291, -184.5f, 145.5f, 1.0f}, // mg_castle_ground_left_edge
    {6, 0, 0, 2048, 335, -1701.3173f, 277.0f, 1.6619f}, // bg_ruins_forest_loop_near
    {10, 0, 1206, 498, 589, -249.0f, 293.5f, 1.0f}, // fg_round_rocks
    {26, 1479, 921, 333, 568, -166.5f, 283.0f, 1.0f}, // bg_ruins_tree_4
    {32, 473, 1201, 541, 371, -270.5f, 185.5f, 1.0f}, // fg_statue_broken_plate
    {49, 1412, 0, 329, 753, -164.5f, 376.0f, 1.0f}, // fg_castle_knight_2
    {8, 1678, 1226, 357, 564, -357.0f, 562.5f, 2.0f}, // fg-tree_closest_05
    {18, 0, 1457, 1247, 206, -623.5f, 101.5f, 1.0f}, // fg_castle_wall_loop
    {21, 604, 0, 285, 747, -143.5f, 373.5f, 1.0f}, // mg_single_platform_2
    {27, 0, 0, 1250, 1246, -626.0f, 625.0f, 1.0f}, // mg_elevator_ramp_back_stones_loop
    {7, 0, 782, 270, 777, -137.0f, 387.0f, 1.0f}, // mg_single_platform_5
    {4, 1653, 1150, 373, 747, -186.5f, 373.0f, 1.0f}, // fg_tree_2
    {44, 0, 1544, 359, 473, -179.5f, 235.0f, 1.0f}, // bg_ruins_mossy_wall_short
    {0, 0, 243, 1026, 497, -1055.0567f, 509.5655f, 2.0566f}, // sky_ruins_pink
    {6, 0, 337, 1080, 338, -539.5f, 168.5f, 1.0f}, // fg_grassy_ruins_1
    {48, 1066, 1588, 212, 77, -108.0f, 36.5f, 1.0f}, // lv1-1_mg_log-grass_0001
    {25, 1482, 0, 300, 1089, -149.0f, 543.5f, 1.0f}, // mg_elevator_front_pillar
    {21, 789, 1495, 568, 519, -284.5f, 259.0f, 1.0f}, // bg_arch_ruin
    {55, 715, 1868, 133, 152, -66.5f, 76.0f, 1.0f}, // level_world_1_exit_sign
    {0, 1128, 1370, 297, 570, -148.5f, 284.5f, 1.0f}, // bg_ruins_tree_3
    {27, 0, 1248, 934, 616, -467.0f, 308.0f, 1.0f}, // mg_elevator_stone_wall_loop 1
    {55, 1539, 599, 396, 149, -204.0f, 50.0f, 1.0f}, // mg_castle_entrance_back_2@1.04,0.43,-19
    {41, 700, 759, 676, 394, -338.5f, 193.5129f, 1.0f}, // mg_castle_thick_red_fabric_thick_1
    {43, 0, 0, 1198, 508, -599.0f, 252.5f, 1.0f}, // bg_ruins_double_arch
    {0, 1028, 243, 933, 473, -932.5f, 472.5f, 2.0f}, // sky_mauve_top_section
    {49, 998, 0, 412, 799, -206.0f, 399.5f, 1.0f}, // fg_statue_atlas
    {26, 1479, 0, 297, 593, -297.0f, 591.5f, 2.0f}, // fg-tree_closest_02
    {43, 1157, 1632, 606, 279, -305.0f, 148.5f, 1.0f}, // mg_arch_topper
    {49, 1743, 427, 295, 311, -147.5f, 154.0f, 1.0f}, // bg_ruins_sinbad_chair
    {19, 0, 1267, 494, 586, -246.5f, 292.5f, 1.0f}, // bg_ruins_round_rocks
    {26, 0, 1252, 1206, 603, -603.0f, 301.5f, 1.0f}, // mg_mossy_ground_start
    {21, 329, 0, 273, 772, -136.5f, 386.0f, 1.0f}, // mg_single_platform_4
    {21, 1658, 1466, 332, 564, -331.5f, 563.0f, 2.0f}, // fg-tree_closest_04
    {49, 1101, 801, 260, 407, -130.0f, 203.5f, 1.0f}, // mg_castle_stone_window_1
    {48, 0, 328, 1694, 207, -847.0f, 103.5f, 1.0f}, // mg_castle_rubble_start
    {21, 1577, 0, 439, 711, -219.5f, 354.5f, 1.0f}, // mg_single_platform_medium_3
    {48, 1066, 985, 869, 601, -435.0f, 300.5f, 1.0f}, // mg_castle_thick_red_fabric_start
    {7, 0, 586, 1023, 194, -1419.5f, 268.5f, 2.7752f}, // fg_white_clouds_loop
    {18, 0, 1665, 981, 327, -980.5f, 327.0f, 1.999f}, // mg_castle_mist_loop_2
    {55, 0, 783, 1240, 683, -610.0f, 341.5f, 1.0f}, // mg_castle_end_ruins
    {25, 0, 1158, 1362, 660, -681.0f, 328.5f, 1.0f}, // mg_elevator_platform
    {25, 1482, 1091, 410, 709, -204.0f, 354.0f, 1.0f}, // fg_tree_4
    {26, 1208, 1252, 269, 607, -268.5f, 605.5f, 2.0f}, // fg-tree_closest_01
    {44, 1182, 1506, 179, 541, -88.5f, 270.5f, 1.0f}, // bg_statue_chalice_statue
    {55, 1242, 783, 722, 306, -361.0f, 152.5f, 1.0f}, // bg_ruins_grassy_2
    {18, 983, 1665, 969, 319, -969.0f, 319.0f, 2.0f}, // mg_castle_mist_loop_1
    {46, 1075, 672, 372, 357, -186.0f, 178.5f, 1.0f}, // bg_statue_power_plate
    {7, 0, 380, 1024, 131, -1404.5f, 179.0f, 2.7433f}, // fg_dark_clouds_2_loop
    {48, 1066, 537, 964, 446, 0.0f, 0.0f, 1.0f}, // patch_0
    {49, 1815, 740, 189, 187, 0.0f, -3.0f, 1.0f}, // patch_1
    {49, 1790, 1755, 175, 289, 0.0f, 0.0f, 1.0f}, // patch_2
    {49, 304, 801, 526, 364, 0.0f, -90.0f, 1.0f}, // patch_3
    {49, 1790, 1314, 248, 439, 0.0f, 0.0f, 1.0f}, // patch_4
    {48, 1891, 1875, 87, 167, 0.0f, -36.0f, 1.0f}, // patch_5
    {48, 1589, 1588, 300, 450, 0.0f, -1.0f, 1.0f}, // patch_6
    {48, 0, 1918, 195, 127, 0.0f, 0.0f, 1.0f}, // patch_7
    {48, 1696, 328, 189, 190, 0.0f, 0.0f, 1.0f}, // patch_8
    {50, 0, 0, 356, 390, 0.0f, 0.0f, 1.0f}, // patch_9
    {34, 1786, 441, 247, 439, 0.0f, 0.0f, 1.0f}, // patch_10
    {40, 1117, 1789, 213, 204, 0.0f, -11.0f, 1.0f}, // patch_11
    {41, 1186, 1422, 526, 364, 0.0f, -90.0f, 1.0f}, // patch_12
    {34, 1022, 1961, 87, 87, 0.0f, -116.0f, 1.0f}, // patch_13
    {40, 1068, 829, 173, 113, 0.0f, 0.0f, 1.0f}, // patch_14
    {33, 1808, 913, 174, 289, 0.0f, 0.0f, 1.0f}, // patch_15
    {33, 724, 1652, 356, 390, 0.0f, 0.0f, 1.0f}, // patch_16
    {40, 1332, 1789, 195, 127, 0.0f, 0.0f, 1.0f}, // patch_17
    {34, 1786, 0, 248, 439, 0.0f, 0.0f, 1.0f}, // patch_18
    {40, 1332, 1918, 195, 127, 0.0f, 0.0f, 1.0f}, // patch_19
    {33, 1808, 1204, 174, 289, 0.0f, 0.0f, 1.0f}, // patch_20
    {42, 522, 653, 300, 353, 0.0f, -98.0f, 1.0f}, // patch_21
    {40, 1068, 637, 189, 190, 0.0f, 0.0f, 1.0f}, // patch_22
    {33, 1808, 1730, 95, 223, 0.0f, 0.0f, 1.0f}, // patch_23
    {34, 0, 1856, 526, 172, 0.0f, -282.0f, 1.0f}, // patch_24
    {34, 1763, 1510, 247, 439, 0.0f, 0.0f, 1.0f}, // patch_25
    {39, 1562, 1661, 356, 372, 0.0f, -18.0f, 1.0f}, // patch_26
    {55, 1843, 0, 174, 289, 0.0f, 0.0f, 1.0f}, // patch_27
    {55, 1843, 441, 185, 121, 0.0f, 0.0f, 1.0f}, // patch_28
    {55, 1843, 291, 189, 148, 0.0f, -42.0f, 1.0f}, // patch_29
    {55, 465, 1575, 248, 439, 0.0f, 0.0f, 1.0f}, // patch_30
    {55, 0, 0, 1537, 781, 0.0f, 0.0f, 1.0f}, // patch_31
    {22, 701, 0, 181, 526, -66.9571f, 330.9261f, 1.0f}, // lv3-2_goat_axeman_rope_hold_0001
    {22, 884, 0, 179, 524, -66.9733f, 328.8929f, 1.0f}, // lv3-2_goat_axeman_rope_hold_0002
    {22, 1023, 1412, 184, 528, -67.9733f, 332.9261f, 1.0f}, // lv3-2_goat_axeman_rope_hold_0003
    {22, 1209, 1412, 188, 527, -67.9733f, 331.9261f, 1.0f}, // lv3-2_goat_axeman_rope_hold_0004
    {22, 830, 1412, 191, 528, -67.9571f, 332.9261f, 1.0f}, // lv3-2_goat_axeman_rope_hold_0005
    {23, 1182, 758, 261, 258, -107.9612f, 120.8768f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0005
    {23, 1028, 501, 262, 255, -103.9733f, 125.8767f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0006
    {23, 979, 1337, 261, 246, -101.9239f, 122.8768f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0007
    {23, 202, 1114, 265, 284, -116.9239f, 106.9261f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0008
    {23, 300, 863, 280, 226, -130.9571f, 39.8768f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0009
    {23, 442, 1400, 277, 213, -126.9239f, 26.9261f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0010
    {23, 744, 0, 266, 234, -122.9733f, 47.8768f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0011
    {23, 493, 548, 271, 240, -129.9239f, 53.8768f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0012
    {23, 1634, 762, 258, 239, -118.9733f, 54.9261f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0013
    {23, 1618, 1523, 257, 245, -117.9571f, 58.9261f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0014
    {24, 0, 259, 256, 248, -118.9733f, 63.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesdown_0001
    {24, 702, 734, 251, 242, -116.9733f, 61.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesdown_0002
    {24, 257, 1538, 255, 241, -118.9733f, 60.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesdown_0003
    {24, 257, 1781, 255, 234, -121.9239f, 52.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesdown_0004
    {24, 955, 734, 246, 242, -116.9733f, 61.0268f, 1.0f}, // lv3-2_goat_axeman_idle_eyesdown_0005
    {24, 948, 1228, 245, 244, -118.9733f, 63.0268f, 1.0f}, // lv3-2_goat_axeman_idle_eyesdown_0006
    {24, 945, 1480, 239, 246, -118.9239f, 66.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesdown_0007
    {24, 0, 1796, 255, 245, -118.9239f, 63.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesforward_0001
    {24, 444, 1261, 252, 243, -116.9732f, 61.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesforward_0002
    {24, 382, 501, 254, 242, -118.9239f, 60.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesforward_0003
    {24, 514, 249, 254, 233, -121.9239f, 52.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesforward_0004
    {24, 1195, 1225, 245, 242, -116.9733f, 61.0267f, 1.0f}, // lv3-2_goat_axeman_idle_eyesforward_0005
    {24, 1078, 978, 244, 245, -118.9733f, 63.0268f, 1.0f}, // lv3-2_goat_axeman_idle_eyesforward_0006
    {24, 514, 1758, 241, 247, -119.9523f, 66.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesforward_0007
    {24, 191, 766, 254, 245, -118.9239f, 63.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesup_0001
    {24, 635, 989, 251, 243, -116.9239f, 61.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesup_0002
    {22, 1791, 495, 255, 242, -118.9239f, 60.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesup_0003
    {24, 770, 249, 251, 233, -119.9239f, 52.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesup_0004
    {24, 1191, 1719, 244, 242, -116.9733f, 61.0268f, 1.0f}, // lv3-2_goat_axeman_idle_eyesup_0005
    {24, 946, 1728, 243, 245, -118.9733f, 63.0267f, 1.0f}, // lv3-2_goat_axeman_idle_eyesup_0006
    {24, 704, 1480, 239, 247, -117.9523f, 66.0761f, 1.0f}, // lv3-2_goat_axeman_idle_eyesup_0007
    {23, 0, 606, 300, 255, -119.9239f, 75.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0001
    {22, 1697, 248, 313, 245, -117.9239f, 64.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0002
    {20, 975, 1760, 322, 239, -119.9239f, 57.0659f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0003
    {20, 1299, 1760, 322, 238, -118.9571f, 57.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0004
    {23, 190, 0, 298, 250, -118.9239f, 66.0363f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0005
    {23, 1392, 0, 259, 253, -119.9637f, 71.0429f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0006
    {23, 0, 1408, 198, 291, -118.9239f, 110.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0007
    {23, 918, 812, 262, 260, -187.9487f, 78.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0008
    {23, 1359, 1543, 257, 246, -182.9571f, 66.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0009
    {24, 1442, 1204, 226, 226, -149.9733f, 44.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0010
    {24, 1783, 693, 198, 210, -122.9239f, 29.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0011
    {24, 1730, 471, 202, 220, -132.9239f, 40.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0012
    {24, 1539, 486, 189, 230, -122.9733f, 50.0335f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0013
    {24, 1351, 487, 186, 238, -117.9239f, 55.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0014
    {24, 757, 1729, 187, 247, -115.9418f, 65.0513f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0015
    {23, 1813, 1263, 190, 257, -117.9487f, 74.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0016
    {24, 0, 509, 189, 256, -118.9239f, 73.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0017
    {23, 1623, 1003, 189, 258, -118.9239f, 75.0564f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0018
    {23, 1653, 0, 189, 259, -118.9239f, 77.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0019
    {23, 1810, 1770, 188, 257, -116.9239f, 76.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0020
    {23, 1240, 1018, 189, 261, -118.9239f, 78.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0021
    {23, 1292, 263, 188, 260, -117.9853f, 80.0268f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0022
    {23, 582, 790, 187, 266, -116.9239f, 84.0129f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0023
    {23, 597, 1615, 189, 273, -117.9459f, 91.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0024
    {23, 302, 554, 189, 280, -118.9733f, 98.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0025
    {23, 0, 0, 188, 301, -116.9981f, 120.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0026
    {22, 1284, 340, 191, 337, -118.9239f, 156.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0027
    {22, 1399, 1654, 301, 256, -119.9733f, 74.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0001
    {22, 1697, 0, 314, 246, -117.9732f, 63.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0002
    {20, 1623, 1760, 321, 238, -117.9571f, 56.0659f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0003
    {20, 0, 1762, 323, 239, -118.9239f, 56.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0004
    {23, 189, 303, 299, 249, -118.9733f, 65.0363f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0005
    {23, 1482, 261, 258, 254, -117.9733f, 70.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0006
    {23, 0, 1114, 200, 292, -119.9732f, 109.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0007
    {23, 979, 1074, 259, 261, -183.9487f, 79.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0008
    {24, 190, 0, 256, 247, -182.9732f, 65.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0009
    {24, 1651, 244, 227, 225, -149.9733f, 43.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0010
    {24, 1743, 941, 197, 211, -122.9571f, 28.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0011
    {24, 1580, 718, 201, 221, -130.9733f, 39.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0012
    {24, 1324, 969, 190, 233, -122.9733f, 51.0335f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0013
    {23, 1434, 1280, 187, 239, -117.9571f, 56.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0014
    {24, 888, 978, 188, 248, -115.9637f, 66.0513f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0015
    {24, 0, 767, 189, 256, -115.9571f, 73.0429f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0016
    {24, 191, 509, 189, 255, -117.9733f, 72.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0017
    {24, 0, 0, 188, 257, -116.9732f, 74.0564f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0018
    {23, 1844, 0, 188, 259, -118.9732f, 76.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0019
    {23, 1814, 1003, 189, 258, -116.9733f, 75.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0020
    {23, 1242, 1281, 190, 260, -118.9571f, 77.0429f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0021
    {23, 1168, 1585, 189, 261, -117.9891f, 79.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0022
    {23, 788, 1592, 188, 265, -116.9239f, 83.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0023
    {23, 490, 274, 189, 272, -116.9436f, 90.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0024
    {23, 407, 1698, 188, 279, -116.9637f, 97.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0025
    {22, 1399, 741, 189, 303, -116.9733f, 120.0513f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0026
    {21, 578, 1608, 192, 338, -118.9487f, 155.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0027
    {22, 1638, 1353, 301, 254, -119.9733f, 74.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0001
    {22, 1477, 495, 312, 244, -115.9733f, 63.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0002
    {20, 650, 1761, 323, 237, -119.9733f, 56.0659f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0003
    {20, 325, 1762, 323, 239, -118.9637f, 58.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0004
    {23, 0, 863, 298, 249, -118.9733f, 65.0363f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0005
    {23, 1742, 261, 258, 252, -117.9733f, 70.0429f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0006
    {23, 0, 1701, 200, 290, -119.9239f, 109.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0007
    {23, 1129, 0, 261, 261, -185.9733f, 79.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0008
    {23, 1742, 515, 258, 245, -182.9732f, 65.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0009
    {24, 1516, 960, 225, 225, -149.9733f, 43.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0010
    {24, 1670, 1187, 199, 211, -122.9732f, 30.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0011
    {24, 1656, 1432, 203, 219, -132.9239f, 39.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0012
    {24, 1390, 727, 188, 231, -122.9733f, 51.0335f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0013
    {24, 1203, 728, 185, 239, -117.9733f, 56.0268f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0014
    {24, 514, 1506, 188, 250, -115.9733f, 68.0513f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0015
    {24, 0, 1025, 189, 256, -117.9733f, 73.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0016
    {24, 191, 1013, 187, 254, -117.9733f, 72.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0017
    {23, 1618, 1770, 190, 257, -118.9733f, 74.0564f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0018
    {23, 1623, 1263, 188, 258, -118.9733f, 76.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0019
    {24, 0, 1283, 185, 256, -114.9733f, 75.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0020
    {23, 1431, 1018, 190, 260, -118.9571f, 77.0268f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0021
    {23, 1445, 525, 187, 259, -117.9777f, 79.0268f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0022
    {23, 978, 1592, 188, 265, -116.9733f, 83.0129f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0023
    {23, 681, 274, 190, 270, -117.9733f, 90.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0024
    {23, 469, 1091, 189, 277, -117.9733f, 97.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0025
    {23, 0, 303, 187, 301, -114.9733f, 120.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0026
    {22, 1503, 0, 192, 336, -118.9732f, 155.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0027
    {21, 386, 1608, 190, 373, -117.9239f, 192.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0028
    {22, 1065, 342, 217, 339, -116.9239f, 158.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0029
    {22, 1702, 1609, 236, 301, -121.8506f, 121.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0030
    {23, 771, 546, 255, 264, -117.9733f, 83.0268f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0031
    {24, 258, 249, 254, 250, -116.9239f, 69.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0032
    {24, 704, 0, 253, 247, -118.9523f, 67.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesdown_0033
    {21, 0, 1608, 191, 374, -117.9733f, 191.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0028
    {22, 1065, 0, 216, 340, -114.9571f, 157.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0029
    {22, 1399, 1046, 237, 302, -121.9571f, 120.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0030
    {23, 660, 1058, 256, 265, -117.9732f, 82.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0031
    {24, 0, 1541, 255, 253, -116.9571f, 70.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0032
    {24, 638, 484, 252, 248, -118.9239f, 66.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesforward_0033
    {21, 193, 1608, 191, 374, -117.9733f, 191.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0028
    {22, 1283, 0, 218, 338, -116.9732f, 157.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0029
    {22, 1399, 1350, 237, 302, -121.9487f, 120.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0030
    {23, 873, 236, 254, 263, -117.9733f, 82.0267f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0031
    {24, 187, 1283, 255, 253, -116.9733f, 70.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0032
    {24, 380, 1013, 253, 246, -117.9733f, 66.0761f, 1.0f}, // lv3-2_goat_axeman_attack_eyesup_0033
    {24, 448, 0, 254, 247, -119.9733f, 65.0761f, 1.0f}, // lv3-2_goat_axeman_turn_0001
    {24, 892, 484, 250, 248, -115.9733f, 66.0761f, 1.0f}, // lv3-2_goat_axeman_turn_0002
    {24, 698, 1234, 248, 244, -116.9239f, 63.0761f, 1.0f}, // lv3-2_goat_axeman_turn_0003
    {24, 1657, 0, 242, 242, -113.9239f, 62.0267f, 1.0f}, // lv3-2_goat_axeman_turn_0004
    {24, 1203, 245, 237, 240, -127.9733f, 58.0761f, 1.0f}, // lv3-2_goat_axeman_turn_0005
    {24, 1144, 487, 205, 239, -128.9239f, 59.0761f, 1.0f}, // lv3-2_goat_axeman_turn_0006
    {24, 1442, 243, 207, 241, -134.9239f, 61.0761f, 1.0f}, // lv3-2_goat_axeman_turn_0007
    {24, 1433, 1469, 221, 243, -160.9733f, 63.0761f, 1.0f}, // lv3-2_goat_axeman_turn_0008
    {24, 1324, 0, 220, 241, -164.9733f, 61.0761f, 1.0f}, // lv3-2_goat_axeman_turn_0009
    {24, 1437, 1714, 218, 243, -162.9733f, 62.0761f, 1.0f}, // lv3-2_goat_axeman_turn_0010
    {24, 1186, 1474, 245, 243, -196.9732f, 63.0267f, 1.0f}, // lv3-2_goat_axeman_turn_0011
    {24, 959, 0, 250, 243, -199.9239f, 63.0761f, 1.0f}, // lv3-2_goat_axeman_turn_0012
    {24, 447, 745, 253, 242, -204.9487f, 62.0267f, 1.0f}, // lv3-2_goat_axeman_turn_0013
    {23, 1359, 1791, 257, 246, -209.9733f, 64.0761f, 1.0f}, // lv3-2_goat_axeman_turn_0014
    {23, 202, 1698, 203, 281, -71.9637f, 158.8768f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0001
    {23, 200, 1408, 240, 288, -100.9487f, 146.8768f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0002
    {23, 490, 0, 252, 272, -103.9239f, 116.9013f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0003
    {23, 721, 1325, 256, 265, -104.9733f, 118.8767f, 1.0f}, // lv3-2_goat_axeman_rope_jump_0004
    {21, 1071, 739, 75, 539, -100.9732f, 333.9097f, 1.0f}, // lv3-2_goat_axeman_rope_0008
    {21, 1992, 1257, 48, 541, -75.9487f, 332.9013f, 1.0f}, // lv3-2_goat_axeman_rope_0009
    {20, 2016, 0, 32, 544, -53.9239f, 334.9097f, 1.0f}, // lv3-2_goat_axeman_rope_0010
    {22, 446, 1429, 54, 537, -46.9239f, 333.8867f, 1.0f}, // lv3-2_goat_axeman_rope_0011
    {22, 554, 1429, 46, 536, -46.9733f, 332.8929f, 1.0f}, // lv3-2_goat_axeman_rope_0012
    {22, 408, 1436, 36, 538, -43.9239f, 332.9261f, 1.0f}, // lv3-2_goat_axeman_rope_0013
    {20, 2016, 546, 32, 538, -45.9239f, 332.8768f, 1.0f}, // lv3-2_goat_axeman_rope_0014
    {22, 647, 1429, 35, 531, -45.9239f, 336.8768f, 1.0f}, // lv3-2_goat_axeman_rope_0001
    {22, 684, 1429, 39, 530, -54.9239f, 334.8768f, 1.0f}, // lv3-2_goat_axeman_rope_0002
    {22, 602, 1429, 43, 533, -66.9239f, 332.9064f, 1.0f}, // lv3-2_goat_axeman_rope_0003
    {22, 502, 1429, 50, 537, -76.9239f, 334.8929f, 1.0f}, // lv3-2_goat_axeman_rope_0004
    {21, 1992, 713, 54, 542, -79.9733f, 336.9013f, 1.0f}, // lv3-2_goat_axeman_rope_0005
    {21, 1880, 713, 74, 539, -98.9436f, 333.9041f, 1.0f}, // lv3-2_goat_axeman_rope_0006
    {22, 725, 1412, 103, 529, -125.9239f, 333.8768f, 1.0f}, // lv3-2_goat_axeman_rope_0007
    {21, 641, 749, 115, 105, -56.4571f, 50.5268f, 1.0f}, // lv3-2_goat_axeman_spinning_axe_0001
    {22, 1694, 1912, 111, 106, -53.4239f, 53.5761f, 1.0f}, // lv3-2_goat_axeman_spinning_axe_0002
    {20, 1946, 1760, 101, 104, -51.4733f, 53.5761f, 1.0f}, // lv3-2_goat_axeman_spinning_axe_0003
    {47, 336, 1601, 100, 143, -47.0039f, 132.2268f, 1.0f}, // lv3-2_satyr_jump_0001
    {47, 499, 720, 118, 137, -58.0532f, 123.2761f, 1.0f}, // lv3-2_satyr_jump_0002
    {47, 352, 1283, 121, 129, -59.0532f, 115.2268f, 1.0f}, // lv3-2_satyr_jump_0003
    {43, 1765, 1606, 135, 424, -59.0532f, 109.2761f, 1.0f}, // lv3-2_satyr_jump_0004
    {47, 532, 513, 123, 133, -52.0532f, 111.2761f, 1.0f}, // lv3-2_satyr_jump_0005
    {47, 394, 940, 118, 138, -42.0532f, 129.2761f, 1.0f}, // lv3-2_satyr_jump_0006
    {43, 1630, 1913, 130, 133, -48.0532f, 123.2429f, 1.0f}, // lv3-2_satyr_jump_0007
    {47, 352, 1154, 140, 127, -49.0532f, 120.2268f, 1.0f}, // lv3-2_satyr_jump_0008
    {47, 240, 1798, 143, 124, -44.0532f, 122.2761f, 1.0f}, // lv3-2_satyr_jump_0009
    {47, 579, 0, 144, 140, -50.0532f, 131.2268f, 1.0f}, // lv3-2_satyr_jump_0010
    {47, 129, 1035, 146, 182, -82.1639f, 167.9868f, 1.0f}, // lv3-2_satyr_jump_0011
    {47, 356, 785, 141, 153, -73.1971f, 140.0029f, 1.0f}, // lv3-2_satyr_jump_0012
    {46, 329, 1910, 146, 132, -74.1836f, 120.0361f, 1.0f}, // lv3-2_satyr_jump_0013
    {43, 1480, 1913, 148, 123, -76.1639f, 109.9868f, 1.0f}, // lv3-2_satyr_jump_0014
    {43, 1140, 1913, 171, 132, -85.2037f, 120.0361f, 1.0f}, // lv3-2_satyr_jump_0015
    {46, 0, 1879, 170, 140, -84.2132f, 127.0361f, 1.0f}, // lv3-2_satyr_jump_0016
    {46, 172, 1879, 155, 166, -74.2132f, 153.9868f, 1.0f}, // lv3-2_satyr_jump_0017
    {47, 227, 1417, 127, 182, -65.2132f, 170.0029f, 1.0f}, // lv3-2_satyr_jump_0018
    {47, 121, 1230, 116, 185, -63.2132f, 173.0361f, 1.0f}, // lv3-2_satyr_jump_0019
    {47, 113, 1618, 111, 187, -62.1887f, 175.0361f, 1.0f}, // lv3-2_satyr_skip_0007
    {47, 0, 1808, 100, 188, -53.1639f, 173.9868f, 1.0f}, // lv3-2_satyr_skip_0008
    {45, 1475, 715, 88, 191, -46.1971f, 177.0361f, 1.0f}, // lv3-2_satyr_skip_0009
    {46, 1946, 1727, 92, 191, -55.2132f, 178.0361f, 1.0f}, // lv3-2_satyr_skip_0010
    {43, 1037, 752, 109, 203, -66.2132f, 191.0361f, 1.0f}, // lv3-2_satyr_skip_0011
    {46, 1444, 1607, 140, 212, -80.1971f, 201.9868f, 1.0f}, // lv3-2_satyr_skip_0012
    {46, 925, 673, 146, 217, -84.1639f, 210.0361f, 1.0f}, // lv3-2_satyr_skip_0013
    {46, 1121, 1604, 154, 217, -87.1971f, 208.9868f, 1.0f}, // lv3-2_satyr_skip_0014
    {46, 1283, 1821, 154, 214, -87.1639f, 204.9868f, 1.0f}, // lv3-2_satyr_skip_0015
    {46, 1439, 1821, 150, 213, -82.1971f, 201.0361f, 1.0f}, // lv3-2_satyr_skip_0016
    {47, 0, 625, 140, 205, -76.2132f, 191.0361f, 1.0f}, // lv3-2_satyr_skip_0017
    {46, 1829, 1306, 135, 210, -75.1971f, 187.0361f, 1.0f}, // lv3-2_satyr_skip_0018
    {45, 1930, 1823, 108, 194, -61.1887f, 183.0361f, 1.0f}, // lv3-2_satyr_skip_0019
    {45, 1930, 1426, 100, 198, -53.1887f, 186.0361f, 1.0f}, // lv3-2_satyr_skip_0020
    {45, 1930, 1626, 97, 195, -46.2132f, 187.0361f, 1.0f}, // lv3-2_satyr_skip_0021
    {45, 671, 1669, 99, 202, -50.1971f, 193.0029f, 1.0f}, // lv3-2_satyr_skip_0022
    {47, 0, 209, 135, 206, -68.2132f, 198.0361f, 1.0f}, // lv3-2_satyr_skip_0023
    {46, 1677, 1306, 150, 213, -81.1639f, 205.0361f, 1.0f}, // lv3-2_satyr_skip_0024
    {46, 1121, 1823, 160, 216, -87.2132f, 209.0361f, 1.0f}, // lv3-2_satyr_skip_0001
    {46, 1277, 1604, 165, 215, -89.2133f, 206.9868f, 1.0f}, // lv3-2_satyr_skip_0002
    {46, 1783, 1819, 161, 210, -86.1639f, 201.0361f, 1.0f}, // lv3-2_satyr_skip_0003
    {47, 137, 208, 156, 202, -85.2133f, 192.0029f, 1.0f}, // lv3-2_satyr_skip_0004
    {47, 295, 204, 137, 197, -75.2132f, 186.0361f, 1.0f}, // lv3-2_satyr_skip_0005
    {47, 0, 1035, 127, 193, -69.2132f, 183.0361f, 1.0f}, // lv3-2_satyr_skip_0006
    {47, 261, 412, 129, 198, -63.1887f, 183.0361f, 1.0f}, // lv3-2_satyr_turn_0001
    {47, 121, 417, 138, 205, -63.1803f, 180.0029f, 1.0f}, // lv3-2_satyr_turn_0002
    {43, 1902, 1840, 86, 208, -38.1639f, 187.0361f, 1.0f}, // lv3-2_satyr_turn_0003
    {45, 671, 1464, 92, 203, -32.1971f, 188.0361f, 1.0f}, // lv3-2_satyr_turn_0004
    {53, 142, 1055, 175, 169, -97.4239f, 153.2061f, 1.0f}, // lv3-1_mudman_small_idle_0001
    {53, 881, 1156, 172, 168, -100.4239f, 154.1729f, 1.0f}, // lv3-1_mudman_small_idle_0002
    {53, 1125, 1138, 172, 169, -99.4239f, 154.1663f, 1.0f}, // lv3-1_mudman_small_idle_0003
    {53, 1712, 840, 173, 169, -99.4239f, 153.2061f, 1.0f}, // lv3-1_mudman_small_idle_0004
    {53, 1184, 802, 178, 168, -101.4239f, 153.2061f, 1.0f}, // lv3-1_mudman_small_idle_0005
    {53, 1807, 512, 180, 165, -102.4239f, 148.2061f, 1.0f}, // lv3-1_mudman_small_idle_0006
    {53, 1055, 1309, 170, 161, -97.4239f, 145.1567f, 1.0f}, // lv3-1_mudman_small_idle_0007
    {53, 1471, 1351, 169, 158, -96.4637f, 143.2061f, 1.0f}, // lv3-1_mudman_small_idle_0008
    {53, 1792, 1599, 164, 155, -90.4239f, 139.2061f, 1.0f}, // lv3-1_mudman_small_idle_0009
    {53, 1120, 1788, 162, 151, -88.4733f, 139.2061f, 1.0f}, // lv3-1_mudman_small_idle_0010
    {53, 1120, 1629, 162, 157, -84.4239f, 142.2061f, 1.0f}, // lv3-1_mudman_small_idle_0011
    {53, 467, 1775, 163, 156, -81.4733f, 143.1568f, 1.0f}, // lv3-1_mudman_small_idle_0012
    {53, 1609, 1843, 155, 159, -73.4239f, 145.1568f, 1.0f}, // lv3-1_mudman_small_idle_0013
    {53, 1284, 1756, 160, 161, -69.4239f, 149.2061f, 1.0f}, // lv3-1_mudman_small_idle_0014
    {53, 0, 1775, 150, 164, -61.4436f, 150.1663f, 1.0f}, // lv3-1_mudman_small_idle_0015
    {53, 1642, 1510, 148, 168, -58.4239f, 153.1568f, 1.0f}, // lv3-1_mudman_small_idle_0016
    {53, 1887, 840, 158, 171, -65.4733f, 157.1567f, 1.0f}, // lv3-1_mudman_small_idle_0017
    {53, 806, 1489, 158, 166, -68.4239f, 155.1568f, 1.0f}, // lv3-1_mudman_small_idle_0018
    {53, 1227, 1460, 156, 167, -68.4239f, 154.1729f, 1.0f}, // lv3-1_mudman_small_idle_0019
    {53, 796, 1756, 158, 162, -70.4975f, 153.1567f, 1.0f}, // lv3-1_mudman_small_idle_0020
    {53, 1766, 1756, 150, 159, -69.4571f, 152.2061f, 1.0f}, // lv3-1_mudman_small_idle_0021
    {54, 0, 160, 151, 157, -69.4239f, 150.2061f, 1.0f}, // lv3-1_mudman_small_idle_0022
    {54, 134, 0, 143, 155, -63.4239f, 149.1568f, 1.0f}, // lv3-1_mudman_small_idle_0023
    {54, 0, 319, 142, 154, -61.4239f, 145.2061f, 1.0f}, // lv3-1_mudman_small_idle_0024
    {54, 0, 786, 144, 152, -58.4733f, 143.2061f, 1.0f}, // lv3-1_mudman_small_idle_0025
    {54, 0, 475, 141, 154, -54.4403f, 145.1568f, 1.0f}, // lv3-1_mudman_small_idle_0026
    {53, 1918, 1756, 130, 154, -58.4239f, 146.2061f, 1.0f}, // lv3-1_mudman_small_idle_0027
    {54, 0, 631, 124, 153, -59.4733f, 146.2061f, 1.0f}, // lv3-1_mudman_small_idle_0028
    {54, 0, 0, 132, 158, -65.4239f, 148.2061f, 1.0f}, // lv3-1_mudman_small_idle_0029
    {53, 1609, 1680, 139, 161, -73.4715f, 151.2061f, 1.0f}, // lv3-1_mudman_small_idle_0030
    {53, 152, 1775, 150, 164, -80.4239f, 152.1729f, 1.0f}, // lv3-1_mudman_small_idle_0031
    {53, 0, 1399, 164, 167, -91.4436f, 153.1567f, 1.0f}, // lv3-1_mudman_small_idle_0032
    {53, 1707, 1180, 172, 162, -95.4733f, 145.1568f, 1.0f}, // lv3-2_mudman_small_intro_0021
    {53, 460, 1454, 167, 158, -92.4239f, 140.1568f, 1.0f}, // lv3-2_mudman_small_intro_0020
    {53, 1841, 1357, 168, 154, -92.4239f, 136.2061f, 1.0f}, // lv3-2_mudman_small_intro_0019
    {53, 1385, 1511, 165, 150, -92.4239f, 130.2061f, 1.0f}, // lv3-2_mudman_small_intro_0018
    {53, 1446, 1663, 161, 142, -84.4571f, 122.2061f, 1.0f}, // lv3-2_mudman_small_intro_0017
    {53, 1766, 1917, 149, 131, -75.4733f, 111.2061f, 1.0f}, // lv3-2_mudman_small_intro_0016
    {53, 966, 1629, 152, 112, -72.4487f, 92.1567f, 1.0f}, // lv3-2_mudman_small_intro_0015
    {53, 1446, 1807, 161, 92, -78.4239f, 69.1729f, 1.0f}, // lv3-2_mudman_small_intro_0013
    {52, 219, 1975, 171, 70, -83.4239f, 45.1568f, 1.0f}, // lv3-2_mudman_small_intro_0010
    {52, 913, 1917, 196, 55, -99.4239f, 27.1567f, 1.0f}, // lv3-2_mudman_small_intro_0008
    {52, 913, 1980, 213, 54, -106.4239f, 24.169f, 1.0f}, // lv3-2_mudman_small_intro_0007
    {51, 1818, 1963, 229, 55, -114.4239f, 22.1567f, 1.0f}, // lv3-2_mudman_small_intro_0006
    {51, 1187, 1973, 231, 53, -116.4239f, 18.1567f, 1.0f}, // lv3-2_mudman_small_intro_0005
    {51, 948, 1973, 237, 57, -120.4239f, 18.2061f, 1.0f}, // lv3-2_mudman_small_intro_0004
    {51, 638, 1859, 241, 54, -120.4239f, 14.2061f, 1.0f}, // lv3-2_mudman_small_intro_0003
    {51, 1420, 1972, 231, 53, -119.4239f, 13.2061f, 1.0f}, // lv3-2_mudman_small_intro_0002
    {51, 325, 1999, 216, 45, -103.4239f, 10.2061f, 1.0f}, // lv3-2_mudman_small_intro_0001
    {52, 1865, 1954, 183, 62, -90.4239f, 36.1568f, 1.0f}, // lv3-2_mudman_small_intro_0009
    {52, 1392, 1958, 172, 79, -85.4239f, 55.2061f, 1.0f}, // lv3-2_mudman_small_intro_0011
    {53, 1792, 1513, 165, 84, -81.4239f, 61.1568f, 1.0f}, // lv3-2_mudman_small_intro_0012
    {53, 423, 564, 188, 103, -107.4239f, 81.2061f, 1.0f}, // lv3-2_mudman_small_intro_0014
    {51, 1040, 1500, 298, 288, -168.9733f, 263.3767f, 1.0f}, // lv3-1_mudman_large_idle_0001
    {51, 1572, 1103, 296, 288, -170.9239f, 262.3767f, 1.0f}, // lv3-1_mudman_large_idle_0002
    {51, 1273, 1205, 297, 283, -172.9239f, 262.3767f, 1.0f}, // lv3-1_mudman_large_idle_0003
    {51, 1340, 1677, 295, 284, -169.9239f, 260.4261f, 1.0f}, // lv3-1_mudman_large_idle_0004
    {51, 1572, 1393, 296, 282, -168.9239f, 258.3767f, 1.0f}, // lv3-1_mudman_large_idle_0005
    {51, 971, 1221, 300, 277, -170.9733f, 253.4261f, 1.0f}, // lv3-1_mudman_large_idle_0006
    {52, 294, 0, 291, 271, -166.9732f, 247.4261f, 1.0f}, // lv3-1_mudman_large_idle_0007
    {52, 294, 273, 286, 268, -163.9239f, 244.4013f, 1.0f}, // lv3-1_mudman_large_idle_0008
    {52, 865, 572, 279, 260, -155.9571f, 238.4261f, 1.0f}, // lv3-1_mudman_large_idle_0009
    {52, 1708, 0, 280, 261, -151.9733f, 240.4261f, 1.0f}, // lv3-1_mudman_large_idle_0010
    {52, 252, 947, 272, 265, -140.9732f, 244.3629f, 1.0f}, // lv3-1_mudman_large_idle_0011
    {52, 570, 615, 277, 266, -136.9571f, 246.4261f, 1.0f}, // lv3-1_mudman_large_idle_0012
    {52, 1688, 822, 267, 268, -126.9637f, 249.4261f, 1.0f}, // lv3-1_mudman_large_idle_0013
    {52, 849, 834, 263, 273, -116.9733f, 253.4261f, 1.0f}, // lv3-1_mudman_large_idle_0014
    {52, 276, 670, 253, 275, -103.9239f, 258.4261f, 1.0f}, // lv3-1_mudman_large_idle_0015
    {52, 1708, 263, 252, 280, -97.9239f, 259.4261f, 1.0f}, // lv3-1_mudman_large_idle_0016
    {52, 880, 0, 267, 287, -108.9239f, 267.3863f, 1.0f}, // lv3-1_mudman_large_idle_0017
    {52, 1436, 0, 270, 284, -112.9239f, 266.3929f, 1.0f}, // lv3-1_mudman_large_idle_0018
    {52, 876, 289, 269, 281, -116.9637f, 264.4261f, 1.0f}, // lv3-1_mudman_large_idle_0019
    {52, 1422, 822, 264, 272, -118.9239f, 262.4261f, 1.0f}, // lv3-1_mudman_large_idle_0020
    {52, 1114, 900, 255, 271, -116.9239f, 261.4261f, 1.0f}, // lv3-1_mudman_large_idle_0021
    {52, 225, 1214, 250, 266, -112.9239f, 257.4261f, 1.0f}, // lv3-1_mudman_large_idle_0022
    {52, 477, 1272, 241, 262, -105.9733f, 253.4261f, 1.0f}, // lv3-1_mudman_large_idle_0023
    {52, 1688, 1092, 241, 258, -104.9239f, 247.4261f, 1.0f}, // lv3-1_mudman_large_idle_0024
    {52, 1371, 1096, 238, 258, -98.9239f, 244.4261f, 1.0f}, // lv3-1_mudman_large_idle_0025
    {52, 1079, 1173, 234, 257, -89.9239f, 247.4261f, 1.0f}, // lv3-1_mudman_large_idle_0026
    {52, 0, 1648, 217, 260, -96.9889f, 249.4261f, 1.0f}, // lv3-1_mudman_large_idle_0027
    {52, 0, 1382, 211, 263, -102.9733f, 251.4261f, 1.0f}, // lv3-1_mudman_large_idle_0028
    {52, 0, 1112, 223, 268, -113.9347f, 256.3767f, 1.0f}, // lv3-1_mudman_large_idle_0029
    {52, 1670, 545, 237, 275, -124.9239f, 258.3767f, 1.0f}, // lv3-1_mudman_large_idle_0030
    {52, 0, 835, 250, 275, -131.9571f, 258.3767f, 1.0f}, // lv3-1_mudman_large_idle_0031
    {52, 0, 553, 274, 280, -149.9239f, 260.4261f, 1.0f}, // lv3-1_mudman_large_idle_0032
    {52, 0, 0, 292, 280, -161.9239f, 252.3929f, 1.0f}, // lv3-1_mudman_large_intro_0022
    {52, 0, 282, 285, 269, -156.9733f, 240.4261f, 1.0f}, // lv3-1_mudman_large_intro_0021
    {52, 587, 116, 287, 261, -156.9239f, 233.3929f, 1.0f}, // lv3-1_mudman_large_intro_0020
    {52, 1149, 0, 285, 255, -157.9403f, 225.4261f, 1.0f}, // lv3-1_mudman_large_intro_0019
    {52, 531, 883, 273, 237, -142.9239f, 206.4261f, 1.0f}, // lv3-1_mudman_large_intro_0018
    {52, 219, 1648, 256, 222, -124.9819f, 190.3767f, 1.0f}, // lv3-1_mudman_large_intro_0017
    {52, 1315, 1356, 255, 184, -127.9733f, 152.4261f, 1.0f}, // lv3-1_mudman_large_intro_0016
    {52, 213, 1482, 262, 164, -131.9239f, 132.4261f, 1.0f}, // lv3-1_mudman_large_intro_0015
    {52, 1146, 762, 274, 136, -143.9239f, 103.422f, 1.0f}, // lv3-1_mudman_large_intro_0013
    {51, 1126, 1103, 299, 100, -163.9239f, 65.3767f, 1.0f}, // lv3-1_mudman_large_intro_0010
    {51, 0, 1913, 323, 91, -186.9239f, 49.3768f, 1.0f}, // lv3-1_mudman_large_intro_0008
    {51, 0, 1207, 332, 84, -192.9733f, 38.3768f, 1.0f}, // lv3-1_mudman_large_intro_0007
    {51, 0, 1129, 345, 76, -201.9239f, 28.4261f, 1.0f}, // lv3-1_mudman_large_intro_0006
    {51, 442, 806, 356, 76, -209.9239f, 24.3768f, 1.0f}, // lv3-1_mudman_large_intro_0005
    {51, 838, 788, 359, 77, -210.9239f, 24.4261f, 1.0f}, // lv3-1_mudman_large_intro_0004
    {51, 637, 1928, 309, 68, -183.9239f, 20.4261f, 1.0f}, // lv3-1_mudman_large_intro_0003
    {51, 316, 1586, 317, 69, -187.9239f, 19.4013f, 1.0f}, // lv3-1_mudman_large_intro_0002
    {51, 325, 1928, 310, 69, -169.9239f, 18.4261f, 1.0f}, // lv3-1_mudman_large_intro_0001
    {51, 948, 1829, 308, 142, -172.9239f, 104.4261f, 1.0f}, // lv3-1_mudman_large_intro_0009
    {52, 587, 0, 291, 114, -157.9239f, 79.4261f, 1.0f}, // lv3-1_mudman_large_intro_0011
    {52, 287, 543, 281, 125, -150.9239f, 90.4187f, 1.0f}, // lv3-1_mudman_large_intro_0012
    {52, 526, 1122, 270, 148, -137.9871f, 115.4261f, 1.0f}, // lv3-1_mudman_large_intro_0014
    {52, 1937, 1564, 109, 107, -53.4239f, 66.5761f, 1.0f}, // lv3-2_mudman_small_splash_two_0001
    {53, 784, 1920, 128, 124, -62.4732f, 74.5761f, 1.0f}, // lv3-2_mudman_small_splash_two_0002
    {53, 1446, 1901, 148, 143, -70.4733f, 85.5761f, 1.0f}, // lv3-2_mudman_small_splash_two_0003
    {53, 1017, 1472, 167, 155, -79.4733f, 90.5267f, 1.0f}, // lv3-2_mudman_small_splash_two_0004
    {53, 377, 829, 181, 169, -85.4239f, 95.5761f, 1.0f}, // lv3-2_mudman_small_splash_two_0005
    {53, 652, 305, 201, 185, -96.4239f, 100.5761f, 1.0f}, // lv3-2_mudman_small_splash_two_0006
    {52, 690, 1840, 221, 203, -103.4239f, 110.5267f, 1.0f}, // lv3-2_mudman_small_splash_two_0007
    {52, 1150, 1759, 240, 219, -114.4239f, 114.5761f, 1.0f}, // lv3-2_mudman_small_splash_two_0008
    {52, 720, 1357, 256, 233, -122.4733f, 117.5761f, 1.0f}, // lv3-2_mudman_small_splash_two_0009
    {52, 806, 1109, 271, 246, -130.4239f, 120.5761f, 1.0f}, // lv3-2_mudman_small_splash_two_0010
    {52, 582, 379, 281, 234, -137.4239f, 123.5761f, 1.0f}, // lv3-2_mudman_small_splash_two_0011
    {52, 1633, 1751, 230, 222, -142.4239f, 107.5761f, 1.0f}, // lv3-2_mudman_small_splash_two_0012
    {51, 1427, 1103, 108, 94, -54.4239f, 55.5564f, 1.0f}, // lv3-2_mudman_small_splash_one_0001
    {53, 1918, 1912, 130, 108, -67.4732f, 59.5761f, 1.0f}, // lv3-2_mudman_small_splash_one_0002
    {53, 632, 1920, 150, 125, -76.4436f, 65.5267f, 1.0f}, // lv3-2_mudman_small_splash_one_0003
    {53, 493, 1311, 168, 141, -86.4239f, 71.5761f, 1.0f}, // lv3-2_mudman_small_splash_one_0004
    {53, 398, 669, 186, 158, -94.4239f, 78.5761f, 1.0f}, // lv3-2_mudman_small_splash_one_0005
    {53, 1782, 0, 194, 170, -101.4239f, 80.5761f, 1.0f}, // lv3-2_mudman_small_splash_one_0006
    {53, 442, 214, 208, 183, -107.4239f, 82.5761f, 1.0f}, // lv3-2_mudman_small_splash_one_0007
    {53, 223, 0, 219, 178, -110.4239f, 85.5761f, 1.0f}, // lv3-2_mudman_small_splash_one_0008
    {51, 1340, 1490, 230, 175, -116.4239f, 74.5761f, 1.0f}, // lv3-2_mudman_small_splash_one_0009
    {52, 219, 1872, 243, 101, -122.4239f, 35.5761f, 1.0f}, // lv3-2_mudman_small_splash_one_0010
    {51, 1818, 1677, 196, 284, -89.9239f, 116.5761f, 1.0f}, // lv3-2_mudman_large_splash_two_0001
    {53, 444, 0, 218, 212, -104.9733f, 134.5761f, 1.0f}, // lv3-2_mudman_large_splash_two_0002
    {52, 978, 1432, 252, 237, -122.9733f, 146.5761f, 1.0f}, // lv3-2_mudman_large_splash_two_0003
    {52, 1149, 257, 283, 262, -136.9239f, 157.5513f, 1.0f}, // lv3-2_mudman_large_splash_two_0004
    {51, 659, 1222, 310, 293, -147.9239f, 169.5597f, 1.0f}, // lv3-2_mudman_large_splash_two_0005
    {51, 0, 808, 352, 319, -167.9239f, 178.5267f, 1.0f}, // lv3-2_mudman_large_splash_two_0006
    {51, 1354, 383, 381, 352, -182.9239f, 195.5761f, 1.0f}, // lv3-2_mudman_large_splash_two_0007
    {51, 1377, 0, 413, 381, -195.9239f, 201.5761f, 1.0f}, // lv3-2_mudman_large_splash_two_0008
    {51, 0, 403, 440, 403, -208.9239f, 204.5761f, 1.0f}, // lv3-2_mudman_large_splash_two_0009
    {51, 488, 0, 465, 423, -221.9732f, 209.5761f, 1.0f}, // lv3-2_mudman_large_splash_two_0010
    {51, 0, 0, 486, 401, -234.9239f, 216.5761f, 1.0f}, // lv3-2_mudman_large_splash_two_0011
    {51, 442, 425, 394, 379, -246.9239f, 187.5761f, 1.0f}, // lv3-2_mudman_large_splash_two_0012
    {53, 1184, 640, 181, 160, -91.9732f, 95.5761f, 1.0f}, // lv3-2_mudman_large_splash_one_0001
    {52, 1714, 1564, 221, 181, -113.9733f, 105.5267f, 1.0f}, // lv3-2_mudman_large_splash_one_0002
    {52, 1611, 1352, 255, 210, -131.9732f, 114.5761f, 1.0f}, // lv3-2_mudman_large_splash_one_0003
    {52, 1147, 521, 280, 239, -147.9733f, 125.5513f, 1.0f}, // lv3-2_mudman_large_splash_one_0004
    {51, 325, 1657, 311, 269, -162.9239f, 137.5761f, 1.0f}, // lv3-2_mudman_large_splash_one_0005
    {51, 0, 1293, 326, 291, -171.9239f, 143.5267f, 1.0f}, // lv3-2_mudman_large_splash_one_0006
    {51, 354, 884, 352, 314, -183.9239f, 147.5761f, 1.0f}, // lv3-2_mudman_large_splash_one_0007
    {51, 838, 477, 377, 309, -193.9733f, 154.5761f, 1.0f}, // lv3-2_mudman_large_splash_one_0008
    {51, 955, 172, 397, 303, -201.9239f, 134.5761f, 1.0f}, // lv3-2_mudman_large_splash_one_0009
    {51, 955, 0, 420, 170, -212.9239f, 62.5761f, 1.0f}, // lv3-2_mudman_large_splash_one_0010
    {53, 847, 1326, 168, 161, -80.9239f, 108.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0019
    {53, 175, 1226, 140, 169, -60.9637f, 119.0513f, 1.0f}, // lv3-2_baby_dragon_idle_0001
    {53, 304, 1775, 161, 163, -71.9733f, 113.0513f, 1.0f}, // lv3-2_baby_dragon_idle_0002
    {53, 813, 548, 186, 159, -83.9239f, 107.0429f, 1.0f}, // lv3-2_baby_dragon_idle_0003
    {53, 1367, 643, 179, 157, -81.9732f, 105.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0004
    {53, 769, 883, 177, 155, -81.9487f, 102.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0005
    {53, 317, 1345, 141, 168, -61.9523f, 115.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0006
    {53, 632, 1756, 162, 160, -73.9487f, 109.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0007
    {53, 1233, 479, 185, 159, -83.9571f, 108.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0008
    {53, 1807, 679, 179, 159, -81.9239f, 108.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0009
    {53, 1299, 1287, 170, 171, -77.9239f, 122.0455f, 1.0f}, // lv3-2_baby_dragon_idle_0010
    {53, 0, 1042, 140, 178, -59.9571f, 128.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0011
    {53, 1541, 1017, 164, 173, -73.9239f, 122.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0012
    {53, 0, 688, 187, 165, -85.9239f, 112.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0013
    {53, 1548, 682, 179, 156, -81.9733f, 105.0513f, 1.0f}, // lv3-2_baby_dragon_idle_0014
    {53, 1496, 1192, 172, 157, -77.9732f, 104.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0015
    {53, 663, 1388, 141, 168, -60.9665f, 114.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0016
    {53, 444, 1614, 165, 159, -74.9487f, 107.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0017
    {53, 1249, 318, 187, 159, -84.9239f, 106.0761f, 1.0f}, // lv3-2_baby_dragon_idle_0018
    {53, 1364, 953, 175, 165, -80.9732f, 114.0513f, 1.0f}, // lv3-2_baby_dragon_attack_0001
    {53, 1670, 1344, 169, 164, -77.9732f, 110.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0002
    {53, 166, 1567, 140, 166, -60.9487f, 113.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0003
    {53, 629, 1558, 165, 164, -76.9732f, 115.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0004
    {53, 1045, 456, 186, 167, -83.9733f, 120.0429f, 1.0f}, // lv3-2_baby_dragon_attack_0005
    {53, 1625, 512, 180, 168, -81.9733f, 119.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0006
    {53, 0, 1226, 173, 171, -80.9733f, 122.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0007
    {53, 1887, 1013, 144, 171, -64.9733f, 123.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0008
    {53, 175, 1397, 132, 168, -57.9732f, 123.0513f, 1.0f}, // lv3-2_baby_dragon_attack_0009
    {53, 0, 1568, 130, 166, -58.9239f, 122.0267f, 1.0f}, // lv3-2_baby_dragon_attack_0010
    {53, 711, 1217, 134, 169, -61.9571f, 125.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0011
    {53, 309, 1515, 133, 167, -60.9239f, 123.0429f, 1.0f}, // lv3-2_baby_dragon_attack_0012
    {53, 1881, 1186, 164, 169, -75.9637f, 120.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0013
    {53, 209, 565, 187, 167, -84.9733f, 118.0673f, 1.0f}, // lv3-2_baby_dragon_attack_0014
    {53, 1364, 802, 178, 149, -81.9732f, 100.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0015
    {53, 535, 1160, 174, 149, -79.9523f, 90.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0016
    {53, 855, 374, 188, 172, -87.9732f, 114.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0017
    {53, 1001, 625, 181, 184, -84.9733f, 120.0513f, 1.0f}, // lv3-2_baby_dragon_attack_0018
    {53, 875, 170, 181, 202, -83.9732f, 123.0513f, 1.0f}, // lv3-2_baby_dragon_attack_0019
    {52, 1868, 1352, 172, 210, -78.9571f, 124.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0020
    {52, 1865, 1747, 163, 205, -74.9571f, 122.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0021
    {53, 984, 811, 158, 177, -69.9239f, 114.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0022
    {53, 956, 1756, 162, 158, -71.9732f, 108.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0023
    {53, 613, 652, 186, 159, -83.9732f, 103.0761f, 1.0f}, // lv3-2_baby_dragon_attack_0024
    {53, 586, 813, 181, 170, -82.9733f, 110.0267f, 1.0f}, // lv3-2_baby_dragon_attack_0025
    {53, 801, 709, 181, 172, -81.9732f, 110.0429f, 1.0f}, // lv3-2_baby_dragon_attack_0026
    {53, 0, 855, 172, 185, -78.9733f, 113.0564f, 1.0f}, // lv3-2_baby_dragon_attack_0027
    {53, 738, 1040, 141, 175, -62.9239f, 118.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_0001
    {53, 1544, 840, 166, 175, -76.9239f, 118.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_0002
    {53, 1778, 172, 189, 175, -85.9239f, 118.0564f, 1.0f}, // lv3-2_baby_dragon_fly_up_0003
    {53, 560, 985, 176, 173, -81.9239f, 115.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_0004
    {53, 319, 1170, 172, 173, -79.9239f, 116.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_0005
    {51, 1970, 381, 44, 79, -17.9239f, 2.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_tail_0001
    {51, 1737, 474, 45, 89, -21.9733f, 10.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_tail_0002
    {51, 1970, 294, 45, 85, -19.9733f, 9.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_tail_0003
    {51, 1737, 654, 45, 80, -17.9733f, 6.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_tail_0004
    {51, 1737, 565, 43, 87, -20.9733f, 9.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_tail_0005
    {51, 1737, 383, 47, 89, -18.9239f, 11.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_tail_0006
    {51, 881, 1829, 45, 90, -15.9733f, 15.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_tail_0007
    {51, 1970, 462, 49, 77, -18.9239f, 5.0761f, 1.0f}, // lv3-2_baby_dragon_fly_up_tail_0008
    {53, 423, 399, 198, 163, -109.9732f, 117.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_idle_0007
    {53, 1185, 151, 196, 146, -106.9637f, 105.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_idle_0008
    {53, 1584, 0, 196, 145, -103.9239f, 106.004f, 1.0f}, // lv3-2_baby_dragon_3Q_idle_0009
    {53, 189, 734, 186, 149, -94.9239f, 106.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_idle_0010
    {53, 1767, 349, 189, 161, -96.9571f, 114.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_idle_0001
    {53, 1058, 299, 189, 155, -95.9733f, 110.0267f, 1.0f}, // lv3-2_baby_dragon_3Q_idle_0002
    {53, 1584, 147, 192, 149, -97.9239f, 106.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_idle_0003
    {53, 1383, 170, 191, 146, -99.9239f, 107.0477f, 1.0f}, // lv3-2_baby_dragon_3Q_idle_0004
    {53, 1185, 0, 198, 149, -108.9732f, 105.0267f, 1.0f}, // lv3-2_baby_dragon_3Q_idle_0005
    {53, 1385, 0, 197, 168, -109.9733f, 122.0268f, 1.0f}, // lv3-2_baby_dragon_3Q_idle_0006
    {53, 623, 492, 188, 158, -102.9239f, 118.0477f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0001
    {53, 1438, 472, 185, 169, -98.9733f, 130.0363f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0002
    {53, 1144, 972, 175, 164, -101.9733f, 133.0267f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0003
    {53, 1321, 1120, 173, 165, -103.9733f, 137.0267f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0004
    {53, 1712, 1011, 173, 167, -103.9239f, 139.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0005
    {53, 948, 990, 175, 164, -105.9733f, 133.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0006
    {53, 357, 1000, 176, 168, -105.9239f, 135.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0007
    {53, 174, 885, 181, 168, -104.9239f, 126.0267f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0008
    {53, 1576, 298, 189, 172, -100.9436f, 116.0267f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0009
    {53, 214, 388, 207, 175, -104.9764f, 104.0363f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0010
    {52, 1475, 1564, 237, 185, -113.9487f, 80.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0011
    {52, 1392, 1759, 239, 197, -114.9239f, 83.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0012
    {52, 1232, 1542, 241, 215, -115.9239f, 89.0268f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0013
    {52, 919, 1671, 229, 244, -104.9239f, 107.0429f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0014
    {52, 1429, 566, 225, 252, -101.9239f, 117.0513f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0015
    {52, 690, 1592, 227, 246, -103.9239f, 114.0267f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0016
    {53, 0, 0, 221, 229, -102.9239f, 112.0429f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0017
    {53, 223, 180, 217, 206, -101.9239f, 103.0267f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0018
    {52, 0, 1910, 217, 134, -112.9571f, 76.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0019
    {53, 664, 0, 211, 130, -117.9733f, 84.0267f, 1.0f}, // lv3-2_baby_dragon_3Q_attack_0020
    {53, 664, 132, 209, 171, -120.9571f, 118.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_fly_up_0001
    {53, 877, 0, 210, 168, -119.9571f, 114.0597f, 1.0f}, // lv3-2_baby_dragon_3Q_fly_up_0002
    {53, 0, 535, 207, 151, -118.9571f, 96.0761f, 1.0f}, // lv3-2_baby_dragon_3Q_fly_up_0003
    {53, 0, 231, 212, 150, -121.9436f, 96.0267f, 1.0f}, // lv3-2_baby_dragon_3Q_fly_up_0004
    {53, 0, 383, 212, 150, -121.9571f, 96.0267f, 1.0f}, // lv3-2_baby_dragon_3Q_fly_up_0005
    {51, 1653, 1972, 63, 76, -32.4239f, 37.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0001
    {51, 1258, 1861, 68, 73, -36.4239f, 37.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0002
    {51, 1126, 867, 73, 68, -34.4732f, 33.0564f, 1.0f}, // lv3-2_baby_dragon_fireball_0003
    {51, 1126, 1007, 73, 66, -35.4732f, 33.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0004
    {52, 1937, 1673, 70, 72, -33.4871f, 36.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0005
    {51, 708, 884, 65, 73, -30.4239f, 36.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0006
    {52, 978, 1357, 70, 70, -32.4732f, 32.0268f, 1.0f}, // lv3-2_baby_dragon_fireball_0007
    {51, 708, 959, 73, 64, -35.4239f, 33.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0008
    {52, 1957, 994, 63, 64, -30.4239f, 33.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0009
    {52, 1957, 794, 60, 65, -32.4239f, 33.0268f, 1.0f}, // lv3-2_baby_dragon_fireball_0010
    {52, 1962, 331, 65, 65, -33.4239f, 29.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0011
    {52, 1232, 1432, 66, 61, -31.4239f, 25.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0012
    {52, 1611, 1225, 68, 60, -29.4239f, 24.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0013
    {52, 1962, 398, 64, 65, -26.4239f, 27.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0014
    {52, 1957, 861, 60, 65, -21.4239f, 34.0267f, 1.0f}, // lv3-2_baby_dragon_fireball_0015
    {52, 1200, 1980, 68, 64, -30.4239f, 36.0268f, 1.0f}, // lv3-2_baby_dragon_fireball_0016
    {51, 1970, 607, 74, 62, -37.4732f, 37.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0017
    {52, 1611, 1096, 72, 64, -36.4239f, 37.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0018
    {52, 1128, 1980, 70, 68, -34.4239f, 37.0267f, 1.0f}, // lv3-2_baby_dragon_fireball_0019
    {52, 1776, 1975, 68, 69, -32.4487f, 34.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_0020
    {51, 1718, 1972, 63, 74, -32.4239f, 37.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0001
    {51, 354, 808, 69, 74, -36.4239f, 38.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0002
    {51, 1258, 1790, 73, 69, -34.4732f, 33.0564f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0003
    {51, 1126, 937, 73, 68, -35.4732f, 33.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0004
    {51, 708, 1091, 71, 72, -34.4871f, 36.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0005
    {52, 1566, 1958, 64, 71, -30.4239f, 36.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0006
    {52, 1632, 1975, 70, 70, -32.4732f, 32.0268f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0007
    {51, 1970, 541, 74, 64, -35.4239f, 33.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0008
    {52, 1957, 928, 64, 64, -31.4239f, 33.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0009
    {52, 1962, 263, 60, 66, -32.4239f, 33.0268f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0010
    {52, 1962, 465, 64, 65, -32.4239f, 29.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0011
    {52, 1611, 1287, 67, 62, -32.4239f, 25.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0012
    {52, 1611, 1162, 69, 61, -29.4239f, 24.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0013
    {52, 1150, 1671, 63, 66, -25.4239f, 28.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0014
    {52, 720, 1272, 60, 67, -21.4239f, 34.0267f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0015
    {52, 1270, 1980, 68, 62, -30.4239f, 36.0268f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0016
    {51, 1970, 671, 74, 62, -37.4732f, 37.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0017
    {51, 708, 1025, 73, 64, -37.4239f, 37.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0018
    {52, 392, 1975, 71, 69, -34.4239f, 38.0267f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0019
    {52, 1704, 1975, 70, 69, -32.4487f, 34.0761f, 1.0f}, // lv3-2_baby_dragon_fireball_pink_0020
    {51, 708, 1165, 55, 52, -25.9732f, 23.0f, 1.0f}, // train_fireball_smoke_puff_b_0005
    {51, 543, 1999, 54, 49, -24.9487f, 20.0f, 1.0f}, // train_fireball_smoke_puff_b_0006
    {51, 838, 425, 50, 49, -23.9732f, 22.0268f, 1.0f}, // train_fireball_smoke_puff_b_0007
    {51, 652, 1998, 50, 48, -23.9732f, 20.0f, 1.0f}, // train_fireball_smoke_puff_b_0008
    {51, 704, 1998, 50, 48, -24.9459f, 20.0f, 1.0f}, // train_fireball_smoke_puff_b_0009
    {51, 805, 1998, 46, 44, -24.9239f, 20.0296f, 1.0f}, // train_fireball_smoke_puff_b_0010
    {51, 0, 2006, 42, 42, -20.9733f, 19.0761f, 1.0f}, // train_fireball_smoke_puff_b_0011
    {51, 900, 1998, 43, 43, -18.9733f, 16.0513f, 1.0f}, // train_fireball_smoke_puff_b_0012
    {51, 1870, 1103, 39, 39, -19.9733f, 15.0761f, 1.0f}, // train_fireball_smoke_puff_b_0013
    {51, 1870, 1144, 39, 37, -20.9732f, 17.0268f, 1.0f}, // train_fireball_smoke_puff_b_0014
    {51, 1870, 1639, 25, 36, -20.9571f, 15.0268f, 1.0f}, // train_fireball_smoke_puff_b_0015
    {51, 775, 884, 23, 34, -19.9732f, 15.0268f, 1.0f}, // train_fireball_smoke_puff_b_0016
    {51, 775, 920, 22, 31, -18.9459f, 13.0541f, 1.0f}, // train_fireball_smoke_puff_b_0017
    {51, 928, 1829, 18, 17, -15.9733f, 0.0267f, 1.0f}, // train_fireball_smoke_puff_b_0018
    {51, 781, 1091, 17, 17, -15.9732f, 0.0267f, 1.0f}, // train_fireball_smoke_puff_b_0019
    {52, 1315, 1173, 54, 56, -24.9239f, 27.0f, 1.0f}, // train_fireball_smoke_puff_a_0005
    {52, 1315, 1231, 52, 53, -22.9637f, 24.0f, 1.0f}, // train_fireball_smoke_puff_a_0006
    {52, 1340, 1980, 50, 53, -20.9732f, 25.0f, 1.0f}, // train_fireball_smoke_puff_a_0007
    {51, 599, 1999, 51, 48, -21.9239f, 21.0267f, 1.0f}, // train_fireball_smoke_puff_a_0008
    {51, 890, 425, 50, 49, -23.9459f, 21.0f, 1.0f}, // train_fireball_smoke_puff_a_0009
    {51, 756, 1998, 47, 46, -18.9571f, 21.0268f, 1.0f}, // train_fireball_smoke_puff_a_0010
    {51, 853, 1998, 45, 43, -18.9732f, 18.0268f, 1.0f}, // train_fireball_smoke_puff_a_0011
    {51, 44, 2006, 42, 41, -15.9732f, 17.0267f, 1.0f}, // train_fireball_smoke_puff_a_0012
    {51, 88, 2006, 42, 40, -17.9733f, 15.0761f, 1.0f}, // train_fireball_smoke_puff_a_0013
    {51, 132, 2006, 40, 39, -18.9732f, 17.0268f, 1.0f}, // train_fireball_smoke_puff_a_0014
    {51, 800, 806, 36, 29, -15.9239f, 15.0761f, 1.0f}, // train_fireball_smoke_puff_a_0015
    {51, 1870, 1183, 36, 29, -18.9239f, 15.0363f, 1.0f}, // train_fireball_smoke_puff_a_0016
    {51, 1126, 1075, 34, 25, -15.9459f, 13.0761f, 1.0f}, // train_fireball_smoke_puff_a_0017
    {51, 2017, 294, 31, 23, -12.9239f, 13.0761f, 1.0f}, // train_fireball_smoke_puff_a_0018
    {51, 442, 403, 22, 20, -11.9871f, 10.0268f, 1.0f}, // train_fireball_smoke_puff_a_0019
    {51, 1420, 2027, 20, 21, -11.9733f, 11.0761f, 1.0f}, // train_fireball_smoke_puff_a_0020
    {51, 466, 403, 20, 20, -13.9871f, 10.0268f, 1.0f}, // train_fireball_smoke_puff_a_0021
    {51, 1970, 148, 75, 144, -82.9436f, 79.0129f, 1.0f}, // pirate_squidFX_A_0001
    {52, 1931, 1092, 96, 204, -111.9239f, 107.0761f, 1.0f}, // pirate_squidFX_A_0002
    {51, 1217, 477, 132, 247, -151.9239f, 123.0761f, 1.0f}, // pirate_squidFX_A_0003
    {51, 1870, 1344, 177, 293, -202.9239f, 143.0268f, 1.0f}, // pirate_squidFX_A_0004
    {51, 638, 1546, 198, 311, -227.9239f, 150.0267f, 1.0f}, // pirate_squidFX_A_0005
    {52, 477, 1536, 211, 250, -250.0f, 116.0429f, 1.0f}, // pirate_squidFX_A_0006
    {52, 1551, 286, 117, 277, -165.9733f, 129.0761f, 1.0f}, // pirate_squidFX_A_0007
    {51, 1911, 736, 126, 302, -178.9733f, 142.0268f, 1.0f}, // pirate_squidFX_A_0008
    {51, 158, 1586, 156, 324, -201.9239f, 151.0761f, 1.0f}, // pirate_squidFX_A_0009
    {51, 347, 1200, 154, 344, -216.9239f, 169.0761f, 1.0f}, // pirate_squidFX_A_00010
    {51, 800, 867, 161, 353, -220.9733f, 173.0761f, 1.0f}, // pirate_squidFX_A_00011
    {51, 1391, 737, 171, 364, -233.9239f, 178.0761f, 1.0f}, // pirate_squidFX_A_00012
    {51, 1792, 369, 176, 365, -239.9239f, 171.0f, 1.0f}, // pirate_squidFX_A_00013
    {51, 1792, 0, 172, 367, -238.9571f, 175.0761f, 1.0f}, // pirate_squidFX_A_00014
    {51, 1970, 0, 74, 146, -81.9436f, 68.0564f, 1.0f}, // pirate_squidFX_B_0001
    {53, 1089, 0, 94, 203, -109.9239f, 98.0513f, 1.0f}, // pirate_squidFX_B_0002
    {52, 1909, 545, 132, 247, -151.9239f, 123.0761f, 1.0f}, // pirate_squidFX_B_0003
    {51, 1637, 1677, 179, 293, -202.9239f, 152.0761f, 1.0f}, // pirate_squidFX_B_0004
    {51, 838, 1517, 200, 310, -229.9239f, 162.0268f, 1.0f}, // pirate_squidFX_B_0005
    {52, 477, 1788, 211, 250, -250.0f, 136.0025f, 1.0f}, // pirate_squidFX_B_0006
    {52, 1434, 286, 115, 278, -163.9239f, 151.0761f, 1.0f}, // pirate_squidFX_B_0007
    {51, 1911, 1040, 126, 302, -178.9871f, 162.0268f, 1.0f}, // pirate_squidFX_B_0008
    {51, 0, 1586, 156, 325, -201.9239f, 175.0267f, 1.0f}, // pirate_squidFX_B_0009
    {51, 503, 1200, 154, 344, -216.9239f, 177.0477f, 1.0f}, // pirate_squidFX_B_00010
    {51, 963, 867, 161, 352, -221.0f, 181.0761f, 1.0f}, // pirate_squidFX_B_00011
    {51, 1217, 737, 172, 364, -233.9239f, 188.0761f, 1.0f}, // pirate_squidFX_B_00012
    {51, 1737, 736, 172, 365, -237.9239f, 194.0761f, 1.0f}, // pirate_squidFX_B_00013
    {51, 1564, 737, 170, 364, -236.939f, 191.0761f, 1.0f}, // pirate_squidFX_B_00014
    {3, 1105, 0, 261, 264, -119.9871f, 99.0129f, 1.0f}, // lv3-2_flying_flame_appear_0001
    {3, 552, 1522, 236, 263, -125.9239f, 104.0761f, 1.0f}, // lv3-2_flying_flame_appear_0002
    {2, 631, 1390, 339, 303, -167.9733f, 114.0761f, 1.0f}, // lv3-2_flying_flame_appear_0003
    {2, 1103, 0, 374, 319, -180.9733f, 126.0129f, 1.0f}, // lv3-2_flying_flame_appear_0004
    {2, 727, 0, 374, 320, -182.9637f, 126.0f, 1.0f}, // lv3-2_flying_flame_appear_0005
    {1, 1124, 1562, 382, 324, -185.9871f, 127.0761f, 1.0f}, // lv3-2_flying_flame_appear_0006
    {1, 0, 1524, 391, 330, -189.9571f, 129.0268f, 1.0f}, // lv3-2_flying_flame_appear_0007
    {1, 786, 1232, 387, 328, -184.9733f, 125.0268f, 1.0f}, // lv3-2_flying_flame_appear_0008
    {3, 1189, 792, 151, 225, -82.9239f, 144.0429f, 1.0f}, // lv3-2_flying_flame_idle_0001
    {3, 1090, 554, 154, 236, -85.9871f, 159.0f, 1.0f}, // lv3-2_flying_flame_idle_0002
    {3, 865, 843, 160, 243, -89.9871f, 170.0761f, 1.0f}, // lv3-2_flying_flame_idle_0003
    {1, 1891, 1001, 157, 261, -89.9733f, 185.0761f, 1.0f}, // lv3-2_flying_flame_idle_0004
    {1, 1872, 1388, 167, 267, -89.9975f, 190.0129f, 1.0f}, // lv3-2_flying_flame_idle_0005
    {1, 1812, 1766, 161, 268, -83.9871f, 192.0761f, 1.0f}, // lv3-2_flying_flame_idle_0006
    {2, 1825, 1770, 163, 262, -84.9871f, 188.0363f, 1.0f}, // lv3-2_flying_flame_idle_0007
    {0, 557, 1114, 157, 254, -81.9871f, 180.0429f, 1.0f}, // lv3-2_flying_flame_idle_0008
    {3, 952, 1780, 161, 255, -82.9733f, 179.0761f, 1.0f}, // lv3-2_flying_flame_idle_0009
    {0, 716, 1114, 162, 253, -83.9239f, 179.0129f, 1.0f}, // lv3-2_flying_flame_idle_0010
    {3, 1039, 1083, 151, 229, -81.9239f, 155.0129f, 1.0f}, // lv3-2_flying_flame_idle_0011
    {3, 1027, 843, 160, 238, -87.9871f, 165.0129f, 1.0f}, // lv3-2_flying_flame_idle_0012
    {2, 1819, 0, 156, 259, -82.9239f, 185.0f, 1.0f}, // lv3-2_flying_flame_idle_0013
    {1, 1819, 735, 164, 264, -83.9871f, 192.0111f, 1.0f}, // lv3-2_flying_flame_idle_0014
    {2, 1847, 1441, 159, 262, -83.9239f, 193.0129f, 1.0f}, // lv3-2_flying_flame_idle_0015
    {3, 792, 1780, 158, 256, -82.9981f, 185.0019f, 1.0f}, // lv3-2_flying_flame_idle_0016
    {0, 1983, 1774, 61, 86, -46.9239f, 18.0761f, 1.0f}, // lv3-2_flying_flame_face_0001
    {0, 1983, 1506, 62, 88, -49.9733f, 19.0429f, 1.0f}, // lv3-2_flying_flame_face_0002
    {0, 1979, 138, 67, 85, -48.9239f, 18.0387f, 1.0f}, // lv3-2_flying_flame_face_0003
    {0, 943, 1267, 64, 82, -45.9733f, 17.0268f, 1.0f}, // lv3-2_flying_flame_face_0004
    {0, 1214, 1942, 70, 80, -46.9239f, 17.0267f, 1.0f}, // lv3-2_flying_flame_face_0005
    {1, 1957, 494, 74, 75, -43.9239f, 15.0429f, 1.0f}, // lv3-2_flying_flame_face_0006
    {1, 737, 1131, 77, 70, -43.9733f, 14.0429f, 1.0f}, // lv3-2_flying_flame_face_0007
    {0, 1354, 1942, 70, 76, -34.9571f, 15.0267f, 1.0f}, // lv3-2_flying_flame_face_0008
    {0, 1286, 1942, 66, 80, -27.9571f, 17.0761f, 1.0f}, // lv3-2_flying_flame_face_0009
    {0, 880, 1267, 61, 83, -19.9239f, 16.0267f, 1.0f}, // lv3-2_flying_flame_face_0010
    {0, 1983, 1685, 62, 87, -19.9239f, 19.0267f, 1.0f}, // lv3-2_flying_flame_face_0011
    {0, 1983, 1596, 63, 87, -16.9239f, 18.0761f, 1.0f}, // lv3-2_flying_flame_face_0012
    {0, 1983, 1415, 64, 89, -18.9733f, 20.0267f, 1.0f}, // lv3-2_flying_flame_face_0013
    {16, 1274, 0, 544, 534, -273.9732f, 255.0f, 1.0f}, // lv3-2_rock_lion_roar_0002
    {14, 628, 1498, 570, 527, -283.9732f, 248.0f, 1.0f}, // lv3-2_rock_lion_roar_0003
    {16, 589, 1181, 542, 542, -266.9637f, 263.0f, 1.0f}, // lv3-2_rock_lion_roar_0001
    {15, 1569, 1022, 430, 147, -182.9571f, -24.9637f, 1.0f}, // lv3-2_rock_lion_death_rubble_back
    {15, 541, 716, 207, 242, -193.9854f, 47.0429f, 1.6667f}, // lv3-2_rock_lion_death_0001
    {17, 1512, 156, 446, 425, -385.9638f, 271.0268f, 1.6667f}, // lv3-2_rock_lion_death_0002
    {16, 0, 1328, 587, 551, -514.9733f, 438.0429f, 1.6667f}, // lv3-2_rock_lion_death_0003
    {15, 1232, 1409, 650, 575, -574.9571f, 466.0268f, 1.6667f}, // lv3-2_rock_lion_death_0004
    {15, 541, 1409, 689, 623, -595.9571f, 518.0267f, 1.6667f}, // lv3-2_rock_lion_death_0005
    {16, 0, 0, 725, 665, -611.9733f, 554.0513f, 1.6667f}, // lv3-2_rock_lion_death_0006
    {15, 797, 709, 770, 698, -626.9733f, 586.0267f, 1.6667f}, // lv3-2_rock_lion_death_0007
    {15, 797, 0, 792, 707, -628.9732f, 599.0267f, 1.6667f}, // lv3-2_rock_lion_death_0008
    {15, 0, 0, 795, 714, -627.9732f, 613.0267f, 1.6667f}, // lv3-2_rock_lion_death_0009
    {14, 0, 762, 798, 729, -625.9571f, 627.0761f, 1.6667f}, // lv3-2_rock_lion_death_0010
    {14, 818, 751, 807, 745, -625.9571f, 638.0268f, 1.6667f}, // lv3-2_rock_lion_death_0011
    {14, 818, 0, 813, 749, -632.9733f, 644.0761f, 1.6667f}, // lv3-2_rock_lion_death_0012
    {14, 0, 0, 816, 760, -636.9732f, 652.0429f, 1.6667f}, // lv3-2_rock_lion_death_0013
    {15, 0, 716, 539, 764, -636.9732f, 655.0761f, 1.6667f}, // lv3-2_rock_lion_death_0014
    {16, 0, 667, 533, 659, -627.9239f, 665.0268f, 1.6667f}, // lv3-2_rock_lion_death_0015
    {16, 1675, 855, 341, 317, -293.9665f, 92.0268f, 1.6667f}, // lv3-2_rock_lion_death_0016
    {16, 1675, 536, 347, 317, -297.9732f, 98.0761f, 1.6667f}, // lv3-2_rock_lion_death_0017
    {14, 1627, 994, 351, 276, -299.9732f, 101.0429f, 1.6667f}, // lv3-2_rock_lion_death_0018
    {14, 1756, 1669, 290, 266, -299.9239f, 99.0268f, 1.6667f}, // lv3-2_rock_lion_death_0019
    {14, 1756, 1443, 291, 224, -297.9571f, 28.0268f, 1.6667f}, // lv3-2_rock_lion_death_0020
    {15, 541, 960, 216, 232, -174.9571f, 38.0429f, 1.6667f}, // lv3-2_rock_lion_death_0021
    {14, 0, 1939, 329, 90, -122.9732f, -139.9239f, 1.0f}, // lv3-2_rock_lion_death_rubble_front
    {16, 1133, 1504, 540, 338, -272.9637f, 59.0f, 1.0f}, // lv3-2_rock_lion_intro_0001
    {15, 0, 1482, 535, 352, -268.9571f, 73.0f, 1.0f}, // lv3-2_rock_lion_intro_0002
    {17, 0, 0, 533, 366, -267.9571f, 87.0f, 1.0f}, // lv3-2_rock_lion_intro_0003
    {16, 727, 0, 545, 394, -275.9732f, 115.0f, 1.0f}, // lv3-2_rock_lion_intro_0004
    {16, 1088, 536, 542, 464, -273.9487f, 185.0f, 1.0f}, // lv3-2_rock_lion_intro_0005
    {16, 1133, 1002, 540, 500, -272.9571f, 221.0f, 1.0f}, // lv3-2_rock_lion_intro_0006
    {16, 535, 667, 551, 512, -278.9637f, 233.0f, 1.0f}, // lv3-2_rock_lion_intro_0007
    {14, 1200, 1498, 554, 521, -277.9571f, 242.0f, 1.0f}, // lv3-2_rock_lion_intro_0008
    {14, 0, 1778, 547, 159, -618.4733f, 161.5761f, 2.0f}, // lv3-2_rock_lion_wind_loop_0001
    {15, 0, 1836, 526, 154, -625.4239f, 164.5761f, 2.0f}, // lv3-2_rock_lion_wind_loop_0002
    {16, 0, 1881, 546, 164, -631.4239f, 165.5267f, 2.0f}, // lv3-2_rock_lion_wind_loop_0003
    {16, 589, 1725, 520, 176, -652.4487f, 168.5129f, 2.0f}, // lv3-2_rock_lion_wind_loop_0004
    {17, 535, 0, 489, 158, -588.4239f, 166.5761f, 2.0f}, // lv3-2_rock_lion_wind_loop_0005
    {16, 1111, 1844, 504, 156, -619.4733f, 166.5761f, 2.0f}, // lv3-2_rock_lion_wind_loop_0006
    {14, 331, 1939, 162, 96, 138.5267f, 102.5761f, 2.0f}, // lv3-2_rock_lion_wind_intro_0001
    {15, 1859, 1171, 187, 123, 77.5761f, 131.5761f, 2.0f}, // lv3-2_rock_lion_wind_intro_0002
    {15, 541, 1194, 215, 127, -13.4733f, 144.5761f, 2.0f}, // lv3-2_rock_lion_wind_intro_0003
    {15, 1569, 1171, 288, 150, -157.4239f, 155.5429f, 2.0f}, // lv3-2_rock_lion_wind_intro_0004
    {14, 1627, 1272, 348, 169, -273.4239f, 162.5267f, 2.0f}, // lv3-2_rock_lion_wind_intro_0005
    {17, 1026, 0, 484, 158, -601.4239f, 171.531f, 2.0f}, // lv3-2_rock_lion_wind_outro_0001
    {15, 1569, 864, 459, 156, -616.4239f, 169.5761f, 2.0f}, // lv3-2_rock_lion_wind_outro_0002
    {17, 1512, 0, 480, 154, -641.4486f, 162.5761f, 2.0f}, // lv3-2_rock_lion_wind_outro_0003
    {15, 1569, 714, 465, 148, -655.4239f, 158.5761f, 2.0f}, // lv3-2_rock_lion_wind_outro_0004
    {14, 1633, 716, 398, 150, -611.4239f, 159.5267f, 2.0f}, // lv3-2_rock_lion_wind_outro_0005
    {14, 1627, 868, 373, 124, -608.4637f, 152.5761f, 2.0f}, // lv3-2_rock_lion_wind_outro_0006
    {46, 0, 0, 387, 706, -201.0f, 290.0513f, 1.0f}, // lv3-2_wall_main_idle_0001
    {45, 791, 721, 398, 710, -208.9871f, 293.0761f, 1.0f}, // lv3-2_wall_main_idle_0002
    {46, 0, 708, 395, 702, -207.9239f, 284.061f, 1.0f}, // lv3-2_wall_main_idle_0003
    {45, 1167, 0, 396, 713, -209.9637f, 297.0513f, 1.0f}, // lv3-2_wall_main_idle_0004
    {45, 1565, 714, 408, 710, -218.9733f, 293.0761f, 1.0f}, // lv3-2_wall_main_idle_0005
    {45, 392, 734, 397, 728, -209.9239f, 310.061f, 1.0f}, // lv3-2_wall_main_idle_0006
    {46, 389, 0, 384, 697, -197.9571f, 281.0513f, 1.0f}, // lv3-2_wall_main_idle_0007
    {45, 777, 0, 388, 719, -198.9871f, 302.0761f, 1.0f}, // lv3-2_wall_main_idle_0008
    {43, 1638, 826, 388, 778, -200.9733f, 360.061f, 1.0f}, // lv3-2_wall_main_idle_0009
    {45, 405, 1464, 131, 513, 55.0268f, 97.0761f, 1.0f}, // lv3-2_wall_main_idle_torch_top_0001
    {44, 1899, 1501, 133, 513, 56.0513f, 96.0761f, 1.0f}, // lv3-2_wall_main_idle_torch_top_0002
    {44, 1363, 1506, 132, 516, 55.0429f, 99.0268f, 1.0f}, // lv3-2_wall_main_idle_torch_top_0003
    {45, 538, 1464, 131, 513, 55.0268f, 97.0761f, 1.0f}, // lv3-2_wall_main_idle_torch_top_0004
    {45, 0, 1481, 133, 513, 56.0513f, 96.0761f, 1.0f}, // lv3-2_wall_main_idle_torch_top_0005
    {44, 1497, 1506, 132, 516, 55.0429f, 99.0268f, 1.0f}, // lv3-2_wall_main_idle_torch_top_0006
    {46, 397, 1395, 131, 513, 55.0268f, 97.0761f, 1.0f}, // lv3-2_wall_main_idle_torch_top_0007
    {45, 135, 1481, 133, 513, 56.0513f, 96.0761f, 1.0f}, // lv3-2_wall_main_idle_torch_top_0008
    {44, 1631, 1501, 132, 516, 55.0429f, 99.0268f, 1.0f}, // lv3-2_wall_main_idle_torch_top_0009
    {47, 142, 624, 128, 199, 69.0761f, 262.0429f, 1.0f}, // lv3-2_wall_flame_idle_right_0001
    {43, 730, 1824, 140, 224, 64.0363f, 288.0761f, 1.0f}, // lv3-2_wall_flame_idle_right_0002
    {43, 1002, 1824, 136, 220, 66.0129f, 286.0761f, 1.0f}, // lv3-2_wall_flame_idle_right_0003
    {43, 872, 1824, 128, 224, 67.0268f, 287.0429f, 1.0f}, // lv3-2_wall_flame_idle_right_0004
    {46, 1829, 1518, 130, 207, 69.0761f, 271.0761f, 1.0f}, // lv3-2_wall_flame_idle_right_0005
    {47, 132, 0, 125, 206, 68.0129f, 272.0761f, 1.0f}, // lv3-2_wall_flame_idle_right_0006
    {47, 0, 1230, 119, 192, 69.0129f, 257.0429f, 1.0f}, // lv3-2_wall_flame_idle_right_0007
    {47, 0, 417, 119, 206, 69.0761f, 270.0761f, 1.0f}, // lv3-2_wall_flame_idle_right_0008
    {47, 0, 0, 130, 207, 62.0761f, 271.0761f, 1.0f}, // lv3-2_wall_flame_idle_right_0009
    {44, 391, 766, 384, 762, -197.9239f, 346.0268f, 1.0f}, // lv3-2_wall_main_death_0001
    {44, 0, 776, 389, 766, -199.9912f, 348.0761f, 1.0f}, // lv3-2_wall_main_death_0002
    {45, 381, 0, 394, 732, -206.9871f, 314.018f, 1.0f}, // lv3-2_wall_main_death_0003
    {45, 0, 742, 390, 737, -203.9733f, 321.0268f, 1.0f}, // lv3-2_wall_main_death_0004
    {44, 1206, 760, 391, 744, -202.9571f, 327.0761f, 1.0f}, // lv3-2_wall_main_death_0005
    {44, 1613, 0, 401, 749, -213.9239f, 331.0181f, 1.0f}, // lv3-2_wall_main_death_0006
    {44, 1206, 0, 405, 758, -214.9732f, 342.0268f, 1.0f}, // lv3-2_wall_main_death_0007
    {44, 777, 766, 403, 760, -214.9975f, 342.0761f, 1.0f}, // lv3-2_wall_main_death_0008
    {44, 802, 0, 402, 760, -214.9733f, 342.018f, 1.0f}, // lv3-2_wall_main_death_0009
    {44, 390, 0, 410, 764, -220.9732f, 347.0761f, 1.0f}, // lv3-2_wall_main_death_0010
    {46, 1640, 0, 146, 665, 53.0129f, 249.0761f, 1.0f}, // lv3-2_wall_main_death_top_0001
    {46, 1491, 0, 147, 667, 52.0268f, 250.0761f, 1.0f}, // lv3-2_wall_main_death_top_0002
    {46, 923, 0, 150, 671, 51.0761f, 254.0268f, 1.0f}, // lv3-2_wall_main_death_top_0003
    {46, 775, 0, 146, 678, 48.0129f, 262.0268f, 1.0f}, // lv3-2_wall_main_death_top_0004
    {46, 397, 699, 146, 694, 54.0129f, 277.0761f, 1.0f}, // lv3-2_wall_main_death_top_0005
    {45, 1331, 715, 142, 701, 55.0429f, 284.0268f, 1.0f}, // lv3-2_wall_main_death_top_0006
    {45, 1714, 0, 144, 712, 55.0268f, 296.0268f, 1.0f}, // lv3-2_wall_main_death_top_0007
    {45, 1860, 0, 147, 709, 55.0761f, 292.0761f, 1.0f}, // lv3-2_wall_main_death_top_0008
    {45, 1565, 0, 147, 712, 54.0268f, 295.0267f, 1.0f}, // lv3-2_wall_main_death_top_0009
    {45, 1191, 715, 138, 702, 51.0129f, 285.0761f, 1.0f}, // lv3-2_wall_main_death_top_0010
    {45, 1551, 1426, 377, 592, -190.9871f, 176.0268f, 1.0f}, // lv3-2_wall_main_death_boil_0001
    {45, 791, 1433, 378, 594, -190.9239f, 176.0761f, 1.0f}, // lv3-2_wall_main_death_boil_0002
    {45, 1171, 1433, 378, 594, -190.9732f, 176.018f, 1.0f}, // lv3-2_wall_main_death_boil_0003
    {46, 1491, 669, 131, 513, 55.0268f, 97.0761f, 1.0f}, // lv3-2_wall_main_death_boil_top_0001
    {45, 270, 1481, 133, 513, 56.0513f, 96.0761f, 1.0f}, // lv3-2_wall_main_death_boil_top_0002
    {44, 1765, 1501, 132, 516, 55.0429f, 99.0268f, 1.0f}, // lv3-2_wall_main_death_boil_top_0003
    {46, 925, 1031, 364, 228, -169.9239f, -198.9732f, 1.0f}, // lv3-2_wall_intro_0001
    {46, 0, 1412, 379, 465, -191.9239f, 46.0761f, 1.0f}, // lv3-2_wall_intro_0002
    {46, 1075, 0, 414, 670, -223.9239f, 252.0631f, 1.0f}, // lv3-2_wall_intro_0003
    {46, 1640, 667, 376, 637, -183.9239f, 214.0513f, 1.0f}, // lv3-2_wall_intro_0004
    {46, 545, 1384, 381, 662, -188.9239f, 245.0761f, 1.0f}, // lv3-2_wall_intro_0005
    {46, 545, 699, 378, 683, -185.9239f, 259.0761f, 1.0f}, // lv3-2_wall_intro_0006
    {45, 0, 0, 379, 740, -188.9733f, 322.0761f, 1.0f}, // lv3-2_wall_intro_0007
    {43, 385, 978, 385, 844, -192.9239f, 422.0761f, 1.0f}, // lv3-2_wall_intro_0008
    {43, 1577, 0, 386, 824, -193.9403f, 408.0129f, 1.0f}, // lv3-2_wall_intro_0009
    {43, 1200, 0, 375, 838, -184.954f, 420.0129f, 1.0f}, // lv3-2_wall_intro_0010
    {43, 772, 978, 383, 844, -194.9109f, 428.0761f, 1.0f}, // lv3-2_wall_intro_0011
    {43, 0, 978, 383, 845, -190.9239f, 421.0761f, 1.0f}, // lv3-2_wall_intro_0012
    {44, 0, 0, 388, 774, -193.9239f, 357.0335f, 1.0f}, // lv3-2_wall_intro_0013
    {46, 928, 1563, 191, 299, -134.9239f, 45.0267f, 1.0f}, // lv3-2_wall_shield_boil_0001
    {46, 1291, 1031, 191, 309, -136.9239f, 45.0761f, 1.0f}, // lv3-2_wall_shield_boil_0002
    {46, 1788, 311, 190, 300, -134.9571f, 46.0268f, 1.0f}, // lv3-2_wall_shield_boil_0003
    {47, 195, 825, 159, 171, -110.9239f, -38.9732f, 1.0f}, // lv3-2_wall_face_death_0001
    {47, 272, 612, 142, 171, -112.9239f, -39.9732f, 1.0f}, // lv3-2_wall_face_death_0002
    {47, 102, 1808, 136, 187, -107.9239f, -26.9487f, 1.0f}, // lv3-2_wall_face_death_0003
    {47, 259, 0, 134, 202, -108.9732f, -16.9637f, 1.0f}, // lv3-2_wall_face_death_0004
    {46, 1354, 1342, 127, 226, -102.9733f, 0.0761f, 1.0f}, // lv3-2_wall_face_death_0005
    {43, 1902, 1606, 123, 232, -100.9239f, 4.0564f, 1.0f}, // lv3-2_wall_face_death_0006
    {43, 1037, 510, 116, 240, -98.9733f, 8.0268f, 1.0f}, // lv3-2_wall_face_death_0007
    {47, 392, 403, 108, 160, -96.9239f, -51.9732f, 1.0f}, // lv3-2_wall_face_attack_0001
    {45, 671, 1873, 111, 169, -98.9239f, -49.9733f, 1.0f}, // lv3-2_wall_face_attack_0002
    {47, 239, 1219, 111, 179, -97.9239f, -45.9239f, 1.0f}, // lv3-2_wall_face_attack_0003
    {47, 226, 1613, 108, 183, -94.9871f, -43.9733f, 1.0f}, // lv3-2_wall_face_attack_0004
    {47, 0, 1618, 111, 188, -97.9239f, -42.9487f, 1.0f}, // lv3-2_wall_face_attack_0005
    {47, 114, 1424, 111, 187, -97.9239f, -42.9571f, 1.0f}, // lv3-2_wall_face_attack_0006
    {47, 0, 1424, 112, 192, -98.9239f, -38.9436f, 1.0f}, // lv3-2_wall_face_attack_0007
    {46, 1591, 1819, 190, 210, -152.9733f, -11.9239f, 1.0f}, // lv3-2_wall_face_attack_0008
    {46, 1586, 1607, 209, 210, -173.9239f, -6.9733f, 1.0f}, // lv3-2_wall_face_attack_0009
    {47, 0, 832, 193, 201, -159.9239f, -16.9239f, 1.0f}, // lv3-2_wall_face_attack_0010
    {47, 395, 0, 182, 196, -147.9571f, -19.9733f, 1.0f}, // lv3-2_wall_face_attack_0011
    {46, 928, 1864, 159, 183, -127.9418f, -28.9732f, 1.0f}, // lv3-2_wall_face_attack_0012
    {47, 434, 198, 127, 158, -113.9733f, -50.9239f, 1.0f}, // lv3-2_wall_face_attack_0013
    {47, 416, 565, 114, 153, -104.9733f, -55.9732f, 1.0f}, // lv3-2_wall_face_attack_0014
    {47, 277, 998, 115, 154, -103.9239f, -53.9239f, 1.0f}, // lv3-2_wall_face_attack_0015
    {47, 502, 358, 109, 153, -97.9239f, -54.9487f, 1.0f}, // lv3-2_wall_face_attack_0016
    {47, 563, 198, 111, 151, -99.9871f, -56.9571f, 1.0f}, // lv3-2_wall_face_attack_0017
    {46, 1484, 1306, 191, 299, -134.9239f, 45.0267f, 1.0f}, // lv3-2_wall_idle_face+shield_boil_0001
    {46, 1788, 0, 191, 309, -136.9239f, 45.0761f, 1.0f}, // lv3-2_wall_idle_face+shield_boil_0002
    {46, 928, 1261, 190, 300, -134.9571f, 46.0268f, 1.0f}, // lv3-2_wall_idle_face+shield_boil_0003
    {44, 1096, 1830, 80, 56, -48.4732f, 10.5429f, 1.0f}, // lv3-2_wall_attack_spit_idle_boil_0001
    {44, 1096, 1717, 82, 55, -47.4732f, 10.5761f, 1.0f}, // lv3-2_wall_attack_spit_idle_boil_0002
    {44, 1096, 1774, 81, 54, -47.4732f, 10.5268f, 1.0f}, // lv3-2_wall_attack_spit_idle_boil_0003
    {44, 1096, 1888, 67, 58, -30.4732f, 36.7761f, 1.0f}, // lv3-2_wall_attack_spit_idle_0004
    {45, 128, 1996, 113, 50, -54.4732f, 30.7267f, 1.0f}, // lv3-2_wall_attack_spit_idle_0005
    {45, 0, 1996, 126, 39, -59.4239f, 19.7267f, 1.0f}, // lv3-2_wall_attack_spit_idle_0006
    {43, 307, 1825, 139, 54, -66.4733f, 29.7761f, 1.0f}, // lv3-2_wall_attack_spit_idle_0007
    {46, 925, 892, 147, 94, -70.4436f, 67.7761f, 1.0f}, // lv3-2_wall_attack_spit_idle_0008
    {44, 1096, 1528, 76, 98, -66.4733f, 105.7761f, 1.0f}, // lv3-2_wall_attack_spit_idle_0009
    {46, 1946, 1920, 100, 76, -59.4239f, 20.5761f, 1.0f}, // pink_lv3-2_wall_attack_spit_idle_boil_0001
    {46, 1677, 1521, 100, 73, -57.4239f, 20.5761f, 1.0f}, // pink_lv3-2_wall_attack_spit_idle_boil_0002
    {46, 1797, 1727, 99, 71, -56.4733f, 19.5761f, 1.0f}, // pink_lv3-2_wall_attack_spit_idle_boil_0003
    {45, 1475, 1014, 87, 76, -39.4732f, 45.7761f, 1.0f}, // pink_lv3-2_wall_attack_spit_idle_0004
    {46, 1120, 1261, 131, 70, -63.4239f, 41.7761f, 1.0f}, // pink_lv3-2_wall_attack_spit_idle_0005
    {43, 160, 1825, 145, 57, -69.4239f, 28.7761f, 1.0f}, // pink_lv3-2_wall_attack_spit_idle_0006
    {43, 0, 1825, 158, 71, -75.4239f, 38.7761f, 1.0f}, // pink_lv3-2_wall_attack_spit_idle_0007
    {43, 1313, 1913, 165, 111, -79.4239f, 76.7761f, 1.0f}, // pink_lv3-2_wall_attack_spit_idle_0008
    {46, 1484, 1184, 92, 116, -75.4239f, 115.7761f, 1.0f}, // pink_lv3-2_wall_attack_spit_idle_0009
    {44, 1096, 1628, 67, 87, -3.4733f, 43.5267f, 1.0f}, // lv3-2_wall_attack_spit_intro_0001
    {43, 1965, 647, 38, 123, -0.4487f, 64.5761f, 1.0f}, // lv3-2_wall_attack_spit_intro_0002
    {43, 1155, 676, 42, 144, -9.4733f, 73.5513f, 1.0f}, // lv3-2_wall_attack_spit_intro_0003
    {43, 1965, 342, 46, 161, -14.4239f, 82.5761f, 1.0f}, // lv3-2_wall_attack_spit_intro_0004
    {43, 1155, 510, 39, 164, -18.4436f, 81.5761f, 1.0f}, // lv3-2_wall_attack_spit_intro_0005
    {45, 1475, 908, 86, 104, -12.4239f, 52.5761f, 1.0f}, // pink_lv3-2_wall_attack_spit_intro_0001
    {43, 1965, 505, 56, 140, -10.4239f, 73.5761f, 1.0f}, // pink_lv3-2_wall_attack_spit_intro_0002
    {43, 1965, 179, 61, 161, -18.4733f, 82.5761f, 1.0f}, // pink_lv3-2_wall_attack_spit_intro_0003
    {43, 1965, 0, 62, 177, -23.4773f, 90.5761f, 1.0f}, // pink_lv3-2_wall_attack_spit_intro_0004
    {43, 1990, 1840, 58, 181, -28.4239f, 90.5f, 1.0f}, // pink_lv3-2_wall_attack_spit_intro_0005
    {42, 0, 653, 520, 647, -498.1996f, 567.5558f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0001
    {41, 1500, 0, 519, 652, -501.2853f, 564.5078f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0002
    {42, 0, 0, 534, 651, -493.6278f, 532.5051f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0003
    {41, 1378, 759, 561, 661, -479.9123f, 550.7924f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0004
    {37, 706, 981, 563, 880, -470.8649f, 570.6035f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0005
    {41, 0, 1284, 550, 683, -434.194f, 605.6544f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0006
    {38, 1444, 872, 545, 692, -457.1284f, 626.9894f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0007
    {40, 1588, 637, 417, 689, -332.1277f, 655.9444f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0008
    {36, 1505, 0, 481, 876, -293.9914f, 662.0402f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0009
    {40, 1588, 1328, 388, 674, -277.228f, 669.6598f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0010
    {33, 1275, 0, 374, 894, -258.9407f, 690.995f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0011
    {33, 1651, 0, 359, 799, -219.4146f, 712.3302f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0012
    {39, 1562, 969, 432, 690, -135.5015f, 698.6147f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0013
    {38, 1444, 0, 524, 870, -126.3956f, 665.088f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0014
    {41, 552, 1284, 632, 677, -173.6f, 622.4176f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0015
    {41, 0, 0, 777, 653, -243.7766f, 576.6994f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0016
    {40, 734, 0, 901, 635, -230.0611f, 492.832f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0017
    {34, 0, 1224, 987, 630, -155.3879f, 436.4968f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0018
    {34, 0, 628, 1153, 594, -234.6329f, 332.7936f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0019
    {34, 0, 0, 1177, 626, -106.6429f, 331.2484f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0020
    {33, 0, 931, 1202, 719, 85.4701f, 261.1682f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0021
    {33, 0, 0, 1273, 929, 73.2786f, 354.1286f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0022
    {40, 691, 967, 895, 820, -63.8762f, 319.1532f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0023
    {41, 779, 0, 719, 757, -59.3044f, 171.2974f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0024
    {41, 0, 655, 698, 627, -67.0372f, 44.8437f, 1.8791f}, // lv3-2_giant_chase_tripandfall_0025
    {39, 769, 970, 791, 967, -472.4239f, 563.0761f, 1.233f}, // lv3-2_giant_chase_run_0001
    {39, 0, 973, 767, 969, -465.4733f, 562.0267f, 1.233f}, // lv3-2_giant_chase_run_0002
    {40, 0, 0, 732, 965, -441.4571f, 550.0761f, 1.233f}, // lv3-2_giant_chase_run_0003
    {40, 0, 967, 689, 955, -418.4665f, 539.0761f, 1.233f}, // lv3-2_giant_chase_run_0005
    {38, 737, 0, 678, 971, -412.4571f, 563.0429f, 1.233f}, // lv3-2_giant_chase_run_0006
    {39, 1289, 0, 664, 967, -414.4239f, 575.0761f, 1.233f}, // lv3-2_giant_chase_run_0007
    {39, 0, 0, 646, 971, -410.4733f, 588.0761f, 1.233f}, // lv3-2_giant_chase_run_0008
    {39, 648, 0, 639, 968, -408.4239f, 590.0761f, 1.233f}, // lv3-2_giant_chase_run_0009
    {36, 1389, 986, 612, 983, -408.4239f, 625.0761f, 1.233f}, // lv3-2_giant_chase_run_0011
    {35, 1362, 0, 606, 987, -402.4239f, 645.0267f, 1.233f}, // lv3-2_giant_chase_run_0012
    {33, 1204, 931, 602, 1028, -405.4239f, 658.0761f, 1.233f}, // lv3-2_giant_chase_run_0013
    {35, 762, 992, 593, 990, -400.4733f, 655.0761f, 1.233f}, // lv3-2_giant_chase_run_0014
    {35, 1357, 992, 600, 988, -403.4239f, 643.0761f, 1.233f}, // lv3-2_giant_chase_run_0015
    {36, 783, 986, 604, 984, -407.4239f, 612.0129f, 1.233f}, // lv3-2_giant_chase_run_0017
    {34, 1179, 0, 605, 1026, -413.4239f, 602.0761f, 1.233f}, // lv3-2_giant_chase_run_0018
    {34, 1155, 1028, 606, 1004, -418.4239f, 616.0761f, 1.233f}, // lv3-2_giant_chase_run_0019
    {35, 758, 0, 602, 990, -412.4239f, 584.0761f, 1.233f}, // lv3-2_giant_chase_run_0020
    {37, 1344, 979, 621, 975, -418.4732f, 567.076f, 1.233f}, // lv3-2_giant_chase_run_0021
    {37, 1344, 0, 641, 977, -413.4239f, 563.0761f, 1.233f}, // lv3-2_giant_chase_run_0023
    {37, 0, 0, 650, 982, -411.4239f, 576.0429f, 1.233f}, // lv3-2_giant_chase_run_0024
    {38, 0, 976, 656, 973, -407.4239f, 580.0761f, 1.233f}, // lv3-2_giant_chase_run_0025
    {37, 0, 984, 704, 980, -407.4239f, 597.0267f, 1.233f}, // lv3-2_giant_chase_run_0026
    {37, 652, 0, 690, 979, -415.4239f, 608.0761f, 1.233f}, // lv3-2_giant_chase_run_0027
    {38, 0, 0, 735, 974, -439.4239f, 621.0761f, 1.233f}, // lv3-2_giant_chase_run_0029
    {36, 758, 0, 745, 984, -444.4733f, 639.0761f, 1.233f}, // lv3-2_giant_chase_run_0030
    {35, 0, 0, 756, 997, -451.4733f, 658.0761f, 1.233f}, // lv3-2_giant_chase_run_0031
    {36, 0, 0, 756, 987, -451.4239f, 642.0761f, 1.233f}, // lv3-2_giant_chase_run_0032
    {35, 0, 999, 760, 994, -453.4571f, 639.0761f, 1.233f}, // lv3-2_giant_chase_run_0033
    {36, 0, 989, 781, 984, -467.4239f, 597.0761f, 1.233f}, // lv3-2_giant_chase_run_0035
    {38, 658, 976, 784, 971, -471.4733f, 575.0761f, 1.233f}, // lv3-2_giant_chase_run_0036
    {34, 1867, 1951, 98, 96, 215.5761f, 316.0761f, 1.0f}, // lv3-3_giant_chance_blink_0001
    {33, 1082, 1812, 107, 93, 207.5267f, 305.0761f, 1.0f}, // lv3-3_giant_chance_blink_0002
    {34, 919, 1961, 101, 83, 212.5761f, 287.0761f, 1.0f}, // lv3-3_giant_chance_blink_0003
    {34, 528, 1856, 389, 160, -78.4239f, 361.0267f, 1.0f}, // lv3-3_giant_chance_blink_0005
    {34, 989, 1680, 101, 99, 213.5513f, 309.0304f, 1.0f}, // lv3-3_giant_chance_blink_0006
    {34, 1763, 1951, 102, 88, 218.5267f, 311.006f, 1.0f}, // lv3-3_giant_chance_blink_0007
    {33, 1946, 801, 101, 110, 209.5267f, 341.0761f, 1.0f}, // lv3-3_giant_chance_blink_0008
    {33, 591, 1930, 94, 102, 214.5761f, 337.0761f, 1.0f}, // lv3-3_giant_chance_blink_0009
    {50, 0, 392, 280, 331, -115.4733f, 156.0761f, 1.0f}, // lv3-2_giant_peek_nose_brow_0001
    {49, 695, 452, 266, 333, -116.4239f, 159.0761f, 1.0f}, // lv3-2_giant_peek_nose_brow_0002
    {50, 0, 725, 257, 331, -112.4239f, 157.0429f, 1.0f}, // lv3-2_giant_peek_nose_brow_0003
    {50, 0, 1058, 272, 330, -117.4571f, 158.0429f, 1.0f}, // lv3-2_giant_peek_nose_brow_0004
    {49, 693, 1314, 367, 550, -166.4239f, 264.0761f, 1.0f}, // lv3-2_giant_peek_0001
    {49, 330, 1314, 361, 553, -163.4239f, 267.0761f, 1.0f}, // lv3-2_giant_peek_0002
    {49, 1062, 1314, 360, 550, -163.4239f, 266.0761f, 1.0f}, // lv3-2_giant_peek_0003
    {49, 1424, 1314, 364, 547, -162.4733f, 266.0761f, 1.0f}, // lv3-2_giant_peek_0004
    {48, 1887, 328, 128, 164, -32.4571f, 89.0761f, 1.0f}, // lv3-2_giant_peek_blink_0001
    {49, 457, 1869, 124, 155, -27.4733f, 79.0761f, 1.0f}, // lv3-2_giant_peek_blink_0002
    {49, 330, 1869, 125, 156, -28.4239f, 83.0761f, 1.0f}, // lv3-2_giant_peek_blink_0003
    {49, 712, 1866, 128, 151, -26.4637f, 81.0267f, 1.0f}, // lv3-2_giant_peek_blink_0004
    {49, 583, 1869, 127, 154, -29.4733f, 80.0335f, 1.0f}, // lv3-2_giant_peek_blink_0005
    {48, 1937, 1215, 55, 73, -21.4239f, 8.0267f, 1.0f}, // lv3-2_giant_peek_pupil_left_0001
    {48, 1980, 1961, 59, 81, -24.4239f, 8.0761f, 1.0f}, // lv3-2_giant_peek_pupil_left_0002
    {48, 1994, 1215, 54, 69, -18.4239f, 9.0761f, 1.0f}, // lv3-2_giant_peek_pupil_left_0003
    {48, 197, 1918, 55, 77, 12.5429f, 14.0267f, 1.0f}, // lv3-2_giant_peek_pupil_c_to_r_0001
    {48, 311, 1918, 54, 77, 15.5267f, 14.0429f, 1.0f}, // lv3-2_giant_peek_pupil_c_to_r_0002
    {48, 1980, 1875, 61, 84, 18.5761f, 14.0429f, 1.0f}, // lv3-2_giant_peek_pupil_c_to_r_0003
    {48, 1280, 1588, 59, 81, 27.5761f, 17.0761f, 1.0f}, // lv3-2_giant_peek_pupil_c_to_r_0004
    {48, 1937, 985, 61, 77, 28.5267f, 15.0267f, 1.0f}, // lv3-2_giant_peek_pupil_c_to_r_0005
    {48, 1461, 1588, 56, 78, 10.5429f, 12.0761f, 1.0f}, // lv3-2_giant_peek_pupil_centre_0001
    {48, 1341, 1588, 58, 80, 9.5761f, 14.0268f, 1.0f}, // lv3-2_giant_peek_pupil_centre_0002
    {48, 1401, 1588, 58, 79, 10.5761f, 13.0268f, 1.0f}, // lv3-2_giant_peek_pupil_centre_0003
    {48, 367, 1918, 54, 77, 14.5761f, 14.0664f, 1.0f}, // lv3-2_giant_peek_pupil_centre_0004
    {48, 1937, 1064, 56, 74, -17.4239f, 10.0429f, 1.0f}, // lv3-2_giant_peek_pupil_l_to_c_0001
    {48, 1995, 1064, 52, 74, -4.4239f, 11.0761f, 1.0f}, // lv3-2_giant_peek_pupil_l_to_c_0002
    {48, 254, 1918, 55, 77, 2.5761f, 15.0761f, 1.0f}, // lv3-2_giant_peek_pupil_l_to_c_0003
    {48, 1519, 1588, 56, 78, 5.5267f, 15.0761f, 1.0f}, // lv3-2_giant_peek_pupil_l_to_c_0004
    {48, 1937, 1140, 57, 73, 8.5429f, 12.0761f, 1.0f}, // lv3-2_giant_peek_pupil_l_to_c_0005
    {48, 1937, 1290, 60, 71, 27.5267f, 10.0761f, 1.0f}, // lv3-2_giant_peek_pupil_right_0001
    {48, 1937, 1433, 57, 66, 31.5761f, 10.0761f, 1.0f}, // lv3-2_giant_peek_pupil_right_0002
    {48, 1937, 1363, 58, 68, 30.5761f, 12.0761f, 1.0f}, // lv3-2_giant_peek_pupil_right_0003
    {20, 0, 0, 337, 879, -166.9733f, 438.5761f, 1.0f}, // lv2-2_scale_main_back_0001
    {20, 1685, 880, 328, 878, -161.9487f, 440.5761f, 1.0f}, // lv2-2_scale_main_back_0002
    {20, 1017, 0, 331, 878, -161.9732f, 440.5761f, 1.0f}, // lv2-2_scale_main_back_0003
    {21, 329, 774, 310, 76, -154.8911f, -363.4239f, 1.0f}, // lv2-2_scale_main_front_0001
    {22, 1694, 1049, 305, 74, -149.9487f, -363.4239f, 1.0f}, // lv2-2_scale_main_front_0002
    {22, 1694, 973, 306, 74, -151.9239f, -363.4239f, 1.0f}, // lv2-2_scale_main_front_0003
    {20, 337, 881, 337, 878, -166.9733f, 438.5761f, 1.0f}, // lv2-2_scale_eyes_trans_down_back_0001
    {20, 339, 0, 337, 878, -166.9733f, 438.5761f, 1.0f}, // lv2-2_scale_eyes_trans_down_back_0002
    {22, 446, 1968, 310, 76, -154.8911f, -363.4239f, 1.0f}, // lv2-2_scale_eyes_trans_down_front_0001
    {22, 758, 1943, 310, 76, -154.8911f, -363.4239f, 1.0f}, // lv2-2_scale_eyes_trans_down_front_0002
    {20, 676, 880, 337, 878, -166.9733f, 438.5761f, 1.0f}, // lv2-2_scale_eyes_down_back_0001
    {20, 1354, 880, 329, 878, -162.9487f, 440.5761f, 1.0f}, // lv2-2_scale_eyes_down_back_0002
    {20, 1350, 0, 331, 878, -161.9732f, 440.5761f, 1.0f}, // lv2-2_scale_eyes_down_back_0003
    {22, 1070, 1942, 310, 76, -154.8911f, -363.4239f, 1.0f}, // lv2-2_scale_eyes_down_front_0001
    {22, 1694, 897, 307, 74, -151.9571f, -363.4239f, 1.0f}, // lv2-2_scale_eyes_down_front_0002
    {22, 1694, 1201, 303, 74, -147.9733f, -363.4239f, 1.0f}, // lv2-2_scale_eyes_down_front_0003
    {20, 678, 0, 337, 878, -166.9733f, 438.5761f, 1.0f}, // lv2-2_scale_eyes_trans_up_back_0001
    {20, 0, 881, 335, 879, -164.9733f, 438.5761f, 1.0f}, // lv2-2_scale_eyes_trans_up_back_0002
    {22, 1694, 819, 309, 76, -154.8911f, -363.4239f, 1.0f}, // lv2-2_scale_eyes_trans_up_front_0001
    {22, 1382, 1941, 310, 76, -154.8911f, -363.4239f, 1.0f}, // lv2-2_scale_eyes_trans_up_front_0002
    {20, 1015, 880, 337, 878, -166.9733f, 438.5761f, 1.0f}, // lv2-2_scale_eyes_up_back_0001
    {21, 0, 0, 327, 878, -160.9487f, 440.5761f, 1.0f}, // lv2-2_scale_eyes_up_back_0002
    {20, 1683, 0, 331, 878, -161.9732f, 440.5761f, 1.0f}, // lv2-2_scale_eyes_up_back_0003
    {22, 1694, 741, 310, 76, -154.8911f, -363.4239f, 1.0f}, // lv2-2_scale_eyes_up_front_0001
    {22, 1694, 1125, 305, 74, -149.9487f, -363.4239f, 1.0f}, // lv2-2_scale_eyes_up_front_0002
    {22, 1694, 1277, 303, 74, -147.9239f, -363.4239f, 1.0f}, // lv2-2_scale_eyes_up_front_0003
    {33, 1329, 1961, 245, 70, -144.9239f, 58.0761f, 1.0f}, // giant_platform_a_0001
    {33, 1082, 1961, 245, 73, -144.9239f, 58.0268f, 1.0f}, // giant_platform_a_0002
    {33, 1576, 1961, 244, 72, -143.9239f, 57.0268f, 1.0f}, // giant_platform_a_0003
    {40, 691, 1789, 266, 115, -147.9239f, 59.0267f, 1.0f}, // giant_platform_b_0001
    {40, 849, 1906, 266, 114, -144.9239f, 59.0267f, 1.0f}, // giant_platform_b_0002
    {40, 580, 1924, 267, 114, -146.9732f, 59.0268f, 1.0f}, // giant_platform_b_0003
    {40, 0, 1924, 289, 112, -146.9571f, 55.0429f, 1.0f}, // giant_platform_c_0001
    {40, 1637, 512, 289, 114, -146.9733f, 56.0267f, 1.0f}, // giant_platform_c_0002
    {40, 291, 1924, 287, 112, -144.9571f, 55.0761f, 1.0f}, // giant_platform_c_0003
    {37, 998, 1863, 290, 100, -145.9239f, 55.0363f, 1.0f}, // giant_platform_d_0001
    {37, 706, 1863, 290, 101, -144.9732f, 54.0268f, 1.0f}, // giant_platform_d_0002
    {36, 1505, 878, 291, 101, -145.9239f, 55.0597f, 1.0f}, // giant_platform_d_0003
    {33, 296, 1930, 293, 110, -146.9239f, 57.0267f, 1.0f}, // giant_platform_e_0001
    {33, 0, 1930, 294, 110, -145.9733f, 56.0268f, 1.0f}, // giant_platform_e_0002
    {33, 1651, 801, 293, 110, -146.9239f, 57.0267f, 1.0f}, // giant_platform_e_0003
    {34, 919, 1856, 198, 103, -146.9239f, 55.0761f, 1.0f}, // giant_small_platform_a_0001
    {39, 0, 1944, 196, 104, -146.9733f, 54.0267f, 1.0f}, // giant_small_platform_a_0002
    {36, 1798, 878, 197, 102, -146.9239f, 54.0761f, 1.0f}, // giant_small_platform_a_0003
    {34, 989, 1293, 155, 69, -145.9239f, 57.0002f, 1.0f}, // giant_small_platform_b_0001
    {33, 1822, 1955, 157, 69, -146.9239f, 57.0268f, 1.0f}, // giant_small_platform_b_0002
    {34, 989, 1224, 156, 67, -145.9239f, 57.0761f, 1.0f}, // giant_small_platform_b_0003
    {34, 989, 1364, 152, 103, -146.9239f, 55.0761f, 1.0f}, // giant_small_platform_c_0001
    {34, 989, 1574, 148, 104, -145.9733f, 55.0761f, 1.0f}, // giant_small_platform_c_0002
    {34, 989, 1469, 151, 103, -146.9239f, 55.0761f, 1.0f}, // giant_small_platform_c_0003
    {33, 1984, 991, 55, 76, -25.4239f, 39.5761f, 1.0f}, // b_giant_platform_pieces_0001
    {33, 1994, 1300, 52, 75, -25.4239f, 38.5761f, 1.0f}, // b_giant_platform_pieces_0002
    {33, 1994, 1453, 51, 72, -21.4732f, 39.5597f, 1.0f}, // b_giant_platform_pieces_0003
    {33, 1984, 1377, 55, 74, -25.4239f, 37.5513f, 1.0f}, // b_giant_platform_pieces_0004
    {33, 1984, 913, 56, 76, -28.4239f, 41.5761f, 1.0f}, // b_giant_platform_pieces_0005
    {33, 1994, 1146, 54, 75, -30.4239f, 39.5582f, 1.0f}, // b_giant_platform_pieces_0006
    {33, 1984, 1069, 56, 75, -25.4239f, 39.5429f, 1.0f}, // b_giant_platform_pieces_0007
    {33, 1994, 1223, 53, 75, -25.4732f, 38.5268f, 1.0f}, // b_giant_platform_pieces_0008
    {33, 2012, 739, 28, 32, -15.9239f, 17.0268f, 1.0f}, // c_giant_platform_pieces_0001
    {34, 2012, 1510, 29, 31, -17.9487f, 17.0268f, 1.0f}, // c_giant_platform_pieces_0002
    {34, 2000, 2018, 29, 30, -16.9732f, 18.0268f, 1.0f}, // c_giant_platform_pieces_0003
    {34, 615, 2018, 29, 29, -14.9732f, 15.0761f, 1.0f}, // c_giant_platform_pieces_0004
    {34, 528, 2018, 29, 30, -17.994f, 16.0761f, 1.0f}, // c_giant_platform_pieces_0005
    {34, 1125, 1781, 28, 31, -18.9732f, 17.0268f, 1.0f}, // c_giant_platform_pieces_0006
    {34, 559, 2018, 27, 30, -14.9733f, 15.0429f, 1.0f}, // c_giant_platform_pieces_0007
    {34, 588, 2018, 25, 30, -18.9732f, 17.0761f, 1.0f}, // c_giant_platform_pieces_0008
    {33, 2012, 303, 31, 34, -13.9732f, 16.5268f, 1.0f}, // d_giant_platform_pieces_0001
    {34, 2012, 1543, 29, 31, -15.9732f, 16.5268f, 1.0f}, // d_giant_platform_pieces_0002
    {33, 2012, 471, 32, 32, -15.9733f, 17.5761f, 1.0f}, // d_giant_platform_pieces_0003
    {33, 2012, 639, 30, 32, -13.9732f, 15.5761f, 1.0f}, // d_giant_platform_pieces_0004
    {33, 2012, 673, 32, 30, -15.9732f, 16.5761f, 1.0f}, // d_giant_platform_pieces_0005
    {34, 1119, 1914, 30, 31, -16.9733f, 16.5268f, 1.0f}, // d_giant_platform_pieces_0006
    {34, 2012, 1576, 29, 31, -11.9239f, 14.5009f, 1.0f}, // d_giant_platform_pieces_0007
    {33, 2012, 505, 32, 31, -15.9732f, 16.5363f, 1.0f}, // d_giant_platform_pieces_0008
    {33, 1610, 896, 33, 30, -16.4732f, 16.5268f, 1.0f}, // e_giant_platform_pieces_0001
    {33, 1540, 896, 33, 31, -18.4733f, 17.5761f, 1.0f}, // e_giant_platform_pieces_0002
    {33, 1575, 896, 33, 31, -16.4732f, 18.5477f, 1.0f}, // e_giant_platform_pieces_0003
    {33, 2012, 339, 34, 30, -18.4239f, 16.5268f, 1.0f}, // e_giant_platform_pieces_0004
    {34, 1119, 1848, 31, 31, -15.4239f, 19.5761f, 1.0f}, // e_giant_platform_pieces_0005
    {33, 1505, 896, 33, 32, -20.5f, 19.5268f, 1.0f}, // e_giant_platform_pieces_0006
    {33, 2012, 538, 32, 31, -15.4733f, 17.5761f, 1.0f}, // e_giant_platform_pieces_0007
    {33, 687, 2005, 35, 33, -19.4733f, 19.5761f, 1.0f}, // e_giant_platform_pieces_0008
    {33, 1981, 1889, 66, 70, -29.4733f, 33.5268f, 1.0f}, // f_giant_platform_pieces_0001
    {34, 1967, 1951, 65, 65, -29.4239f, 30.5268f, 1.0f}, // f_giant_platform_pieces_0002
    {34, 989, 1781, 65, 67, -29.4733f, 33.5268f, 1.0f}, // f_giant_platform_pieces_0003
    {35, 1357, 1982, 64, 65, -28.4732f, 33.5129f, 1.0f}, // f_giant_platform_pieces_0004
    {34, 1056, 1781, 67, 65, -30.4732f, 35.5761f, 1.0f}, // f_giant_platform_pieces_0005
    {33, 1905, 1889, 67, 64, -32.4732f, 32.5761f, 1.0f}, // f_giant_platform_pieces_0006
    {35, 828, 1984, 62, 63, -25.4487f, 31.5268f, 1.0f}, // f_giant_platform_pieces_0007
    {33, 1981, 1961, 67, 67, -30.4239f, 31.5268f, 1.0f}, // f_giant_platform_pieces_0008
    {33, 2012, 272, 35, 29, -16.9239f, 14.5268f, 1.0f}, // g_giant_platform_pieces_0001
    {33, 2012, 76, 36, 28, -17.9732f, 14.5268f, 1.0f}, // g_giant_platform_pieces_0002
    {33, 2012, 176, 35, 30, -15.9733f, 16.5761f, 1.0f}, // g_giant_platform_pieces_0003
    {33, 2012, 442, 33, 27, -16.9732f, 13.5165f, 1.0f}, // g_giant_platform_pieces_0004
    {33, 2012, 208, 35, 30, -15.9239f, 17.5761f, 1.0f}, // g_giant_platform_pieces_0005
    {33, 1354, 896, 37, 30, -18.9239f, 16.5761f, 1.0f}, // g_giant_platform_pieces_0006
    {33, 2012, 240, 35, 30, -15.0f, 14.5761f, 1.0f}, // g_giant_platform_pieces_0007
    {33, 1275, 896, 38, 29, -17.9239f, 16.5268f, 1.0f}, // g_giant_platform_pieces_0008
    {35, 892, 1984, 63, 61, -29.9871f, 30.5268f, 1.0f}, // h_giant_platform_pieces_0001
    {34, 1092, 1680, 61, 61, -28.9732f, 30.5268f, 1.0f}, // h_giant_platform_pieces_0002
    {35, 762, 1984, 64, 60, -31.9239f, 31.5267f, 1.0f}, // h_giant_platform_pieces_0003
    {35, 1280, 1984, 62, 60, -26.9732f, 30.5268f, 1.0f}, // h_giant_platform_pieces_0004
    {35, 957, 1984, 63, 61, -29.9732f, 31.5268f, 1.0f}, // h_giant_platform_pieces_0005
    {35, 1152, 1984, 62, 62, -32.9239f, 32.5513f, 1.0f}, // h_giant_platform_pieces_0006
    {35, 1216, 1984, 62, 61, -27.9733f, 29.5761f, 1.0f}, // h_giant_platform_pieces_0007
    {35, 1022, 1984, 63, 61, -29.9732f, 30.5429f, 1.0f}, // h_giant_platform_pieces_0008
    {34, 1990, 937, 45, 47, -21.4571f, 24.0513f, 1.0f}, // i_giant_platform_pieces_0001
    {33, 2004, 1683, 41, 49, -19.4239f, 25.0541f, 1.0f}, // i_giant_platform_pieces_0002
    {33, 2004, 1577, 42, 51, -22.4239f, 26.0761f, 1.0f}, // i_giant_platform_pieces_0003
    {34, 1111, 1961, 38, 47, -17.4239f, 24.0267f, 1.0f}, // i_giant_platform_pieces_0004
    {33, 2004, 1630, 41, 51, -25.5f, 27.0267f, 1.0f}, // i_giant_platform_pieces_0005
    {33, 2004, 1734, 38, 49, -23.4571f, 27.0268f, 1.0f}, // i_giant_platform_pieces_0006
    {33, 2004, 1835, 37, 48, -19.4239f, 23.0761f, 1.0f}, // i_giant_platform_pieces_0007
    {33, 2004, 1785, 38, 48, -18.4239f, 25.0761f, 1.0f}, // i_giant_platform_pieces_0008
    {33, 2012, 0, 36, 37, -17.4732f, 18.5761f, 1.0f}, // j_giant_platform_pieces_0001
    {33, 1431, 896, 35, 33, -17.4436f, 17.5268f, 1.0f}, // j_giant_platform_pieces_0002
    {33, 1393, 896, 36, 33, -17.4732f, 18.5513f, 1.0f}, // j_giant_platform_pieces_0003
    {33, 2012, 39, 36, 35, -14.4487f, 19.5268f, 1.0f}, // j_giant_platform_pieces_0004
    {33, 1315, 896, 37, 33, -16.4732f, 19.5268f, 1.0f}, // j_giant_platform_pieces_0005
    {33, 687, 1968, 35, 35, -19.4733f, 19.5268f, 1.0f}, // j_giant_platform_pieces_0006
    {33, 2012, 106, 35, 31, -15.4732f, 15.5268f, 1.0f}, // j_giant_platform_pieces_0007
    {33, 1468, 896, 35, 32, -18.4487f, 17.5268f, 1.0f}, // j_giant_platform_pieces_0008
    {33, 2012, 139, 31, 35, -12.9239f, 17.5268f, 1.0f}, // k_giant_platform_pieces_0001
    {33, 2012, 705, 30, 32, -15.9523f, 16.5267f, 1.0f}, // k_giant_platform_pieces_0002
    {33, 2012, 371, 29, 34, -12.9239f, 18.5268f, 1.0f}, // k_giant_platform_pieces_0003
    {33, 2012, 571, 31, 32, -15.9732f, 15.5761f, 1.0f}, // k_giant_platform_pieces_0004
    {33, 2012, 605, 31, 32, -12.9732f, 17.5268f, 1.0f}, // k_giant_platform_pieces_0005
    {34, 1119, 1881, 31, 31, -17.9571f, 17.5268f, 1.0f}, // k_giant_platform_pieces_0006
    {34, 1967, 2018, 31, 30, -12.9239f, 15.5268f, 1.0f}, // k_giant_platform_pieces_0007
    {33, 2012, 407, 29, 33, -14.9732f, 17.5761f, 1.0f}, // k_giant_platform_pieces_0008
    {33, 1082, 1907, 62, 51, -29.4239f, 26.0429f, 1.0f}, // l_giant_platform_pieces_0001
    {33, 1146, 1907, 51, 50, -28.4239f, 24.0429f, 1.0f}, // l_giant_platform_pieces_0002
    {35, 0, 1995, 45, 45, -21.4733f, 21.0513f, 1.0f}, // l_giant_platform_pieces_0003
    {33, 1994, 1527, 51, 48, -26.4733f, 23.0335f, 1.0f}, // l_giant_platform_pieces_0004
    {35, 1087, 1984, 63, 55, -30.4732f, 28.0f, 1.0f}, // l_giant_platform_pieces_0005
    {35, 1487, 1982, 61, 54, -34.5f, 28.0267f, 1.0f}, // l_giant_platform_pieces_0006
    {34, 1990, 882, 58, 53, -27.4239f, 25.0f, 1.0f}, // l_giant_platform_pieces_0007
    {35, 1423, 1982, 62, 55, -31.4733f, 27.0f, 1.0f}, // l_giant_platform_pieces_0008
    {35, 47, 1995, 44, 41, -21.4239f, 18.0268f, 1.0f}, // m_giant_platform_pieces_0001
    {35, 133, 1995, 37, 38, -17.4733f, 16.0268f, 1.0f}, // m_giant_platform_pieces_0002
    {34, 1990, 986, 38, 39, -15.4835f, 18.0267f, 1.0f}, // m_giant_platform_pieces_0003
    {35, 172, 1995, 37, 36, -15.4733f, 16.0761f, 1.0f}, // m_giant_platform_pieces_0004
    {34, 1111, 2010, 42, 38, -18.4733f, 19.0761f, 1.0f}, // m_giant_platform_pieces_0005
    {34, 1092, 1743, 39, 36, -20.4732f, 18.0268f, 1.0f}, // m_giant_platform_pieces_0006
    {33, 687, 1930, 35, 36, -19.4732f, 16.0268f, 1.0f}, // m_giant_platform_pieces_0007
    {35, 93, 1995, 38, 38, -19.4436f, 16.0761f, 1.0f}, // m_giant_platform_pieces_0008
    {0, 880, 1114, 143, 151, -72.9487f, 75.0761f, 1.0f}, // generic_sm_explosion_a_0001
    {0, 1772, 1870, 171, 175, -86.9487f, 81.0267f, 1.0f}, // generic_sm_explosion_a_0002
    {3, 1192, 1019, 186, 209, -95.9733f, 91.0268f, 1.0f}, // generic_sm_explosion_a_0003
    {0, 1770, 0, 207, 241, -104.9239f, 106.0267f, 1.0f}, // generic_sm_explosion_a_0004
    {3, 1017, 1471, 220, 249, -110.9732f, 112.0267f, 1.0f}, // generic_sm_explosion_a_0005
    {3, 848, 575, 240, 266, -120.9487f, 120.0761f, 1.0f}, // generic_sm_explosion_a_0006
    {2, 1528, 1770, 295, 277, -173.9487f, 125.0429f, 1.0f}, // generic_sm_explosion_a_0007
    {3, 323, 647, 264, 291, -134.9239f, 131.0761f, 1.0f}, // generic_sm_explosion_a_0008
    {3, 0, 1254, 264, 302, -132.9239f, 132.0267f, 1.0f}, // generic_sm_explosion_a_0009
    {3, 0, 0, 279, 326, -141.9571f, 139.0041f, 1.0f}, // generic_sm_explosion_a_0010
    {2, 1389, 1090, 284, 345, -141.9239f, 145.0129f, 1.0f}, // generic_sm_explosion_a_0011
    {2, 928, 1695, 297, 331, -150.9403f, 143.0387f, 1.0f}, // generic_sm_explosion_a_0012
    {2, 0, 1693, 305, 342, -155.9239f, 151.0267f, 1.0f}, // generic_sm_explosion_a_0013
    {2, 1708, 735, 309, 352, -157.9733f, 163.0268f, 1.0f}, // generic_sm_explosion_a_0014
    {2, 1395, 735, 311, 353, -160.9733f, 164.0761f, 1.0f}, // generic_sm_explosion_a_0015
    {2, 1708, 1089, 319, 350, -164.9436f, 166.0761f, 1.0f}, // generic_sm_explosion_a_0016
    {2, 973, 1290, 299, 340, -167.9487f, 167.0761f, 1.0f}, // generic_sm_explosion_a_0017
    {3, 1039, 1314, 142, 144, -78.9239f, 75.0268f, 1.0f}, // generic_sm_explosion_b_0001
    {2, 1274, 1437, 162, 181, -87.9732f, 98.0268f, 1.0f}, // generic_sm_explosion_b_0002
    {3, 1192, 1230, 185, 208, -102.9239f, 112.0429f, 1.0f}, // generic_sm_explosion_b_0003
    {3, 1119, 266, 208, 229, -115.9239f, 125.0429f, 1.0f}, // generic_sm_explosion_b_0004
    {3, 813, 1217, 224, 252, -120.9239f, 138.0267f, 1.0f}, // generic_sm_explosion_b_0005
    {3, 552, 1787, 238, 259, -130.9637f, 143.0761f, 1.0f}, // generic_sm_explosion_b_0006
    {3, 589, 575, 257, 271, -137.9239f, 145.0267f, 1.0f}, // generic_sm_explosion_b_0007
    {3, 545, 1241, 266, 279, -144.9239f, 151.0268f, 1.0f}, // generic_sm_explosion_b_0008
    {3, 301, 946, 282, 293, -148.9239f, 155.0267f, 1.0f}, // generic_sm_explosion_b_0009
    {3, 0, 946, 299, 306, -160.9239f, 161.0761f, 1.0f}, // generic_sm_explosion_b_0010
    {3, 277, 328, 306, 317, -163.9239f, 168.0267f, 1.0f}, // generic_sm_explosion_b_0011
    {2, 1528, 1441, 317, 327, -171.9732f, 172.0268f, 1.0f}, // generic_sm_explosion_b_0012
    {2, 307, 1693, 320, 340, -170.9732f, 179.0761f, 1.0f}, // generic_sm_explosion_b_0013
    {2, 711, 686, 328, 357, -172.9327f, 194.0761f, 1.0f}, // generic_sm_explosion_b_0014
    {1, 1175, 1074, 331, 366, -168.9732f, 197.0268f, 1.0f}, // generic_sm_explosion_b_0015
    {1, 786, 1562, 336, 383, -176.9239f, 208.0564f, 1.0f}, // generic_sm_explosion_b_0016
    {1, 818, 834, 344, 396, -176.9571f, 217.0761f, 1.0f}, // generic_sm_explosion_b_0017
    {1, 0, 825, 365, 401, -194.9733f, 219.0761f, 1.0f}, // generic_sm_explosion_b_0018
    {1, 1052, 423, 357, 409, -188.9403f, 224.0268f, 1.0f}, // generic_sm_explosion_b_0019
    {1, 367, 1131, 368, 391, -190.9733f, 220.0268f, 1.0f}, // generic_sm_explosion_b_0020
    {1, 1269, 1888, 147, 143, -76.9732f, 68.0761f, 1.0f}, // generic_sm_explosion_c_0001
    {0, 861, 1878, 164, 160, -91.9732f, 80.0268f, 1.0f}, // generic_sm_explosion_c_0002
    {1, 0, 1856, 170, 190, -90.9239f, 89.0653f, 1.0f}, // generic_sm_explosion_c_0003
    {3, 1379, 1230, 193, 206, -107.9733f, 100.0363f, 1.0f}, // generic_sm_explosion_c_0004
    {3, 1246, 497, 203, 223, -109.9239f, 110.0761f, 1.0f}, // generic_sm_explosion_c_0005
    {2, 322, 1443, 216, 246, -120.9239f, 124.0267f, 1.0f}, // generic_sm_explosion_c_0006
    {3, 790, 1522, 225, 256, -124.9571f, 128.0268f, 1.0f}, // generic_sm_explosion_c_0007
    {2, 1802, 372, 242, 273, -133.9732f, 138.0429f, 1.0f}, // generic_sm_explosion_c_0008
    {3, 850, 0, 253, 285, -139.9487f, 142.0429f, 1.0f}, // generic_sm_explosion_c_0009
    {3, 0, 1558, 268, 300, -147.9733f, 151.0761f, 1.0f}, // generic_sm_explosion_c_0010
    {3, 574, 0, 274, 308, -148.9571f, 157.0267f, 1.0f}, // generic_sm_explosion_c_0011
    {3, 281, 0, 291, 316, -158.9239f, 162.0761f, 1.0f}, // generic_sm_explosion_c_0012
    {2, 1227, 1632, 299, 330, -160.9571f, 168.0144f, 1.0f}, // generic_sm_explosion_c_0013
    {2, 323, 1098, 306, 343, -162.9732f, 170.0761f, 1.0f}, // generic_sm_explosion_c_0014
    {2, 0, 993, 321, 354, -169.9733f, 178.0267f, 1.0f}, // generic_sm_explosion_c_0015
    {2, 0, 629, 330, 362, -174.9487f, 184.0761f, 1.0f}, // generic_sm_explosion_c_0016
    {2, 1479, 0, 338, 370, -178.9239f, 186.0267f, 1.0f}, // generic_sm_explosion_c_0017
    {2, 377, 0, 348, 374, -187.9403f, 191.0267f, 1.0f}, // generic_sm_explosion_c_0018
    {1, 1508, 1388, 362, 376, -192.9732f, 194.0761f, 1.0f}, // generic_sm_explosion_c_0019
    {4, 707, 1968, 148, 51, -71.9239f, 18.0129f, 1.0f}, // platform_propellor_a_0001
    {4, 1156, 1968, 144, 51, -71.9239f, 18.0761f, 1.0f}, // platform_propellor_a_0002
    {4, 1302, 1968, 141, 50, -68.9239f, 17.0129f, 1.0f}, // platform_propellor_a_0003
    {4, 1353, 1391, 139, 51, -67.9733f, 16.0761f, 1.0f}, // platform_propellor_a_0004
    {4, 1007, 1968, 147, 53, -71.9239f, 18.0429f, 1.0f}, // platform_propellor_a_0005
    {4, 1496, 1441, 137, 50, -68.9239f, 17.0761f, 1.0f}, // platform_propellor_a_0006
    {4, 1353, 1899, 141, 49, -70.9239f, 16.0429f, 1.0f}, // platform_propellor_a_0007
    {4, 857, 1968, 148, 51, -73.9487f, 18.0129f, 1.0f}, // platform_propellor_a_0008
    {4, 1496, 1391, 140, 48, -67.9732f, 14.0761f, 1.0f}, // platform_propellor_a_0009
    {0, 1983, 1277, 64, 136, -34.4871f, 65.5129f, 1.0f}, // level_coin_0001
    {1, 1975, 1657, 67, 135, -36.4733f, 64.5129f, 1.0f}, // level_coin_0002
    {0, 1963, 383, 71, 138, -38.4732f, 66.5129f, 1.0f}, // level_coin_0003
    {1, 1418, 1888, 78, 136, -40.4871f, 65.5268f, 1.0f}, // level_coin_0004
    {0, 1959, 998, 86, 138, -43.4313f, 66.5129f, 1.0f}, // level_coin_0005
    {0, 1959, 718, 89, 138, -45.4732f, 66.5129f, 1.0f}, // level_coin_0006
    {1, 947, 598, 92, 136, -48.4733f, 64.5129f, 1.0f}, // level_coin_0007
    {1, 410, 483, 92, 136, -48.4871f, 65.5761f, 1.0f}, // level_coin_0008
    {0, 1027, 1878, 98, 137, -50.4871f, 65.5129f, 1.0f}, // level_coin_0009
    {1, 947, 460, 94, 136, -49.4871f, 65.5f, 1.0f}, // level_coin_0010
    {0, 1945, 1870, 90, 137, -46.4732f, 65.5129f, 1.0f}, // level_coin_0011
    {0, 1959, 1138, 88, 137, -45.4732f, 65.5129f, 1.0f}, // level_coin_0012
    {0, 1959, 858, 87, 138, -45.4239f, 65.5129f, 1.0f}, // level_coin_0013
    {0, 1963, 523, 79, 137, -41.4871f, 65.5129f, 1.0f}, // level_coin_0014
    {0, 1963, 243, 72, 138, -36.5f, 65.5129f, 1.0f}, // level_coin_0015
    {0, 1979, 0, 68, 136, -35.4871f, 64.5129f, 1.0f}, // level_coin_0016
    {1, 1124, 1888, 143, 151, -69.4733f, 78.5761f, 1.0f}, // level_coin_death_0001
    {0, 1427, 1870, 173, 178, -81.4637f, 91.5267f, 1.0f}, // level_coin_death_0002
    {3, 270, 1832, 215, 206, -98.4239f, 103.5267f, 1.0f}, // level_coin_death_0003
    {1, 1164, 834, 240, 230, -113.4733f, 115.5761f, 1.0f}, // level_coin_death_0004
    {0, 286, 1114, 269, 248, -123.4239f, 124.5267f, 1.0f}, // level_coin_death_0005
    {3, 585, 310, 286, 263, -133.4239f, 133.5268f, 1.0f}, // level_coin_death_0006
    {1, 1508, 1766, 302, 280, -141.4239f, 143.5267f, 1.0f}, // level_coin_death_0007
    {0, 1445, 0, 323, 236, -151.4239f, 149.5761f, 1.0f}, // level_coin_death_0008
    {1, 567, 1850, 186, 180, -84.3944f, 85.5761f, 1.0f}, // level_coin_death_0009
    {0, 1602, 1870, 168, 178, -83.4732f, 77.5429f, 1.0f}, // level_coin_death_0010
    {1, 172, 1856, 174, 189, -84.4239f, 84.5267f, 1.0f}, // level_coin_death_0011
    {1, 393, 1850, 172, 194, -88.4239f, 87.5267f, 1.0f}, // level_coin_death_0012
    {0, 692, 1878, 167, 165, -80.4571f, 86.5429f, 1.0f}, // level_coin_death_0013
    {1, 1891, 1264, 126, 120, -68.4733f, 40.5761f, 1.0f}, // level_coin_death_0014
    {1, 410, 621, 98, 121, -34.4571f, 34.5268f, 1.0f}, // level_coin_death_0015
    {1, 1957, 372, 76, 120, -32.4733f, 30.5429f, 1.0f}, // level_coin_death_0016
    {0, 1009, 1267, 16, 18, -25.4733f, -71.4239f, 1.0f}, // level_coin_death_0017
    {3, 1368, 0, 214, 200, -95.4239f, 99.5513f, 1.0f}, // sm_generic_lightning_0001
    {0, 0, 1114, 284, 240, -143.4239f, 133.5513f, 1.0f}, // sm_generic_lightning_0002
    {1, 0, 1228, 347, 287, -183.4239f, 165.5513f, 1.0f}, // sm_generic_lightning_0003
    {2, 0, 306, 374, 321, -196.4239f, 184.5564f, 1.0f}, // sm_generic_lightning_0004
    {1, 1545, 372, 410, 361, -220.4239f, 197.5513f, 1.0f}, // sm_generic_lightning_0005
    {1, 1545, 0, 439, 370, -217.4239f, 194.5513f, 1.0f}, // sm_generic_lightning_0006
    {1, 1052, 0, 491, 421, -256.4239f, 221.5513f, 1.0f}, // sm_generic_lightning_0007
    {1, 536, 0, 514, 458, -267.4239f, 229.5564f, 1.0f}, // sm_generic_lightning_0008
    {1, 0, 0, 534, 481, -281.4239f, 242.5761f, 1.0f}, // sm_generic_lightning_0009
    {0, 1427, 1370, 554, 498, -290.4239f, 252.5513f, 1.0f}, // sm_generic_lightning_0010
    {0, 549, 1370, 577, 506, -303.4239f, 256.5564f, 1.0f}, // sm_generic_lightning_0011
    {1, 1975, 1794, 67, 121, -55.9733f, 61.0761f, 1.0f}, // sm_generic_star_a_0001
    {3, 1239, 1440, 167, 208, -109.9239f, 107.0761f, 1.0f}, // sm_generic_star_a_0002
    {3, 873, 287, 244, 265, -144.9733f, 146.0429f, 1.0f}, // sm_generic_star_a_0003
    {3, 585, 940, 278, 275, -150.9239f, 152.0761f, 1.0f}, // sm_generic_star_a_0004
    {3, 0, 653, 321, 291, -160.9239f, 163.0761f, 1.0f}, // sm_generic_star_a_0005
    {2, 1041, 990, 346, 298, -163.9239f, 164.0761f, 1.0f}, // sm_generic_star_a_0006
    {2, 1103, 321, 363, 307, -166.9733f, 171.0761f, 1.0f}, // sm_generic_star_a_0007
    {1, 1508, 1074, 381, 312, -170.9239f, 173.0761f, 1.0f}, // sm_generic_star_a_0008
    {1, 393, 1524, 391, 324, -173.9436f, 175.0761f, 1.0f}, // sm_generic_star_a_0009
    {1, 1411, 735, 406, 337, -180.9733f, 185.0761f, 1.0f}, // sm_generic_star_a_0010
    {1, 0, 483, 408, 340, -179.9239f, 183.0761f, 1.0f}, // sm_generic_star_a_0011
    {1, 536, 460, 409, 345, -176.9342f, 182.0513f, 1.0f}, // sm_generic_star_a_0012
    {1, 410, 807, 406, 322, -170.9733f, 176.0761f, 1.0f}, // sm_generic_star_a_0013
    {2, 0, 0, 375, 304, -146.9283f, 174.0761f, 1.0f}, // sm_generic_star_a_0014
    {3, 1342, 722, 171, 201, 54.0761f, 77.0267f, 1.0f}, // sm_generic_star_a_0015
    {0, 1127, 1942, 85, 104, -42.9176f, 48.0761f, 1.0f}, // sm_generic_star_b_0001
    {0, 549, 1878, 141, 170, -78.9239f, 73.0761f, 1.0f}, // sm_generic_star_b_0002
    {3, 1115, 1722, 204, 243, -101.9571f, 113.0761f, 1.0f}, // sm_generic_star_b_0003
    {3, 266, 1254, 277, 297, -141.9871f, 148.0429f, 1.0f}, // sm_generic_star_b_0004
    {3, 0, 328, 275, 323, -132.9145f, 161.0761f, 1.0f}, // sm_generic_star_b_0005
    {2, 629, 1695, 297, 337, -149.9239f, 169.0761f, 1.0f}, // sm_generic_star_b_0006
    {2, 660, 1045, 311, 343, -160.9523f, 171.0761f, 1.0f}, // sm_generic_star_b_0007
    {2, 332, 740, 326, 356, -166.9283f, 177.0761f, 1.0f}, // sm_generic_star_b_0008
    {2, 1468, 372, 332, 361, -172.9523f, 179.0761f, 1.0f}, // sm_generic_star_b_0009
    {2, 727, 322, 333, 362, -172.9283f, 180.0761f, 1.0f}, // sm_generic_star_b_0010
    {2, 376, 376, 333, 362, -180.9239f, 175.0761f, 1.0f}, // sm_generic_star_b_0011
    {2, 1062, 630, 331, 358, -177.9239f, 171.0761f, 1.0f}, // sm_generic_star_b_0012
    {2, 0, 1349, 320, 342, -175.9239f, 161.0761f, 1.0f}, // sm_generic_star_b_0013
    {3, 270, 1553, 280, 277, -171.9733f, 101.0761f, 1.0f}, // sm_generic_star_b_0014
    {7, 1727, 345, 273, 311, -117.4733f, 157.5761f, 1.0f}, // generic_lg_explosion_a_0001
    {12, 958, 1448, 455, 479, -211.4733f, 236.5267f, 1.0f}, // generic_lg_explosion_a_0002
    {12, 0, 532, 463, 505, -221.4733f, 243.5267f, 1.0f}, // generic_lg_explosion_a_0003
    {11, 1569, 980, 478, 522, -232.4239f, 250.5267f, 1.0f}, // generic_lg_explosion_a_0004
    {11, 514, 545, 483, 542, -237.4239f, 259.5761f, 1.0f}, // generic_lg_explosion_a_0005
    {11, 0, 545, 512, 555, -256.4239f, 264.5597f, 1.0f}, // generic_lg_explosion_a_0006
    {10, 1110, 572, 509, 561, -252.4239f, 267.5268f, 1.0f}, // generic_lg_explosion_a_0007
    {10, 1108, 0, 521, 570, -258.4733f, 270.5761f, 1.0f}, // generic_lg_explosion_a_0008
    {10, 574, 594, 534, 579, -264.4571f, 277.5564f, 1.0f}, // generic_lg_explosion_a_0009
    {10, 556, 0, 550, 592, -273.4571f, 283.5268f, 1.0f}, // generic_lg_explosion_a_0010
    {10, 0, 0, 554, 603, -273.4733f, 290.5761f, 1.0f}, // generic_lg_explosion_a_0011
    {9, 1070, 1196, 564, 607, -282.4733f, 291.5268f, 1.0f}, // generic_lg_explosion_a_0012
    {9, 491, 1265, 577, 616, -286.4732f, 298.5761f, 1.0f}, // generic_lg_explosion_a_0013
    {9, 586, 0, 579, 623, -286.4732f, 303.5513f, 1.0f}, // generic_lg_explosion_a_0014
    {9, 0, 0, 584, 637, -288.4571f, 314.5268f, 1.0f}, // generic_lg_explosion_a_0015
    {8, 1335, 0, 583, 645, -300.4732f, 317.5761f, 1.0f}, // generic_lg_explosion_a_0016
    {8, 0, 1254, 566, 648, -298.4732f, 321.5761f, 1.0f}, // generic_lg_explosion_a_0017
    {8, 0, 602, 567, 650, -296.4239f, 319.5429f, 1.0f}, // generic_lg_explosion_a_0018
    {8, 568, 1254, 487, 644, -306.4732f, 319.5761f, 1.0f}, // generic_lg_explosion_a_0019
    {9, 0, 1265, 489, 620, -307.4239f, 311.5761f, 1.0f}, // generic_lg_explosion_a_0020
    {7, 864, 782, 141, 140, -74.4239f, 58.5268f, 1.0f}, // generic_lg_explosion_b_0001
    {7, 1723, 947, 246, 276, -153.4487f, 85.5513f, 1.0f}, // generic_lg_explosion_b_0002
    {7, 1727, 658, 306, 287, -151.4571f, 129.5761f, 1.0f}, // generic_lg_explosion_b_0003
    {13, 919, 894, 377, 339, -187.4239f, 161.5761f, 1.0f}, // generic_lg_explosion_b_0004
    {9, 1636, 1644, 407, 364, -194.4239f, 168.5761f, 1.0f}, // generic_lg_explosion_b_0005
    {10, 1606, 1613, 432, 380, -209.4239f, 169.5761f, 1.0f}, // generic_lg_explosion_b_0006
    {13, 474, 952, 443, 399, -216.4733f, 186.5761f, 1.0f}, // generic_lg_explosion_b_0007
    {12, 473, 1408, 483, 450, -238.4613f, 215.5429f, 1.0f}, // generic_lg_explosion_b_0008
    {13, 0, 0, 475, 477, -242.4733f, 232.5267f, 1.0f}, // generic_lg_explosion_b_0009
    {12, 1476, 1420, 465, 488, -250.4239f, 238.5267f, 1.0f}, // generic_lg_explosion_b_0010
    {12, 1011, 947, 463, 499, -250.4403f, 243.5268f, 1.0f}, // generic_lg_explosion_b_0011
    {11, 1567, 1504, 478, 519, -256.4571f, 254.5267f, 1.0f}, // generic_lg_explosion_b_0012
    {12, 0, 0, 487, 530, -262.4239f, 258.5761f, 1.0f}, // generic_lg_explosion_b_0013
    {11, 1536, 447, 503, 531, -271.4733f, 264.5267f, 1.0f}, // generic_lg_explosion_b_0014
    {8, 1057, 1865, 186, 183, -106.4239f, 98.5513f, 1.0f}, // generic_lg_explosion_c_0001
    {11, 1637, 0, 368, 437, -204.4239f, 196.5267f, 1.0f}, // generic_lg_explosion_c_0002
    {10, 1621, 572, 422, 492, -231.4239f, 240.5761f, 1.0f}, // generic_lg_explosion_c_0003
    {11, 0, 1102, 478, 555, -276.4733f, 271.5267f, 1.0f}, // generic_lg_explosion_c_0004
    {10, 500, 1206, 540, 586, -306.4239f, 286.5267f, 1.0f}, // generic_lg_explosion_c_0005
    {10, 0, 605, 572, 599, -330.4733f, 296.5761f, 1.0f}, // generic_lg_explosion_c_0006
    {9, 0, 639, 607, 624, -348.4239f, 307.5761f, 1.0f}, // generic_lg_explosion_c_0007
    {8, 1057, 1226, 619, 637, -353.4239f, 311.5268f, 1.0f}, // generic_lg_explosion_c_0008
    {8, 670, 0, 663, 657, -380.4239f, 322.5761f, 1.0f}, // generic_lg_explosion_c_0009
    {7, 953, 1301, 668, 669, -381.4239f, 325.5267f, 1.0f}, // generic_lg_explosion_c_0010
    {7, 272, 1301, 679, 681, -386.4732f, 334.5563f, 1.0f}, // generic_lg_explosion_c_0011
    {7, 1027, 0, 698, 686, -401.4239f, 341.5761f, 1.0f}, // generic_lg_explosion_c_0012
    {9, 1167, 0, 612, 576, -403.4613f, 250.5267f, 1.0f}, // generic_lg_explosion_c_0013
    {9, 609, 625, 615, 569, -404.4239f, 241.5477f, 1.0f}, // generic_lg_explosion_c_0014
    {12, 0, 1448, 471, 484, -252.4239f, 251.5513f, 1.0f}, // generic_lg_explosion_c_0015
    {12, 1529, 918, 483, 500, -255.4733f, 262.5429f, 1.0f}, // generic_lg_explosion_c_0016
    {12, 1541, 0, 501, 505, -267.4239f, 262.5429f, 1.0f}, // generic_lg_explosion_c_0017
    {12, 489, 450, 520, 520, -274.4487f, 272.5267f, 1.0f}, // generic_lg_explosion_c_0018
    {12, 1017, 0, 522, 520, -272.4239f, 272.5513f, 1.0f}, // generic_lg_explosion_c_0019
    {11, 999, 453, 535, 534, -279.4239f, 282.5268f, 1.0f}, // generic_lg_explosion_c_0020
    {11, 480, 1102, 552, 546, -289.4487f, 288.5267f, 1.0f}, // generic_lg_explosion_c_0021
    {11, 0, 0, 560, 543, -289.4239f, 294.5761f, 1.0f}, // generic_lg_explosion_c_0022
    {10, 1042, 1175, 562, 546, -291.4486f, 300.5267f, 1.0f}, // generic_lg_explosion_c_0023
    {8, 1678, 1792, 257, 243, -113.9239f, 122.0513f, 1.0f}, // lg_generic_lightning_0001
    {10, 1042, 1723, 340, 287, -172.9239f, 160.0513f, 1.0f}, // lg_generic_lightning_0002
    {13, 912, 0, 420, 346, -220.9239f, 198.0597f, 1.0f}, // lg_generic_lightning_0003
    {12, 0, 1039, 452, 387, -236.9239f, 222.0564f, 1.0f}, // lg_generic_lightning_0004
    {12, 465, 972, 494, 434, -265.9239f, 238.0513f, 1.0f}, // lg_generic_lightning_0005
    {12, 489, 0, 526, 448, -260.9239f, 236.0513f, 1.0f}, // lg_generic_lightning_0006
    {7, 272, 782, 590, 510, -308.9239f, 267.0761f, 1.0f}, // lg_generic_lightning_0007
    {8, 569, 659, 620, 546, -322.9239f, 274.0564f, 1.0f}, // lg_generic_lightning_0008
    {8, 1335, 647, 644, 577, -338.9239f, 292.0513f, 1.0f}, // lg_generic_lightning_0009
    {8, 0, 0, 668, 600, -350.9239f, 304.0513f, 1.0f}, // lg_generic_lightning_0010
    {7, 1025, 688, 696, 611, -365.9239f, 310.0564f, 1.0f}, // lg_generic_lightning_0011
    {7, 0, 1882, 90, 156, -72.9239f, 76.0513f, 1.0f}, // lg_generic_star_a_0001
    {9, 1781, 0, 219, 268, -142.9239f, 136.0761f, 1.0f}, // lg_generic_star_a_0002
    {7, 1727, 0, 320, 343, -189.9436f, 187.0761f, 1.0f}, // lg_generic_star_a_0003
    {13, 1243, 390, 367, 357, -199.9239f, 197.0268f, 1.0f}, // lg_generic_star_a_0004
    {13, 851, 1353, 419, 379, -209.9239f, 212.0761f, 1.0f}, // lg_generic_star_a_0005
    {11, 0, 1659, 454, 389, -214.9239f, 214.0513f, 1.0f}, // lg_generic_star_a_0006
    {13, 0, 956, 472, 400, -217.9571f, 220.0268f, 1.0f}, // lg_generic_star_a_0007
    {12, 1541, 507, 502, 409, -224.9487f, 224.0564f, 1.0f}, // lg_generic_star_a_0008
    {12, 1011, 522, 516, 423, -229.9239f, 228.0761f, 1.0f}, // lg_generic_star_a_0009
    {11, 1034, 1411, 531, 443, -237.9239f, 241.0597f, 1.0f}, // lg_generic_star_a_0010
    {11, 1101, 0, 534, 445, -237.9239f, 238.0513f, 1.0f}, // lg_generic_star_a_0011
    {11, 562, 0, 537, 451, -230.9239f, 237.0129f, 1.0f}, // lg_generic_star_a_0012
    {11, 1034, 989, 533, 420, -223.9239f, 229.0761f, 1.0f}, // lg_generic_star_a_0013
    {11, 480, 1650, 493, 396, -193.9239f, 226.0761f, 1.0f}, // lg_generic_star_a_0014
    {9, 1781, 270, 226, 258, 69.0761f, 96.006f, 1.0f}, // lg_generic_star_a_0015
    {7, 92, 1882, 111, 134, -57.9239f, 61.0597f, 1.0f}, // lg_generic_star_b_0001
    {9, 1070, 1805, 185, 224, -102.9239f, 94.0597f, 1.0f}, // lg_generic_star_b_0002
    {7, 0, 1561, 266, 319, -131.9733f, 147.0513f, 1.0f}, // lg_generic_star_b_0003
    {13, 1334, 0, 419, 388, -242.9239f, 193.0267f, 1.0f}, // lg_generic_star_b_0004
    {13, 879, 471, 362, 421, -175.9239f, 209.0513f, 1.0f}, // lg_generic_star_b_0005
    {10, 1631, 0, 389, 438, -195.9239f, 219.0597f, 1.0f}, // lg_generic_star_b_0006
    {9, 1636, 1191, 408, 451, -209.9239f, 223.0513f, 1.0f}, // lg_generic_star_b_0007
    {13, 0, 1358, 426, 464, -217.9487f, 230.0597f, 1.0f}, // lg_generic_star_b_0008
    {13, 440, 479, 437, 471, -225.9436f, 233.0513f, 1.0f}, // lg_generic_star_b_0009
    {13, 0, 479, 438, 475, -228.9239f, 234.0268f, 1.0f}, // lg_generic_star_b_0010
    {10, 1606, 1135, 439, 476, -236.9239f, 228.0513f, 1.0f}, // lg_generic_star_b_0011
    {13, 477, 0, 433, 469, -235.9239f, 222.0597f, 1.0f}, // lg_generic_star_b_0012
    {13, 428, 1358, 421, 446, -232.9239f, 207.0513f, 1.0f}, // lg_generic_star_b_0013
    {13, 1612, 390, 365, 363, -223.9239f, 128.0597f, 1.0f}, // lg_generic_star_b_0014
    {43, 1965, 772, 83, 10, -40.7639f, -4.3239f, 1.0f}, // player_jumpShadow_0001
    {43, 1313, 2038, 75, 8, -36.7639f, -5.3239f, 1.0f}, // player_jumpShadow_0002
    {43, 0, 2041, 67, 6, -33.7639f, -6.3732f, 1.0f}, // player_jumpShadow_0003
    {43, 69, 2041, 54, 5, -25.7639f, -7.3871f, 1.0f}, // player_jumpShadow_0004
    {43, 2005, 647, 43, 5, -20.7639f, -7.3487f, 1.0f}, // player_jumpShadow_0005
    {43, 2013, 342, 33, 5, -15.7639f, -7.3239f, 1.0f}, // player_jumpShadow_0006
    {43, 2023, 349, 24, 5, -10.7639f, -7.3571f, 1.0f}, // player_jumpShadow_0007
    {43, 1313, 2026, 22, 9, -6.7639f, -7.3487f, 1.0f}, // player_jumpShadow_0008
    {43, 1140, 1824, 13, 4, -5.7639f, -7.3239f, 1.0f}, // player_jumpShadow_0009
    {43, 2013, 349, 8, 3, -2.7639f, -8.3239f, 1.0f}, // player_jumpShadow_0010
    {43, 1148, 752, 5, 3, -1.7639f, -8.3239f, 1.0f}, // player_jumpShadow_0011
    {3, 1329, 266, 221, 218, -1.1192f, 1.1108f, 0.01f}, // death_card_mugshot_lvl3_2
};
static constexpr Decor decor[] = {
    {42, 340.8262f, -381.7018f, 0.9f, 0.9f, 1.35f, 1.35f, 0.0f, 255, 255, 255, 255, -1855, 0, 0, -1, -1, 0, -17004.4803f, 23821.0037f}, // Level_Art/BG/Sky/sky_mauve_btm_section_loop
    {122, 340.8258f, -116.7018f, 0.9f, 0.9f, 1.35f, 1.35f, 0.0f, 255, 255, 255, 255, -1854, 0, 0, -1, -1, 0, -17085.4842f, 23901.9998f}, // Level_Art/BG/Sky/sky_mauve_top_section
    {54, -859.5544f, 103.6068f, 0.9f, 0.9f, 1.1f, 1.1f, 0.0f, 255, 255, 255, 255, -1850, 0, 0, -1, -1, 0, -33251.0366f, 16059.9478f}, // vel_Art/BG/Mountains/bg_mount_mountains_far_loop-001
    {54, 2492.8f, 103.6068f, 0.9f, 0.9f, 1.1f, 1.1f, 0.0f, 255, 255, 255, 255, -1850, 0, 0, -1, -1, 0, 272.5078f, 49583.4922f}, // Art/BG/Mountains/bg_mount_mountains_far_loop-001 (1)
    {94, -776.2578f, -5.6588f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1650, 0, 0, -1, -1, 0, -15936.9917f, 8174.4137f}, // Level_Art/BG/Mountains/bg_mount_mountains_far_loop
    {94, 2466.4863f, -5.6588f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1650, 0, 0, -1, -1, 0, 276.7288f, 24388.1342f}, // vel_Art/BG/Mountains/bg_mount_mountains_far_loop (1)
    {42, 6471.4175f, -2546.391f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1640, 0, 4, 4, -1, 0, 9214.0f, 13014.0f}, // _BG/BG Pieces/Sprites/sky_mauve_btm_section_loop (6)
    {42, 4618.4175f, -2546.391f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1640, 0, 4, 4, -1, 0, 9214.0f, 13014.0f}, // _BG/BG Pieces/Sprites/sky_mauve_btm_section_loop (2)
    {42, 6471.4175f, -1250.3939f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1640, 0, 4, 4, -1, 0, 9214.0f, 13014.0f}, // _BG/BG Pieces/Sprites/sky_mauve_btm_section_loop (4)
    {42, 4618.4175f, -1250.3939f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1640, 0, 4, 4, -1, 0, 9214.0f, 13014.0f}, // _BG/BG Pieces/Sprites/sky_mauve_btm_section_loop (1)
    {42, 2765.4175f, -2546.391f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1640, 0, 4, 4, -1, 0, 5243.8415f, 13014.0f}, // _BG/BG Pieces/Sprites/sky_mauve_btm_section_loop (5)
    {42, 4618.4175f, 45.6061f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1640, 0, 4, 4, -1, 0, 9214.0f, 13014.0f}, // _BG/BG Pieces/Sprites/sky_mauve_btm_section_loop (3)
    {42, 4618.4175f, -3839.5939f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1640, 0, 4, 4, -1, 0, 9214.0f, 13014.0f}, // _BG/BG Pieces/Sprites/sky_mauve_btm_section_loop (8)
    {42, 6471.4175f, -3839.5939f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1640, 0, 4, 4, -1, 0, 9214.0f, 13014.0f}, // _BG/BG Pieces/Sprites/sky_mauve_btm_section_loop (7)
    {42, 2765.4175f, -1250.3939f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1640, 0, 4, 4, -1, 0, 5243.8415f, 13014.0f}, // ATOR_BG/BG Pieces/Sprites/sky_mauve_btm_section_loop
    {42, 912.4175f, -1250.3939f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1640, 0, 4, 4, -1, 0, -4021.1585f, 13014.0f}, // BG/BG Pieces/Sprites/sky_mauve_btm_section_loop (10)
    {42, 2765.4175f, 45.6061f, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1640, 0, 4, 4, -1, 0, 5243.8415f, 13014.0f}, // _BG/BG Pieces/Sprites/sky_mauve_btm_section_loop (9)
    {111, 12926.214f, -1990.7715f, 0.9f, 0.9f, 1.3f, 1.3f, 0.0f, 255, 255, 255, 255, -1635, 0, 3, -1, -1, 0, -9608.3525f, 33552.6325f}, // Level_Art/BG/Drag_Ruins/sky_ruins_pink
    {65, 2177.88f, 143.522f, 0.75f, 0.75f, 1.0f, 1.0f, 0.0f, 190, 195, 219, 255, -1550, 0, 2, -1, -1, 0, 3788.6977f, 13014.0f}, // ingPieces/Drag_Mountains/bg_mount_mountain_skull (1)
    {45, 1723.7634f, -214.7715f, 0.7f, 0.7f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1450, 0, 0, -1, -1, 0, -814.6193f, 12306.3753f}, // l_Art/BG/Mountains/bg_mount_close_mountains_loop (1)
    {45, -165.9297f, -160.6994f, 0.7f, 0.7f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1450, 0, 0, -1, -1, 0, -7113.5963f, 6007.3983f}, // Level_Art/BG/Mountains/bg_mount_close_mountains_loop
    {8, 15983.45f, -2484.2373f, 0.65f, 0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1350, 0, 3, -1, -1, 0, 9214.0f, 23751.712f}, // Level_Art/BG/Drag_Ruins/bg_ruins_forest_loop_far (2)
    {8, 13125.714f, -2491.7825f, 0.65f, 0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1350, 0, 3, -1, -1, 0, 6965.8994f, 15586.752f}, // Level_Art/BG/Drag_Ruins/bg_ruins_forest_loop_far
    {8, 14554.353f, -2487.8599f, 0.65f, 0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1350, 0, 3, -1, -1, 0, 9214.0f, 19668.5777f}, // Level_Art/BG/Drag_Ruins/bg_ruins_forest_loop_far (1)
    {14, 1357.9785f, -152.0569f, 0.6f, 0.6f, -1.0f, 1.0f, 0.0f, 240, 231, 221, 255, -1254, 0, 0, -1, -1, 0, -644.367f, 7434.2595f}, // Level_Art/BG/Mountains/bg_mount_mountain_large (1)
    {5, 11510.413f, -1846.2715f, 0.6f, 0.6f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1250, 0, 3, -1, -1, 0, -211.7407f, 14418.8057f}, // Level_Art/BG/Drag_Ruins/bg_mount_misty_clouds_1 (2)
    {5, 12493.413f, -1339.2715f, 0.6f, 0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1250, 0, 3, -1, -1, 0, 2245.7593f, 16876.3057f}, // Level_Art/BG/Drag_Ruins/bg_mount_misty_clouds_1 (1)
    {90, 10475.413f, -1441.2715f, 0.6f, 0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1250, 0, 3, -1, -1, 0, -3544.692f, 13014.0f}, // Level_Art/BG/Drag_Ruins/bg_mount_misty_clouds_2 (1)
    {115, 2813.381f, 13.9171f, 0.55f, 0.55f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1155, 0, 0, -1, -1, 0, 3866.0707f, 8637.8449f}, // Level_Art/BG/Other/bg_arch_ruin
    {5, 10416.1134f, 469.9785f, 0.55f, 0.55f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1150, 0, 2, -1, 1, 0, -30821.7686f, 13014.0f}, // _mount_misty_clouds_1_ORIGIN/bg_mount_misty_clouds_1
    {90, 3863.1134f, 442.9785f, 0.55f, 0.55f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1150, 0, 2, -1, 4, 0, -20221.0171f, 13014.0f}, // _mount_misty_clouds_2_ORIGIN/bg_mount_misty_clouds_2
    {99, 13115.874f, -2355.7104f, 0.5f, 0.5f, 0.9159f, 0.9159f, 0.0f, 255, 255, 255, 255, -1050, 0, 3, -1, -1, 0, 6243.3976f, 15624.0984f}, // Level_Art/BG/Drag_Ruins/bg_ruins_forest_loop_near
    {99, 16225.772f, -2355.7104f, 0.5f, 0.5f, 0.9159f, 0.9159f, 0.0f, 255, 255, 255, 255, -1050, 0, 3, -1, -1, 0, 9214.0f, 21843.9017f}, // evel_Art/BG/Drag_Ruins/bg_ruins_forest_loop_near (1)
    {25, 1679.065f, -37.5215f, 0.45f, 0.45f, 1.2083f, 1.2083f, 0.0f, 255, 255, 255, 255, -950, 0, 0, -1, -1, 0, 916.1254f, 5189.5655f}, // Level_Art/BG/Rocks/bg_rock
    {65, -58.0865f, 86.4285f, 0.35f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -755, 0, 0, -1, -1, 0, -1982.7571f, 1804.0293f}, // Level_Art/BG/Mountains/bg_mount_mountain_skull
    {14, 5921.933f, 465.4067f, 0.35f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -750, 0, 2, -1, -1, 0, 6624.9349f, 13014.0f}, // ngPieces/Drag_Mountains/bg_mount_mountain_waterfalls
    {14, 6299.3647f, -113.593f, 0.35f, 0.35f, 1.0f, 1.0f, -22.9247f, 255, 255, 255, 255, -745, 0, 2, -1, -1, 0, 7205.5991f, 13014.0f}, // eces/Drag_Mountains/bg_mount_mountain_waterfalls (1)
    {60, 5308.0635f, 272.8472f, 0.3f, 0.3f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -655, 0, 2, -1, -1, 0, 5506.1974f, 13014.0f}, // ingPieces/Drag_Mountains/bg_mount_mountain_skull (3)
    {69, 6064.3486f, 145.8285f, 0.3f, 0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -655, 0, 0, -1, -1, 0, 7125.9991f, 10200.7111f}, // Level_Art/BG/Other/bg_leaning_pillar
    {39, 12144.022f, 288.7436f, 0.3f, 0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -650, 0, 0, -1, -1, 0, 15812.6754f, 18884.5303f}, // Level_Art/BG/Ruins/bg_ruins_tree_5
    {30, 13398.613f, -2157.7715f, 0.3f, 0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -650, 0, 3, -1, -1, 0, 9214.0f, 13014.0f}, // Level_Art/BG/Drag_Ruins/bg_ruins_tree_1
    {81, 11348.717f, 258.6058f, 0.3f, 0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -650, 0, 0, -1, -1, 0, 14659.3826f, 17765.5231f}, // Level_Art/BG/Ruins/bg_ruins_tree_2 (2)
    {60, 1664.5718f, 106.8642f, 0.3f, 0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -650, 0, 0, -1, -1, 0, 301.2093f, 4454.7102f}, // Level_Art/BG/Mountains/bg_mount_mountain_waterfalls
    {81, 8681.211f, 265.5038f, 0.3f, 0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -650, 0, 0, -1, -1, 0, 10848.6597f, 13954.8003f}, // Level_Art/BG/Ruins/bg_ruins_tree_2 (1)
    {30, 11652.022f, 329.404f, 0.3f, 0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -650, 0, 0, -1, -1, 0, 15062.6754f, 18228.816f}, // Level_Art/BG/Ruins/bg_ruins_tree_1 (1)
    {117, 9860.363f, 323.8322f, 0.3f, 0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -650, 0, 0, -1, -1, 0, 12551.0197f, 15621.446f}, // Level_Art/BG/Ruins/bg_ruins_tree_3
    {14, 1132.2224f, 15.75f, 0.25f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -555, 0, 0, -1, -1, 0, -644.6706f, 3663.9303f}, // Level_Art/BG/Mountains/bg_mount_mountain_large
    {70, 12106.992f, 188.3505f, 0.25f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -550, 0, 0, -1, -1, 0, 13749.1237f, 18536.1883f}, // Level_Art/BG/Ruins/bg_ruins_grassy_1
    {117, 13100.313f, -2294.5215f, 0.25f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -550, 0, 3, -1, -1, 0, 9214.0f, 13014.0f}, // Level_Art/BG/Drag_Ruins/bg_ruins_tree_3
    {60, -766.9865f, 250.7284f, 0.2f, 0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -455, 0, 0, -1, -1, 0, -2775.8898f, 858.4235f}, // Level_Art/BG/Mountains/bg_mount_mountain_waterfalls
    {63, 5913.08f, -105.0884f, 0.2f, 0.2f, -1.0f, 1.0f, 0.0f, 233, 205, 174, 255, -454, 0, 0, -1, -1, 0, 6003.6635f, 8779.0365f}, // Level_Art/BG/Rocks/bg_rock (1)
    {50, 9610.847f, 200.9598f, 0.2f, 0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -450, 0, 0, -1, -1, 0, 10587.7473f, 13439.3702f}, // Level_Art/BG/Ruins/bg_ruins_boulder
    {81, 13997.962f, 379.0719f, 0.2f, 0.2f, 1.0f, 1.0f, -6.5289f, 255, 255, 255, 255, -450, 0, 0, -1, -1, 0, 16138.516f, 18856.389f}, // Level_Art/BG/Ruins/bg_ruins_tree_2
    {118, 12797.014f, -2848.2715f, 0.2f, 0.2f, 1.0f, 1.0f, 0.0f, 140, 151, 154, 255, -450, 0, 3, -1, -1, 0, 8692.331f, 13014.0f}, // evel_Art/BG/Drag_Ruins/mg_elevator_stone_wall_loop 1
    {121, 10396.014f, 355.4665f, 0.2f, 0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -450, 0, 0, -1, -1, 0, 11259.831f, 14730.204f}, // Level_Art/BG/Ruins/bg_ruins_double_arch
    {126, 12911.676f, 198.091f, 0.2f, 0.2f, 0.7763f, 0.7763f, 0.0f, 255, 255, 255, 255, -450, 0, 0, -1, -1, 0, 15000.7999f, 17278.3901f}, // Level_Art/BG/Ruins/bg_ruins_sinbad_chair
    {110, 11468.35f, 326.5712f, 0.2f, 0.2f, 0.88f, 0.88f, -3.023f, 255, 255, 255, 255, -440, 0, 0, -1, -1, 0, 13087.201f, 15583.674f}, // Level_Art/BG/Ruins/bg_ruins_mossy_wall_short
    {25, 5876.009f, 12.8659f, 0.15f, 0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -355, 0, 0, -1, -1, 0, 5608.6586f, 8217.2449f}, // Level_Art/BG/Rocks/bg_rock
    {13, 14000.032f, 387.4285f, 0.15f, 0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -350, 0, 0, -1, -1, 0, 15212.8033f, 17728.4485f}, // Level_Art/BG/Ruins/bg_ruins_wall_broken
    {62, 13303.714f, -2374.9495f, 0.15f, 0.15f, 1.0f, 1.0f, 5.5785f, 255, 255, 255, 255, -350, 0, 3, -1, -1, 0, 9214.0f, 13014.0f}, // Level_Art/BG/Drag_Ruins/bg_ruins_rock_1
    {127, 12501.811f, 287.506f, 0.15f, 0.15f, 0.8257f, 0.8257f, 0.0f, 255, 255, 255, 255, -350, 0, 0, -1, -1, 0, 13494.5065f, 15921.5194f}, // Level_Art/BG/Ruins/bg_ruins_round_rocks
    {63, 2041.9973f, -102.1216f, 0.15f, 0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -350, 0, 0, -1, -1, 0, 1096.2919f, 3708.4076f}, // Level_Art/BG/Rocks/bg_rock_slab
    {69, 5469.828f, -210.007f, 0.1f, 0.1f, -1.0f, 1.0f, 0.0f, 255, 214, 170, 255, -255, 0, 0, -1, -1, 0, 4881.8653f, 7273.308f}, // Level_Art/BG/Other/bg_leaning_pillar (1)
    {25, 5940.4614f, -96.9083f, 0.1f, 0.1f, 1.0f, 1.0f, 0.0f, 229, 191, 175, 255, -255, 0, 0, -1, -1, 0, 5368.6802f, 7832.3451f}, // Level_Art/BG/Rocks/bg_rock (2)
    {18, 15474.927f, 371.7652f, 0.1f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -250, 0, 0, -1, -1, 0, 16083.642f, 18305.0847f}, // Level_Art/BG/Ruins/bg_statue_old_kettle
    {66, 11585.767f, 218.5829f, 0.1f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -250, 0, 0, -1, -1, 0, 11850.1309f, 13896.018f}, // Level_Art/BG/Ruins/bg_ruins_square_pillar
    {77, 14397.744f, 359.014f, 0.1f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -250, 0, 0, -1, -1, 0, 14884.5498f, 17110.4369f}, // Level_Art/BG/Ruins/bg_statue_preistess_plate
    {80, 14933.216f, 203.1491f, 0.1f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -250, 0, 0, -1, -1, 0, 15557.2964f, 17627.628f}, // Level_Art/BG/Ruins/bg_statue_rubble_pillar
    {141, 13452.07f, 388.0139f, 0.1f, 0.1f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -250, 0, 0, -1, -1, 0, 13769.3564f, 16124.1324f}, // Level_Art/BG/Ruins/bg_statue_chalice_statue
    {144, 12184.173f, 289.663f, 0.1f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -250, 0, 0, -1, -1, 0, 12454.4709f, 14621.4691f}, // Level_Art/BG/Ruins/bg_statue_power_plate
    {88, 12167.139f, -2171.7234f, 0.1f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -240, 0, 3, -1, -1, 0, 8333.8775f, 13014.0f}, // Level_Art/BG/Drag_Ruins/bg_ruins_mossy_wall_tall
    {22, 28340.812f, -122.0215f, 0.05f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -150, 0, 0, -1, -1, 0, 28143.3293f, 31521.5381f}, // Level_Art/MG/Castle/mg_castle_pit_loop (6)
    {22, 18566.707f, -122.0215f, 0.05f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -150, 0, 0, -1, -1, 0, 17854.7977f, 21233.0065f}, // Level_Art/MG/Castle/mg_castle_pit_loop
    {22, 23451.883f, -122.0215f, 0.05f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -150, 0, 0, -1, -1, 0, 22997.0882f, 26375.2971f}, // Level_Art/MG/Castle/mg_castle_pit_loop (3)
    {22, 29969.812f, -122.0215f, 0.05f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -150, 0, 0, -1, -1, 0, 29858.0661f, 33236.2749f}, // Level_Art/MG/Castle/mg_castle_pit_loop (7)
    {22, 31600.812f, -122.0215f, 0.05f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -150, 0, 0, -1, -1, 0, 31574.9082f, 34953.1171f}, // Level_Art/MG/Castle/mg_castle_pit_loop (8)
    {22, 20195.707f, -122.0215f, 0.05f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -150, 0, 0, -1, -1, 0, 19569.5345f, 22947.7434f}, // Level_Art/MG/Castle/mg_castle_pit_loop (1)
    {22, 21823.707f, -122.0215f, 0.05f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -150, 0, 0, -1, -1, 0, 21283.2187f, 24661.4276f}, // Level_Art/MG/Castle/mg_castle_pit_loop (2)
    {22, 26710.812f, -122.0215f, 0.05f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -150, 0, 0, -1, -1, 0, 26427.5398f, 29805.7486f}, // Level_Art/MG/Castle/mg_castle_pit_loop (5)
    {108, -720.8865f, 256.4785f, 0.05f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -150, 0, 0, -1, -1, 0, -2000.0376f, 482.3817f}, // Level_Art/BG/Mountains/mg_single_platform_5
    {5, 10910.7344f, -1083.4021f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -150, 0, 4, 2, -1, 0, 7984.6251f, 13014.0f}, // Level/CloudsLoop/bg_mount_misty_clouds_1 (2)
    {22, 25081.812f, -122.0215f, 0.05f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -150, 0, 0, -1, -1, 0, 24712.8029f, 28091.0118f}, // Level_Art/MG/Castle/mg_castle_pit_loop (4)
    {90, 12110.0f, -1130.0f, 0.0f, 0.0f, 1.0f, 1.0f, 3.1995f, 255, 255, 255, 255, -130, 0, 4, 2, -1, 0, 8885.7102f, 13014.0f}, // Level/CloudsLoop/bg_mount_misty_clouds_2 (4)
    {33, 18446.411f, 571.7285f, 0.0f, 0.0f, 1.1217f, 1.1217f, 0.0f, 255, 255, 255, 255, -110, 0, 0, -1, -1, 0, 16768.3157f, 20124.5063f}, // Level_Art/MG/Castle/mg_castle_back_wall_loop
    {33, 27326.813f, 571.7285f, 0.0f, 0.0f, 1.1217f, 1.1217f, 0.0f, 255, 255, 255, 255, -102, 0, 0, -1, -1, 0, 25648.7166f, 29004.9094f}, // Level_Art/MG/Castle/mg_castle_back_wall_loop (5)
    {33, 29102.813f, 571.7285f, 0.0f, 0.0f, 1.1217f, 1.1217f, 0.0f, 255, 255, 255, 255, -102, 0, 0, -1, -1, 0, 27424.7166f, 30780.9094f}, // Level_Art/MG/Castle/mg_castle_back_wall_loop (6)
    {33, 20222.813f, 571.7285f, 0.0f, 0.0f, 1.1217f, 1.1217f, 0.0f, 255, 255, 255, 255, -102, 0, 0, -1, -1, 0, 18544.7177f, 21900.9083f}, // Level_Art/MG/Castle/mg_castle_back_wall_loop (1)
    {33, 22000.813f, 571.7285f, 0.0f, 0.0f, 1.1217f, 1.1217f, 0.0f, 255, 255, 255, 255, -102, 0, 0, -1, -1, 0, 20322.7166f, 23678.9094f}, // Level_Art/MG/Castle/mg_castle_back_wall_loop (2)
    {33, 34432.813f, 571.7285f, 0.0f, 0.0f, 1.1217f, 1.1217f, 0.0f, 255, 255, 255, 255, -102, 0, 0, -1, -1, 0, 32754.7166f, 36110.9094f}, // Level_Art/MG/Castle/mg_castle_back_wall_loop (10)
    {33, 30878.813f, 571.7285f, 0.0f, 0.0f, 1.1217f, 1.1217f, 0.0f, 255, 255, 255, 255, -102, 0, 0, -1, -1, 0, 29200.7166f, 32556.9094f}, // Level_Art/MG/Castle/mg_castle_back_wall_loop (7)
    {33, 23775.813f, 571.7285f, 0.0f, 0.0f, 1.1217f, 1.1217f, 0.0f, 255, 255, 255, 255, -102, 0, 0, -1, -1, 0, 22097.7166f, 25453.9094f}, // Level_Art/MG/Castle/mg_castle_back_wall_loop (3)
    {33, 32655.813f, 571.7285f, 0.0f, 0.0f, 1.1217f, 1.1217f, 0.0f, 255, 255, 255, 255, -102, 0, 0, -1, -1, 0, 30977.7166f, 34333.9094f}, // Level_Art/MG/Castle/mg_castle_back_wall_loop (8)
    {33, 25550.813f, 571.7285f, 0.0f, 0.0f, 1.1217f, 1.1217f, 0.0f, 255, 255, 255, 255, -102, 0, 0, -1, -1, 0, 23872.7166f, 27228.9094f}, // Level_Art/MG/Castle/mg_castle_back_wall_loop (4)
    {33, 34432.813f, 571.7285f, 0.0f, 0.0f, 1.1217f, 1.1217f, 0.0f, 255, 255, 255, 255, -102, 0, 0, -1, -1, 0, 32754.7166f, 36110.9094f}, // Level_Art/MG/Castle/mg_castle_back_wall_loop (9)
    {84, 17949.781f, 422.4785f, 0.35f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -100, 0, 0, -1, -1, 1, 24841.7412f, 30388.3542f}, // l_Art/BG/Castle/mg_castle_forest_background_loop (3)
    {84, 15922.729f, 422.4785f, 0.35f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -100, 0, 0, -1, -1, 1, 21723.1997f, 27269.8126f}, // l_Art/BG/Castle/mg_castle_forest_background_loop (2)
    {84, 13895.729f, 422.4785f, 0.35f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -100, 0, 0, -1, -1, 1, 18604.7382f, 24151.3511f}, // l_Art/BG/Castle/mg_castle_forest_background_loop (1)
    {84, 22003.613f, 422.4785f, 0.35f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -100, 0, 0, -1, -1, 1, 31078.4058f, 36625.0188f}, // l_Art/BG/Castle/mg_castle_forest_background_loop (5)
    {84, 11869.066f, 422.4784f, 0.35f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -100, 0, 0, -1, -1, 1, 15486.7951f, 21033.408f}, // Level_Art/BG/Castle/mg_castle_forest_background_loop
    {84, 19976.691f, 422.4785f, 0.35f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -100, 0, 0, -1, -1, 1, 27960.0643f, 33506.6772f}, // l_Art/BG/Castle/mg_castle_forest_background_loop (4)
    {127, 22244.812f, 212.4785f, 0.35f, 0.35f, 1.0f, 1.0f, 0.0f, 245, 255, 229, 255, -96, 0, 0, -1, -1, 1, 32557.1735f, 35888.4018f}, // Level_Art/MG/Castle/bg_ruins_round_rocks
    {117, 22174.812f, 292.4784f, 0.35f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -95, 0, 0, -1, -1, 1, 32461.7889f, 35768.4018f}, // Level_Art/MG/Castle/bg_ruins_tree_3
    {30, 23410.812f, 448.2285f, 0.3f, 0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -92, 0, 0, -1, -1, 1, 31860.9469f, 35027.0874f}, // Level_Art/MG/Castle/bg_ruins_tree_1
    {142, 27008.812f, 241.7285f, 0.2f, 0.2f, -1.0f, 1.0f, 0.0f, 196, 218, 214, 255, -90, 0, 0, -1, -1, 1, 32323.3285f, 35198.7015f}, // Level_Art/MG/Castle/bg_ruins_grassy_2
    {88, 29524.812f, 503.4785f, 0.15f, 0.15f, 1.0f, 1.0f, 0.0f, 228, 251, 255, 255, -65, 0, 0, -1, -1, 1, 33443.7209f, 36026.425f}, // Level_Art/MG/Castle/bg_ruins_mossy_wall_tall
    {59, 26034.812f, 460.9785f, 0.25f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -55, 0, 0, -1, -1, 1, 33256.8837f, 36169.2816f}, // Level_Art/MG/Castle/bg_ruins_tree_2
    {119, 33917.513f, 253.5285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -55, 0, 0, -1, -1, 1, 32924.3638f, 34910.6622f}, // Level_Art/MG/Castle/mg_castle_entrance_back_2
    {146, 17705.0f, 982.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 16915.8508f, 19458.1492f}, // parche 0
    {147, 18674.0f, 996.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 17884.8508f, 19652.1492f}, // parche 1
    {148, 18806.0f, 800.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 18016.8508f, 19770.1492f}, // parche 2
    {149, 19163.0f, 1083.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 18373.8508f, 20478.1492f}, // parche 3
    {150, 19888.0f, 879.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 19098.8508f, 20925.1492f}, // parche 4
    {151, 20176.0f, 1016.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 19386.8508f, 21052.1492f}, // parche 5
    {152, 20226.0f, 988.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 19436.8508f, 21315.1492f}, // parche 6
    {153, 21003.0f, 652.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 20213.8508f, 21987.1492f}, // parche 7
    {154, 21386.0f, 954.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 20596.8508f, 22364.1492f}, // parche 8
    {155, 21632.0f, 982.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 20842.8508f, 22777.1492f}, // parche 9
    {156, 22241.0f, 883.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 21451.8508f, 23277.1492f}, // parche 10
    {157, 22486.0f, 997.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 21696.8508f, 23488.1492f}, // parche 11
    {158, 23150.0f, 1083.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 22360.8508f, 24465.1492f}, // parche 12
    {159, 23790.0f, 1103.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 23000.8508f, 24666.1492f}, // parche 13
    {160, 23897.0f, 873.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 23107.8508f, 24859.1492f}, // parche 14
    {161, 24097.0f, 776.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 23307.8508f, 25060.1492f}, // parche 15
    {162, 24976.0f, 982.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 24186.8508f, 26121.1492f}, // parche 16
    {163, 25432.0f, 655.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 24642.8508f, 26416.1492f}, // parche 17
    {164, 26305.0f, 879.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 25515.8508f, 27342.1492f}, // parche 18
    {165, 27219.0f, 655.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 26429.8508f, 28203.1492f}, // parche 19
    {166, 27696.0f, 776.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 26906.8508f, 28659.1492f}, // parche 20
    {167, 28431.0f, 1091.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 27641.8508f, 29520.1492f}, // parche 21
    {168, 29189.0f, 958.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 28399.8508f, 30167.1492f}, // parche 22
    {169, 29380.0f, 780.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 28590.8508f, 30264.1492f}, // parche 23
    {170, 29871.0f, 1275.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 29081.8508f, 31186.1492f}, // parche 24
    {171, 30335.0f, 883.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 29545.8508f, 31371.1492f}, // parche 25
    {172, 30710.0f, 1005.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 29920.8508f, 31855.1492f}, // parche 26
    {173, 31736.0f, 776.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 30946.8508f, 32699.1492f}, // parche 27
    {174, 32546.0f, 648.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 31756.8508f, 33520.1492f}, // parche 28
    {175, 32584.0f, 1033.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 31794.8508f, 33562.1492f}, // parche 29
    {176, 32855.0f, 879.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 32065.8508f, 33892.1492f}, // parche 30
    {177, 33393.0f, 955.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -51, 0, 0, -1, -1, 0, 32603.8508f, 35719.1492f}, // parche 31
    {1, 28592.813f, 875.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 27545.6638f, 29639.9622f}, // Level_Art/MG/Castle/mg_castle_hole_large_1 (1)
    {20, 30921.813f, 788.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 29917.1638f, 31926.4622f}, // Level_Art/MG/Castle/mg_castle_hole_large_3 (2)
    {23, 25536.813f, 583.7285f, 0.0f, 0.0f, 1.1541f, 1.1541f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 24631.0957f, 26442.5303f}, // Level_Art/MG/Castle/mg_castle_hole_small_3 (2)
    {34, 30135.813f, 1020.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 29072.6638f, 31198.9622f}, // Level_Art/MG/Castle/mg_castle_hole_large_2 (2)
    {40, 31830.813f, 599.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 30842.6638f, 32818.9622f}, // Level_Art/MG/Castle/mg_castle_stone_window_2 (2)
    {43, 29462.713f, 667.7285f, 0.0f, 0.0f, 1.1065f, 1.1065f, 1.3495f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 28541.8865f, 30383.5395f}, // Level_Art/MG/Castle/mg_castle_hole_small_1 (2)
    {34, 23414.813f, 828.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 22351.6638f, 24477.9622f}, // Level_Art/MG/Castle/mg_castle_hole_large_2 (1)
    {57, 18193.813f, 739.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 16905.6638f, 19481.9622f}, // Level_Art/MG/Castle/mg_castle_hole_big_start_1
    {58, 26430.813f, 666.8249f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 25401.6638f, 27459.9622f}, // Level_Art/MG/Castle/mg_castle_stained_glass_2 (1)
    {43, 23863.513f, 999.6285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 22955.3638f, 24771.6622f}, // Level_Art/MG/Castle/mg_castle_hole_small_1 (1)
    {82, 30452.813f, 664.5206f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 29428.6638f, 31476.9622f}, // Level_Art/MG/Castle/mg_castle_stained_glass_1 (1)
    {83, 32686.813f, 927.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 31780.1638f, 33593.4622f}, // Level_Art/MG/Castle/mg_castle_hole_small_2 (4)
    {34, 19427.813f, 828.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 18364.6638f, 20490.9622f}, // Level_Art/MG/Castle/mg_castle_hole_large_2
    {23, 21107.813f, 580.7285f, 0.0f, 0.0f, 1.1541f, 1.1541f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 20202.0954f, 22013.5306f}, // Level_Art/MG/Castle/mg_castle_hole_small_3
    {1, 20387.813f, 772.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 19340.6638f, 21434.9622f}, // Level_Art/MG/Castle/mg_castle_hole_large_1
    {20, 21843.813f, 765.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 20839.1638f, 22848.4622f}, // Level_Art/MG/Castle/mg_castle_hole_large_3
    {23, 23989.813f, 809.7285f, 0.0f, 0.0f, 1.0245f, 1.0245f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 23097.191f, 24882.435f}, // Level_Art/MG/Castle/mg_castle_hole_small_3 (1)
    {40, 24191.813f, 599.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 23203.6638f, 25179.9622f}, // Level_Art/MG/Castle/mg_castle_stone_window_2
    {58, 32980.813f, 666.8249f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 31951.6638f, 34009.9622f}, // Level_Art/MG/Castle/mg_castle_stained_glass_2 (2)
    {83, 18776.613f, 890.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 17869.9638f, 19683.2622f}, // Level_Art/MG/Castle/mg_castle_hole_small_2 (1)
    {23, 32645.813f, 580.7285f, 0.0f, 0.0f, 1.1f, 1.1f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 31745.5638f, 33546.0622f}, // Level_Art/MG/Castle/mg_castle_hole_small_3 (4)
    {43, 20249.813f, 912.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 19341.6638f, 21157.9622f}, // Level_Art/MG/Castle/mg_castle_hole_small_1
    {20, 25187.813f, 765.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 24183.1638f, 26192.4622f}, // Level_Art/MG/Castle/mg_castle_hole_large_3 (1)
    {23, 27323.813f, 583.7285f, 0.0f, 0.0f, 1.1541f, 1.1541f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 26418.0957f, 28229.5303f}, // Level_Art/MG/Castle/mg_castle_hole_small_3 (3)
    {131, 18906.813f, 627.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 17914.1638f, 19899.4622f}, // Level_Art/MG/Castle/mg_castle_stone_window_1
    {82, 22358.813f, 664.5206f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 21334.6638f, 23382.9622f}, // Level_Art/MG/Castle/mg_castle_stained_glass_1
    {40, 27790.813f, 599.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 26802.6638f, 28778.9622f}, // Level_Art/MG/Castle/mg_castle_stone_window_2 (1)
    {83, 29291.813f, 852.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 28385.1638f, 30198.4622f}, // Level_Art/MG/Castle/mg_castle_hole_small_2 (3)
    {137, 34031.813f, 566.7285f, 0.0f, 0.0f, 1.0609f, 1.0609f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 32574.2968f, 35489.3292f}, // Level_Art/MG/Castle/mg_castle_end_ruins
    {83, 22601.813f, 878.7285f, 0.0f, 0.0f, 1.1366f, 1.1366f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 21679.117f, 23524.509f}, // Level_Art/MG/Castle/mg_castle_hole_small_2 (2)
    {83, 21488.813f, 848.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 20582.1638f, 22395.4622f}, // Level_Art/MG/Castle/mg_castle_hole_small_2
    {58, 20013.813f, 666.8249f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -49, 0, 0, -1, -1, 0, 18984.6638f, 21042.9622f}, // Level_Art/MG/Castle/mg_castle_stained_glass_2
    {39, 11113.7687f, -981.3291f, 0.0f, 0.0f, -1.0f, 1.0f, -1.9767f, 255, 255, 255, 255, -35, 0, 4, 3, -1, 0, 9214.0f, 13014.0f}, // Level/ElevatorDecorLoop/bg_ruins_tree_5
    {25, 11386.712f, -1409.8358f, 0.0f, 0.0f, -1.0624f, 1.0624f, -64.5985f, 255, 255, 255, 255, -30, 0, 4, 3, -1, 0, 9214.0f, 13014.0f}, // Level/ElevatorDecorLoop/bg_rock
    {63, 11760.0644f, -1926.0237f, 0.0f, 0.0f, 1.0f, 1.0f, -2.4984f, 255, 255, 255, 255, -30, 0, 4, 3, -1, 0, 9214.0f, 13014.0f}, // Level/ElevatorDecorLoop/bg_rock_slab
    {101, 11594.6014f, -1576.713f, 0.0f, 0.0f, -1.0f, 1.0f, -9.0572f, 255, 255, 255, 255, -25, 0, 4, 3, -1, 0, 9214.0f, 13014.0f}, // Level/ElevatorDecorLoop/bg_ruins_tree_4
    {32, 31534.813f, 683.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -20, 0, 0, -1, -1, 0, 30665.6638f, 32403.9622f}, // Level_Art/MG/Castle/mg_castle_torch_1 (5)
    {32, 19678.813f, 664.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -20, 0, 0, -1, -1, 0, 18809.6638f, 20547.9622f}, // Level_Art/MG/Castle/mg_castle_torch_1
    {32, 27088.813f, 596.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -20, 0, 0, -1, -1, 0, 26219.6638f, 27957.9622f}, // Level_Art/MG/Castle/mg_castle_torch_1 (3)
    {29, 33309.813f, 704.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -20, 0, 0, -1, -1, 0, 32440.1638f, 34179.4622f}, // Level_Art/MG/Castle/mg_castle_torch_2 (1)
    {32, 24996.813f, 684.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -20, 0, 0, -1, -1, 0, 24127.6638f, 25865.9622f}, // Level_Art/MG/Castle/mg_castle_torch_1 (2)
    {32, 29892.813f, 713.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -20, 0, 0, -1, -1, 0, 29023.6638f, 30761.9622f}, // Level_Art/MG/Castle/mg_castle_torch_1 (4)
    {32, 22658.813f, 684.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -20, 0, 0, -1, -1, 0, 21789.6638f, 23527.9622f}, // Level_Art/MG/Castle/mg_castle_torch_1 (1)
    {29, 20548.813f, 672.7285f, 0.0f, 0.0f, 1.0f, 1.0f, -6.1919f, 255, 255, 255, 255, -20, 0, 0, -1, -1, 0, 19679.1638f, 21418.4622f}, // Level_Art/MG/Castle/mg_castle_torch_2
    {10, 10535.124f, -1303.5382f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -11, 0, 4, 0, -1, 2, 9200.9748f, 13014.0f}, // evel/StoneWallLoop/mg_elevator_stone_wall_loop 3 (2)
    {26, 8794.2271f, -428.1401f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -11, 0, 4, 0, -1, 2, 7460.0779f, 13014.0f}, // evel/StoneWallLoop/mg_elevator_stone_wall_loop 2 (1)
    {61, 9450.4222f, -1078.6783f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -11, 0, 4, 0, -1, 2, 8116.273f, 13014.0f}, // evel/StoneWallLoop/mg_elevator_stone_wall_loop 3 (1)
    {26, 8136.6178f, 229.4692f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -11, 0, 4, 0, -1, 2, 6802.4686f, 13014.0f}, // evel/StoneWallLoop/mg_elevator_stone_wall_loop 2 (2)
    {93, 10103.7889f, -1734.8734f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -11, 0, 4, 0, -1, 2, 8769.6397f, 13014.0f}, // evel/StoneWallLoop/mg_elevator_stone_wall_loop 3 (3)
    {97, 9881.0503f, -648.0503f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -11, 0, 4, 0, -1, 2, 8546.9011f, 13014.0f}, // Level/StoneWallLoop/mg_elevator_stone_wall_loop 3
    {10, 9226.9765f, 4.6093f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -11, 0, 4, 0, -1, 2, 7892.8273f, 13014.0f}, // Level/StoneWallLoop/mg_elevator_stone_wall_loop 2
    {10, 8569.3671f, 662.2186f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -11, 0, 4, 0, -1, 2, 7235.2179f, 13014.0f}, // evel/StoneWallLoop/mg_elevator_stone_wall_loop 2 (3)
    {73, 22933.513f, 562.0285f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 0, 0, 0, 71, -10, 0, 0, -1, -1, 0, 21977.8638f, 23889.1622f}, // /MG/Castle/mg_castle_shield (2)/mg_castle_shield (1)
    {73, 18596.2328f, 583.8052f, 0.0f, 0.0f, 0.9f, 0.9f, -6.204f, 0, 0, 0, 71, -10, 0, 0, -1, -1, 0, 17640.5836f, 19551.882f}, // _Art/MG/Castle/mg_castle_shield/mg_castle_shield (1)
    {73, 18594.813f, 595.7285f, 0.0f, 0.0f, 0.9f, 0.9f, -6.204f, 255, 255, 255, 255, -9, 0, 0, -1, -1, 0, 17639.1638f, 19550.4622f}, // Level_Art/MG/Castle/mg_castle_shield
    {73, 34314.813f, 480.7285f, 0.0f, 0.0f, 0.9f, 0.9f, -21.2813f, 255, 243, 216, 255, -9, 0, 0, -1, -1, 0, 33359.1638f, 35270.4622f}, // Level_Art/MG/Castle/mg_castle_shield (1)
    {73, 22930.813f, 573.7285f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -9, 0, 0, -1, -1, 0, 21975.1638f, 23886.4622f}, // Level_Art/MG/Castle/mg_castle_shield (2)
    {2, 4281.813f, -188.2715f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -4, 0, 0, -1, 0, 3, -6450.367f, 9785.9892f}, // te_clouds_loop_1_ORIGIN/bg_mount_white_clouds_loop_1
    {16, 9638.0f, 41.0171f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -3, 0, 4, 1, -1, 0, 8606.3508f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (1)
    {107, 11307.0f, -1396.0171f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -3, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_back_stones_loop
    {107, 12442.0f, -2529.0171f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -3, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_back_stones_loop
    {136, 27588.813f, 25.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -3, 0, 0, -1, 6, 0, 16013.1638f, 39164.4622f}, // le/Mist -Set Original Position/mg_castle_mist_loop_2
    {107, 10212.0f, -301.0171f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -3, 0, 4, 1, -1, 0, 8796.8508f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_back_stones_loop
    {16, 13014.0f, -3328.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (15)
    {16, 10786.0f, -1102.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (6)
    {47, -3109.0f, 2599.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 1, 9, -1, 0, 7573.8508f, 10632.1492f}, // Gameplay/Elevator/ScrollingPieces/BASE
    {16, 10499.0f, -816.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (5)
    {16, 12217.0f, -2534.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (12)
    {16, 9918.0f, -237.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 8886.3508f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (2)
    {16, 11637.0f, -1953.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (10)
    {16, 13292.0f, -3604.9998f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (16)
    {16, 12446.0f, -2762.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (13)
    {16, 11344.0f, -1660.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (8)
    {16, 9870.0f, -189.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 8838.3508f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (4)
    {16, 11926.0f, -2242.3999f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (11)
    {16, 11059.0f, -1375.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (7)
    {16, 12730.0f, -3045.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9214.0f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (14)
    {16, 10210.0f, -528.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, 4, 1, -1, 0, 9178.3508f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_base_loop (3)
    {9, 15166.0f, 259.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, 0, -1, -1, 0, 13943.3508f, 16388.6492f}, // Gameplay/Ruins/Arch_3 (2)
    {72, 2056.0f, 319.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, 1, 9, -1, 0, 10598.3508f, 15388.6492f}, // Gameplay/Elevator/ScrollingPieces/END/DragUp/Arch_1
    {9, 1419.0f, 219.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, 1, 9, -1, 0, 9859.3508f, 14853.6492f}, // eplay/Elevator/ScrollingPieces/END/DragUp/Arch_3 (3)
    {85, 17690.0f, -65.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, 0, -1, -1, 0, 15910.3508f, 19469.6492f}, // Gameplay/Ruins/mg_mossy_ground_loop (3)
    {9, 14308.0f, 313.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, 0, -1, -1, 0, 13085.3508f, 15530.6492f}, // Gameplay/Ruins/Arch_3 (1)
    {72, 16147.0f, 379.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, 0, -1, -1, 0, 15026.3508f, 17267.6492f}, // Gameplay/Ruins/Arch_1 (1)
    {9, 3541.0f, 234.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, 1, 9, -1, 0, 11981.3508f, 16975.6492f}, // Gameplay/Elevator/ScrollingPieces/END/DragUp/Arch_3
    {0, 18970.0f, 114.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 17912.8508f, 20027.1492f}, // Gameplay/Castle/mg_castle_ground_right_edge
    {4, 35124.297f, 118.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 33857.1478f, 36391.4462f}, // Gameplay/Castle/mg_castle_ground_loop (2)
    {19, 1874.0f, -283.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 719.8508f, 3028.1492f}, // Gameplay/Mountains/mg_single_platform_large_3
    {48, -513.0f, -282.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, -1666.6492f, 640.6492f}, // Gameplay/Mountains/mg_single_platform_large_1
    {53, 1147.0f, -140.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 2.8508f, 2291.1492f}, // Gameplay/Mountains/mg_single_platform_medium_1
    {55, 5783.0f, -148.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 4651.3508f, 6914.6492f}, // Gameplay/Mountains/mg_single_platform_large_2
    {64, 401.0f, -90.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, -738.6492f, 1540.6492f}, // Gameplay/Mountains/mg_single_platform_6
    {4, 34198.0f, 118.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 32930.8508f, 35465.1492f}, // Gameplay/Castle/mg_castle_ground_loop (1)
    {74, 2669.0f, -18.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 1505.3508f, 3832.6492f}, // Gameplay/Mountains/mg_single_platform_3
    {4, 18290.0f, 117.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 17022.8508f, 19557.1492f}, // Gameplay/Castle/mg_castle_ground_loop
    {76, 3155.0f, -196.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 1996.8508f, 4313.1492f}, // Gameplay/Mountains/mg_single_platform_medium_2
    {78, 4966.0f, -283.0f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 3783.3508f, 6148.6492f}, // Gameplay/Mountains/mg_single_platform_large_4
    {96, 6882.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 5723.8508f, 8040.1492f}, // Gameplay/Mountains/mg_single_platform_1
    {85, 2979.0f, -126.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 1, 9, -1, 0, 10862.3508f, 16970.6492f}, // ator/ScrollingPieces/END/DragUp/mg_mossy_ground_loop
    {98, 33726.0f, 111.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 32752.3508f, 34699.6492f}, // Gameplay/Castle/mg_castle_ground_left_edge
    {106, 4003.0f, -119.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 2840.3508f, 5165.6492f}, // Gameplay/Mountains/mg_single_platform_2
    {108, 7965.0f, 72.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 6785.8508f, 9144.1492f}, // Gameplay/Mountains/mg_single_platform_5
    {120, 19691.813f, 887.7285f, 0.0f, 0.0f, 0.8736f, 0.8736f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 18606.9536f, 20776.6724f}, // vel_Art/MG/Castle/mg_castle_thick_red_fabric_thick_1
    {85, 16486.0f, -57.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 14706.3508f, 18265.6492f}, // Gameplay/Ruins/mg_mossy_ground_loop (2)
    {129, 2318.0f, -125.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 1142.8508f, 3493.1492f}, // Gameplay/Mountains/mg_single_platform_4
    {133, 6448.0f, -67.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 5302.3508f, 7593.6492f}, // Gameplay/Mountains/mg_single_platform_medium_3
    {120, 28511.813f, 887.7285f, 0.0f, 0.0f, 0.8736f, 0.8736f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 27426.9536f, 29596.6724f}, // Art/MG/Castle/mg_castle_thick_red_fabric_thick_1 (1)
    {120, 24500.813f, 875.7285f, 0.0f, 0.0f, 0.8736f, 0.8736f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 23415.9536f, 25585.6724f}, // Art/MG/Castle/mg_castle_thick_red_fabric_thick_1 (2)
    {138, 10052.0f, -46.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, -1, -1, 0, 8581.8508f, 11522.1492f}, // Gameplay/Elevator
    {29, 33713.1174f, 208.6736f, 0.0f, 0.0f, 0.6504f, 1.1045f, -80.4938f, 0, 0, 0, 123, 1, 0, 0, -1, -1, 0, 32835.0525f, 34591.1823f}, // G/Castle/mg_castle_torch_2 (2)/mg_castle_torch_2 (3)
    {38, 17351.813f, 298.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, 0, -1, -1, 0, 16368.1638f, 18335.4622f}, // Level_Art/MG/Castle/mg_castle_entrance_back_2
    {56, 34184.813f, 246.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, 0, -1, -1, 0, 32938.1638f, 35431.4622f}, // Level_Art/MG/Castle/mg_castle_rubble_end
    {85, 14509.0f, -57.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, 0, -1, -1, 0, 12729.3508f, 16288.6492f}, // Gameplay/Ruins/mg_mossy_ground_loop (1)
    {128, 1407.0f, -122.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, 1, 9, -1, 0, 9677.8508f, 15011.1492f}, // tor/ScrollingPieces/END/DragUp/mg_mossy_ground_start
    {91, 1833.0f, 101.7f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 0, 1, 9, -1, 0, 10460.3508f, 15080.6492f}, // y/Elevator/ScrollingPieces/END/DragUp/mg_arch_rubble
    {29, 33710.513f, 218.3285f, 0.0f, 0.0f, 1.0f, 1.0f, -74.9036f, 255, 255, 255, 255, 2, 0, 0, -1, -1, 0, 32840.8638f, 34580.1622f}, // Level_Art/MG/Castle/mg_castle_torch_2 (2)
    {132, 18294.813f, 263.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 0, 0, -1, -1, 0, 16658.6638f, 19930.9622f}, // Level_Art/MG/Castle/mg_castle_rubble_start
    {134, 17939.813f, 720.7285f, 0.0f, 0.0f, 0.9259f, 0.9259f, 0.0f, 255, 255, 255, 255, 5, 0, 0, -1, -1, 0, 16747.9156f, 19131.7104f}, // Level_Art/MG/Castle/mg_castle_thick_red_fabric_start
    {15, 17503.313f, 524.0285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 9, 0, 0, -1, -1, 0, 16279.1638f, 18727.4622f}, // Level_Art/MG/Castle/mg_castle_entrance_back_1
    {113, 17236.513f, 229.0285f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 10, 0, 0, -1, -1, 0, 16339.3638f, 18133.6622f}, // Level_Art/MG/Castle/lv1-1_mg_log-grass_0001
    {116, 34143.0f, 244.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 10, 0, 0, -1, -1, 0, 33277.8508f, 35008.1492f}, // Gameplay/Castle/Exit
    {79, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 1, 1, 0, -1, 0, 1491.3508f, 3692.6492f}, // Gameplay/Mountains/mg_floating_platform_3
    {36, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 3, 1, 1, 1, -1, 0, 12892.3508f, 15103.6492f}, // Gameplay/Ruins/mg_floating_platform_2
    {24, 9955.0f, -545.0171f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1600, 7, 4, 1, -1, 0, 8513.8508f, 13014.0f}, // Level/Ramp Pieces/mg_elevator_ramp_front_stones_loop
    {24, 11093.9414f, -1682.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1600, 7, 4, 1, -1, 0, 9214.0f, 13014.0f}, // l/Ramp Pieces/mg_elevator_ramp_front_stones_loop (1)
    {24, 12233.9414f, -2820.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1600, 7, 4, 1, -1, 0, 9214.0f, 13014.0f}, // l/Ramp Pieces/mg_elevator_ramp_front_stones_loop (2)
    {44, 16215.0f, 271.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, 0, -1, -1, 0, 14974.8508f, 17455.1492f}, // Gameplay/Ruins/Arch_1 (1)/mg_arch_1_front
    {51, 21991.813f, 896.7285f, 0.0f, 0.0f, 0.8011f, 0.8011f, 0.0f, 255, 255, 255, 255, 0, 7, 0, -1, -1, 0, 20933.5043f, 23050.1217f}, // Art/MG/Castle/mg_castle_thick_red_fabric_thick_2 (1)
    {51, 26918.813f, 896.7285f, 0.0f, 0.0f, 0.8011f, 0.8011f, 0.0f, 255, 255, 255, 255, 0, 7, 0, -1, -1, 0, 25860.5043f, 27977.1217f}, // Art/MG/Castle/mg_castle_thick_red_fabric_thick_2 (2)
    {87, 3613.0f, 228.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, 1, 9, -1, 0, 12040.8508f, 17060.1492f}, // vator/ScrollingPieces/END/DragUp/Arch_3/Arch_3_Front
    {51, 31719.813f, 896.7285f, 0.0f, 0.0f, 0.8011f, 0.8011f, 0.0f, 255, 255, 255, 255, 0, 7, 0, -1, -1, 0, 30661.5043f, 32778.1217f}, // Art/MG/Castle/mg_castle_thick_red_fabric_thick_2 (3)
    {51, 24224.813f, 933.7285f, 0.0f, 0.0f, 0.8011f, 0.8011f, -5.5496f, 255, 255, 255, 255, 0, 7, 0, -1, -1, 0, 23166.5043f, 25283.1217f}, // Art/MG/Castle/mg_castle_thick_red_fabric_thick_2 (4)
    {44, 2124.0f, 211.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, 1, 9, -1, 0, 10546.8508f, 15576.1492f}, // or/ScrollingPieces/END/DragUp/Arch_1/mg_arch_1_front
    {51, 18503.813f, 908.7285f, 0.0f, 0.0f, 0.8011f, 0.8011f, 0.0f, 255, 255, 255, 255, 0, 7, 0, -1, -1, 0, 17445.504f, 19562.122f}, // vel_Art/MG/Castle/mg_castle_thick_red_fabric_thick_2
    {114, -2860.0f, 2462.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, 1, 9, -1, 0, 8017.3508f, 10686.6492f}, // evator/ScrollingPieces/BASE/mg_elevator_front_pillar
    {87, 15238.0f, 253.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, 0, -1, -1, 0, 14002.8508f, 16473.1492f}, // Gameplay/Ruins/Arch_3 (2)/Arch_3_Front
    {125, 1812.8135f, 495.7285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 7, 1, 9, -1, 0, 10381.6643f, 15118.9627f}, // y/Elevator/ScrollingPieces/END/DragUp/mg_arch_topper
    {87, 1491.0f, 213.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 7, 1, 9, -1, 0, 9918.8508f, 14938.1492f}, // r/ScrollingPieces/END/DragUp/Arch_3 (3)/Arch_3_Front
    {87, 14380.0f, 307.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 7, 0, -1, -1, 0, 13144.8508f, 15615.1492f}, // Gameplay/Ruins/Arch_3 (1)/Arch_3_Front
    {49, 11956.6401f, -2621.8168f, 0.0f, 0.0f, 1.2915f, 1.2915f, 0.0f, 255, 255, 255, 255, 4, 7, 4, 3, -1, 0, 9214.0f, 13014.0f}, // Level/ElevatorDecorLoop/fg_tree_3
    {7, 12461.5143f, -3241.2423f, 0.0f, 0.0f, 1.1914f, 1.1914f, -9.406f, 255, 255, 255, 255, 5, 7, 4, 3, -1, 0, 9214.0f, 13014.0f}, // Level/ElevatorDecorLoop/fg_round_rock_1
    {67, 10883.9591f, -1629.746f, 0.0f, 0.0f, 1.2207f, 1.2207f, 0.0f, 255, 255, 255, 255, 5, 7, 4, 3, -1, 0, 9214.0f, 13014.0f}, // Level/ElevatorDecorLoop/fg_tree_1
    {109, 12766.9845f, -3378.421f, 0.0f, 0.0f, -1.2304f, 1.2304f, 1.8888f, 255, 255, 255, 255, 6, 7, 4, 3, -1, 0, 9214.0f, 13014.0f}, // Level/ElevatorDecorLoop/fg_tree_2
    {5, 10180.0f, -640.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 10, 7, 4, 2, -1, 0, 7253.8907f, 13014.0f}, // Level/CloudsLoop/bg_mount_misty_clouds_1
    {5, 10583.0f, -1157.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 10, 7, 4, 2, -1, 0, 7656.8907f, 13014.0f}, // Level/CloudsLoop/bg_mount_misty_clouds_1 (1)
    {90, 8818.0f, -1274.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 11, 7, 4, 2, -1, 0, 5593.7102f, 13014.0f}, // Level/CloudsLoop/bg_mount_misty_clouds_2 (3)
    {143, 27588.813f, -78.2715f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 40, 7, 0, -1, 7, 0, 16140.6638f, 39036.9622f}, // le/Mist -Set Original Position/mg_castle_mist_loop_1
    {33, 20221.486f, -190.8166f, -0.1f, -0.1f, 0.9159f, -0.9159f, 0.0f, 123, 121, 108, 255, 85, 7, 0, -1, -1, 0, 17005.9268f, 19760.4114f}, // Level_Art/FG/Castle/mg_castle_back_wall_loop
    {35, 37154.914f, 144.3285f, -0.1f, -0.1f, 0.7359f, 0.7359f, 0.0f, 255, 255, 255, 255, 90, 7, 0, -1, -1, 0, 32904.9167f, 34649.4724f}, // Level_Art/FG/Castle/fg_castle_wall_start_piece (1)
    {105, 37790.812f, 142.1285f, -0.1f, -0.1f, 0.75f, 0.75f, 0.0f, 255, 255, 255, 255, 90, 7, 0, -1, -1, 0, 33214.1253f, 35496.442f}, // Level_Art/FG/Castle/fg_castle_wall_loop (1)
    {37, 18957.82f, 895.4785f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 100, 7, 0, -1, -1, 0, 16903.496f, 19206.6373f}, // el_Art/FG/Castle/mg_castle_thick_beige_fabric_skinny
    {46, 19736.547f, 119.4785f, -0.05f, -0.05f, 0.5974f, 0.5974f, 0.0f, 255, 255, 255, 255, 100, 7, 0, -1, -1, 0, 17746.7471f, 19846.6757f}, // Level_Art/FG/Castle/fg_castle_wall_end_piece
    {37, 33604.06f, 963.4785f, -0.05f, -0.05f, 1.0f, 1.0f, -3.8256f, 255, 255, 255, 255, 100, 7, 0, -1, -1, 0, 30852.296f, 33155.4373f}, // rt/FG/Castle/mg_castle_thick_beige_fabric_skinny (1)
    {112, 13567.514f, -2629.0215f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 100, 7, 3, -1, -1, 0, 9214.0f, 13014.0f}, // Level_Art/BG/Drag_Ruins/fg_grassy_ruins_1 (1)
    {105, 19052.387f, 119.4785f, -0.05f, -0.05f, 0.5974f, 0.5974f, 0.0f, 255, 255, 255, 255, 100, 7, 0, -1, -1, 0, 17039.9819f, 19250.2791f}, // Level_Art/FG/Castle/fg_castle_wall_loop
    {6, 19747.314f, 361.7284f, -0.1f, -0.1f, -0.7624f, 0.7624f, 2.5665f, 255, 255, 255, 255, 105, 7, 0, -1, -1, 0, 16973.0611f, 18931.1461f}, // Level_Art/FG/Castle/fg_castle_knight_1
    {86, 17721.813f, 373.5285f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 110, 7, 0, -1, -1, 0, 16346.1639f, 19097.4621f}, // Level_Art/MG/Castle/mg_castle_entrance_front
    {14, 10779.913f, -2066.5215f, -0.15f, -0.15f, 1.0f, 1.0f, -25.0715f, 93, 91, 77, 255, 155, 7, 3, -1, -1, 0, 9214.0f, 13014.0f}, // Level_Art/BG/Drag_Ruins/bg_mount_mountain_large (2)
    {135, 3990.8887f, -294.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 190, 7, 0, -1, 5, 3, -6734.8534f, 9785.9892f}, // uds/fg_white_clouds_loop_ORIGIN/fg_white_clouds_loop
    {70, 18329.904f, -64.0236f, -0.1f, -0.1f, -1.0f, 1.0f, 0.0f, 215, 218, 195, 255, 200, 7, 0, -1, -1, 0, 15031.5953f, 18295.5029f}, // Level_Art/FG/Ruins/bg_ruins_grassy_1 (1)
    {75, 22679.314f, 892.2285f, -0.1f, -0.1f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 200, 7, 0, -1, -1, 0, 19749.2407f, 21485.8756f}, // Level_Art/FG/Castle/fg_castle_chains
    {104, 6013.824f, -176.0715f, -0.1f, -0.1f, -0.6f, 0.6626f, 0.0f, 255, 255, 255, 255, 200, 7, 0, -1, -1, 0, 4409.0574f, 6525.168f}, // Level_Art/FG/Trees/fg-tree_closest_05 (1)
    {52, 11517.214f, -2272.7715f, -0.1f, -0.1f, -1.0f, 1.0f, 5.6046f, 255, 255, 255, 255, 200, 7, 3, -1, -1, 0, 8038.6953f, 13014.0f}, // Level_Art/BG/Drag_Ruins/fg_tree_5
    {75, 24629.564f, 892.2285f, -0.1f, -0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 200, 7, 0, -1, -1, 0, 21522.1953f, 23258.8302f}, // Level_Art/FG/Castle/fg_castle_chains (1)
    {19, -583.7865f, -410.7715f, -0.1f, -0.1f, 1.0f, 1.0f, 0.0f, 84, 84, 84, 255, 200, 7, 0, -1, -1, 0, -1579.9415f, 518.5115f}, // Level_Art/FG/Rocks/mg_single_platform_large_3
    {75, 27794.584f, 892.2285f, -0.1f, -0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 200, 7, 0, -1, -1, 0, 24399.4862f, 26136.1211f}, // Level_Art/FG/Castle/fg_castle_chains (2)
    {104, 1139.442f, -223.6716f, -0.1f, -0.1f, 0.6626f, 0.6626f, 0.0f, 255, 255, 255, 255, 200, 7, 0, -1, -1, 0, -22.2003f, 2093.913f}, // Level_Art/FG/Trees/fg-tree_closest_05
    {123, 19141.229f, 253.9807f, -0.1f, -0.1f, 0.7683f, 0.7683f, 0.0f, 255, 255, 255, 255, 215, 7, 0, -1, -1, 0, 16404.6657f, 18397.5688f}, // Level_Art/FG/Ruins/fg_statue_atlas
    {3, -512.0865f, -285.5215f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, 0, -1, -1, 0, -1378.0311f, 487.4458f}, // Level_Art/FG/Other/fg_leaning_pillar (1)
    {12, 15325.922f, 153.917f, -0.15f, -0.15f, -0.8876f, 0.8876f, 0.0f, 255, 255, 255, 255, 300, 7, 0, -1, -1, 0, 12352.0176f, 14301.7598f}, // Level_Art/FG/Ruins/fg_statue_archer
    {71, 33875.547f, 1011.9785f, -0.15f, -0.15f, 0.7417f, 0.7417f, 0.0f, 255, 255, 255, 255, 300, 7, 0, -1, -1, 0, 28537.6226f, 30376.3721f}, // Level_Art/FG/Castle/fg_castle_roof_rubble (2)
    {71, 26638.002f, 1011.9785f, -0.15f, -0.15f, 0.7417f, 0.7417f, 0.0f, 255, 255, 255, 255, 300, 7, 0, -1, -1, 0, 22244.1066f, 24082.8534f}, // Level_Art/FG/Castle/fg_castle_roof_rubble (1)
    {52, 7858.431f, 60.3785f, -0.15f, -0.15f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, 0, -1, -1, 0, 5837.2016f, 7829.635f}, // Level_Art/FG/Trees/fg_tree_2 (4)
    {14, 10399.102f, -324.4219f, -0.15f, -0.15f, -1.0f, 1.0f, -10.4621f, 93, 91, 77, 255, 300, 7, 2, -1, -1, 0, 7637.7189f, 13014.0f}, // rollingPieces/Drag_Mountains/bg_mount_mountain_large
    {14, 11154.193f, -2572.5215f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 93, 91, 77, 255, 300, 7, 3, -1, -1, 0, 7408.2328f, 13014.0f}, // Level_Art/BG/Drag_Ruins/bg_mount_mountain_large (1)
    {109, 9239.88f, -14.0215f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, 0, -1, -1, 0, 7023.2442f, 9046.1123f}, // Level_Art/FG/Trees/fg_tree_2
    {112, 19417.79f, 6.6477f, -0.15f, -0.15f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, 0, -1, -1, 0, 15728.8181f, 18041.2515f}, // Level_Art/FG/Ruins/fg_grassy_ruins_1
    {92, 17517.5f, 157.6761f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, 0, -1, -1, 0, 13611.1257f, 15584.7077f}, // Level_Art/FG/Ruins/fg_statue_discus_thrower
    {103, 22390.23f, 347.7284f, -0.2f, -0.2f, 0.7624f, 0.7624f, -8.7057f, 255, 255, 255, 255, 400, 7, 0, -1, -1, 0, 17761.387f, 19555.663f}, // Level_Art/FG/Castle/fg_castle_knight_2
    {17, 13198.303f, 18.7649f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, 0, -1, -1, 0, 10072.6282f, 11924.5435f}, // Level_Art/FG/Ruins/fg_rock_slab
    {41, 19938.338f, 72.8602f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, 0, -1, -1, 0, 15075.751f, 16825.5898f}, // Level_Art/FG/Ruins/fg_statue_spoonlady
    {89, 15045.193f, -51.639f, -0.25f, -0.25f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, 0, -1, -1, 0, 11180.035f, 12892.2738f}, // Level_Art/FG/Ruins/fg_rock_ruins
    {95, 18463.299f, -28.9834f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 141, 141, 141, 255, 500, 7, 0, -1, -1, 0, 13725.3198f, 15815.9586f}, // Level_Art/FG/Ruins/fg_grassy_ruins_2
    {102, 22593.426f, 180.4785f, -0.25f, -0.25f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, 0, -1, -1, 0, 17227.0214f, 18922.4602f}, // Level_Art/FG/Ruins/fg_statue_broken_plate
    {71, 33999.086f, 1057.4785f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, 0, -1, -1, 0, 26278.7494f, 28119.7882f}, // Level_Art/FG/Castle/fg_castle_roof_rubble
    {102, 16976.777f, 78.4267f, -0.25f, -0.25f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 500, 7, 0, -1, -1, 0, 12755.3422f, 14407.501f}, // Level_Art/FG/Ruins/fg_statue_broken_plate (1)
    {7, 7827.449f, 24.4058f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 504, 7, 0, -1, -1, 0, 5380.2398f, 7143.6786f}, // Level_Art/FG/Rocks/rock
    {49, 7317.091f, -134.5215f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 504, 7, 0, -1, -1, 0, 4935.9534f, 6771.3922f}, // Level_Art/FG/Trees/fg_tree_2 (3)
    {109, 4148.9634f, -257.5325f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 504, 7, 0, -1, -1, 0, 2388.6514f, 4249.6901f}, // Level_Art/FG/Trees/fg_tree_2
    {31, 5267.1177f, -293.9215f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 505, 7, 0, -1, -1, 0, 3337.5748f, 5089.8135f}, // Level_Art/FG/Rocks/rock (1)
    {52, 7139.341f, -51.0215f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 505, 7, 0, -1, -1, 0, 4794.9534f, 6627.9922f}, // Level_Art/FG/Trees/fg_tree_2 (2)
    {89, 3645.341f, -218.2717f, -0.25f, -0.25f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 505, 7, 0, -1, -1, 0, 2060.1534f, 3772.3922f}, // Level_Art/FG/Rocks/rock
    {109, -823.6865f, 51.9785f, -0.25f, -0.25f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 505, 7, 0, -1, -1, 0, -1589.4686f, 271.5702f}, // Level_Art/FG/Trees/fg_tree_3
    {67, 4378.9634f, -215.2717f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 505, 7, 0, -1, -1, 0, 2566.2514f, 4440.0901f}, // Level_Art/FG/Trees/fg_tree_2 (1)
    {11, 4333.8887f, -307.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 590, 7, 0, -1, 2, 3, -11842.1323f, 9785.9892f}, // uds/fg_mauve_clouds_loop_ORIGIN/fg_mauve_clouds_loop
    {27, 21223.193f, -28.5147f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, 0, -1, -1, 0, 15480.0337f, 17171.0325f}, // Level_Art/FG/Ruins/fg_statue_column
    {49, 12066.014f, -2676.5454f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, 3, -1, -1, 0, 8792.2037f, 13014.0f}, // Level_Art/BG/Drag_Ruins/fg_tree_3
    {89, 11384.014f, -2545.7715f, -0.3f, -0.3f, 1.3f, 1.3f, 0.0f, 255, 255, 255, 255, 600, 7, 3, -1, -1, 0, 9214.0f, 13014.0f}, // Level_Art/BG/Drag_Ruins/fg_rock_ruins
    {52, 10853.446f, 18.1285f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, 0, -1, -1, 0, 7467.536f, 9230.0732f}, // Level_Art/FG/Trees/fg-tree_closest_04 (2)
    {27, 16363.769f, -58.608f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, 0, -1, -1, 0, 11742.0152f, 13433.014f}, // Level_Art/FG/Ruins/fg_statue_column (1)
    {6, 44865.812f, 307.7285f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, 0, -1, -1, 0, 33614.7406f, 35409.5855f}, // Level_Art/FG/Castle/fg_castle_knight_1 (1)
    {31, 10762.446f, -66.8716f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 602, 7, 0, -1, -1, 0, 7436.3822f, 9121.2271f}, // Level_Art/FG/Rocks/fg_round_rock_2
    {28, 16650.928f, 8.7263f, -0.35f, -0.35f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 700, 7, 0, -1, -1, 0, 11488.3547f, 13179.6868f}, // Level_Art/FG/Ruins/fg_boulder
    {124, 11815.5f, -2524.2578f, -0.35f, -0.35f, 1.0f, 1.0f, 11.1239f, 255, 255, 255, 255, 700, 7, 3, -1, -1, 0, 8483.5932f, 13014.0f}, // Level_Art/BG/Drag_Ruins/fg-tree_closest_02
    {17, 9636.922f, 8.5785f, -0.35f, -0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 705, 7, 0, -1, -1, 0, 6315.3873f, 7961.5342f}, // Level_Art/FG/Rocks/rock (6)
    {28, 6694.4116f, -214.9717f, -0.45f, -0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 905, 7, 0, -1, -1, 0, 3829.4913f, 5404.1799f}, // Level_Art/FG/Rocks/rock (2)
    {100, 10193.133f, 97.5785f, -0.45f, -0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 905, 7, 0, -1, -1, 0, 6281.713f, 7777.7808f}, // Level_Art/FG/Rocks/rock (5)
    {100, 5545.6377f, -184.1715f, -0.45f, -0.45f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 905, 7, 0, -1, -1, 0, 3076.5438f, 4572.6117f}, // Level_Art/FG/Rocks/rock (3)
    {89, 9625.412f, 59.8285f, -0.45f, -0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 905, 7, 0, -1, -1, 0, 5900.1812f, 7376.2491f}, // Level_Art/FG/Rocks/rock (4)
    {145, 4528.8887f, -275.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 990, 7, 0, -1, 8, 3, -11710.5647f, 9785.9892f}, // s/fg_dark_clouds_2_loop_ORIGIN/fg_dark_clouds_2_loop
    {100, 1071.171f, -215.5217f, -0.55f, -0.55f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1100, 7, 0, -1, -1, 0, -8.6956f, 1390.8517f}, // Level_Art/FG/Rocks/fg_round_rocks
    {17, 651.2706f, -138.5217f, -0.55f, -0.55f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1101, 7, 0, -1, -1, 0, -296.6959f, 1137.045f}, // Level_Art/FG/Rocks/fg_rock_slab
    {5, 11011.214f, -1495.2715f, -0.6f, -0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1200, 7, 3, -1, -1, 0, 7285.0655f, 13014.0f}, // Level_Art/BG/Drag_Ruins/bg_mount_misty_clouds_1 (3)
    {89, 14262.465f, 132.6f, -0.6f, -0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1205, 7, 0, -1, -1, 0, 8245.1974f, 9582.8839f}, // Level_Art/FG/Rocks/fg_rock_ruins
    {28, 3549.8535f, -153.7f, -0.65f, -0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1300, 7, 0, -1, -1, 0, 1459.5178f, 2843.335f}, // Level_Art/FG/Rocks/fg_boulder
    {139, 14367.434f, 94.6285f, -0.65f, -0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1301, 7, 0, -1, -1, 0, 8014.112f, 9400.9595f}, // Level_Art/FG/Trees/fg-tree_closest_04 (3)
    {7, 14283.434f, 97.8785f, -0.65f, -0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1303, 7, 0, -1, -1, 0, 7988.6575f, 9324.5959f}, // Level_Art/FG/Rocks/fg_round_rock_2 (1)
    {17, 15661.914f, 34.4285f, -0.7f, -0.7f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1310, 7, 0, -1, -1, 0, 8559.2734f, 9866.5078f}, // Level_Art/FG/Rocks/rock (8)
    {68, 4163.0f, -184.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1490, 7, 0, -1, 3, 3, -11238.6493f, 9785.9892f}, // s/fg_dark_clouds_1_loop_ORIGIN/fg_dark_clouds_1_loop
    {100, 15740.215f, 44.4285f, -0.7f, -0.7f, 1.0f, 1.0f, -12.4124f, 255, 255, 255, 255, 1495, 7, 0, -1, -1, 0, 8620.9211f, 9896.9789f}, // Level_Art/FG/Rocks/rock (7)
    {104, 16069.28f, -74.0215f, -0.75f, -0.75f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1500, 7, 0, -1, -1, 0, 8408.3605f, 9956.531f}, // Level_Art/FG/Trees/fg-tree_closest_05
    {21, 1544.4702f, -298.7717f, -0.9f, -0.9f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1800, 7, 0, -1, -1, 0, 98.59f, 1527.1681f}, // Level_Art/FG/Trees/fg-tree_closest_03
    {3, 4695.3887f, -165.9004f, -0.9f, -0.9f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1800, 7, 0, -1, -1, 0, 1906.705f, 3035.8094f}, // Level_Art/FG/Other/fg_leaning_pillar
    {130, -876.5865f, 22.2282f, -0.9f, -0.9f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1800, 7, 0, -1, -1, 0, -1174.0715f, 251.3488f}, // Level_Art/FG/Trees/fg-tree_closest_04
    {140, 15970.11f, 14.1283f, -0.9f, -0.9f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1800, 7, 0, -1, -1, 0, 7669.7162f, 9140.9259f}, // Level_Art/FG/Trees/fg-tree_closest_04 (1)
};
/// Primer decorado por delante del jugador.
constexpr int decor_front = 262;
/// PlatformingLevel._bossPortrait (tarjeta de derrota).
constexpr uint16_t mugshot = 1440;
enum Group { Always, CliffsRuins, ScalesCastle, CliffsLift, ScalesRuins, RuinsExit, CliffsRidge, RidgeRuins, LiftCastle, CastleExit, LiftRuins, RuinsCastle, Lift, Exit, GROUPS };
static constexpr int group_first[] = {0, 4, 6, 7, 14, 18, 20, 25, 32, 33, 43, 48, 51, 55};
static constexpr int group_count[] = {4, 2, 1, 7, 4, 2, 5, 7, 1, 10, 5, 3, 4, 1};
/// x de camara entre las que hace falta cada grupo.
static constexpr float group_cam[][2] = {{-1000000.0f, 1000000.0f}, {-1000000.0f, 18000.0f}, {2000.0f, 24600.0f}, {-1000000.0f, 13000.0f}, {2000.0f, 18000.0f}, {11600.0f, 1000000.0f}, {-1000000.0f, 10200.0f}, {5400.0f, 18000.0f}, {9000.0f, 24600.0f}, {16600.0f, 1000000.0f}, {9000.0f, 18000.0f}, {11600.0f, 24600.0f}, {9000.0f, 13000.0f}, {28600.0f, 1000000.0f}};
/// Animados que no son enemigos: helices y plataformas (`giant`: su bit en MountainView.giant_gone).
struct Prop { uint16_t clip; int8_t mover, giant; float x, y, sx, sy; int16_t order; };
static constexpr Prop props[] = {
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
static constexpr Shards shards[] = {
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
static constexpr float holes[][4] = {{17711.0f, 976.0f, 18663.0f, 542.0f}, {18680.0f, 990.0f, 18857.0f, 812.0f}, {18812.0f, 794.0f, 18975.0f, 517.0f}, {19169.0f, 1077.0f, 19683.0f, 635.0f}, {19894.0f, 873.0f, 20130.0f, 446.0f}, {20182.0f, 1010.0f, 20257.0f, 819.0f}, {20232.0f, 982.0f, 20520.0f, 543.0f}, {21009.0f, 646.0f, 21192.0f, 531.0f}, {21392.0f, 948.0f, 21569.0f, 770.0f}, {21638.0f, 976.0f, 21982.0f, 598.0f}, {22247.0f, 877.0f, 22482.0f, 450.0f}, {22492.0f, 991.0f, 22693.0f, 788.0f}, {23156.0f, 1077.0f, 23670.0f, 635.0f}, {23796.0f, 1097.0f, 23871.0f, 906.0f}, {23903.0f, 867.0f, 24064.0f, 766.0f}, {24103.0f, 770.0f, 24265.0f, 493.0f}, {24982.0f, 976.0f, 25326.0f, 598.0f}, {25438.0f, 649.0f, 25621.0f, 534.0f}, {26311.0f, 873.0f, 26547.0f, 446.0f}, {27225.0f, 649.0f, 27408.0f, 534.0f}, {27702.0f, 770.0f, 27864.0f, 493.0f}, {28437.0f, 1085.0f, 28725.0f, 646.0f}, {29195.0f, 952.0f, 29372.0f, 774.0f}, {29386.0f, 774.0f, 29469.0f, 563.0f}, {29877.0f, 1269.0f, 30391.0f, 827.0f}, {30341.0f, 877.0f, 30576.0f, 450.0f}, {30716.0f, 999.0f, 31060.0f, 621.0f}, {31742.0f, 770.0f, 31904.0f, 493.0f}, {32552.0f, 642.0f, 32725.0f, 533.0f}, {32590.0f, 1027.0f, 32767.0f, 849.0f}, {32861.0f, 873.0f, 33097.0f, 446.0f}, {33399.0f, 949.0f, 34924.0f, 180.0f}};
/// Lo mismo para el muro del elevador; `drag`: la caja viaja con Drag_Ruins.
struct Stone { bool drag; float left, top, right, bottom; };
static constexpr Stone stones[] = {{true, 11340.813f, -1981.2715f, 12059.813f, -2593.2715f}, {true, 11494.813f, -2150.2715f, 12213.813f, -2762.2715f}, {false, 9116.3564f, 218.3823f, 9835.3564f, -393.6177f}, {true, 11150.813f, -1784.2715f, 11869.813f, -2396.2715f}, {false, 9301.3564f, -16.6177f, 10020.3564f, -628.6177f}};
/// ScrollingSprite: velocidad hacia la izquierda, ancho de la vuelta y copias a cada lado.
struct Drift { float speed, size; int count; };
static constexpr Drift drifts[] = {{25.0f, 2840.4108f, 2}, {50.0f, 4271.96f, 4}, {75.0f, 2797.6128f, 4}, {125.0f, 4175.0f, 2}, {25.0f, 4869.1407f, 1}, {50.0f, 2839.0232f, 2}, {20.0f, 1961.0f, 4}, {45.0f, 1938.0f, 4}, {100.0f, 2809.134f, 4}};
/// ScrollingBackgroundElevator, relativos a su posicion en la escena: velocidad respecto al elevador, de donde
/// vuelve a salir y donde da la vuelta.
struct Loop { float rate, start_x, start_y, end_x, end_y; };
static constexpr Loop loops[] = {{1.0f, -4.9497f, 4.9497f, -659.0235f, 657.6093f}, {1.0f, -565.6854f, 565.6854f, -1831.0f, 1894.0171f}, {1.25f, -565.6854f, 565.6854f, -4769.0f, 4642.0f}, {1.25f, -565.6854f, 565.6854f, -6218.2974f, 7034.2979f}, {0.75f, -1262.0f, 1731.0f, -3115.0f, 3027.0f}};
/// x donde empieza la caja que tapa las nubes de la montana.
constexpr float cloud_edge = 8996.84f;
/// MountainPlatformingLevelCyclopsPeek: posicion con parallax.
constexpr float peek_x = 17338.23f, peek_y = 678.25f, peek_speed = 0.05f, peek_speed_y = 0.05f;
}
