#pragma once
#include <cstdint>
// GENERADO por platforms/psp/pack_circus.py. No editar a mano.
// Funfair Fever en PSP: lo mismo que shared/circus_atlas.h, con sus hojas a la medida de la pantalla. Las tablas largas
// se leen de assets/circus.tab.
namespace circus_art
{
constexpr int pages = 59;
// Un trozo: rectangulo en texeles, esquina respecto al pivote y unidades por texel. `more`: le sigue otro del mismo dibujo.
struct Image { uint8_t page, more; int16_t x, y, w, h; float left, top, ux, uy; };
struct Key { float t; int16_t spr; float x, y; };
struct Track { uint16_t first, count; int16_t order; uint8_t layer; float sx, sy; };
struct Clip { float len, end; bool loop; uint8_t tracks; uint16_t first; };
struct Decor { uint16_t spr; float x, y, speed, speed_y, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer; int8_t mover; bool masked; float lo, hi; };
static_assert(sizeof(Image) == 28 && sizeof(Key) == 16 && sizeof(Track) == 16 && sizeof(Decor) == 52, "circus.tab");

enum ClipId : uint16_t
{
    Trampoline_IdleA = 0,
    Trampoline_JumpSleepIntro = 1,
    Trampoline_JumpSleepBoilLoop = 2,
    Trampoline_JumpSleepOutro = 3,
    Trampoline_IdleB = 4,
    Trampoline_IdleAltA = 5,
    Trampoline_IdleAltB = 6,
    Trampoline_BounceA = 7,
    Trampoline_BounceB = 8,
    TrampolineSmoke_Idle = 9,
    TrampolineSmoke_JumpFX = 10,
    TrampolineSmoke_ExitSleep = 11,
    Bell_Bell = 12,
    Bell_Ring = 13,
    Runner_animplatforminggravityballrunneridle = 14,
    Ball_Pick = 15,
    Ball_animplatformingballrunnerballred = 16,
    Ball_animplatformingballrunnerballblue = 17,
    Magician_Appears = 18,
    Magician_AttackIntro = 19,
    Magician_AttackMagic = 20,
    Magician_AttackOutro = 21,
    MagicShot_Idle = 22,
    MagicShotShapes_Idle = 23,
    MagicShotPuffs_Idle = 24,
    MagicShotRotate_Idle = 25,
    Balloon_False = 26,
    Balloon_BoyDeath = 27,
    Balloon_GirlIdle = 28,
    Balloon_GirlDeath = 29,
    Balloon_PinkIdle = 30,
    Balloon_PinkDeath = 31,
    Balloon_BoyIdle = 32,
    BalloonShot_Bullet1 = 33,
    BalloonShot_Bullet2 = 34,
    BalloonShot_Bullet3 = 35,
    BalloonShot_Bullet1Death = 36,
    BalloonShot_Bullet2Death = 37,
    BalloonShot_Bullet3Death = 38,
    Dunk_Idle = 39,
    Dunk_Spin = 40,
    Dunk_Stop = 41,
    DunkPole_Idle = 42,
    DunkPlatform_Idle = 43,
    DunkPlatform_Drop = 44,
    DunkPlatform_Down = 45,
    DunkPlatform_Raise = 46,
    DunkSpark_False = 47,
    DunkSpark_Spark = 48,
    Rope_Boil = 49,
    PoleBot_Idle = 50,
    PoleBot_Fall = 51,
    PoleBot_Death = 52,
    Cannon_Idle = 53,
    Cannon_Cannon1Shoot = 54,
    Cannon_Cannon3Shoot = 55,
    Cannon_Cannon2Shoot = 56,
    Cannon_Droop = 57,
    Cannon_Dead = 58,
    CannonShot_Start = 59,
    CannonShot_OrangeB = 60,
    CannonShot_GreenA = 61,
    CannonShot_GreenB = 62,
    CannonShot_PinkA = 63,
    CannonShot_PinkB = 64,
    CannonShot_OrangeA = 65,
    CannonShotSpeedlines_Lines = 66,
    Arcade_Idle = 67,
    Arcade_Attack = 68,
    Arcade_Death = 69,
    ArcadeShot_Shot = 70,
    ArcadeShot_Death = 71,
    ArcadeIntro_animplatforminglevelarcadebulletintro = 72,
    ArcadeIntro_animplatforminglevelarcadebulletintroloop = 73,
    Pretzel_Jump = 74,
    Hotdog_False = 75,
    Hotdog_Death = 76,
    Hotdog_End = 77,
    Hotdog_Dance = 78,
    HotdogShot_Start = 79,
    HotdogShot_Ketchup = 80,
    HotdogShot_Mustard = 81,
    HotdogShot_Relish = 82,
    HotdogShotSplash_Start = 83,
    HotdogShotSplash_Ketchup = 84,
    HotdogShotSplash_Mustard = 85,
    HotdogShotSplash_Relish = 86,
    HotdogSpark_animlv21hotdogprojectileSpark = 87,
    Coin_animlevelcoinidle = 88,
    Coin_animlevelcoindeath = 89,
    Coin_animlevelcoindeathreverse = 90,
    SmallBang_A = 91,
    SmallBang_B = 92,
    SmallBang_C = 93,
    SmallZap_A = 94,
    SmallStars_A = 95,
    SmallStars_B = 96,
    BigBang_A = 97,
    BigBang_B = 98,
    BigBang_C = 99,
    BigZap_A = 100,
    BigStars_A = 101,
    BigStars_B = 102,
    BossBang_A = 103,
    CLIPS
};
/// Primer estado de cada capa de cada Animator (el core cuenta los estados desde ahi).
constexpr uint16_t TrampolineBase = 0;
constexpr uint16_t TrampolineSmokeBase = 9;
constexpr uint16_t BellBase = 12;
constexpr uint16_t RunnerBase = 14;
constexpr uint16_t BallBase = 15;
constexpr uint16_t MagicianBase = 18;
constexpr uint16_t MagicShotBase = 22;
constexpr uint16_t MagicShotShapesBase = 23;
constexpr uint16_t MagicShotPuffsBase = 24;
constexpr uint16_t MagicShotRotateBase = 25;
constexpr uint16_t BalloonBase = 26;
constexpr uint16_t BalloonShotBase = 33;
constexpr uint16_t DunkBase = 39;
constexpr uint16_t DunkPoleBase = 42;
constexpr uint16_t DunkPlatformBase = 43;
constexpr uint16_t DunkSparkBase = 47;
constexpr uint16_t RopeBase = 49;
constexpr uint16_t PoleBotBase = 50;
constexpr uint16_t CannonBase = 53;
constexpr uint16_t CannonShotBase = 59;
constexpr uint16_t CannonShotSpeedlinesBase = 66;
constexpr uint16_t ArcadeBase = 67;
constexpr uint16_t ArcadeShotBase = 70;
constexpr uint16_t ArcadeIntroBase = 72;
constexpr uint16_t PretzelBase = 74;
constexpr uint16_t HotdogBase = 75;
constexpr uint16_t HotdogShotBase = 79;
constexpr uint16_t HotdogShotSplashBase = 83;
constexpr uint16_t HotdogSparkBase = 87;
constexpr uint16_t CoinBase = 88;
constexpr uint16_t SmallBangBase = 91;
constexpr uint16_t SmallZapBase = 94;
constexpr uint16_t SmallStarsBase = 95;
constexpr uint16_t BigBangBase = 97;
constexpr uint16_t BigZapBase = 100;
constexpr uint16_t BigStarsBase = 101;
constexpr uint16_t BossBangBase = 103;

inline constexpr Clip clips[] = {
    {0.1667f, 0.1667f, false, 4, 0}, // Trampoline_IdleA
    {0.4583f, 0.4583f, false, 2, 4}, // Trampoline_JumpSleepIntro
    {0.25f, 0.25f, true, 2, 6}, // Trampoline_JumpSleepBoilLoop
    {0.1667f, 0.1667f, false, 2, 8}, // Trampoline_JumpSleepOutro
    {0.1667f, 0.1667f, false, 4, 10}, // Trampoline_IdleB
    {0.1667f, 0.1667f, false, 4, 14}, // Trampoline_IdleAltA
    {0.1667f, 0.1667f, false, 4, 18}, // Trampoline_IdleAltB
    {0.2917f, 0.2917f, false, 4, 22}, // Trampoline_BounceA
    {0.2917f, 0.2917f, false, 4, 26}, // Trampoline_BounceB
    {0.0f, 0.0f, false, 0, 30}, // TrampolineSmoke_Idle
    {0.4583f, 0.4583f, false, 1, 30}, // TrampolineSmoke_JumpFX
    {0.0f, 0.0f, false, 0, 31}, // TrampolineSmoke_ExitSleep
    {0.25f, 0.25f, true, 1, 31}, // Bell_Bell
    {0.25f, 0.25f, true, 1, 32}, // Bell_Ring
    {0.4167f, 0.4167f, true, 1, 33}, // Runner_animplatforminggravityballrunneridle
    {0.0f, 0.0f, false, 0, 34}, // Ball_Pick
    {0.25f, 0.25f, true, 1, 34}, // Ball_animplatformingballrunnerballred
    {0.25f, 0.25f, true, 1, 35}, // Ball_animplatformingballrunnerballblue
    {0.9583f, 0.9583f, true, 2, 36}, // Magician_Appears
    {0.25f, 0.25f, true, 1, 38}, // Magician_AttackIntro
    {0.625f, 0.625f, true, 1, 39}, // Magician_AttackMagic
    {1.1667f, 1.1667f, false, 2, 40}, // Magician_AttackOutro
    {0.25f, 0.25f, true, 1, 42}, // MagicShot_Idle
    {0.3333f, 0.3333f, true, 1, 43}, // MagicShotShapes_Idle
    {0.9167f, 0.9167f, true, 1, 44}, // MagicShotPuffs_Idle
    {1.0f, 1.0f, true, 0, 45}, // MagicShotRotate_Idle
    {0.0f, 0.0f, false, 0, 45}, // Balloon_False
    {1.2917f, 1.2917f, true, 1, 45}, // Balloon_BoyDeath
    {1.6667f, 1.6667f, true, 1, 46}, // Balloon_GirlIdle
    {1.2917f, 1.2917f, true, 1, 47}, // Balloon_GirlDeath
    {1.7333f, 1.7333f, true, 1, 48}, // Balloon_PinkIdle
    {1.2917f, 1.2917f, true, 1, 49}, // Balloon_PinkDeath
    {1.1333f, 1.1333f, true, 1, 50}, // Balloon_BoyIdle
    {0.3333f, 0.3333f, true, 1, 51}, // BalloonShot_Bullet1
    {0.25f, 0.25f, true, 1, 52}, // BalloonShot_Bullet2
    {0.4167f, 0.4167f, true, 1, 53}, // BalloonShot_Bullet3
    {0.0f, 0.0f, false, 0, 54}, // BalloonShot_Bullet1Death
    {0.0f, 0.0f, false, 0, 54}, // BalloonShot_Bullet2Death
    {0.0f, 0.0f, false, 0, 54}, // BalloonShot_Bullet3Death
    {0.25f, 0.25f, true, 1, 54}, // Dunk_Idle
    {0.25f, 0.25f, true, 1, 55}, // Dunk_Spin
    {0.0833f, 0.0833f, false, 1, 56}, // Dunk_Stop
    {0.25f, 0.25f, true, 1, 57}, // DunkPole_Idle
    {0.25f, 0.25f, true, 1, 58}, // DunkPlatform_Idle
    {0.5417f, 0.5417f, false, 1, 59}, // DunkPlatform_Drop
    {0.25f, 0.25f, true, 1, 60}, // DunkPlatform_Down
    {0.2917f, 0.2917f, false, 1, 61}, // DunkPlatform_Raise
    {0.0f, 0.0f, false, 0, 62}, // DunkSpark_False
    {0.2083f, 0.2083f, false, 1, 62}, // DunkSpark_Spark
    {0.25f, 0.25f, true, 2, 63}, // Rope_Boil
    {1.0f, 1.0f, true, 2, 65}, // PoleBot_Idle
    {0.3333f, 0.3333f, true, 2, 67}, // PoleBot_Fall
    {0.375f, 0.375f, true, 2, 69}, // PoleBot_Death
    {0.25f, 0.25f, true, 7, 71}, // Cannon_Idle
    {0.25f, 0.25f, false, 7, 78}, // Cannon_Cannon1Shoot
    {0.25f, 0.25f, false, 7, 85}, // Cannon_Cannon3Shoot
    {0.25f, 0.25f, false, 7, 92}, // Cannon_Cannon2Shoot
    {0.2917f, 0.2917f, false, 7, 99}, // Cannon_Droop
    {0.0417f, 0.0417f, true, 7, 106}, // Cannon_Dead
    {0.0f, 0.0f, false, 0, 113}, // CannonShot_Start
    {0.6667f, 0.6667f, true, 1, 113}, // CannonShot_OrangeB
    {0.6667f, 0.6667f, true, 1, 114}, // CannonShot_GreenA
    {0.6667f, 0.6667f, true, 1, 115}, // CannonShot_GreenB
    {0.6667f, 0.6667f, true, 1, 116}, // CannonShot_PinkA
    {0.6667f, 0.6667f, true, 1, 117}, // CannonShot_PinkB
    {0.6667f, 0.6667f, true, 1, 118}, // CannonShot_OrangeA
    {0.25f, 0.25f, true, 1, 119}, // CannonShotSpeedlines_Lines
    {0.875f, 0.875f, true, 3, 120}, // Arcade_Idle
    {1.0833f, 1.0833f, true, 3, 123}, // Arcade_Attack
    {0.25f, 0.25f, false, 1, 126}, // Arcade_Death
    {1.3333f, 1.3333f, true, 1, 127}, // ArcadeShot_Shot
    {0.375f, 0.3333f, false, 1, 128}, // ArcadeShot_Death
    {0.2083f, 0.2083f, true, 1, 129}, // ArcadeIntro_animplatforminglevelarcadebulletintro
    {0.4583f, 0.4583f, true, 1, 130}, // ArcadeIntro_animplatforminglevelarcadebulletintroloop
    {1.0f, 1.0f, true, 1, 131}, // Pretzel_Jump
    {0.0f, 0.0f, false, 0, 132}, // Hotdog_False
    {2.375f, 2.375f, false, 2, 132}, // Hotdog_Death
    {0.0f, 0.0f, false, 0, 134}, // Hotdog_End
    {1.0f, 1.0f, true, 3, 134}, // Hotdog_Dance
    {0.0f, 0.0f, false, 0, 137}, // HotdogShot_Start
    {0.6667f, 0.6667f, true, 1, 137}, // HotdogShot_Ketchup
    {0.6667f, 0.6667f, true, 1, 138}, // HotdogShot_Mustard
    {0.6667f, 0.6667f, true, 1, 139}, // HotdogShot_Relish
    {0.0f, 0.0f, false, 0, 140}, // HotdogShotSplash_Start
    {0.5f, 0.5f, true, 1, 140}, // HotdogShotSplash_Ketchup
    {0.5f, 0.5f, true, 1, 141}, // HotdogShotSplash_Mustard
    {0.5833f, 0.5833f, true, 1, 142}, // HotdogShotSplash_Relish
    {0.5f, 0.4167f, false, 1, 143}, // HotdogSpark_animlv21hotdogprojectileSpark
    {0.6667f, 0.6667f, true, 1, 144}, // Coin_animlevelcoinidle
    {0.7083f, 0.6667f, true, 1, 145}, // Coin_animlevelcoindeath
    {0.7083f, 0.7083f, false, 1, 146}, // Coin_animlevelcoindeathreverse
    {0.75f, 0.7083f, false, 1, 147}, // SmallBang_A
    {0.875f, 0.8333f, false, 1, 148}, // SmallBang_B
    {0.8333f, 0.7917f, false, 1, 149}, // SmallBang_C
    {0.7917f, 0.4583f, false, 1, 150}, // SmallZap_A
    {0.9167f, 0.625f, false, 1, 151}, // SmallStars_A
    {0.875f, 0.5833f, false, 1, 152}, // SmallStars_B
    {1.0833f, 0.8333f, false, 1, 153}, // BigBang_A
    {0.875f, 0.5833f, false, 1, 154}, // BigBang_B
    {1.2083f, 0.9583f, false, 1, 155}, // BigBang_C
    {0.8333f, 0.4583f, false, 1, 156}, // BigZap_A
    {0.9583f, 0.625f, false, 1, 157}, // BigStars_A
    {0.9583f, 0.5833f, false, 1, 158}, // BigStars_B
    {0.4583f, 0.4583f, true, 1, 159}, // BossBang_A
};
inline constexpr float dunk_at[][2] = {{11180.0f, -116.0f}, {11562.0f, -352.0f}, {11894.0f, -116.0f}, {12188.0f, 116.0f}, {12347.0f, -342.0f}, {12929.0f, -116.0f}, {13315.0f, 116.0f}, {13391.0f, -352.0f}, {13789.0f, -116.0f}, {14374.0f, 116.0f}, {14457.0f, -352.0f}, {14744.0f, -116.0f}};
inline constexpr float rope_at[][2] = {{12614.0f, 342.0f}, {14046.0f, 343.0f}};
inline constexpr float coin_at[][2] = {{4388.0f, 490.0f}, {8721.0f, 417.0f}, {13458.425f, 165.1966f}, {17168.0f, 95.0f}, {23100.764f, 1185.0f}};
inline constexpr float windows[][4] = {{3343.5f, 457.5f, 3637.5f, 258.5f}, {5106.5f, 457.5f, 5400.5f, 258.5f}};
constexpr int decor_count = 409;
constexpr int decor_front = 269;
constexpr uint16_t mugshot = 1656;
constexpr int mugshot_page = 58;
// En que tramos de la camara se usa cada hoja: bit k = de -512 + 512 k en adelante.
constexpr int zone_size = 512, zone_first = -512, zone_count = 56;
inline constexpr uint64_t sheet_zones[] = {
    0x7fffffffffffffull, 0x7fffffffffffffull, 0x7fffffffffffffull, 0xffffffffff07full, 0xffffff0fff07full,
    0xffffff0fff07full, 0xffffff0fff07full, 0x1f8000001f81full, 0x7ff8ffffffffffull, 0xffff87ffffull,
    0x3ffull, 0x3ffull, 0x3ffull, 0x3ffull, 0x3ffull,
    0x3ffull, 0x3ffull, 0x78001f8ffffull, 0x7e000003f801feull, 0x3fff9fffcull,
    0x3fff0fff8ull, 0x7fff1ffe0ull, 0x7fffffffffff80ull, 0x3f801fe00ull, 0x7e1fffffff800ull,
    0x7f800fffff8000ull, 0xfffffff0000ull, 0x780003fff00000ull, 0x3ffff800000ull, 0x7801e1f0000000ull,
    0x7803fff0000000ull, 0x7fffc0000000ull, 0x3fe00000000ull, 0x3f800000000ull, 0x3f800000000ull,
    0x3f800000000ull, 0x3f800000000ull, 0x3f800000000ull, 0x3f800000000ull, 0x3f800000000ull,
    0x3f800000000ull, 0x3f800000000ull, 0x3f800000000ull, 0x3f800000000ull, 0x3f800000000ull,
    0x3f800000000ull, 0x3fff800000000ull, 0x787fe000000000ull, 0x3fffe000000000ull, 0xfff0000000000ull,
    0x7ff00000000000ull, 0x7f000000000000ull, 0x7c000000000000ull, 0x78000000000000ull, 0x78000000000000ull,
    0x78000000000000ull, 0x78000000000000ull, 0x78000000000000ull, 0xf8000000000000ull,
};
inline const Image *sprites;
inline const Key *keys;
inline const Track *tracks;
inline const Decor *decor;
}
namespace circus_tab {
constexpr unsigned bytes = 93840;
// Reparte la memoria donde se leyo assets/circus.tab.
inline void use(const unsigned char *at)
{
    circus_art::sprites = reinterpret_cast<const circus_art::Image *>(at + 0);
    circus_art::keys = reinterpret_cast<const circus_art::Key *>(at + 46396);
    circus_art::tracks = reinterpret_cast<const circus_art::Track *>(at + 70012);
    circus_art::decor = reinterpret_cast<const circus_art::Decor *>(at + 72572);
}
}
