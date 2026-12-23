#pragma once
#include <cstdint>
// GENERADO por tools/pack_harbour_atlas.py. No editar a mano.
// Perilous Piers (scene_level_platforming_3_1F): sprites, clips de los Animator y decorado.
namespace harbour_art
{
constexpr int pages = 63;
/// left/top: esquina respecto al pivote (y hacia arriba); unit: unidades de mundo por texel.
struct Image { uint8_t page; int16_t x, y, w, h; float left, top, unit; };
struct Key { float t; int16_t spr; };
/// Un SpriteRenderer de un clip: posicion y escala del hijo respecto a la raiz, capa y orden.
struct Track { uint16_t first, count; int16_t order; uint8_t layer; float x, y, sx, sy; };
/// end: evento con el que se destruye el efecto, o la duracion.
struct Clip { float len, end; bool loop; uint8_t tracks; uint16_t first; };
/// Posicion = (x, y) + camara * speed; se ve con la camara entre lo y hi. sag: HarbourView.sag; water: capa de agua.
struct Decor { uint16_t spr; float x, y, speed, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer; int8_t sag; uint8_t water; float lo, hi; };
/// Sus cuadros van seguidos desde Decor.spr; bajo las olas sigue un rectangulo de color plano hasta bottom.
struct Water { uint8_t r, g, b; float left, right, bottom; };
constexpr int water_frames = 70;

enum ClipId : uint16_t
{
    Barnacle_Idle = 0,
    Barnacle_Shoot = 1,
    Urchin_Walk = 2,
    Urchin_Turn = 3,
    Urchin_TurnEnd = 4,
    Crab_Pick = 5,
    Crab_TurnLeft = 6,
    Crab_WalkBack = 7,
    Crab_TurnRight = 8,
    Crab_IdleRight = 9,
    Crab_WalkBackRight = 10,
    Crab_IdleLeft = 11,
    Crab_Turn = 12,
    Lobster_False = 13,
    Lobster_Idle = 14,
    Lobster_TuckStart = 15,
    Lobster_Tuck = 16,
    Lobster_WarningStart = 17,
    Lobster_WarningLoop = 18,
    Lobster_Attack = 19,
    Lobster_AttackTransIdle = 20,
    Lobster_Emerge = 21,
    LobsterSplash_False = 22,
    LobsterSplash_SplashWarning = 23,
    LobsterSplash_SplashEmerge = 24,
    Buoy_animplatforminglevelbuoy = 25,
    Octopus_Idle = 26,
    Octopus_Shoot = 27,
    OctopusGems_ShineA1 = 28,
    OctopusGems_ShineB1 = 29,
    OctopusGems_ShineB2 = 30,
    OctopusGems_ShineA2 = 31,
    OctopusTentacles_TentaclesOff = 32,
    OctopusTentacles_TentaclesFast = 33,
    OctopusTentacles_TentaclesIdle = 34,
    OctopusSplash_SplashOff = 35,
    OctopusSplash_Splash = 36,
    OctopusSquish_False = 37,
    OctopusSquish_SquishStart = 38,
    OctopusSquish_SquishEnd = 39,
    OctopusSquish_Squish = 40,
    OctopusWince_WinceOff = 41,
    OctopusWince_TuckWince = 42,
    OctopusWince_IdleWince = 43,
    OctopusWince_TuckWinceEnd = 44,
    Clam_False = 45,
    Clam_Slow = 46,
    Clam_Shoot = 47,
    Clam_Fast = 48,
    Clam_Slow2 = 49,
    TentacleA_animplatformingleveltentacleplatforma = 50,
    TentacleA_animplatformingleveltentacleplatformb = 51,
    TentacleB_animplatformingleveltentacleplatformb = 52,
    TentacleC_animplatformingleveltentacleplatformc = 53,
    IcebergA_animplatformingleveliceberg1 = 54,
    IcebergB_animplatformingleveliceberg2 = 55,
    IcebergC_animplatformingleveliceberg3 = 56,
    Coin_animlevelcoinidle = 57,
    Coin_animlevelcoindeath = 58,
    Coin_animlevelcoindeathreverse = 59,
    Fish_Pick = 60,
    Fish_IdleA2 = 61,
    Fish_IdleB1 = 62,
    Fish_IdleB2 = 63,
    Fish_IdleC1 = 64,
    Fish_IdleC2 = 65,
    Fish_IdleD1 = 66,
    Fish_IdleD2 = 67,
    Fish_IdleA1 = 68,
    Krill_Pick = 69,
    Krill_Fast = 70,
    Krill_Slow = 71,
    Starfish_animplatformingstarfishidle = 72,
    StarPop_animplatformingstarfishexplode = 73,
    BubbleBlue_Bubbles = 74,
    BubbleBlue_Pop = 75,
    BubblePink_Bubbles = 76,
    BubblePink_Pop = 77,
    BarnacleShot_animplatformingbarnacleshotintro = 78,
    BarnacleShot_animplatformingbarnacleshotidle = 79,
    BarnacleShotRotate_animplatformingbarnacleshotrotate = 80,
    ClamShot_animplatformingclamprojectilestart = 81,
    ClamShot_animplatformingclamprojectile = 82,
    LobsterShot_Launch = 83,
    LobsterShot_Idle = 84,
    Megasplash_animlevelflyingmermaidmegasplashlarge = 85,
    OctopusShot_animplatformingleveloctopuscannonball = 86,
    OctopusPuff_animplatformingleveloctopuscannonballpuff = 87,
    SmallBang_A = 88,
    SmallBang_B = 89,
    SmallBang_C = 90,
    SmallZap_A = 91,
    SmallStars_A = 92,
    SmallStars_B = 93,
    BigBang_A = 94,
    BigBang_B = 95,
    BigBang_C = 96,
    BigZap_A = 97,
    BigStars_A = 98,
    BigStars_B = 99,
    BossBang_A = 100,
    RockPieceA_animplatforminglevelicebergpiecea = 101,
    RockPieceB_animplatforminglevelicebergpieceb = 102,
    RockPieceC_animplatforminglevelicebergpiecec = 103,
    RockPieceD_animplatforminglevelicebergpieced = 104,
    RockPieceE_animplatforminglevelicebergpiecee = 105,
    CLIPS
};
/// Primer estado de cada capa de cada Animator (el core cuenta los estados desde ahi).
constexpr uint16_t BarnacleBase = 0;
constexpr uint16_t UrchinBase = 2;
constexpr uint16_t CrabBase = 5;
constexpr uint16_t LobsterBase = 13;
constexpr uint16_t LobsterSplashBase = 22;
constexpr uint16_t BuoyBase = 25;
constexpr uint16_t OctopusBase = 26;
constexpr uint16_t OctopusGemsBase = 28;
constexpr uint16_t OctopusTentaclesBase = 32;
constexpr uint16_t OctopusSplashBase = 35;
constexpr uint16_t OctopusSquishBase = 37;
constexpr uint16_t OctopusWinceBase = 41;
constexpr uint16_t ClamBase = 45;
constexpr uint16_t TentacleABase = 50;
constexpr uint16_t TentacleBBase = 52;
constexpr uint16_t TentacleCBase = 53;
constexpr uint16_t IcebergABase = 54;
constexpr uint16_t IcebergBBase = 55;
constexpr uint16_t IcebergCBase = 56;
constexpr uint16_t CoinBase = 57;
constexpr uint16_t FishBase = 60;
constexpr uint16_t KrillBase = 69;
constexpr uint16_t StarfishBase = 72;
constexpr uint16_t StarPopBase = 73;
constexpr uint16_t BubbleBlueBase = 74;
constexpr uint16_t BubblePinkBase = 76;
constexpr uint16_t BarnacleShotBase = 78;
constexpr uint16_t BarnacleShotRotateBase = 80;
constexpr uint16_t ClamShotBase = 81;
constexpr uint16_t LobsterShotBase = 83;
constexpr uint16_t MegasplashBase = 85;
constexpr uint16_t OctopusShotBase = 86;
constexpr uint16_t OctopusPuffBase = 87;
constexpr uint16_t SmallBangBase = 88;
constexpr uint16_t SmallZapBase = 91;
constexpr uint16_t SmallStarsBase = 92;
constexpr uint16_t BigBangBase = 94;
constexpr uint16_t BigZapBase = 97;
constexpr uint16_t BigStarsBase = 98;
constexpr uint16_t BossBangBase = 100;
constexpr uint16_t RockPieceABase = 101;
constexpr uint16_t RockPieceBBase = 102;
constexpr uint16_t RockPieceCBase = 103;
constexpr uint16_t RockPieceDBase = 104;
constexpr uint16_t RockPieceEBase = 105;

static constexpr Clip clips[] = {
    {0.9583f, 0.9583f, true, 1, 0}, // Barnacle_Idle
    {0.9167f, 0.9167f, true, 1, 1}, // Barnacle_Shoot
    {0.625f, 0.625f, true, 2, 2}, // Urchin_Walk
    {0.2917f, 0.2917f, true, 2, 4}, // Urchin_Turn
    {0.2083f, 0.2083f, true, 2, 6}, // Urchin_TurnEnd
    {0.0f, 0.0f, false, 0, 8}, // Crab_Pick
    {0.375f, 0.375f, true, 2, 8}, // Crab_TurnLeft
    {0.25f, 0.25f, true, 1, 10}, // Crab_WalkBack
    {0.375f, 0.375f, true, 2, 11}, // Crab_TurnRight
    {0.25f, 0.25f, true, 1, 13}, // Crab_IdleRight
    {0.25f, 0.25f, true, 1, 14}, // Crab_WalkBackRight
    {0.25f, 0.25f, true, 1, 15}, // Crab_IdleLeft
    {0.0f, 0.0f, false, 0, 16}, // Crab_Turn
    {0.0f, 0.0f, false, 0, 16}, // Lobster_False
    {1.0f, 1.0f, true, 2, 16}, // Lobster_Idle
    {0.125f, 0.125f, true, 1, 18}, // Lobster_TuckStart
    {0.4167f, 0.4167f, true, 1, 19}, // Lobster_Tuck
    {0.2917f, 0.2917f, true, 2, 20}, // Lobster_WarningStart
    {0.25f, 0.25f, true, 1, 22}, // Lobster_WarningLoop
    {0.375f, 0.375f, true, 2, 23}, // Lobster_Attack
    {1.25f, 1.25f, true, 2, 25}, // Lobster_AttackTransIdle
    {0.375f, 0.375f, true, 1, 27}, // Lobster_Emerge
    {0.0f, 0.0f, false, 0, 28}, // LobsterSplash_False
    {0.125f, 0.125f, true, 1, 28}, // LobsterSplash_SplashWarning
    {0.4583f, 0.4583f, true, 2, 29}, // LobsterSplash_SplashEmerge
    {1.0833f, 1.0833f, true, 1, 31}, // Buoy_animplatforminglevelbuoy
    {0.25f, 0.25f, true, 3, 32}, // Octopus_Idle
    {0.4583f, 0.4583f, true, 3, 35}, // Octopus_Shoot
    {0.3333f, 0.3333f, true, 2, 38}, // OctopusGems_ShineA1
    {0.25f, 0.25f, true, 2, 40}, // OctopusGems_ShineB1
    {0.25f, 0.25f, true, 2, 42}, // OctopusGems_ShineB2
    {0.3333f, 0.3333f, true, 2, 44}, // OctopusGems_ShineA2
    {0.0f, 0.0f, false, 0, 46}, // OctopusTentacles_TentaclesOff
    {0.8f, 0.8f, true, 2, 46}, // OctopusTentacles_TentaclesFast
    {1.0f, 1.0f, true, 2, 48}, // OctopusTentacles_TentaclesIdle
    {0.0f, 0.0f, false, 0, 50}, // OctopusSplash_SplashOff
    {0.8083f, 0.8083f, true, 3, 50}, // OctopusSplash_Splash
    {0.0f, 0.0f, false, 0, 53}, // OctopusSquish_False
    {0.25f, 0.25f, true, 1, 53}, // OctopusSquish_SquishStart
    {0.2083f, 0.2083f, true, 1, 54}, // OctopusSquish_SquishEnd
    {0.0417f, 0.0417f, true, 1, 55}, // OctopusSquish_Squish
    {0.0f, 0.0f, false, 0, 56}, // OctopusWince_WinceOff
    {0.125f, 0.125f, true, 1, 56}, // OctopusWince_TuckWince
    {0.1667f, 0.1667f, true, 1, 57}, // OctopusWince_IdleWince
    {0.125f, 0.125f, true, 1, 58}, // OctopusWince_TuckWinceEnd
    {0.0f, 0.0f, false, 0, 59}, // Clam_False
    {0.625f, 0.625f, true, 1, 59}, // Clam_Slow
    {0.375f, 0.375f, true, 1, 60}, // Clam_Shoot
    {0.3333f, 0.3333f, true, 1, 61}, // Clam_Fast
    {0.5f, 0.5f, true, 1, 62}, // Clam_Slow2
    {0.5417f, 0.5417f, true, 1, 63}, // TentacleA_animplatformingleveltentacleplatforma
    {0.5f, 0.5f, true, 1, 64}, // TentacleA_animplatformingleveltentacleplatformb
    {0.5f, 0.5f, true, 1, 65}, // TentacleB_animplatformingleveltentacleplatformb
    {0.4167f, 0.4167f, true, 1, 66}, // TentacleC_animplatformingleveltentacleplatformc
    {0.25f, 0.25f, true, 1, 67}, // IcebergA_animplatformingleveliceberg1
    {0.25f, 0.25f, true, 1, 68}, // IcebergB_animplatformingleveliceberg2
    {0.25f, 0.25f, true, 1, 69}, // IcebergC_animplatformingleveliceberg3
    {0.6667f, 0.6667f, true, 1, 70}, // Coin_animlevelcoinidle
    {0.7083f, 0.6667f, true, 1, 71}, // Coin_animlevelcoindeath
    {0.7083f, 0.7083f, false, 1, 72}, // Coin_animlevelcoindeathreverse
    {0.0f, 0.0f, false, 0, 73}, // Fish_Pick
    {0.4583f, 0.4583f, true, 1, 73}, // Fish_IdleA2
    {0.4167f, 0.4167f, true, 1, 74}, // Fish_IdleB1
    {0.4583f, 0.4583f, true, 1, 75}, // Fish_IdleB2
    {0.4583f, 0.4583f, true, 1, 76}, // Fish_IdleC1
    {0.4583f, 0.4583f, true, 1, 77}, // Fish_IdleC2
    {0.4167f, 0.4167f, true, 1, 78}, // Fish_IdleD1
    {0.4583f, 0.4583f, true, 1, 79}, // Fish_IdleD2
    {0.4583f, 0.4583f, true, 1, 80}, // Fish_IdleA1
    {0.0f, 0.0f, false, 0, 81}, // Krill_Pick
    {0.375f, 0.375f, true, 4, 81}, // Krill_Fast
    {0.5f, 0.5f, true, 4, 85}, // Krill_Slow
    {0.7083f, 0.7083f, true, 4, 89}, // Starfish_animplatformingstarfishidle
    {0.625f, 0.5833f, true, 1, 93}, // StarPop_animplatformingstarfishexplode
    {0.3333f, 0.3333f, true, 4, 94}, // BubbleBlue_Bubbles
    {0.125f, 0.0833f, true, 3, 98}, // BubbleBlue_Pop
    {0.3333f, 0.3333f, true, 4, 101}, // BubblePink_Bubbles
    {0.125f, 0.0833f, true, 4, 105}, // BubblePink_Pop
    {0.0833f, 0.0833f, false, 1, 109}, // BarnacleShot_animplatformingbarnacleshotintro
    {0.375f, 0.375f, true, 1, 110}, // BarnacleShot_animplatformingbarnacleshotidle
    {1.0f, 1.0f, true, 0, 111}, // BarnacleShotRotate_animplatformingbarnacleshotrotate
    {0.6667f, 0.6667f, true, 1, 111}, // ClamShot_animplatformingclamprojectilestart
    {0.6667f, 0.6667f, true, 1, 112}, // ClamShot_animplatformingclamprojectile
    {0.0417f, 0.0417f, false, 1, 113}, // LobsterShot_Launch
    {0.2083f, 0.2083f, true, 1, 114}, // LobsterShot_Idle
    {1.3333f, 1.2917f, false, 6, 115}, // Megasplash_animlevelflyingmermaidmegasplashlarge
    {0.25f, 0.25f, true, 1, 121}, // OctopusShot_animplatformingleveloctopuscannonball
    {0.7083f, 0.6667f, true, 2, 122}, // OctopusPuff_animplatformingleveloctopuscannonballpuff
    {0.75f, 0.7083f, false, 1, 124}, // SmallBang_A
    {0.875f, 0.8333f, false, 1, 125}, // SmallBang_B
    {0.8333f, 0.7917f, false, 1, 126}, // SmallBang_C
    {0.7917f, 0.4583f, false, 1, 127}, // SmallZap_A
    {0.9167f, 0.625f, false, 1, 128}, // SmallStars_A
    {0.875f, 0.5833f, false, 1, 129}, // SmallStars_B
    {1.0833f, 0.8333f, false, 1, 130}, // BigBang_A
    {0.875f, 0.5833f, false, 1, 131}, // BigBang_B
    {1.2083f, 0.9583f, false, 1, 132}, // BigBang_C
    {0.8333f, 0.4583f, false, 1, 133}, // BigZap_A
    {0.9583f, 0.625f, false, 1, 134}, // BigStars_A
    {0.9583f, 0.5833f, false, 1, 135}, // BigStars_B
    {0.4583f, 0.4583f, true, 1, 136}, // BossBang_A
    {0.375f, 0.375f, true, 1, 137}, // RockPieceA_animplatforminglevelicebergpiecea
    {0.375f, 0.375f, true, 1, 138}, // RockPieceB_animplatforminglevelicebergpieceb
    {0.375f, 0.375f, true, 1, 139}, // RockPieceC_animplatforminglevelicebergpiecec
    {0.375f, 0.375f, true, 1, 140}, // RockPieceD_animplatforminglevelicebergpieced
    {0.375f, 0.375f, true, 1, 141}, // RockPieceE_animplatforminglevelicebergpiecee
};
static constexpr Track tracks[] = {
    {0, 17, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {17, 13, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {30, 14, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // UrchinA
    {44, 14, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // UrchinB
    {58, 6, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // UrchinA
    {64, 6, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // UrchinB
    {70, 5, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // UrchinA
    {75, 5, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // UrchinB
    {80, 8, 3, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {88, 8, 0, 1, 373.0f, 257.0f, 1.0f, 1.0f}, // SmashRight
    {96, 6, 3, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {102, 8, 3, 2, 0.0f, 0.0f, -1.0f, 1.0f}, // (raiz)
    {110, 8, 0, 1, -265.0f, 251.0f, 1.0f, 1.0f}, // SmashLeft
    {118, 6, 3, 2, 0.0f, 0.0f, -1.0f, 1.0f}, // (raiz)
    {124, 6, 3, 2, 0.0f, 0.0f, -1.0f, 1.0f}, // (raiz)
    {130, 6, 3, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {136, 24, -100, 7, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {160, 24, 50, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // TopLayer
    {184, 3, -100, 7, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {187, 9, -100, 7, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {196, 7, -100, 7, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {203, 7, 50, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // TopLayer
    {210, 3, -100, 7, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {213, 8, -100, 7, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {221, 8, 50, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // TopLayer
    {229, 29, -100, 7, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {258, 21, 50, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // TopLayer
    {279, 9, -100, 7, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {288, 3, 50, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // TopLayer
    {291, 11, 49, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // BottomLayer
    {302, 11, 50, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // TopLayer
    {313, 25, 10, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {338, 3, 50, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // BottomLayer
    {341, 3, 53, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemBlue
    {344, 3, 55, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemPink
    {347, 1, 50, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // BottomLayer
    {348, 11, 53, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemBlue
    {359, 11, 55, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemPink
    {370, 4, 54, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemBlue/ShineBlue
    {374, 4, 56, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemPink/ShinePink
    {378, 3, 54, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemBlue/ShineBlue
    {381, 3, 56, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemPink/ShinePink
    {384, 3, 54, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemBlue/ShineBlue
    {387, 3, 56, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemPink/ShinePink
    {390, 4, 54, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemBlue/ShineBlue
    {394, 4, 56, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // GemPink/ShinePink
    {398, 24, -2, 0, 262.0f, 0.0f, 1.0f, 1.0f}, // TentacleBack
    {422, 24, 200, 3, -272.0f, 0.0f, 1.0f, 1.0f}, // TentacleFront
    {446, 24, -2, 0, 262.0f, 0.0f, 1.0f, 1.0f}, // TentacleBack
    {470, 24, 200, 3, -272.0f, 0.0f, 1.0f, 1.0f}, // TentacleFront
    {494, 11, -3, 1, 322.0f, -167.0f, 1.0f, 1.0f}, // TentacleBack/SplashB1
    {505, 14, 1, 1, 322.0f, -167.0f, 1.0f, 1.0f}, // TentacleBack/SplashB2
    {519, 12, 300, 3, -235.0f, -177.0f, 1.0f, 1.0f}, // TentacleFront/SplashF1
    {531, 5, 100, 3, 0.0f, 0.0f, 1.0f, 1.0f}, // HeadSquish
    {536, 5, 100, 3, 0.0f, 0.0f, 1.0f, 1.0f}, // HeadSquish
    {541, 1, 100, 3, 0.0f, 0.0f, 1.0f, 1.0f}, // HeadSquish
    {542, 3, 50, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {545, 4, 50, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {549, 2, 50, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {551, 14, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {565, 9, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {574, 8, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {582, 11, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {593, 13, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {606, 11, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {617, 11, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {628, 9, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {637, 3, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {640, 3, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {643, 3, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {646, 16, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {662, 17, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {679, 17, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {696, 11, 20, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {707, 10, 20, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {717, 11, 20, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {728, 11, 20, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {739, 11, 20, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {750, 10, 20, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {760, 11, 20, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {771, 11, 20, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {782, 9, 102, 3, 0.0f, 0.0f, 1.0f, 1.0f}, // ShrimpA
    {791, 9, 103, 3, 0.0f, 0.0f, 1.0f, 1.0f}, // ShrimpB
    {800, 9, 104, 3, 0.0f, 0.0f, 1.0f, 1.0f}, // ShrimpC
    {809, 9, 105, 3, 0.0f, 0.0f, 1.0f, 1.0f}, // ShrimpD
    {818, 12, 102, 3, 0.0f, 0.0f, 1.0f, 1.0f}, // ShrimpA
    {830, 12, 103, 3, 0.0f, 0.0f, 1.0f, 1.0f}, // ShrimpB
    {842, 12, 104, 3, 0.0f, 0.0f, 1.0f, 1.0f}, // ShrimpC
    {854, 12, 105, 3, 0.0f, 0.0f, 1.0f, 1.0f}, // ShrimpD
    {866, 13, 30, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // StarfishA
    {879, 12, 30, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // StarfishB
    {891, 13, 30, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // StarfishC
    {904, 13, 30, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // StarfishD
    {917, 15, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {932, 8, 25, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesA
    {940, 8, 25, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesB
    {948, 8, 25, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesC
    {956, 8, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesD
    {964, 3, 25, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesA
    {967, 3, 25, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesB
    {970, 3, 25, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesC
    {973, 8, 25, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesA
    {981, 8, 25, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesB
    {989, 8, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesC
    {997, 8, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesD
    {1005, 3, 25, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesA
    {1008, 3, 25, 2, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesB
    {1011, 3, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesC
    {1014, 3, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // Starfish_BubblesD
    {1017, 2, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f}, // Sprite
    {1019, 9, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f}, // Sprite
    {1028, 16, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1044, 16, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1060, 1, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1061, 5, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1066, 21, -34, 8, 0.0f, 0.0f, 1.0f, 1.0f}, // MegasplashBottom1
    {1087, 19, -34, 8, 0.0f, 0.0f, 1.0f, 1.0f}, // MegasplashBottom2
    {1106, 17, -34, 8, 0.0f, 0.0f, 1.0f, 1.0f}, // MegasplashBottom3
    {1123, 31, 50, 8, 0.0f, 0.0f, 1.0f, 1.0f}, // MegasplashTop1
    {1154, 22, 40, 8, 0.0f, 0.0f, 1.0f, 1.0f}, // MegasplashTop2
    {1176, 21, 40, 8, 0.0f, 0.0f, 1.0f, 1.0f}, // MegasplashTop3
    {1197, 6, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1203, 5, 0, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1208, 17, 0, 4, 0.0f, 0.0f, 1.0f, 1.0f}, // Bottom
    {1225, 18, 0, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1243, 20, 0, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1263, 19, 0, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1282, 11, 1, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1293, 15, 2, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1308, 14, 2, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1322, 20, 0, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1342, 14, 0, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1356, 23, 0, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1379, 11, 1, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1390, 15, 2, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1405, 14, 2, 6, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1419, 11, 0, 8, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1430, 9, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1439, 9, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1448, 9, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1457, 9, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
    {1466, 9, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f}, // (raiz)
};
static constexpr Key keys[] = {
    {0.0f, 538},
    {0.0833f, 539},
    {0.1667f, 540},
    {0.2083f, 541},
    {0.25f, 542},
    {0.2917f, 543},
    {0.375f, 542},
    {0.4167f, 541},
    {0.4583f, 540},
    {0.5f, 539},
    {0.5417f, 538},
    {0.6667f, 539},
    {0.7083f, 540},
    {0.75f, 541},
    {0.7917f, 542},
    {0.8333f, 543},
    {0.9167f, 538},
    {0.0f, 544},
    {0.0417f, 545},
    {0.0833f, 546},
    {0.125f, 547},
    {0.1667f, 548},
    {0.3333f, 549},
    {0.375f, 550},
    {0.625f, 551},
    {0.6667f, 549},
    {0.7083f, 548},
    {0.7917f, 547},
    {0.8333f, 546},
    {0.875f, 545},
    {0.0f, 552},
    {0.0417f, 553},
    {0.0833f, 554},
    {0.125f, 555},
    {0.2083f, 556},
    {0.25f, 557},
    {0.2917f, 558},
    {0.3333f, 552},
    {0.375f, 553},
    {0.4167f, 554},
    {0.4583f, 555},
    {0.5f, 556},
    {0.5417f, 557},
    {0.5833f, 558},
    {0.0f, 559},
    {0.0417f, 560},
    {0.0833f, 561},
    {0.125f, 562},
    {0.2083f, 563},
    {0.25f, 564},
    {0.2917f, 565},
    {0.3333f, 559},
    {0.375f, 560},
    {0.4167f, 561},
    {0.4583f, 562},
    {0.5f, 563},
    {0.5417f, 564},
    {0.5833f, 565},
    {0.0f, 566},
    {0.0417f, 567},
    {0.0833f, 568},
    {0.125f, 569},
    {0.1667f, 570},
    {0.2083f, 571},
    {0.0f, 572},
    {0.0417f, 573},
    {0.0833f, 574},
    {0.125f, 575},
    {0.1667f, 576},
    {0.2083f, 577},
    {0.0f, 570},
    {0.0417f, 569},
    {0.0833f, 568},
    {0.125f, 567},
    {0.1667f, 566},
    {0.0f, 576},
    {0.0417f, 575},
    {0.0833f, 574},
    {0.125f, 573},
    {0.1667f, 572},
    {0.0f, 578},
    {0.0417f, 579},
    {0.0833f, 580},
    {0.125f, 581},
    {0.2083f, 582},
    {0.25f, 583},
    {0.2917f, 584},
    {0.3333f, 585},
    {0.0f, 586},
    {0.0417f, 587},
    {0.0833f, 588},
    {0.125f, 589},
    {0.1667f, 590},
    {0.2083f, 591},
    {0.25f, 592},
    {0.2917f, -1},
    {0.0f, 593},
    {0.0417f, 594},
    {0.0833f, 595},
    {0.125f, 596},
    {0.1667f, 597},
    {0.2083f, 598},
    {0.0f, 578},
    {0.0417f, 579},
    {0.0833f, 580},
    {0.125f, 581},
    {0.2083f, 582},
    {0.25f, 583},
    {0.2917f, 584},
    {0.3333f, 585},
    {0.0f, 586},
    {0.0417f, 587},
    {0.0833f, 588},
    {0.125f, 589},
    {0.1667f, 590},
    {0.2083f, 591},
    {0.25f, 592},
    {0.2917f, -1},
    {0.0f, 599},
    {0.0417f, 600},
    {0.0833f, 601},
    {0.125f, 602},
    {0.1667f, 603},
    {0.2083f, 604},
    {0.0f, 593},
    {0.0417f, 594},
    {0.0833f, 595},
    {0.125f, 596},
    {0.1667f, 597},
    {0.2083f, 598},
    {0.0f, 599},
    {0.0417f, 600},
    {0.0833f, 601},
    {0.125f, 602},
    {0.1667f, 603},
    {0.2083f, 604},
    {0.0f, 605},
    {0.0417f, 606},
    {0.0833f, 607},
    {0.125f, 608},
    {0.1667f, 609},
    {0.2083f, 610},
    {0.25f, 611},
    {0.2917f, 612},
    {0.3333f, 613},
    {0.375f, 614},
    {0.4167f, 615},
    {0.4583f, 616},
    {0.5f, 617},
    {0.5417f, 618},
    {0.5833f, 619},
    {0.625f, 620},
    {0.6667f, 621},
    {0.7083f, 622},
    {0.75f, 623},
    {0.7917f, 624},
    {0.8333f, 625},
    {0.875f, 626},
    {0.9167f, 627},
    {0.9583f, 628},
    {0.0f, 629},
    {0.0417f, 630},
    {0.0833f, 631},
    {0.125f, 632},
    {0.1667f, 633},
    {0.2083f, 634},
    {0.25f, 635},
    {0.2917f, 636},
    {0.3333f, 637},
    {0.375f, 638},
    {0.4167f, 639},
    {0.4583f, 640},
    {0.5f, 641},
    {0.5417f, 642},
    {0.5833f, 643},
    {0.625f, 644},
    {0.6667f, 645},
    {0.7083f, 646},
    {0.75f, 647},
    {0.7917f, 648},
    {0.8333f, 649},
    {0.875f, 650},
    {0.9167f, 651},
    {0.9583f, 652},
    {0.0f, 653},
    {0.0417f, 654},
    {0.0833f, 655},
    {0.0f, 656},
    {0.0417f, 657},
    {0.0833f, 658},
    {0.125f, 659},
    {0.1667f, 660},
    {0.25f, 659},
    {0.2917f, 658},
    {0.3333f, 657},
    {0.375f, 656},
    {0.0f, 661},
    {0.0417f, 662},
    {0.0833f, 663},
    {0.125f, 664},
    {0.1667f, 665},
    {0.2083f, 666},
    {0.25f, 667},
    {0.0f, 668},
    {0.0417f, 669},
    {0.0833f, 670},
    {0.125f, 671},
    {0.1667f, 672},
    {0.2083f, 673},
    {0.25f, 674},
    {0.0f, 675},
    {0.0833f, 676},
    {0.1667f, 677},
    {0.0f, 678},
    {0.0417f, 679},
    {0.0833f, 680},
    {0.125f, 681},
    {0.1667f, 682},
    {0.2083f, 683},
    {0.25f, 684},
    {0.2917f, 685},
    {0.0f, -1},
    {0.0833f, 686},
    {0.125f, 687},
    {0.1667f, 688},
    {0.2083f, 689},
    {0.25f, 690},
    {0.2917f, 691},
    {0.3333f, -1},
    {0.0f, 692},
    {0.0417f, 693},
    {0.0833f, 694},
    {0.1667f, 695},
    {0.2083f, 696},
    {0.25f, 697},
    {0.2917f, 698},
    {0.3333f, 699},
    {0.375f, 700},
    {0.4167f, 701},
    {0.4583f, 702},
    {0.5f, 703},
    {0.5417f, 704},
    {0.5833f, 705},
    {0.625f, 706},
    {0.6667f, 615},
    {0.7083f, 616},
    {0.75f, 617},
    {0.7917f, 618},
    {0.8333f, 619},
    {0.875f, 620},
    {0.9167f, 621},
    {0.9583f, 622},
    {1.0f, 623},
    {1.0417f, 624},
    {1.0833f, 625},
    {1.125f, 626},
    {1.1667f, 627},
    {1.2083f, 628},
    {0.0f, -1},
    {0.4167f, 707},
    {0.4583f, 708},
    {0.5f, 709},
    {0.5417f, 710},
    {0.5833f, 711},
    {0.625f, 712},
    {0.6667f, 639},
    {0.7083f, 640},
    {0.75f, 641},
    {0.7917f, 642},
    {0.8333f, 643},
    {0.875f, 644},
    {0.9167f, 645},
    {0.9583f, 646},
    {1.0f, 647},
    {1.0417f, 648},
    {1.0833f, 649},
    {1.125f, 650},
    {1.1667f, 651},
    {1.2083f, 652},
    {0.0f, 713},
    {0.0417f, 714},
    {0.0833f, 715},
    {0.125f, 716},
    {0.1667f, 717},
    {0.2083f, 718},
    {0.25f, 719},
    {0.2917f, 720},
    {0.3333f, 721},
    {0.0f, 722},
    {0.0417f, 723},
    {0.0833f, 724},
    {0.0f, 725},
    {0.0417f, 726},
    {0.0833f, 727},
    {0.125f, 728},
    {0.1667f, 729},
    {0.2083f, 730},
    {0.25f, 731},
    {0.2917f, 732},
    {0.3333f, 733},
    {0.375f, 734},
    {0.4167f, 735},
    {0.0f, 736},
    {0.0417f, 737},
    {0.0833f, 738},
    {0.125f, 739},
    {0.1667f, 740},
    {0.2083f, 741},
    {0.25f, 742},
    {0.2917f, 743},
    {0.3333f, 744},
    {0.375f, 745},
    {0.4167f, 746},
    {0.0f, 747},
    {0.0417f, 748},
    {0.0833f, 749},
    {0.125f, 750},
    {0.1667f, 751},
    {0.2083f, 752},
    {0.25f, 753},
    {0.2917f, 754},
    {0.3333f, 755},
    {0.375f, 756},
    {0.4167f, 757},
    {0.4583f, 758},
    {0.5f, 759},
    {0.5833f, 758},
    {0.625f, 757},
    {0.6667f, 756},
    {0.7083f, 755},
    {0.75f, 754},
    {0.7917f, 753},
    {0.8333f, 752},
    {0.875f, 751},
    {0.9167f, 750},
    {0.9583f, 749},
    {1.0f, 748},
    {1.0417f, 747},
    {0.0f, 760},
    {0.0833f, 761},
    {0.1667f, 762},
    {0.0f, 763},
    {0.0833f, 764},
    {0.1667f, 765},
    {0.0f, 766},
    {0.0833f, 767},
    {0.1667f, 768},
    {0.0f, -1},
    {0.0f, 769},
    {0.0417f, 770},
    {0.0833f, 771},
    {0.125f, 772},
    {0.1667f, 773},
    {0.2083f, 774},
    {0.25f, 775},
    {0.2917f, 776},
    {0.3333f, 777},
    {0.375f, 778},
    {0.4167f, 779},
    {0.0f, 780},
    {0.0417f, 781},
    {0.0833f, 782},
    {0.125f, 783},
    {0.1667f, 784},
    {0.2083f, 785},
    {0.25f, 786},
    {0.2917f, 787},
    {0.3333f, 788},
    {0.375f, 789},
    {0.4167f, 790},
    {0.0f, 791},
    {0.0833f, 792},
    {0.1667f, 793},
    {0.25f, 794},
    {0.0f, 795},
    {0.0833f, 796},
    {0.1667f, 797},
    {0.25f, 798},
    {0.0f, 799},
    {0.0833f, 800},
    {0.1667f, 801},
    {0.0f, 802},
    {0.0833f, 803},
    {0.1667f, 804},
    {0.0f, 801},
    {0.0833f, 800},
    {0.1667f, 799},
    {0.0f, 804},
    {0.0833f, 803},
    {0.1667f, 802},
    {0.0f, 791},
    {0.0833f, 794},
    {0.1667f, 793},
    {0.25f, 792},
    {0.0f, 795},
    {0.0833f, 798},
    {0.1667f, 797},
    {0.25f, 796},
    {0.0f, 805},
    {0.0333f, 806},
    {0.0667f, 807},
    {0.1f, 808},
    {0.1333f, 809},
    {0.1667f, 810},
    {0.2f, 811},
    {0.2333f, 812},
    {0.2667f, 813},
    {0.3f, 814},
    {0.3333f, 815},
    {0.3667f, 816},
    {0.4f, 817},
    {0.4333f, 818},
    {0.4667f, 819},
    {0.5f, 820},
    {0.5333f, 821},
    {0.5667f, 822},
    {0.6f, 823},
    {0.6333f, 824},
    {0.6667f, 825},
    {0.7f, 826},
    {0.7333f, 827},
    {0.7667f, 828},
    {0.0f, 829},
    {0.0333f, 830},
    {0.0667f, 831},
    {0.1f, 832},
    {0.1333f, 833},
    {0.1667f, 834},
    {0.2f, 835},
    {0.2333f, 836},
    {0.2667f, 837},
    {0.3f, 838},
    {0.3333f, 839},
    {0.3667f, 840},
    {0.4f, 841},
    {0.4333f, 842},
    {0.4667f, 843},
    {0.5f, 844},
    {0.5333f, 845},
    {0.5667f, 846},
    {0.6f, 847},
    {0.6333f, 848},
    {0.6667f, 849},
    {0.7f, 850},
    {0.7333f, 851},
    {0.7667f, 852},
    {0.0f, 805},
    {0.0417f, 806},
    {0.0833f, 807},
    {0.125f, 808},
    {0.1667f, 809},
    {0.2083f, 810},
    {0.25f, 811},
    {0.2917f, 812},
    {0.3333f, 813},
    {0.375f, 814},
    {0.4167f, 815},
    {0.4583f, 816},
    {0.5f, 817},
    {0.5417f, 818},
    {0.5833f, 819},
    {0.625f, 820},
    {0.6667f, 821},
    {0.7083f, 822},
    {0.75f, 823},
    {0.7917f, 824},
    {0.8333f, 825},
    {0.875f, 826},
    {0.9167f, 827},
    {0.9583f, 828},
    {0.0f, 829},
    {0.0417f, 830},
    {0.0833f, 831},
    {0.125f, 832},
    {0.1667f, 833},
    {0.2083f, 834},
    {0.25f, 835},
    {0.2917f, 836},
    {0.3333f, 837},
    {0.375f, 838},
    {0.4167f, 839},
    {0.4583f, 840},
    {0.5f, 841},
    {0.5417f, 842},
    {0.5833f, 843},
    {0.625f, 844},
    {0.6667f, 845},
    {0.7083f, 846},
    {0.75f, 847},
    {0.7917f, 848},
    {0.8333f, 849},
    {0.875f, 850},
    {0.9167f, 851},
    {0.9583f, 852},
    {0.0f, -1},
    {0.2667f, 853},
    {0.3f, 854},
    {0.3333f, 855},
    {0.3667f, 856},
    {0.4333f, 857},
    {0.4667f, 858},
    {0.5f, 859},
    {0.5333f, 860},
    {0.6f, 861},
    {0.6333f, -1},
    {0.0f, 862},
    {0.0333f, 863},
    {0.1f, 864},
    {0.1333f, 865},
    {0.1667f, 866},
    {0.2f, 867},
    {0.2667f, 868},
    {0.3f, 869},
    {0.3333f, 870},
    {0.3667f, 871},
    {0.4333f, 872},
    {0.4667f, 873},
    {0.5f, 874},
    {0.5333f, -1},
    {0.0f, 875},
    {0.0333f, 876},
    {0.1f, -1},
    {0.4333f, 877},
    {0.4667f, 878},
    {0.5f, 879},
    {0.5333f, 880},
    {0.6f, 881},
    {0.6333f, 882},
    {0.6667f, 883},
    {0.7f, 884},
    {0.7667f, 885},
    {0.0f, 886},
    {0.0417f, 887},
    {0.125f, 888},
    {0.1667f, 889},
    {0.2083f, 890},
    {0.0f, 890},
    {0.0417f, 889},
    {0.0833f, 888},
    {0.125f, 887},
    {0.1667f, 886},
    {0.0f, 890},
    {0.0f, 891},
    {0.0417f, 892},
    {0.0833f, 893},
    {0.0f, 894},
    {0.0417f, 895},
    {0.0833f, 896},
    {0.125f, 895},
    {0.0f, 892},
    {0.0833f, 897},
    {0.0f, 898},
    {0.0417f, 899},
    {0.0833f, 900},
    {0.125f, 901},
    {0.1667f, 902},
    {0.2083f, 903},
    {0.25f, 904},
    {0.2917f, 905},
    {0.375f, 906},
    {0.4167f, 907},
    {0.4583f, 908},
    {0.5f, 909},
    {0.5417f, 910},
    {0.5833f, 911},
    {0.0f, 912},
    {0.0417f, 913},
    {0.0833f, 914},
    {0.125f, 915},
    {0.1667f, 916},
    {0.2083f, 917},
    {0.25f, 918},
    {0.2917f, 919},
    {0.3333f, 920},
    {0.0f, 921},
    {0.0417f, 922},
    {0.0833f, 923},
    {0.125f, 924},
    {0.1667f, 925},
    {0.2083f, 926},
    {0.25f, 927},
    {0.2917f, 928},
    {0.0f, 898},
    {0.0417f, 899},
    {0.0833f, 929},
    {0.125f, 930},
    {0.1667f, 900},
    {0.2083f, 901},
    {0.25f, 902},
    {0.2917f, 903},
    {0.3333f, 904},
    {0.375f, 905},
    {0.4167f, 906},
    {0.0f, 931},
    {0.0417f, 932},
    {0.0833f, 933},
    {0.125f, 934},
    {0.1667f, 935},
    {0.2083f, 936},
    {0.25f, 937},
    {0.2917f, 936},
    {0.3333f, 935},
    {0.375f, 934},
    {0.4167f, 933},
    {0.4583f, 932},
    {0.5f, 931},
    {0.0f, 938},
    {0.0417f, 939},
    {0.0833f, 940},
    {0.125f, 941},
    {0.1667f, 942},
    {0.2083f, 943},
    {0.2917f, 942},
    {0.3333f, 941},
    {0.375f, 940},
    {0.4167f, 939},
    {0.4583f, 938},
    {0.0f, 938},
    {0.0417f, 939},
    {0.0833f, 940},
    {0.125f, 941},
    {0.1667f, 942},
    {0.2083f, 943},
    {0.2917f, 942},
    {0.3333f, 941},
    {0.375f, 940},
    {0.4167f, 939},
    {0.4583f, 938},
    {0.0f, 944},
    {0.0417f, 945},
    {0.0833f, 946},
    {0.125f, 947},
    {0.1667f, 948},
    {0.25f, 947},
    {0.2917f, 946},
    {0.3333f, 945},
    {0.375f, 944},
    {0.0f, 949},
    {0.0833f, 950},
    {0.1667f, 951},
    {0.0f, 952},
    {0.0833f, 953},
    {0.1667f, 954},
    {0.0f, 955},
    {0.0833f, 956},
    {0.1667f, 957},
    {0.0f, 958},
    {0.0417f, 959},
    {0.0833f, 960},
    {0.125f, 961},
    {0.1667f, 962},
    {0.2083f, 963},
    {0.25f, 964},
    {0.2917f, 965},
    {0.3333f, 966},
    {0.375f, 967},
    {0.4167f, 968},
    {0.4583f, 969},
    {0.5f, 970},
    {0.5417f, 971},
    {0.5833f, 972},
    {0.625f, 973},
    {0.0f, 974},
    {0.0417f, 975},
    {0.0833f, 976},
    {0.125f, 977},
    {0.1667f, 978},
    {0.2083f, 979},
    {0.25f, 980},
    {0.2917f, 981},
    {0.3333f, 982},
    {0.375f, 983},
    {0.4167f, 984},
    {0.4583f, 985},
    {0.5f, 986},
    {0.5417f, 987},
    {0.5833f, 988},
    {0.625f, 989},
    {0.6667f, 990},
    {0.0f, 990},
    {0.0417f, 989},
    {0.0833f, 988},
    {0.125f, 987},
    {0.1667f, 986},
    {0.2083f, 985},
    {0.25f, 984},
    {0.2917f, 983},
    {0.3333f, 982},
    {0.375f, 981},
    {0.4167f, 980},
    {0.4583f, 979},
    {0.5f, 978},
    {0.5417f, 977},
    {0.5833f, 976},
    {0.625f, 975},
    {0.6667f, 974},
    {0.0f, 991},
    {0.0417f, 992},
    {0.0833f, 993},
    {0.125f, 994},
    {0.1667f, 995},
    {0.2083f, 996},
    {0.25f, 997},
    {0.2917f, 998},
    {0.3333f, 999},
    {0.375f, 1000},
    {0.4167f, 991},
    {0.0f, 1001},
    {0.0417f, 1002},
    {0.0833f, 1003},
    {0.125f, 1004},
    {0.1667f, 1005},
    {0.2083f, 1006},
    {0.25f, 1007},
    {0.2917f, 1008},
    {0.3333f, 1009},
    {0.375f, 1010},
    {0.0f, 1011},
    {0.0417f, 1012},
    {0.0833f, 1013},
    {0.125f, 1014},
    {0.1667f, 1015},
    {0.2083f, 1016},
    {0.25f, 1017},
    {0.2917f, 1018},
    {0.3333f, 1019},
    {0.375f, 1020},
    {0.4167f, 1011},
    {0.0f, 1021},
    {0.0417f, 1022},
    {0.0833f, 1023},
    {0.125f, 1024},
    {0.1667f, 1025},
    {0.2083f, 1026},
    {0.25f, 1027},
    {0.2917f, 1028},
    {0.3333f, 1029},
    {0.375f, 1030},
    {0.4167f, 1021},
    {0.0f, 1031},
    {0.0417f, 1032},
    {0.0833f, 1033},
    {0.125f, 1034},
    {0.1667f, 1035},
    {0.2083f, 1036},
    {0.25f, 1037},
    {0.2917f, 1038},
    {0.3333f, 1039},
    {0.375f, 1040},
    {0.4167f, 1031},
    {0.0f, 1041},
    {0.0417f, 1042},
    {0.0833f, 1043},
    {0.125f, 1044},
    {0.1667f, 1045},
    {0.2083f, 1046},
    {0.25f, 1047},
    {0.2917f, 1048},
    {0.3333f, 1049},
    {0.375f, 1050},
    {0.0f, 1051},
    {0.0417f, 1052},
    {0.0833f, 1053},
    {0.125f, 1054},
    {0.1667f, 1055},
    {0.2083f, 1056},
    {0.25f, 1057},
    {0.2917f, 1058},
    {0.3333f, 1059},
    {0.375f, 1060},
    {0.4167f, 1051},
    {0.0f, 1061},
    {0.0417f, 1062},
    {0.0833f, 1063},
    {0.125f, 1064},
    {0.1667f, 1065},
    {0.2083f, 1066},
    {0.25f, 1067},
    {0.2917f, 1068},
    {0.3333f, 1069},
    {0.375f, 1070},
    {0.4167f, 1061},
    {0.0f, 1071},
    {0.0417f, 1072},
    {0.0833f, 1073},
    {0.125f, 1074},
    {0.1667f, 1075},
    {0.2083f, 1076},
    {0.25f, 1077},
    {0.2917f, 1078},
    {0.3333f, 1079},
    {0.0f, 1080},
    {0.0417f, 1081},
    {0.0833f, 1082},
    {0.125f, 1083},
    {0.1667f, 1084},
    {0.2083f, 1085},
    {0.25f, 1086},
    {0.2917f, 1087},
    {0.3333f, 1088},
    {0.0f, 1089},
    {0.0417f, 1090},
    {0.0833f, 1091},
    {0.125f, 1092},
    {0.1667f, 1093},
    {0.2083f, 1094},
    {0.25f, 1095},
    {0.2917f, 1096},
    {0.3333f, 1097},
    {0.0f, 1098},
    {0.0417f, 1099},
    {0.0833f, 1100},
    {0.125f, 1101},
    {0.1667f, 1102},
    {0.2083f, 1103},
    {0.25f, 1104},
    {0.2917f, 1105},
    {0.3333f, 1106},
    {0.0f, 1107},
    {0.0417f, 1108},
    {0.0833f, 1109},
    {0.125f, 1110},
    {0.1667f, 1111},
    {0.2083f, 1112},
    {0.25f, 1113},
    {0.2917f, 1114},
    {0.3333f, 1115},
    {0.375f, 1116},
    {0.4167f, 1117},
    {0.4583f, 1118},
    {0.0f, 1119},
    {0.0417f, 1120},
    {0.0833f, 1121},
    {0.125f, 1122},
    {0.1667f, 1123},
    {0.2083f, 1124},
    {0.25f, 1125},
    {0.2917f, 1126},
    {0.3333f, 1127},
    {0.375f, 1128},
    {0.4167f, 1129},
    {0.4583f, 1130},
    {0.0f, 1131},
    {0.0417f, 1132},
    {0.0833f, 1133},
    {0.125f, 1134},
    {0.1667f, 1135},
    {0.2083f, 1136},
    {0.25f, 1137},
    {0.2917f, 1138},
    {0.3333f, 1139},
    {0.375f, 1140},
    {0.4167f, 1141},
    {0.4583f, 1142},
    {0.0f, 1143},
    {0.0417f, 1144},
    {0.0833f, 1145},
    {0.125f, 1146},
    {0.1667f, 1147},
    {0.2083f, 1148},
    {0.25f, 1149},
    {0.2917f, 1150},
    {0.3333f, 1151},
    {0.375f, 1152},
    {0.4167f, 1153},
    {0.4583f, 1154},
    {0.0f, 1155},
    {0.0417f, 1156},
    {0.0833f, 1157},
    {0.125f, 1158},
    {0.2083f, 1159},
    {0.25f, 1160},
    {0.2917f, 1161},
    {0.4167f, 1160},
    {0.4583f, 1159},
    {0.5f, 1158},
    {0.5833f, 1157},
    {0.625f, 1156},
    {0.6667f, 1155},
    {0.0f, 1162},
    {0.0417f, 1163},
    {0.0833f, 1164},
    {0.125f, 1165},
    {0.2083f, 1166},
    {0.25f, 1167},
    {0.2917f, 1168},
    {0.4167f, 1167},
    {0.4583f, 1166},
    {0.5f, 1165},
    {0.5833f, 1164},
    {0.6667f, 1163},
    {0.0f, 1169},
    {0.0417f, 1170},
    {0.0833f, 1171},
    {0.125f, 1172},
    {0.2083f, 1173},
    {0.25f, 1174},
    {0.2917f, 1175},
    {0.4167f, 1174},
    {0.4583f, 1173},
    {0.5f, 1172},
    {0.5833f, 1171},
    {0.625f, 1170},
    {0.6667f, 1169},
    {0.0f, 1176},
    {0.0417f, 1177},
    {0.0833f, 1178},
    {0.125f, 1179},
    {0.2083f, 1180},
    {0.25f, 1181},
    {0.2917f, 1182},
    {0.4167f, 1181},
    {0.4583f, 1180},
    {0.5f, 1179},
    {0.5833f, 1178},
    {0.625f, 1177},
    {0.6667f, 1176},
    {0.0f, 1183},
    {0.0417f, 1184},
    {0.0833f, 1185},
    {0.125f, 1186},
    {0.1667f, 1187},
    {0.2083f, 1188},
    {0.25f, 1189},
    {0.2917f, 1190},
    {0.3333f, 1191},
    {0.375f, 1192},
    {0.4167f, 1193},
    {0.4583f, 1194},
    {0.5f, 1195},
    {0.5417f, 1196},
    {0.5833f, 1197},
    {0.0f, 1198},
    {0.0417f, 1199},
    {0.0833f, 1200},
    {0.125f, 1201},
    {0.1667f, 1202},
    {0.2083f, 1203},
    {0.25f, 1204},
    {0.2917f, 1205},
    {0.0f, 1206},
    {0.0417f, 1207},
    {0.0833f, 1208},
    {0.125f, 1209},
    {0.1667f, 1210},
    {0.2083f, 1211},
    {0.25f, 1212},
    {0.2917f, 1213},
    {0.0f, 1214},
    {0.0417f, 1215},
    {0.0833f, 1216},
    {0.125f, 1217},
    {0.1667f, 1218},
    {0.2083f, 1219},
    {0.25f, 1220},
    {0.2917f, 1221},
    {0.0f, 1222},
    {0.0417f, 1223},
    {0.0833f, 1224},
    {0.125f, 1225},
    {0.1667f, 1226},
    {0.2083f, 1227},
    {0.25f, 1228},
    {0.2917f, 1229},
    {0.0f, 1230},
    {0.0417f, 1231},
    {0.0833f, 1232},
    {0.0f, 1233},
    {0.0417f, 1234},
    {0.0833f, 1235},
    {0.0f, 1236},
    {0.0417f, 1237},
    {0.0833f, 1238},
    {0.0f, 1239},
    {0.0417f, 1240},
    {0.0833f, 1241},
    {0.125f, 1242},
    {0.1667f, 1243},
    {0.2083f, 1244},
    {0.25f, 1245},
    {0.2917f, 1246},
    {0.0f, 1247},
    {0.0417f, 1248},
    {0.0833f, 1249},
    {0.125f, 1250},
    {0.1667f, 1251},
    {0.2083f, 1252},
    {0.25f, 1253},
    {0.2917f, 1254},
    {0.0f, 1255},
    {0.0417f, 1256},
    {0.0833f, 1257},
    {0.125f, 1258},
    {0.1667f, 1259},
    {0.2083f, 1260},
    {0.25f, 1261},
    {0.2917f, 1262},
    {0.0f, 1263},
    {0.0417f, 1264},
    {0.0833f, 1265},
    {0.125f, 1266},
    {0.1667f, 1267},
    {0.2083f, 1268},
    {0.25f, 1269},
    {0.2917f, 1270},
    {0.0f, 1230},
    {0.0417f, 1231},
    {0.0833f, 1232},
    {0.0f, 1233},
    {0.0417f, 1234},
    {0.0833f, 1235},
    {0.0f, 1236},
    {0.0417f, 1237},
    {0.0833f, 1238},
    {0.0f, 1271},
    {0.0417f, 1272},
    {0.0833f, 1273},
    {0.0f, 1274},
    {0.0417f, 1275},
    {0.0f, 1276},
    {0.0417f, 1277},
    {0.0833f, 1278},
    {0.125f, 1279},
    {0.1667f, 1280},
    {0.2083f, 1279},
    {0.25f, 1278},
    {0.2917f, 1277},
    {0.3333f, 1276},
    {0.0f, 1281},
    {0.0417f, 1282},
    {0.0833f, 1283},
    {0.125f, 1284},
    {0.1667f, 1285},
    {0.2083f, 1286},
    {0.25f, 1287},
    {0.2917f, 1288},
    {0.3333f, 1289},
    {0.375f, 1290},
    {0.4167f, 1291},
    {0.4583f, 1292},
    {0.5f, 1293},
    {0.5417f, 1294},
    {0.5833f, 1295},
    {0.625f, 1296},
    {0.0f, 1281},
    {0.0417f, 1282},
    {0.0833f, 1283},
    {0.125f, 1284},
    {0.1667f, 1285},
    {0.2083f, 1286},
    {0.25f, 1287},
    {0.2917f, 1288},
    {0.3333f, 1289},
    {0.375f, 1290},
    {0.4167f, 1291},
    {0.4583f, 1292},
    {0.5f, 1293},
    {0.5417f, 1294},
    {0.5833f, 1295},
    {0.625f, 1296},
    {0.0f, 1297},
    {0.0f, 1298},
    {0.0417f, 1299},
    {0.0833f, 1300},
    {0.125f, 1301},
    {0.1667f, 1302},
    {0.0f, -1},
    {0.25f, 1303},
    {0.2917f, 1304},
    {0.3333f, 1305},
    {0.375f, 1306},
    {0.4167f, 1307},
    {0.4583f, 1308},
    {0.5f, 1309},
    {0.5417f, 1310},
    {0.5833f, 1311},
    {0.625f, 1312},
    {0.6667f, 1313},
    {0.7083f, 1314},
    {0.75f, 1315},
    {0.7917f, 1316},
    {0.8333f, 1317},
    {0.875f, 1318},
    {0.9167f, 1319},
    {0.9583f, 1320},
    {1.0f, 1321},
    {1.2083f, -1},
    {0.0f, -1},
    {0.2917f, 1322},
    {0.3333f, 1323},
    {0.375f, 1324},
    {0.4167f, 1325},
    {0.4583f, 1326},
    {0.5f, 1327},
    {0.5417f, 1328},
    {0.5833f, 1329},
    {0.625f, 1330},
    {0.6667f, 1331},
    {0.7083f, 1332},
    {0.75f, 1333},
    {0.7917f, 1334},
    {0.8333f, 1335},
    {0.875f, 1336},
    {0.9167f, 1337},
    {0.9583f, 1338},
    {1.0f, -1},
    {0.0f, -1},
    {0.4583f, 1339},
    {0.5f, 1340},
    {0.5417f, 1341},
    {0.5833f, 1342},
    {0.625f, 1343},
    {0.6667f, 1344},
    {0.7083f, 1345},
    {0.75f, 1346},
    {0.7917f, 1347},
    {0.8333f, 1348},
    {0.875f, 1349},
    {0.9167f, 1350},
    {0.9583f, 1351},
    {1.0f, 1352},
    {1.0417f, 1353},
    {1.0833f, -1},
    {0.0f, 1354},
    {0.0417f, 1355},
    {0.0833f, 1356},
    {0.125f, 1357},
    {0.1667f, 1358},
    {0.2083f, 1359},
    {0.25f, 1360},
    {0.2917f, 1361},
    {0.3333f, 1362},
    {0.375f, 1363},
    {0.4167f, 1364},
    {0.4583f, 1365},
    {0.5f, 1366},
    {0.5417f, 1367},
    {0.5833f, 1368},
    {0.625f, 1369},
    {0.6667f, 1370},
    {0.7083f, 1371},
    {0.75f, 1372},
    {0.7917f, 1373},
    {0.8333f, 1374},
    {0.875f, 1375},
    {0.9167f, 1376},
    {0.9583f, 1377},
    {1.0f, 1378},
    {1.0417f, 1379},
    {1.0833f, 1380},
    {1.125f, 1381},
    {1.1667f, 1382},
    {1.2083f, 1383},
    {1.2917f, -1},
    {0.0f, -1},
    {0.25f, 1384},
    {0.2917f, 1385},
    {0.3333f, 1386},
    {0.375f, 1387},
    {0.4167f, 1388},
    {0.4583f, 1389},
    {0.5f, 1390},
    {0.5417f, 1391},
    {0.5833f, 1392},
    {0.625f, 1393},
    {0.6667f, 1394},
    {0.7083f, 1395},
    {0.75f, 1396},
    {0.7917f, 1397},
    {0.8333f, 1398},
    {0.875f, 1399},
    {0.9167f, 1400},
    {0.9583f, 1401},
    {1.0f, 1402},
    {1.0417f, 1403},
    {1.0833f, -1},
    {0.0f, -1},
    {0.4583f, 1404},
    {0.5f, 1405},
    {0.5417f, 1406},
    {0.5833f, 1407},
    {0.625f, 1408},
    {0.6667f, 1409},
    {0.7083f, 1410},
    {0.75f, 1411},
    {0.7917f, 1412},
    {0.8333f, 1413},
    {0.875f, 1414},
    {0.9167f, 1415},
    {0.9583f, 1416},
    {1.0f, 1417},
    {1.0417f, 1418},
    {1.0833f, 1419},
    {1.125f, 1420},
    {1.1667f, 1421},
    {1.2083f, 1422},
    {1.25f, -1},
    {0.0f, 1423},
    {0.0417f, 1424},
    {0.0833f, 1425},
    {0.125f, 1426},
    {0.1667f, 1427},
    {0.2083f, 1428},
    {0.0f, 1429},
    {0.0417f, 1430},
    {0.0833f, 1431},
    {0.125f, 1432},
    {0.1667f, -1},
    {0.0f, 1429},
    {0.0417f, 1433},
    {0.0833f, 1434},
    {0.125f, 1435},
    {0.1667f, 1436},
    {0.2083f, 1437},
    {0.25f, 1438},
    {0.2917f, 1439},
    {0.3333f, 1440},
    {0.375f, 1441},
    {0.4167f, 1442},
    {0.4583f, 1443},
    {0.5f, 1444},
    {0.5417f, 1445},
    {0.5833f, 1446},
    {0.625f, 1447},
    {0.6667f, -1},
    {0.0f, 1448},
    {0.0417f, 1449},
    {0.0833f, 1450},
    {0.125f, 1451},
    {0.1667f, 1452},
    {0.2083f, 1453},
    {0.25f, 1454},
    {0.2917f, 1455},
    {0.3333f, 1456},
    {0.375f, 1457},
    {0.4167f, 1458},
    {0.4583f, 1459},
    {0.5f, 1460},
    {0.5417f, 1461},
    {0.5833f, 1462},
    {0.625f, 1463},
    {0.6667f, 1464},
    {0.7083f, -1},
    {0.0f, 1465},
    {0.0417f, 1466},
    {0.0833f, 1467},
    {0.125f, 1468},
    {0.1667f, 1469},
    {0.2083f, 1470},
    {0.25f, 1471},
    {0.2917f, 1472},
    {0.3333f, 1473},
    {0.375f, 1474},
    {0.4167f, 1475},
    {0.4583f, 1476},
    {0.5f, 1477},
    {0.5417f, 1478},
    {0.5833f, 1479},
    {0.625f, 1480},
    {0.6667f, 1481},
    {0.7083f, 1482},
    {0.75f, 1483},
    {0.7917f, 1484},
    {0.0f, 1485},
    {0.0417f, 1486},
    {0.0833f, 1487},
    {0.125f, 1488},
    {0.1667f, 1489},
    {0.2083f, 1490},
    {0.25f, 1491},
    {0.2917f, 1492},
    {0.3333f, 1493},
    {0.375f, 1494},
    {0.4167f, 1495},
    {0.4583f, 1496},
    {0.5f, 1497},
    {0.5417f, 1498},
    {0.5833f, 1499},
    {0.625f, 1500},
    {0.6667f, 1501},
    {0.7083f, 1502},
    {0.75f, 1503},
    {0.0f, 1504},
    {0.0417f, 1505},
    {0.0833f, 1506},
    {0.125f, 1507},
    {0.1667f, 1508},
    {0.2083f, 1509},
    {0.25f, 1510},
    {0.2917f, 1511},
    {0.3333f, 1512},
    {0.375f, 1513},
    {0.4167f, 1514},
    {0.0f, 1515},
    {0.0417f, 1516},
    {0.0833f, 1517},
    {0.125f, 1518},
    {0.1667f, 1519},
    {0.2083f, 1520},
    {0.25f, 1521},
    {0.2917f, 1522},
    {0.3333f, 1523},
    {0.375f, 1524},
    {0.4167f, 1525},
    {0.4583f, 1526},
    {0.5f, 1527},
    {0.5417f, 1528},
    {0.5833f, 1529},
    {0.0f, 1530},
    {0.0417f, 1531},
    {0.0833f, 1532},
    {0.125f, 1533},
    {0.1667f, 1534},
    {0.2083f, 1535},
    {0.25f, 1536},
    {0.2917f, 1537},
    {0.3333f, 1538},
    {0.375f, 1539},
    {0.4167f, 1540},
    {0.4583f, 1541},
    {0.5f, 1542},
    {0.5417f, 1543},
    {0.0f, 1544},
    {0.0417f, 1545},
    {0.0833f, 1546},
    {0.125f, 1547},
    {0.1667f, 1548},
    {0.2083f, 1549},
    {0.25f, 1550},
    {0.2917f, 1551},
    {0.3333f, 1552},
    {0.375f, 1553},
    {0.4167f, 1554},
    {0.4583f, 1555},
    {0.5f, 1556},
    {0.5417f, 1557},
    {0.5833f, 1558},
    {0.625f, 1559},
    {0.6667f, 1560},
    {0.7083f, 1561},
    {0.75f, 1562},
    {0.7917f, 1563},
    {0.0f, 1564},
    {0.0417f, 1565},
    {0.0833f, 1566},
    {0.125f, 1567},
    {0.1667f, 1568},
    {0.2083f, 1569},
    {0.25f, 1570},
    {0.2917f, 1571},
    {0.3333f, 1572},
    {0.375f, 1573},
    {0.4167f, 1574},
    {0.4583f, 1575},
    {0.5f, 1576},
    {0.5417f, 1577},
    {0.0f, 1578},
    {0.0417f, 1579},
    {0.0833f, 1580},
    {0.125f, 1581},
    {0.1667f, 1582},
    {0.2083f, 1583},
    {0.25f, 1584},
    {0.2917f, 1585},
    {0.3333f, 1586},
    {0.375f, 1587},
    {0.4167f, 1588},
    {0.4583f, 1589},
    {0.5f, 1590},
    {0.5417f, 1591},
    {0.5833f, 1592},
    {0.625f, 1593},
    {0.6667f, 1594},
    {0.7083f, 1595},
    {0.75f, 1596},
    {0.7917f, 1597},
    {0.8333f, 1598},
    {0.875f, 1599},
    {0.9167f, 1600},
    {0.0f, 1601},
    {0.0417f, 1602},
    {0.0833f, 1603},
    {0.125f, 1604},
    {0.1667f, 1605},
    {0.2083f, 1606},
    {0.25f, 1607},
    {0.2917f, 1608},
    {0.3333f, 1609},
    {0.375f, 1610},
    {0.4167f, 1611},
    {0.0f, 1612},
    {0.0417f, 1613},
    {0.0833f, 1614},
    {0.125f, 1615},
    {0.1667f, 1616},
    {0.2083f, 1617},
    {0.25f, 1618},
    {0.2917f, 1619},
    {0.3333f, 1620},
    {0.375f, 1621},
    {0.4167f, 1622},
    {0.4583f, 1623},
    {0.5f, 1624},
    {0.5417f, 1625},
    {0.5833f, 1626},
    {0.0f, 1627},
    {0.0417f, 1628},
    {0.0833f, 1629},
    {0.125f, 1630},
    {0.1667f, 1631},
    {0.2083f, 1632},
    {0.25f, 1633},
    {0.2917f, 1634},
    {0.3333f, 1635},
    {0.375f, 1636},
    {0.4167f, 1637},
    {0.4583f, 1638},
    {0.5f, 1639},
    {0.5417f, 1640},
    {0.0f, 1641},
    {0.0417f, 1642},
    {0.0833f, 1643},
    {0.125f, 1644},
    {0.1667f, 1645},
    {0.2083f, 1646},
    {0.25f, 1647},
    {0.2917f, 1648},
    {0.3333f, 1649},
    {0.375f, 1650},
    {0.4167f, 1651},
    {0.0f, 1652},
    {0.0417f, 1653},
    {0.0833f, 1654},
    {0.125f, 1655},
    {0.1667f, 1656},
    {0.2083f, 1657},
    {0.25f, 1658},
    {0.2917f, 1659},
    {0.3333f, 1660},
    {0.0f, 1661},
    {0.0417f, 1662},
    {0.0833f, 1663},
    {0.125f, 1664},
    {0.1667f, 1665},
    {0.2083f, 1666},
    {0.25f, 1667},
    {0.2917f, 1668},
    {0.3333f, 1669},
    {0.0f, 1670},
    {0.0417f, 1671},
    {0.0833f, 1672},
    {0.125f, 1673},
    {0.1667f, 1674},
    {0.2083f, 1675},
    {0.25f, 1676},
    {0.2917f, 1677},
    {0.3333f, 1678},
    {0.0f, 1679},
    {0.0417f, 1680},
    {0.0833f, 1681},
    {0.125f, 1682},
    {0.1667f, 1683},
    {0.2083f, 1684},
    {0.25f, 1685},
    {0.2917f, 1686},
    {0.3333f, 1687},
    {0.0f, 1688},
    {0.0417f, 1689},
    {0.0833f, 1690},
    {0.125f, 1691},
    {0.1667f, 1692},
    {0.2083f, 1693},
    {0.25f, 1694},
    {0.2917f, 1695},
    {0.3333f, 1696},
};
static constexpr Image sprites[] = {
    {28, 1681, 222, 210, 153, -106.0f, 76.5f, 1.0f}, // lv3-1_mg_dock_item_algae_0001
    {13, 1417, 0, 541, 802, -270.5f, 705.5f, 1.0f}, // lv3-1_fg_log_1
    {11, 1649, 1086, 114, 453, -57.0f, 225.5f, 1.0f}, // lv3-1_mg_dock_back_beam_0001
    {17, 1626, 1042, 350, 841, -175.0f, 420.5f, 1.0f}, // lv3-1_fg_ship_mast_0002
    {8, 0, 867, 2048, 63, -1625.3022f, 71.4244f, 1.5872f}, // water_2_0001
    {8, 0, 1322, 2048, 62, -1625.3022f, 71.4244f, 1.5872f}, // water_2_0002
    {8, 0, 1386, 2048, 62, -1625.3023f, 71.4244f, 1.5872f}, // water_2_0003
    {8, 0, 136, 2048, 65, -1625.3023f, 71.4244f, 1.5872f}, // water_2_0004
    {7, 0, 1695, 2048, 66, -1625.3023f, 73.0116f, 1.5872f}, // water_2_0005
    {2, 0, 980, 2048, 105, -1625.3023f, 73.0116f, 1.5872f}, // water_2_0006
    {7, 0, 576, 2048, 69, -1625.3023f, 74.5988f, 1.5872f}, // water_2_0007
    {6, 0, 1601, 2048, 71, -1625.3023f, 76.186f, 1.5872f}, // water_2_0008
    {7, 0, 647, 2048, 69, -1625.3023f, 74.5988f, 1.5872f}, // water_2_0009
    {6, 0, 1674, 2048, 71, -1625.3022f, 76.186f, 1.5872f}, // water_2_0010
    {6, 0, 157, 2048, 75, -1625.3022f, 77.7733f, 1.5872f}, // water_2_0011
    {6, 0, 234, 2048, 75, -1625.3022f, 77.6524f, 1.5872f}, // water_2_0012
    {5, 0, 1521, 2048, 80, -1625.3022f, 79.3605f, 1.5872f}, // water_2_0013
    {5, 0, 1266, 2048, 83, -1625.3023f, 80.9477f, 1.5872f}, // water_2_0014
    {5, 0, 1351, 2048, 83, -1625.3022f, 80.8268f, 1.5872f}, // water_2_0015
    {4, 0, 1962, 2048, 86, -1625.3022f, 82.5349f, 1.5872f}, // water_2_0016
    {3, 0, 1960, 2048, 88, -1625.3022f, 82.414f, 1.5872f}, // water_2_0017
    {5, 0, 831, 2048, 86, -1625.3023f, 80.9477f, 1.5872f}, // water_2_0018
    {5, 0, 651, 2048, 88, -1626.2849f, 82.4141f, 1.5872f}, // water_2_0019
    {5, 0, 377, 2048, 90, -1625.3023f, 82.5349f, 1.5872f}, // water_2_0020
    {4, 0, 1770, 2048, 94, -1625.3023f, 87.2965f, 1.5872f}, // water_2_0021
    {4, 0, 1479, 2048, 95, -1625.3023f, 85.7093f, 1.5872f}, // water_2_0022
    {5, 0, 0, 2048, 93, -1625.3022f, 88.7629f, 1.5872f}, // water_2_0023
    {4, 0, 695, 2048, 96, -1625.3023f, 88.8837f, 1.5872f}, // water_2_0024
    {3, 0, 1560, 2048, 98, -1625.3023f, 93.6453f, 1.5872f}, // water_2_0025
    {4, 0, 793, 2048, 96, -1626.285f, 90.4395f, 1.5872f}, // water_2_0026
    {4, 0, 1576, 2048, 95, -1625.3022f, 91.9722f, 1.5872f}, // water_2_0027
    {4, 0, 200, 2048, 97, -1625.3022f, 92.0581f, 1.5872f}, // water_2_0028
    {4, 0, 891, 2048, 96, -1625.3022f, 92.0581f, 1.5872f}, // water_2_0029
    {4, 0, 299, 2048, 97, -1625.3023f, 95.2326f, 1.5872f}, // water_2_0030
    {4, 0, 989, 2048, 96, -1625.3023f, 98.407f, 1.5872f}, // water_2_0031
    {4, 0, 398, 2048, 97, -1625.3023f, 96.8198f, 1.5872f}, // water_2_0032
    {4, 0, 1087, 2048, 96, -1625.3022f, 99.8734f, 1.5872f}, // water_2_0033
    {4, 0, 1185, 2048, 96, -1625.3022f, 99.9942f, 1.5872f}, // water_2_0034
    {3, 0, 1660, 2048, 98, -1625.3022f, 106.343f, 1.5872f}, // water_2_0035
    {5, 0, 284, 2048, 91, -1625.3023f, 99.9942f, 1.5872f}, // water_2_0036
    {5, 0, 469, 2048, 89, -1625.3022f, 98.3256f, 1.5872f}, // water_2_0037
    {5, 0, 919, 2048, 86, -1625.3022f, 99.9516f, 1.5872f}, // water_2_0038
    {5, 0, 741, 2048, 88, -1625.3022f, 98.407f, 1.5872f}, // water_2_0039
    {5, 0, 1094, 2048, 84, -1625.3023f, 98.407f, 1.5872f}, // water_2_0040
    {5, 0, 1007, 2048, 85, -1625.3022f, 98.3123f, 1.5872f}, // water_2_0041
    {5, 0, 1436, 2048, 83, -1625.3022f, 93.6027f, 1.5872f}, // water_2_0042
    {6, 0, 0, 2048, 77, -1625.3023f, 88.8837f, 1.5872f}, // water_2_0043
    {6, 0, 79, 2048, 76, -1625.3023f, 90.4709f, 1.5872f}, // water_2_0044
    {6, 0, 311, 2048, 75, -1625.3023f, 90.4709f, 1.5872f}, // water_2_0045
    {6, 0, 696, 2048, 74, -1625.3023f, 88.8837f, 1.5872f}, // water_2_0046
    {6, 0, 772, 2048, 74, -1625.3022f, 85.7093f, 1.5872f}, // water_2_0047
    {6, 0, 388, 2048, 75, -1625.3023f, 85.7093f, 1.5872f}, // water_2_0048
    {5, 0, 1603, 2048, 80, -1625.3023f, 82.5349f, 1.5872f}, // water_2_0049
    {5, 0, 1767, 2048, 78, -1625.3022f, 84.1221f, 1.5872f}, // water_2_0050
    {5, 0, 1847, 2048, 78, -1625.3023f, 82.5349f, 1.5872f}, // water_2_0051
    {6, 0, 465, 2048, 75, -1625.3023f, 80.9477f, 1.5872f}, // water_2_0052
    {5, 0, 1927, 2048, 78, -1625.3022f, 82.5349f, 1.5872f}, // water_2_0053
    {6, 0, 848, 2048, 74, -1625.3022f, 79.3605f, 1.5872f}, // water_2_0054
    {5, 0, 1180, 2048, 84, -1625.3023f, 92.0581f, 1.5872f}, // water_2_0055
    {6, 0, 542, 2048, 75, -1625.3022f, 79.3605f, 1.5872f}, // water_2_0056
    {6, 0, 924, 2048, 74, -1625.3022f, 77.7733f, 1.5872f}, // water_2_0057
    {6, 0, 619, 2048, 75, -1625.3023f, 80.9477f, 1.5872f}, // water_2_0058
    {6, 0, 1228, 2048, 73, -1625.3023f, 79.3605f, 1.5872f}, // water_2_0059
    {6, 0, 1893, 2048, 70, -1625.3022f, 77.7733f, 1.5872f}, // water_2_0060
    {7, 0, 718, 2048, 69, -1625.3022f, 74.5988f, 1.5872f}, // water_2_0061
    {6, 0, 1965, 2048, 70, -1625.3022f, 77.7733f, 1.5872f}, // water_2_0062
    {7, 0, 1212, 2048, 67, -1625.3023f, 76.186f, 1.5872f}, // water_2_0063
    {7, 0, 789, 2048, 69, -1625.3022f, 76.186f, 1.5872f}, // water_2_0064
    {7, 0, 0, 2048, 70, -1625.3023f, 77.7733f, 1.5872f}, // water_2_0065
    {7, 0, 1763, 2048, 66, -1625.3022f, 71.4244f, 1.5872f}, // water_2_0066
    {8, 0, 203, 2048, 65, -1625.3022f, 73.0116f, 1.5872f}, // water_2_0067
    {7, 0, 1831, 2048, 66, -1625.3022f, 74.5988f, 1.5872f}, // water_2_0068
    {8, 0, 471, 2048, 64, -1625.3022f, 71.4244f, 1.5872f}, // water_2_0069
    {8, 0, 932, 2048, 63, -1625.3023f, 71.4244f, 1.5872f}, // water_2_0070
    {13, 0, 1254, 1051, 31, -525.5f, 31.5f, 1.0f}, // water_6_0001
    {13, 0, 1287, 1051, 31, -525.5f, 32.5f, 1.0f}, // water_6_0002
    {13, 0, 1320, 1051, 31, -525.5f, 31.5f, 1.0f}, // water_6_0003
    {13, 0, 1353, 1051, 31, -525.5f, 31.5f, 1.0f}, // water_6_0004
    {13, 0, 1386, 1051, 31, -525.5f, 31.4637f, 1.0f}, // water_6_0005
    {13, 0, 1419, 1051, 31, -525.5f, 32.5f, 1.0f}, // water_6_0006
    {13, 0, 1452, 1051, 31, -525.5f, 31.5f, 1.0f}, // water_6_0007
    {13, 364, 914, 1051, 32, -525.5f, 31.5f, 1.0f}, // water_6_0008
    {13, 364, 634, 1051, 33, -525.5f, 31.5f, 1.0f}, // water_6_0009
    {13, 364, 948, 1051, 32, -525.5f, 32.5f, 1.0f}, // water_6_0010
    {13, 364, 982, 1051, 32, -525.5f, 32.4487f, 1.0f}, // water_6_0011
    {13, 0, 1716, 1051, 30, -525.5f, 31.5f, 1.0f}, // water_6_0012
    {13, 0, 1748, 1051, 30, -525.5f, 31.5f, 1.0f}, // water_6_0013
    {12, 0, 1996, 1051, 38, -525.5f, 39.5f, 1.0f}, // water_6_0014
    {13, 0, 1780, 1051, 30, -525.5f, 31.5f, 1.0f}, // water_6_0015
    {13, 364, 1016, 1051, 32, -525.5f, 31.5f, 1.0f}, // water_6_0016
    {13, 364, 669, 1051, 33, -525.5f, 33.5f, 1.0f}, // water_6_0017
    {13, 364, 1050, 1051, 32, -525.5f, 33.5f, 1.0f}, // water_6_0018
    {13, 0, 1485, 1051, 31, -525.5f, 32.5f, 1.0f}, // water_6_0019
    {13, 0, 1518, 1051, 31, -525.5f, 33.5f, 1.0f}, // water_6_0020
    {13, 0, 1812, 1051, 30, -525.5f, 32.5f, 1.0f}, // water_6_0021
    {13, 0, 1844, 1051, 30, -525.5f, 33.5f, 1.0f}, // water_6_0022
    {13, 0, 1084, 1051, 32, -525.5f, 33.5f, 1.0f}, // water_6_0023
    {13, 364, 704, 1051, 33, -525.5f, 33.5f, 1.0f}, // water_6_0024
    {13, 364, 382, 1051, 34, -525.5f, 34.5f, 1.0f}, // water_6_0025
    {13, 364, 418, 1051, 34, -525.5f, 34.5f, 1.0f}, // water_6_0026
    {13, 364, 454, 1051, 34, -525.5f, 34.5f, 1.0f}, // water_6_0027
    {13, 364, 490, 1051, 34, -525.5f, 34.5f, 1.0f}, // water_6_0028
    {13, 364, 156, 1051, 36, -525.5f, 36.5f, 1.0f}, // water_6_0029
    {13, 364, 194, 1051, 36, -525.5f, 37.5f, 1.0f}, // water_6_0030
    {13, 364, 0, 1051, 37, -525.5f, 37.5f, 1.0f}, // water_6_0031
    {13, 364, 308, 1051, 35, -525.5f, 36.5f, 1.0f}, // water_6_0032
    {13, 0, 1118, 1051, 32, -525.5f, 35.5f, 1.0f}, // water_6_0033
    {13, 364, 526, 1051, 34, -525.5f, 36.5f, 1.0f}, // water_6_0034
    {13, 364, 739, 1051, 33, -525.5f, 35.5f, 1.0f}, // water_6_0035
    {13, 0, 1152, 1051, 32, -525.5f, 35.5f, 1.0f}, // water_6_0036
    {13, 364, 774, 1051, 33, -525.5f, 35.5f, 1.0f}, // water_6_0037
    {13, 364, 562, 1051, 34, -525.5f, 34.5f, 1.0f}, // water_6_0038
    {13, 364, 345, 1051, 35, -525.5f, 34.5f, 1.0f}, // water_6_0039
    {13, 364, 39, 1051, 37, -525.5f, 33.5f, 1.0f}, // water_6_0040
    {13, 364, 78, 1051, 37, -525.5f, 33.5f, 1.0f}, // water_6_0041
    {13, 364, 232, 1051, 36, -525.5f, 33.5f, 1.0f}, // water_6_0042
    {13, 364, 270, 1051, 36, -525.5f, 33.5f, 1.0f}, // water_6_0043
    {13, 364, 117, 1051, 37, -525.5f, 34.5f, 1.0f}, // water_6_0044
    {13, 364, 809, 1051, 33, -525.5f, 33.5f, 1.0f}, // water_6_0045
    {13, 0, 1186, 1051, 32, -525.5f, 32.5f, 1.0f}, // water_6_0046
    {13, 364, 844, 1051, 33, -525.5f, 33.5f, 1.0f}, // water_6_0047
    {13, 364, 598, 1051, 34, -525.5f, 32.5f, 1.0f}, // water_6_0048
    {13, 0, 1220, 1051, 32, -525.5f, 33.5f, 1.0f}, // water_6_0049
    {13, 0, 1551, 1051, 31, -525.5f, 32.5f, 1.0f}, // water_6_0050
    {9, 0, 2019, 1051, 29, -525.5f, 31.5f, 1.0f}, // water_6_0051
    {8, 0, 2021, 1051, 27, -525.5f, 31.5f, 1.0f}, // water_6_0052
    {14, 0, 186, 1051, 28, -525.5f, 31.5f, 1.0f}, // water_6_0053
    {13, 0, 1876, 1051, 30, -525.5f, 33.5f, 1.0f}, // water_6_0054
    {14, 0, 0, 1051, 29, -525.5f, 31.5f, 1.0f}, // water_6_0055
    {14, 0, 216, 1051, 28, -525.5f, 31.5f, 1.0f}, // water_6_0056
    {13, 0, 1908, 1051, 30, -525.5f, 33.5f, 1.0f}, // water_6_0057
    {14, 0, 31, 1051, 29, -525.5f, 31.5f, 1.0f}, // water_6_0058
    {14, 0, 62, 1051, 29, -525.5f, 31.5f, 1.0f}, // water_6_0059
    {14, 0, 93, 1051, 29, -525.5f, 31.5f, 1.0f}, // water_6_0060
    {13, 0, 1584, 1051, 31, -525.5f, 32.5f, 1.0f}, // water_6_0061
    {13, 0, 1940, 1051, 30, -525.5f, 32.5f, 1.0f}, // water_6_0062
    {13, 364, 879, 1051, 33, -525.5f, 35.5f, 1.0f}, // water_6_0063
    {13, 0, 1972, 1051, 30, -525.5f, 31.5f, 1.0f}, // water_6_0064
    {13, 0, 1617, 1051, 31, -525.5f, 31.5f, 1.0f}, // water_6_0065
    {14, 0, 124, 1051, 29, -525.5f, 31.5f, 1.0f}, // water_6_0066
    {14, 0, 155, 1051, 29, -525.5f, 31.5f, 1.0f}, // water_6_0067
    {13, 0, 1650, 1051, 31, -525.5f, 32.5f, 1.0f}, // water_6_0068
    {13, 0, 1683, 1051, 31, -525.5f, 31.5f, 1.0f}, // water_6_0069
    {13, 0, 2004, 1051, 30, -525.5f, 32.5f, 1.0f}, // water_6_0070
    {11, 1768, 682, 180, 1362, -90.0f, 681.5f, 1.0f}, // lv3-1_fg_pulley
    {18, 1844, 529, 140, 525, -70.0f, 262.0f, 1.0f}, // lv3-1_mg_dock_front_beam_0002
    {27, 1703, 1540, 48, 454, -24.0f, 227.0f, 1.0f}, // lv3-1_mg_hook_0001
    {11, 0, 1393, 1240, 46, -620.0f, 37.0f, 1.0f}, // water_5_0001
    {11, 0, 1197, 1240, 47, -620.0f, 36.0f, 1.0f}, // water_5_0002
    {12, 569, 46, 1240, 43, -620.0f, 36.0f, 1.0f}, // water_5_0003
    {11, 0, 1441, 1240, 46, -620.0f, 36.0f, 1.0f}, // water_5_0004
    {12, 569, 226, 1240, 42, -620.0f, 36.0f, 1.0f}, // water_5_0005
    {11, 0, 1915, 1240, 44, -620.0f, 36.0f, 1.0f}, // water_5_0006
    {5, 0, 2007, 1240, 41, -620.0f, 35.0f, 1.0f}, // water_5_0007
    {11, 0, 1633, 1240, 45, -620.0f, 36.0f, 1.0f}, // water_5_0008
    {12, 569, 706, 1240, 40, -620.0f, 33.0f, 1.0f}, // water_5_0009
    {12, 569, 748, 1240, 40, -620.0f, 35.0f, 1.0f}, // water_5_0010
    {12, 569, 790, 1240, 40, -620.0f, 35.0f, 1.0f}, // water_5_0011
    {12, 569, 1199, 1240, 37, -620.0f, 34.0f, 1.0f}, // water_5_0012
    {12, 569, 1238, 1240, 37, -620.0f, 33.0f, 1.0f}, // water_5_0013
    {12, 0, 1433, 1240, 36, -620.0f, 33.0f, 1.0f}, // water_5_0014
    {12, 0, 1471, 1240, 36, -620.0f, 33.0f, 1.0f}, // water_5_0015
    {12, 569, 1079, 1240, 38, -620.0f, 33.0f, 1.0f}, // water_5_0016
    {12, 0, 1509, 1240, 36, -620.0f, 31.0f, 1.0f}, // water_5_0017
    {12, 0, 1775, 1240, 35, -620.0f, 32.0f, 1.0f}, // water_5_0018
    {12, 569, 1119, 1240, 38, -620.0f, 35.0f, 1.0f}, // water_5_0019
    {12, 0, 1547, 1240, 36, -620.0f, 32.0f, 1.0f}, // water_5_0020
    {12, 0, 1585, 1240, 36, -620.0f, 32.0f, 1.0f}, // water_5_0021
    {12, 0, 1812, 1240, 35, -620.0f, 32.0f, 1.0f}, // water_5_0022
    {12, 0, 1623, 1240, 36, -620.0f, 32.0f, 1.0f}, // water_5_0023
    {12, 569, 1277, 1240, 37, -620.0f, 34.0f, 1.0f}, // water_5_0024
    {12, 0, 1849, 1240, 35, -620.0f, 32.0f, 1.0f}, // water_5_0025
    {12, 569, 1316, 1240, 37, -620.0f, 34.0f, 1.0f}, // water_5_0026
    {12, 0, 1886, 1240, 35, -620.0f, 33.0f, 1.0f}, // water_5_0027
    {12, 0, 1923, 1240, 35, -620.0f, 32.0f, 1.0f}, // water_5_0028
    {12, 0, 1960, 1240, 34, -620.0f, 32.0f, 1.0f}, // water_5_0029
    {12, 0, 1661, 1240, 36, -620.0f, 34.0f, 1.0f}, // water_5_0030
    {11, 0, 2007, 1240, 41, -620.0f, 35.9238f, 1.0f}, // water_5_0031
    {12, 393, 1355, 1240, 37, -620.0f, 32.0f, 1.0f}, // water_5_0032
    {12, 393, 1394, 1240, 37, -620.0f, 33.0f, 1.0f}, // water_5_0033
    {12, 0, 1699, 1240, 36, -620.0f, 33.0f, 1.0f}, // water_5_0034
    {12, 0, 1737, 1240, 36, -620.0f, 33.0f, 1.0f}, // water_5_0035
    {12, 569, 534, 1240, 41, -620.0f, 32.0f, 1.0f}, // water_5_0036
    {12, 569, 270, 1240, 42, -620.0f, 33.0f, 1.0f}, // water_5_0037
    {11, 0, 1086, 1240, 56, -620.0f, 36.0f, 1.0f}, // water_5_0038
    {12, 569, 91, 1240, 43, -620.0f, 34.0f, 1.0f}, // water_5_0039
    {11, 0, 1961, 1240, 44, -620.0f, 32.0f, 1.0f}, // water_5_0040
    {12, 569, 314, 1240, 42, -620.0f, 31.0f, 1.0f}, // water_5_0041
    {12, 569, 0, 1240, 44, -620.0f, 33.0f, 1.0f}, // water_5_0042
    {11, 0, 1680, 1240, 45, -620.0f, 32.0f, 1.0f}, // water_5_0043
    {11, 0, 1246, 1240, 47, -620.0f, 34.0f, 1.0f}, // water_5_0044
    {11, 0, 1144, 1240, 51, -620.0f, 37.0f, 1.0f}, // water_5_0045
    {12, 569, 136, 1240, 43, -620.0f, 32.0f, 1.0f}, // water_5_0046
    {11, 0, 1489, 1240, 46, -620.0f, 34.0f, 1.0f}, // water_5_0047
    {11, 0, 1295, 1240, 47, -620.0f, 33.0f, 1.0f}, // water_5_0048
    {11, 0, 1537, 1240, 46, -620.0f, 32.0f, 1.0f}, // water_5_0049
    {11, 0, 1727, 1240, 45, -620.0f, 32.0f, 1.0f}, // water_5_0050
    {11, 0, 1344, 1240, 47, -620.0f, 32.0f, 1.0f}, // water_5_0051
    {11, 0, 1774, 1240, 45, -620.0f, 31.9238f, 1.0f}, // water_5_0052
    {12, 569, 181, 1240, 43, -620.0f, 32.0f, 1.0f}, // water_5_0053
    {12, 569, 577, 1240, 41, -620.0f, 32.9239f, 1.0f}, // water_5_0054
    {12, 569, 620, 1240, 41, -620.0f, 32.0f, 1.0f}, // water_5_0055
    {12, 569, 874, 1240, 39, -620.0f, 32.0f, 1.0f}, // water_5_0056
    {12, 569, 915, 1240, 39, -620.0f, 34.0f, 1.0f}, // water_5_0057
    {12, 569, 1159, 1240, 38, -620.0f, 33.0f, 1.0f}, // water_5_0058
    {12, 569, 956, 1240, 39, -620.0f, 34.0f, 1.0f}, // water_5_0059
    {12, 569, 997, 1240, 39, -620.0f, 31.0f, 1.0f}, // water_5_0060
    {12, 569, 1038, 1240, 39, -620.0f, 33.0f, 1.0f}, // water_5_0061
    {12, 569, 358, 1240, 42, -620.0f, 35.0f, 1.0f}, // water_5_0062
    {12, 569, 663, 1240, 41, -620.0f, 35.0f, 1.0f}, // water_5_0063
    {12, 569, 402, 1240, 42, -620.0f, 34.0f, 1.0f}, // water_5_0064
    {12, 569, 446, 1240, 42, -620.0f, 35.0f, 1.0f}, // water_5_0065
    {12, 569, 490, 1240, 42, -620.0f, 35.0f, 1.0f}, // water_5_0066
    {12, 569, 832, 1240, 40, -620.0f, 34.0f, 1.0f}, // water_5_0067
    {11, 0, 1821, 1240, 45, -620.0f, 38.0f, 1.0f}, // water_5_0068
    {11, 0, 1585, 1240, 46, -620.0f, 36.0f, 1.0f}, // water_5_0069
    {11, 0, 1868, 1240, 45, -620.0f, 35.9238f, 1.0f}, // water_5_0070
    {29, 0, 974, 648, 701, -324.0f, 350.5f, 1.0f}, // lv3-1_mg_dock_stilt_medium_0003
    {3, 0, 1254, 2048, 100, -1024.0f, 50.0f, 1.0f}, // Water_3_background
    {27, 1194, 1941, 91, 49, -43.0f, 24.5f, 1.0f}, // lv3-1_mg_dock_item_algae_0003
    {27, 826, 1828, 684, 111, -342.0f, 55.5f, 1.0f}, // lv3-1_mg_dock_platform_medium_0001
    {18, 385, 0, 414, 1354, -207.0f, 677.0f, 1.0f}, // lv3-1_fg_beam_0003
    {6, 0, 1453, 2048, 72, -1033.0f, 59.941f, 1.0088f}, // water_3_0001
    {6, 0, 1303, 2048, 73, -1033.0f, 57.501f, 1.0088f}, // water_3_0002
    {7, 0, 860, 2048, 69, -1033.0f, 57.501f, 1.0088f}, // water_3_0003
    {6, 0, 1527, 2048, 72, -1033.0f, 57.501f, 1.0088f}, // water_3_0004
    {7, 0, 1281, 2048, 67, -1033.0f, 57.501f, 1.0088f}, // water_3_0005
    {7, 0, 72, 2048, 70, -1033.0f, 58.9419f, 1.0088f}, // water_3_0006
    {8, 0, 537, 2048, 64, -1033.0f, 56.4922f, 1.0088f}, // water_3_0007
    {7, 0, 144, 2048, 70, -1033.0f, 57.501f, 1.0088f}, // water_3_0008
    {8, 0, 997, 2048, 63, -1033.0f, 52.457f, 1.0088f}, // water_3_0009
    {8, 0, 1706, 2048, 61, -1033.0f, 55.4834f, 1.0088f}, // water_3_0010
    {8, 0, 1769, 2048, 61, -1033.0f, 56.4922f, 1.0088f}, // water_3_0011
    {9, 0, 309, 2048, 58, -1033.0f, 54.4746f, 1.0088f}, // water_3_0012
    {9, 0, 909, 2048, 57, -1033.0f, 53.4658f, 1.0088f}, // water_3_0013
    {9, 0, 968, 2048, 57, -1033.0f, 53.4658f, 1.0088f}, // water_3_0014
    {9, 0, 1027, 2048, 57, -1033.0f, 53.848f, 1.0088f}, // water_3_0015
    {9, 0, 369, 2048, 58, -1033.0f, 53.4658f, 1.0088f}, // water_3_0016
    {9, 0, 1962, 2048, 55, -1033.0f, 49.4307f, 1.0088f}, // water_3_0017
    {10, 0, 0, 2048, 55, -1033.0f, 51.4482f, 1.0088f}, // water_3_0018
    {9, 0, 248, 2048, 59, -1033.0f, 55.4834f, 1.0088f}, // water_3_0019
    {10, 0, 57, 2048, 55, -1033.0f, 50.4395f, 1.0088f}, // water_3_0020
    {10, 0, 114, 2048, 55, -1033.0f, 50.4395f, 1.0088f}, // water_3_0021
    {10, 0, 1015, 2048, 53, -1033.0f, 50.4395f, 1.0088f}, // water_3_0022
    {9, 0, 1086, 2048, 57, -1033.0f, 51.4482f, 1.0088f}, // water_3_0023
    {9, 0, 1440, 2048, 56, -1033.0f, 53.4658f, 1.0088f}, // water_3_0024
    {10, 0, 399, 2048, 54, -1033.0f, 50.4395f, 1.0088f}, // water_3_0025
    {9, 0, 429, 2048, 58, -1033.0f, 55.4834f, 1.0088f}, // water_3_0026
    {10, 0, 455, 2048, 54, -1033.0f, 52.457f, 1.0088f}, // water_3_0027
    {10, 0, 511, 2048, 54, -1033.0f, 51.4482f, 1.0088f}, // water_3_0028
    {10, 0, 1070, 2048, 53, -1033.0f, 51.4482f, 1.0088f}, // water_3_0029
    {9, 0, 1145, 2048, 57, -1033.0f, 54.4746f, 1.0088f}, // water_3_0030
    {8, 0, 1450, 2048, 62, -1033.0f, 56.4922f, 1.0088f}, // water_3_0031
    {9, 0, 489, 2048, 58, -1033.0f, 51.4482f, 1.0088f}, // water_3_0032
    {9, 0, 1204, 2048, 57, -1033.0f, 52.8393f, 1.0088f}, // water_3_0033
    {10, 0, 171, 2048, 55, -1033.0f, 52.457f, 1.0088f}, // water_3_0034
    {9, 0, 1498, 2048, 56, -1033.0f, 52.457f, 1.0088f}, // water_3_0035
    {8, 0, 603, 2048, 64, -1033.0f, 51.8943f, 1.0088f}, // water_3_0036
    {7, 0, 1899, 2048, 66, -1033.0f, 52.457f, 1.0088f}, // water_3_0037
    {5, 0, 560, 2048, 89, -1033.0f, 57.501f, 1.0088f}, // water_3_0038
    {7, 0, 1002, 2048, 68, -1033.0f, 54.4746f, 1.0088f}, // water_3_0039
    {7, 0, 931, 2048, 69, -1033.0f, 51.4482f, 1.0088f}, // water_3_0040
    {7, 0, 1350, 2048, 67, -1033.0f, 50.4395f, 1.0088f}, // water_3_0041
    {7, 0, 1072, 2048, 68, -1033.0f, 51.4482f, 1.0088f}, // water_3_0042
    {7, 0, 216, 2048, 70, -1033.0f, 51.8304f, 1.0088f}, // water_3_0043
    {6, 0, 1000, 2048, 74, -1033.0f, 55.4834f, 1.0088f}, // water_3_0044
    {5, 0, 1685, 2048, 80, -1033.0f, 59.5186f, 1.0088f}, // water_3_0045
    {7, 0, 1967, 2048, 66, -1033.0f, 51.8304f, 1.0088f}, // water_3_0046
    {6, 0, 1076, 2048, 74, -1033.0f, 55.8656f, 1.0088f}, // water_3_0047
    {6, 0, 1152, 2048, 74, -1033.0f, 53.4658f, 1.0088f}, // water_3_0048
    {6, 0, 1747, 2048, 71, -1033.0f, 50.4395f, 1.0088f}, // water_3_0049
    {7, 0, 1142, 2048, 68, -1033.0f, 50.4395f, 1.0088f}, // water_3_0050
    {6, 0, 1378, 2048, 73, -1033.0f, 50.4395f, 1.0088f}, // water_3_0051
    {7, 0, 288, 2048, 70, -1033.0f, 50.4395f, 1.0088f}, // water_3_0052
    {8, 0, 0, 2048, 66, -1033.0f, 51.4482f, 1.0088f}, // water_3_0053
    {8, 0, 270, 2048, 65, -1033.0f, 52.8616f, 1.0088f}, // water_3_0054
    {8, 0, 337, 2048, 65, -1033.0f, 51.8526f, 1.0088f}, // water_3_0055
    {8, 0, 1832, 2048, 61, -1033.0f, 51.4482f, 1.0088f}, // water_3_0056
    {8, 0, 1895, 2048, 61, -1033.0f, 54.4746f, 1.0088f}, // water_3_0057
    {9, 0, 549, 2048, 58, -1033.0f, 52.457f, 1.0088f}, // water_3_0058
    {8, 0, 1958, 2048, 61, -1033.0f, 54.4746f, 1.0088f}, // water_3_0059
    {9, 0, 0, 2048, 60, -1033.0f, 49.4307f, 1.0088f}, // water_3_0060
    {8, 0, 1514, 2048, 62, -1033.0f, 53.4658f, 1.0088f}, // water_3_0061
    {7, 0, 1419, 2048, 67, -1033.0f, 56.9488f, 1.0088f}, // water_3_0062
    {8, 0, 404, 2048, 65, -1033.0f, 56.4922f, 1.0088f}, // water_3_0063
    {8, 0, 68, 2048, 66, -1033.0f, 54.4746f, 1.0088f}, // water_3_0064
    {7, 0, 1488, 2048, 67, -1033.0f, 57.501f, 1.0088f}, // water_3_0065
    {7, 0, 1557, 2048, 67, -1033.0f, 56.4922f, 1.0088f}, // water_3_0066
    {8, 0, 1062, 2048, 63, -1033.0f, 55.8906f, 1.0088f}, // water_3_0067
    {6, 0, 1820, 2048, 71, -1033.0f, 61.9184f, 1.0088f}, // water_3_0068
    {7, 0, 360, 2048, 70, -1033.0f, 56.4922f, 1.0088f}, // water_3_0069
    {7, 0, 432, 2048, 70, -1033.0f, 57.501f, 1.0088f}, // water_3_0070
    {33, 0, 1580, 373, 455, -187.0f, 227.5f, 1.0f}, // far_lv3-1_bg_building_single_0002
    {18, 0, 1896, 700, 126, -350.0f, 64.5f, 1.0f}, // lv3-1_mg_dock_platform_medium_0002
    {25, 0, 1224, 1409, 91, -704.5f, 45.5f, 1.0f}, // lv3-1_mg_stone_wall_pegs
    {2, 0, 656, 2048, 106, -1251.0f, 108.1187f, 1.2217f}, // water_1_0001
    {3, 0, 1356, 2048, 100, -1251.0f, 102.0103f, 1.2217f}, // water_1_0002
    {4, 0, 1283, 2048, 96, -1251.0f, 100.7886f, 1.2217f}, // water_1_0003
    {4, 0, 497, 2048, 97, -1251.0f, 102.3419f, 1.2217f}, // water_1_0004
    {4, 0, 1866, 2048, 94, -1251.0f, 99.5669f, 1.2217f}, // water_1_0005
    {4, 0, 1381, 2048, 96, -1251.0f, 102.0103f, 1.2217f}, // water_1_0006
    {5, 0, 190, 2048, 92, -1251.0f, 102.0103f, 1.2217f}, // water_1_0007
    {5, 0, 95, 2048, 93, -1251.0f, 100.7886f, 1.2217f}, // water_1_0008
    {4, 0, 596, 2048, 97, -1251.0f, 104.4536f, 1.2217f}, // water_1_0009
    {3, 0, 1760, 2048, 98, -1251.0f, 99.5669f, 1.2217f}, // water_1_0010
    {3, 0, 1860, 2048, 98, -1251.0f, 104.7854f, 1.2217f}, // water_1_0011
    {4, 0, 0, 2048, 98, -1251.0f, 100.7886f, 1.2217f}, // water_1_0012
    {3, 0, 945, 2048, 101, -1251.0f, 100.7886f, 1.2217f}, // water_1_0013
    {2, 0, 1087, 2048, 105, -1251.0f, 108.4909f, 1.2217f}, // water_1_0014
    {2, 0, 1194, 2048, 105, -1251.0f, 104.4536f, 1.2217f}, // water_1_0015
    {2, 0, 1622, 2048, 104, -1251.0f, 103.2319f, 1.2217f}, // water_1_0016
    {2, 0, 1728, 2048, 104, -1251.0f, 104.4536f, 1.2217f}, // water_1_0017
    {3, 0, 106, 2048, 103, -1251.0f, 104.4536f, 1.2217f}, // water_1_0018
    {2, 0, 1834, 2048, 104, -1251.0f, 104.4536f, 1.2217f}, // water_1_0019
    {2, 0, 1940, 2048, 104, -1251.0f, 104.4536f, 1.2217f}, // water_1_0020
    {3, 0, 211, 2048, 103, -1251.0f, 102.0103f, 1.2217f}, // water_1_0021
    {2, 0, 1301, 2048, 105, -1251.0f, 104.7853f, 1.2217f}, // water_1_0022
    {3, 0, 841, 2048, 102, -1251.0f, 102.0103f, 1.2217f}, // water_1_0023
    {3, 0, 316, 2048, 103, -1251.0f, 100.7886f, 1.2217f}, // water_1_0024
    {3, 0, 421, 2048, 103, -1251.0f, 102.0103f, 1.2217f}, // water_1_0025
    {2, 0, 764, 2048, 106, -1251.0f, 103.2319f, 1.2217f}, // water_1_0026
    {1, 0, 1269, 2048, 110, -1251.0f, 106.897f, 1.2217f}, // water_1_0027
    {3, 0, 0, 2048, 104, -1251.0f, 100.7886f, 1.2217f}, // water_1_0028
    {2, 0, 872, 2048, 106, -1251.0f, 103.2319f, 1.2217f}, // water_1_0029
    {2, 0, 1408, 2048, 105, -1251.0f, 102.0103f, 1.2217f}, // water_1_0030
    {2, 0, 220, 2048, 107, -1251.0f, 104.4536f, 1.2217f}, // water_1_0031
    {0, 0, 904, 2048, 156, -1251.0f, 102.0103f, 1.2217f}, // water_1_0032
    {2, 0, 329, 2048, 107, -1251.0f, 104.4536f, 1.2217f}, // water_1_0033
    {1, 0, 1939, 2048, 108, -1251.0f, 103.2319f, 1.2217f}, // water_1_0034
    {1, 0, 1717, 2048, 109, -1251.0f, 103.2319f, 1.2217f}, // water_1_0035
    {2, 0, 0, 2048, 108, -1251.0f, 102.0103f, 1.2217f}, // water_1_0036
    {2, 0, 438, 2048, 107, -1251.0f, 104.4536f, 1.2217f}, // water_1_0037
    {1, 0, 1828, 2048, 109, -1251.0f, 108.4503f, 1.2217f}, // water_1_0038
    {2, 0, 110, 2048, 108, -1251.0f, 104.7852f, 1.2217f}, // water_1_0039
    {0, 0, 737, 2048, 165, -1251.0f, 106.897f, 1.2217f}, // water_1_0040
    {2, 0, 547, 2048, 107, -1251.0f, 102.0103f, 1.2217f}, // water_1_0041
    {3, 0, 1458, 2048, 100, -1251.0f, 99.5669f, 1.2217f}, // water_1_0042
    {0, 0, 1219, 2048, 117, -1251.0f, 108.4503f, 1.2217f}, // water_1_0043
    {0, 0, 1931, 2048, 115, -1251.0f, 102.0103f, 1.2217f}, // water_1_0044
    {1, 0, 351, 2048, 114, -1251.0f, 103.6409f, 1.2217f}, // water_1_0045
    {1, 0, 0, 2048, 115, -1251.0f, 104.4536f, 1.2217f}, // water_1_0046
    {0, 0, 1338, 2048, 117, -1251.0f, 104.4536f, 1.2217f}, // water_1_0047
    {0, 0, 1457, 2048, 117, -1251.0f, 104.4536f, 1.2217f}, // water_1_0048
    {1, 0, 117, 2048, 115, -1251.0f, 102.0103f, 1.2217f}, // water_1_0049
    {0, 0, 1576, 2048, 117, -1251.0f, 104.4536f, 1.2217f}, // water_1_0050
    {0, 0, 1695, 2048, 116, -1251.0f, 103.2319f, 1.2217f}, // water_1_0051
    {1, 0, 234, 2048, 115, -1251.0f, 102.0103f, 1.2217f}, // water_1_0052
    {1, 0, 467, 2048, 114, -1251.0f, 103.2319f, 1.2217f}, // water_1_0053
    {0, 0, 1062, 2048, 155, -1251.0f, 104.4536f, 1.2217f}, // water_1_0054
    {0, 0, 555, 2048, 180, -1251.0f, 105.6753f, 1.2217f}, // water_1_0055
    {1, 0, 1156, 2048, 111, -1251.0f, 99.8986f, 1.2217f}, // water_1_0056
    {1, 0, 814, 2048, 112, -1251.0f, 103.2319f, 1.2217f}, // water_1_0057
    {1, 0, 583, 2048, 114, -1251.0f, 106.897f, 1.2217f}, // water_1_0058
    {1, 0, 928, 2048, 112, -1251.0f, 103.2319f, 1.2217f}, // water_1_0059
    {1, 0, 1381, 2048, 110, -1251.0f, 100.7886f, 1.2217f}, // water_1_0060
    {1, 0, 699, 2048, 113, -1251.0f, 104.4536f, 1.2217f}, // water_1_0061
    {1, 0, 1042, 2048, 112, -1251.0f, 104.4536f, 1.2217f}, // water_1_0062
    {1, 0, 1493, 2048, 110, -1251.0f, 102.0103f, 1.2217f}, // water_1_0063
    {1, 0, 1605, 2048, 110, -1251.0f, 102.0103f, 1.2217f}, // water_1_0064
    {3, 0, 526, 2048, 103, -1251.0f, 102.0103f, 1.2217f}, // water_1_0065
    {3, 0, 631, 2048, 103, -1251.0f, 103.2319f, 1.2217f}, // water_1_0066
    {3, 0, 736, 2048, 103, -1251.0f, 102.0103f, 1.2217f}, // water_1_0067
    {2, 0, 1515, 2048, 105, -1251.0f, 102.0103f, 1.2217f}, // water_1_0068
    {4, 0, 100, 2048, 98, -1251.0f, 98.7373f, 1.2217f}, // water_1_0069
    {3, 0, 1048, 2048, 101, -1251.0f, 103.2319f, 1.2217f}, // water_1_0070
    {31, 374, 1763, 133, 152, -66.5f, 76.0f, 1.0f}, // level_world_1_exit_sign
    {14, 1053, 0, 597, 477, -298.5f, 238.5f, 1.0f}, // lv3-1_fg_box_1
    {28, 1642, 1128, 358, 710, -180.0f, 355.0f, 1.0f}, // lv3-1_mg_dock_stilt_small_0001
    {23, 530, 963, 438, 299, -219.0f, 149.0f, 1.0f}, // near_lv3-1_bg_building_sign_tyrus_gardens
    {14, 0, 1578, 519, 456, -259.5f, 228.0f, 1.0f}, // lv3-1_fg_box_3
    {28, 443, 1857, 436, 156, -220.0f, 78.0f, 1.0f}, // lv3-1_mg_dock_ramp-up
    {18, 0, 1384, 1279, 510, -639.5f, 255.0f, 1.0f}, // far_lv3-1_bg_building_macnamara
    {17, 0, 1042, 1624, 396, -812.0f, 196.5f, 1.0f}, // lv3-1_mg_dock_loop
    {10, 0, 567, 2048, 54, -1051.0f, 63.6348f, 1.0264f}, // water_4_0001
    {10, 0, 623, 2048, 54, -1051.0f, 65.6875f, 1.0264f}, // water_4_0002
    {10, 0, 679, 2048, 54, -1051.0f, 63.6348f, 1.0264f}, // water_4_0003
    {10, 0, 228, 2048, 55, -1051.0f, 64.6611f, 1.0264f}, // water_4_0004
    {10, 0, 735, 2048, 54, -1051.0f, 64.6611f, 1.0264f}, // water_4_0005
    {10, 0, 1235, 2048, 52, -1051.0f, 63.6348f, 1.0264f}, // water_4_0006
    {10, 0, 1289, 2048, 52, -1051.0f, 62.6084f, 1.0264f}, // water_4_0007
    {10, 0, 791, 2048, 54, -1051.0f, 63.6348f, 1.0264f}, // water_4_0008
    {9, 0, 1556, 2048, 56, -1051.0f, 62.6084f, 1.0264f}, // water_4_0009
    {10, 0, 285, 2048, 55, -1051.0f, 64.6611f, 1.0264f}, // water_4_0010
    {10, 0, 342, 2048, 55, -1051.0f, 64.6611f, 1.0264f}, // water_4_0011
    {10, 0, 1343, 2048, 52, -1051.0f, 64.6611f, 1.0264f}, // water_4_0012
    {10, 0, 1775, 2048, 51, -1051.0f, 63.6348f, 1.0264f}, // water_4_0013
    {7, 0, 1626, 2048, 67, -1051.0f, 80.408f, 1.0264f}, // water_4_0014
    {10, 0, 1397, 2048, 52, -1051.0f, 63.6348f, 1.0264f}, // water_4_0015
    {10, 0, 847, 2048, 54, -1051.0f, 63.6348f, 1.0264f}, // water_4_0016
    {9, 0, 1614, 2048, 56, -1051.0f, 68.0915f, 1.0264f}, // water_4_0017
    {10, 0, 903, 2048, 54, -1051.0f, 66.7139f, 1.0264f}, // water_4_0018
    {10, 0, 1451, 2048, 52, -1051.0f, 65.0634f, 1.0264f}, // water_4_0019
    {10, 0, 1505, 2048, 52, -1051.0f, 66.7139f, 1.0264f}, // water_4_0020
    {10, 0, 1828, 2048, 51, -1051.0f, 65.0634f, 1.0264f}, // water_4_0021
    {10, 0, 1881, 2048, 51, -1051.0f, 66.7139f, 1.0264f}, // water_4_0022
    {9, 0, 1672, 2048, 56, -1051.0f, 68.1425f, 1.0264f}, // water_4_0023
    {9, 0, 1730, 2048, 56, -1051.0f, 67.7402f, 1.0264f}, // water_4_0024
    {9, 0, 62, 2048, 60, -1051.0f, 69.793f, 1.0264f}, // water_4_0025
    {9, 0, 124, 2048, 60, -1051.0f, 69.793f, 1.0264f}, // water_4_0026
    {9, 0, 609, 2048, 58, -1051.0f, 68.7666f, 1.0264f}, // water_4_0027
    {8, 0, 1578, 2048, 62, -1051.0f, 71.2483f, 1.0264f}, // water_4_0028
    {8, 0, 1127, 2048, 63, -1051.0f, 72.8721f, 1.0264f}, // water_4_0029
    {8, 0, 1192, 2048, 63, -1051.0f, 75.9512f, 1.0264f}, // water_4_0030
    {8, 0, 669, 2048, 64, -1051.0f, 74.9248f, 1.0264f}, // water_4_0031
    {8, 0, 1257, 2048, 63, -1051.0f, 73.8984f, 1.0264f}, // water_4_0032
    {9, 0, 1788, 2048, 56, -1051.0f, 71.8457f, 1.0264f}, // water_4_0033
    {9, 0, 669, 2048, 58, -1051.0f, 72.8721f, 1.0264f}, // water_4_0034
    {9, 0, 729, 2048, 58, -1051.0f, 71.8457f, 1.0264f}, // water_4_0035
    {9, 0, 1263, 2048, 57, -1051.0f, 71.8457f, 1.0264f}, // water_4_0036
    {9, 0, 1846, 2048, 56, -1051.0f, 70.8193f, 1.0264f}, // water_4_0037
    {3, 0, 1151, 2048, 101, -1051.0f, 71.171f, 1.0264f}, // water_4_0038
    {9, 0, 186, 2048, 60, -1051.0f, 68.7666f, 1.0264f}, // water_4_0039
    {8, 0, 735, 2048, 64, -1051.0f, 66.7139f, 1.0264f}, // water_4_0040
    {8, 0, 801, 2048, 64, -1051.0f, 66.7139f, 1.0264f}, // water_4_0041
    {4, 0, 1673, 2048, 95, -1051.0f, 67.7402f, 1.0264f}, // water_4_0042
    {8, 0, 1642, 2048, 62, -1051.0f, 68.1174f, 1.0264f}, // water_4_0043
    {7, 0, 504, 2048, 70, -1051.0f, 70.8193f, 1.0264f}, // water_4_0044
    {9, 0, 1322, 2048, 57, -1051.0f, 66.7139f, 1.0264f}, // water_4_0045
    {9, 0, 1904, 2048, 56, -1051.0f, 64.6611f, 1.0264f}, // water_4_0046
    {9, 0, 1381, 2048, 57, -1051.0f, 67.7402f, 1.0264f}, // water_4_0047
    {9, 0, 789, 2048, 58, -1051.0f, 64.6611f, 1.0264f}, // water_4_0048
    {10, 0, 959, 2048, 54, -1051.0f, 66.7139f, 1.0264f}, // water_4_0049
    {10, 0, 1559, 2048, 52, -1051.0f, 64.6611f, 1.0264f}, // water_4_0050
    {11, 0, 415, 2048, 48, -1051.0f, 62.6084f, 1.0264f}, // water_4_0051
    {11, 0, 465, 2048, 48, -1051.0f, 64.6611f, 1.0264f}, // water_4_0052
    {11, 0, 565, 2048, 47, -1051.0f, 62.6084f, 1.0264f}, // water_4_0053
    {11, 0, 106, 2048, 50, -1051.0f, 66.7139f, 1.0264f}, // water_4_0054
    {10, 0, 1934, 2048, 51, -1051.0f, 64.6611f, 1.0264f}, // water_4_0055
    {11, 0, 262, 2048, 49, -1051.0f, 64.6611f, 1.0264f}, // water_4_0056
    {11, 0, 313, 2048, 49, -1051.0f, 66.7139f, 1.0264f}, // water_4_0057
    {11, 0, 515, 2048, 48, -1051.0f, 62.6084f, 1.0264f}, // water_4_0058
    {10, 0, 1987, 2048, 51, -1051.0f, 64.6611f, 1.0264f}, // water_4_0059
    {11, 0, 158, 2048, 50, -1051.0f, 63.6348f, 1.0264f}, // water_4_0060
    {10, 0, 1613, 2048, 52, -1051.0f, 64.6611f, 1.0264f}, // water_4_0061
    {11, 0, 210, 2048, 50, -1051.0f, 64.6611f, 1.0264f}, // water_4_0062
    {9, 0, 849, 2048, 58, -1051.0f, 71.8457f, 1.0264f}, // water_4_0063
    {11, 0, 0, 2048, 51, -1051.0f, 62.6084f, 1.0264f}, // water_4_0064
    {10, 0, 1125, 2048, 53, -1051.0f, 63.0103f, 1.0264f}, // water_4_0065
    {11, 0, 53, 2048, 51, -1051.0f, 64.6611f, 1.0264f}, // water_4_0066
    {11, 0, 364, 2048, 49, -1051.0f, 64.6611f, 1.0264f}, // water_4_0067
    {10, 0, 1667, 2048, 52, -1051.0f, 65.0634f, 1.0264f}, // water_4_0068
    {10, 0, 1180, 2048, 53, -1051.0f, 65.0124f, 1.0264f}, // water_4_0069
    {10, 0, 1721, 2048, 52, -1051.0f, 66.0897f, 1.0264f}, // water_4_0070
    {25, 0, 0, 2048, 200, -1046.5f, 101.1753f, 1.022f}, // lv3-1_far_harbour_hills_loop
    {32, 0, 675, 513, 751, -256.5f, 677.5f, 1.0f}, // lv3-1_fg_log_2
    {11, 1649, 1541, 107, 413, -53.5f, 206.0f, 1.0f}, // lv3-1_mg_dock_back_beam_0003
    {22, 0, 479, 1819, 722, -909.0f, 360.0f, 1.0f}, // near_lv3-1_bg_building_macnamara
    {29, 650, 974, 605, 701, -302.5f, 350.5f, 1.0f}, // lv3-1_mg_dock_stilt_medium_0002
    {14, 0, 754, 574, 454, -287.0f, 227.0f, 1.0f}, // lv3-1_fg_box_2
    {12, 0, 0, 391, 1393, -195.5f, 697.0f, 1.0f}, // lv3-1_fg_ship-float
    {27, 1712, 1043, 188, 495, -94.0f, 247.5f, 1.0f}, // lv3-1_mg_log_0002
    {18, 801, 0, 1081, 353, -540.5f, 175.0f, 1.0f}, // lv3-1_bg_ocean_harbour_loop
    {17, 1496, 1440, 127, 311, -63.5f, 155.5f, 1.0f}, // lv3-1_mg_dock_back_beam_0002
    {17, 1319, 1957, 172, 62, -86.0f, 31.0f, 1.0f}, // lv3-1_mg_dock_item_algae_0004
    {13, 1053, 1084, 754, 681, -381.5f, 707.5723f, 1.0f}, // lv3-1_fg_triple_log
    {28, 0, 1857, 441, 170, -220.5f, 85.0f, 1.0f}, // lv3-1_mg_dock_item_draped_net_0002
    {12, 393, 0, 174, 1347, -87.0f, 673.5f, 1.0f}, // lv3-1_fg_rope
    {13, 0, 0, 362, 1078, -181.0f, 539.0f, 1.0f}, // lv3-1_fg_ship_mast_0003
    {11, 0, 682, 1766, 402, -883.0f, 201.0f, 1.0f}, // lv3-1_mg_dock_edge
    {18, 0, 0, 383, 1382, -191.5f, 691.0f, 1.0f}, // lv3-1_fg_coiled-wire
    {14, 1652, 0, 373, 454, -186.5f, 226.5f, 1.0f}, // far_lv3-1_bg_building_single_0003
    {27, 826, 1941, 223, 102, -113.0f, 51.0f, 1.0f}, // lv3-1_mg_dock_item_draped_rope
    {11, 0, 614, 2037, 66, -5601.75f, 181.5f, 5.5f}, // lv3-1_bg_ocean_far_loop
    {17, 0, 463, 2045, 577, -1348.7573f, 378.8644f, 1.3178f}, // lv3-1_bg_harbour-start
    {21, 0, 1336, 446, 365, -223.5f, 181.5f, 1.0f}, // lv3-1_mg_barrel_with_shovel
    {12, 1811, 0, 109, 1064, -54.5f, 532.0f, 1.0f}, // lv3-1_fg_hook_1
    {17, 0, 0, 2048, 100, -1024.0f, 50.0f, 1.0f}, // Water_6_background
    {17, 1978, 1042, 44, 460, -22.0f, 230.0f, 1.0f}, // lv3-1_mg_hook_0002
    {26, 0, 1024, 1055, 809, -526.5f, 404.5f, 1.0f}, // lv3-1_mg_stone_step_first
    {19, 0, 0, 1032, 810, -503.5f, 404.0f, 1.0f}, // lv3-1_mg_stone_step_last
    {19, 1650, 314, 390, 443, -195.5f, 221.5f, 1.0f}, // far_lv3-1_bg_building_single_0007
    {19, 0, 1204, 257, 208, -128.5f, 104.0f, 1.0f}, // lv3-1_mg_box_platform_0003
    {27, 0, 366, 1053, 668, -526.0f, 334.0f, 1.0f}, // near_lv3-1_bg_building_bank_mdhr_docks
    {27, 1753, 1540, 245, 196, -122.5f, 98.0f, 1.0f}, // lv3-1_mg_box_platform_0002
    {14, 0, 1210, 568, 366, -284.0f, 297.0f, 1.0f}, // lv3-1_fg_stilts_2
    {23, 0, 963, 528, 307, -262.5f, 153.0f, 1.0f}, // near_lv3-1_bg_building_sign_casino_billboard
    {12, 1922, 0, 108, 1050, -54.0f, 525.0f, 1.0f}, // lv3-1_fg_hook_2
    {11, 1242, 1086, 198, 895, -99.0f, 447.5f, 1.0f}, // lv3-1_fg_ship_mast_0001
    {32, 515, 675, 546, 636, -273.5f, 317.0f, 1.0f}, // near_lv3-1_bg_building_single_0007
    {25, 0, 202, 1760, 1020, -880.0f, 509.0f, 1.0f}, // lv3-1_mg_stone_wall_loop
    {23, 0, 1287, 1074, 391, -536.5f, 342.5f, 1.0f}, // lv3-1_fg_stilts_3
    {17, 0, 1440, 1494, 515, -747.0f, 257.5f, 1.0f}, // lv3-1_far_sky_cloud_0004
    {18, 1281, 1167, 648, 687, -324.0f, 343.5f, 1.0f}, // lv3-1_mg_dock_stilt_medium_0001
    {32, 1490, 1615, 476, 315, -238.0f, 157.5f, 1.0f}, // near_lv3-1_bg_building_sign_car_tuneup
    {19, 1034, 0, 912, 312, -456.0f, 156.0f, 1.0f}, // lv3-1_far_sky_cloud_0005
    {18, 1884, 0, 159, 527, -78.0f, 263.0f, 1.0f}, // lv3-1_mg_dock_front_beam_0001
    {19, 1597, 759, 236, 443, -117.5f, 221.0f, 1.0f}, // lv3-1_mg_dock_front_beam_0004
    {29, 796, 0, 793, 668, -396.5f, 334.0f, 1.0f}, // near_lv3-1_bg_building_single_0004
    {27, 1945, 366, 102, 277, -51.0f, 139.5f, 1.0f}, // lv3-1_mg_dock_stilt_mauve-float
    {24, 1074, 0, 560, 472, -281.0f, 236.0f, 1.0f}, // far_lv3-1_bg_building_single_0004
    {11, 1442, 1086, 205, 730, -102.5f, 365.5f, 1.0f}, // lv3-1_fg_big-hooks
    {23, 0, 0, 1481, 961, -740.0f, 480.5f, 1.0f}, // lv3-1_mg_boat_back
    {31, 0, 325, 2045, 144, -5744.4619f, 404.5f, 5.6181f}, // lv3-1_bg_main_water_loop
    {29, 1257, 670, 605, 427, -304.0f, 213.5f, 1.0f}, // far_lv3-1_bg_building_single_0008
    {32, 0, 1428, 741, 472, -369.5f, 235.5f, 1.0f}, // far_lv3-1_bg_building_bank_mdhr_dock
    {32, 0, 0, 861, 673, -430.5f, 335.5f, 1.0f}, // near_lv3-1_bg_building_single_0008
    {0, 0, 1813, 2048, 116, -1533.5f, 86.1096f, 1.4976f}, // lv3-1_far_harbour_hills_start
    {18, 1281, 1856, 586, 189, -293.0f, 95.0f, 1.0f}, // lv3-1_mg_dock_item_draped_net_0001
    {27, 1753, 1947, 167, 67, -84.5f, 34.0f, 1.0f}, // lv3-1_mg_dock_item_algae_0005
    {23, 1483, 0, 439, 1285, -219.5f, 642.5f, 1.0f}, // lv3-1_fg_beam_0002
    {12, 1242, 1433, 804, 434, -402.5f, 217.0f, 1.0f}, // far_lv3-1_bg_shipping_crate
    {19, 1034, 558, 561, 472, -281.5f, 236.0f, 1.0f}, // far_lv3-1_bg_building_single_0005
    {24, 824, 1377, 426, 422, 314.5f, -37.5f, 1.0f}, // lv3-1_mg_boat_front_mg
    {29, 1822, 1549, 193, 108, -96.5f, 54.5f, 1.0f}, // lv3-1_mg_dock_item_algae_0002
    {22, 0, 1203, 1425, 595, -740.5f, 114.5f, 1.0f}, // lv3-1_mg_boat_front
    {19, 1034, 314, 614, 242, -307.0f, 121.0f, 1.0f}, // lv3-1_far_sky_cloud_0001
    {27, 1512, 1828, 169, 207, -83.5f, 103.5f, 1.0f}, // lv3-1_mg_dock_item_life_preserver
    {25, 0, 1317, 992, 91, -704.5f, 45.5f, 1.0f}, // lv3-1_mg_stone_wall_pegs_02
    {27, 1945, 645, 67, 204, -33.5f, 101.0f, 1.0f}, // lv3-1_mg_dock_stilt_green_float
    {28, 881, 1840, 436, 152, -218.0f, 77.0f, 1.0f}, // lv3-1_mg_dock_ramp_down
    {21, 0, 0, 256, 1334, -128.0f, 667.0f, 1.0f}, // lv3-1_fg_beam_0001
    {23, 1076, 1287, 882, 435, -441.0f, 302.5f, 1.0f}, // lv3-1_fg_stilts_1
    {28, 1319, 1840, 411, 125, -206.0f, 62.5f, 1.0f}, // lv3-1_mg_dock_platform_small
    {27, 1922, 1947, 99, 60, -48.0f, 28.5f, 1.0f}, // lv3-1_mg_dock_item_algae_0006
    {19, 0, 812, 222, 197, -111.0f, 98.5f, 1.0f}, // lv3-1_mg_box_platform_0001
    {28, 1662, 416, 383, 710, -192.0f, 355.0f, 1.0f}, // lv3-1_mg_dock_stilt_small_0002
    {31, 0, 471, 1746, 542, -872.5f, 271.0f, 1.0f}, // near_lv3-1_bg_building_sign_rocky_shoal
    {33, 1505, 998, 433, 292, -216.0f, 146.0f, 1.0f}, // near_lv3-1_bg_building_sign_supermint_gum
    {22, 1821, 479, 197, 517, -98.5f, 258.5f, 1.0f}, // lv3-1_mg_log_0001
    {17, 0, 102, 2047, 359, -2149.635f, 377.0f, 2.1003f}, // near_lv3-1_bg_buildings_wharf
    {31, 0, 1763, 372, 219, -185.5f, 109.5f, 1.0f}, // far_lv3-1_bg_building_sign_casino_billboard
    {27, 0, 0, 2048, 364, -1504.0f, 267.3125f, 1.4688f}, // far_lv3-1_bg_buildings_wharf
    {27, 1920, 851, 56, 181, -28.0f, 91.5f, 1.0f}, // lv3-1_mg_dock_stilt_hanging_star
    {18, 801, 1167, 309, 204, -154.0f, 101.0f, 1.0f}, // far_lv3-1_bg_building_sign_supermint_gum
    {31, 0, 1015, 1586, 746, -793.0f, 373.0f, 1.0f}, // near_lv3-1_bg_building_hotel_acme_shipping
    {28, 1681, 0, 336, 220, -167.5f, 109.0f, 1.0f}, // far_lv3-1_bg_building_sign_car_tuneup
    {0, 0, 312, 2048, 241, -1327.0f, 156.1558f, 1.2959f}, // lv3-1_far_sky_clouds_big_fluffy_loop
    {29, 1591, 0, 417, 590, -208.5f, 295.0f, 1.0f}, // lv3-1_mg_log_triple
    {0, 0, 0, 2048, 310, -2640.0002f, 399.6094f, 2.5781f}, // lv3-1_far_sky-scroll
    {13, 1809, 804, 162, 447, -79.0f, 223.5f, 1.0f}, // lv3-1_mg_dock_front_beam_0003
    {22, 1427, 1203, 522, 643, -260.5f, 321.5f, 1.0f}, // near_lv3-1_bg_building_school
    {18, 801, 355, 1041, 810, -512.5f, 404.0f, 1.0f}, // lv3-1_mg_stone_step_repeat
    {31, 0, 0, 2048, 323, -1645.0008f, 258.6377f, 1.6064f}, // lv3-1_cityscape_loop
    {22, 0, 0, 2048, 477, -1117.0f, 259.6152f, 1.0908f}, // lv3-1_cityscape_start
    {32, 863, 0, 579, 394, -289.5f, 316.0762f, 1.0f}, // lv3-1_fg_stilts_4
    {24, 1636, 0, 386, 471, -194.5f, 234.5f, 1.0f}, // far_lv3-1_bg_building_single_0001
    {24, 0, 0, 1072, 525, -536.0f, 262.5f, 1.0f}, // lv3-1_far_sky_clouds_storm_big
    {26, 0, 0, 1478, 1022, -739.0f, 509.5f, 1.0f}, // lv3-1_mg_stone_wall_final_edge
    {19, 224, 812, 196, 218, -99.5f, 101.0f, 1.0f}, // lv3-1_barnacle_idle_0001
    {19, 0, 1414, 198, 215, -102.5f, 96.0f, 1.0f}, // lv3-1_barnacle_idle_0002
    {19, 200, 1414, 202, 206, -102.5f, 91.0f, 1.0f}, // lv3-1_barnacle_idle_0003
    {19, 422, 812, 218, 192, -112.5f, 76.0f, 1.0f}, // lv3-1_barnacle_idle_0004
    {19, 233, 1032, 228, 167, -119.5f, 49.0f, 1.0f}, // lv3-1_barnacle_idle_0005
    {19, 0, 1032, 231, 164, -120.5f, 34.0f, 1.0f}, // lv3-1_barnacle_idle_0006
    {19, 0, 1631, 213, 181, -107.5f, 67.0f, 1.0f}, // lv3-1_barnacle_attack_0001
    {19, 642, 812, 218, 157, -112.5f, 42.0f, 1.0f}, // lv3-1_barnacle_attack_0002
    {18, 702, 1896, 227, 142, -117.5f, 25.0f, 1.0f}, // lv3-1_barnacle_attack_0003
    {17, 1729, 1885, 229, 128, -118.5f, 12.0f, 1.0f}, // lv3-1_barnacle_attack_0004
    {17, 1496, 1885, 231, 121, -120.5f, 7.0f, 1.0f}, // lv3-1_barnacle_attack_0005
    {19, 642, 971, 217, 213, -114.5f, 98.0f, 1.0f}, // lv3-1_barnacle_attack_0006
    {19, 1835, 759, 180, 243, -84.5f, 127.0f, 1.0f}, // lv3-1_barnacle_attack_0008
    {19, 1835, 1004, 186, 241, -88.5f, 124.016f, 1.0f}, // lv3-1_barnacle_attack_0007
    {18, 1931, 1164, 108, 117, -60.0f, 107.8f, 1.0f}, // lv3-1_urchin_walk_a_0001
    {20, 0, 356, 110, 114, -62.0f, 104.8f, 1.0f}, // lv3-1_urchin_walk_a_0002
    {20, 708, 0, 114, 111, -63.0f, 102.8f, 1.0f}, // lv3-1_urchin_walk_a_0003
    {20, 178, 117, 118, 109, -66.0f, 100.8f, 1.0f}, // lv3-1_urchin_walk_a_0004
    {20, 120, 228, 118, 107, -67.0f, 98.8f, 1.0f}, // lv3-1_urchin_walk_a_0005
    {18, 1931, 1402, 115, 112, -64.0f, 103.8f, 1.0f}, // lv3-1_urchin_walk_a_0006
    {20, 0, 240, 113, 114, -63.0f, 104.8f, 1.0f}, // lv3-1_urchin_walk_a_0007
    {18, 1931, 1283, 108, 117, -60.0f, 107.8f, 1.0f}, // lv3-1_urchin_walk_b_0001
    {20, 940, 0, 110, 114, -62.0f, 104.8f, 1.0f}, // lv3-1_urchin_walk_b_0002
    {20, 824, 0, 114, 111, -63.0f, 102.8f, 1.0f}, // lv3-1_urchin_walk_b_0003
    {20, 0, 129, 118, 109, -66.0f, 100.8f, 1.0f}, // lv3-1_urchin_walk_b_0004
    {19, 862, 920, 120, 105, -69.0f, 96.8f, 1.0f}, // lv3-1_urchin_walk_b_0005
    {18, 1931, 1516, 115, 110, -64.0f, 103.8f, 1.0f}, // lv3-1_urchin_walk_b_0006
    {20, 115, 337, 113, 114, -63.0f, 104.8f, 1.0f}, // lv3-1_urchin_walk_b_0007
    {18, 1931, 1628, 106, 115, -57.0f, 107.8f, 1.0f}, // lv3-1_urchin_turn_a_0001
    {19, 1867, 1942, 123, 106, -61.0f, 96.8f, 1.0f}, // lv3-1_urchin_turn_a_0002
    {19, 601, 1631, 126, 96, -66.0f, 87.8f, 1.0f}, // lv3-1_urchin_turn_a_0003
    {18, 1112, 1259, 130, 89, -65.0f, 79.8f, 1.0f}, // lv3-1_urchin_turn_a_0004
    {19, 1911, 1571, 129, 90, -67.0f, 80.8f, 1.0f}, // lv3-1_urchin_turn_a_0005
    {17, 1496, 1753, 128, 89, -68.0f, 80.8f, 1.0f}, // lv3-1_urchin_turn_a_0006
    {20, 240, 228, 106, 115, -57.0f, 107.8f, 1.0f}, // lv3-1_urchin_turn_b_0001
    {19, 862, 812, 123, 106, -61.0f, 96.8f, 1.0f}, // lv3-1_urchin_turn_b_0002
    {19, 1430, 1032, 126, 94, -66.0f, 85.8f, 1.0f}, // lv3-1_urchin_turn_b_0003
    {18, 1112, 1167, 130, 90, -65.0f, 80.8f, 1.0f}, // lv3-1_urchin_turn_b_0004
    {18, 1126, 1896, 131, 91, -67.0f, 81.7668f, 1.0f}, // lv3-1_urchin_turn_b_0005
    {19, 1911, 1663, 128, 89, -68.0f, 80.8f, 1.0f}, // lv3-1_urchin_turn_b_0006
    {28, 0, 368, 835, 490, -420.97f, 476.4872f, 1.0f}, // lv3-1_crab_smasher_bump_left_0001
    {27, 853, 1396, 848, 430, -428.97f, 418.5f, 1.0f}, // lv3-1_crab_smasher_bump_left_0002
    {28, 841, 0, 838, 414, -423.97f, 397.5f, 1.0f}, // lv3-1_crab_smasher_bump_left_0003
    {28, 0, 0, 839, 366, -420.97f, 356.5f, 1.0f}, // lv3-1_crab_smasher_bump_left_0004
    {27, 1055, 366, 888, 348, -420.97f, 337.5f, 1.0f}, // lv3-1_crab_smasher_bump_left_0005
    {27, 1055, 716, 863, 325, -418.97f, 312.5f, 1.0f}, // lv3-1_crab_smasher_bump_left_0006
    {27, 0, 1036, 857, 321, -404.97f, 311.5f, 1.0f}, // lv3-1_crab_smasher_bump_left_0007
    {28, 837, 753, 823, 326, -401.97f, 310.5f, 1.0f}, // lv3-1_crab_smasher_bump_left_0008
    {29, 0, 1677, 380, 362, -228.0f, 156.0f, 1.0f}, // lv3-1_crab_smasher_effect_0001
    {30, 571, 530, 446, 455, -241.0f, 218.0f, 1.0f}, // lv3-1_crab_smasher_effect_0002
    {30, 0, 0, 569, 543, -285.0f, 255.0f, 1.0f}, // lv3-1_crab_smasher_effect_0003
    {29, 1257, 1099, 563, 589, -287.0f, 295.0f, 1.0f}, // lv3-1_crab_smasher_effect_0004
    {30, 571, 0, 536, 528, -278.0f, 263.0f, 1.0f}, // lv3-1_crab_smasher_effect_0005
    {30, 1109, 0, 527, 520, -276.0f, 250.0f, 1.0f}, // lv3-1_crab_smasher_effect_0006
    {30, 1109, 522, 522, 510, -272.0f, 246.0f, 1.0f}, // lv3-1_crab_smasher_effect_0007
    {29, 0, 331, 786, 320, -398.97f, 309.5f, 1.0f}, // lv3-1_crab_smasher_walk_back_left_0001
    {28, 0, 1197, 802, 329, -399.97f, 316.5f, 1.0f}, // lv3-1_crab_smasher_walk_back_left_0002
    {28, 0, 860, 819, 335, -409.97f, 321.5f, 1.0f}, // lv3-1_crab_smasher_walk_back_left_0003
    {27, 859, 1043, 851, 351, -424.97f, 338.5f, 1.0f}, // lv3-1_crab_smasher_walk_back_left_0004
    {27, 0, 1712, 824, 335, -410.97f, 323.5f, 1.0f}, // lv3-1_crab_smasher_walk_back_left_0005
    {28, 804, 1418, 795, 328, -396.97f, 315.5f, 1.0f}, // lv3-1_crab_smasher_walk_back_left_0006
    {29, 0, 653, 786, 319, -398.97f, 309.5f, 1.0f}, // lv3-1_crab_smasher_walk_left_0001
    {28, 0, 1528, 802, 327, -399.97f, 315.5f, 1.0f}, // lv3-1_crab_smasher_walk_left_0002
    {28, 821, 1081, 819, 335, -409.97f, 321.5632f, 1.0f}, // lv3-1_crab_smasher_walk_left_0003
    {27, 0, 1359, 851, 351, -424.97f, 338.5f, 1.0f}, // lv3-1_crab_smasher_walk_left_0004
    {28, 837, 416, 823, 335, -410.97f, 323.5f, 1.0f}, // lv3-1_crab_smasher_walk_left_0005
    {29, 0, 0, 794, 329, -396.97f, 317.4368f, 1.0f}, // lv3-1_crab_smasher_walk_left_0006
    {43, 0, 1152, 593, 726, -289.5f, 399.0f, 1.0f}, // lv3-1_lobster_idle_0001
    {42, 452, 0, 563, 739, -243.5f, 402.0399f, 1.0f}, // lv3-1_lobster_idle_0002
    {42, 511, 741, 525, 736, -201.5001f, 405.0f, 1.0f}, // lv3-1_lobster_idle_0003
    {41, 1522, 751, 451, 749, -145.4834f, 408.0f, 1.0f}, // lv3-1_lobster_idle_0004
    {42, 1038, 999, 516, 735, -195.5f, 390.0f, 1.0f}, // lv3-1_lobster_idle_0005
    {45, 0, 708, 562, 706, -219.5f, 382.0f, 1.0f}, // lv3-1_lobster_idle_0006
    {45, 1261, 0, 609, 699, -246.5f, 361.0f, 1.0f}, // lv3-1_lobster_idle_0007
    {44, 663, 0, 673, 714, -295.5f, 368.0f, 1.0f}, // lv3-1_lobster_idle_0008
    {46, 434, 701, 668, 695, -303.5f, 365.0001f, 1.0f}, // lv3-1_lobster_idle_0009
    {47, 0, 1372, 659, 675, -308.5f, 361.0f, 1.0f}, // lv3-1_lobster_idle_0010
    {45, 678, 0, 581, 700, -246.5f, 374.0f, 1.0f}, // lv3-1_lobster_idle_0011
    {41, 1522, 0, 519, 749, -199.5f, 404.0f, 1.0f}, // lv3-1_lobster_idle_0012
    {37, 1555, 812, 467, 807, -151.47f, 398.0f, 1.0f}, // lv3-1_lobster_idle_0013
    {37, 1555, 0, 449, 810, -117.5f, 424.0f, 1.0f}, // lv3-1_lobster_idle_0014
    {38, 581, 660, 405, 807, -101.5f, 431.0f, 1.0f}, // lv3-1_lobster_idle_0015
    {40, 634, 653, 469, 768, -148.5f, 419.0f, 1.0f}, // lv3-1_lobster_idle_0016
    {44, 0, 723, 557, 717, -210.5f, 386.0001f, 1.0f}, // lv3-1_lobster_idle_0017
    {41, 0, 744, 603, 757, -253.5f, 377.0f, 1.0f}, // lv3-1_lobster_idle_0018
    {44, 559, 723, 643, 715, -281.5f, 371.0f, 1.0f}, // lv3-1_lobster_idle_0019
    {47, 0, 687, 679, 683, -313.5333f, 357.0399f, 1.0f}, // lv3-1_lobster_idle_0020
    {44, 1338, 0, 689, 710, -318.5076f, 359.0f, 1.0f}, // lv3-1_lobster_idle_0021
    {46, 1122, 694, 671, 690, -310.5f, 356.0f, 1.0f}, // lv3-1_lobster_idle_0022
    {45, 564, 708, 637, 701, -298.5f, 363.0f, 1.0f}, // lv3-1_lobster_idle_0023
    {43, 518, 424, 619, 726, -292.5f, 381.0f, 1.0f}, // lv3-1_lobster_idle_0024
    {48, 0, 1192, 612, 453, -301.5f, 226.0f, 1.0f}, // lv3-1_lobster_idle_splash_0001
    {48, 1314, 0, 647, 468, -308.5332f, 242.0493f, 1.0f}, // lv3-1_lobster_idle_splash_0002
    {45, 1203, 1402, 693, 389, -328.5f, 170.0f, 1.0f}, // lv3-1_lobster_idle_splash_0003
    {43, 1269, 1378, 715, 441, -337.5f, 146.0f, 1.0f}, // lv3-1_lobster_idle_splash_0004
    {43, 518, 0, 731, 422, -333.5f, 140.0f, 1.0f}, // lv3-1_lobster_idle_splash_0005
    {47, 1322, 434, 661, 398, -261.5f, 115.9506f, 1.0f}, // lv3-1_lobster_idle_splash_0006
    {47, 1322, 0, 671, 229, -248.5f, -63.0f, 1.0f}, // lv3-1_lobster_idle_splash_0007
    {42, 1038, 0, 736, 290, -302.5f, 14.0f, 1.0f}, // lv3-1_lobster_idle_splash_0008
    {40, 0, 1569, 766, 375, -323.5333f, 119.9999f, 1.0f}, // lv3-1_lobster_idle_splash_0009
    {42, 0, 1494, 738, 481, -308.5f, 210.9999f, 1.0f}, // lv3-1_lobster_idle_splash_0010
    {47, 1322, 834, 659, 571, -290.5f, 298.0002f, 1.0f}, // lv3-1_lobster_idle_splash_0011
    {45, 0, 1416, 699, 632, -303.5001f, 341.0034f, 1.0f}, // lv3-1_lobster_idle_splash_0012
    {43, 1251, 0, 730, 651, -329.5f, 363.9429f, 1.0f}, // lv3-1_lobster_idle_splash_0013
    {40, 498, 0, 773, 651, -335.5001f, 373.0496f, 1.0f}, // lv3-1_lobster_idle_splash_0014
    {38, 0, 0, 813, 658, -341.5332f, 367.9506f, 1.0f}, // lv3-1_lobster_idle_splash_0015
    {37, 690, 0, 847, 678, -355.4504f, 374.04f, 1.0f}, // lv3-1_lobster_idle_splash_0016
    {36, 678, 881, 871, 681, -357.5f, 379.9373f, 1.0f}, // lv3-1_lobster_idle_splash_0017
    {35, 0, 0, 898, 646, -375.5f, 354.0f, 1.0f}, // lv3-1_lobster_idle_splash_0018
    {37, 826, 1649, 810, 348, -285.5f, 54.0f, 1.0f}, // lv3-1_lobster_idle_splash_0019
    {35, 0, 1615, 858, 380, -318.5383f, 81.9668f, 1.0f}, // lv3-1_lobster_idle_splash_0020
    {49, 0, 0, 599, 401, -319.5f, 116.0f, 1.0f}, // lv3-1_lobster_idle_splash_0021
    {47, 1322, 1407, 657, 455, -317.5494f, 158.0f, 1.0f}, // lv3-1_lobster_idle_splash_0022
    {44, 1769, 1104, 226, 447, -307.4504f, 200.0f, 1.0f}, // lv3-1_lobster_idle_splash_0023
    {42, 1775, 504, 223, 466, -303.5f, 238.0f, 1.0f}, // lv3-1_lobster_idle_splash_0024
    {38, 1473, 1028, 559, 800, -258.5f, 398.0f, 1.0f}, // lv3-1_lobster_tuck_0001
    {38, 988, 224, 583, 802, -265.5f, 382.0f, 1.0f}, // lv3-1_lobster_tuck_0002
    {41, 605, 753, 543, 754, -230.5f, 324.0f, 1.0f}, // lv3-1_lobster_tuck_0003
    {46, 1122, 0, 472, 692, -166.5f, 280.0494f, 1.0f}, // lv3-1_lobster_tuck_0006
    {46, 0, 0, 450, 699, -159.5f, 279.0f, 1.0f}, // lv3-1_lobster_tuck_0007
    {46, 0, 701, 432, 699, -153.5f, 278.0001f, 1.0f}, // lv3-1_lobster_tuck_0008
    {42, 1556, 999, 426, 706, -150.5f, 277.0f, 1.0f}, // lv3-1_lobster_tuck_0009
    {39, 765, 0, 406, 713, -139.5f, 278.0f, 1.0f}, // lv3-1_lobster_tuck_0010
    {39, 0, 802, 512, 796, -221.5f, 420.0f, 1.0f}, // lv3-1_lobster_attack_warning_0001
    {35, 1424, 837, 418, 860, -128.5f, 454.0f, 1.0f}, // lv3-1_lobster_attack_warning_0002
    {35, 0, 648, 540, 889, -198.5f, 486.0f, 1.0f}, // lv3-1_lobster_attack_warning_0003
    {34, 700, 938, 642, 912, -232.5f, 490.0f, 1.0f}, // lv3-1_lobster_attack_warning_0004
    {34, 1344, 901, 695, 893, -241.5f, 482.0f, 1.0f}, // lv3-1_lobster_attack_warning_0005
    {36, 682, 0, 683, 864, -197.5f, 480.0f, 1.0f}, // lv3-1_lobster_attack_warning_0006
    {34, 0, 938, 698, 919, -182.5f, 476.9506f, 1.0f}, // lv3-1_lobster_attack_warning_0007
    {42, 1776, 0, 215, 502, -300.5093f, 316.9999f, 1.0f}, // lv3-1_lobster_attack_warning_splash_0001
    {39, 1787, 658, 223, 555, -302.5293f, 385.0f, 1.0f}, // lv3-1_lobster_attack_warning_splash_0002
    {41, 1150, 753, 365, 691, -310.4999f, 396.0f, 1.0f}, // lv3-1_lobster_attack_warning_splash_0003
    {36, 1551, 840, 398, 716, -333.5f, 408.0f, 1.0f}, // lv3-1_lobster_attack_warning_splash_0004
    {34, 1722, 0, 309, 660, -320.5f, 408.0f, 1.0f}, // lv3-1_lobster_attack_warning_splash_0005
    {35, 1782, 0, 235, 646, -272.5f, 416.0f, 1.0f}, // lv3-1_lobster_attack_warning_splash_0006
    {36, 1785, 0, 238, 603, -286.5f, 380.9753f, 1.0f}, // lv3-1_lobster_attack_warning_splash_0007
    {36, 0, 0, 680, 879, -171.5249f, 476.0f, 1.0f}, // lv3-1_lobster_attack_warning_0008
    {36, 0, 881, 676, 872, -158.5f, 473.0f, 1.0f}, // lv3-1_lobster_attack_warning_0009
    {37, 0, 0, 688, 852, -144.5f, 474.0f, 1.0f}, // lv3-1_lobster_attack_warning_0010
    {37, 845, 680, 708, 819, -191.5f, 423.0f, 1.0f}, // lv3-1_lobster_attack_0001
    {35, 542, 837, 880, 776, -388.5f, 402.0f, 1.0f}, // lv3-1_lobster_attack_0002
    {35, 900, 0, 880, 835, -394.5f, 402.0496f, 1.0f}, // lv3-1_lobster_attack_0003
    {34, 0, 0, 875, 936, -383.5f, 438.0001f, 1.0f}, // lv3-1_lobster_attack_0004
    {34, 877, 0, 843, 899, -377.5f, 430.0f, 1.0f}, // lv3-1_lobster_attack_0005
    {37, 0, 854, 843, 793, -355.5f, 377.0f, 1.0f}, // lv3-1_lobster_attack_0006
    {39, 0, 0, 763, 800, -340.5f, 368.0f, 1.0f}, // lv3-1_lobster_attack_0007
    {40, 1105, 772, 758, 767, -324.5f, 331.0249f, 1.0f}, // lv3-1_lobster_attack_0008
    {50, 439, 848, 379, 333, -454.5f, 109.0f, 1.0f}, // lv3-1_lobster_spark_0001
    {50, 0, 546, 437, 390, -494.5f, 138.0f, 1.0f}, // lv3-1_lobster_spark_0002
    {50, 986, 731, 435, 430, -517.5f, 163.0f, 1.0f}, // lv3-1_lobster_spark_0003
    {50, 537, 394, 447, 452, -532.4819f, 165.0f, 1.0f}, // lv3-1_lobster_spark_0004
    {50, 1079, 265, 485, 464, -568.5f, 182.0f, 1.0f}, // lv3-1_lobster_spark_0005
    {50, 1566, 265, 453, 476, -533.5f, 183.0f, 1.0f}, // lv3-1_lobster_spark_0006
    {41, 764, 0, 756, 751, -324.5f, 331.0249f, 1.0f}, // lv3-1_lobster_trans_to_idle_0001
    {41, 0, 0, 762, 742, -328.5f, 328.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0002
    {39, 1212, 0, 794, 656, -315.5f, 225.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0003
    {42, 1038, 292, 735, 705, -291.5f, 272.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0004
    {39, 514, 802, 696, 794, -278.5001f, 323.9668f, 1.0f}, // lv3-1_lobster_trans_to_idle_0005
    {40, 1273, 0, 631, 770, -239.5f, 361.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0006
    {39, 1212, 658, 573, 789, -189.5249f, 386.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0007
    {40, 0, 0, 496, 785, -142.5f, 401.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0008
    {38, 1573, 224, 466, 776, -138.5f, 410.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0009
    {42, 0, 0, 450, 749, -144.5f, 408.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0010
    {43, 0, 0, 516, 735, -195.5f, 390.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0011
    {44, 1204, 1104, 563, 708, -219.5f, 384.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0012
    {45, 1261, 701, 609, 699, -246.5f, 360.9999f, 1.0f}, // lv3-1_lobster_trans_to_idle_0013
    {46, 452, 0, 668, 694, -303.5f, 365.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0014
    {47, 661, 1372, 659, 675, -308.5f, 361.0f, 1.0f}, // lv3-1_lobster_trans_to_idle_0015
    {36, 678, 1564, 132, 135, -168.5f, -158.9368f, 1.0f}, // lv3-1_lobster_trans_splash_0001
    {38, 792, 1469, 172, 161, -184.5396f, -121.9756f, 1.0f}, // lv3-1_lobster_trans_splash_0002
    {39, 1787, 1215, 195, 186, -213.5f, -98.0f, 1.0f}, // lv3-1_lobster_trans_splash_0003
    {48, 1206, 1746, 603, 229, -248.5f, -63.0f, 1.0f}, // lv3-1_lobster_trans_splash_0004
    {46, 1795, 466, 216, 374, -323.5f, 119.0f, 1.0f}, // lv3-1_lobster_trans_splash_0005
    {36, 1658, 1558, 222, 481, -308.5f, 210.9999f, 1.0f}, // lv3-1_lobster_trans_splash_0006
    {43, 0, 737, 494, 404, -315.5f, -85.0f, 1.0f}, // lv3-1_lobster_emerge_0001
    {50, 542, 0, 535, 392, -357.5f, 4.0f, 1.0f}, // lv3-1_lobster_emerge_0002
    {46, 0, 1402, 679, 605, -377.5f, 221.9667f, 1.0f}, // lv3-1_lobster_emerge_0003
    {47, 0, 0, 552, 685, -384.5f, 205.0002f, 1.0f}, // lv3-1_lobster_emerge_0004
    {42, 0, 751, 509, 741, -330.5f, 291.0f, 1.0f}, // lv3-1_lobster_emerge_0005
    {36, 1367, 0, 416, 838, -231.5f, 392.9508f, 1.0f}, // lv3-1_lobster_emerge_0006
    {38, 988, 1028, 483, 802, -252.5f, 432.0f, 1.0f}, // lv3-1_lobster_emerge_0007
    {38, 0, 660, 579, 810, -281.5f, 425.0001f, 1.0f}, // lv3-1_lobster_emerge_0008
    {40, 0, 787, 632, 780, -288.5f, 408.0f, 1.0f}, // lv3-1_lobster_emerge_0009
    {35, 1844, 1149, 182, 489, -246.4751f, 252.0f, 1.0f}, // lv3-1_lobster_attack_warning_splash_0008
    {35, 1844, 648, 167, 499, -258.5249f, 257.0f, 1.0f}, // lv3-1_lobster_attack_warning_splash_0009
    {36, 1882, 1558, 124, 385, -243.5f, 266.0f, 1.0f}, // lv3-1_lobster_attack_warning_splash_0010
    {49, 456, 1281, 557, 214, -281.5001f, -107.0f, 1.0f}, // lv3-1_lobster_emerge_splash_behind_0001
    {49, 0, 1530, 560, 300, -273.5f, -15.0f, 1.0f}, // lv3-1_lobster_emerge_splash_behind_0002
    {48, 1206, 1412, 607, 332, -327.5f, 27.0f, 1.0f}, // lv3-1_lobster_emerge_splash_behind_0003
    {48, 657, 0, 655, 336, -339.5f, 47.0f, 1.0f}, // lv3-1_lobster_emerge_splash_behind_0004
    {42, 740, 1736, 727, 291, -372.5f, 54.0f, 1.0f}, // lv3-1_lobster_emerge_splash_behind_0005
    {39, 0, 1737, 768, 253, -393.4999f, 58.0f, 1.0f}, // lv3-1_lobster_emerge_splash_behind_0006
    {38, 988, 0, 805, 222, -410.5f, 52.0f, 1.0f}, // lv3-1_lobster_emerge_splash_behind_0007
    {37, 0, 1649, 824, 237, -414.5f, 40.0f, 1.0f}, // lv3-1_lobster_emerge_splash_behind_0008
    {36, 0, 1755, 830, 234, -417.5f, 29.0f, 1.0f}, // lv3-1_lobster_emerge_splash_behind_0009
    {35, 860, 1699, 850, 261, -429.5f, 48.0f, 1.0f}, // lv3-1_lobster_emerge_splash_behind_0010
    {36, 832, 1564, 824, 279, -435.5f, 45.0f, 1.0f}, // lv3-1_lobster_emerge_splash_behind_0011
    {50, 0, 298, 535, 246, -219.5f, -109.0f, 1.0f}, // lv3-1_lobster_emerge_splash_front_0001
    {49, 562, 1497, 555, 263, -254.5f, -40.0f, 1.0f}, // lv3-1_lobster_emerge_splash_front_0002
    {48, 0, 1647, 609, 310, -318.5f, 8.0f, 1.0f}, // lv3-1_lobster_emerge_splash_front_0003
    {46, 1104, 1386, 675, 302, -341.5f, 20.0f, 1.0f}, // lv3-1_lobster_emerge_splash_front_0004
    {44, 0, 1442, 703, 266, -367.5f, 17.0f, 1.0f}, // lv3-1_lobster_emerge_splash_front_0005
    {41, 0, 1509, 740, 255, -382.5f, 10.0f, 1.0f}, // lv3-1_lobster_emerge_splash_front_0006
    {41, 1150, 1502, 748, 264, -384.5f, 9.0f, 1.0f}, // lv3-1_lobster_emerge_splash_front_0007
    {39, 1212, 1449, 778, 286, -412.5f, 2.0f, 1.0f}, // lv3-1_lobster_emerge_splash_front_0008
    {38, 0, 1472, 790, 438, -412.5f, 146.0f, 1.0f}, // lv3-1_lobster_emerge_splash_front_0009
    {34, 789, 1852, 782, 185, -414.5f, -120.0f, 1.0f}, // lv3-1_lobster_emerge_splash_front_0010
    {34, 0, 1859, 787, 117, -420.5f, -200.0f, 1.0f}, // lv3-1_lobster_emerge_splash_front_0011
    {24, 824, 943, 282, 432, -152.5286f, 193.5f, 1.0f}, // lv3-1_buoy_0001
    {24, 1576, 944, 288, 440, -155.5f, 200.5f, 1.0f}, // lv3-1_buoy_0002
    {24, 1576, 1386, 284, 440, -154.5f, 204.5f, 1.0f}, // lv3-1_buoy_0003
    {24, 0, 943, 270, 446, -142.5f, 212.5f, 1.0f}, // lv3-1_buoy_0004
    {24, 1317, 938, 257, 459, -129.5f, 228.5f, 1.0f}, // lv3-1_buoy_0005
    {24, 1074, 474, 241, 467, -113.5f, 238.5f, 1.0f}, // lv3-1_buoy_0006
    {24, 1636, 473, 220, 469, -96.5f, 243.5f, 1.0f}, // lv3-1_buoy_0007
    {24, 1317, 474, 240, 462, -98.5f, 232.5f, 1.0f}, // lv3-1_buoy_0008
    {24, 0, 1399, 254, 456, -95.5f, 221.5f, 1.0f}, // lv3-1_buoy_0009
    {24, 256, 1399, 268, 446, -95.5f, 208.5f, 1.0f}, // lv3-1_buoy_0010
    {24, 272, 943, 274, 441, -100.5f, 200.5f, 1.0f}, // lv3-1_buoy_0011
    {24, 548, 943, 274, 434, -97.5f, 194.5f, 1.0f}, // lv3-1_buoy_0012
    {24, 526, 1399, 275, 436, -98.5f, 193.5f, 1.0f}, // lv3-1_buoy_0013
    {56, 0, 622, 449, 618, -220.5f, 354.5f, 1.0f}, // lv3-1_octopus_idle_0001
    {56, 0, 1242, 445, 615, -219.5f, 353.5f, 1.0f}, // lv3-1_octopus_idle_0002
    {56, 1491, 0, 442, 595, -219.5f, 354.5f, 1.0f}, // lv3-1_octopus_idle_0003
    {55, 1290, 1797, 65, 60, -35.5f, 341.5f, 1.0f}, // lv3-1_octopus_idle_gem_blue_0001
    {56, 996, 1820, 63, 60, -34.5f, 342.5f, 1.0f}, // lv3-1_octopus_idle_gem_blue_0002
    {56, 996, 1882, 60, 60, -33.5f, 342.5f, 1.0f}, // lv3-1_octopus_idle_gem_blue_0003
    {54, 724, 1980, 65, 61, -35.5f, 343.5f, 1.0f}, // lv3-1_octopus_idle_gem_pink_0001
    {55, 1357, 1797, 63, 61, -34.5f, 343.5f, 1.0f}, // lv3-1_octopus_idle_gem_pink_0002
    {56, 996, 1944, 60, 60, -33.5f, 342.5f, 1.0f}, // lv3-1_octopus_idle_gem_pink_0003
    {51, 941, 818, 452, 802, -231.5f, 405.5f, 1.0f}, // lv3-1_octopus_head_shoot_blue_0001
    {51, 481, 830, 458, 816, -228.5f, 411.5f, 1.0f}, // lv3-1_octopus_head_shoot_blue_0002
    {51, 0, 830, 479, 827, -238.5f, 405.5f, 1.0f}, // lv3-1_octopus_head_shoot_blue_0003
    {52, 898, 0, 430, 738, -204.5f, 411.5f, 1.0f}, // lv3-1_octopus_head_shoot_blue_0004
    {52, 0, 746, 430, 744, -204.5f, 416.5001f, 1.0f}, // lv3-1_octopus_head_shoot_blue_0005
    {51, 1396, 0, 431, 745, -204.5f, 418.5f, 1.0f}, // lv3-1_octopus_head_shoot_blue_0006
    {52, 432, 746, 463, 740, -227.5f, 421.5f, 1.0f}, // lv3-1_octopus_head_shoot_blue_0007
    {53, 670, 1296, 470, 667, -237.5f, 354.4839f, 1.0f}, // lv3-1_octopus_head_shoot_blue_0008
    {55, 737, 1272, 468, 629, -242.5f, 355.4367f, 1.0f}, // lv3-1_octopus_head_shoot_blue_0009
    {54, 1541, 637, 473, 634, -241.5f, 354.484f, 1.0f}, // lv3-1_octopus_head_shoot_blue_0010
    {54, 0, 0, 468, 662, -234.5f, 355.5f, 1.0f}, // lv3-1_octopus_head_shoot_blue_0011
    {51, 942, 0, 452, 802, -231.5f, 405.5f, 1.0f}, // lv3-1_octopus_head_shoot_pink_0001
    {51, 482, 0, 458, 816, -228.4506f, 411.5f, 1.0f}, // lv3-1_octopus_head_shoot_pink_0002
    {51, 0, 0, 480, 828, -239.5f, 405.5001f, 1.0f}, // lv3-1_octopus_head_shoot_pink_0003
    {52, 897, 742, 430, 740, -204.5f, 413.5f, 1.0f}, // lv3-1_octopus_head_shoot_pink_0004
    {52, 0, 0, 431, 744, -204.519f, 416.5001f, 1.0f}, // lv3-1_octopus_head_shoot_pink_0005
    {51, 1396, 747, 430, 745, -204.5f, 418.5f, 1.0f}, // lv3-1_octopus_head_shoot_pink_0006
    {52, 433, 0, 463, 740, -227.5f, 421.5f, 1.0f}, // lv3-1_octopus_head_shoot_pink_0007
    {53, 1142, 1296, 469, 667, -235.4617f, 354.484f, 1.0f}, // lv3-1_octopus_head_shoot_pink_0008
    {55, 973, 639, 467, 629, -242.5f, 355.5f, 1.0f}, // lv3-1_octopus_head_shoot_pink_0009
    {55, 0, 1281, 473, 634, -241.5f, 354.5f, 1.0f}, // lv3-1_octopus_head_shoot_pink_0010
    {54, 0, 664, 466, 662, -234.5f, 355.5f, 1.0f}, // lv3-1_octopus_head_shoot_pink_0011
    {51, 1995, 883, 53, 48, -30.5f, 336.5f, 1.0f}, // lv3-1_octopus_idle_gem_blue_shine_a_0001
    {51, 1080, 1647, 27, 42, -15.5f, 338.5f, 1.0f}, // lv3-1_octopus_idle_gem_blue_shine_a_0002
    {51, 2017, 1491, 30, 43, -17.5f, 337.5f, 1.0f}, // lv3-1_octopus_idle_gem_blue_shine_a_0003
    {55, 1722, 1995, 55, 34, -31.5f, 321.5f, 1.0f}, // lv3-1_octopus_idle_gem_blue_shine_a_0004
    {51, 1995, 933, 52, 49, -29.5f, 336.5f, 1.0f}, // lv3-1_octopus_idle_gem_pink_shine_a_0001
    {51, 2017, 1536, 29, 42, -17.5f, 338.5f, 1.0f}, // lv3-1_octopus_idle_gem_pink_shine_a_0002
    {51, 2017, 1580, 28, 41, -15.5f, 337.5f, 1.0f}, // lv3-1_octopus_idle_gem_pink_shine_a_0003
    {55, 1779, 1995, 54, 34, -30.5f, 321.5f, 1.0f}, // lv3-1_octopus_idle_gem_pink_shine_a_0004
    {51, 1999, 443, 49, 46, -26.5f, 334.5f, 1.0f}, // lv3-1_octopus_idle_gem_blue_shine_b_0001
    {51, 579, 1888, 56, 19, -30.5f, 321.5f, 1.0f}, // lv3-1_octopus_idle_gem_blue_shine_b_0002
    {51, 1999, 541, 43, 43, -29.5f, 339.5f, 1.0f}, // lv3-1_octopus_idle_gem_blue_shine_b_0003
    {51, 1995, 984, 51, 46, -28.5f, 334.5f, 1.0f}, // lv3-1_octopus_idle_gem_pink_shine_b_0001
    {51, 637, 1888, 56, 19, -29.5f, 321.5f, 1.0f}, // lv3-1_octopus_idle_gem_pink_shine_b_0002
    {51, 1999, 491, 45, 48, -29.5f, 342.5f, 1.0f}, // lv3-1_octopus_idle_gem_pink_shine_b_0003
    {62, 322, 338, 328, 286, -206.0f, 36.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0006
    {62, 0, 695, 333, 318, -202.0491f, 55.9999f, 1.0f}, // lv3-1_octopus_tentacle_back_0007
    {62, 0, 0, 300, 348, -179.0f, 83.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0008
    {61, 771, 1488, 288, 361, -150.0f, 101.0493f, 1.0f}, // lv3-1_octopus_tentacle_back_0009
    {61, 1672, 395, 265, 388, -122.0f, 113.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0010
    {61, 1672, 0, 232, 393, -91.0f, 127.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0011
    {55, 1207, 1270, 198, 404, -59.0f, 140.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0012
    {51, 1109, 1622, 176, 424, -40.0f, 142.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0013
    {51, 1829, 443, 168, 438, -30.0f, 143.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0014
    {51, 1828, 883, 165, 436, -32.0f, 142.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0015
    {53, 1877, 1273, 161, 432, -30.0f, 143.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0016
    {51, 1829, 0, 181, 441, -34.9508f, 135.0002f, 1.0f}, // lv3-1_octopus_tentacle_back_0017
    {54, 1808, 0, 191, 427, -40.0f, 120.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0018
    {60, 1842, 1349, 206, 391, -39.0f, 89.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0019
    {61, 1061, 1512, 243, 357, -44.0f, 51.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0020
    {62, 543, 0, 251, 324, -40.0f, -5.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0021
    {62, 548, 1524, 269, 253, -42.0f, -62.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0022
    {59, 1692, 1803, 299, 194, -61.0f, -130.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0023
    {59, 1358, 1803, 332, 135, -93.0f, -220.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0024
    {62, 769, 1779, 265, 265, -113.0f, -84.9366f, 1.0f}, // lv3-1_octopus_tentacle_back_0001
    {62, 560, 1305, 265, 202, -138.0f, -121.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0002
    {62, 275, 1305, 283, 217, -176.0f, -64.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0003
    {62, 0, 1649, 298, 246, -193.0f, -14.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0004
    {62, 335, 626, 305, 270, -203.9507f, 16.0f, 1.0f}, // lv3-1_octopus_tentacle_back_0005
    {61, 774, 1092, 395, 394, -184.0f, 40.0f, 1.0f}, // lv3-1_octopus_tentacle_0001
    {60, 863, 1752, 390, 295, -221.0f, -20.0f, 1.0f}, // lv3-1_octopus_tentacle_0002
    {61, 850, 771, 419, 319, -277.0f, 66.0f, 1.0f}, // lv3-1_octopus_tentacle_0003
    {56, 1061, 1676, 444, 364, -303.0f, 143.0f, 1.0f}, // lv3-1_octopus_tentacle_0004
    {60, 1387, 1349, 453, 401, -317.0f, 188.0f, 1.0f}, // lv3-1_octopus_tentacle_0005
    {60, 467, 0, 487, 421, -322.0f, 215.0f, 1.0f}, // lv3-1_octopus_tentacle_0006
    {59, 1014, 1309, 492, 472, -316.0f, 247.0f, 1.0f}, // lv3-1_octopus_tentacle_0007
    {58, 1580, 1400, 443, 513, -282.0f, 285.0f, 1.0f}, // lv3-1_octopus_tentacle_0008
    {57, 1596, 1136, 424, 535, -238.0f, 315.0f, 1.0f}, // lv3-1_octopus_tentacle_0009
    {57, 0, 594, 390, 576, -195.0f, 332.0f, 1.0f}, // lv3-1_octopus_tentacle_0010
    {56, 1591, 597, 342, 584, -149.0f, 352.9371f, 1.0f}, // lv3-1_octopus_tentacle_0011
    {55, 1738, 0, 290, 601, -103.0f, 373.0f, 1.0f}, // lv3-1_octopus_tentacle_0012
    {55, 475, 1281, 260, 633, -77.0f, 378.0f, 1.0f}, // lv3-1_octopus_tentacle_0013
    {54, 0, 1328, 246, 651, -60.0f, 377.0f, 1.0f}, // lv3-1_octopus_tentacle_0014
    {54, 468, 664, 245, 650, -63.0f, 378.0f, 1.0f}, // lv3-1_octopus_tentacle_0015
    {54, 1300, 646, 239, 642, -60.0f, 377.0f, 1.0f}, // lv3-1_octopus_tentacle_0016
    {53, 1613, 1273, 262, 655, -65.0f, 367.0f, 1.0f}, // lv3-1_octopus_tentacle_0017
    {54, 1527, 0, 279, 635, -74.0f, 343.0f, 1.0f}, // lv3-1_octopus_tentacle_0018
    {56, 1656, 1183, 302, 581, -73.0f, 296.0496f, 1.0f}, // lv3-1_octopus_tentacle_0019
    {57, 1686, 0, 361, 533, -81.0f, 242.0496f, 1.0f}, // lv3-1_octopus_tentacle_0020
    {57, 1652, 588, 371, 478, -74.0f, 154.0f, 1.0f}, // lv3-1_octopus_tentacle_0021
    {61, 1271, 771, 399, 374, -77.0f, 70.0f, 1.0f}, // lv3-1_octopus_tentacle_0022
    {57, 1596, 1673, 443, 287, -106.0f, -30.0f, 1.0f}, // lv3-1_octopus_tentacle_0023
    {56, 504, 1820, 490, 196, -154.0001f, -167.0f, 1.0f}, // lv3-1_octopus_tentacle_0024
    {51, 941, 1622, 85, 21, -32.5f, 8.5f, 1.0f}, // lv3-1_octopus_splash_b_back_0005
    {51, 1028, 1622, 74, 23, -12.5f, 3.5f, 1.0f}, // lv3-1_octopus_splash_b_back_0006
    {54, 245, 1981, 199, 35, -114.5f, 8.5f, 1.0f}, // lv3-1_octopus_splash_b_back_0007
    {51, 1828, 1441, 212, 48, -115.5f, 18.5f, 1.0f}, // lv3-1_octopus_splash_b_back_0008
    {53, 358, 1961, 306, 66, -175.5f, 21.5f, 1.0f}, // lv3-1_octopus_splash_b_back_0010
    {53, 974, 1965, 303, 64, -172.5f, 28.5f, 1.0f}, // lv3-1_octopus_splash_b_back_0011
    {53, 0, 1965, 356, 67, -190.5f, 36.5f, 1.0f}, // lv3-1_octopus_splash_b_back_0012
    {52, 834, 1960, 361, 59, -198.5f, 39.5f, 1.0f}, // lv3-1_octopus_splash_b_back_0013
    {52, 457, 1961, 375, 56, -204.5f, 45.5f, 1.0f}, // lv3-1_octopus_splash_b_back_0015
    {53, 1279, 1965, 246, 69, -155.5f, -8.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0001
    {54, 1728, 1933, 271, 92, -176.5f, 3.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0002
    {58, 1427, 1932, 331, 92, -183.5f, 17.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0004
    {58, 514, 453, 347, 101, -195.5f, 13.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0005
    {58, 1058, 1932, 367, 110, -197.5f, 16.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0006
    {57, 0, 1928, 384, 101, -205.4998f, 19.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0007
    {53, 1613, 1930, 415, 110, -225.5f, 16.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0009
    {54, 1287, 1941, 439, 100, -231.5f, 11.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0010
    {52, 0, 1961, 455, 86, -235.5f, 13.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0011
    {54, 818, 1941, 467, 92, -241.5f, 15.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0012
    {51, 593, 1648, 485, 109, -256.5f, 9.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0014
    {55, 737, 1903, 467, 118, -236.5f, 11.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0015
    {55, 0, 1917, 477, 126, -239.5f, 5.5f, 1.0f}, // lv3-1_octopus_splash_b_front_0016
    {51, 0, 1769, 577, 139, -286.5f, 100.5f, 1.0f}, // lv3-1_octopus_splash_a_0012
    {51, 0, 1659, 591, 108, -296.5f, 61.5f, 1.0f}, // lv3-1_octopus_splash_a_0013
    {59, 1014, 1803, 342, 135, -178.5f, 56.5f, 1.0f}, // lv3-1_octopus_splash_a_0001
    {59, 1003, 1023, 359, 160, -183.5f, 84.5f, 1.0f}, // lv3-1_octopus_splash_a_0002
    {57, 0, 1744, 417, 182, -206.5f, 91.5f, 1.0f}, // lv3-1_octopus_splash_a_0003
    {56, 1507, 1766, 433, 199, -215.5f, 93.5f, 1.0f}, // lv3-1_octopus_splash_a_0004
    {56, 0, 1859, 502, 158, -246.5f, 108.5f, 1.0f}, // lv3-1_octopus_splash_a_0006
    {55, 1207, 1873, 513, 155, -248.5f, 113.5f, 1.0f}, // lv3-1_octopus_splash_a_0007
    {51, 579, 1769, 528, 117, -256.5f, 114.5f, 1.0f}, // lv3-1_octopus_splash_a_0008
    {51, 559, 1910, 538, 120, -258.5f, 109.5f, 1.0f}, // lv3-1_octopus_splash_a_0009
    {51, 0, 1910, 557, 133, -275.5f, 103.5f, 1.0f}, // lv3-1_octopus_splash_a_0011
    {54, 446, 1980, 192, 40, -90.5f, 120.5f, 1.0f}, // lv3-1_octopus_head_squish_0001
    {54, 1808, 557, 224, 43, -101.5f, 117.5f, 1.0f}, // lv3-1_octopus_head_squish_0002
    {54, 0, 1981, 243, 44, -113.5f, 110.5f, 1.0f}, // lv3-1_octopus_head_squish_0003
    {53, 666, 2009, 259, 33, -122.5f, 108.5f, 1.0f}, // lv3-1_octopus_head_squish_0004
    {53, 666, 1965, 306, 42, -153.5f, 107.5f, 1.0f}, // lv3-1_octopus_head_squish_0005
    {61, 850, 439, 352, 310, -163.5f, 106.4509f, 1.0f}, // lv3-1_octopus_wince_0002
    {60, 1610, 1752, 352, 291, -164.5f, 88.5f, 1.0f}, // lv3-1_octopus_wince_0001
    {61, 1568, 1466, 350, 291, -163.5f, 88.5f, 1.0f}, // lv3-1_octopus_wince_0003
    {56, 0, 0, 352, 620, -164.5f, 417.4506f, 1.0f}, // lv3-1_octopus_wince_0004
    {61, 1538, 1171, 350, 293, -163.5f, 89.5f, 1.0f}, // lv3-1_octopus_wince_0005
    {55, 621, 639, 350, 631, -163.5f, 428.5f, 1.0f}, // lv3-1_octopus_wince_0006
    {60, 1255, 1752, 353, 292, -164.5f, 89.5f, 1.0f}, // lv3-1_octopus_wince_0007
    {61, 864, 1871, 199, 103, -100.0f, 34.0f, 1.0f}, // lv3-1_clam_spin_0001
    {60, 0, 1915, 202, 119, -106.0f, 44.0f, 1.0f}, // lv3-1_clam_spin_0002
    {62, 0, 1897, 195, 116, -95.0f, 29.0f, 1.0f}, // lv3-1_clam_spin_0005
    {60, 204, 1915, 201, 115, -102.0f, 25.0f, 1.0f}, // lv3-1_clam_spin_0006
    {59, 206, 1920, 203, 119, -106.0f, 23.0f, 1.0f}, // lv3-1_clam_spin_0007
    {60, 644, 1277, 202, 113, -102.0f, 17.0f, 1.0f}, // lv3-1_clam_spin_0008
    {62, 335, 898, 196, 104, -98.0f, 10.0f, 1.0f}, // lv3-1_clam_spin_0009
    {62, 642, 626, 195, 101, -94.0f, 13.0f, 1.0f}, // lv3-1_clam_spin_0010
    {60, 1856, 1238, 190, 104, -88.0f, 14.0f, 1.0f}, // lv3-1_clam_spin_0011
    {62, 753, 978, 190, 113, -89.0f, 26.0f, 1.0f}, // lv3-1_clam_spin_0012
    {61, 1065, 1871, 196, 110, -90.0f, 26.0f, 1.0f}, // lv3-1_clam_spin_0013
    {60, 608, 1910, 199, 112, -94.0084f, 31.0f, 1.0f}, // lv3-1_clam_spin_0014
    {62, 577, 1105, 195, 108, -91.0f, 32.0f, 1.0f}, // lv3-1_clam_spin_0015
    {59, 1430, 1940, 200, 100, -96.0f, 30.0f, 1.0f}, // lv3-1_clam_spin_0016
    {59, 1227, 1940, 201, 99, -102.0f, 36.0f, 1.0f}, // lv3-1_clam_attack_0001
    {62, 838, 729, 193, 106, -104.9917f, 46.0f, 1.0f}, // lv3-1_clam_attack_0002
    {62, 796, 185, 186, 112, -105.0f, 51.0f, 1.0f}, // lv3-1_clam_attack_0003
    {62, 984, 151, 179, 117, -105.9668f, 51.9573f, 1.0f}, // lv3-1_clam_attack_0004
    {62, 577, 898, 174, 205, -104.0f, 83.0f, 1.0f}, // lv3-1_clam_attack_0005
    {60, 1870, 739, 176, 208, -102.0f, 84.0f, 1.0f}, // lv3-1_clam_attack_0006
    {62, 652, 326, 192, 157, -99.0f, 70.0f, 1.0f}, // lv3-1_clam_attack_0007
    {59, 1218, 1185, 206, 114, -100.0f, 39.0f, 1.0f}, // lv3-1_clam_attack_0008
    {59, 1014, 1940, 211, 107, -99.0f, 37.0f, 1.0f}, // lv3-1_clam_attack_0009
    {55, 1722, 1873, 215, 120, -104.0f, 39.0f, 1.0f}, // lv3-1_clam_spin_fast_0001
    {58, 1760, 1915, 214, 123, -110.0f, 45.0f, 1.0f}, // lv3-1_clam_spin_fast_0002
    {54, 1808, 429, 230, 126, -113.0f, 39.0f, 1.0f}, // lv3-1_clam_spin_fast_0003
    {51, 1828, 1321, 220, 118, -108.9998f, 23.0001f, 1.0f}, // lv3-1_clam_spin_fast_0004
    {55, 479, 1916, 217, 129, -106.9865f, 31.0f, 1.0f}, // lv3-1_clam_spin_fast_0005
    {59, 0, 1920, 204, 113, -102.0f, 23.0f, 1.0f}, // lv3-1_clam_spin_fast_0006
    {55, 1207, 1676, 217, 119, -104.0f, 34.0f, 1.0f}, // lv3-1_clam_spin_fast_0007
    {59, 1003, 1185, 213, 115, -104.0f, 38.0f, 1.0f}, // lv3-1_clam_spin_fast_0008
    {60, 407, 1915, 199, 123, -95.0f, 45.0f, 1.0f}, // lv3-1_clam_spin_0003
    {62, 753, 853, 193, 123, -94.0f, 40.0f, 1.0f}, // lv3-1_clam_spin_0004
    {31, 1588, 1015, 351, 545, -202.5f, 275.5f, 1.0f}, // lv3-1_tentacle_platform_a_0001
    {32, 1063, 396, 356, 537, -205.5f, 269.5f, 1.0f}, // lv3-1_tentacle_platform_a_0002
    {33, 0, 0, 353, 529, -204.5f, 267.5f, 1.0f}, // lv3-1_tentacle_platform_a_0003
    {32, 1421, 546, 365, 536, -206.5491f, 260.4368f, 1.0f}, // lv3-1_tentacle_platform_a_0004
    {33, 0, 531, 365, 527, -203.5f, 256.5f, 1.0f}, // lv3-1_tentacle_platform_a_0005
    {33, 0, 1060, 365, 518, -202.5f, 253.5f, 1.0f}, // lv3-1_tentacle_platform_a_0006
    {33, 1436, 0, 374, 503, -207.5f, 249.5f, 1.0f}, // lv3-1_tentacle_platform_a_0007
    {33, 355, 0, 360, 523, -208.5f, 266.5f, 1.0f}, // lv3-1_tentacle_platform_b_0001
    {33, 1075, 0, 359, 511, -207.5f, 267.5f, 1.0f}, // lv3-1_tentacle_platform_b_0002
    {32, 1444, 0, 364, 544, -210.5f, 266.5f, 1.0f}, // lv3-1_tentacle_platform_b_0003
    {32, 1125, 1084, 363, 535, -212.4504f, 269.5f, 1.0f}, // lv3-1_tentacle_platform_b_0004
    {33, 717, 0, 356, 518, -206.5f, 267.4508f, 1.0f}, // lv3-1_tentacle_platform_b_0005
    {32, 1490, 1084, 365, 529, -210.5293f, 267.5f, 1.0f}, // lv3-1_tentacle_platform_b_0006
    {32, 743, 1313, 380, 544, -206.5f, 263.5f, 1.0f}, // lv3-1_tentacle_platform_c_0001
    {33, 1436, 505, 395, 491, -208.5f, 259.5f, 1.0f}, // lv3-1_tentacle_platform_c_0002
    {33, 1097, 998, 406, 479, -208.47f, 254.5f, 1.0f}, // lv3-1_tentacle_platform_c_0003
    {33, 717, 520, 378, 482, -207.5f, 255.5f, 1.0f}, // lv3-1_tentacle_platform_c_0004
    {31, 1588, 1562, 414, 485, -208.5f, 255.5f, 1.0f}, // lv3-1_tentacle_platform_c_0005
    {52, 1329, 984, 713, 490, -359.0f, 158.0f, 1.0f}, // lv3-1_rock_a_0001
    {52, 1330, 491, 715, 491, -362.0f, 158.0f, 1.0f}, // lv3-1_rock_a_0002
    {52, 1330, 0, 717, 489, -364.0f, 157.0f, 1.0f}, // lv3-1_rock_a_0003
    {54, 818, 1297, 534, 642, -300.0f, 337.0248f, 1.0f}, // lv3-1_rock_b_0001
    {54, 1354, 1290, 538, 641, -300.0f, 336.0f, 1.0f}, // lv3-1_rock_b_0002
    {55, 0, 0, 541, 640, -300.0f, 337.0001f, 1.0f}, // lv3-1_rock_b_0003
    {56, 1061, 1206, 593, 468, -305.0f, 161.0665f, 1.0f}, // lv3-1_rock_c_0001
    {52, 598, 1488, 594, 470, -303.0f, 162.0f, 1.0f}, // lv3-1_rock_c_0002
    {52, 0, 1492, 596, 467, -305.0f, 161.0f, 1.0f}, // lv3-1_rock_c_0003
    {13, 1742, 804, 64, 136, -34.5f, 65.5f, 1.0f}, // level_coin_0001
    {13, 1973, 276, 67, 135, -36.5f, 64.5f, 1.0f}, // level_coin_0002
    {11, 1950, 1242, 71, 138, -38.5f, 66.5f, 1.0f}, // level_coin_0003
    {13, 1960, 0, 78, 136, -40.5f, 65.5f, 1.0f}, // level_coin_0004
    {11, 1950, 962, 86, 138, -43.5f, 66.5f, 1.0f}, // level_coin_0005
    {11, 1950, 682, 89, 138, -45.5f, 66.5f, 1.0f}, // level_coin_0006
    {13, 1942, 1903, 92, 136, -48.5f, 64.5f, 1.0f}, // level_coin_0007
    {15, 1379, 716, 92, 136, -48.5f, 65.5f, 1.0f}, // level_coin_0008
    {11, 1950, 1382, 98, 137, -50.5f, 65.5f, 1.0f}, // level_coin_0009
    {13, 1942, 1765, 94, 136, -49.5f, 65.5f, 1.0f}, // level_coin_0010
    {11, 1950, 1521, 90, 137, -46.5f, 65.5f, 1.0f}, // level_coin_0011
    {11, 1950, 1660, 88, 137, -45.5f, 65.5f, 1.0f}, // level_coin_0012
    {11, 1950, 822, 87, 138, -45.5f, 65.5f, 1.0f}, // level_coin_0013
    {11, 1950, 1799, 79, 137, -41.5f, 65.5f, 1.0f}, // level_coin_0014
    {11, 1950, 1102, 72, 138, -36.5f, 65.5f, 1.0f}, // level_coin_0015
    {13, 1973, 138, 68, 136, -35.5f, 64.5f, 1.0f}, // level_coin_0016
    {12, 1904, 1869, 143, 151, -69.5f, 78.5f, 1.0f}, // level_coin_death_0001
    {12, 1242, 1869, 173, 178, -81.5f, 91.5f, 1.0f}, // level_coin_death_0002
    {15, 223, 1814, 215, 206, -98.5f, 103.5f, 1.0f}, // level_coin_death_0003
    {14, 579, 246, 240, 230, -113.5f, 115.5f, 1.0f}, // level_coin_death_0004
    {15, 981, 1798, 269, 248, -123.4507f, 124.5f, 1.0f}, // level_coin_death_0005
    {13, 1654, 1767, 286, 263, -133.5f, 133.5f, 1.0f}, // level_coin_death_0006
    {13, 1053, 1767, 302, 280, -141.5f, 143.5f, 1.0f}, // level_coin_death_0007
    {13, 1417, 804, 323, 236, -151.4668f, 149.5f, 1.0f}, // level_coin_death_0008
    {16, 1820, 844, 186, 180, -84.5f, 85.5f, 1.0f}, // level_coin_death_0009
    {12, 1417, 1869, 168, 178, -83.5f, 77.5f, 1.0f}, // level_coin_death_0010
    {16, 1644, 662, 174, 189, -84.5f, 84.5f, 1.0f}, // level_coin_death_0011
    {16, 1853, 454, 172, 194, -88.5f, 87.5f, 1.0f}, // level_coin_death_0012
    {16, 1409, 680, 167, 165, -80.4839f, 86.5f, 1.0f}, // level_coin_death_0013
    {15, 1916, 0, 126, 120, -68.5001f, 40.5f, 1.0f}, // level_coin_death_0014
    {15, 1379, 854, 98, 121, -34.5332f, 34.5f, 1.0f}, // level_coin_death_0015
    {13, 1960, 536, 76, 120, -32.5f, 30.5f, 1.0f}, // level_coin_death_0016
    {5, 1242, 2007, 16, 18, -25.5f, -71.5f, 1.0f}, // level_coin_death_0017
    {20, 532, 0, 174, 127, -95.0f, 79.0f, 1.0f}, // lv3-1_flying_fish_a_two_0001
    {19, 1509, 1929, 179, 115, -94.0f, 64.0f, 1.0f}, // lv3-1_flying_fish_a_two_0002
    {19, 1357, 1465, 183, 111, -93.0494f, 52.9506f, 1.0f}, // lv3-1_flying_fish_a_two_0003
    {19, 1171, 1465, 184, 115, -94.0f, 56.0f, 1.0f}, // lv3-1_flying_fish_a_two_0004
    {19, 773, 1631, 188, 134, -93.0f, 60.0f, 1.0f}, // lv3-1_flying_fish_a_two_0005
    {19, 581, 1838, 189, 141, -93.0f, 60.0f, 1.0f}, // lv3-1_flying_fish_a_two_0006
    {19, 0, 1814, 193, 121, -95.0491f, 58.0171f, 1.0f}, // lv3-1_flying_fish_a_two_0007
    {19, 1407, 1244, 186, 104, -96.0f, 47.0f, 1.0f}, // lv3-1_flying_fish_a_two_0008
    {19, 1328, 1932, 179, 116, -97.0f, 63.0f, 1.0f}, // lv3-1_flying_fish_a_two_0009
    {19, 1509, 1805, 179, 122, -97.0f, 73.0f, 1.0f}, // lv3-1_flying_fish_a_two_0010
    {19, 463, 1006, 177, 115, -93.0f, 80.0f, 1.0f}, // lv3-1_flying_fish_b_one_0001
    {19, 963, 1821, 181, 105, -93.0f, 69.0f, 1.0f}, // lv3-1_flying_fish_b_one_0002
    {17, 190, 1957, 187, 88, -95.0f, 52.0f, 1.0f}, // lv3-1_flying_fish_b_one_0003
    {19, 194, 1944, 190, 104, -95.0f, 48.0f, 1.0f}, // lv3-1_flying_fish_b_one_0004
    {19, 404, 1372, 192, 122, -96.0f, 51.0f, 1.0f}, // lv3-1_flying_fish_b_one_0005
    {19, 195, 1814, 192, 128, -93.0f, 49.0f, 1.0f}, // lv3-1_flying_fish_b_one_0006
    {19, 0, 1937, 192, 105, -93.0f, 47.0f, 1.0f}, // lv3-1_flying_fish_b_one_0007
    {17, 379, 1957, 187, 86, -93.0f, 52.0f, 1.0f}, // lv3-1_flying_fish_b_one_0008
    {19, 1171, 1361, 185, 102, -94.0f, 69.0f, 1.0f}, // lv3-1_flying_fish_b_one_0009
    {19, 1727, 1571, 182, 115, -95.0f, 79.0f, 1.0f}, // lv3-1_flying_fish_b_one_0010
    {20, 0, 0, 176, 127, -95.0f, 80.0f, 1.0f}, // lv3-1_flying_fish_b_two_0001
    {19, 963, 1703, 181, 116, -94.0f, 64.9509f, 1.0f}, // lv3-1_flying_fish_b_two_0002
    {19, 1407, 1350, 185, 113, -93.0f, 55.0f, 1.0f}, // lv3-1_flying_fish_b_two_0003
    {19, 1219, 1137, 186, 116, -94.0f, 57.0f, 1.0f}, // lv3-1_flying_fish_b_two_0004
    {19, 601, 1493, 189, 136, -93.9751f, 61.0001f, 1.0f}, // lv3-1_flying_fish_b_two_0005
    {19, 839, 1204, 188, 142, -93.0f, 61.0f, 1.0f}, // lv3-1_flying_fish_b_two_0006
    {18, 931, 1896, 193, 123, -95.0f, 59.0171f, 1.0f}, // lv3-1_flying_fish_b_two_0007
    {19, 1407, 1137, 186, 105, -96.0f, 48.0f, 1.0f}, // lv3-1_flying_fish_b_two_0008
    {19, 1352, 1686, 181, 117, -97.0f, 64.0f, 1.0f}, // lv3-1_flying_fish_b_two_0009
    {19, 1328, 1807, 179, 123, -97.0f, 74.0f, 1.0f}, // lv3-1_flying_fish_b_two_0010
    {19, 1690, 1930, 175, 116, -93.0f, 81.0f, 1.0f}, // lv3-1_flying_fish_c_one_0001
    {19, 1357, 1578, 183, 106, -95.0f, 70.0f, 1.0f}, // lv3-1_flying_fish_c_one_0002
    {17, 945, 1957, 185, 89, -95.0f, 53.0f, 1.0f}, // lv3-1_flying_fish_c_one_0003
    {19, 409, 1625, 190, 105, -97.0f, 49.0f, 1.0f}, // lv3-1_flying_fish_c_one_0004
    {19, 215, 1622, 192, 123, -98.0f, 52.0f, 1.0f}, // lv3-1_flying_fish_c_one_0005
    {19, 389, 1747, 190, 129, -93.0f, 50.0f, 1.0f}, // lv3-1_flying_fish_c_one_0006
    {18, 1844, 1056, 193, 106, -95.0494f, 48.0f, 1.0f}, // lv3-1_flying_fish_c_one_0007
    {17, 0, 1957, 188, 85, -95.0494f, 51.0f, 1.0f}, // lv3-1_flying_fish_c_one_0008
    {19, 1241, 1032, 187, 103, -96.0f, 70.0f, 1.0f}, // lv3-1_flying_fish_c_one_0009
    {19, 982, 1585, 182, 116, -97.0f, 80.0f, 1.0f}, // lv3-1_flying_fish_c_one_0010
    {19, 1870, 1812, 176, 128, -97.0f, 81.0f, 1.0f}, // lv3-1_flying_fish_c_two_0001
    {19, 1166, 1688, 181, 117, -96.0f, 66.0f, 1.0f}, // lv3-1_flying_fish_c_two_0002
    {19, 982, 1471, 183, 112, -95.0f, 54.0f, 1.0f}, // lv3-1_flying_fish_c_two_0003
    {19, 1595, 1311, 185, 115, -95.0f, 56.0f, 1.0f}, // lv3-1_flying_fish_c_two_0004
    {19, 790, 1353, 189, 134, -94.0f, 60.0f, 1.0f}, // lv3-1_flying_fish_c_two_0005
    {19, 772, 1838, 189, 141, -95.0f, 60.0f, 1.0f}, // lv3-1_flying_fish_c_two_0006
    {19, 259, 1247, 193, 123, -97.0f, 60.0f, 1.0f}, // lv3-1_flying_fish_c_two_0007
    {19, 1595, 1204, 186, 105, -96.0f, 48.0f, 1.0f}, // lv3-1_flying_fish_c_two_0008
    {19, 1542, 1629, 181, 118, -99.0f, 65.0f, 1.0f}, // lv3-1_flying_fish_c_two_0009
    {18, 1869, 1856, 179, 124, -97.0f, 75.0f, 1.0f}, // lv3-1_flying_fish_c_two_0010
    {20, 355, 0, 175, 114, -93.0f, 79.0f, 1.0f}, // lv3-1_flying_fish_d_one_0001
    {19, 1167, 1582, 183, 104, -95.0f, 68.0f, 1.0f}, // lv3-1_flying_fish_d_one_0002
    {17, 1132, 1957, 185, 87, -95.0f, 51.0f, 1.0f}, // lv3-1_flying_fish_d_one_0003
    {19, 1029, 1204, 188, 103, -95.0f, 47.0f, 1.0f}, // lv3-1_flying_fish_d_one_0004
    {19, 981, 1348, 188, 121, -96.0f, 50.0f, 1.0f}, // lv3-1_flying_fish_d_one_0005
    {19, 389, 1878, 190, 127, -93.0f, 48.0f, 1.0f}, // lv3-1_flying_fish_d_one_0006
    {19, 647, 1247, 190, 104, -93.0f, 46.0f, 1.0f}, // lv3-1_flying_fish_d_one_0007
    {17, 568, 1957, 187, 85, -95.0f, 51.0f, 1.0f}, // lv3-1_flying_fish_d_one_0008
    {19, 1783, 1247, 186, 101, -95.0f, 68.0001f, 1.0f}, // lv3-1_flying_fish_d_one_0009
    {19, 1146, 1807, 180, 114, -95.0f, 78.0f, 1.0f}, // lv3-1_flying_fish_d_one_0010
    {20, 355, 116, 174, 126, -95.0f, 79.0f, 1.0f}, // lv3-1_flying_fish_d_two_0001
    {19, 463, 1123, 177, 115, -94.0f, 64.0f, 1.0f}, // lv3-1_flying_fish_d_two_0002
    {19, 1542, 1517, 183, 110, -93.0f, 52.0f, 1.0f}, // lv3-1_flying_fish_d_two_0003
    {19, 1781, 1453, 184, 116, -94.0f, 56.0f, 1.0f}, // lv3-1_flying_fish_d_two_0004
    {19, 792, 1489, 188, 134, -93.0f, 60.0f, 1.0f}, // lv3-1_flying_fish_d_two_0005
    {19, 861, 1032, 188, 141, -93.0491f, 60.0f, 1.0f}, // lv3-1_flying_fish_d_two_0006
    {19, 454, 1247, 191, 121, -95.0f, 58.0f, 1.0f}, // lv3-1_flying_fish_d_two_0007
    {19, 1219, 1255, 186, 104, -96.0f, 47.0f, 1.0f}, // lv3-1_flying_fish_d_two_0008
    {19, 1690, 1812, 178, 116, -97.0f, 63.0f, 1.0f}, // lv3-1_flying_fish_d_two_0009
    {19, 1725, 1688, 179, 122, -97.0f, 73.0f, 1.0f}, // lv3-1_flying_fish_d_two_0010
    {20, 178, 0, 175, 115, -93.0494f, 79.0001f, 1.0f}, // lv3-1_flying_fish_a_one_0001
    {19, 963, 1928, 181, 104, -93.0f, 68.0f, 1.0f}, // lv3-1_flying_fish_a_one_0002
    {19, 1594, 1428, 185, 87, -95.0f, 51.0f, 1.0f}, // lv3-1_flying_fish_a_one_0003
    {19, 1051, 1032, 188, 103, -95.0f, 47.0f, 1.0f}, // lv3-1_flying_fish_a_one_0004
    {19, 598, 1370, 190, 121, -96.0f, 50.0f, 1.0f}, // lv3-1_flying_fish_a_one_0005
    {19, 409, 1496, 190, 127, -93.0f, 48.0f, 1.0f}, // lv3-1_flying_fish_a_one_0006
    {19, 581, 1732, 190, 104, -93.0f, 46.0f, 1.0f}, // lv3-1_flying_fish_a_one_0007
    {17, 757, 1957, 186, 85, -94.0f, 51.0f, 1.0f}, // lv3-1_flying_fish_a_one_0008
    {19, 1782, 1350, 185, 101, -94.0f, 68.0f, 1.0f}, // lv3-1_flying_fish_a_one_0009
    {19, 1146, 1923, 180, 114, -95.0491f, 78.0f, 1.0f}, // lv3-1_flying_fish_a_one_0010
    {55, 1939, 1561, 97, 125, -61.5f, 65.5f, 1.0f}, // lv3-1_shrimp_a_two_0001
    {59, 1932, 1669, 106, 115, -64.5f, 50.5f, 1.0f}, // lv3-1_shrimp_a_two_0002
    {59, 1944, 911, 104, 119, -57.5f, 49.5f, 1.0f}, // lv3-1_shrimp_a_two_0003
    {56, 1935, 378, 92, 123, -46.5f, 55.5f, 1.0f}, // lv3-1_shrimp_a_two_0004
    {56, 1935, 753, 90, 123, -51.5f, 60.5f, 1.0f}, // lv3-1_shrimp_a_two_0005
    {62, 1648, 705, 120, 113, -55.5f, 69.5f, 1.0f}, // lv3-1_shrimp_a_two_0006
    {62, 1591, 457, 119, 123, -64.5491f, 74.5f, 1.0f}, // lv3-1_shrimp_a_two_0007
    {62, 1498, 332, 123, 123, -68.5f, 72.5f, 1.0f}, // lv3-1_shrimp_a_two_0008
    {62, 1893, 715, 119, 119, -65.5491f, 68.5f, 1.0f}, // lv3-1_shrimp_a_two_0009
    {56, 1942, 1893, 98, 124, -62.5f, 65.5f, 1.0f}, // lv3-1_shrimp_b_two_0001
    {59, 1932, 1551, 107, 116, -65.5f, 50.5f, 1.0f}, // lv3-1_shrimp_b_two_0002
    {59, 411, 1920, 105, 120, -58.4836f, 49.5f, 1.0f}, // lv3-1_shrimp_b_two_0003
    {56, 1935, 0, 93, 124, -47.5f, 55.5f, 1.0f}, // lv3-1_shrimp_b_two_0004
    {56, 1935, 126, 92, 124, -53.5f, 60.5f, 1.0f}, // lv3-1_shrimp_b_two_0005
    {62, 1892, 124, 121, 112, -56.5f, 69.5f, 1.0f}, // lv3-1_shrimp_b_two_0006
    {62, 1400, 631, 120, 124, -65.5f, 74.5f, 1.0f}, // lv3-1_shrimp_b_two_0007
    {62, 1428, 1860, 124, 124, -69.5f, 72.5f, 1.0f}, // lv3-1_shrimp_b_two_0008
    {62, 1892, 238, 118, 120, -66.5491f, 68.5f, 1.0f}, // lv3-1_shrimp_b_two_0009
    {55, 1939, 1688, 97, 125, -61.5f, 65.5f, 1.0f}, // lv3-1_shrimp_c_two_0001
    {59, 1932, 1432, 108, 117, -66.5f, 52.5f, 1.0f}, // lv3-1_shrimp_c_two_0002
    {56, 1935, 1002, 107, 122, -60.4836f, 52.4999f, 1.0f}, // lv3-1_shrimp_c_two_0003
    {56, 1935, 252, 92, 124, -46.5f, 56.5f, 1.0f}, // lv3-1_shrimp_c_two_0004
    {56, 1942, 1766, 91, 125, -52.5f, 62.5f, 1.0f}, // lv3-1_shrimp_c_two_0005
    {62, 1768, 124, 122, 114, -57.5f, 70.5f, 1.0f}, // lv3-1_shrimp_c_two_0006
    {62, 1880, 0, 121, 122, -66.5f, 74.5f, 1.0f}, // lv3-1_shrimp_c_two_0007
    {62, 1313, 1238, 125, 124, -70.5f, 73.5f, 1.0f}, // lv3-1_shrimp_c_two_0008
    {62, 1868, 360, 117, 120, -65.5491f, 69.5f, 1.0f}, // lv3-1_shrimp_c_two_0009
    {55, 1939, 1815, 97, 125, -61.5f, 65.5f, 1.0f}, // lv3-1_shrimp_d_two_0001
    {61, 1939, 363, 106, 115, -64.5f, 50.5f, 1.0f}, // lv3-1_shrimp_d_two_0002
    {59, 1944, 1032, 104, 119, -57.5f, 49.5f, 1.0f}, // lv3-1_shrimp_d_two_0003
    {56, 1935, 503, 92, 123, -46.5f, 55.5f, 1.0f}, // lv3-1_shrimp_d_two_0004
    {56, 1935, 628, 92, 123, -52.5f, 60.5f, 1.0f}, // lv3-1_shrimp_d_two_0005
    {62, 1893, 600, 120, 113, -55.5f, 69.5f, 1.0f}, // lv3-1_shrimp_d_two_0006
    {62, 1623, 251, 119, 123, -64.5f, 74.5f, 1.0f}, // lv3-1_shrimp_d_two_0007
    {62, 1518, 126, 123, 123, -68.5f, 72.5f, 1.0f}, // lv3-1_shrimp_d_two_0008
    {62, 1770, 717, 119, 119, -65.5f, 68.5f, 1.0f}, // lv3-1_shrimp_d_two_0009
    {62, 1643, 124, 123, 119, -71.5f, 61.5f, 1.0f}, // lv3-1_shrimp_a_one_0001
    {62, 1524, 705, 122, 121, -68.5f, 61.5f, 1.0f}, // lv3-1_shrimp_a_one_0002
    {62, 1647, 582, 122, 121, -68.5f, 59.5f, 1.0f}, // lv3-1_shrimp_a_one_0003
    {62, 1648, 820, 119, 114, -65.5f, 46.5f, 1.0f}, // lv3-1_shrimp_a_one_0004
    {58, 434, 1788, 117, 123, -64.5f, 54.5f, 1.0f}, // lv3-1_shrimp_a_one_0005
    {62, 1137, 780, 130, 124, -56.5f, 59.5f, 1.0f}, // lv3-1_shrimp_a_one_0006
    {62, 1362, 1364, 123, 125, -56.5f, 58.5f, 1.0f}, // lv3-1_shrimp_a_one_0007
    {61, 1906, 119, 132, 120, -65.5f, 60.5f, 1.0f}, // lv3-1_shrimp_a_one_0008
    {61, 1910, 1882, 133, 117, -67.5f, 60.5f, 1.0f}, // lv3-1_shrimp_a_one_0009
    {62, 1206, 503, 130, 119, -65.5f, 64.5f, 1.0f}, // lv3-1_shrimp_a_one_0010
    {62, 1152, 1031, 130, 122, -66.5f, 62.5f, 1.0f}, // lv3-1_shrimp_a_one_0011
    {61, 1920, 1482, 128, 120, -68.5f, 63.5f, 1.0f}, // lv3-1_shrimp_a_one_0012
    {62, 1465, 460, 124, 120, -72.5f, 61.5f, 1.0f}, // lv3-1_shrimp_b_one_0001
    {62, 1630, 0, 123, 122, -69.4504f, 61.5f, 1.0f}, // lv3-1_shrimp_b_one_0002
    {62, 1712, 376, 121, 122, -69.5f, 59.5f, 1.0f}, // lv3-1_shrimp_b_one_0003
    {62, 1771, 600, 120, 115, -66.5f, 46.5f, 1.0f}, // lv3-1_shrimp_b_one_0004
    {58, 434, 1662, 118, 124, -65.5f, 54.5f, 1.0f}, // lv3-1_shrimp_b_one_0005
    {62, 1497, 0, 131, 124, -57.5f, 59.5f, 1.0f}, // lv3-1_shrimp_b_one_0006
    {62, 1338, 503, 125, 126, -57.5159f, 58.5f, 1.0f}, // lv3-1_shrimp_b_one_0007
    {61, 1910, 1759, 133, 121, -66.5f, 60.5f, 1.0f}, // lv3-1_shrimp_b_one_0008
    {60, 1909, 0, 135, 116, -68.5491f, 60.5f, 1.0f}, // lv3-1_shrimp_b_one_0009
    {62, 1295, 1890, 131, 119, -66.5f, 64.5f, 1.0f}, // lv3-1_shrimp_b_one_0010
    {62, 1295, 1764, 131, 124, -67.4504f, 62.5249f, 1.0f}, // lv3-1_shrimp_b_one_0011
    {62, 1269, 745, 129, 121, -69.5f, 63.5f, 1.0f}, // lv3-1_shrimp_b_one_0012
    {62, 1407, 1618, 125, 119, -73.5f, 61.5f, 1.0f}, // lv3-1_shrimp_c_one_0001
    {62, 1554, 1860, 124, 121, -70.5f, 61.5f, 1.0f}, // lv3-1_shrimp_c_one_0002
    {62, 1400, 757, 122, 123, -70.5f, 61.5f, 1.0f}, // lv3-1_shrimp_c_one_0003
    {62, 1835, 482, 120, 116, -66.5f, 48.5f, 1.0f}, // lv3-1_shrimp_c_one_0004
    {62, 1413, 882, 119, 123, -66.5f, 54.5f, 1.0f}, // lv3-1_shrimp_c_one_0005
    {52, 1197, 1919, 130, 125, -56.6223f, 61.5f, 1.0f}, // lv3-1_shrimp_c_one_0006
    {62, 1313, 1111, 125, 125, -58.5f, 58.5f, 1.0f}, // lv3-1_shrimp_c_one_0007
    {60, 1909, 118, 134, 122, -67.5f, 62.5f, 1.0f}, // lv3-1_shrimp_c_one_0008
    {57, 386, 1928, 135, 117, -69.5f, 60.5f, 1.0f}, // lv3-1_shrimp_c_one_0009
    {62, 1181, 1279, 130, 120, -65.5f, 66.5f, 1.0f}, // lv3-1_shrimp_c_one_0010
    {60, 1909, 242, 133, 125, -69.4504f, 64.5286f, 1.0f}, // lv3-1_shrimp_c_one_0011
    {62, 1230, 1401, 130, 120, -70.5f, 63.5f, 1.0f}, // lv3-1_shrimp_c_one_0012
    {62, 1755, 0, 123, 119, -71.5f, 61.5f, 1.0f}, // lv3-1_shrimp_d_one_0001
    {62, 1522, 582, 123, 121, -69.4504f, 61.5f, 1.0f}, // lv3-1_shrimp_d_one_0002
    {62, 1744, 245, 122, 121, -68.5f, 59.5f, 1.0f}, // lv3-1_shrimp_d_one_0003
    {62, 1891, 836, 119, 114, -65.5f, 46.5f, 1.0f}, // lv3-1_shrimp_d_one_0004
    {58, 434, 1913, 117, 123, -64.5f, 54.5f, 1.0f}, // lv3-1_shrimp_d_one_0005
    {62, 1137, 906, 130, 123, -56.5f, 59.5f, 1.0f}, // lv3-1_shrimp_d_one_0006
    {62, 1407, 1491, 123, 125, -56.5f, 58.5f, 1.0f}, // lv3-1_shrimp_d_one_0007
    {61, 1906, 241, 132, 120, -65.5f, 60.5f, 1.0f}, // lv3-1_shrimp_d_one_0008
    {61, 1906, 0, 133, 117, -67.5f, 60.5f, 1.0f}, // lv3-1_shrimp_d_one_0009
    {62, 1206, 624, 130, 119, -65.5f, 64.5f, 1.0f}, // lv3-1_shrimp_d_one_0010
    {62, 1181, 1155, 130, 122, -66.5f, 62.5f, 1.0f}, // lv3-1_shrimp_d_one_0011
    {61, 1920, 1604, 128, 120, -68.5f, 63.5f, 1.0f}, // lv3-1_shrimp_d_one_0012
    {29, 1704, 1825, 121, 135, -65.0f, 58.5f, 1.0f}, // lv3-1_starfish_a_0001
    {29, 922, 796, 130, 124, -70.0f, 44.5f, 1.0f}, // lv3-1_starfish_a_0002
    {29, 788, 797, 132, 116, -71.0f, 35.5f, 1.0f}, // lv3-1_starfish_a_0003
    {27, 1902, 1435, 143, 103, -77.0f, 24.5f, 1.0f}, // lv3-1_starfish_a_0004
    {29, 1054, 796, 118, 128, -61.0f, 46.5f, 1.0f}, // lv3-1_starfish_a_0005
    {29, 1335, 1690, 111, 133, -58.0f, 53.5f, 1.0f}, // lv3-1_starfish_a_0006
    {28, 1927, 1840, 109, 145, -57.0f, 60.5f, 1.0f}, // lv3-1_starfish_a_0007
    {29, 1445, 1825, 135, 136, -72.0f, 57.5f, 1.0f}, // lv3-1_starfish_b_0001
    {29, 779, 1677, 141, 119, -75.0f, 46.5f, 1.0f}, // lv3-1_starfish_b_0002
    {29, 1864, 954, 143, 116, -77.0f, 42.5f, 1.0f}, // lv3-1_starfish_b_0003
    {27, 1902, 1317, 145, 116, -77.0f, 42.5f, 1.0f}, // lv3-1_starfish_b_0004
    {29, 1827, 1825, 132, 127, -74.0f, 50.5f, 1.0f}, // lv3-1_starfish_b_0005
    {29, 1691, 1690, 128, 130, -70.0f, 52.5f, 1.0f}, // lv3-1_starfish_b_0006
    {29, 1184, 1827, 121, 138, -68.0f, 59.5f, 1.0f}, // lv3-1_starfish_b_0007
    {29, 1582, 1825, 120, 136, -64.0f, 59.4506f, 1.0f}, // lv3-1_starfish_c_0001
    {29, 922, 670, 131, 124, -70.0f, 44.5f, 1.0f}, // lv3-1_starfish_c_0002
    {29, 1199, 1690, 134, 116, -73.0f, 36.5f, 1.0f}, // lv3-1_starfish_c_0003
    {27, 1051, 1941, 141, 107, -75.0f, 28.5f, 1.0f}, // lv3-1_starfish_c_0004
    {30, 1638, 0, 120, 126, -63.0f, 44.5f, 1.0f}, // lv3-1_starfish_c_0005
    {29, 1448, 1690, 111, 133, -58.0f, 53.5f, 1.0f}, // lv3-1_starfish_c_0006
    {29, 382, 1677, 108, 145, -57.0f, 60.5f, 1.0f}, // lv3-1_starfish_c_0007
    {29, 1307, 1825, 136, 136, -72.0f, 57.5f, 1.0f}, // lv3-1_starfish_d_0001
    {29, 636, 1677, 141, 120, -75.0f, 46.5f, 1.0f}, // lv3-1_starfish_d_0002
    {29, 492, 1677, 142, 116, -76.0f, 42.5f, 1.0f}, // lv3-1_starfish_d_0003
    {27, 1902, 1197, 146, 118, -78.0f, 44.5f, 1.0f}, // lv3-1_starfish_d_0004
    {29, 788, 670, 132, 125, -74.0f, 48.5f, 1.0f}, // lv3-1_starfish_d_0005
    {29, 1561, 1690, 128, 132, -71.0f, 54.5f, 1.0f}, // lv3-1_starfish_d_0006
    {29, 922, 1677, 121, 140, -68.0f, 61.5f, 1.0f}, // lv3-1_starfish_d_0007
    {29, 1048, 1677, 149, 148, -81.0f, 63.5f, 1.0f}, // lv3-1_starfish_explode_0001
    {29, 723, 1825, 160, 169, -85.0f, 77.5f, 1.0f}, // lv3-1_starfish_explode_0002
    {29, 1864, 592, 176, 180, -95.0f, 88.5f, 1.0f}, // lv3-1_starfish_explode_0003
    {28, 1732, 1840, 193, 197, -102.0f, 98.5f, 1.0f}, // lv3-1_starfish_explode_0004
    {29, 1822, 1331, 218, 216, -115.0f, 106.5f, 1.0f}, // lv3-1_starfish_explode_0005
    {29, 1822, 1099, 225, 230, -119.0f, 117.5f, 1.0f}, // lv3-1_starfish_explode_0006
    {27, 1753, 1738, 240, 207, -129.9999f, 119.5f, 1.0f}, // lv3-1_starfish_explode_0007
    {29, 1048, 1827, 134, 139, -74.9504f, 57.5f, 1.0f}, // lv3-1_starfish_explode_0008
    {27, 1902, 1043, 142, 152, -76.0f, 64.5f, 1.0f}, // lv3-1_starfish_explode_0009
    {28, 1893, 222, 150, 158, -82.0f, 67.5f, 1.0f}, // lv3-1_starfish_explode_0010
    {29, 885, 1825, 161, 164, -87.0f, 70.5f, 1.0f}, // lv3-1_starfish_explode_0011
    {29, 557, 1825, 164, 172, -87.0f, 74.5f, 1.0f}, // lv3-1_starfish_explode_0012
    {29, 382, 1825, 173, 176, -92.0f, 75.5f, 1.0f}, // lv3-1_starfish_explode_0013
    {29, 1864, 774, 179, 178, -90.9504f, 79.5249f, 1.0f}, // lv3-1_starfish_explode_0014
    {29, 1822, 1659, 179, 164, -92.0f, 79.5f, 1.0f}, // lv3-1_starfish_explode_0015
    {28, 443, 2015, 31, 33, -46.0f, 26.5f, 1.0f}, // lv3-1_bubbles_a_blue_0001
    {27, 2014, 761, 30, 35, -46.0f, 26.5f, 1.0f}, // lv3-1_bubbles_a_blue_0002
    {27, 2014, 645, 28, 38, -43.0f, 27.5f, 1.0f}, // lv3-1_bubbles_a_blue_0003
    {28, 476, 2015, 28, 33, -45.0f, 24.5f, 1.0f}, // lv3-1_bubbles_a_blue_0004
    {27, 2014, 798, 30, 35, -47.0f, 28.5f, 1.0f}, // lv3-1_bubbles_a_blue_0005
    {27, 1845, 2016, 36, 30, -48.0f, 23.5f, 1.0f}, // lv3-1_bubbles_a_blue_0006
    {27, 1287, 2019, 38, 29, -49.0f, 24.5f, 1.0f}, // lv3-1_bubbles_a_blue_0007
    {27, 1725, 2016, 39, 32, -50.0f, 24.5f, 1.0f}, // lv3-1_bubbles_a_blue_0008
    {27, 1415, 2003, 50, 42, -20.0f, -8.5f, 1.0f}, // lv3-1_bubbles_b_blue_0001
    {28, 931, 1994, 48, 46, -21.0f, -2.5f, 1.0f}, // lv3-1_bubbles_b_blue_0002
    {27, 1995, 1894, 47, 48, -18.0f, -5.5f, 1.0f}, // lv3-1_bubbles_b_blue_0003
    {27, 1467, 1993, 43, 48, -17.0f, -2.5f, 1.0f}, // lv3-1_bubbles_b_blue_0004
    {27, 2000, 1540, 38, 52, -15.0f, 1.5f, 1.0f}, // lv3-1_bubbles_b_blue_0005
    {27, 1423, 1941, 41, 47, -16.0f, -3.5f, 1.0f}, // lv3-1_bubbles_b_blue_0006
    {28, 2002, 1177, 45, 45, -17.0f, -3.5f, 1.0f}, // lv3-1_bubbles_b_blue_0007
    {27, 1995, 1794, 50, 47, -20.0f, -2.5f, 1.0f}, // lv3-1_bubbles_b_blue_0008
    {28, 1601, 1418, 37, 45, -53.0f, -38.5f, 1.0f}, // lv3-1_bubbles_c_blue_0001
    {28, 1601, 1645, 35, 42, -53.0f, -39.5f, 1.0f}, // lv3-1_bubbles_c_blue_0002
    {28, 1848, 377, 38, 36, -54.0f, -44.5f, 1.0f}, // lv3-1_bubbles_c_blue_0003
    {28, 1808, 377, 38, 37, -54.0f, -43.5f, 1.0f}, // lv3-1_bubbles_c_blue_0004
    {27, 1922, 2009, 44, 34, -59.0f, -43.5f, 1.0f}, // lv3-1_bubbles_c_blue_0005
    {28, 1766, 377, 40, 34, -54.0f, -44.5f, 1.0f}, // lv3-1_bubbles_c_blue_0006
    {28, 1724, 377, 40, 36, -53.0f, -42.5f, 1.0f}, // lv3-1_bubbles_c_blue_0007
    {28, 1601, 1511, 36, 43, -51.9998f, -38.5f, 1.0f}, // lv3-1_bubbles_c_blue_0008
    {27, 826, 1740, 25, 25, -15.0f, -59.5f, 1.0f}, // lv3-1_bubbles_d_blue_0001
    {28, 2019, 139, 27, 26, -18.0f, -59.5f, 1.0f}, // lv3-1_bubbles_d_blue_0002
    {28, 2019, 0, 29, 22, -18.0f, -62.5f, 1.0f}, // lv3-1_bubbles_d_blue_0003
    {28, 1916, 382, 26, 23, -17.0f, -61.5f, 1.0f}, // lv3-1_bubbles_d_blue_0004
    {28, 2019, 112, 28, 25, -19.0f, -58.5f, 1.0f}, // lv3-1_bubbles_d_blue_0005
    {28, 2019, 167, 27, 26, -17.0f, -60.5f, 1.0f}, // lv3-1_bubbles_d_blue_0006
    {27, 2023, 1944, 24, 28, -15.0f, -58.5f, 1.0f}, // lv3-1_bubbles_d_blue_0007
    {27, 826, 1712, 24, 26, -16.0f, -60.5f, 1.0f}, // lv3-1_bubbles_d_blue_0008
    {27, 2000, 1594, 43, 51, -50.0f, 33.5f, 1.0f}, // lv3-1_bubbles_pop_a_0001
    {27, 1995, 1738, 49, 54, -54.0f, 34.5f, 1.0f}, // lv3-1_bubbles_pop_a_0002
    {27, 1194, 1992, 52, 56, -57.0f, 37.5f, 1.0f}, // lv3-1_bubbles_pop_a_0003
    {27, 1978, 920, 64, 60, -27.0f, 3.5f, 1.0f}, // lv3-1_bubbles_pop_b_0001
    {27, 1978, 851, 69, 67, -29.0f, 6.5f, 1.0f}, // lv3-1_bubbles_pop_b_0002
    {27, 1287, 1941, 72, 76, -31.0f, 13.4368f, 1.0f}, // lv3-1_bubbles_pop_b_0003
    {27, 1995, 1843, 48, 49, -58.0f, -37.5f, 1.0f}, // lv3-1_bubbles_pop_c_0001
    {27, 1978, 982, 57, 57, -63.0f, -33.5f, 1.0f}, // lv3-1_bubbles_pop_c_0002
    {27, 1361, 1941, 60, 60, -65.9602f, -32.5f, 1.0f}, // lv3-1_bubbles_pop_c_0003
    {28, 2002, 1392, 31, 34, -46.0f, 27.5f, 1.0f}, // lv3-1_bubbles_a_pink_0001
    {27, 2014, 685, 32, 37, -48.0f, 28.5f, 1.0f}, // lv3-1_bubbles_a_pink_0002
    {27, 2011, 2009, 30, 38, -45.0f, 27.5f, 1.0f}, // lv3-1_bubbles_a_pink_0003
    {28, 506, 2015, 28, 33, -45.0f, 24.5f, 1.0f}, // lv3-1_bubbles_a_pink_0004
    {27, 2014, 724, 32, 35, -49.0f, 28.5f, 1.0f}, // lv3-1_bubbles_a_pink_0005
    {27, 1806, 2016, 37, 31, -49.0f, 24.5f, 1.0f}, // lv3-1_bubbles_a_pink_0006
    {27, 1766, 2016, 38, 28, -49.0f, 22.5f, 1.0f}, // lv3-1_bubbles_a_pink_0007
    {28, 1601, 1729, 39, 33, -50.0f, 25.5f, 1.0f}, // lv3-1_bubbles_a_pink_0008
    {27, 1361, 2003, 52, 45, -22.0f, -5.5f, 1.0f}, // lv3-1_bubbles_b_pink_0001
    {28, 981, 1994, 48, 45, -21.0f, -3.5f, 1.0f}, // lv3-1_bubbles_b_pink_0002
    {27, 2000, 1647, 46, 50, -17.0f, -3.5f, 1.0f}, // lv3-1_bubbles_b_pink_0003
    {28, 2002, 1128, 43, 47, -17.0f, -3.5f, 1.0f}, // lv3-1_bubbles_b_pink_0004
    {27, 1683, 1996, 40, 52, -17.0f, 1.5002f, 1.0f}, // lv3-1_bubbles_b_pink_0005
    {27, 1467, 1941, 42, 50, -17.0f, -1.5f, 1.0f}, // lv3-1_bubbles_b_pink_0006
    {28, 2002, 1224, 44, 45, -16.0f, -3.5f, 1.0f}, // lv3-1_bubbles_b_pink_0007
    {28, 881, 1994, 48, 47, -18.0f, -2.5f, 1.0f}, // lv3-1_bubbles_b_pink_0008
    {27, 1248, 1992, 37, 47, -53.0f, -36.5f, 1.0f}, // lv3-1_bubbles_c_pink_0001
    {28, 1601, 1465, 36, 44, -54.0f, -37.5f, 1.0f}, // lv3-1_bubbles_c_pink_0002
    {28, 1601, 1689, 39, 38, -55.0f, -42.5f, 1.0f}, // lv3-1_bubbles_c_pink_0003
    {28, 2002, 1315, 40, 39, -56.0f, -41.5f, 1.0f}, // lv3-1_bubbles_c_pink_0004
    {27, 2000, 1699, 44, 35, -59.0f, -42.5f, 1.0f}, // lv3-1_bubbles_c_pink_0005
    {27, 1968, 2009, 41, 36, -55.0f, -42.5f, 1.0f}, // lv3-1_bubbles_c_pink_0006
    {28, 1681, 377, 41, 36, -54.0f, -42.5f, 1.0f}, // lv3-1_bubbles_c_pink_0007
    {28, 1601, 1556, 36, 43, -53.0f, -38.5f, 1.0f}, // lv3-1_bubbles_c_pink_0008
    {28, 2019, 24, 27, 28, -17.0246f, -56.5f, 1.0f}, // lv3-1_bubbles_d_pink_0001
    {28, 1888, 382, 26, 24, -17.0f, -61.5f, 1.0f}, // lv3-1_bubbles_d_pink_0002
    {27, 1327, 2019, 32, 23, -20.0402f, -61.5f, 1.0f}, // lv3-1_bubbles_d_pink_0003
    {28, 2019, 195, 27, 22, -19.0f, -62.5f, 1.0f}, // lv3-1_bubbles_d_pink_0004
    {28, 2019, 54, 28, 26, -19.0f, -57.5f, 1.0f}, // lv3-1_bubbles_d_pink_0005
    {28, 2019, 82, 26, 28, -17.0f, -58.5f, 1.0f}, // lv3-1_bubbles_d_pink_0006
    {27, 1883, 2016, 26, 30, -17.0f, -56.5f, 1.0f}, // lv3-1_bubbles_d_pink_0007
    {27, 2023, 1974, 25, 27, -17.0f, -59.5f, 1.0f}, // lv3-1_bubbles_d_pink_0008
    {28, 2002, 1356, 34, 34, -18.0f, -56.5f, 1.0f}, // lv3-1_bubbles_pop_d_0001
    {28, 1601, 1601, 38, 42, -19.0f, -52.5f, 1.0f}, // lv3-1_bubbles_pop_d_0002
    {28, 2002, 1271, 41, 42, -21.0f, -54.5f, 1.0f}, // lv3-1_bubbles_pop_d_0003
    {17, 1978, 1722, 50, 67, -26.5131f, 30.7108f, 1.0f}, // lv3-1_barnacle_shot_0001
    {17, 1978, 1577, 61, 71, -31.8813f, 31.6972f, 1.0f}, // lv3-1_barnacle_shot_0002
    {17, 1978, 1504, 70, 71, -37.8f, 35.77f, 1.0f}, // lv3-1_barnacle_shot_0003
    {17, 1978, 1650, 68, 70, -36.8f, 35.77f, 1.0f}, // lv3-1_barnacle_shot_0004
    {17, 1978, 1791, 64, 65, -33.8f, 31.77f, 1.0f}, // lv3-1_barnacle_shot_0005
    {17, 1978, 1858, 61, 61, -32.8f, 29.77f, 1.0f}, // lv3-1_barnacle_shot_0006
    {17, 1960, 1921, 58, 56, -30.8f, 26.77f, 1.0f}, // lv3-1_barnacle_shot_0007
    {57, 419, 1744, 98, 111, -44.0f, 52.0f, 1.0f}, // lv3-1_clam_pearl_shot_0001
    {59, 1946, 620, 102, 110, -47.0f, 50.0f, 1.0f}, // lv3-1_clam_pearl_shot_0002
    {62, 1642, 936, 104, 104, -50.0f, 49.0f, 1.0f}, // lv3-1_clam_pearl_shot_0003
    {62, 1534, 933, 106, 106, -50.0f, 49.0f, 1.0f}, // lv3-1_clam_pearl_shot_0004
    {61, 1939, 480, 109, 102, -50.0f, 47.0f, 1.0f}, // lv3-1_clam_pearl_shot_0005
    {61, 658, 1673, 108, 102, -49.0f, 49.0f, 1.0f}, // lv3-1_clam_pearl_shot_0006
    {62, 1769, 838, 106, 106, -47.0f, 51.0f, 1.0f}, // lv3-1_clam_pearl_shot_0007
    {59, 1946, 732, 102, 109, -47.0f, 53.0f, 1.0f}, // lv3-1_clam_pearl_shot_0008
    {59, 1946, 507, 98, 111, -46.0f, 52.0f, 1.0f}, // lv3-1_clam_pearl_shot_0009
    {61, 1939, 584, 104, 108, -46.0f, 50.0f, 1.0f}, // lv3-1_clam_pearl_shot_0010
    {59, 1932, 1309, 106, 121, -49.0f, 51.0f, 1.0f}, // lv3-1_clam_pearl_shot_0011
    {55, 1939, 1942, 109, 106, -50.0f, 51.0f, 1.0f}, // lv3-1_clam_pearl_shot_0012
    {60, 1909, 369, 111, 102, -52.0f, 49.0f, 1.0f}, // lv3-1_clam_pearl_shot_0013
    {56, 1935, 878, 108, 122, -50.0f, 69.0f, 1.0f}, // lv3-1_clam_pearl_shot_0014
    {62, 1534, 828, 107, 103, -50.0f, 50.0f, 1.0f}, // lv3-1_clam_pearl_shot_0015
    {59, 1944, 1153, 103, 113, -45.0f, 54.0f, 1.0f}, // lv3-1_clam_pearl_shot_0016
    {38, 1795, 0, 240, 159, -13.0f, 86.0494f, 1.0f}, // lv3-1_lobster_lightning_shot_0001
    {34, 1722, 822, 306, 68, -199.0f, 38.0f, 1.0f}, // lv3-1_lobster_lightning_shot_0002
    {42, 740, 1479, 295, 85, -202.0f, 36.9863f, 1.0f}, // lv3-1_lobster_lightning_shot_0003
    {34, 1722, 745, 323, 75, -218.0f, 30.0f, 1.0f}, // lv3-1_lobster_lightning_shot_0004
    {35, 542, 735, 312, 89, -219.0f, 35.0f, 1.0f}, // lv3-1_lobster_lightning_shot_0005
    {41, 742, 1686, 309, 78, -211.0f, 30.0f, 1.0f}, // lv3-1_lobster_lightning_shot_0006
    {48, 0, 1959, 280, 80, -141.0f, -59.6f, 1.0f}, // merdusa_megasplash_lrg_b_0001
    {49, 1657, 1838, 299, 170, -155.0f, 60.4f, 1.0f}, // merdusa_megasplash_lrg_b_0002
    {35, 1712, 1841, 327, 76, -165.0f, 0.4f, 1.0f}, // merdusa_megasplash_lrg_b_0003
    {37, 1638, 1621, 391, 103, -201.0f, 42.4f, 1.0f}, // merdusa_megasplash_lrg_b_0004
    {45, 701, 1411, 421, 88, -211.0f, 47.4f, 1.0f}, // merdusa_megasplash_lrg_b_0005
    {44, 589, 1710, 479, 102, -251.0f, -73.6f, 1.0f}, // merdusa_megasplash_lrg_b_0006
    {50, 1079, 157, 532, 106, -277.0f, -51.6f, 1.0f}, // merdusa_megasplash_lrg_b_0007
    {40, 1506, 1900, 542, 100, -286.0f, -53.6f, 1.0f}, // merdusa_megasplash_lrg_b_0008
    {49, 0, 1832, 560, 116, -293.0f, -38.6f, 1.0f}, // merdusa_megasplash_lrg_b_0009
    {49, 1196, 590, 575, 120, -303.0f, -37.6f, 1.0f}, // merdusa_megasplash_lrg_b_0010
    {44, 0, 1710, 587, 94, -293.0f, -65.6f, 1.0f}, // merdusa_megasplash_lrg_b_0011
    {41, 626, 1925, 620, 88, -303.0f, -70.6f, 1.0f}, // merdusa_megasplash_lrg_b_0012
    {41, 1248, 1921, 599, 100, -291.0f, -61.6f, 1.0f}, // merdusa_megasplash_lrg_b_0013
    {39, 0, 1666, 601, 62, -298.0f, -89.6001f, 1.0f}, // merdusa_megasplash_lrg_b_0014
    {34, 1344, 1796, 593, 50, -296.0f, -91.6f, 1.0f}, // merdusa_megasplash_lrg_b_0015
    {39, 514, 1598, 644, 66, -321.0001f, -88.6001f, 1.0f}, // merdusa_megasplash_lrg_b_0016
    {39, 770, 1956, 661, 82, -329.0f, -85.6f, 1.0f}, // merdusa_megasplash_lrg_b_0017
    {35, 860, 1962, 671, 82, -335.0f, -85.5508f, 1.0f}, // merdusa_megasplash_lrg_b_0018
    {34, 0, 1978, 674, 68, -339.0f, -90.6494f, 1.0f}, // merdusa_megasplash_lrg_b_0019
    {38, 1795, 161, 206, 52, -102.0f, 179.4f, 1.0f}, // merdusa_megasplash_lrg_d_0001
    {36, 1785, 705, 247, 49, -121.0f, 203.4f, 1.0f}, // merdusa_megasplash_lrg_d_0002
    {35, 0, 1997, 267, 44, -128.0f, 217.4f, 1.0f}, // merdusa_megasplash_lrg_d_0003
    {36, 1785, 657, 249, 46, -120.0f, 231.4f, 1.0f}, // merdusa_megasplash_lrg_d_0004
    {36, 1785, 605, 249, 50, -127.0f, 233.4f, 1.0f}, // merdusa_megasplash_lrg_d_0005
    {36, 1785, 756, 237, 47, -112.0f, 237.4f, 1.0f}, // merdusa_megasplash_lrg_d_0006
    {35, 269, 1997, 264, 50, -130.0f, 244.4f, 1.0f}, // merdusa_megasplash_lrg_d_0007
    {36, 490, 1991, 252, 52, -127.0f, 250.4f, 1.0f}, // merdusa_megasplash_lrg_d_0008
    {37, 1001, 1999, 219, 49, -120.0f, 254.4f, 1.0f}, // merdusa_megasplash_lrg_d_0009
    {37, 764, 1999, 235, 46, -125.0f, 258.4f, 1.0f}, // merdusa_megasplash_lrg_d_0010
    {35, 535, 1997, 262, 46, -138.0f, 262.4332f, 1.0f}, // merdusa_megasplash_lrg_d_0011
    {34, 1573, 1995, 274, 49, -138.0f, 263.4f, 1.0f}, // merdusa_megasplash_lrg_d_0012
    {42, 740, 1566, 292, 74, -137.9504f, 264.4f, 1.0f}, // merdusa_megasplash_lrg_d_0013
    {42, 740, 1642, 289, 59, -141.0f, 264.4332f, 1.0f}, // merdusa_megasplash_lrg_d_0014
    {34, 1722, 662, 325, 81, -160.0f, 263.4f, 1.0f}, // merdusa_megasplash_lrg_d_0015
    {35, 1712, 1772, 331, 67, -163.0f, 246.4f, 1.0f}, // merdusa_megasplash_lrg_d_0016
    {35, 1712, 1699, 334, 71, -166.0f, 246.422f, 1.0f}, // merdusa_megasplash_lrg_d_0017
    {34, 1573, 1848, 473, 68, -242.0f, 57.4f, 1.0f}, // merdusa_megasplash_lrg_f_0001
    {44, 705, 1440, 463, 72, -227.0f, 61.4f, 1.0f}, // merdusa_megasplash_lrg_f_0002
    {34, 1573, 1918, 471, 75, -238.0f, 68.4f, 1.0f}, // merdusa_megasplash_lrg_f_0003
    {40, 634, 1423, 469, 74, -238.0f, 71.4f, 1.0f}, // merdusa_megasplash_lrg_f_0004
    {40, 1527, 1727, 487, 80, -248.0f, 77.4f, 1.0f}, // merdusa_megasplash_lrg_f_0005
    {35, 860, 1615, 492, 80, -255.0f, 76.4f, 1.0f}, // merdusa_megasplash_lrg_f_0006
    {40, 1522, 1809, 478, 72, -235.0f, 73.4f, 1.0f}, // merdusa_megasplash_lrg_f_0007
    {39, 603, 1666, 477, 62, -236.0f, 69.4f, 1.0f}, // merdusa_megasplash_lrg_f_0008
    {39, 0, 1600, 487, 62, -256.0f, 70.4f, 1.0f}, // merdusa_megasplash_lrg_f_0009
    {39, 0, 1992, 483, 55, -252.0f, 71.4f, 1.0f}, // merdusa_megasplash_lrg_f_0010
    {36, 0, 1991, 488, 57, -252.0f, 73.4f, 1.0f}, // merdusa_megasplash_lrg_f_0011
    {35, 0, 1539, 497, 60, -257.0f, 75.4f, 1.0f}, // merdusa_megasplash_lrg_f_0012
    {35, 1533, 1962, 507, 61, -262.0f, 78.4f, 1.0f}, // merdusa_megasplash_lrg_f_0013
    {40, 0, 1946, 629, 96, -310.0f, 67.3999f, 1.0f}, // merdusa_megasplash_lrg_f_0014
    {41, 0, 1925, 624, 99, -314.0f, 65.4f, 1.0f}, // merdusa_megasplash_lrg_f_0015
    {48, 632, 835, 618, 139, -316.0f, -249.6f, 1.0f}, // merdusa_megasplash_lrg_a_0001
    {49, 0, 403, 588, 208, -283.0f, -204.6f, 1.0f}, // merdusa_megasplash_lrg_a_0002
    {49, 0, 613, 583, 214, -299.0f, -169.6f, 1.0f}, // merdusa_megasplash_lrg_a_0003
    {50, 0, 0, 540, 296, -267.0f, -79.6f, 1.0f}, // merdusa_megasplash_lrg_a_0004
    {49, 1119, 1438, 552, 384, -267.9835f, 1.4001f, 1.0f}, // merdusa_megasplash_lrg_a_0005
    {48, 1252, 907, 615, 503, -302.0f, 90.4f, 1.0f}, // merdusa_megasplash_lrg_a_0006
    {49, 1196, 712, 571, 556, -299.0f, 131.4001f, 1.0f}, // merdusa_megasplash_lrg_a_0007
    {49, 1199, 0, 595, 588, -296.0426f, 178.3999f, 1.0f}, // merdusa_megasplash_lrg_a_0008
    {48, 614, 1412, 590, 610, -306.0f, 201.4f, 1.0f}, // merdusa_megasplash_lrg_a_0009
    {48, 632, 976, 614, 432, -325.0f, 24.4633f, 1.0f}, // merdusa_megasplash_lrg_a_0010
    {48, 1305, 470, 618, 435, -302.0f, 22.4f, 1.0f}, // merdusa_megasplash_lrg_a_0011
    {49, 562, 1762, 555, 253, -285.0f, -108.6f, 1.0f}, // merdusa_megasplash_lrg_a_0012
    {48, 0, 734, 630, 296, -339.0f, -111.6f, 1.0f}, // merdusa_megasplash_lrg_a_0013
    {47, 681, 664, 632, 313, -330.0f, -98.5998f, 1.0f}, // merdusa_megasplash_lrg_a_0014
    {47, 681, 979, 632, 224, -317.0f, -102.6f, 1.0f}, // merdusa_megasplash_lrg_a_0015
    {44, 1378, 1814, 668, 192, -336.0f, -107.6f, 1.0f}, // merdusa_megasplash_lrg_a_0016
    {44, 692, 1814, 684, 173, -340.0f, -108.6f, 1.0f}, // merdusa_megasplash_lrg_a_0017
    {44, 1338, 712, 709, 390, -350.9667f, 121.4f, 1.0f}, // merdusa_megasplash_lrg_a_0018
    {43, 724, 1878, 717, 144, -353.0f, -116.6f, 1.0f}, // merdusa_megasplash_lrg_a_0019
    {43, 0, 1880, 722, 143, -357.0f, -127.6f, 1.0f}, // merdusa_megasplash_lrg_a_0020
    {41, 749, 1768, 739, 151, -363.0f, -131.6f, 1.0f}, // merdusa_megasplash_lrg_a_0021
    {41, 0, 1768, 747, 155, -364.0f, -145.6f, 1.0f}, // merdusa_megasplash_lrg_a_0022
    {40, 768, 1541, 757, 196, -369.0f, -153.5504f, 1.0f}, // merdusa_megasplash_lrg_a_0023
    {37, 0, 1888, 762, 160, -372.0f, -159.6f, 1.0f}, // merdusa_megasplash_lrg_a_0024
    {36, 832, 1845, 764, 163, -371.0f, -170.6f, 1.0f}, // merdusa_megasplash_lrg_a_0025
    {39, 770, 1737, 768, 217, -373.0f, -127.6632f, 1.0f}, // merdusa_megasplash_lrg_a_0026
    {38, 792, 1832, 759, 209, -377.0f, -152.6001f, 1.0f}, // merdusa_megasplash_lrg_a_0027
    {40, 768, 1739, 752, 159, -371.0f, -212.6f, 1.0f}, // merdusa_megasplash_lrg_a_0028
    {40, 768, 1900, 736, 142, -379.0f, -233.5989f, 1.0f}, // merdusa_megasplash_lrg_a_0029
    {39, 1433, 1956, 565, 84, -257.0f, -296.6f, 1.0f}, // merdusa_megasplash_lrg_a_0030
    {49, 585, 724, 571, 555, -300.0f, 131.4f, 1.0f}, // merdusa_megasplash_lrg_c_0001
    {49, 0, 968, 454, 560, -156.0f, 158.4f, 1.0f}, // merdusa_megasplash_lrg_c_0002
    {49, 1673, 1270, 354, 236, -180.0f, 190.4f, 1.0f}, // merdusa_megasplash_lrg_c_0003
    {45, 701, 1501, 419, 240, -207.0f, 216.4f, 1.0f}, // merdusa_megasplash_lrg_c_0004
    {44, 705, 1514, 459, 177, -227.0f, 216.3999f, 1.0f}, // merdusa_megasplash_lrg_c_0005
    {39, 1540, 1737, 502, 164, -248.0f, 214.4f, 1.0f}, // merdusa_megasplash_lrg_c_0006
    {50, 1079, 0, 533, 155, -260.0f, 225.4632f, 1.0f}, // merdusa_megasplash_lrg_c_0007
    {41, 1490, 1768, 557, 141, -272.0f, 224.4f, 1.0f}, // merdusa_megasplash_lrg_c_0008
    {42, 1469, 1859, 576, 147, -286.0f, 233.4f, 1.0f}, // merdusa_megasplash_lrg_c_0009
    {43, 1443, 1821, 597, 172, -300.0f, 254.4352f, 1.0f}, // merdusa_megasplash_lrg_c_0010
    {48, 0, 1032, 614, 158, -307.0f, 237.4f, 1.0f}, // merdusa_megasplash_lrg_c_0011
    {46, 1311, 1884, 626, 157, -316.0f, 231.4f, 1.0f}, // merdusa_megasplash_lrg_c_0012
    {48, 0, 561, 642, 171, -326.0f, 230.4496f, 1.0f}, // merdusa_megasplash_lrg_c_0013
    {41, 742, 1509, 363, 175, -186.0491f, 225.4f, 1.0f}, // merdusa_megasplash_lrg_c_0014
    {37, 1638, 1726, 367, 192, -191.0f, 223.3999f, 1.0f}, // merdusa_megasplash_lrg_c_0015
    {46, 681, 1504, 360, 178, -180.0f, 202.3999f, 1.0f}, // merdusa_megasplash_lrg_c_0016
    {37, 1638, 1920, 364, 99, -183.0f, 175.4f, 1.0f}, // merdusa_megasplash_lrg_c_0017
    {46, 681, 1398, 362, 104, -184.0f, 167.3999f, 1.0f}, // merdusa_megasplash_lrg_c_0018
    {35, 542, 648, 353, 85, -185.0f, 134.4f, 1.0f}, // merdusa_megasplash_lrg_c_0019
    {35, 1712, 1919, 235, 41, -121.0f, 75.3668f, 1.0f}, // merdusa_megasplash_lrg_c_0020
    {38, 1553, 1830, 495, 191, -251.0f, 31.4f, 1.0f}, // merdusa_megasplash_lrg_e_0001
    {40, 1527, 1541, 511, 184, -256.0f, 40.4f, 1.0f}, // merdusa_megasplash_lrg_e_0002
    {49, 1119, 1824, 536, 165, -267.0f, 40.4f, 1.0f}, // merdusa_megasplash_lrg_e_0003
    {49, 1015, 1281, 553, 155, -277.0f, 47.4f, 1.0f}, // merdusa_megasplash_lrg_e_0004
    {49, 0, 829, 568, 137, -287.0f, 44.4f, 1.0f}, // merdusa_megasplash_lrg_e_0005
    {42, 1469, 1736, 577, 121, -288.0f, 48.3999f, 1.0f}, // merdusa_megasplash_lrg_e_0006
    {49, 601, 0, 596, 130, -307.0f, 50.4f, 1.0f}, // merdusa_megasplash_lrg_e_0007
    {47, 681, 1205, 625, 143, -317.0f, 46.4f, 1.0f}, // merdusa_megasplash_lrg_e_0008
    {46, 681, 1884, 628, 156, -319.0f, 40.4f, 1.0f}, // merdusa_megasplash_lrg_e_0009
    {47, 1322, 1864, 646, 173, -327.0f, 41.4f, 1.0f}, // merdusa_megasplash_lrg_e_0010
    {45, 1384, 1793, 655, 186, -331.0f, 38.4f, 1.0f}, // merdusa_megasplash_lrg_e_0011
    {46, 681, 1690, 674, 189, -340.0f, 27.4f, 1.0f}, // merdusa_megasplash_lrg_e_0012
    {47, 1322, 231, 665, 201, -336.0f, 25.4f, 1.0f}, // merdusa_megasplash_lrg_e_0013
    {46, 1357, 1690, 672, 192, -336.0f, 0.4f, 1.0f}, // merdusa_megasplash_lrg_e_0014
    {45, 701, 1793, 681, 192, -339.0494f, -15.6f, 1.0f}, // merdusa_megasplash_lrg_e_0015
    {44, 0, 1814, 690, 164, -345.9968f, -7.6f, 1.0f}, // merdusa_megasplash_lrg_e_0016
    {37, 845, 1501, 697, 142, -346.0f, -45.6f, 1.0f}, // merdusa_megasplash_lrg_e_0017
    {38, 0, 1912, 689, 128, -347.0f, -79.6f, 1.0f}, // merdusa_megasplash_lrg_e_0018
    {39, 765, 715, 429, 57, -239.0f, -159.6332f, 1.0f}, // merdusa_megasplash_lrg_e_0019
    {62, 1269, 868, 129, 118, -64.0f, 55.0f, 1.0f}, // lv3-1_octopus_cannonball_shot_0001
    {62, 1372, 332, 124, 126, -64.0f, 61.0f, 1.0f}, // lv3-1_octopus_cannonball_shot_0002
    {62, 1284, 988, 127, 121, -62.0f, 59.0f, 1.0f}, // lv3-1_octopus_cannonball_shot_0003
    {62, 1428, 1739, 125, 119, -61.0f, 57.0f, 1.0f}, // lv3-1_octopus_cannonball_shot_0004
    {58, 966, 900, 122, 131, -60.0f, 65.0f, 1.0f}, // lv3-1_octopus_cannonball_shot_0005
    {61, 1920, 1351, 125, 129, -63.0f, 63.0f, 1.0f}, // lv3-1_octopus_cannonball_shot_0006
    {52, 1947, 1807, 77, 144, -38.0f, 41.0f, 1.0f}, // lv3-1_octopus_puff_fx_0001
    {51, 1287, 1796, 88, 172, -56.0f, 53.0f, 1.0f}, // lv3-1_octopus_puff_fx_0002
    {54, 1894, 1507, 115, 199, -67.0f, 65.0f, 1.0f}, // lv3-1_octopus_puff_fx_0003_top
    {52, 1197, 1484, 112, 231, -76.0f, 79.0f, 1.0f}, // lv3-1_octopus_puff_fx_0004
    {51, 1287, 1622, 104, 172, -56.0f, 53.0f, 1.0f}, // lv3-1_octopus_puff_fx_0002_top
    {52, 1197, 1717, 127, 200, -67.0f, 65.0f, 1.0f}, // lv3-1_octopus_puff_fx_0003
    {54, 1894, 1273, 152, 232, -76.0f, 79.0f, 1.0f}, // lv3-1_octopus_puff_fx_0004_top
    {60, 1870, 479, 163, 258, -78.0f, 99.0f, 1.0f}, // lv3-1_octopus_puff_fx_0005
    {60, 1856, 957, 180, 279, -91.0f, 116.0f, 1.0f}, // lv3-1_octopus_puff_fx_0006
    {62, 302, 0, 239, 336, -126.0f, 155.0f, 1.0f}, // lv3-1_octopus_puff_fx_0007
    {61, 1306, 1512, 260, 351, -132.0f, 160.0f, 1.0f}, // lv3-1_octopus_puff_fx_0008
    {61, 369, 1681, 287, 366, -146.0f, 172.0066f, 1.0f}, // lv3-1_octopus_puff_fx_0009
    {61, 1672, 785, 298, 384, -151.0f, 188.0f, 1.0f}, // lv3-1_octopus_puff_fx_0010
    {61, 0, 871, 339, 406, -171.0f, 203.0f, 1.0f}, // lv3-1_octopus_puff_fx_0011
    {61, 0, 1279, 390, 400, -203.0f, 208.0f, 1.0f}, // lv3-1_octopus_puff_fx_0012
    {61, 423, 401, 425, 394, -227.9504f, 204.0f, 1.0f}, // lv3-1_octopus_puff_fx_0013
    {60, 1392, 957, 462, 390, -246.0f, 202.0f, 1.0f}, // lv3-1_octopus_puff_fx_0014
    {59, 1449, 522, 495, 387, -260.0f, 203.0f, 1.0f}, // lv3-1_octopus_puff_fx_0015
    {57, 523, 1656, 500, 387, -259.0f, 204.0002f, 1.0f}, // lv3-1_octopus_puff_fx_0016
    {15, 1459, 1786, 143, 151, -73.0f, 75.0f, 1.0f}, // generic_sm_explosion_a_0001
    {12, 1587, 1869, 172, 175, -87.0248f, 81.0f, 1.0f}, // generic_sm_explosion_a_0002
    {15, 656, 1813, 186, 209, -96.0f, 91.0f, 1.0f}, // generic_sm_explosion_a_0003
    {16, 1711, 0, 207, 241, -105.0f, 106.0f, 1.0f}, // generic_sm_explosion_a_0004
    {13, 1809, 1514, 222, 249, -111.0f, 112.0f, 1.0f}, // generic_sm_explosion_a_0005
    {16, 1223, 0, 240, 266, -121.0f, 120.0f, 1.0f}, // generic_sm_explosion_a_0006
    {13, 1357, 1767, 295, 277, -173.9916f, 125.016f, 1.0f}, // generic_sm_explosion_a_0007
    {16, 946, 319, 264, 291, -135.0f, 131.0f, 1.0f}, // generic_sm_explosion_a_0008
    {16, 569, 1668, 264, 302, -133.0f, 131.9838f, 1.0f}, // generic_sm_explosion_a_0009
    {16, 323, 686, 279, 326, -142.0f, 139.0f, 1.0f}, // generic_sm_explosion_a_0010
    {15, 1697, 1346, 284, 344, -142.0f, 145.0f, 1.0f}, // generic_sm_explosion_a_0011
    {16, 0, 1031, 297, 331, -151.0f, 143.0f, 1.0f}, // generic_sm_explosion_a_0012
    {16, 308, 0, 306, 342, -156.9668f, 151.0f, 1.0f}, // generic_sm_explosion_a_0013
    {15, 1037, 1080, 309, 352, -158.0f, 163.0f, 1.0f}, // generic_sm_explosion_a_0014
    {15, 981, 1443, 311, 353, -161.0f, 164.0f, 1.0f}, // generic_sm_explosion_a_0015
    {15, 1294, 1434, 319, 350, -165.0f, 166.0f, 1.0f}, // generic_sm_explosion_a_0016
    {16, 322, 344, 299, 340, -168.0f, 167.0f, 1.0f}, // generic_sm_explosion_a_0017
    {15, 1889, 451, 142, 144, -79.0f, 75.0f, 1.0f}, // generic_sm_explosion_b_0001
    {16, 1880, 243, 162, 181, -88.0f, 98.0f, 1.0f}, // generic_sm_explosion_b_0002
    {16, 1471, 267, 185, 208, -103.0f, 112.0f, 1.0f}, // generic_sm_explosion_b_0003
    {14, 821, 246, 208, 229, -116.0f, 125.0f, 1.0f}, // generic_sm_explosion_b_0004
    {15, 1824, 682, 224, 252, -121.0f, 138.0f, 1.0f}, // generic_sm_explosion_b_0005
    {13, 1809, 1253, 238, 259, -131.0f, 143.0f, 1.0f}, // generic_sm_explosion_b_0006
    {16, 1212, 319, 257, 271, -138.0f, 145.0f, 1.0f}, // generic_sm_explosion_b_0007
    {16, 898, 927, 266, 279, -145.0f, 151.0f, 1.0f}, // generic_sm_explosion_b_0008
    {16, 881, 632, 282, 293, -149.0f, 155.0f, 1.0f}, // generic_sm_explosion_b_0009
    {16, 301, 1360, 299, 306, -161.0f, 161.0f, 1.0f}, // generic_sm_explosion_b_0010
    {16, 915, 0, 306, 317, -164.0f, 168.0f, 1.0f}, // generic_sm_explosion_b_0011
    {16, 299, 1031, 317, 327, -172.0f, 172.0f, 1.0f}, // generic_sm_explosion_b_0012
    {16, 0, 689, 321, 340, -171.0159f, 179.0f, 1.0f}, // generic_sm_explosion_b_0013
    {15, 0, 1455, 328, 357, -173.0f, 194.0f, 1.0f}, // generic_sm_explosion_b_0014
    {15, 711, 711, 331, 366, -169.0f, 197.0f, 1.0f}, // generic_sm_explosion_b_0015
    {15, 775, 326, 336, 383, -177.0f, 208.0f, 1.0f}, // generic_sm_explosion_b_0016
    {15, 0, 324, 344, 396, -177.0f, 217.0f, 1.0f}, // generic_sm_explosion_b_0017
    {15, 408, 0, 365, 401, -195.0f, 219.0f, 1.0f}, // generic_sm_explosion_b_0018
    {14, 1619, 1189, 357, 409, -189.0f, 224.0f, 1.0f}, // generic_sm_explosion_b_0019
    {15, 1169, 0, 368, 391, -191.0f, 220.0f, 1.0f}, // generic_sm_explosion_b_0020
    {15, 1889, 306, 147, 143, -77.0f, 68.0f, 1.0f}, // generic_sm_explosion_c_0001
    {16, 1409, 847, 164, 160, -92.0f, 80.0f, 1.0f}, // generic_sm_explosion_c_0002
    {16, 1853, 650, 170, 192, -91.0f, 89.0f, 1.0f}, // generic_sm_explosion_c_0003
    {16, 1658, 454, 193, 206, -108.0f, 100.0f, 1.0f}, // generic_sm_explosion_c_0004
    {11, 1442, 1818, 203, 223, -110.0f, 110.0f, 1.0f}, // generic_sm_explosion_c_0005
    {14, 862, 962, 216, 246, -121.0f, 124.0f, 1.0f}, // generic_sm_explosion_c_0006
    {12, 1811, 1066, 225, 256, -125.0f, 128.0f, 1.0f}, // generic_sm_explosion_c_0007
    {16, 1165, 612, 242, 273, -134.0f, 138.0f, 1.0f}, // generic_sm_explosion_c_0008
    {14, 1312, 1734, 253, 285, -140.0f, 142.0f, 1.0f}, // generic_sm_explosion_c_0009
    {16, 602, 1360, 268, 300, -148.0f, 151.0426f, 1.0f}, // generic_sm_explosion_c_0010
    {16, 293, 1696, 274, 308, -149.0f, 157.0f, 1.0f}, // generic_sm_explosion_c_0011
    {16, 0, 1696, 291, 316, -159.0f, 162.0f, 1.0f}, // generic_sm_explosion_c_0012
    {16, 0, 1364, 299, 330, -161.0f, 168.0f, 1.0f}, // generic_sm_explosion_c_0013
    {16, 0, 0, 306, 343, -163.0f, 170.0f, 1.0f}, // generic_sm_explosion_c_0014
    {15, 658, 1453, 321, 354, -170.0f, 178.0f, 1.0f}, // generic_sm_explosion_c_0015
    {15, 705, 1079, 330, 362, -175.0f, 184.0f, 1.0f}, // generic_sm_explosion_c_0016
    {15, 0, 722, 338, 371, -179.0f, 187.0f, 1.0f}, // generic_sm_explosion_c_0017
    {15, 1539, 306, 348, 374, -188.0f, 191.0f, 1.0f}, // generic_sm_explosion_c_0018
    {15, 346, 403, 363, 376, -193.0f, 194.0f, 1.0f}, // generic_sm_explosion_c_0019
    {15, 440, 1813, 214, 200, -95.5f, 99.5f, 1.0f}, // sm_generic_lightning_0001
    {14, 576, 962, 284, 241, -143.5f, 134.5f, 1.0f}, // sm_generic_lightning_0002
    {15, 1348, 1080, 347, 287, -183.5f, 165.5f, 1.0f}, // sm_generic_lightning_0003
    {15, 1113, 393, 374, 321, -196.5f, 184.5f, 1.0f}, // sm_generic_lightning_0004
    {14, 1631, 479, 410, 361, -220.5f, 197.5f, 1.0f}, // sm_generic_lightning_0005
    {14, 1126, 1362, 439, 370, -217.5f, 194.5f, 1.0f}, // sm_generic_lightning_0006
    {14, 1126, 939, 491, 421, -256.5f, 221.5f, 1.0f}, // sm_generic_lightning_0007
    {14, 1115, 479, 514, 458, -267.5f, 229.5f, 1.0f}, // sm_generic_lightning_0008
    {14, 579, 479, 534, 481, -281.5f, 242.5f, 1.0f}, // sm_generic_lightning_0009
    {14, 570, 1210, 554, 498, -290.5f, 252.5f, 1.0f}, // sm_generic_lightning_0010
    {14, 0, 246, 577, 506, -303.5f, 256.5f, 1.0f}, // sm_generic_lightning_0011
    {13, 1973, 413, 67, 121, -56.0f, 61.0f, 1.0f}, // sm_generic_star_a_0001
    {16, 1711, 243, 167, 209, -110.0328f, 107.0001f, 1.0f}, // sm_generic_star_a_0002
    {16, 1465, 0, 244, 265, -145.0f, 146.0f, 1.0f}, // sm_generic_star_a_0003
    {16, 872, 1310, 279, 275, -151.0f, 152.0f, 1.0f}, // sm_generic_star_a_0004
    {16, 623, 339, 321, 291, -161.0f, 163.0f, 1.0f}, // sm_generic_star_a_0005
    {15, 1697, 1046, 345, 298, -163.0f, 164.0f, 1.0f}, // sm_generic_star_a_0006
    {15, 340, 781, 363, 307, -167.0f, 171.0f, 1.0f}, // sm_generic_star_a_0007
    {14, 929, 1734, 381, 312, -170.9504f, 173.0f, 1.0f}, // sm_generic_star_a_0008
    {15, 775, 0, 392, 324, -174.0f, 175.0f, 1.0f}, // sm_generic_star_a_0009
    {14, 521, 1710, 406, 337, -181.0f, 185.0f, 1.0f}, // sm_generic_star_a_0010
    {14, 1567, 1600, 408, 341, -180.0f, 183.0494f, 1.0f}, // sm_generic_star_a_0011
    {14, 1631, 842, 410, 345, -177.0f, 182.0f, 1.0f}, // sm_generic_star_a_0012
    {15, 0, 0, 406, 322, -171.0f, 176.0f, 1.0f}, // sm_generic_star_a_0013
    {15, 1539, 0, 375, 304, -147.0f, 174.0f, 1.0f}, // sm_generic_star_a_0014
    {16, 1471, 477, 171, 201, 54.0f, 77.0f, 1.0f}, // sm_generic_star_a_0015
    {11, 1950, 1938, 85, 104, -42.9937f, 48.0f, 1.0f}, // sm_generic_star_b_0001
    {12, 1761, 1869, 141, 173, -79.0f, 73.0399f, 1.0f}, // sm_generic_star_b_0002
    {15, 1252, 1798, 205, 243, -102.0f, 113.0f, 1.0f}, // sm_generic_star_b_0003
    {16, 618, 1011, 278, 297, -142.0959f, 148.0f, 1.0f}, // sm_generic_star_b_0004
    {16, 604, 686, 275, 323, -133.0f, 161.0f, 1.0f}, // sm_generic_star_b_0005
    {16, 616, 0, 297, 337, -150.0f, 169.0f, 1.0f}, // sm_generic_star_b_0006
    {15, 1615, 1692, 312, 343, -161.0f, 171.0f, 1.0f}, // sm_generic_star_b_0007
    {15, 330, 1455, 326, 356, -167.0f, 177.0f, 1.0f}, // sm_generic_star_b_0008
    {15, 340, 1090, 333, 361, -173.0f, 179.0f, 1.0f}, // sm_generic_star_b_0009
    {15, 1489, 682, 333, 362, -173.0f, 180.0f, 1.0f}, // sm_generic_star_b_0010
    {15, 1044, 716, 333, 362, -181.0f, 175.0f, 1.0f}, // sm_generic_star_b_0011
    {15, 0, 1095, 331, 358, -178.0f, 171.0f, 1.0f}, // sm_generic_star_b_0012
    {16, 0, 345, 320, 342, -176.0f, 161.0f, 1.0f}, // sm_generic_star_b_0013
    {16, 835, 1662, 280, 277, -172.0f, 101.0f, 1.0f}, // sm_generic_star_b_0014
    {62, 0, 1336, 273, 311, -117.5f, 157.5f, 1.0f}, // generic_lg_explosion_a_0001
    {60, 0, 490, 455, 479, -211.5f, 236.5f, 1.0f}, // generic_lg_explosion_a_0002
    {59, 1574, 0, 463, 505, -221.5f, 243.5f, 1.0f}, // generic_lg_explosion_a_0003
    {59, 0, 450, 478, 522, -232.5f, 250.5f, 1.0f}, // generic_lg_explosion_a_0004
    {58, 480, 557, 484, 542, -238.4506f, 259.5f, 1.0f}, // generic_lg_explosion_a_0005
    {58, 0, 0, 512, 555, -256.5f, 264.5f, 1.0f}, // generic_lg_explosion_a_0006
    {57, 523, 1093, 509, 561, -252.5f, 267.5f, 1.0f}, // generic_lg_explosion_a_0007
    {57, 0, 1172, 521, 570, -258.5f, 270.5f, 1.0f}, // generic_lg_explosion_a_0008
    {57, 552, 512, 534, 579, -264.5f, 277.5f, 1.0f}, // generic_lg_explosion_a_0009
    {57, 0, 0, 550, 592, -273.5f, 283.5f, 1.0f}, // generic_lg_explosion_a_0010
    {56, 934, 0, 555, 603, -273.5244f, 290.5f, 1.0f}, // generic_lg_explosion_a_0011
    {56, 451, 618, 564, 607, -282.5f, 291.5f, 1.0f}, // generic_lg_explosion_a_0012
    {56, 354, 0, 578, 616, -286.5f, 298.5f, 1.0f}, // generic_lg_explosion_a_0013
    {55, 1442, 626, 579, 623, -286.5f, 303.5f, 1.0f}, // generic_lg_explosion_a_0014
    {55, 543, 0, 584, 637, -288.5332f, 314.5f, 1.0f}, // generic_lg_explosion_a_0015
    {54, 715, 650, 583, 645, -300.5f, 317.5f, 1.0f}, // generic_lg_explosion_a_0016
    {54, 470, 0, 566, 648, -298.5273f, 321.4998f, 1.0f}, // generic_lg_explosion_a_0017
    {54, 248, 1328, 568, 650, -297.4506f, 319.5f, 1.0f}, // generic_lg_explosion_a_0018
    {54, 1038, 0, 487, 644, -306.5f, 319.5f, 1.0f}, // generic_lg_explosion_a_0019
    {55, 1442, 1251, 489, 620, -307.5f, 311.5f, 1.0f}, // generic_lg_explosion_a_0020
    {57, 1447, 1876, 141, 140, -74.5f, 58.5f, 1.0f}, // generic_lg_explosion_b_0001
    {62, 300, 1524, 246, 276, -153.5f, 85.5f, 1.0f}, // generic_lg_explosion_b_0002
    {62, 268, 1015, 307, 288, -151.5332f, 129.5331f, 1.0f}, // generic_lg_explosion_b_0003
    {61, 392, 1163, 377, 339, -187.5f, 161.5f, 1.0f}, // generic_lg_explosion_b_0004
    {61, 365, 797, 407, 364, -194.5f, 168.5f, 1.0f}, // generic_lg_explosion_b_0005
    {58, 0, 1662, 432, 380, -209.5f, 169.5f, 1.0f}, // generic_lg_explosion_b_0006
    {61, 423, 0, 443, 399, -216.5f, 186.5f, 1.0f}, // generic_lg_explosion_b_0007
    {60, 467, 423, 483, 450, -238.5f, 215.5f, 1.0f}, // generic_lg_explosion_b_0008
    {60, 1429, 0, 478, 477, -242.5491f, 232.5f, 1.0f}, // generic_lg_explosion_b_0009
    {60, 0, 0, 465, 488, -250.5f, 238.5f, 1.0f}, // generic_lg_explosion_b_0010
    {59, 984, 522, 463, 499, -250.5f, 243.5f, 1.0f}, // generic_lg_explosion_b_0011
    {59, 0, 974, 478, 519, -256.4958f, 254.5f, 1.0f}, // generic_lg_explosion_b_0012
    {58, 1091, 1400, 487, 530, -262.5f, 258.5f, 1.0f}, // generic_lg_explosion_b_0013
    {58, 1502, 422, 503, 531, -271.5f, 264.5f, 1.0f}, // generic_lg_explosion_b_0014
    {62, 796, 0, 186, 183, -106.5f, 98.5f, 1.0f}, // generic_lg_explosion_c_0001
    {61, 868, 0, 368, 437, -204.5f, 196.5f, 1.0f}, // generic_lg_explosion_c_0002
    {59, 1508, 1309, 422, 492, -231.5f, 240.5f, 1.0f}, // generic_lg_explosion_c_0003
    {58, 0, 557, 478, 555, -276.5f, 271.5f, 1.0f}, // generic_lg_explosion_c_0004
    {57, 1144, 0, 540, 586, -306.5f, 286.5f, 1.0f}, // generic_lg_explosion_c_0005
    {56, 1017, 605, 572, 599, -330.5f, 296.5f, 1.0f}, // generic_lg_explosion_c_0006
    {55, 1129, 0, 607, 624, -348.5f, 307.5f, 1.0f}, // generic_lg_explosion_c_0007
    {55, 0, 642, 619, 637, -353.5f, 311.5f, 1.0f}, // generic_lg_explosion_c_0008
    {53, 1381, 613, 663, 658, -380.5f, 322.5496f, 1.0f}, // generic_lg_explosion_c_0009
    {53, 0, 688, 668, 669, -381.5f, 325.5f, 1.0f}, // generic_lg_explosion_c_0010
    {53, 700, 613, 679, 681, -386.5f, 334.4933f, 1.0f}, // generic_lg_explosion_c_0011
    {53, 0, 0, 698, 686, -401.5f, 341.5f, 1.0f}, // generic_lg_explosion_c_0012
    {56, 447, 1242, 612, 576, -403.5f, 250.5f, 1.0f}, // generic_lg_explosion_c_0013
    {52, 1329, 1476, 616, 569, -405.4368f, 241.5f, 1.0f}, // generic_lg_explosion_c_0014
    {60, 956, 0, 471, 484, -252.5f, 251.5f, 1.0f}, // generic_lg_explosion_c_0015
    {59, 518, 1029, 483, 500, -255.5f, 262.5f, 1.0f}, // generic_lg_explosion_c_0016
    {59, 480, 522, 502, 505, -268.4505f, 262.5f, 1.0f}, // generic_lg_explosion_c_0017
    {59, 1052, 0, 520, 520, -274.5f, 272.5f, 1.0f}, // generic_lg_explosion_c_0018
    {59, 528, 0, 522, 520, -272.5f, 272.5f, 1.0f}, // generic_lg_explosion_c_0019
    {58, 554, 1101, 535, 534, -279.5f, 282.5f, 1.0f}, // generic_lg_explosion_c_0020
    {58, 0, 1114, 552, 546, -289.5f, 288.5f, 1.0f}, // generic_lg_explosion_c_0021
    {57, 1034, 1136, 560, 543, -289.5f, 294.5f, 1.0f}, // generic_lg_explosion_c_0022
    {57, 1088, 588, 562, 546, -291.5f, 300.5f, 1.0f}, // generic_lg_explosion_c_0023
    {62, 1036, 1769, 257, 243, -114.0f, 122.0f, 1.0f}, // lg_generic_lightning_0001
    {61, 1568, 1759, 340, 287, -173.0f, 160.0f, 1.0f}, // lg_generic_lightning_0002
    {57, 1025, 1681, 420, 346, -221.0f, 198.0f, 1.0f}, // lg_generic_lightning_0003
    {60, 863, 1354, 452, 387, -237.0f, 222.0f, 1.0f}, // lg_generic_lightning_0004
    {59, 518, 1531, 494, 434, -266.0f, 238.0f, 1.0f}, // lg_generic_lightning_0005
    {59, 0, 0, 526, 448, -261.0f, 236.0f, 1.0f}, // lg_generic_lightning_0006
    {57, 552, 0, 590, 510, -309.0f, 267.0f, 1.0f}, // lg_generic_lightning_0007
    {51, 1395, 1494, 620, 546, -323.0f, 274.0f, 1.0f}, // lg_generic_lightning_0008
    {53, 1398, 0, 644, 577, -339.0f, 292.0f, 1.0f}, // lg_generic_lightning_0009
    {53, 0, 1359, 668, 600, -350.9999f, 304.0f, 1.0f}, // lg_generic_lightning_0010
    {53, 700, 0, 696, 611, -366.0f, 310.0051f, 1.0f}, // lg_generic_lightning_0011
    {52, 1947, 1649, 90, 156, -73.0f, 76.0f, 1.0f}, // lg_generic_star_a_0001
    {62, 548, 1779, 219, 268, -143.0f, 136.0f, 1.0f}, // lg_generic_star_a_0002
    {62, 0, 350, 320, 343, -190.0f, 187.0f, 1.0f}, // lg_generic_star_a_0003
    {61, 0, 1681, 367, 357, -200.0f, 197.0f, 1.0f}, // lg_generic_star_a_0004
    {61, 1238, 390, 419, 379, -210.0f, 212.0f, 1.0f}, // lg_generic_star_a_0005
    {60, 931, 963, 454, 389, -215.0f, 214.0f, 1.0f}, // lg_generic_star_a_0006
    {60, 457, 875, 472, 400, -217.9836f, 220.0f, 1.0f}, // lg_generic_star_a_0007
    {58, 554, 1637, 502, 409, -225.0f, 224.0f, 1.0f}, // lg_generic_star_a_0008
    {59, 0, 1495, 516, 423, -230.0f, 228.0f, 1.0f}, // lg_generic_star_a_0009
    {58, 1091, 955, 531, 443, -238.0f, 241.0f, 1.0f}, // lg_generic_star_a_0010
    {58, 966, 453, 534, 445, -238.0f, 238.0f, 1.0f}, // lg_generic_star_a_0011
    {58, 514, 0, 537, 451, -231.0f, 237.0f, 1.0f}, // lg_generic_star_a_0012
    {58, 1502, 0, 533, 420, -224.0f, 229.0f, 1.0f}, // lg_generic_star_a_0013
    {59, 1449, 911, 493, 396, -194.0f, 226.0332f, 1.0f}, // lg_generic_star_a_0014
    {62, 819, 1509, 226, 258, 69.0f, 96.0f, 1.0f}, // lg_generic_star_a_0015
    {55, 1933, 1425, 111, 134, -58.0f, 61.0f, 1.0f}, // lg_generic_star_b_0001
    {62, 300, 1802, 185, 224, -103.0f, 94.0f, 1.0f}, // lg_generic_star_b_0002
    {62, 0, 1015, 266, 319, -132.0f, 147.0f, 1.0f}, // lg_generic_star_b_0003
    {61, 1238, 0, 419, 388, -243.0f, 193.0f, 1.0f}, // lg_generic_star_b_0004
    {61, 0, 448, 363, 421, -176.0f, 209.0f, 1.0f}, // lg_generic_star_b_0005
    {58, 1624, 955, 389, 438, -196.0f, 219.0f, 1.0f}, // lg_generic_star_b_0006
    {58, 1053, 0, 408, 451, -210.0f, 223.0f, 1.0f}, // lg_generic_star_b_0007
    {60, 435, 1444, 426, 464, -218.0f, 230.0f, 1.0f}, // lg_generic_star_b_0008
    {60, 0, 971, 437, 471, -226.0f, 233.0f, 1.0f}, // lg_generic_star_b_0009
    {60, 952, 486, 438, 475, -229.0f, 234.0f, 1.0f}, // lg_generic_star_b_0010
    {60, 1429, 479, 439, 476, -237.0f, 228.0f, 1.0f}, // lg_generic_star_b_0011
    {60, 0, 1444, 433, 469, -236.0f, 222.0f, 1.0f}, // lg_generic_star_b_0012
    {61, 0, 0, 421, 446, -233.0f, 207.0f, 1.0f}, // lg_generic_star_b_0013
    {61, 1171, 1147, 365, 363, -224.0f, 128.0032f, 1.0f}, // lg_generic_star_b_0014
    {38, 815, 0, 164, 206, -78.0f, 101.0f, 1.0f}, // boss_explosion_0001
    {49, 1673, 1508, 330, 328, -161.0f, 159.0f, 1.0f}, // boss_explosion_0002
    {46, 1596, 0, 452, 464, -220.0f, 229.0f, 1.0f}, // boss_explosion_0003
    {49, 601, 132, 593, 590, -273.0f, 286.0f, 1.0f}, // boss_explosion_0004
    {47, 554, 0, 671, 662, -310.0f, 323.0f, 1.0f}, // boss_explosion_0005
    {45, 0, 0, 676, 706, -315.0f, 349.0f, 1.0f}, // boss_explosion_0006
    {43, 595, 1152, 672, 724, -315.0f, 368.0f, 1.0f}, // boss_explosion_0007
    {44, 0, 0, 661, 721, -304.0f, 363.9507f, 1.0f}, // boss_explosion_0008
    {43, 1269, 653, 662, 723, -307.0493f, 364.9752f, 1.0f}, // boss_explosion_0009
    {48, 0, 0, 655, 559, -309.9821f, 302.0001f, 1.0f}, // boss_explosion_0010
    {48, 657, 338, 646, 495, -301.0036f, 237.9508f, 1.0f}, // boss_explosion_0011
    {62, 1047, 1411, 181, 178, -97.5274f, 93.0f, 1.0f}, // lv3-1_rock_pieces_a_0001
    {62, 964, 1081, 186, 143, -95.5f, 69.0f, 1.0f}, // lv3-1_rock_pieces_a_0002
    {62, 945, 978, 188, 101, -101.5f, 39.0f, 1.0f}, // lv3-1_rock_pieces_a_0003
    {62, 642, 729, 194, 122, -94.5f, 50.0f, 1.0f}, // lv3-1_rock_pieces_a_0004
    {62, 839, 485, 191, 147, -98.5f, 81.0f, 1.0f}, // lv3-1_rock_pieces_a_0005
    {62, 774, 1093, 188, 151, -93.5f, 80.0f, 1.0f}, // lv3-1_rock_pieces_a_0006
    {61, 1306, 1865, 199, 108, -91.5f, 52.0f, 1.0f}, // lv3-1_rock_pieces_a_0007
    {62, 652, 485, 185, 115, -88.5f, 55.0f, 1.0f}, // lv3-1_rock_pieces_a_0008
    {62, 1201, 346, 169, 155, -86.5f, 80.0f, 1.0f}, // lv3-1_rock_pieces_a_0009
    {62, 1033, 622, 171, 156, -80.5f, 79.0f, 1.0f}, // lv3-1_rock_pieces_b_0001
    {62, 948, 837, 187, 137, -93.5f, 62.0f, 1.0f}, // lv3-1_rock_pieces_b_0002
    {62, 1356, 171, 160, 159, -82.5f, 72.0f, 1.0f}, // lv3-1_rock_pieces_b_0003
    {57, 392, 594, 145, 191, -66.5f, 89.0f, 1.0f}, // lv3-1_rock_pieces_b_0004
    {62, 1032, 270, 154, 177, -64.5f, 80.0f, 1.0f}, // lv3-1_rock_pieces_b_0005
    {61, 658, 1851, 204, 188, -102.5f, 82.0f, 1.0f}, // lv3-1_rock_pieces_b_0006
    {62, 984, 0, 182, 149, -76.5f, 83.0f, 1.0f}, // lv3-1_rock_pieces_b_0007
    {61, 1890, 1171, 153, 178, -72.5f, 94.0f, 1.0f}, // lv3-1_rock_pieces_b_0008
    {57, 1447, 1681, 138, 193, -67.5f, 109.0f, 1.0f}, // lv3-1_rock_pieces_b_0009
    {62, 1168, 0, 165, 172, -85.5f, 95.0f, 1.0f}, // lv3-1_rock_pieces_c_0001
    {55, 1933, 1251, 113, 172, -59.5f, 94.0f, 1.0f}, // lv3-1_rock_pieces_c_0002
    {52, 1947, 1476, 76, 171, -40.5f, 95.0f, 1.0f}, // lv3-1_rock_pieces_c_0003
    {57, 392, 969, 125, 162, -58.5f, 90.0f, 1.0f}, // lv3-1_rock_pieces_c_0004
    {61, 595, 1504, 172, 167, -74.5f, 93.0f, 1.0f}, // lv3-1_rock_pieces_c_0005
    {62, 1229, 1591, 176, 171, -95.5f, 96.0f, 1.0f}, // lv3-1_rock_pieces_c_0006
    {62, 1335, 0, 160, 169, -80.5f, 98.0f, 1.0f}, // lv3-1_rock_pieces_c_0007
    {62, 1032, 449, 167, 171, -85.5491f, 95.9509f, 1.0f}, // lv3-1_rock_pieces_c_0008
    {62, 1188, 174, 166, 170, -86.5f, 95.0f, 1.0f}, // lv3-1_rock_pieces_c_0009
    {56, 1960, 1126, 78, 111, -51.5f, 72.0f, 1.0f}, // lv3-1_rock_pieces_d_0001
    {53, 1527, 1965, 83, 79, -56.5f, 48.0f, 1.0f}, // lv3-1_rock_pieces_d_0002
    {54, 640, 1980, 82, 60, -57.5f, 35.0f, 1.0f}, // lv3-1_rock_pieces_d_0003
    {51, 1287, 1970, 94, 76, -53.5f, 44.0f, 1.0f}, // lv3-1_rock_pieces_d_0004
    {56, 1960, 1239, 85, 91, -53.5f, 53.9646f, 1.0f}, // lv3-1_rock_pieces_d_0005
    {56, 1960, 1332, 86, 78, -50.5f, 51.0f, 1.0f}, // lv3-1_rock_pieces_d_0006
    {55, 1207, 1797, 81, 69, -47.5f, 50.0f, 1.0f}, // lv3-1_rock_pieces_d_0007
    {56, 1507, 1676, 89, 83, -54.5f, 59.0f, 1.0f}, // lv3-1_rock_pieces_d_0008
    {52, 1947, 1953, 79, 95, -50.5f, 68.0f, 1.0f}, // lv3-1_rock_pieces_d_0009
    {61, 392, 1504, 201, 160, -101.4744f, 85.0f, 1.0f}, // lv3-1_rock_pieces_e_0001
    {57, 392, 787, 152, 180, -76.5f, 86.0f, 1.0f}, // lv3-1_rock_pieces_e_0002
    {53, 1877, 1707, 146, 205, -70.5f, 101.0f, 1.0f}, // lv3-1_rock_pieces_e_0003
    {62, 846, 299, 184, 169, -94.5f, 87.0f, 1.0f}, // lv3-1_rock_pieces_e_0004
    {60, 439, 1277, 203, 144, -108.5f, 76.0f, 1.0f}, // lv3-1_rock_pieces_e_0005
    {62, 1000, 1226, 179, 183, -85.5f, 96.0f, 1.0f}, // lv3-1_rock_pieces_e_0006
    {54, 1894, 1708, 145, 193, -64.5f, 107.0f, 1.0f}, // lv3-1_rock_pieces_e_0007
    {62, 827, 1246, 171, 187, -88.5f, 93.0f, 1.0f}, // lv3-1_rock_pieces_e_0008
    {62, 1047, 1591, 180, 151, -78.5f, 71.0f, 1.0f}, // lv3-1_rock_pieces_e_0009
    {15, 0, 1814, 221, 219, -1.12f, 1.11f, 0.01f}, // death_card_mugshot_lvl3_1
};
static constexpr Water water[] = {
    {0, 70, 97, -1251.0f, 1251.0f, -147.2124f}, // Water_1
    {0, 92, 129, -1625.3022f, 1625.3022f, -136.5f}, // Water_2
    {7, 114, 158, -1033.0f, 1033.0f, -84.3159f}, // Water_3
    {18, 131, 178, -1051.0f, 1051.0f, -86.2148f}, // Water_4
    {42, 147, 189, -620.0f, 620.0f, -52.0f}, // Water_5
    {59, 159, 199, -525.5f, 525.5f, -45.5f}, // Water_6
};
static constexpr Decor decor[] = {
    {528, 1719.0039f, 65.0f, 0.9f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1805, 0, -1, 0, -17101.4546f, 51481.5326f}, // LevelArt/BG/Landscape/lv3-1_far_sky-scroll
    {505, 1150.8496f, 375.2f, 0.85f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1705, 0, -1, 0, 364.6693f, 14979.992f}, // LevelArt/BG/Landscape/lv3-1_far_sky_cloud_0001
    {481, -463.998f, 174.6f, 0.85f, -0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -1704, 0, -1, 0, -12338.3148f, 6151.6745f}, // LevelArt/BG/Landscape/lv3-1_far_sky_cloud_0004
    {484, 343.3008f, 158.4f, 0.85f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1704, 0, -1, 0, -6012.3228f, 10589.6665f}, // LevelArt/BG/Landscape/lv3-1_far_sky_cloud_0005
    {526, 2510.3496f, 21.2221f, 0.85f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1704, 0, -1, 0, 2628.0027f, 30843.3253f}, // rt/BG/Landscape/lv3-1_far_sky_clouds_big_fluffy_loop
    {536, 3691.1055f, 229.2f, 0.85f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1703, 0, -1, 0, 15773.042f, 33441.698f}, // LevelArt/BG/Landscape/lv3-1_far_sky_clouds_storm_big
    {496, 3450.0469f, -176.4968f, 0.75f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1505, 0, -1, 0, 4509.5908f, 23090.7844f}, // elArt/BG/Landscape/lv3-1_far_harbour_hills_start (1)
    {532, 8932.508f, -19.8977f, 0.75f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1505, 0, -1, 0, 25993.4321f, 45466.6319f}, // LevelArt/BG/Buildings/lv3-1_cityscape_loop
    {533, 6276.754f, -19.8977f, 0.75f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1504, 0, -1, 0, 17482.4192f, 32731.6128f}, // LevelArt/BG/Buildings/lv3-1_cityscape_start
    {443, 227.4062f, 74.4f, 0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1305, 0, -1, 0, -4594.9799f, 5894.4441f}, // LevelArt/BG/Landscape/lv3-1_far_harbour_hills_loop
    {496, 1083.4023f, 90.25f, 0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1304, 0, -1, 0, -3540.7054f, 9731.5757f}, // LevelArt/BG/Landscape/lv3-1_far_harbour_hills_start
    {451, 1163.5508f, -142.2781f, 0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1303, 0, -1, 0, -474.5669f, 7123.4286f}, // LevelArt/BG/Landscape/lv3-1_bg_ocean_harbour_loop
    {462, 4624.8086f, -507.9478f, 0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1303, 0, -1, 0, -5045.9731f, 31473.4509f}, // LevelArt/BG/Landscape/lv3-1_bg_ocean_far_loop
    {462, 12763.9f, -507.9478f, 0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1302, 0, -1, 0, 18208.5737f, 54727.9977f}, // LevelArt/BG/Landscape/lv3-1_bg_ocean_far_loop (1)
    {451, 1901.6533f, -142.2781f, 0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1302, 0, -1, 0, 1634.2974f, 9232.2929f}, // evelArt/BG/Landscape/lv3-1_bg_ocean_harbour_loop (1)
    {463, 463.2519f, -26.55f, 0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1301, 0, -1, 0, -4784.7275f, 7431.8813f}, // LevelArt/BG/Landscape/lv3-1_bg_harbour-start
    {535, 7360.802f, -275.1376f, 0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1301, 0, -1, 0, 18100.4366f, 23961.2891f}, // elArt/BG/Buildings/far_lv3-1_bg_building_single_0001
    {489, 8051.8047f, -320.2374f, 0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1205, 0, -1, 0, 17454.1388f, 22804.8847f}, // elArt/BG/Buildings/far_lv3-1_bg_building_single_0004
    {494, 10953.064f, -308.5938f, 0.6f, 0.8252f, 0.8252f, 0.0f, 255, 255, 255, 255, -1205, 0, -1, 0, 24643.419f, 30121.901f}, // /Buildings/far_lv3-1_bg_building_hotel_acme_shipping
    {500, 9531.501f, -355.8779f, 0.6f, 0.8176f, 0.8176f, 0.0f, 255, 255, 255, 255, -1205, 0, -1, 0, 21033.1961f, 26624.3089f}, // LevelArt/BG/Buildings/far_lv3-1_bg_shipping_crate
    {523, 4844.0024f, -103.7975f, 0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1205, 0, -1, 0, 9749.633f, 14470.379f}, // G/Buildings/far_lv3-1_bg_building_sign_supermint_gum
    {470, 4837.804f, -337.7973f, 0.6f, 1.0f, 0.8f, 0.0f, 255, 255, 255, 255, -1204, 0, -1, 0, 9567.887f, 14621.133f}, // elArt/BG/Buildings/far_lv3-1_bg_building_single_0007
    {521, 12982.0f, 390.0f, 0.0f, 0.8f, 0.85f, 0.0f, 255, 255, 255, 255, -1204, 0, -1, 0, 10914.4509f, 15049.5491f}, // Art/BG/Buildings/far_lv3-1_bg_building_macnamara (1)
    {371, 3987.4102f, -307.8841f, 0.6f, 0.8f, 0.85f, 0.0f, 255, 255, 255, 255, -1203, 0, -1, 0, 6636.715f, 13300.336f}, // evelArt/BG/Buildings/far_lv3-1_bg_building_macnamara
    {292, 9724.05f, -368.3472f, 0.55f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1105, 0, -1, 0, 19349.7796f, 23868.2204f}, // elArt/BG/Buildings/far_lv3-1_bg_building_single_0002
    {501, 2963.3499f, -58.7158f, 0.55f, -0.731f, 0.731f, 1.4234f, 255, 255, 255, 255, -1105, 0, -1, 0, 4374.2561f, 8796.1879f}, // elArt/BG/Buildings/far_lv3-1_bg_building_single_0005
    {520, 11891.393f, -105.1277f, 0.55f, 0.8937f, 0.8937f, 0.0f, 255, 255, 255, 255, -1105, 0, -1, 0, 24301.2822f, 28549.3534f}, // uildings/far_lv3-1_bg_building_sign_casino_billboard
    {525, 6450.8994f, -164.8207f, 0.55f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -1105, 0, -1, 0, 12282.1116f, 16388.5524f}, // t/BG/Buildings/far_lv3-1_bg_building_sign_car_tuneup
    {460, 11881.393f, -374.1177f, 0.55f, 0.8937f, 0.8937f, 0.0f, 255, 255, 255, 255, -1104, 0, -1, 0, 24197.638f, 28608.5531f}, // t/BG/Buildings/far_lv3-1_bg_building_single_0001 (1)
    {493, 6417.298f, -393.3212f, 0.55f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -1104, 0, -1, 0, 11966.5529f, 16554.7716f}, // elArt/BG/Buildings/far_lv3-1_bg_building_single_0008
    {460, 3227.2234f, -211.286f, 0.55f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1104, 0, -1, 0, 4912.3871f, 9430.828f}, // elArt/BG/Buildings/far_lv3-1_bg_building_single_0003
    {368, 9794.305f, -99.4f, 0.5f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -1005, 0, -1, 0, 17659.9116f, 21517.3084f}, // G/Buildings/far_lv3-1_bg_building_sign_tyrus_gardens
    {472, 7606.006f, -362.0127f, 0.5f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -1005, 0, -1, 0, 12790.5136f, 17633.5104f}, // /BG/Buildings/near_lv3-1_bg_building_bank_mdhr_docks
    {475, 8287.506f, -73.0125f, 0.5f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -1005, 0, -1, 0, 14571.9136f, 18578.1104f}, // ildings/near_lv3-1_bg_building_sign_casino_billboard
    {487, 6673.0103f, -352.9603f, 0.5f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -1005, 0, -1, 0, 11133.3222f, 15558.719f}, // lArt/BG/Buildings/near_lv3-1_bg_building_single_0004
    {446, 9295.508f, -363.2f, 0.5f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -1004, 0, -1, 0, 15556.7176f, 21625.3144f}, // velArt/BG/Buildings/near_lv3-1_bg_building_macnamara
    {530, 8267.502f, -412.0127f, 0.5f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -1004, 0, -1, 0, 14442.3056f, 18627.7024f}, // LevelArt/BG/Buildings/near_lv3-1_bg_building_school
    {492, 20152.5f, -939.2003f, 0.5f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1002, 0, -1, 0, 27237.7778f, 53372.2222f}, // LevelArt/BG/Landscape/lv3-1_bg_main_water_loop (1)
    {483, 11305.933f, -74.9368f, 0.5f, 0.8f, 0.78f, 0.0f, 255, 255, 255, 255, -1001, 0, -1, 0, 20652.7676f, 24570.9644f}, // /BG/Buildings/near_lv3-1_bg_building_sign_car_tuneup
    {516, 15097.01f, -534.5f, 0.5f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1001, 0, -1, 0, 26868.7216f, 33519.3184f}, // BG/Landscape/near_lv3-1_bg_building_sign_rocky_shoal
    {517, 10583.077f, -23.9919f, 0.5f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -1001, 0, -1, 0, 19240.6556f, 23091.6524f}, // /Buildings/near_lv3-1_bg_building_sign_supermint_gum
    {500, 2760.0256f, -293.0435f, 0.5f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1000, 0, -1, 0, 3136.7528f, 7903.3496f}, // evelArt/BG/Buildings/far_lv3-1_bg_shipping_crate (1)
    {524, 12649.933f, -363.9919f, 0.5f, 0.8f, 0.78f, 0.0f, 255, 255, 255, 255, -1000, 0, -1, 0, 22452.7676f, 28146.9644f}, // Buildings/near_lv3-1_bg_building_hotel_acme_shipping
    {478, 10604.593f, -336.0001f, 0.5f, 0.85f, 0.85f, 0.0f, 255, 255, 255, 255, -980, 0, -1, 0, 19088.5876f, 23329.7844f}, // lArt/BG/Buildings/near_lv3-1_bg_building_single_0007
    {495, 11289.933f, -350.9874f, 0.5f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -980, 0, -1, 0, 20312.7676f, 24846.9644f}, // lArt/BG/Buildings/near_lv3-1_bg_building_single_0008
    {519, 4815.3594f, -353.8502f, 0.45f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -905, 0, -1, 0, 3802.7976f, 13707.6002f}, // LevelArt/BG/Buildings/near_lv3-1_bg_buildings_wharf
    {74, 4287.463f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 5405.116f, 10185.6585f}, // LevelArt/Water/Water_6/Water_6 (12)
    {74, 2185.0645f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 1582.5733f, 6363.1158f}, // LevelArt/Water/Water_6/Water_6 (14)
    {74, 14797.15f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 24513.6378f, 29294.1804f}, // LevelArt/Water/Water_6/Water_6 (1)
    {74, 82.666f, -632.4297f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, -2239.9694f, 2540.5731f}, // LevelArt/Water/Water_6/Water_6 (16)
    {74, 6389.1504f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 9226.3658f, 14006.9084f}, // LevelArt/Water/Water_6/Water_6 (9)
    {74, 8491.15f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 13048.1833f, 17828.7258f}, // LevelArt/Water/Water_6/Water_6 (7)
    {466, 4636.3975f, -725.1523f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 0, 5133.1787f, 11726.4485f}, // LevelArt/Water/Water_6/Water_6_background
    {74, 11644.15f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 18780.9105f, 23561.4531f}, // LevelArt/Water/Water_6/Water_6 (4)
    {74, 7440.1504f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 11137.2749f, 15917.8175f}, // LevelArt/Water/Water_6/Water_6 (8)
    {74, 1133.8652f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, -328.6982f, 4451.8444f}, // LevelArt/Water/Water_6/Water_6 (15)
    {74, -968.5352f, -632.4299f, 0.45f, 1.002f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, -4153.1552f, 631.2092f}, // LevelArt/Water/Water_6/Water_6 (17)
    {74, 12695.15f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 20691.8196f, 25472.3622f}, // LevelArt/Water/Water_6/Water_6 (3)
    {74, 16899.197f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 28335.5415f, 33116.084f}, // LevelArt/Water/Water_6/Water_6 (18)
    {74, 3236.2637f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 3493.8445f, 8274.3871f}, // LevelArt/Water/Water_6/Water_6 (13)
    {74, -2019.5547f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, -6062.1889f, -1281.6464f}, // LevelArt/Water/Water_6/Water_6 (19)
    {74, 10593.15f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 16870.0015f, 21650.544f}, // LevelArt/Water/Water_6/Water_6 (5)
    {74, 9542.15f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 14959.0924f, 19739.6349f}, // LevelArt/Water/Water_6/Water_6 (6)
    {74, 13746.154f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 22602.736f, 27383.2785f}, // LevelArt/Water/Water_6/Water_6 (2)
    {74, 5338.666f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 7316.3942f, 12096.9367f}, // LevelArt/Water/Water_6/Water_6 (11)
    {74, 15848.23f, -632.4299f, 0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, 26424.6924f, 31205.2349f}, // LevelArt/Water/Water_6/Water_6
    {74, -1669.791f, -632.4299f, 0.45f, -0.9f, 1.0f, 0.0f, 255, 255, 255, 255, -900, 0, -1, 6, -5426.2549f, -645.7124f}, // LevelArt/Water/Water_6/Water_6 (28)
    {147, 4936.5854f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 5426.8249f, 9762.6686f}, // LevelArt/Water/Water_5/Water_5 (11)
    {147, 18577.852f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 26413.3889f, 30749.2326f}, // LevelArt/Water/Water_5/Water_5
    {147, 6176.484f, -761.7955f, 0.35f, 1.0f, 1.0008f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 7333.5982f, 11670.968f}, // LevelArt/Water/Water_5/Water_5 (10)
    {147, 1215.7861f, -761.7955f, 0.35f, 1.0008f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, -298.2448f, 4039.1251f}, // LevelArt/Water/Water_5/Water_5 (14)
    {147, 7416.8843f, -761.7955f, 0.35f, 1.0008f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 9241.9063f, 13579.2762f}, // LevelArt/Water/Water_5/Water_5 (9)
    {147, 16097.349f, -761.7955f, 0.35f, 1.0008f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 22596.4674f, 26933.8372f}, // LevelArt/Water/Water_5/Water_5 (2)
    {147, 3696.1846f, -761.7955f, 0.35f, 1.0008f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 3517.7529f, 7855.1228f}, // LevelArt/Water/Water_5/Water_5 (12)
    {147, -23.874f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, -2204.6511f, 2131.1926f}, // LevelArt/Water/Water_5/Water_5 (15)
    {147, 17337.852f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 24505.6966f, 28841.5403f}, // LevelArt/Water/Water_5/Water_5 (1)
    {147, 14856.849f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 20688.7689f, 25024.6126f}, // LevelArt/Water/Water_5/Water_5 (3)
    {147, 2456.255f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 1610.932f, 5946.7757f}, // LevelArt/Water/Water_5/Water_5 (13)
    {147, 9896.849f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 13057.9997f, 17393.8434f}, // LevelArt/Water/Water_5/Water_5 (7)
    {147, 13616.849f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 18781.0766f, 23116.9203f}, // LevelArt/Water/Water_5/Water_5 (4)
    {147, 11136.849f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 14965.692f, 19301.5357f}, // LevelArt/Water/Water_5/Water_5 (6)
    {147, 8656.849f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 11150.3074f, 15486.1511f}, // LevelArt/Water/Water_5/Water_5 (8)
    {147, 19817.799f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 28320.9997f, 32656.8434f}, // LevelArt/Water/Water_5/Water_5 (16)
    {147, 12376.849f, -761.7955f, 0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -700, 0, -1, 5, 16873.3843f, 21209.228f}, // LevelArt/Water/Water_5/Water_5 (5)
    {373, 13217.252f, -919.8954f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, 4, 15169.4704f, 20076.5349f}, // LevelArt/Water/Water_4/Water_4 (4)
    {373, 15319.25f, -919.8954f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, 4, 17972.1344f, 22879.1989f}, // LevelArt/Water/Water_4/Water_4 (3)
    {373, 11115.25f, -919.8956f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, 4, 12366.8011f, 17273.8656f}, // LevelArt/Water/Water_4/Water_4 (5)
    {373, 19523.19f, -919.8954f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, 4, 23577.3877f, 28484.4523f}, // LevelArt/Water/Water_4/Water_4 (1)
    {373, 4808.148f, -919.8954f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, 4, 3957.3317f, 8864.3963f}, // LevelArt/Water/Water_4/Water_4 (8)
    {373, 17421.252f, -919.8954f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, 4, 20774.8037f, 25681.8683f}, // LevelArt/Water/Water_4/Water_4 (2)
    {373, 2841.849f, -919.8954f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, 4, 1335.5997f, 6242.6643f}, // LevelArt/Water/Water_4/Water_4 (9)
    {373, 21625.17f, -919.8954f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, 4, 26380.0277f, 31287.0923f}, // LevelArt/Water/Water_4/Water_4
    {373, 6910.0073f, -919.8954f, 0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, 4, 6759.8108f, 11666.8753f}, // LevelArt/Water/Water_4/Water_4 (7)
    {373, 9012.811f, -919.8954f, 0.25f, 1.0008f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, 4, 9562.428f, 14471.7347f}, // LevelArt/Water/Water_4/Water_4 (6)
    {2, 10894.0f, -1075.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -315, 0, -1, 0, 9877.3508f, 11910.6492f}, // LevelArt/MG/Other/lv3-1_mg_dock_back_beam_0001 (1)
    {218, 9835.933f, -1243.9955f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 0, 8914.2042f, 12943.4247f}, // LevelArt/Water/Water_3/Water_3_background (1)
    {222, 20713.1f, -1077.1222f, 0.15f, 0.9f, 1.05f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 3, 22163.8833f, 26572.8226f}, // LevelArt/Water/Water_3/Water_3 (3)
    {222, 24431.3f, -1077.1222f, 0.15f, 0.9f, 1.05f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 3, 26538.2362f, 30947.1755f}, // LevelArt/Water/Water_3/Water_3 (1)
    {222, 26290.303f, -1077.1222f, 0.15f, 0.9f, 1.05f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 3, 28725.2986f, 33134.2379f}, // LevelArt/Water/Water_3/Water_3
    {218, 22107.934f, -1243.9955f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 0, 22549.7609f, 26578.9813f}, // LevelArt/Water/Water_3/Water_3_background (7)
    {218, 15963.931f, -1243.9955f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 0, 15723.0909f, 19752.3113f}, // LevelArt/Water/Water_3/Water_3_background (4)
    {218, 7788.9756f, -1243.9955f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 0, 6639.8071f, 10669.0276f}, // LevelArt/Water/Water_3/Water_3_background
    {222, 22572.3f, -1077.1222f, 0.15f, 0.9f, 1.05f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 3, 24351.1774f, 28760.1167f}, // LevelArt/Water/Water_3/Water_3 (2)
    {222, 13275.543f, -1077.2147f, 0.15f, 0.9f, 1.0575f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 3, 13404.6436f, 17831.9282f}, // LevelArt/Water/Water_3/Water_3 (7)
    {218, 20054.934f, -1243.9955f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 0, 20268.6498f, 24297.8702f}, // LevelArt/Water/Water_3/Water_3_background (6)
    {218, 26193.934f, -1243.9955f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 0, 27089.7609f, 31118.9813f}, // LevelArt/Water/Water_3/Water_3_background (9)
    {218, 13916.932f, -1243.9955f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 0, 13448.6476f, 17477.868f}, // LevelArt/Water/Water_3/Water_3_background (3)
    {222, 18853.701f, -1077.1222f, 0.15f, 0.9f, 1.05f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 3, 19976.3551f, 24385.2944f}, // LevelArt/Water/Water_3/Water_3 (4)
    {222, 16994.303f, -1077.1222f, 0.15f, 0.9f, 1.05f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 3, 17788.828f, 22197.7673f}, // LevelArt/Water/Water_3/Water_3 (5)
    {222, 15134.945f, -1077.2145f, 0.15f, 0.9f, 1.0575f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 3, 15592.1753f, 20019.46f}, // LevelArt/Water/Water_3/Water_3 (6)
    {222, 11416.145f, -1077.2147f, 0.15f, 0.9f, 1.0575f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 3, 11217.1165f, 15644.4011f}, // LevelArt/Water/Water_3/Water_3 (8)
    {218, 24153.934f, -1243.9955f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 0, 24823.0942f, 28852.3147f}, // LevelArt/Water/Water_3/Water_3_background (8)
    {218, 11874.933f, -1243.9955f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 0, 11179.7598f, 15208.9802f}, // LevelArt/Water/Water_3/Water_3_background (2)
    {222, 7697.3438f, -1077.2147f, 0.15f, 0.9f, 1.0575f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 3, 6842.0563f, 11269.3409f}, // LevelArt/Water/Water_3/Water_3 (10)
    {218, 18006.934f, -1243.9955f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 0, 17993.0942f, 22022.3147f}, // LevelArt/Water/Water_3/Water_3_background (5)
    {222, 9556.744f, -1077.2147f, 0.15f, 0.9f, 1.0575f, 0.0f, 255, 255, 255, 255, -310, 0, -1, 3, 9029.5859f, 13456.8706f}, // LevelArt/Water/Water_3/Water_3 (9)
    {4, 25296.918f, -1248.4913f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -90, 0, -1, 2, 24086.8069f, 29169.8626f}, // LevelArt/Water/Water_2/Water_2 (2)
    {4, 12297.016f, -1248.4913f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -90, 0, -1, 2, 10402.6995f, 15485.7552f}, // LevelArt/Water/Water_2/Water_2 (6)
    {4, 18796.816f, -1248.4913f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -90, 0, -1, 2, 17244.5943f, 22327.6499f}, // LevelArt/Water/Water_2/Water_2
    {4, 31796.92f, -1248.4913f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -90, 0, -1, 2, 30928.9143f, 36011.9699f}, // LevelArt/Water/Water_2/Water_2 (4)
    {4, 15546.917f, -1248.4913f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -90, 0, -1, 2, 13823.648f, 18906.7036f}, // LevelArt/Water/Water_2/Water_2 (5)
    {4, 28546.918f, -1248.4913f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -90, 0, -1, 2, 27507.8595f, 32590.9152f}, // LevelArt/Water/Water_2/Water_2 (3)
    {4, 22046.918f, -1248.4913f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -90, 0, -1, 2, 20665.7543f, 25748.8099f}, // LevelArt/Water/Water_2/Water_2 (1)
    {4, 9049.541f, -1248.4913f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -90, 0, -1, 2, 6984.3048f, 12067.3605f}, // LevelArt/Water/Water_2/Water_2 (7)
    {146, 13407.0f, -560.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, 0, 0, 12390.8508f, 14423.1492f}, // ks/lv3-1_mg_box_platform_0003 (1)/lv3-1_mg_hook_0001
    {217, 13779.0f, -1359.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, 0, 12639.3508f, 14918.6492f}, // LevelArt/MG/Stilts/lv3-1_mg_dock_stilt_medium_0003
    {367, 12361.0f, -1284.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, 0, 11216.8508f, 13505.1492f}, // velArt/MG/Stilts/lv3-1_mg_dock_stilt_medium_0001 (1)
    {445, 30228.0f, -1166.0f, 0.0f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, 0, 29231.8508f, 31224.1492f}, // LevelArt/MG/Other/lv3-1_mg_dock_back_beam_0003 (2)
    {447, 16623.0f, -1317.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, 0, 15483.3508f, 17762.6492f}, // LevelArt/MG/Stilts/lv3-1_mg_dock_stilt_medium_0002
    {452, 9617.0f, -1017.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, 0, 8672.3508f, 10561.6492f}, // LevelArt/MG/Other/lv3-1_mg_dock_back_beam_0002 (1)
    {2, 8006.0f, -1060.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, 0, 6989.3508f, 9022.6492f}, // LevelArt/MG/Other/lv3-1_mg_dock_back_beam_0001
    {445, 8813.0f, -1026.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, 0, 7816.8508f, 9809.1492f}, // LevelArt/MG/Other/lv3-1_mg_dock_back_beam_0003
    {467, 940.2998f, 348.0f, 0.0f, 1.0706f, 1.1777f, 0.0f, 255, 255, 255, 255, -5, 0, -1, 0, -119.7313f, 2000.3309f}, // or/lv3-1_mg_box_platform_0001 (2)/lv3-1_mg_hook_0002
    {452, 7195.0f, -997.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, 0, 6250.3508f, 8139.6492f}, // LevelArt/MG/Other/lv3-1_mg_dock_back_beam_0002
    {482, 11589.27f, -1325.7122f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, 0, 10456.6208f, 12721.9192f}, // LevelArt/MG/Stilts/lv3-1_mg_dock_stilt_medium_0001
    {467, 10894.2998f, -557.0f, 0.0f, 1.0706f, 1.1777f, 0.0f, 255, 255, 255, 255, -5, 0, 3, 0, 9834.2687f, 11954.3309f}, // ks/lv3-1_mg_box_platform_0001 (1)/lv3-1_mg_hook_0002
    {515, 14503.0f, -1451.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, 0, 13358.8508f, 15647.1492f}, // LevelArt/MG/Stilts/lv3-1_mg_dock_stilt_small_0002
    {445, 10419.0f, -1060.0f, 0.0f, 1.0f, 1.0f, -5.054f, 255, 255, 255, 255, -5, 0, -1, 0, 9422.8508f, 11415.1492f}, // LevelArt/MG/Other/lv3-1_mg_dock_back_beam_0003 (1)
    {146, 14939.0f, -615.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, 1, 0, 13922.8508f, 15955.1492f}, // ks/lv3-1_mg_box_platform_0002/lv3-1_mg_hook_0001 (1)
    {537, 3235.0f, -500.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -4, 0, -1, 0, 1706.8508f, 4763.1492f}, // Gameplay/Harbor/lv3-1_mg_stone_wall_final_edge
    {468, 4103.0f, -598.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -3, 0, -1, 0, 2785.3508f, 5420.6492f}, // Gameplay/Harbor/lv3-1_mg_stone_step_first
    {372, 6993.3643f, -1123.6f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, -1, 0, 5392.2151f, 8594.5135f}, // Gameplay/Docks/lv3-1_mg_dock_loop
    {469, 4731.5986f, -789.4841f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, -1, 0, 3413.9494f, 6049.2478f}, // Gameplay/Harbor/lv3-1_mg_stone_step_last
    {372, 8610.0f, -1123.6f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, -1, 0, 7008.8508f, 10211.1492f}, // Gameplay/Docks/lv3-1_mg_dock_loop (1)
    {2, 29787.0f, -1221.0f, 0.0f, 1.1288f, 1.1288f, 3.345f, 255, 255, 255, 255, -1, 0, -1, 0, 28741.0478f, 30832.9522f}, // LevelArt/MG/Other/lv3-1_mg_dock_back_beam_0001 (2)
    {455, 13761.0f, -1140.0f, 0.0f, 1.2551f, 1.2551f, 0.0f, 255, 255, 255, 255, -1, 0, -1, 0, 12695.1013f, 14826.8987f}, // LevelArt/MG/Other/lv3-1_mg_dock_item_draped_net_0002
    {458, 10025.0f, -1130.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, 0, 8352.8508f, 11697.1492f}, // Gameplay/Docks/lv3-1_mg_dock_edge
    {461, 12232.0f, -976.0f, 0.0f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, 0, 11329.8508f, 13134.1492f}, // LevelArt/MG/Other/lv3-1_mg_dock_item_draped_rope
    {488, 16779.0f, -1097.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, 0, 15850.3508f, 17707.6492f}, // LevelArt/MG/Other/lv3-1_mg_dock_stilt_mauve-float
    {497, 11595.0f, -1079.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, 0, 10512.8508f, 12677.1492f}, // LevelArt/MG/Other/lv3-1_mg_dock_item_draped_net_0001
    {506, 16515.6f, -1094.3f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, 0, 15622.9508f, 17408.2492f}, // LevelArt/MG/Other/lv3-1_mg_dock_item_life_preserver
    {508, 12464.74f, -1077.4786f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, 0, 11572.5908f, 13356.8892f}, // LevelArt/MG/Other/lv3-1_mg_dock_stilt_green_float
    {522, 16808.416f, -1082.3f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, 0, 15927.7668f, 17689.0652f}, // LevelArt/MG/Other/lv3-1_mg_dock_stilt_hanging_star
    {531, 5357.0f, -973.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, 0, 4039.3508f, 6674.6492f}, // Gameplay/Harbor/lv3-1_mg_stone_step_repeat
    {461, 14573.0f, -1147.0f, 0.0f, 1.3447f, 1.3447f, 0.0f, 255, 255, 255, 255, -1, 0, -1, 0, 13631.8948f, 15514.1052f}, // LevelArt/MG/Other/lv3-1_mg_dock_item_draped_rope (1)
    {220, 13757.0f, -1035.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, 0, 12625.8508f, 14888.1492f}, // ameplay/Docks/lv3-1_mg_dock_platform_medium_0001 (1)
    {293, 11556.0f, -994.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, 0, 10416.8508f, 12695.1492f}, // Gameplay/Docks/lv3-1_mg_dock_platform_medium_0002
    {450, 12808.55f, -1139.2114f, 0.0f, 1.0f, 1.0f, 5.0f, 255, 255, 255, 255, 0, 0, -1, 0, 11771.9008f, 13845.1992f}, // Gameplay/Docks/lv3-1_mg_log_0002
    {293, 16598.0f, -987.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, 0, 15458.8508f, 17737.1492f}, // ameplay/Docks/lv3-1_mg_dock_platform_medium_0002 (1)
    {471, 13406.0f, -839.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, 0, 12488.3508f, 14323.6492f}, // Gameplay/Docks/lv3-1_mg_box_platform_0003 (1)
    {491, 18560.0f, -993.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, 0, 17029.8508f, 20090.1492f}, // Gameplay/Docks/lv3-1_mg_boat_back
    {458, 30629.0f, -1263.0f, 0.0f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, 0, 28956.8508f, 32301.1492f}, // Gameplay/lv3-1_mg_dock_edge 1
    {469, 5983.0f, -1161.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, 0, 4665.3508f, 7300.6492f}, // Gameplay/Harbor/lv3-1_mg_stone_step_last (1)
    {512, 14500.0f, -1093.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, 0, 13504.8508f, 15495.1492f}, // Gameplay/Docks/lv3-1_mg_dock_platform_small (1)
    {512, 12356.0f, -946.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, 0, 11360.8508f, 13351.1492f}, // Gameplay/Docks/lv3-1_mg_dock_platform_small
    {518, 17363.0f, -1328.0f, 0.0f, 1.0f, 1.0f, -5.0f, 255, 255, 255, 255, 0, 0, -1, 0, 16315.3508f, 18410.6492f}, // Gameplay/Docks/lv3-1_mg_log_0001
    {479, 1625.0f, -500.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, 0, -44.1492f, 3294.1492f}, // Gameplay/Harbor/lv3-1_mg_stone_wall_loop (1)
    {514, 10893.0f, -882.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 3, 0, 9992.8508f, 11793.1492f}, // Gameplay/Docks/lv3-1_mg_box_platform_0001 (1)
    {527, 15372.0f, -1307.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, 0, 14287.8508f, 16456.1492f}, // Gameplay/Docks/lv3-1_mg_log_triple
    {0, 14396.1f, -1083.6f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 13500.9508f, 15291.2492f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0001 (1)
    {219, 12486.6f, -892.1f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 11649.4508f, 13323.7492f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0003 (1)
    {0, 11834.0f, -997.7f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 10938.8508f, 12729.1492f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0001
    {453, 11360.524f, -941.3174f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 10485.3748f, 12235.6732f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0004 (1)
    {479, -129.0f, -500.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, -1798.1492f, 1540.1492f}, // Gameplay/Harbor/lv3-1_mg_stone_wall_loop
    {219, 14003.8f, -996.1f, 0.0f, 1.8253f, 1.8253f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 13127.0376f, 14880.5624f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0003 (2)
    {498, 12271.8f, -952.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 11398.1508f, 13145.4492f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0005
    {453, 14020.2f, -1035.8f, 0.0f, 1.1263f, -1.1263f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 13134.1852f, 14906.2148f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0004
    {498, 13689.5f, -1059.2f, 0.0f, 1.3533f, 1.3533f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 12785.9934f, 14593.0066f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0005 (1)
    {503, 16749.729f, -1014.2421f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 15864.0798f, 17635.3782f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0002
    {513, 16539.3f, -948.6f, 0.0f, -1.0f, -1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 15699.1508f, 17379.4492f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0006 (1)
    {514, 939.0f, 23.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 38.8508f, 1839.1492f}, // Gameplay/Harbor/lv3-1_mg_box_platform_0001 (2)
    {471, 3443.0f, 20.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, 2, 0, 2525.3508f, 4360.6492f}, // Gameplay/Harbor/lv3-1_mg_box_platform_0003
    {513, 14613.2f, -1100.6f, 0.0f, 1.0f, -1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 13773.0508f, 15453.3492f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0006
    {219, 16432.6f, -941.3f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, 0, 15595.4508f, 17269.7492f}, // LevelArt/MG/Slime/lv3-1_mg_dock_item_algae_0003
    {370, 12002.0f, -935.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 0, -1, 0, 10992.8508f, 13011.1492f}, // Gameplay/Docks/lv3-1_mg_dock_ramp-up
    {509, 14172.0f, -1028.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 0, -1, 0, 13164.8508f, 15179.1492f}, // Gameplay/Docks/lv3-1_mg_dock_ramp_down
    {464, 30476.0f, -1005.0f, 0.0f, 0.9091f, 0.9091f, 0.0f, 255, 255, 255, 255, 3, 0, -1, 0, 29483.6636f, 31468.3364f}, // LevelArt/MG/Other/lv3-1_mg_barrel_with_shovel
    {473, 14941.0f, -895.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 4, 0, 1, 0, 14029.3508f, 15852.6492f}, // Gameplay/Docks/lv3-1_mg_box_platform_0002
    {145, 6710.0f, -1364.0f, 0.0f, 1.0f, 1.0f, 3.0732f, 255, 255, 255, 255, 5, 0, -1, 0, 5657.8508f, 7762.1492f}, // LevelArt/FG/Beams&Logs/lv3-1_mg_dock_front_beam_0002
    {485, 9989.0f, -1388.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 5, 0, -1, 0, 8935.8508f, 11042.1492f}, // LevelArt/FG/Beams&Logs/lv3-1_mg_dock_front_beam_0001
    {486, 10524.0f, -1345.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 5, 0, -1, 0, 9512.8508f, 11535.1492f}, // LevelArt/FG/Beams&Logs/lv3-1_mg_dock_front_beam_0004
    {529, 8445.0f, -1372.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 5, 0, -1, 0, 7432.3508f, 9457.6492f}, // LevelArt/FG/Beams&Logs/lv3-1_mg_dock_front_beam_0003
    {365, 30105.0f, -1108.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 51, 1, -1, 0, 29239.8508f, 30970.1492f}, // Gameplay/Exit
    {502, 18560.0f, -993.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -6, 6, -1, 0, 17030.3508f, 20089.6492f}, // play/Docks/lv3-1_mg_boat_back/lv3-1_mg_boat_front_mg
    {504, 18560.0f, -993.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 6, -1, 0, 17030.3508f, 20089.6492f}, // ameplay/Docks/lv3-1_mg_boat_back/lv3-1_mg_boat_front
    {294, -10.5f, -62.8f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, -1, 0, -1504.1492f, 1483.1492f}, // LevelArt/FG/Other/lv3-1_mg_stone_wall_pegs
    {294, 1743.9f, -62.8f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, -1, 0, 250.2508f, 3237.5492f}, // LevelArt/FG/Other/lv3-1_mg_stone_wall_pegs (1)
    {507, 3493.2f, -63.8f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, -1, 0, 1999.5508f, 4986.8492f}, // LevelArt/FG/Other/lv3-1_mg_stone_wall_pegs (2)
    {366, -616.3f, -331.75f, -0.05f, 0.6961f, 0.6961f, 0.0f, 255, 255, 255, 255, 101, 7, -1, 0, -1536.401f, 362.4963f}, // LevelArt/FG/Boxes/lv3-1_fg_box_1 (4)
    {366, 1033.5652f, -1197.6532f, -0.05f, 0.6968f, 0.6968f, 0.975f, 222, 206, 197, 255, 110, 7, -1, 0, 34.699f, 1933.9966f}, // LevelArt/FG/Boxes/lv3-1_fg_box_1 (5)
    {295, 12010.179f, -1532.0175f, -0.1f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 1, 9177.3907f, 12659.2984f}, // LevelArt/Water/Water_1/Water_1 (11)
    {464, 1736.5612f, -204.1969f, -0.1f, 1.45f, 1.45f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 0, 566.67f, 2590.714f}, // LevelArt/FG/Other/lv3-1_mg_barrel_with_shovel
    {295, 20830.535f, -1532.0175f, -0.1f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 1, 17195.8962f, 20677.8038f}, // LevelArt/Water/Water_1/Water_1 (6)
    {295, 18578.736f, -1532.0175f, -0.1f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 1, 15148.8062f, 18630.7138f}, // LevelArt/Water/Water_1/Water_1 (8)
    {295, 14076.079f, -1532.0175f, -0.1f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 1, 11055.4816f, 14537.3893f}, // LevelArt/Water/Water_1/Water_1 (10)
    {295, 27577.1f, -1532.0175f, -0.1f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 1, 23329.1371f, 26811.0447f}, // LevelArt/Water/Water_1/Water_1 (3)
    {295, 29828.902f, -1532.0175f, -0.1f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 1, 25376.2298f, 28858.1375f}, // LevelArt/Water/Water_1/Water_1 (7)
    {510, -915.6f, 525.5f, -0.1f, 1.0906f, 1.0906f, 2.4424f, 255, 255, 255, 255, 200, 7, -1, 0, -2211.0995f, 546.3722f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_beam_0001
    {295, 16326.939f, -1532.0175f, -0.1f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 1, 13101.718f, 16583.6256f}, // LevelArt/Water/Water_1/Water_1 (9)
    {295, 25325.3f, -1532.0175f, -0.1f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 1, 21282.0462f, 24763.9538f}, // LevelArt/Water/Water_1/Water_1 (4)
    {295, 34332.5f, -1532.0175f, -0.1f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 1, 29470.4098f, 32952.3175f}, // LevelArt/Water/Water_1/Water_1
    {295, 23073.54f, -1532.0175f, -0.1f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 1, 19234.9916f, 22716.8993f}, // LevelArt/Water/Water_1/Water_1 (5)
    {295, 32080.7f, -1532.0175f, -0.1f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 200, 7, -1, 1, 27423.3189f, 30905.2265f}, // LevelArt/Water/Water_1/Water_1 (1)
    {369, -882.0001f, -249.2f, -0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 201, 7, -1, 0, -1755.1357f, 151.4992f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3
    {144, 33740.4f, -942.2001f, -0.1f, -0.9f, 0.9f, -4.2228f, 255, 255, 255, 255, 201, 7, -1, 0, 29398.0916f, 31948.0902f}, // LevelArt/FG/Other/lv3-1_fg_pulley (2)
    {499, 33581.824f, -1148.1f, -0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 202, 7, -1, 0, 29227.4316f, 31830.4302f}, // LevelArt/FG/Other/lv3-1_fg_beam_0002 (1)
    {529, 29997.0f, -1440.0111f, 0.0f, 1.0f, 1.0f, 0.0f, 184, 184, 184, 255, 210, 7, -1, 0, 28984.3508f, 31009.6492f}, // LevelArt/FG/Beams&Logs/lv3-1_mg_dock_front_beam_0003
    {366, 34694.85f, -1616.65f, -0.15f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 301, 7, -1, 0, 29223.6529f, 31115.2167f}, // LevelArt/FG/Boxes/lv3-1_fg_box_1
    {369, 4005.7036f, -328.7879f, -0.15f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, 302, 7, -1, 0, 2616.4821f, 4349.959f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (14)
    {369, 3748.4148f, -231.0534f, -0.15f, -0.7f, 0.7f, 0.0f, 255, 255, 255, 255, 305, 7, -1, 0, 2415.3179f, 4103.6643f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (13)
    {369, 36701.8f, -1815.2f, -0.2f, 1.0389f, 1.0389f, 0.0f, 255, 255, 255, 255, 352, 7, -1, 0, 29702.5404f, 31467.1263f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (12)
    {369, 36821.8f, -1459.2f, -0.2f, 1.0389f, 1.0389f, 0.0f, 255, 255, 255, 255, 402, 7, -1, 0, 29802.5406f, 31567.1261f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (11)
    {144, 2553.7622f, 8.9129f, -0.25f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, 0, 866.4904f, 3219.5291f}, // LevelArt/FG/Other/lv3-1_fg_pulley
    {369, 813.6086f, -331.8154f, -0.25f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 500, 7, -1, 0, -167.2724f, 1469.0463f}, // LevelArt/FG/Boxes/lv3-1_fg_box_2 (7)
    {476, 5227.5635f, 558.8002f, -0.25f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 505, 7, -1, 0, 3130.7314f, 5233.3702f}, // LevelArt/FG/Other/lv3-1_fg_hook_2 (1)
    {459, 4334.605f, 598.7233f, -0.3f, 0.8f, 0.8f, -12.1179f, 255, 255, 255, 255, 595, 7, -1, 0, 2302.0429f, 4366.5802f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_coiled-wire
    {490, 4351.605f, -220.6141f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, -1, 0, 2459.1968f, 4235.5802f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_big-hooks
    {3, 5264.0996f, -399.122f, -0.3f, 0.9f, 0.9f, 10.6676f, 255, 255, 255, 255, 600, 7, -1, 0, 3151.1542f, 4947.4606f}, // LevelArt/FG/Mast/lv3-1_fg_ship_mast_0002
    {480, 22151.566f, -1934.3f, -0.3f, 1.362f, 1.362f, 0.0f, 193, 193, 193, 255, 605, 7, -1, 0, 15869.4762f, 18209.8561f}, // LevelArt/FG/Stilts/lv3-1_fg_stilts_3
    {480, 24784.781f, -1899.5328f, -0.3f, -1.1065f, 1.1065f, 0.0f, 182, 182, 182, 255, 605, 7, -1, 0, 18000.7014f, 20129.7309f}, // LevelArt/FG/Stilts/lv3-1_fg_stilts_1 (1)
    {454, 8504.227f, -1588.9169f, -0.35f, 0.4899f, 0.4899f, 0.0f, 255, 255, 255, 255, 704, 7, -1, 0, 5458.1173f, 7140.7375f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_triple_log
    {511, 25419.316f, -1793.9698f, -0.3f, 1.0107f, 1.0107f, 0.0f, 182, 182, 182, 255, 830, 7, -1, 0, 18603.4151f, 20503.2249f}, // LevelArt/FG/Stilts/lv3-1_fg_stilts_1
    {457, 10359.912f, -1157.3217f, -0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 900, 7, -1, 0, 6228.8019f, 8060.7319f}, // LevelArt/FG/Other/lv3-1_fg_ship_mast_0003
    {366, 1292.9182f, -185.8291f, -0.45f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 901, 7, -1, 0, 162.151f, 1621.1844f}, // LevelArt/FG/Boxes/lv3-1_fg_box_2 (6)
    {444, 28768.906f, -1959.5796f, -0.45f, 0.63f, 0.63f, 0.0f, 182, 182, 182, 255, 905, 7, -1, 0, 19002.0219f, 20679.2277f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_log_1 (3)
    {454, 36184.586f, -2077.5757f, -0.55f, 0.494f, 0.494f, 0.0f, 255, 255, 255, 255, 1100, 7, -1, 0, 22610.2488f, 24079.5396f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_triple_log (1)
    {477, 3424.131f, -77.8174f, -0.55f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1100, 7, -1, 0, 1411.2786f, 3006.955f}, // LevelArt/FG/Mast/lv3-1_fg_ship_mast_0001
    {448, 1845.0862f, -334.2176f, -0.55f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 1102, 7, -1, 0, 514.6045f, 1866.1519f}, // LevelArt/FG/Boxes/lv3-1_fg_box_2
    {459, 4352.97f, 189.202f, -0.55f, -0.81f, 0.81f, 0.0f, 255, 255, 255, 255, 1105, 7, -1, 0, 1938.136f, 3678.5995f}, // LevelArt/FG/Other/lv3-1_fg_coiled-wire
    {456, 6676.2393f, -100.5262f, -0.55f, -1.2f, 1.2f, 0.0f, 120, 109, 109, 255, 1105, 7, -1, 0, 3276.7033f, 5337.799f}, // LevelArt/FG/Other/lv3-1_fg_rope (1)
    {477, 44268.06f, -1710.9451f, -0.55f, -0.9f, 0.9f, -5.9172f, 255, 255, 255, 255, 1105, 7, -1, 0, 27791.0715f, 29329.0059f}, // LevelArt/FG/Mast/lv3-1_fg_ship_mast_0003 (1)
    {511, 32352.184f, -2150.0303f, -0.55f, 1.0f, 1.0f, 0.0f, 182, 182, 182, 255, 1105, 7, -1, 0, 20078.7321f, 21666.0214f}, // LevelArt/FG/Stilts/lv3-1_fg_stilts_4 (3)
    {474, 32752.555f, -2113.7f, -0.55f, 1.0f, 1.0f, 0.0f, 182, 182, 182, 255, 1106, 7, -1, 0, 20429.9392f, 21831.4221f}, // LevelArt/FG/Stilts/lv3-1_fg_stilts_4 (2)
    {456, 16828.602f, -1409.7f, -0.6f, -0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 1204, 7, -1, 0, 9645.8143f, 11389.9382f}, // LevelArt/FG/Other/lv3-1_fg_rope (2)
    {221, 12592.5f, -1239.15f, -0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1205, 7, -1, 0, 6953.9693f, 8786.6557f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_beam_0003
    {144, 30030.898f, -1467.0001f, -0.6f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1205, 7, -1, 0, 17850.1555f, 19688.467f}, // LevelArt/FG/Other/lv3-1_fg_pulley
    {499, 20715.004f, -1396.2f, -0.6f, -0.675f, 0.9f, 0.0f, 255, 255, 255, 255, 1205, 7, -1, 0, 12092.253f, 13801.502f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_beam_0002
    {457, 1854.8606f, 125.0234f, -0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1300, 7, -1, 0, 319.219f, 1929.0968f}, // LevelArt/FG/Mast/lv3-1_fg_ship_mast_0003 (2)
    {456, 559.1973f, 171.3201f, -0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1300, 7, -1, 0, -547.5466f, 1225.3615f}, // LevelArt/FG/Other/lv3-1_fg_rope
    {456, 2437.9502f, 171.3201f, -0.65f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1300, 7, -1, 0, 591.0915f, 2363.9996f}, // LevelArt/FG/Other/lv3-1_fg_rope (5)
    {369, 29018.65f, -1990.2f, -0.65f, 0.81f, 0.81f, 0.0f, 193, 193, 193, 255, 1304, 7, -1, 0, 16981.3975f, 18192.7238f}, // LevelArt/FG/Boxes/lv3-1_fg_box_2 (5)
    {369, 27201.707f, -1972.5793f, -0.65f, 0.81f, 0.81f, 0.0f, 193, 193, 193, 255, 1304, 7, -1, 0, 15880.2199f, 17091.5462f}, // LevelArt/FG/Boxes/lv3-1_fg_box_2 (4)
    {474, 14587.95f, -1984.5398f, -0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1305, 7, -1, 0, 8182.9096f, 9499.4541f}, // LevelArt/FG/Stilts/lv3-1_fg_stilts_2
    {456, 9598.002f, -912.8002f, -0.65f, -0.9f, 1.08f, 0.0f, 255, 255, 255, 255, 1305, 7, -1, 0, 4897.8623f, 6736.0795f}, // LevelArt/FG/Other/lv3-1_fg_rope (3)
    {448, 27404.5f, -1937.6687f, -0.65f, 0.81f, 0.81f, 0.0f, 193, 193, 193, 255, 1305, 7, -1, 0, 15989.6247f, 17227.951f}, // LevelArt/FG/Boxes/lv3-1_fg_box_2 (3)
    {534, 41333.14f, -2381.7468f, -0.65f, 1.2041f, 1.2041f, 0.0f, 182, 182, 182, 255, 1305, 7, -1, 0, 24341.4486f, 25759.3272f}, // LevelArt/FG/Stilts/lv3-1_fg_stilts_3 (2)
    {449, 25533.168f, -1567.0f, -0.65f, -0.81f, 0.81f, 0.0f, 255, 255, 255, 255, 1305, 7, -1, 0, 14654.2114f, 16295.0831f}, // LevelArt/FG/Other/lv3-1_fg_ship-float (1)
    {369, 10832.236f, -1774.1313f, -0.65f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1305, 7, -1, 0, 5929.4465f, 7200.5365f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (6)
    {465, 51376.508f, -1090.6562f, -0.7f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1400, 7, -1, 0, 29444.3287f, 30998.6219f}, // LevelArt/FG/Other/lv3-1_fg_hook_1
    {3, 18281.7f, -1747.8733f, -0.7f, -0.9f, 0.9f, -7.3957f, 255, 255, 255, 255, 1405, 7, -1, 0, 10067.1182f, 11440.7642f}, // LevelArt/FG/Mast/lv3-1_fg_ship_mast_0002 (1)
    {476, 31891.5f, -1069.3f, -0.7f, 0.81f, 0.81f, 0.0f, 255, 255, 255, 255, 1405, 7, -1, 0, 18045.3534f, 19474.0583f}, // LevelArt/FG/Other/lv3-1_fg_hook_2 (2)
    {1, 8012.0f, -1096.5f, -0.7f, 0.63f, 0.63f, 0.0f, 255, 255, 255, 255, 1405, 7, -1, 0, 3987.2857f, 5438.5966f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_log_1
    {456, 40721.305f, -1652.938f, -0.7f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 1405, 7, -1, 0, 23132.9446f, 24774.4731f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_beam_0002 (2)
    {480, 24436.293f, -2433.9f, -0.7f, -1.6368f, 1.6368f, 0.0f, 167, 167, 167, 255, 1405, 7, -1, 0, 13392.5543f, 15356.0257f}, // LevelArt/FG/Stilts/lv3-1_fg_stilts_3
    {448, 20811.59f, -2007.492f, -0.75f, 0.9f, 0.9f, 0.0f, 182, 182, 182, 255, 1504, 7, -1, 0, 11293.7947f, 12490.8795f}, // LevelArt/FG/Boxes/lv3-1_fg_box_1 (2)
    {366, 21278.37f, -1964.867f, -0.75f, 0.9f, 0.9f, 0.0f, 182, 182, 182, 255, 1505, 7, -1, 0, 11554.6119f, 12763.5253f}, // LevelArt/FG/Boxes/lv3-1_fg_box_1 (1)
    {476, 500.6992f, 902.6f, -0.8f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1600, 7, -1, 0, -451.9167f, 1008.2491f}, // LevelArt/FG/Other/lv3-1_fg_hook_2
    {144, -796.8789f, 247.3201f, -0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1600, 7, -1, 0, -1259.7378f, 374.3168f}, // LevelArt/FG/Other/lv3-1_fg_pulley
    {476, 5196.684f, 928.0f, -0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1600, 7, -1, 0, 2156.9638f, 3617.1296f}, // LevelArt/FG/Other/lv3-1_fg_hook_2
    {369, 8817.901f, -1164.989f, -0.8f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 1603, 7, -1, 0, 4330.6677f, 5467.0001f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (4)
    {369, 4622.9834f, -348.7356f, -0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1604, 7, -1, 0, 1985.7412f, 3150.907f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (2)
    {366, 9078.099f, -1055.0f, -0.8f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 1604, 7, -1, 0, 4455.7221f, 5631.0546f}, // LevelArt/FG/Boxes/lv3-1_fg_box_2 (2)
    {448, 4315.247f, -280.1442f, -0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1604, 7, -1, 0, 1799.4988f, 2995.2201f}, // LevelArt/FG/Boxes/lv3-1_fg_box_2 (1)
    {369, 4014.9348f, -1680.8433f, -0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1604, 7, -1, 0, 1647.9364f, 2813.1022f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (1)
    {449, 54516.203f, -2070.8f, -0.8f, 0.9f, 0.9f, -42.24f, 187, 187, 187, 255, 1605, 7, -1, 0, 29499.8632f, 31073.6957f}, // LevelArt/FG/Other/lv3-1_fg_ship-float (2)
    {369, 14473.5f, -1929.1001f, -0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1605, 7, -1, 0, 7458.2504f, 8623.4162f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (5)
    {144, 14135.802f, -1367.4f, -0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1605, 7, -1, 0, 7036.196f, 8670.2507f}, // LevelArt/FG/Other/lv3-1_fg_pulley (1)
    {477, 10642.4f, -1413.2001f, -0.8f, 0.81f, 0.81f, 8.533f, 255, 255, 255, 255, 1605, 7, -1, 0, 5272.6533f, 6552.2356f}, // LevelArt/FG/Mast/lv3-1_fg_ship_mast_0001
    {490, 28070.898f, -1139.6001f, -0.8f, -0.72f, 0.72f, -6.8303f, 255, 255, 255, 255, 1605, 7, -1, 0, 15010.3271f, 16179.5596f}, // LevelArt/FG/Other/lv3-1_fg_big-hooks (1)
    {465, 17451.604f, -878.1f, -0.8f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 1605, 7, -1, 0, 8990.9193f, 10399.7518f}, // LevelArt/FG/Other/lv3-1_fg_hook_1
    {480, 40542.703f, -2570.0894f, -0.8f, 1.33f, 1.3364f, -1.3262f, 182, 182, 182, 255, 1605, 7, -1, 0, 21686.2292f, 23361.2186f}, // LevelArt/FG/Stilts/lv3-1_fg_stilts_4 (1)
    {459, 21765.602f, -1471.4001f, -0.8f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1605, 7, -1, 0, 11269.696f, 12914.3062f}, // LevelArt/FG/Other/lv3-1_fg_coiled-wire
    {449, 18852.402f, -1503.2001f, -0.8f, 0.63f, 0.72f, -6.8063f, 255, 255, 255, 255, 1605, 7, -1, 0, 9756.3405f, 11190.7729f}, // LevelArt/FG/Other/lv3-1_fg_ship-float
    {369, 9265.301f, -1200.5f, -0.8f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 1605, 7, -1, 0, 4579.2232f, 5715.5557f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (3)
    {510, 48664.453f, -1764.521f, -0.8f, 0.7538f, 0.7988f, 0.0f, 255, 255, 255, 255, 1605, 7, -1, 0, 26301.373f, 27770.2415f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_beam_0001 (1)
    {490, 10300.344f, -448.0f, -0.8f, 0.72f, 0.72f, 0.0f, 255, 255, 255, 255, 1605, 7, -1, 0, 5137.7972f, 6307.0295f}, // LevelArt/FG/Other/lv3-1_fg_big-hooks
    {448, 48722.12f, -2312.5063f, -0.8f, 0.8609f, 0.8609f, 0.0f, 255, 255, 255, 255, 1606, 7, -1, 0, 26492.1615f, 27643.5274f}, // LevelArt/FG/Boxes/lv3-1_fg_box_1 (1)
    {366, 6693.059f, -534.8883f, -0.8f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1607, 7, -1, 0, 3114.1166f, 4322.6157f}, // LevelArt/FG/Boxes/lv3-1_fg_box_1 (3)
    {366, 48970.12f, -2285.5063f, -0.8f, 0.8609f, 0.8609f, 0.0f, 255, 255, 255, 255, 1607, 7, -1, 0, 26624.439f, 27786.8054f}, // LevelArt/FG/Boxes/lv3-1_fg_box_1
    {369, 19045.016f, -2088.1162f, -0.85f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1700, 7, -1, 0, 9727.7658f, 10861.4406f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3
    {366, 19362.016f, -2041.116f, -0.85f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1701, 7, -1, 0, 9878.0361f, 11053.8731f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (1)
    {369, 16598.65f, -1925.8301f, -0.85f, 0.81f, 0.81f, 0.0f, 255, 255, 255, 255, 1703, 7, -1, 0, 8432.0572f, 9512.4293f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (8)
    {369, 16889.7f, -1985.23f, -0.85f, 0.81f, 0.81f, 0.0f, 255, 255, 255, 255, 1704, 7, -1, 0, 8589.3815f, 9669.7536f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (7)
    {369, 3093.7998f, -1634.7086f, -0.85f, 0.91f, 0.91f, 0.0f, 255, 255, 255, 255, 1704, 7, -1, 0, 1118.1111f, 2226.5373f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (10)
    {477, 33296.8f, -1860.8501f, -0.85f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1705, 7, -1, 0, 17329.8112f, 18666.7293f}, // LevelArt/FG/Mast/lv3-1_fg_ship_mast_0001 (1)
    {457, 40285.68f, -2250.813f, -0.85f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, 1705, 7, -1, 0, 21116.395f, 22435.6915f}, // LevelArt/FG/Mast/lv3-1_fg_ship_mast_0003
    {369, 39201.52f, -2302.098f, -0.85f, 0.9f, 0.9f, 0.0f, 182, 182, 182, 255, 1705, 7, -1, 0, 20637.2004f, 21742.8212f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3 (9)
    {1, 4473.206f, -2079.6694f, -0.9f, 0.8865f, 0.8865f, 0.0f, 182, 182, 182, 255, 1800, 7, -1, 0, 1609.8048f, 3098.8331f}, // LevelArt/FG/Other/lv3-1_fg_log_1
    {1, 54024.957f, -2613.7744f, -0.9f, 0.7276f, 0.7276f, 0.0f, 255, 255, 255, 255, 1800, 7, -1, 0, 27748.6623f, 29119.7135f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_log_1
    {369, 47052.43f, -2427.322f, -0.9f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1800, 7, -1, 0, 24212.5162f, 25316.3575f}, // LevelArt/FG/Boxes/lv3-1_fg_box_3
    {1, 6733.4893f, -750.7983f, -0.9f, -0.8865f, 0.8865f, 0.0f, 182, 182, 182, 255, 1800, 7, -1, 0, 2799.4286f, 4288.4549f}, // LevelArt/FG/Other/lv3-1_fg_log_1 (1)
    {456, 40130.1f, -1758.6003f, -0.9f, -0.9f, 1.0f, 0.0f, 255, 255, 255, 255, 1804, 7, -1, 0, 20351.2899f, 21890.9206f}, // LevelArt/FG/Other/lv3-1_fg_rope (4)
    {144, 56548.555f, -1886.9763f, -0.9f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1805, 7, -1, 0, 28988.3715f, 30536.4233f}, // LevelArt/FG/Other/lv3-1_fg_pulley
    {1, 50074.145f, -2639.4243f, -0.9f, 0.72f, 0.72f, 0.0f, 182, 182, 182, 255, 1805, 7, -1, 0, 25672.1241f, 27037.5022f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_log_2 (1)
    {465, 35529.3f, -1107.5001f, -0.9f, 0.81f, 0.81f, 0.0f, 255, 255, 255, 255, 1805, 7, -1, 0, 18057.4899f, 19341.7732f}, // LevelArt/FG/Other/lv3-1_fg_hook_1 (1)
    {465, 40118.4f, -1207.8f, -0.9f, 1.0f, 1.0f, 0.0f, 182, 182, 182, 255, 1805, 7, -1, 0, 20419.6057f, 21810.2891f}, // LevelArt/FG/Other/lv3-1_fg_hook_1 (2)
    {1, 28083.516f, -2516.9646f, -0.9f, 0.81f, 0.81f, 0.0f, 167, 167, 167, 255, 1805, 7, -1, 0, 14064.6904f, 15496.9053f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_log_1 (2)
    {444, 47956.43f, -2639.408f, -0.9f, 0.72f, 0.72f, 0.0f, 182, 182, 182, 255, 1805, 7, -1, 0, 24568.1478f, 25912.3048f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_log_2
    {449, 44308.797f, -2123.1f, -0.9f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1805, 7, -1, 0, 22538.2357f, 24102.6033f}, // LevelArt/FG/Other/lv3-1_fg_ship-float (3)
    {490, 42660.023f, -1358.9685f, -0.9f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1805, 7, -1, 0, 21844.9336f, 23060.3538f}, // LevelArt/FG/Other/lv3-1_fg_big-hooks (2)
    {444, 45444.543f, -2547.2493f, -0.9f, 0.585f, 0.585f, 0.0f, 182, 182, 182, 255, 1805, 7, -1, 0, 23294.2402f, 24542.1209f}, // LevelArt/FG/Beams&Logs/lv3-1_fg_log_2
};
/// Primer decorado por delante del jugador.
constexpr int decor_front = 193;
/// PlatformingLevel._bossPortrait (tarjeta de derrota).
constexpr uint16_t mugshot = 1697;
enum Group { Always, HarbourDocks, HarbourSea, DocksSea, Harbour, Docks, Sea, Lobster, Ride, GROUPS };
static constexpr int group_first[] = {0, 17, 21, 22, 25, 27, 31, 34, 51};
static constexpr int group_count[] = {17, 4, 1, 3, 2, 4, 3, 17, 12};
/// x de camara entre las que hace falta cada grupo.
static constexpr float group_cam[][2] = {{-1000000.0f, 1000000.0f}, {-1000000.0f, 18900.0f}, {-1000000.0f, 1000000.0f}, {6000.0f, 1000000.0f}, {-1000000.0f, 10600.0f}, {6000.0f, 18900.0f}, {18000.0f, 1000000.0f}, {10300.0f, 18700.0f}, {21300.0f, 1000000.0f}};
}
