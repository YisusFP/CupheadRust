#pragma once
#include <cstdint>
// GENERADO por platforms/psp/pack_harbour.py. No editar a mano.
// Perilous Piers en PSP: lo mismo que shared/harbour_atlas.h, con sus hojas a la medida de la pantalla. Las tablas largas
// se leen de assets/harbour.tab.
namespace harbour_art
{
constexpr int pages = 87;
// Un trozo: rectangulo en texeles, esquina respecto al pivote y unidades por texel. `more`: le sigue otro del mismo dibujo.
struct Image { uint8_t page, more; int16_t x, y, w, h; float left, top, ux, uy; };
struct Key { float t; int16_t spr; };
struct Track { uint16_t first, count; int16_t order; uint8_t layer; float x, y, sx, sy; };
struct Clip { float len, end; bool loop; uint8_t tracks; uint16_t first; };
struct Decor { uint16_t spr; float x, y, speed, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer; int8_t sag; uint8_t water; float lo, hi; };
// Sus cuadros van seguidos desde Decor.spr, cada uno en `pieces` trozos; bajo las olas sigue un color plano hasta bottom.
struct Water { uint8_t r, g, b, pieces; float left, right, bottom; };
static_assert(sizeof(Image) == 28 && sizeof(Key) == 8 && sizeof(Track) == 24 && sizeof(Decor) == 48, "harbour.tab");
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

inline constexpr Clip clips[] = {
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
inline constexpr Water water[] = {
    {0, 70, 97, 5, -1251.0000f, 1251.0000f, -147.2124f},
    {0, 92, 129, 6, -1625.3022f, 1625.3022f, -136.5000f},
    {7, 114, 158, 4, -1033.0000f, 1033.0000f, -84.3159f},
    {18, 131, 178, 4, -1051.0000f, 1051.0000f, -86.2148f},
    {42, 147, 189, 3, -620.0000f, 620.0000f, -52.0000f},
    {59, 159, 199, 2, -525.5000f, 525.5000f, -45.5000f},
};
constexpr int decor_count = 311;
constexpr int decor_front = 193;
constexpr uint16_t mugshot = 3207;
constexpr int mugshot_page = 55;
// Las hojas del mar van al final, desde water_page. Las de cada cuadro (de una a otra): el mar de lejos y el de los muelles.
constexpr int water_page = 57, water_streams = 2;
inline constexpr uint8_t water_sheet[water_streams][water_frames][2] = {
    {{57, 57}, {57, 57}, {57, 57}, {57, 57}, {57, 57}, {57, 57}, {57, 57}, {57, 57}, {57, 57}, {57, 58}, {58, 58}, {58, 58}, {58, 58}, {58, 58}, {58, 58}, {58, 58}, {58, 58}, {58, 58}, {58, 58}, {58, 58}, {58, 59}, {59, 59}, {59, 59}, {59, 59}, {59, 59}, {59, 59}, {59, 59}, {59, 59}, {59, 59}, {59, 59}, {59, 59}, {59, 60}, {59, 60}, {59, 60}, {59, 60}, {60, 60}, {60, 60}, {60, 60}, {60, 60}, {60, 60}, {60, 61}, {60, 61}, {60, 61}, {60, 61}, {61, 61}, {60, 61}, {60, 61}, {61, 61}, {60, 61}, {61, 61}, {61, 62}, {61, 62}, {62, 62}, {62, 62}, {62, 62}, {62, 62}, {62, 62}, {62, 62}, {62, 62}, {62, 62}, {62, 62}, {62, 63}, {63, 63}, {63, 63}, {63, 63}, {63, 63}, {63, 63}, {63, 63}, {63, 63}, {63, 63}},
    {{64, 64}, {64, 64}, {64, 64}, {64, 65}, {64, 65}, {64, 65}, {65, 66}, {66, 66}, {66, 66}, {66, 66}, {66, 67}, {66, 67}, {66, 67}, {67, 68}, {67, 68}, {67, 68}, {68, 69}, {69, 69}, {69, 69}, {69, 70}, {69, 70}, {69, 70}, {70, 71}, {70, 71}, {71, 71}, {71, 72}, {71, 72}, {71, 72}, {72, 73}, {73, 73}, {73, 73}, {73, 74}, {73, 74}, {74, 74}, {74, 75}, {74, 75}, {74, 75}, {75, 76}, {75, 76}, {75, 76}, {76, 77}, {77, 77}, {77, 77}, {77, 78}, {77, 78}, {77, 78}, {78, 78}, {78, 79}, {78, 79}, {78, 79}, {79, 80}, {80, 80}, {80, 80}, {80, 81}, {81, 81}, {81, 81}, {81, 82}, {82, 82}, {82, 82}, {82, 83}, {83, 83}, {83, 83}, {83, 84}, {84, 84}, {84, 84}, {84, 84}, {84, 85}, {84, 85}, {84, 85}, {85, 86}},
};
// En que tramos de la camara se usa cada hoja: bit k = de -512 + 512 k en adelante.
constexpr int zone_size = 512, zone_first = -512, zone_count = 62;
inline constexpr uint64_t sheet_zones[] = {
    0x7fffffffffffull, 0x3fffffffffffffffull, 0x3fffffffffffffffull, 0x3fffffffffffffffull, 0x3ffffbffffffffffull,
    0x3ffffbffffffffffull, 0x3fffffffffffffffull, 0xffffull, 0xf01f00000fffffull, 0x3ce000003ff80fffull,
    0xff0ull, 0x3f80000f0000ff0ull, 0xff80ull, 0x3fffc00001ff80ull, 0x1f00ffff0f0f80ull,
    0xfffff00ull, 0xfffff00ull, 0x1ff000000fffc00ull, 0xfff800ull, 0x7fff00000fff800ull,
    0x7fff00000fff800ull, 0x7fff00000fff800ull, 0x3ffff80000fff800ull, 0x3e00000007ffe000ull, 0x3c003ff8003c0000ull,
    0x3c01e001e0700000ull, 0x3ffffe00000ull, 0x1fff000000ull, 0x1fff000000ull, 0x1fff000000ull,
    0x1fff000000ull, 0x1fff000000ull, 0x1fff000000ull, 0x1fff000000ull, 0x1fff000000ull,
    0x1fff000000ull, 0x1fff000000ull, 0x1fff000000ull, 0x1fff000000ull, 0x1fff000000ull,
    0x1fff000000ull, 0x1fff000000ull, 0x1f07de000000ull, 0x7ffff8000000ull, 0xfff80000000ull,
    0x3ffffff800000000ull, 0x3ffffc0000000000ull, 0x3ffffc0000000000ull, 0x3ffffc0000000000ull, 0x3ffffc0000000000ull,
    0x3ffffc0000000000ull, 0x3ffffc0000000000ull, 0x7fff00000000000ull, 0x3ffe000000000000ull, 0x3fe0000000000000ull,
    0x3fc0000000000000ull, 0x3fc0000000000000ull, 0x3fffffffffffffffull, 0x3fffffffffffffffull, 0x3fffffffffffffffull,
    0x3fffffffffffffffull, 0x3fffffffffffffffull, 0x3fffffffffffffffull, 0x3fffffffffffffffull, 0x3fffffffffffc000ull,
    0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull,
    0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull,
    0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull,
    0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull, 0x3fffffffffffc000ull,
    0x3fffffffffffc000ull, 0x3fffffffffffc000ull,
};
inline const Image *sprites;
inline const Key *keys;
inline const Track *tracks;
inline const Decor *decor;
}
namespace harbour_tab {
constexpr unsigned bytes = 119960;
// Reparte la memoria donde se leyo assets/harbour.tab.
inline void use(const unsigned char *at)
{
    harbour_art::sprites = reinterpret_cast<const harbour_art::Image *>(at + 0);
    harbour_art::keys = reinterpret_cast<const harbour_art::Key *>(at + 89824);
    harbour_art::tracks = reinterpret_cast<const harbour_art::Track *>(at + 101624);
    harbour_art::decor = reinterpret_cast<const harbour_art::Decor *>(at + 105032);
}
}
