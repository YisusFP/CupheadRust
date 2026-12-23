#pragma once
#include <cstdint>
// GENERADO por tools/pack_circus_atlas.py. No editar a mano.
// Funfair Fever (scene_level_platforming_2_1F): sprites, clips de los Animator y decorado.
namespace circus_art
{
constexpr int pages = 54;
/// left/top: esquina respecto al pivote (y hacia arriba); unit: unidades de mundo por texel.
struct Image { uint8_t page; int16_t x, y, w, h; float left, top, unit; };
/// x, y: posicion del hijo respecto a la raiz desde t.
struct Key { float t; int16_t spr; float x, y; };
/// Un SpriteRenderer de un clip: escala, capa y orden.
struct Track { uint16_t first, count; int16_t order; uint8_t layer; float sx, sy; };
/// end: evento con el que se destruye el efecto, o la duracion.
struct Clip { float len, end; bool loop; uint8_t tracks; uint16_t first; };
/// Posicion = (x, y) + camara * (speed, speed_y), o relativa a CircusView.mover[mover]; se ve con la camara entre lo y hi.
/// masked: solo a traves de `windows`.
struct Decor { uint16_t spr; float x, y, speed, speed_y, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer; int8_t mover; bool masked; float lo, hi; };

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

static constexpr Clip clips[] = {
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
static constexpr Track tracks[] = {
    {0, 4, 98, 0, 1.0f, 1.0f}, // FeetLeft
    {4, 4, 98, 0, 1.0f, 1.0f}, // FeetRight
    {8, 4, 97, 0, 1.0f, 1.0f}, // Shadow
    {12, 4, 99, 0, 1.0f, 1.0f}, // Top
    {16, 11, 97, 0, 1.0f, 1.0f}, // Shadow
    {27, 11, 99, 0, 1.0f, 1.0f}, // Top
    {38, 3, 97, 0, 1.0f, 1.0f}, // Shadow
    {41, 3, 99, 0, 1.0f, 1.0f}, // Top
    {44, 4, 97, 0, 1.0f, 1.0f}, // Shadow
    {48, 4, 99, 0, 1.0f, 1.0f}, // Top
    {52, 4, 98, 0, 1.0f, 1.0f}, // FeetLeft
    {56, 4, 98, 0, 1.0f, 1.0f}, // FeetRight
    {60, 4, 97, 0, 1.0f, 1.0f}, // Shadow
    {64, 4, 99, 0, 1.0f, 1.0f}, // Top
    {68, 4, 98, 0, 1.0f, 1.0f}, // FeetLeft
    {72, 4, 98, 0, 1.0f, 1.0f}, // FeetRight
    {76, 4, 97, 0, 1.0f, 1.0f}, // Shadow
    {80, 4, 99, 0, 1.0f, 1.0f}, // Top
    {84, 4, 98, 0, 1.0f, 1.0f}, // FeetLeft
    {88, 4, 98, 0, 1.0f, 1.0f}, // FeetRight
    {92, 4, 97, 0, 1.0f, 1.0f}, // Shadow
    {96, 4, 99, 0, 1.0f, 1.0f}, // Top
    {100, 7, 98, 0, 1.0f, 1.0f}, // FeetLeft
    {107, 7, 98, 0, 1.0f, 1.0f}, // FeetRight
    {114, 7, 97, 0, 1.0f, 1.0f}, // Shadow
    {121, 7, 99, 0, 1.0f, 1.0f}, // Top
    {128, 7, 98, 0, 1.0f, 1.0f}, // FeetLeft
    {135, 7, 98, 0, 1.0f, 1.0f}, // FeetRight
    {142, 7, 97, 0, 1.0f, 1.0f}, // Shadow
    {149, 7, 99, 0, 1.0f, 1.0f}, // Top
    {156, 11, 0, 1, 1.0f, 1.0f}, // Smoke
    {167, 3, 0, 1, 1.0f, 1.0f}, // (raiz)
    {170, 6, 0, 1, 1.0f, 1.0f}, // (raiz)
    {176, 10, 20, 2, 1.0f, 1.0f}, // (raiz)
    {186, 3, 19, 2, 1.0f, 1.0f}, // (raiz)
    {189, 3, 19, 2, 1.0f, 1.0f}, // (raiz)
    {192, 8, 0, 2, 1.0f, 1.0f}, // (raiz)
    {200, 16, 1, 2, 1.0f, 1.0f}, // FX
    {216, 6, 0, 2, 1.0f, 1.0f}, // (raiz)
    {222, 15, 0, 2, 1.0f, 1.0f}, // (raiz)
    {237, 14, 0, 2, 1.0f, 1.0f}, // (raiz)
    {251, 16, 1, 2, 1.0f, 1.0f}, // FX
    {267, 3, 40, 5, 1.0f, 1.0f}, // MotionLines
    {270, 8, 41, 5, 1.0f, 1.0f}, // Shapes
    {278, 22, 42, 5, 1.0f, 1.0f}, // Puffs
    {300, 31, 5, 7, 1.0f, 1.0f}, // (raiz)
    {331, 50, 5, 7, 1.0f, 1.0f}, // (raiz)
    {381, 31, 5, 7, 1.0f, 1.0f}, // (raiz)
    {412, 52, 5, 7, 1.0f, 1.0f}, // (raiz)
    {464, 31, 5, 7, 1.0f, 1.0f}, // (raiz)
    {495, 34, 5, 7, 1.0f, 1.0f}, // (raiz)
    {529, 8, 1, 7, 1.0f, 1.0f}, // (raiz)
    {537, 6, 1, 7, 1.0f, 1.0f}, // (raiz)
    {543, 10, 1, 7, 1.0f, 1.0f}, // (raiz)
    {553, 3, 1, 2, 1.0f, 1.0f}, // Target
    {556, 6, 1, 2, 1.0f, 1.0f}, // Target
    {562, 2, 1, 2, 1.0f, 1.0f}, // Target
    {564, 3, 0, 2, 1.0f, 1.0f}, // Pole
    {567, 3, -1, 2, 1.0f, 1.0f}, // Platform
    {570, 13, -1, 2, 1.0f, 1.0f}, // Platform
    {583, 3, -1, 2, 1.0f, 1.0f}, // Platform
    {586, 7, -1, 2, 1.0f, 1.0f}, // Platform
    {593, 5, 0, 6, 1.0f, 1.0f}, // Spark
    {598, 3, 2, 2, 1.0f, 1.0f}, // Pole1
    {601, 3, -1, 2, 1.0f, 1.0f}, // Pole1/Pole2
    {604, 12, 0, 2, 1.0f, 1.0f}, // (raiz)
    {616, 12, 3, 2, 1.0f, 1.0f}, // Hands
    {628, 4, 0, 2, 1.0f, 1.0f}, // (raiz)
    {632, 4, 3, 2, 1.0f, 1.0f}, // Hands
    {636, 9, 0, 2, 1.0f, 1.0f}, // (raiz)
    {645, 1, 3, 2, 1.0f, 1.0f}, // Hands
    {646, 3, 0, 2, 1.0f, 1.0f}, // (raiz)
    {649, 1, 1, 2, 1.0f, 1.0f}, // Cannon1
    {650, 3, -1, 2, 1.0f, 1.0f}, // Cannon1/Tank
    {653, 1, 1, 2, 1.0f, 1.0f}, // Cannon2
    {654, 3, -1, 2, 1.0f, 1.0f}, // Cannon2/Tank
    {657, 1, 1, 2, 1.0f, 1.0f}, // Cannon3
    {658, 3, -1, 2, 1.0f, 1.0f}, // Cannon3/Tank
    {661, 3, 0, 2, 1.0f, 1.0f}, // (raiz)
    {664, 6, 1, 2, 1.0f, 1.0f}, // Cannon1
    {670, 3, -1, 2, 1.0f, 1.0f}, // Cannon1/Tank
    {673, 1, 1, 2, 1.0f, 1.0f}, // Cannon2
    {674, 3, -1, 2, 1.0f, 1.0f}, // Cannon2/Tank
    {677, 1, 1, 2, 1.0f, 1.0f}, // Cannon3
    {678, 3, -1, 2, 1.0f, 1.0f}, // Cannon3/Tank
    {681, 3, 0, 2, 1.0f, 1.0f}, // (raiz)
    {684, 1, 1, 2, 1.0f, 1.0f}, // Cannon1
    {685, 3, -1, 2, 1.0f, 1.0f}, // Cannon1/Tank
    {688, 1, 1, 2, 1.0f, 1.0f}, // Cannon2
    {689, 3, -1, 2, 1.0f, 1.0f}, // Cannon2/Tank
    {692, 6, 1, 2, 1.0f, 1.0f}, // Cannon3
    {698, 3, -1, 2, 1.0f, 1.0f}, // Cannon3/Tank
    {701, 3, 0, 2, 1.0f, 1.0f}, // (raiz)
    {704, 1, 1, 2, 1.0f, 1.0f}, // Cannon1
    {705, 3, -1, 2, 1.0f, 1.0f}, // Cannon1/Tank
    {708, 6, 1, 2, 1.0f, 1.0f}, // Cannon2
    {714, 3, -1, 2, 1.0f, 1.0f}, // Cannon2/Tank
    {717, 1, 1, 2, 1.0f, 1.0f}, // Cannon3
    {718, 3, -1, 2, 1.0f, 1.0f}, // Cannon3/Tank
    {721, 3, 0, 2, 1.0f, 1.0f}, // (raiz)
    {724, 7, 1, 2, 1.0f, 1.0f}, // Cannon1
    {731, 3, -1, 2, 1.0f, 1.0f}, // Cannon1/Tank
    {734, 7, 1, 2, 1.0f, 1.0f}, // Cannon2
    {741, 3, -1, 2, 1.0f, 1.0f}, // Cannon2/Tank
    {744, 7, 1, 2, 1.0f, 1.0f}, // Cannon3
    {751, 3, -1, 2, 1.0f, 1.0f}, // Cannon3/Tank
    {754, 1, 0, 2, 1.0f, 1.0f}, // (raiz)
    {755, 1, 1, 2, 1.0f, 1.0f}, // Cannon1
    {756, 1, -1, 2, 1.0f, 1.0f}, // Cannon1/Tank
    {757, 1, 1, 2, 1.0f, 1.0f}, // Cannon2
    {758, 1, -1, 2, 1.0f, 1.0f}, // Cannon2/Tank
    {759, 1, 1, 2, 1.0f, 1.0f}, // Cannon3
    {760, 1, -1, 2, 1.0f, 1.0f}, // Cannon3/Tank
    {761, 16, 0, 5, 1.0f, 1.0f}, // (raiz)
    {777, 16, 0, 5, 1.0f, 1.0f}, // (raiz)
    {793, 16, 0, 5, 1.0f, 1.0f}, // (raiz)
    {809, 16, 0, 5, 1.0f, 1.0f}, // (raiz)
    {825, 16, 0, 5, 1.0f, 1.0f}, // (raiz)
    {841, 16, 0, 5, 1.0f, 1.0f}, // (raiz)
    {857, 3, 0, 5, 1.0f, 1.0f}, // MovingLines
    {860, 21, 1, 2, 1.0f, 1.0f}, // (raiz)
    {881, 20, -1, 2, 1.0f, 1.0f}, // Arm_Left
    {901, 20, 2, 2, 1.0f, 1.0f}, // Arm_Right
    {921, 24, 1, 2, 1.0f, 1.0f}, // (raiz)
    {945, 12, -1, 2, 1.0f, 1.0f}, // Arm_Left
    {957, 12, 2, 2, 1.0f, 1.0f}, // Arm_Right
    {969, 6, 1, 2, 1.0f, 1.0f}, // (raiz)
    {975, 32, 2, 2, 1.0f, 1.0f}, // Sprite
    {1007, 9, 2, 2, 1.0f, 1.0f}, // Sprite
    {1016, 5, 2, 2, 1.0f, 1.0f}, // (raiz)
    {1021, 11, 2, 2, 1.0f, 1.0f}, // (raiz)
    {1032, 24, 0, 2, 1.0f, 1.0f}, // Entity
    {1056, 20, 0, 2, 1.0f, 1.0f}, // (raiz)
    {1076, 30, 0, 6, 1.0f, 1.0f}, // DeathFx
    {1106, 24, 0, 2, 1.0f, 1.0f}, // (raiz)
    {1130, 9, 3, 2, 1.0f, 1.0f}, // MidCover
    {1139, 9, 6, 2, 1.0f, 1.0f}, // TopCover
    {1148, 16, 2, 2, 1.0f, 1.0f}, // (raiz)
    {1164, 16, 2, 2, 1.0f, 1.0f}, // (raiz)
    {1180, 16, 2, 2, 1.0f, 1.0f}, // (raiz)
    {1196, 6, 1, 2, 1.0f, 1.0f}, // Splashs
    {1202, 6, 1, 2, 1.0f, 1.0f}, // Splashs
    {1208, 7, 1, 2, 1.0f, 1.0f}, // Splashs
    {1215, 6, 3, 6, 1.0f, 1.0f}, // (raiz)
    {1221, 16, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1237, 17, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1254, 17, 0, 1, 1.0f, 1.0f}, // (raiz)
    {1271, 18, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1289, 20, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1309, 19, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1328, 11, 1, 6, 1.0f, 1.0f}, // (raiz)
    {1339, 15, 2, 6, 1.0f, 1.0f}, // (raiz)
    {1354, 14, 2, 6, 1.0f, 1.0f}, // (raiz)
    {1368, 20, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1388, 14, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1402, 23, 0, 6, 1.0f, 1.0f}, // (raiz)
    {1425, 11, 1, 6, 1.0f, 1.0f}, // (raiz)
    {1436, 15, 2, 6, 1.0f, 1.0f}, // (raiz)
    {1451, 14, 2, 6, 1.0f, 1.0f}, // (raiz)
    {1465, 11, 100, 6, 1.0f, 1.0f}, // (raiz)
};
static constexpr Key keys[] = {
    {0.0f, 185, 0.0f, 0.0f},
    {0.0417f, 186, 0.0f, 0.0f},
    {0.0833f, 187, 0.0f, 0.0f},
    {0.125f, 188, 0.0f, 0.0f},
    {0.0f, 189, 0.0f, 0.0f},
    {0.0417f, 190, 0.0f, 0.0f},
    {0.0833f, 191, 0.0f, 0.0f},
    {0.125f, 192, 0.0f, 0.0f},
    {0.0f, 193, 0.0f, 0.0f},
    {0.0417f, 194, 0.0f, 0.0f},
    {0.0833f, 195, 0.0f, 0.0f},
    {0.125f, 196, 0.0f, 0.0f},
    {0.0f, 197, 0.0f, 0.0f},
    {0.0417f, 198, 0.0f, 0.0f},
    {0.0833f, 199, 0.0f, 0.0f},
    {0.125f, 200, 0.0f, 0.0f},
    {0.0f, 201, 0.0f, 0.0f},
    {0.0417f, 202, 0.0f, 0.0f},
    {0.0833f, 203, 0.0f, 0.0f},
    {0.125f, 204, 0.0f, 0.0f},
    {0.1667f, 205, 0.0f, 0.0f},
    {0.2083f, 206, 0.0f, 0.0f},
    {0.25f, 207, 0.0f, 0.0f},
    {0.2917f, 208, 0.0f, 0.0f},
    {0.3333f, 209, 0.0f, 0.0f},
    {0.375f, 210, 0.0f, 0.0f},
    {0.4167f, 211, 0.0f, 0.0f},
    {0.0f, 212, 0.0f, 0.0f},
    {0.0417f, 213, 0.0f, 0.0f},
    {0.0833f, 214, 0.0f, 0.0f},
    {0.125f, 215, 0.0f, 0.0f},
    {0.1667f, 216, 0.0f, 0.0f},
    {0.2083f, 217, 0.0f, 0.0f},
    {0.25f, 218, 0.0f, 0.0f},
    {0.2917f, 219, 0.0f, 0.0f},
    {0.3333f, 220, 0.0f, 0.0f},
    {0.375f, 221, 0.0f, 0.0f},
    {0.4167f, 222, 0.0f, 0.0f},
    {0.0f, 223, 0.0f, 0.0f},
    {0.0833f, 224, 0.0f, 0.0f},
    {0.1667f, 225, 0.0f, 0.0f},
    {0.0f, 226, 0.0f, 0.0f},
    {0.0833f, 227, 0.0f, 0.0f},
    {0.1667f, 228, 0.0f, 0.0f},
    {0.0f, 229, 0.0f, 0.0f},
    {0.0417f, 230, 0.0f, 0.0f},
    {0.0833f, 201, 0.0f, 0.0f},
    {0.125f, 202, 0.0f, 0.0f},
    {0.0f, 231, 0.0f, 0.0f},
    {0.0417f, 232, 0.0f, 0.0f},
    {0.0833f, 212, 0.0f, 0.0f},
    {0.125f, 213, 0.0f, 0.0f},
    {0.0f, 233, 0.0f, 0.0f},
    {0.0417f, 234, 0.0f, 0.0f},
    {0.0833f, 235, 0.0f, 0.0f},
    {0.125f, 236, 0.0f, 0.0f},
    {0.0f, 237, 0.0f, 0.0f},
    {0.0417f, 238, 0.0f, 0.0f},
    {0.0833f, 239, 0.0f, 0.0f},
    {0.125f, 240, 0.0f, 0.0f},
    {0.0f, 241, 0.0f, 0.0f},
    {0.0417f, 242, 0.0f, 0.0f},
    {0.0833f, 243, 0.0f, 0.0f},
    {0.125f, 244, 0.0f, 0.0f},
    {0.0f, 245, 0.0f, 0.0f},
    {0.0417f, 246, 0.0f, 0.0f},
    {0.0833f, 247, 0.0f, 0.0f},
    {0.125f, 248, 0.0f, 0.0f},
    {0.0f, 185, 0.0f, 0.0f},
    {0.0417f, 249, 0.0f, 0.0f},
    {0.0833f, 187, 0.0f, 0.0f},
    {0.125f, 250, 0.0f, 0.0f},
    {0.0f, 189, 0.0f, 0.0f},
    {0.0417f, 190, 0.0f, 0.0f},
    {0.0833f, 251, 0.0f, 0.0f},
    {0.125f, 192, 0.0f, 0.0f},
    {0.0f, 193, 0.0f, 0.0f},
    {0.0417f, 194, 0.0f, 0.0f},
    {0.0833f, 195, 0.0f, 0.0f},
    {0.125f, 196, 0.0f, 0.0f},
    {0.0f, 197, 0.0f, 0.0f},
    {0.0417f, 198, 0.0f, 0.0f},
    {0.0833f, 199, 0.0f, 0.0f},
    {0.125f, 200, 0.0f, 0.0f},
    {0.0f, 233, 0.0f, 0.0f},
    {0.0417f, 234, 0.0f, 0.0f},
    {0.0833f, 252, 0.0f, 0.0f},
    {0.125f, 236, 0.0f, 0.0f},
    {0.0f, 237, 0.0f, 0.0f},
    {0.0417f, 253, 0.0f, 0.0f},
    {0.0833f, 239, 0.0f, 0.0f},
    {0.125f, 254, 0.0f, 0.0f},
    {0.0f, 241, 0.0f, 0.0f},
    {0.0417f, 242, 0.0f, 0.0f},
    {0.0833f, 243, 0.0f, 0.0f},
    {0.125f, 244, 0.0f, 0.0f},
    {0.0f, 245, 0.0f, 0.0f},
    {0.0417f, 246, 0.0f, 0.0f},
    {0.0833f, 247, 0.0f, 0.0f},
    {0.125f, 248, 0.0f, 0.0f},
    {0.0f, 187, 0.0f, 0.0f},
    {0.0417f, 250, 0.0f, 0.0f},
    {0.0833f, 233, 0.0f, 0.0f},
    {0.125f, 234, 0.0f, 0.0f},
    {0.1667f, 235, 0.0f, 0.0f},
    {0.2083f, 236, 0.0f, 0.0f},
    {0.25f, 185, 0.0f, 0.0f},
    {0.0f, 191, 0.0f, 0.0f},
    {0.0417f, 192, 0.0f, 0.0f},
    {0.0833f, 237, 0.0f, 0.0f},
    {0.125f, 253, 0.0f, 0.0f},
    {0.1667f, 239, 0.0f, 0.0f},
    {0.2083f, 240, 0.0f, 0.0f},
    {0.25f, 189, 0.0f, 0.0f},
    {0.0f, 195, 0.0f, 0.0f},
    {0.0417f, 196, 0.0f, 0.0f},
    {0.0833f, 241, 0.0f, 0.0f},
    {0.125f, 242, 0.0f, 0.0f},
    {0.1667f, 243, 0.0f, 0.0f},
    {0.2083f, 244, 0.0f, 0.0f},
    {0.25f, 193, 0.0f, 0.0f},
    {0.0f, 255, 0.0f, 0.0f},
    {0.0417f, 256, 0.0f, 0.0f},
    {0.0833f, 257, 0.0f, 0.0f},
    {0.125f, 258, 0.0f, 0.0f},
    {0.1667f, 259, 0.0f, 0.0f},
    {0.2083f, 260, 0.0f, 0.0f},
    {0.25f, 261, 0.0f, 0.0f},
    {0.0f, 234, 0.0f, 0.0f},
    {0.0417f, 235, 0.0f, 0.0f},
    {0.0833f, 236, 0.0f, 0.0f},
    {0.125f, 185, 0.0f, 0.0f},
    {0.1667f, 186, 0.0f, 0.0f},
    {0.2083f, 187, 0.0f, 0.0f},
    {0.25f, 188, 0.0f, 0.0f},
    {0.0f, 253, 0.0f, 0.0f},
    {0.0417f, 239, 0.0f, 0.0f},
    {0.0833f, 240, 0.0f, 0.0f},
    {0.125f, 189, 0.0f, 0.0f},
    {0.1667f, 190, 0.0f, 0.0f},
    {0.2083f, 251, 0.0f, 0.0f},
    {0.25f, 192, 0.0f, 0.0f},
    {0.0f, 242, 0.0f, 0.0f},
    {0.0417f, 243, 0.0f, 0.0f},
    {0.0833f, 244, 0.0f, 0.0f},
    {0.125f, 193, 0.0f, 0.0f},
    {0.1667f, 194, 0.0f, 0.0f},
    {0.2083f, 195, 0.0f, 0.0f},
    {0.25f, 196, 0.0f, 0.0f},
    {0.0f, 262, 0.0f, 0.0f},
    {0.0417f, 263, 0.0f, 0.0f},
    {0.0833f, 264, 0.0f, 0.0f},
    {0.125f, 265, 0.0f, 0.0f},
    {0.1667f, 266, 0.0f, 0.0f},
    {0.2083f, 267, 0.0f, 0.0f},
    {0.25f, 268, 0.0f, 0.0f},
    {0.0f, 269, 0.0f, 0.0f},
    {0.0417f, 270, 0.0f, 0.0f},
    {0.0833f, 271, 0.0f, 0.0f},
    {0.125f, 272, 0.0f, 0.0f},
    {0.1667f, 273, 0.0f, 0.0f},
    {0.2083f, 274, 0.0f, 0.0f},
    {0.25f, 275, 0.0f, 0.0f},
    {0.2917f, 276, 0.0f, 0.0f},
    {0.3333f, 277, 0.0f, 0.0f},
    {0.375f, 278, 0.0f, 0.0f},
    {0.4167f, 279, 0.0f, 0.0f},
    {0.0f, 280, 0.0f, 0.0f},
    {0.0833f, 281, 0.0f, 0.0f},
    {0.1667f, 282, 0.0f, 0.0f},
    {0.0f, 283, 0.0f, 0.0f},
    {0.0417f, 284, 0.0f, 0.0f},
    {0.0833f, 285, 0.0f, 0.0f},
    {0.125f, 286, 0.0f, 0.0f},
    {0.1667f, 287, 0.0f, 0.0f},
    {0.2083f, 288, 0.0f, 0.0f},
    {0.0f, 289, 0.0f, 0.0f},
    {0.0417f, 290, 0.0f, 0.0f},
    {0.0833f, 291, 0.0f, 0.0f},
    {0.125f, 292, 0.0f, 0.0f},
    {0.1667f, 293, 0.0f, 0.0f},
    {0.2083f, 294, 0.0f, 0.0f},
    {0.25f, 295, 0.0f, 0.0f},
    {0.2917f, 296, 0.0f, 0.0f},
    {0.3333f, 297, 0.0f, 0.0f},
    {0.375f, 298, 0.0f, 0.0f},
    {0.0f, 299, 0.0f, 0.0f},
    {0.0833f, 300, 0.0f, 0.0f},
    {0.1667f, 301, 0.0f, 0.0f},
    {0.0f, 302, 0.0f, 0.0f},
    {0.0833f, 303, 0.0f, 0.0f},
    {0.1667f, 304, 0.0f, 0.0f},
    {0.0f, -1, 0.0f, 0.0f},
    {0.2917f, 305, 0.0f, 0.0f},
    {0.375f, 306, 0.0f, 0.0f},
    {0.4167f, 307, 0.0f, 0.0f},
    {0.4583f, 308, 0.0f, 0.0f},
    {0.5f, 309, 0.0f, 0.0f},
    {0.5417f, 310, 0.0f, 0.0f},
    {0.5833f, 311, 0.0f, 0.0f},
    {0.0f, 312, 0.0f, 0.0f},
    {0.0417f, 313, 0.0f, 0.0f},
    {0.0833f, 314, 0.0f, 0.0f},
    {0.125f, 315, 0.0f, 0.0f},
    {0.1667f, 316, 0.0f, 0.0f},
    {0.2083f, 317, 0.0f, 0.0f},
    {0.25f, 318, 0.0f, 0.0f},
    {0.2917f, 319, 0.0f, 0.0f},
    {0.375f, 320, 0.0f, 0.0f},
    {0.4167f, 321, 0.0f, 0.0f},
    {0.4583f, 322, 0.0f, 0.0f},
    {0.5f, 323, 0.0f, 0.0f},
    {0.5417f, 324, 0.0f, 0.0f},
    {0.5833f, 325, 0.0f, 0.0f},
    {0.625f, 326, 0.0f, 0.0f},
    {0.6667f, -1, 0.0f, 0.0f},
    {0.0f, 327, 0.0f, 0.0f},
    {0.0417f, 328, 0.0f, 0.0f},
    {0.0833f, 329, 0.0f, 0.0f},
    {0.125f, 330, 0.0f, 0.0f},
    {0.1667f, 331, 0.0f, 0.0f},
    {0.2083f, 332, 0.0f, 0.0f},
    {0.0f, 333, 0.0f, 0.0f},
    {0.0417f, 334, 0.0f, 0.0f},
    {0.0833f, 335, 0.0f, 0.0f},
    {0.125f, 336, 0.0f, 0.0f},
    {0.1667f, 337, 0.0f, 0.0f},
    {0.2083f, 338, 0.0f, 0.0f},
    {0.25f, 339, 0.0f, 0.0f},
    {0.2917f, 340, 0.0f, 0.0f},
    {0.3333f, 341, 0.0f, 0.0f},
    {0.375f, 342, 0.0f, 0.0f},
    {0.4167f, 343, 0.0f, 0.0f},
    {0.4583f, 344, 0.0f, 0.0f},
    {0.5f, 345, 0.0f, 0.0f},
    {0.5417f, 346, 0.0f, 0.0f},
    {0.5833f, 347, 0.0f, 0.0f},
    {0.0f, 332, 0.0f, 0.0f},
    {0.0417f, 331, 0.0f, 0.0f},
    {0.0833f, 330, 0.0f, 0.0f},
    {0.125f, 329, 0.0f, 0.0f},
    {0.1667f, 328, 0.0f, 0.0f},
    {0.2083f, 327, 0.0f, 0.0f},
    {0.25f, 311, 0.0f, 0.0f},
    {0.2917f, 310, 0.0f, 0.0f},
    {0.3333f, 309, 0.0f, 0.0f},
    {0.375f, 308, 0.0f, 0.0f},
    {0.4167f, 307, 0.0f, 0.0f},
    {0.4583f, 306, 0.0f, 0.0f},
    {0.5f, 305, 0.0f, 0.0f},
    {0.5417f, -1, 0.0f, 0.0f},
    {0.0f, -1, 0.0f, 0.0f},
    {0.5f, 348, 0.0f, 0.0f},
    {0.5833f, 349, 0.0f, 0.0f},
    {0.625f, 350, 0.0f, 0.0f},
    {0.6667f, 351, 0.0f, 0.0f},
    {0.7083f, 352, 0.0f, 0.0f},
    {0.75f, 353, 0.0f, 0.0f},
    {0.7917f, 354, 0.0f, 0.0f},
    {0.8333f, 355, 0.0f, 0.0f},
    {0.875f, 356, 0.0f, 0.0f},
    {0.9167f, 357, 0.0f, 0.0f},
    {0.9583f, 358, 0.0f, 0.0f},
    {1.0f, 359, 0.0f, 0.0f},
    {1.0417f, 360, 0.0f, 0.0f},
    {1.0833f, 361, 0.0f, 0.0f},
    {1.125f, -1, 0.0f, 0.0f},
    {0.0f, 362, 0.0f, 0.0f},
    {0.0833f, 363, 0.0f, 0.0f},
    {0.1667f, 364, 0.0f, 0.0f},
    {0.0f, 365, 0.0f, 0.0f},
    {0.0417f, 366, 0.0f, 0.0f},
    {0.0833f, 367, 0.0f, 0.0f},
    {0.125f, 368, 0.0f, 0.0f},
    {0.1667f, 369, 0.0f, 0.0f},
    {0.2083f, 370, 0.0f, 0.0f},
    {0.25f, 371, 0.0f, 0.0f},
    {0.2917f, 372, 0.0f, 0.0f},
    {0.0f, 373, 0.0f, 28.0f},
    {0.0417f, 374, 0.0f, 28.0f},
    {0.0833f, 375, 0.0f, 28.0f},
    {0.125f, 376, 0.0f, 28.0f},
    {0.1667f, 377, 0.0f, 28.0f},
    {0.2083f, 378, 0.0f, 28.0f},
    {0.25f, 379, 0.0f, 28.0f},
    {0.2917f, 380, 0.0f, 28.0f},
    {0.3333f, 381, 0.0f, 28.0f},
    {0.375f, 382, 0.0f, 28.0f},
    {0.4167f, 383, 0.0f, 28.0f},
    {0.4583f, 384, 0.0f, 28.0f},
    {0.5f, 385, 0.0f, 28.0f},
    {0.5417f, 386, 0.0f, 28.0f},
    {0.5833f, 387, 0.0f, 28.0f},
    {0.625f, 388, 0.0f, 28.0f},
    {0.6667f, 389, 0.0f, 28.0f},
    {0.7083f, 390, 0.0f, 28.0f},
    {0.75f, 391, 0.0f, 28.0f},
    {0.7917f, 392, 0.0f, 28.0f},
    {0.8333f, 393, 0.0f, 28.0f},
    {0.875f, 394, 0.0f, 28.0f},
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
    {0.0f, 426, 0.0f, 0.0f},
    {0.0333f, 427, 0.0f, 0.0f},
    {0.0667f, 428, 0.0f, 0.0f},
    {0.1f, 429, 0.0f, 0.0f},
    {0.1333f, 430, 0.0f, 0.0f},
    {0.1667f, 431, 0.0f, 0.0f},
    {0.2f, 432, 0.0f, 0.0f},
    {0.2333f, 433, 0.0f, 0.0f},
    {0.2667f, 434, 0.0f, 0.0f},
    {0.3f, 435, 0.0f, 0.0f},
    {0.3333f, 436, 0.0f, 0.0f},
    {0.3667f, 437, 0.0f, 0.0f},
    {0.4f, 438, 0.0f, 0.0f},
    {0.4333f, 439, 0.0f, 0.0f},
    {0.4667f, 440, 0.0f, 0.0f},
    {0.5f, 441, 0.0f, 0.0f},
    {0.5333f, 442, 0.0f, 0.0f},
    {0.5667f, 443, 0.0f, 0.0f},
    {0.6f, 444, 0.0f, 0.0f},
    {0.6333f, 445, 0.0f, 0.0f},
    {0.6667f, 446, 0.0f, 0.0f},
    {0.7f, 447, 0.0f, 0.0f},
    {0.7333f, 448, 0.0f, 0.0f},
    {0.7667f, 449, 0.0f, 0.0f},
    {0.8f, 450, 0.0f, 0.0f},
    {0.8333f, 451, 0.0f, 0.0f},
    {0.8667f, 452, 0.0f, 0.0f},
    {0.9f, 453, 0.0f, 0.0f},
    {0.9333f, 454, 0.0f, 0.0f},
    {0.9667f, 455, 0.0f, 0.0f},
    {1.0f, 456, 0.0f, 0.0f},
    {1.0333f, 457, 0.0f, 0.0f},
    {1.0667f, 458, 0.0f, 0.0f},
    {1.1f, 459, 0.0f, 0.0f},
    {1.1333f, 460, 0.0f, 0.0f},
    {1.1667f, 461, 0.0f, 0.0f},
    {1.2f, 462, 0.0f, 0.0f},
    {1.2333f, 463, 0.0f, 0.0f},
    {1.2667f, 464, 0.0f, 0.0f},
    {1.3f, 465, 0.0f, 0.0f},
    {1.3333f, 466, 0.0f, 0.0f},
    {1.3667f, 467, 0.0f, 0.0f},
    {1.4f, 468, 0.0f, 0.0f},
    {1.4333f, 469, 0.0f, 0.0f},
    {1.4667f, 470, 0.0f, 0.0f},
    {1.5f, 471, 0.0f, 0.0f},
    {1.5333f, 472, 0.0f, 0.0f},
    {1.5667f, 473, 0.0f, 0.0f},
    {1.6f, 474, 0.0f, 0.0f},
    {1.6333f, 475, 0.0f, 0.0f},
    {0.0f, 476, 0.0f, 0.0f},
    {0.0417f, 477, 0.0f, 0.0f},
    {0.0833f, 478, 0.0f, 0.0f},
    {0.125f, 479, 0.0f, 0.0f},
    {0.1667f, 480, 0.0f, 0.0f},
    {0.2083f, 481, 0.0f, 0.0f},
    {0.25f, 482, 0.0f, 0.0f},
    {0.2917f, 483, 0.0f, 0.0f},
    {0.3333f, 484, 0.0f, 0.0f},
    {0.375f, 485, 0.0f, 0.0f},
    {0.4167f, 486, 0.0f, 0.0f},
    {0.4583f, 487, 0.0f, 0.0f},
    {0.5f, 488, 0.0f, 0.0f},
    {0.5417f, 489, 0.0f, 0.0f},
    {0.5833f, 490, 0.0f, 0.0f},
    {0.625f, 491, 0.0f, 0.0f},
    {0.6667f, 492, 0.0f, 0.0f},
    {0.7083f, 493, 0.0f, 0.0f},
    {0.75f, 494, 0.0f, 0.0f},
    {0.7917f, 495, 0.0f, 0.0f},
    {0.8333f, 496, 0.0f, 0.0f},
    {0.875f, 497, 0.0f, 0.0f},
    {0.9167f, 498, 0.0f, 0.0f},
    {0.9583f, 499, 0.0f, 0.0f},
    {1.0f, 500, 0.0f, 0.0f},
    {1.0417f, 501, 0.0f, 0.0f},
    {1.0833f, 502, 0.0f, 0.0f},
    {1.125f, 503, 0.0f, 0.0f},
    {1.1667f, 504, 0.0f, 0.0f},
    {1.2083f, 505, 0.0f, 0.0f},
    {1.25f, 506, 0.0f, 0.0f},
    {0.0f, 507, 0.0f, 0.0f},
    {0.0333f, 508, 0.0f, 0.0f},
    {0.0667f, 509, 0.0f, 0.0f},
    {0.1f, 510, 0.0f, 0.0f},
    {0.1333f, 511, 0.0f, 0.0f},
    {0.1667f, 512, 0.0f, 0.0f},
    {0.2f, 513, 0.0f, 0.0f},
    {0.2333f, 514, 0.0f, 0.0f},
    {0.2667f, 515, 0.0f, 0.0f},
    {0.3f, 516, 0.0f, 0.0f},
    {0.3333f, 517, 0.0f, 0.0f},
    {0.3667f, 518, 0.0f, 0.0f},
    {0.4f, 519, 0.0f, 0.0f},
    {0.4333f, 520, 0.0f, 0.0f},
    {0.4667f, 521, 0.0f, 0.0f},
    {0.5f, 522, 0.0f, 0.0f},
    {0.5333f, 523, 0.0f, 0.0f},
    {0.5667f, 524, 0.0f, 0.0f},
    {0.6f, 525, 0.0f, 0.0f},
    {0.6333f, 526, 0.0f, 0.0f},
    {0.6667f, 527, 0.0f, 0.0f},
    {0.7f, 528, 0.0f, 0.0f},
    {0.7333f, 529, 0.0f, 0.0f},
    {0.7667f, 530, 0.0f, 0.0f},
    {0.8f, 531, 0.0f, 0.0f},
    {0.8333f, 532, 0.0f, 0.0f},
    {0.8667f, 533, 0.0f, 0.0f},
    {0.9f, 534, 0.0f, 0.0f},
    {0.9333f, 535, 0.0f, 0.0f},
    {0.9667f, 536, 0.0f, 0.0f},
    {1.0f, 537, 0.0f, 0.0f},
    {1.0333f, 538, 0.0f, 0.0f},
    {1.0667f, 539, 0.0f, 0.0f},
    {1.1f, 540, 0.0f, 0.0f},
    {1.1333f, 541, 0.0f, 0.0f},
    {1.1667f, 542, 0.0f, 0.0f},
    {1.2f, 543, 0.0f, 0.0f},
    {1.2333f, 544, 0.0f, 0.0f},
    {1.2667f, 545, 0.0f, 0.0f},
    {1.3f, 546, 0.0f, 0.0f},
    {1.3333f, 547, 0.0f, 0.0f},
    {1.3667f, 548, 0.0f, 0.0f},
    {1.4f, 549, 0.0f, 0.0f},
    {1.4333f, 550, 0.0f, 0.0f},
    {1.4667f, 551, 0.0f, 0.0f},
    {1.5f, 552, 0.0f, 0.0f},
    {1.5333f, 553, 0.0f, 0.0f},
    {1.5667f, 554, 0.0f, 0.0f},
    {1.6f, 555, 0.0f, 0.0f},
    {1.6333f, 556, 0.0f, 0.0f},
    {1.6667f, 557, 0.0f, 0.0f},
    {1.7f, 558, 0.0f, 0.0f},
    {0.0f, 559, 0.0f, 0.0f},
    {0.0417f, 560, 0.0f, 0.0f},
    {0.0833f, 561, 0.0f, 0.0f},
    {0.125f, 562, 0.0f, 0.0f},
    {0.1667f, 563, 0.0f, 0.0f},
    {0.2083f, 564, 0.0f, 0.0f},
    {0.25f, 565, 0.0f, 0.0f},
    {0.2917f, 566, 0.0f, 0.0f},
    {0.3333f, 567, 0.0f, 0.0f},
    {0.375f, 568, 0.0f, 0.0f},
    {0.4167f, 569, 0.0f, 0.0f},
    {0.4583f, 570, 0.0f, 0.0f},
    {0.5f, 571, 0.0f, 0.0f},
    {0.5417f, 572, 0.0f, 0.0f},
    {0.5833f, 573, 0.0f, 0.0f},
    {0.625f, 574, 0.0f, 0.0f},
    {0.6667f, 575, 0.0f, 0.0f},
    {0.7083f, 576, 0.0f, 0.0f},
    {0.75f, 577, 0.0f, 0.0f},
    {0.7917f, 578, 0.0f, 0.0f},
    {0.8333f, 579, 0.0f, 0.0f},
    {0.875f, 580, 0.0f, 0.0f},
    {0.9167f, 581, 0.0f, 0.0f},
    {0.9583f, 582, 0.0f, 0.0f},
    {1.0f, 583, 0.0f, 0.0f},
    {1.0417f, 584, 0.0f, 0.0f},
    {1.0833f, 585, 0.0f, 0.0f},
    {1.125f, 586, 0.0f, 0.0f},
    {1.1667f, 587, 0.0f, 0.0f},
    {1.2083f, 588, 0.0f, 0.0f},
    {1.25f, 589, 0.0f, 0.0f},
    {0.0f, 590, 0.0f, 0.0f},
    {0.0333f, 591, 0.0f, 0.0f},
    {0.0667f, 592, 0.0f, 0.0f},
    {0.1f, 593, 0.0f, 0.0f},
    {0.1333f, 594, 0.0f, 0.0f},
    {0.1667f, 595, 0.0f, 0.0f},
    {0.2f, 596, 0.0f, 0.0f},
    {0.2333f, 597, 0.0f, 0.0f},
    {0.2667f, 598, 0.0f, 0.0f},
    {0.3f, 599, 0.0f, 0.0f},
    {0.3333f, 600, 0.0f, 0.0f},
    {0.3667f, 601, 0.0f, 0.0f},
    {0.4f, 602, 0.0f, 0.0f},
    {0.4333f, 603, 0.0f, 0.0f},
    {0.4667f, 604, 0.0f, 0.0f},
    {0.5f, 605, 0.0f, 0.0f},
    {0.5333f, 606, 0.0f, 0.0f},
    {0.5667f, 607, 0.0f, 0.0f},
    {0.6f, 608, 0.0f, 0.0f},
    {0.6333f, 609, 0.0f, 0.0f},
    {0.6667f, 610, 0.0f, 0.0f},
    {0.7f, 611, 0.0f, 0.0f},
    {0.7333f, 612, 0.0f, 0.0f},
    {0.7667f, 613, 0.0f, 0.0f},
    {0.8f, 614, 0.0f, 0.0f},
    {0.8333f, 615, 0.0f, 0.0f},
    {0.8667f, 616, 0.0f, 0.0f},
    {0.9f, 617, 0.0f, 0.0f},
    {0.9333f, 618, 0.0f, 0.0f},
    {0.9667f, 619, 0.0f, 0.0f},
    {1.0f, 620, 0.0f, 0.0f},
    {1.0333f, 621, 0.0f, 0.0f},
    {1.0667f, 622, 0.0f, 0.0f},
    {1.1f, 623, 0.0f, 0.0f},
    {0.0f, 624, 0.0f, 0.0f},
    {0.0417f, 625, 0.0f, 0.0f},
    {0.0833f, 626, 0.0f, 0.0f},
    {0.125f, 627, 0.0f, 0.0f},
    {0.1667f, 628, 0.0f, 0.0f},
    {0.2083f, 629, 0.0f, 0.0f},
    {0.25f, 630, 0.0f, 0.0f},
    {0.2917f, 631, 0.0f, 0.0f},
    {0.0f, 632, 0.0f, 0.0f},
    {0.0417f, 633, 0.0f, 0.0f},
    {0.0833f, 634, 0.0f, 0.0f},
    {0.125f, 635, 0.0f, 0.0f},
    {0.1667f, 636, 0.0f, 0.0f},
    {0.2083f, 637, 0.0f, 0.0f},
    {0.0f, 638, 0.0f, 0.0f},
    {0.0417f, 639, 0.0f, 0.0f},
    {0.0833f, 640, 0.0f, 0.0f},
    {0.125f, 641, 0.0f, 0.0f},
    {0.1667f, 642, 0.0f, 0.0f},
    {0.2083f, 643, 0.0f, 0.0f},
    {0.25f, 644, 0.0f, 0.0f},
    {0.2917f, 645, 0.0f, 0.0f},
    {0.3333f, 646, 0.0f, 0.0f},
    {0.375f, 647, 0.0f, 0.0f},
    {0.0f, 648, -92.0f, 373.0f},
    {0.0833f, 649, -92.0f, 373.0f},
    {0.1667f, 650, -92.0f, 373.0f},
    {0.0f, 651, -92.0f, 373.0f},
    {0.0417f, 652, -92.0f, 373.0f},
    {0.0833f, 653, -92.0f, 373.0f},
    {0.125f, 654, -92.0f, 373.0f},
    {0.1667f, 655, -92.0f, 373.0f},
    {0.2083f, 656, -92.0f, 373.0f},
    {0.0f, 657, -92.0f, 373.0f},
    {0.0417f, 658, -92.0f, 373.0f},
    {0.0f, 659, -82.0f, 11.0f},
    {0.0833f, 660, -82.0f, 11.0f},
    {0.1667f, 661, -82.0f, 11.0f},
    {0.0f, 662, 26.3f, 155.9f},
    {0.0833f, 663, 26.3f, 155.9f},
    {0.1667f, 664, 26.3f, 155.9f},
    {0.0f, 665, 26.3f, 155.9f},
    {0.0417f, 666, 26.3f, 155.9f},
    {0.0833f, 667, 26.3f, 155.9f},
    {0.125f, 668, 26.3f, 155.9f},
    {0.1667f, 669, 26.3f, 155.9f},
    {0.2083f, 670, 26.3f, 155.9f},
    {0.25f, 671, 26.3f, 155.9f},
    {0.2917f, 672, 26.3f, 155.9f},
    {0.3333f, 673, 26.3f, 155.9f},
    {0.375f, 672, 26.3f, 155.9f},
    {0.4167f, 671, 26.3f, 155.9f},
    {0.4583f, 670, 26.3f, 160.6f},
    {0.5f, 674, 26.3f, 155.9f},
    {0.0f, 675, 26.3f, 155.9f},
    {0.0833f, 676, 26.3f, 155.9f},
    {0.1667f, 677, 26.3f, 155.9f},
    {0.0f, 669, 26.3f, 155.9f},
    {0.0417f, 674, 26.3f, 155.9f},
    {0.0833f, 670, 26.3f, 155.9f},
    {0.125f, 678, 26.3f, 155.9f},
    {0.1667f, 679, 26.3f, 155.9f},
    {0.2083f, 666, 26.3f, 155.9f},
    {0.25f, 665, 26.3f, 155.9f},
    {0.0f, 680, -92.0f, 373.0f},
    {0.0417f, 681, -92.0f, 373.0f},
    {0.0833f, 682, -92.0f, 373.0f},
    {0.125f, 683, -92.0f, 373.0f},
    {0.1667f, 684, -92.0f, 373.0f},
    {0.0f, 685, 0.0f, 0.0f},
    {0.0833f, 686, 0.0f, 0.0f},
    {0.1667f, 687, 0.0f, 0.0f},
    {0.0f, 688, 0.0f, 0.0f},
    {0.0833f, 689, 0.0f, 0.0f},
    {0.1667f, 690, 0.0f, 0.0f},
    {0.0f, 691, 0.0f, 0.0f},
    {0.0833f, 692, 0.0f, 0.0f},
    {0.1667f, 693, 0.0f, 0.0f},
    {0.25f, 694, 0.0f, 0.0f},
    {0.3333f, 695, 0.0f, 0.0f},
    {0.4167f, 696, 0.0f, 0.0f},
    {0.5f, 697, 0.0f, 0.0f},
    {0.5833f, 698, 0.0f, 0.0f},
    {0.6667f, 699, 0.0f, 0.0f},
    {0.75f, 700, 0.0f, 0.0f},
    {0.8333f, 701, 0.0f, 0.0f},
    {0.9167f, 702, 0.0f, 0.0f},
    {0.0f, 703, 0.1f, 0.0f},
    {0.0833f, 704, 0.1f, 0.0f},
    {0.1667f, 705, 0.1f, 0.0f},
    {0.25f, 706, 0.1f, 0.0f},
    {0.3333f, 707, 0.1f, 0.0f},
    {0.4167f, 708, 0.1f, 0.0f},
    {0.5f, 709, 0.1f, 0.0f},
    {0.5833f, 710, 0.1f, 0.0f},
    {0.6667f, 711, 0.1f, 0.0f},
    {0.75f, 712, 0.1f, 0.0f},
    {0.8333f, 713, 0.1f, 0.0f},
    {0.9167f, 714, 0.1f, 0.0f},
    {0.0f, 715, 0.0f, 0.0f},
    {0.0833f, 716, 0.0f, 0.0f},
    {0.1667f, 717, 0.0f, 0.0f},
    {0.25f, 718, 0.0f, 0.0f},
    {0.0f, 719, 0.1f, 0.0f},
    {0.0833f, 720, 0.1f, 0.0f},
    {0.1667f, 721, 0.1f, 0.0f},
    {0.25f, 722, 0.1f, 0.0f},
    {0.0f, 723, 0.0f, 0.0f},
    {0.0417f, 724, 0.0f, 0.0f},
    {0.0833f, 725, 0.0f, 0.0f},
    {0.125f, 726, 0.0f, 0.0f},
    {0.1667f, 727, 0.0f, 0.0f},
    {0.2083f, 728, 0.0f, 0.0f},
    {0.25f, 729, 0.0f, 0.0f},
    {0.2917f, 730, 0.0f, 0.0f},
    {0.3333f, 731, 0.0f, 0.0f},
    {0.0f, -1, 0.1f, 0.0f},
    {0.0f, 732, 0.0f, 0.0f},
    {0.0833f, 733, 0.0f, 0.0f},
    {0.1667f, 734, 0.0f, 0.0f},
    {0.0f, 735, -117.0f, 242.0f},
    {0.0f, 736, 63.0f, 242.0f},
    {0.0833f, 737, 63.0f, 242.0f},
    {0.1667f, 738, 63.0f, 242.0f},
    {0.0f, 735, -117.0f, 3.1f},
    {0.0f, 737, 63.0f, 3.1f},
    {0.0833f, 738, 63.0f, 3.1f},
    {0.1667f, 736, 63.0f, 3.1f},
    {0.0f, 735, -117.0f, -252.0f},
    {0.0f, 738, 63.0f, -252.0f},
    {0.0833f, 736, 63.0f, -252.0f},
    {0.1667f, 737, 63.0f, -252.0f},
    {0.0f, 732, 0.0f, 0.0f},
    {0.0833f, 733, 0.0f, 0.0f},
    {0.1667f, 734, 0.0f, 0.0f},
    {0.0f, 739, -117.0f, 242.0f},
    {0.0417f, 740, -117.0f, 242.0f},
    {0.0833f, 741, -117.0f, 242.0f},
    {0.125f, 742, -117.0f, 242.0f},
    {0.1667f, 743, -117.0f, 242.0f},
    {0.2083f, 744, -117.0f, 242.0f},
    {0.0f, 736, 63.0f, 242.0f},
    {0.0833f, 737, 63.0f, 242.0f},
    {0.1667f, 738, 63.0f, 242.0f},
    {0.0f, 735, -117.0f, 3.1f},
    {0.0f, 737, 63.0f, 3.1f},
    {0.0833f, 738, 63.0f, 3.1f},
    {0.1667f, 736, 63.0f, 3.1f},
    {0.0f, 735, -117.0f, -252.0f},
    {0.0f, 738, 63.0f, -252.0f},
    {0.0833f, 736, 63.0f, -252.0f},
    {0.1667f, 737, 63.0f, -252.0f},
    {0.0f, 732, 0.0f, 0.0f},
    {0.0833f, 733, 0.0f, 0.0f},
    {0.1667f, 734, 0.0f, 0.0f},
    {0.0f, 735, -117.0f, 242.0f},
    {0.0f, 736, 63.0f, 242.0f},
    {0.0833f, 737, 63.0f, 242.0f},
    {0.1667f, 738, 63.0f, 242.0f},
    {0.0f, 735, -117.0f, 3.1f},
    {0.0f, 737, 63.0f, 3.1f},
    {0.0833f, 738, 63.0f, 3.1f},
    {0.1667f, 736, 63.0f, 3.1f},
    {0.0f, 739, -117.0f, -252.0f},
    {0.0417f, 740, -117.0f, -252.0f},
    {0.0833f, 741, -117.0f, -252.0f},
    {0.125f, 742, -117.0f, -252.0f},
    {0.1667f, 743, -117.0f, -252.0f},
    {0.2083f, 744, -117.0f, -252.0f},
    {0.0f, 738, 63.0f, -252.0f},
    {0.0833f, 736, 63.0f, -252.0f},
    {0.1667f, 737, 63.0f, -252.0f},
    {0.0f, 732, 0.0f, 0.0f},
    {0.0833f, 733, 0.0f, 0.0f},
    {0.1667f, 734, 0.0f, 0.0f},
    {0.0f, 735, -117.0f, 242.0f},
    {0.0f, 736, 63.0f, 242.0f},
    {0.0833f, 737, 63.0f, 242.0f},
    {0.1667f, 738, 63.0f, 242.0f},
    {0.0f, 739, -117.0f, 3.1f},
    {0.0417f, 740, -117.0f, 3.1f},
    {0.0833f, 741, -117.0f, 3.1f},
    {0.125f, 742, -117.0f, 3.1f},
    {0.1667f, 743, -117.0f, 3.1f},
    {0.2083f, 744, -117.0f, 3.1f},
    {0.0f, 737, 63.0f, 3.1f},
    {0.0833f, 738, 63.0f, 3.1f},
    {0.1667f, 736, 63.0f, 3.1f},
    {0.0f, 735, -117.0f, -252.0f},
    {0.0f, 738, 63.0f, -252.0f},
    {0.0833f, 736, 63.0f, -252.0f},
    {0.1667f, 737, 63.0f, -252.0f},
    {0.0f, 732, 0.0f, 0.0f},
    {0.0833f, 733, 0.0f, 0.0f},
    {0.1667f, 734, 0.0f, 0.0f},
    {0.0f, 735, -117.0f, 242.0f},
    {0.0417f, 745, -117.0f, 242.0f},
    {0.0833f, 746, -117.0f, 242.0f},
    {0.125f, 747, -117.0f, 242.0f},
    {0.1667f, 748, -117.0f, 242.0f},
    {0.2083f, 749, -117.0f, 242.0f},
    {0.25f, 750, -117.0f, 242.0f},
    {0.0f, 736, 63.0f, 242.0f},
    {0.0833f, 737, 63.0f, 242.0f},
    {0.1667f, 738, 63.0f, 242.0f},
    {0.0f, 735, -117.0f, 3.1f},
    {0.0417f, 745, -117.0f, 3.1f},
    {0.0833f, 746, -117.0f, 3.1f},
    {0.125f, 747, -117.0f, 3.1f},
    {0.1667f, 748, -117.0f, 3.1f},
    {0.2083f, 749, -117.0f, 3.1f},
    {0.25f, 750, -117.0f, 3.1f},
    {0.0f, 737, 63.0f, 3.1f},
    {0.0833f, 738, 63.0f, 3.1f},
    {0.1667f, 736, 63.0f, 3.1f},
    {0.0f, 735, -117.0f, -252.0f},
    {0.0417f, 745, -117.0f, -252.0f},
    {0.0833f, 746, -117.0f, -252.0f},
    {0.125f, 747, -117.0f, -252.0f},
    {0.1667f, 748, -117.0f, -252.0f},
    {0.2083f, 749, -117.0f, -252.0f},
    {0.25f, 750, -117.0f, -252.0f},
    {0.0f, 738, 63.0f, -252.0f},
    {0.0833f, 736, 63.0f, -252.0f},
    {0.1667f, 737, 63.0f, -252.0f},
    {0.0f, 734, 0.0f, 0.0f},
    {0.0f, 750, -117.0f, 242.0f},
    {0.0f, 738, 63.0f, 242.0f},
    {0.0f, 750, -117.0f, 3.1f},
    {0.0f, 736, 63.0f, 3.1f},
    {0.0f, 750, -117.0f, -252.0f},
    {0.0f, 737, 63.0f, -252.0f},
    {0.0f, 751, 0.0f, 0.0f},
    {0.0417f, 752, 0.0f, 0.0f},
    {0.0833f, 753, 0.0f, 0.0f},
    {0.125f, 754, 0.0f, 0.0f},
    {0.1667f, 755, 0.0f, 0.0f},
    {0.2083f, 756, 0.0f, 0.0f},
    {0.25f, 757, 0.0f, 0.0f},
    {0.2917f, 758, 0.0f, 0.0f},
    {0.3333f, 759, 0.0f, 0.0f},
    {0.375f, 760, 0.0f, 0.0f},
    {0.4167f, 761, 0.0f, 0.0f},
    {0.4583f, 762, 0.0f, 0.0f},
    {0.5f, 763, 0.0f, 0.0f},
    {0.5417f, 764, 0.0f, 0.0f},
    {0.5833f, 765, 0.0f, 0.0f},
    {0.625f, 766, 0.0f, 0.0f},
    {0.0f, 767, 0.0f, 0.0f},
    {0.0417f, 768, 0.0f, 0.0f},
    {0.0833f, 769, 0.0f, 0.0f},
    {0.125f, 770, 0.0f, 0.0f},
    {0.1667f, 771, 0.0f, 0.0f},
    {0.2083f, 772, 0.0f, 0.0f},
    {0.25f, 773, 0.0f, 0.0f},
    {0.2917f, 774, 0.0f, 0.0f},
    {0.3333f, 775, 0.0f, 0.0f},
    {0.375f, 776, 0.0f, 0.0f},
    {0.4167f, 777, 0.0f, 0.0f},
    {0.4583f, 778, 0.0f, 0.0f},
    {0.5f, 779, 0.0f, 0.0f},
    {0.5417f, 780, 0.0f, 0.0f},
    {0.5833f, 781, 0.0f, 0.0f},
    {0.625f, 782, 0.0f, 0.0f},
    {0.0f, 783, 0.0f, 0.0f},
    {0.0417f, 784, 0.0f, 0.0f},
    {0.0833f, 785, 0.0f, 0.0f},
    {0.125f, 786, 0.0f, 0.0f},
    {0.1667f, 787, 0.0f, 0.0f},
    {0.2083f, 788, 0.0f, 0.0f},
    {0.25f, 789, 0.0f, 0.0f},
    {0.2917f, 790, 0.0f, 0.0f},
    {0.3333f, 791, 0.0f, 0.0f},
    {0.375f, 792, 0.0f, 0.0f},
    {0.4167f, 793, 0.0f, 0.0f},
    {0.4583f, 794, 0.0f, 0.0f},
    {0.5f, 795, 0.0f, 0.0f},
    {0.5417f, 796, 0.0f, 0.0f},
    {0.5833f, 797, 0.0f, 0.0f},
    {0.625f, 798, 0.0f, 0.0f},
    {0.0f, 799, 0.0f, 0.0f},
    {0.0417f, 800, 0.0f, 0.0f},
    {0.0833f, 801, 0.0f, 0.0f},
    {0.125f, 802, 0.0f, 0.0f},
    {0.1667f, 803, 0.0f, 0.0f},
    {0.2083f, 804, 0.0f, 0.0f},
    {0.25f, 805, 0.0f, 0.0f},
    {0.2917f, 806, 0.0f, 0.0f},
    {0.3333f, 807, 0.0f, 0.0f},
    {0.375f, 808, 0.0f, 0.0f},
    {0.4167f, 809, 0.0f, 0.0f},
    {0.4583f, 810, 0.0f, 0.0f},
    {0.5f, 811, 0.0f, 0.0f},
    {0.5417f, 812, 0.0f, 0.0f},
    {0.5833f, 813, 0.0f, 0.0f},
    {0.625f, 814, 0.0f, 0.0f},
    {0.0f, 815, 0.0f, 0.0f},
    {0.0417f, 816, 0.0f, 0.0f},
    {0.0833f, 817, 0.0f, 0.0f},
    {0.125f, 818, 0.0f, 0.0f},
    {0.1667f, 819, 0.0f, 0.0f},
    {0.2083f, 820, 0.0f, 0.0f},
    {0.25f, 821, 0.0f, 0.0f},
    {0.2917f, 822, 0.0f, 0.0f},
    {0.3333f, 823, 0.0f, 0.0f},
    {0.375f, 824, 0.0f, 0.0f},
    {0.4167f, 825, 0.0f, 0.0f},
    {0.4583f, 826, 0.0f, 0.0f},
    {0.5f, 827, 0.0f, 0.0f},
    {0.5417f, 828, 0.0f, 0.0f},
    {0.5833f, 829, 0.0f, 0.0f},
    {0.625f, 830, 0.0f, 0.0f},
    {0.0f, 831, 0.0f, 0.0f},
    {0.0417f, 832, 0.0f, 0.0f},
    {0.0833f, 833, 0.0f, 0.0f},
    {0.125f, 834, 0.0f, 0.0f},
    {0.1667f, 835, 0.0f, 0.0f},
    {0.2083f, 836, 0.0f, 0.0f},
    {0.25f, 837, 0.0f, 0.0f},
    {0.2917f, 838, 0.0f, 0.0f},
    {0.3333f, 839, 0.0f, 0.0f},
    {0.375f, 840, 0.0f, 0.0f},
    {0.4167f, 841, 0.0f, 0.0f},
    {0.4583f, 842, 0.0f, 0.0f},
    {0.5f, 843, 0.0f, 0.0f},
    {0.5417f, 844, 0.0f, 0.0f},
    {0.5833f, 845, 0.0f, 0.0f},
    {0.625f, 846, 0.0f, 0.0f},
    {0.0f, 847, 72.6f, 0.0f},
    {0.0833f, 848, 72.6f, 0.0f},
    {0.1667f, 849, 72.6f, 0.0f},
    {0.0f, 850, 0.0f, 0.0f},
    {0.0417f, 851, 0.0f, 0.0f},
    {0.0833f, 852, 0.0f, 0.0f},
    {0.125f, 853, 0.0f, 0.0f},
    {0.1667f, 854, 0.0f, 0.0f},
    {0.2083f, 855, 0.0f, 0.0f},
    {0.25f, 856, 0.0f, 0.0f},
    {0.2917f, 857, 0.0f, 0.0f},
    {0.3333f, 858, 0.0f, 0.0f},
    {0.375f, 859, 0.0f, 0.0f},
    {0.4167f, 860, 0.0f, 0.0f},
    {0.4583f, 859, 0.0f, 0.0f},
    {0.5f, 858, 0.0f, 0.0f},
    {0.5417f, 857, 0.0f, 0.0f},
    {0.5833f, 856, 0.0f, 0.0f},
    {0.625f, 855, 0.0f, 0.0f},
    {0.6667f, 854, 0.0f, 0.0f},
    {0.7083f, 853, 0.0f, 0.0f},
    {0.75f, 852, 0.0f, 0.0f},
    {0.7917f, 851, 0.0f, 0.0f},
    {0.8333f, 850, 0.0f, 0.0f},
    {0.0f, 861, 0.0f, 0.0f},
    {0.0417f, 862, 0.0f, 0.0f},
    {0.0833f, 863, 0.0f, 0.0f},
    {0.125f, 864, 0.0f, 0.0f},
    {0.1667f, 865, 0.0f, 0.0f},
    {0.2083f, 866, 0.0f, 0.0f},
    {0.25f, 867, 0.0f, 0.0f},
    {0.2917f, 868, 0.0f, 0.0f},
    {0.3333f, 869, 0.0f, 0.0f},
    {0.375f, 870, 0.0f, 0.0f},
    {0.4167f, 871, 0.0f, 0.0f},
    {0.4583f, 872, 0.0f, 0.0f},
    {0.5f, 873, 0.0f, 0.0f},
    {0.5417f, 874, 0.0f, 0.0f},
    {0.5833f, 875, 0.0f, 0.0f},
    {0.625f, 876, 0.0f, 0.0f},
    {0.6667f, 877, 0.0f, 0.0f},
    {0.7083f, 878, 0.0f, 0.0f},
    {0.75f, 879, 0.0f, 0.0f},
    {0.7917f, 880, 0.0f, 0.0f},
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
    {0.5417f, 894, 0.0f, 0.0f},
    {0.5833f, 895, 0.0f, 0.0f},
    {0.625f, 896, 0.0f, 0.0f},
    {0.6667f, 897, 0.0f, 0.0f},
    {0.7083f, 898, 0.0f, 0.0f},
    {0.75f, 899, 0.0f, 0.0f},
    {0.7917f, 900, 0.0f, 0.0f},
    {0.0f, 850, 0.0f, 0.0f},
    {0.0417f, 851, 0.0f, 0.0f},
    {0.0833f, 852, 0.0f, 0.0f},
    {0.125f, 853, 0.0f, 0.0f},
    {0.1667f, 854, 0.0f, 0.0f},
    {0.2083f, 855, 0.0f, 0.0f},
    {0.25f, 901, 0.0f, 0.0f},
    {0.2917f, 902, 0.0f, 0.0f},
    {0.3333f, 903, 0.0f, 0.0f},
    {0.375f, 904, 0.0f, 0.0f},
    {0.4167f, 905, 0.0f, 0.0f},
    {0.5417f, 906, 0.0f, 0.0f},
    {0.5833f, 907, 0.0f, 0.0f},
    {0.625f, 908, 0.0f, 0.0f},
    {0.6667f, 909, 0.0f, 0.0f},
    {0.7083f, 910, 0.0f, 0.0f},
    {0.75f, 911, 0.0f, 0.0f},
    {0.7917f, 912, 0.0f, 0.0f},
    {0.8333f, 913, 0.0f, 0.0f},
    {0.875f, 854, 0.0f, 0.0f},
    {0.9167f, 853, 0.0f, 0.0f},
    {0.9583f, 852, 0.0f, 0.0f},
    {1.0f, 851, 0.0f, 0.0f},
    {1.0417f, 850, 0.0f, 0.0f},
    {0.0f, 861, 0.0f, 0.0f},
    {0.0417f, 862, 0.0f, 0.0f},
    {0.0833f, 863, 0.0f, 0.0f},
    {0.125f, 864, 0.0f, 0.0f},
    {0.1667f, 865, 0.0f, 0.0f},
    {0.2083f, 866, 0.0f, 0.0f},
    {0.25f, -1, 0.0f, 0.0f},
    {0.875f, 865, 0.0f, 0.0f},
    {0.9167f, 864, 0.0f, 0.0f},
    {0.9583f, 863, 0.0f, 0.0f},
    {1.0f, 862, 0.0f, 0.0f},
    {1.0417f, 861, 0.0f, 0.0f},
    {0.0f, 881, 0.0f, 0.0f},
    {0.0417f, 882, 0.0f, 0.0f},
    {0.0833f, 883, 0.0f, 0.0f},
    {0.125f, 884, 0.0f, 0.0f},
    {0.1667f, 885, 0.0f, 0.0f},
    {0.2083f, 886, 0.0f, 0.0f},
    {0.25f, -1, 0.0f, 0.0f},
    {0.875f, 885, 0.0f, 0.0f},
    {0.9167f, 884, 0.0f, 0.0f},
    {0.9583f, 883, 0.0f, 0.0f},
    {1.0f, 882, 0.0f, 0.0f},
    {1.0417f, 881, 0.0f, 0.0f},
    {0.0f, 914, 0.0f, 0.0f},
    {0.0417f, 915, 0.0f, 0.0f},
    {0.0833f, 916, 0.0f, 0.0f},
    {0.125f, 917, 0.0f, 0.0f},
    {0.1667f, 916, 0.0f, 0.0f},
    {0.2083f, 915, 0.0f, 0.0f},
    {0.0f, 918, 0.0f, 0.0f},
    {0.0417f, 919, 0.0f, 0.0f},
    {0.0833f, 920, 0.0f, 0.0f},
    {0.125f, 921, 0.0f, 0.0f},
    {0.1667f, 922, 0.0f, 0.0f},
    {0.2083f, 923, 0.0f, 0.0f},
    {0.25f, 924, 0.0f, 0.0f},
    {0.2917f, 925, 0.0f, 0.0f},
    {0.3333f, 926, 0.0f, 0.0f},
    {0.375f, 927, 0.0f, 0.0f},
    {0.4167f, 928, 0.0f, 0.0f},
    {0.4583f, 929, 0.0f, 0.0f},
    {0.5f, 930, 0.0f, 0.0f},
    {0.5417f, 931, 0.0f, 0.0f},
    {0.5833f, 932, 0.0f, 0.0f},
    {0.625f, 933, 0.0f, 0.0f},
    {0.6667f, 934, 0.0f, 0.0f},
    {0.7083f, 935, 0.0f, 0.0f},
    {0.75f, 936, 0.0f, 0.0f},
    {0.7917f, 937, 0.0f, 0.0f},
    {0.8333f, 938, 0.0f, 0.0f},
    {0.875f, 939, 0.0f, 0.0f},
    {0.9167f, 940, 0.0f, 0.0f},
    {0.9583f, 941, 0.0f, 0.0f},
    {1.0f, 942, 0.0f, 0.0f},
    {1.0417f, 943, 0.0f, 0.0f},
    {1.0833f, 944, 0.0f, 0.0f},
    {1.125f, 945, 0.0f, 0.0f},
    {1.1667f, 946, 0.0f, 0.0f},
    {1.2083f, 947, 0.0f, 0.0f},
    {1.25f, 948, 0.0f, 0.0f},
    {1.2917f, 949, 0.0f, 0.0f},
    {0.0f, 950, 0.0f, 0.0f},
    {0.0417f, 951, 0.0f, 0.0f},
    {0.0833f, 952, 0.0f, 0.0f},
    {0.125f, 953, 0.0f, 0.0f},
    {0.1667f, 954, 0.0f, 0.0f},
    {0.2083f, 955, 0.0f, 0.0f},
    {0.25f, 956, 0.0f, 0.0f},
    {0.2917f, 957, 0.0f, 0.0f},
    {0.3333f, -1, 0.0f, 0.0f},
    {0.0f, 958, 0.0f, 0.0f},
    {0.0417f, 959, 0.0f, 0.0f},
    {0.0833f, 960, 0.0f, 0.0f},
    {0.125f, 961, 0.0f, 0.0f},
    {0.1667f, 962, 0.0f, 0.0f},
    {0.0f, 963, 0.0f, 0.0f},
    {0.0417f, 964, 0.0f, 0.0f},
    {0.0833f, 965, 0.0f, 0.0f},
    {0.125f, 966, 0.0f, 0.0f},
    {0.1667f, 967, 0.0f, 0.0f},
    {0.2083f, 968, 0.0f, 0.0f},
    {0.25f, 969, 0.0f, 0.0f},
    {0.2917f, 970, 0.0f, 0.0f},
    {0.3333f, 971, 0.0f, 0.0f},
    {0.375f, 972, 0.0f, 0.0f},
    {0.4167f, 973, 0.0f, 0.0f},
    {0.0f, 974, 0.0f, -316.0f},
    {0.0417f, 975, 0.0f, -316.0f},
    {0.0833f, 976, 0.0f, -316.0f},
    {0.125f, 977, 0.0f, -316.0f},
    {0.1667f, 978, 0.0f, -316.0f},
    {0.2083f, 979, 0.0f, -316.0f},
    {0.25f, 980, 0.0f, -316.0f},
    {0.2917f, 981, 0.0f, -316.0f},
    {0.3333f, 982, 0.0f, -316.0f},
    {0.375f, 983, 0.0f, -316.0f},
    {0.4167f, 984, 0.0f, -316.0f},
    {0.4583f, 985, 0.0f, -316.0f},
    {0.5f, 986, 0.0f, -316.0f},
    {0.5417f, 987, 0.0f, -316.0f},
    {0.5833f, 988, 0.0f, -316.0f},
    {0.625f, 989, 0.0f, -316.0f},
    {0.6667f, 990, 0.0f, -316.0f},
    {0.7083f, 991, 0.0f, -316.0f},
    {0.75f, 992, 0.0f, -316.0f},
    {0.7917f, 993, 0.0f, -316.0f},
    {0.8333f, 994, 0.0f, -316.0f},
    {0.875f, 995, 0.0f, -316.0f},
    {0.9167f, 996, 0.0f, -316.0f},
    {0.9583f, 997, 0.0f, -316.0f},
    {0.0f, 998, 0.0f, 0.0f},
    {0.0417f, 999, 0.0f, 0.0f},
    {0.0833f, 1000, 0.0f, 0.0f},
    {0.125f, 1001, 0.0f, 0.0f},
    {0.1667f, 1002, 0.0f, 0.0f},
    {0.4583f, 1003, 0.0f, 0.0f},
    {0.9167f, 1004, 0.0f, 0.0f},
    {1.375f, 1005, 0.0f, 0.0f},
    {1.875f, 1006, 0.0f, 0.0f},
    {1.9167f, 1007, 0.0f, 0.0f},
    {1.9583f, 1008, 0.0f, 0.0f},
    {2.0f, 1009, 0.0f, 0.0f},
    {2.0417f, 1010, 0.0f, 0.0f},
    {2.0833f, 1011, 0.0f, 0.0f},
    {2.125f, 1012, 0.0f, 0.0f},
    {2.1667f, 1013, 0.0f, 0.0f},
    {2.2083f, 1014, 0.0f, 0.0f},
    {2.25f, 1015, 0.0f, 0.0f},
    {2.2917f, 1016, 0.0f, 0.0f},
    {2.3333f, -1, 0.0f, 0.0f},
    {0.0f, -1, 125.0f, 269.0f},
    {0.4583f, 1017, 125.0f, 269.0f},
    {0.5f, 1018, 125.0f, 269.0f},
    {0.5417f, 1019, 125.0f, 269.0f},
    {0.5833f, 1020, 125.0f, 269.0f},
    {0.625f, 1021, 125.0f, 269.0f},
    {0.6667f, 1022, 125.0f, 269.0f},
    {0.7083f, 1023, 125.0f, 269.0f},
    {0.75f, 1024, 125.0f, 269.0f},
    {0.7917f, -1, 125.0f, 269.0f},
    {0.9167f, 1025, -174.0f, -111.0f},
    {0.9583f, 1026, -174.0f, -111.0f},
    {1.0f, 1027, -174.0f, -111.0f},
    {1.0417f, 1028, -174.0f, -111.0f},
    {1.0833f, 1029, -174.0f, -111.0f},
    {1.125f, 1030, -174.0f, -111.0f},
    {1.1667f, 1031, -174.0f, -111.0f},
    {1.2083f, 1032, -174.0f, -111.0f},
    {1.25f, 1033, -174.0f, -111.0f},
    {1.2917f, 1034, -174.0f, -111.0f},
    {1.3333f, -1, -174.0f, -111.0f},
    {1.375f, 1035, 141.0f, -59.0f},
    {1.4167f, 1036, 141.0f, -59.0f},
    {1.4583f, 1037, 141.0f, -59.0f},
    {1.5f, 1038, 141.0f, -59.0f},
    {1.5417f, 1039, 141.0f, -59.0f},
    {1.5833f, 1040, 141.0f, -59.0f},
    {1.625f, 1041, 141.0f, -59.0f},
    {1.6667f, 1042, 141.0f, -59.0f},
    {1.7083f, -1, 141.0f, -59.0f},
    {0.0f, 1043, 0.0f, 0.0f},
    {0.0417f, 1044, 0.0f, 0.0f},
    {0.0833f, 1045, 0.0f, 0.0f},
    {0.125f, 1046, 0.0f, 0.0f},
    {0.1667f, 1047, 0.0f, 0.0f},
    {0.2083f, 1048, 0.0f, 0.0f},
    {0.25f, 1049, 0.0f, 0.0f},
    {0.2917f, 1050, 0.0f, 0.0f},
    {0.3333f, 1051, 0.0f, 0.0f},
    {0.375f, 1052, 0.0f, 0.0f},
    {0.4167f, 1053, 0.0f, 0.0f},
    {0.4583f, 1054, 0.0f, 0.0f},
    {0.5f, 1055, 0.0f, 0.0f},
    {0.5417f, 1056, 0.0f, 0.0f},
    {0.5833f, 1057, 0.0f, 0.0f},
    {0.625f, 1058, 0.0f, 0.0f},
    {0.6667f, 1059, 0.0f, 0.0f},
    {0.7083f, 1060, 0.0f, 0.0f},
    {0.75f, 1061, 0.0f, 0.0f},
    {0.7917f, 1062, 0.0f, 0.0f},
    {0.8333f, 1063, 0.0f, 0.0f},
    {0.875f, 1064, 0.0f, 0.0f},
    {0.9167f, 1065, 0.0f, 0.0f},
    {0.9583f, 1066, 0.0f, 0.0f},
    {0.0f, -1, 0.0f, 0.0f},
    {0.25f, 1067, 0.0f, 0.0f},
    {0.2917f, 1068, 0.0f, 0.0f},
    {0.3333f, 1069, 0.0f, 0.0f},
    {0.375f, -1, 0.0f, 0.0f},
    {0.75f, 1070, 0.0f, 0.0f},
    {0.7917f, 1071, 0.0f, 0.0f},
    {0.8333f, 1072, 0.0f, 0.0f},
    {0.875f, -1, 0.0f, 0.0f},
    {0.0f, -1, 0.0f, 0.0f},
    {0.25f, 1073, 0.0f, 0.0f},
    {0.2917f, 1074, 0.0f, 0.0f},
    {0.3333f, 1075, 0.0f, 0.0f},
    {0.375f, -1, 0.0f, 0.0f},
    {0.75f, 1076, 0.0f, 0.0f},
    {0.7917f, 1077, 0.0f, 0.0f},
    {0.8333f, 1078, 0.0f, 0.0f},
    {0.875f, -1, 0.0f, 0.0f},
    {0.0f, 1079, 0.0f, 0.0f},
    {0.0417f, 1080, 0.0f, 0.0f},
    {0.0833f, 1081, 0.0f, 0.0f},
    {0.125f, 1082, 0.0f, 0.0f},
    {0.1667f, 1083, 0.0f, 0.0f},
    {0.2083f, 1084, 0.0f, 0.0f},
    {0.25f, 1085, 0.0f, 0.0f},
    {0.2917f, 1086, 0.0f, 0.0f},
    {0.3333f, 1087, 0.0f, 0.0f},
    {0.375f, 1088, 0.0f, 0.0f},
    {0.4167f, 1089, 0.0f, 0.0f},
    {0.4583f, 1090, 0.0f, 0.0f},
    {0.5f, 1091, 0.0f, 0.0f},
    {0.5417f, 1092, 0.0f, 0.0f},
    {0.5833f, 1093, 0.0f, 0.0f},
    {0.625f, 1094, 0.0f, 0.0f},
    {0.0f, 1095, 0.0f, 0.0f},
    {0.0417f, 1096, 0.0f, 0.0f},
    {0.0833f, 1097, 0.0f, 0.0f},
    {0.125f, 1098, 0.0f, 0.0f},
    {0.1667f, 1099, 0.0f, 0.0f},
    {0.2083f, 1100, 0.0f, 0.0f},
    {0.25f, 1101, 0.0f, 0.0f},
    {0.2917f, 1102, 0.0f, 0.0f},
    {0.3333f, 1103, 0.0f, 0.0f},
    {0.375f, 1104, 0.0f, 0.0f},
    {0.4167f, 1105, 0.0f, 0.0f},
    {0.4583f, 1106, 0.0f, 0.0f},
    {0.5f, 1107, 0.0f, 0.0f},
    {0.5417f, 1108, 0.0f, 0.0f},
    {0.5833f, 1109, 0.0f, 0.0f},
    {0.625f, 1110, 0.0f, 0.0f},
    {0.0f, 1111, 0.0f, 0.0f},
    {0.0417f, 1112, 0.0f, 0.0f},
    {0.0833f, 1113, 0.0f, 0.0f},
    {0.125f, 1114, 0.0f, 0.0f},
    {0.1667f, 1115, 0.0f, 0.0f},
    {0.2083f, 1116, 0.0f, 0.0f},
    {0.25f, 1117, 0.0f, 0.0f},
    {0.2917f, 1118, 0.0f, 0.0f},
    {0.3333f, 1119, 0.0f, 0.0f},
    {0.375f, 1120, 0.0f, 0.0f},
    {0.4167f, 1121, 0.0f, 0.0f},
    {0.4583f, 1122, 0.0f, 0.0f},
    {0.5f, 1123, 0.0f, 0.0f},
    {0.5417f, 1124, 0.0f, 0.0f},
    {0.5833f, 1125, 0.0f, 0.0f},
    {0.625f, 1126, 0.0f, 0.0f},
    {0.0f, 1127, 99.8f, -4.7f},
    {0.0833f, 1128, 99.8f, -4.7f},
    {0.1667f, 1129, 99.8f, -4.7f},
    {0.25f, 1130, 99.8f, -4.7f},
    {0.3333f, 1131, 99.8f, -4.7f},
    {0.4167f, 1132, 181.1f, -5.4f},
    {0.0f, 1133, 60.4f, -2.3f},
    {0.0833f, 1134, 60.4f, -2.3f},
    {0.1667f, 1135, 60.4f, -2.3f},
    {0.25f, 1136, 60.4f, -2.3f},
    {0.3333f, 1137, 60.4f, -2.3f},
    {0.4167f, 1138, 148.6f, -0.8f},
    {0.0f, 1139, 45.6f, -4.7f},
    {0.0833f, 1140, 45.6f, -4.7f},
    {0.1667f, 1141, 45.6f, -4.7f},
    {0.25f, 1142, 45.6f, -4.7f},
    {0.3333f, 1143, 45.6f, -4.7f},
    {0.4167f, 1144, 45.6f, -4.7f},
    {0.5f, 1145, 116.8f, -4.7f},
    {0.0f, 680, 0.0f, 0.0f},
    {0.0833f, 681, 0.0f, 0.0f},
    {0.1667f, 682, 0.0f, 0.0f},
    {0.25f, 683, 0.0f, 0.0f},
    {0.3333f, 684, 0.0f, 0.0f},
    {0.4167f, -1, 0.0f, 0.0f},
    {0.0f, 1146, 0.0f, 0.0f},
    {0.0417f, 1147, 0.0f, 0.0f},
    {0.0833f, 1148, 0.0f, 0.0f},
    {0.125f, 1149, 0.0f, 0.0f},
    {0.1667f, 1150, 0.0f, 0.0f},
    {0.2083f, 1151, 0.0f, 0.0f},
    {0.25f, 1152, 0.0f, 0.0f},
    {0.2917f, 1153, 0.0f, 0.0f},
    {0.3333f, 1154, 0.0f, 0.0f},
    {0.375f, 1155, 0.0f, 0.0f},
    {0.4167f, 1156, 0.0f, 0.0f},
    {0.4583f, 1157, 0.0f, 0.0f},
    {0.5f, 1158, 0.0f, 0.0f},
    {0.5417f, 1159, 0.0f, 0.0f},
    {0.5833f, 1160, 0.0f, 0.0f},
    {0.625f, 1161, 0.0f, 0.0f},
    {0.0f, 1162, 0.0f, 0.0f},
    {0.0417f, 1163, 0.0f, 0.0f},
    {0.0833f, 1164, 0.0f, 0.0f},
    {0.125f, 1165, 0.0f, 0.0f},
    {0.1667f, 1166, 0.0f, 0.0f},
    {0.2083f, 1167, 0.0f, 0.0f},
    {0.25f, 1168, 0.0f, 0.0f},
    {0.2917f, 1169, 0.0f, 0.0f},
    {0.3333f, 1170, 0.0f, 0.0f},
    {0.375f, 1171, 0.0f, 0.0f},
    {0.4167f, 1172, 0.0f, 0.0f},
    {0.4583f, 1173, 0.0f, 0.0f},
    {0.5f, 1174, 0.0f, 0.0f},
    {0.5417f, 1175, 0.0f, 0.0f},
    {0.5833f, 1176, 0.0f, 0.0f},
    {0.625f, 1177, 0.0f, 0.0f},
    {0.6667f, 1178, 0.0f, 0.0f},
    {0.0f, 1178, 0.0f, 0.0f},
    {0.0417f, 1177, 0.0f, 0.0f},
    {0.0833f, 1176, 0.0f, 0.0f},
    {0.125f, 1175, 0.0f, 0.0f},
    {0.1667f, 1174, 0.0f, 0.0f},
    {0.2083f, 1173, 0.0f, 0.0f},
    {0.25f, 1172, 0.0f, 0.0f},
    {0.2917f, 1171, 0.0f, 0.0f},
    {0.3333f, 1170, 0.0f, 0.0f},
    {0.375f, 1169, 0.0f, 0.0f},
    {0.4167f, 1168, 0.0f, 0.0f},
    {0.4583f, 1167, 0.0f, 0.0f},
    {0.5f, 1166, 0.0f, 0.0f},
    {0.5417f, 1165, 0.0f, 0.0f},
    {0.5833f, 1164, 0.0f, 0.0f},
    {0.625f, 1163, 0.0f, 0.0f},
    {0.6667f, 1162, 0.0f, 0.0f},
    {0.0f, 1179, 0.0f, 0.0f},
    {0.0417f, 1180, 0.0f, 0.0f},
    {0.0833f, 1181, 0.0f, 0.0f},
    {0.125f, 1182, 0.0f, 0.0f},
    {0.1667f, 1183, 0.0f, 0.0f},
    {0.2083f, 1184, 0.0f, 0.0f},
    {0.25f, 1185, 0.0f, 0.0f},
    {0.2917f, 1186, 0.0f, 0.0f},
    {0.3333f, 1187, 0.0f, 0.0f},
    {0.375f, 1188, 0.0f, 0.0f},
    {0.4167f, 1189, 0.0f, 0.0f},
    {0.4583f, 1190, 0.0f, 0.0f},
    {0.5f, 1191, 0.0f, 0.0f},
    {0.5417f, 1192, 0.0f, 0.0f},
    {0.5833f, 1193, 0.0f, 0.0f},
    {0.625f, 1194, 0.0f, 0.0f},
    {0.6667f, 1195, 0.0f, 0.0f},
    {0.7083f, -1, 0.0f, 0.0f},
    {0.0f, 1196, 0.0f, 0.0f},
    {0.0417f, 1197, 0.0f, 0.0f},
    {0.0833f, 1198, 0.0f, 0.0f},
    {0.125f, 1199, 0.0f, 0.0f},
    {0.1667f, 1200, 0.0f, 0.0f},
    {0.2083f, 1201, 0.0f, 0.0f},
    {0.25f, 1202, 0.0f, 0.0f},
    {0.2917f, 1203, 0.0f, 0.0f},
    {0.3333f, 1204, 0.0f, 0.0f},
    {0.375f, 1205, 0.0f, 0.0f},
    {0.4167f, 1206, 0.0f, 0.0f},
    {0.4583f, 1207, 0.0f, 0.0f},
    {0.5f, 1208, 0.0f, 0.0f},
    {0.5417f, 1209, 0.0f, 0.0f},
    {0.5833f, 1210, 0.0f, 0.0f},
    {0.625f, 1211, 0.0f, 0.0f},
    {0.6667f, 1212, 0.0f, 0.0f},
    {0.7083f, 1213, 0.0f, 0.0f},
    {0.75f, 1214, 0.0f, 0.0f},
    {0.7917f, 1215, 0.0f, 0.0f},
    {0.0f, 1216, 0.0f, 0.0f},
    {0.0417f, 1217, 0.0f, 0.0f},
    {0.0833f, 1218, 0.0f, 0.0f},
    {0.125f, 1219, 0.0f, 0.0f},
    {0.1667f, 1220, 0.0f, 0.0f},
    {0.2083f, 1221, 0.0f, 0.0f},
    {0.25f, 1222, 0.0f, 0.0f},
    {0.2917f, 1223, 0.0f, 0.0f},
    {0.3333f, 1224, 0.0f, 0.0f},
    {0.375f, 1225, 0.0f, 0.0f},
    {0.4167f, 1226, 0.0f, 0.0f},
    {0.4583f, 1227, 0.0f, 0.0f},
    {0.5f, 1228, 0.0f, 0.0f},
    {0.5417f, 1229, 0.0f, 0.0f},
    {0.5833f, 1230, 0.0f, 0.0f},
    {0.625f, 1231, 0.0f, 0.0f},
    {0.6667f, 1232, 0.0f, 0.0f},
    {0.7083f, 1233, 0.0f, 0.0f},
    {0.75f, 1234, 0.0f, 0.0f},
    {0.0f, 1235, 0.0f, 0.0f},
    {0.0417f, 1236, 0.0f, 0.0f},
    {0.0833f, 1237, 0.0f, 0.0f},
    {0.125f, 1238, 0.0f, 0.0f},
    {0.1667f, 1239, 0.0f, 0.0f},
    {0.2083f, 1240, 0.0f, 0.0f},
    {0.25f, 1241, 0.0f, 0.0f},
    {0.2917f, 1242, 0.0f, 0.0f},
    {0.3333f, 1243, 0.0f, 0.0f},
    {0.375f, 1244, 0.0f, 0.0f},
    {0.4167f, 1245, 0.0f, 0.0f},
    {0.0f, 1246, 0.0f, 0.0f},
    {0.0417f, 1247, 0.0f, 0.0f},
    {0.0833f, 1248, 0.0f, 0.0f},
    {0.125f, 1249, 0.0f, 0.0f},
    {0.1667f, 1250, 0.0f, 0.0f},
    {0.2083f, 1251, 0.0f, 0.0f},
    {0.25f, 1252, 0.0f, 0.0f},
    {0.2917f, 1253, 0.0f, 0.0f},
    {0.3333f, 1254, 0.0f, 0.0f},
    {0.375f, 1255, 0.0f, 0.0f},
    {0.4167f, 1256, 0.0f, 0.0f},
    {0.4583f, 1257, 0.0f, 0.0f},
    {0.5f, 1258, 0.0f, 0.0f},
    {0.5417f, 1259, 0.0f, 0.0f},
    {0.5833f, 1260, 0.0f, 0.0f},
    {0.0f, 1261, 0.0f, 0.0f},
    {0.0417f, 1262, 0.0f, 0.0f},
    {0.0833f, 1263, 0.0f, 0.0f},
    {0.125f, 1264, 0.0f, 0.0f},
    {0.1667f, 1265, 0.0f, 0.0f},
    {0.2083f, 1266, 0.0f, 0.0f},
    {0.25f, 1267, 0.0f, 0.0f},
    {0.2917f, 1268, 0.0f, 0.0f},
    {0.3333f, 1269, 0.0f, 0.0f},
    {0.375f, 1270, 0.0f, 0.0f},
    {0.4167f, 1271, 0.0f, 0.0f},
    {0.4583f, 1272, 0.0f, 0.0f},
    {0.5f, 1273, 0.0f, 0.0f},
    {0.5417f, 1274, 0.0f, 0.0f},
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
    {0.7083f, 1292, 0.0f, 0.0f},
    {0.75f, 1293, 0.0f, 0.0f},
    {0.7917f, 1294, 0.0f, 0.0f},
    {0.0f, 1295, 0.0f, 0.0f},
    {0.0417f, 1296, 0.0f, 0.0f},
    {0.0833f, 1297, 0.0f, 0.0f},
    {0.125f, 1298, 0.0f, 0.0f},
    {0.1667f, 1299, 0.0f, 0.0f},
    {0.2083f, 1300, 0.0f, 0.0f},
    {0.25f, 1301, 0.0f, 0.0f},
    {0.2917f, 1302, 0.0f, 0.0f},
    {0.3333f, 1303, 0.0f, 0.0f},
    {0.375f, 1304, 0.0f, 0.0f},
    {0.4167f, 1305, 0.0f, 0.0f},
    {0.4583f, 1306, 0.0f, 0.0f},
    {0.5f, 1307, 0.0f, 0.0f},
    {0.5417f, 1308, 0.0f, 0.0f},
    {0.0f, 1309, 0.0f, 0.0f},
    {0.0417f, 1310, 0.0f, 0.0f},
    {0.0833f, 1311, 0.0f, 0.0f},
    {0.125f, 1312, 0.0f, 0.0f},
    {0.1667f, 1313, 0.0f, 0.0f},
    {0.2083f, 1314, 0.0f, 0.0f},
    {0.25f, 1315, 0.0f, 0.0f},
    {0.2917f, 1316, 0.0f, 0.0f},
    {0.3333f, 1317, 0.0f, 0.0f},
    {0.375f, 1318, 0.0f, 0.0f},
    {0.4167f, 1319, 0.0f, 0.0f},
    {0.4583f, 1320, 0.0f, 0.0f},
    {0.5f, 1321, 0.0f, 0.0f},
    {0.5417f, 1322, 0.0f, 0.0f},
    {0.5833f, 1323, 0.0f, 0.0f},
    {0.625f, 1324, 0.0f, 0.0f},
    {0.6667f, 1325, 0.0f, 0.0f},
    {0.7083f, 1326, 0.0f, 0.0f},
    {0.75f, 1327, 0.0f, 0.0f},
    {0.7917f, 1328, 0.0f, 0.0f},
    {0.8333f, 1329, 0.0f, 0.0f},
    {0.875f, 1330, 0.0f, 0.0f},
    {0.9167f, 1331, 0.0f, 0.0f},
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
    {0.0f, 1343, 0.0f, 0.0f},
    {0.0417f, 1344, 0.0f, 0.0f},
    {0.0833f, 1345, 0.0f, 0.0f},
    {0.125f, 1346, 0.0f, 0.0f},
    {0.1667f, 1347, 0.0f, 0.0f},
    {0.2083f, 1348, 0.0f, 0.0f},
    {0.25f, 1349, 0.0f, 0.0f},
    {0.2917f, 1350, 0.0f, 0.0f},
    {0.3333f, 1351, 0.0f, 0.0f},
    {0.375f, 1352, 0.0f, 0.0f},
    {0.4167f, 1353, 0.0f, 0.0f},
    {0.4583f, 1354, 0.0f, 0.0f},
    {0.5f, 1355, 0.0f, 0.0f},
    {0.5417f, 1356, 0.0f, 0.0f},
    {0.5833f, 1357, 0.0f, 0.0f},
    {0.0f, 1358, 0.0f, 0.0f},
    {0.0417f, 1359, 0.0f, 0.0f},
    {0.0833f, 1360, 0.0f, 0.0f},
    {0.125f, 1361, 0.0f, 0.0f},
    {0.1667f, 1362, 0.0f, 0.0f},
    {0.2083f, 1363, 0.0f, 0.0f},
    {0.25f, 1364, 0.0f, 0.0f},
    {0.2917f, 1365, 0.0f, 0.0f},
    {0.3333f, 1366, 0.0f, 0.0f},
    {0.375f, 1367, 0.0f, 0.0f},
    {0.4167f, 1368, 0.0f, 0.0f},
    {0.4583f, 1369, 0.0f, 0.0f},
    {0.5f, 1370, 0.0f, 0.0f},
    {0.5417f, 1371, 0.0f, 0.0f},
    {0.0f, 1372, 0.0f, 0.0f},
    {0.0417f, 1373, 0.0f, 0.0f},
    {0.0833f, 1374, 0.0f, 0.0f},
    {0.125f, 1375, 0.0f, 0.0f},
    {0.1667f, 1376, 0.0f, 0.0f},
    {0.2083f, 1377, 0.0f, 0.0f},
    {0.25f, 1378, 0.0f, 0.0f},
    {0.2917f, 1379, 0.0f, 0.0f},
    {0.3333f, 1380, 0.0f, 0.0f},
    {0.375f, 1381, 0.0f, 0.0f},
    {0.4167f, 1382, 0.0f, 0.0f},
};
static constexpr Image sprites[] = {
    {48, 1075, 0, 875, 447, -438.957f, 223.5f, 1.0f}, // lv2-1_bg_outside_sweet_spot
    {5, 101, 1613, 528, 166, -264.0f, 82.5f, 1.0f}, // lv2-1_pit_tent_front_ring_centre
    {1, 1681, 1373, 253, 552, -127.0f, 276.0f, 1.0f}, // lv2-1_bg_outside_post_rope_right
    {21, 1658, 1034, 92, 920, -17.5632f, 460.5f, 1.0f}, // lv2-1_tramp_tent_hanging_barrier_2_front
    {4, 537, 1517, 265, 262, -133.0f, 130.5f, 1.0f}, // lv2-1_bg_outside_opening_soon_sign
    {5, 207, 838, 525, 526, -262.5f, 263.0f, 1.0f}, // lv2-1_pit_tent_drapey_curtain_1
    {10, 673, 0, 1073, 292, -536.5f, 144.5f, 1.0f}, // lv2-1_pit_tent_draped_bunting_2
    {28, 0, 0, 1964, 1161, -982.0f, 580.5f, 1.0f}, // lv2-1_bg_outside_grid_loop
    {5, 402, 1849, 286, 133, -143.0f, 65.0f, 1.0f}, // lv2-1_pit_tent_back_ring_centre_2
    {28, 705, 1923, 493, 74, -246.0f, 36.0f, 1.0f}, // lv2-1_bg_outside_letter-platform_3
    {2, 0, 1361, 104, 119, -52.0f, 58.5f, 1.0f}, // lv2-1_bg_outside_paintcan
    {15, 926, 0, 262, 1026, -131.0f, 513.0f, 1.0f}, // lv2-1_tramp_tent_tent_curtains_back_left
    {28, 705, 1769, 496, 76, -248.0f, 38.0f, 1.0f}, // lv2-1_bg_outside_letter-platform_2
    {0, 0, 740, 2046, 216, -1258.7144f, 132.2696f, 1.2304f}, // lv2-1_bg_far_hills_loop
    {8, 0, 1266, 983, 500, -492.5f, 251.0f, 1.0f}, // lv2-1_fg_far_treetop_1
    {5, 66, 0, 875, 836, -436.5f, 418.0f, 1.0f}, // lv2-1_pit_tent_tent_back
    {10, 978, 639, 549, 168, -274.5f, 83.5f, 1.0f}, // lv2-1_pit_tent_front_ring_right_2
    {28, 705, 1847, 494, 74, -247.5f, 37.0f, 1.0f}, // lv2-1_bg_outside_letter-platform_1
    {0, 0, 1158, 1911, 659, -955.5f, 329.5f, 1.0f}, // lv2-1_main_playable_ground_loop
    {10, 978, 1395, 604, 330, -305.0f, 163.5f, 1.0f}, // lv2-1_pit_tent_draped_bunting_3
    {12, 0, 1344, 778, 293, -389.0f, 146.5f, 1.0f}, // lv2-1_pit_tent_ring_pit_loop
    {1, 1681, 818, 272, 553, -138.0f, 275.5f, 1.0f}, // lv2-1_bg_outside_post_rope_left
    {10, 673, 1092, 171, 166, -85.5f, 83.0f, 1.0f}, // lv2-1_fg_far_tophat
    {26, 0, 0, 1464, 853, -732.0f, 425.5f, 1.0f}, // lv2-1_bg_outside_striped_tent_with_entrance
    {7, 0, 1612, 1222, 312, -611.0f, 156.0f, 1.0f}, // lv2-1_tramp_tent_ring_floor_loop
    {5, 0, 0, 64, 1256, -32.0f, 627.0f, 1.0f}, // lv2-1_pit_tent_rope
    {0, 1913, 1158, 77, 619, -39.5f, 309.5f, 1.0f}, // lv2-1_bg_outside_post_1
    {45, 0, 0, 2038, 1170, -1444.4125f, 832.7697f, 1.4175f}, // lv2-1_fg_near_striped_tent_top
    {27, 1034, 942, 765, 232, -382.5f, 115.5f, 1.0f}, // lv2-1_pit_tent_pit_ramp_right
    {10, 1672, 639, 359, 754, -178.0f, 377.0f, 1.0f}, // lv2-1_fg_far_dark_red_umbrella
    {10, 1748, 0, 299, 229, -150.0f, 114.5f, 1.0f}, // lv2-1_pit_tent_back_ring_right_1
    {7, 1873, 1811, 160, 222, -80.0f, 111.0f, 1.0f}, // lv2-1_fg_far_tophat_bouquet
    {48, 0, 1279, 1199, 602, -600.0f, 300.0f, 1.0f}, // lv2-1_fg_near_homey_wagon_top_4
    {26, 918, 1499, 220, 309, -110.0f, 154.5f, 1.0f}, // lv2-1_main_playable_wooden_crate
    {20, 1687, 0, 263, 172, -132.0f, 85.0f, 1.0f}, // lv2-1_main_playable_hanging_barrier_shadow_2
    {1, 738, 1273, 362, 723, -182.0f, 361.4871f, 1.0f}, // lv2-1_bg_outside_balloons
    {29, 0, 0, 1068, 1290, -533.0f, 644.5f, 1.0f}, // lv2-1_bg_outside_big_sign_start
    {0, 0, 1819, 372, 95, -186.0f, 47.5f, 1.0f}, // lv2-1_bg_outside_poster_bunting_2
    {8, 0, 0, 435, 1264, -218.5f, 631.0f, 1.0f}, // lv2-1_pit_tent_beam_2
    {5, 631, 1366, 330, 481, -165.0f, 239.5f, 1.0f}, // lv2-1_fg_far_ladder
    {28, 1833, 1740, 180, 249, -90.5f, 124.5f, 1.0f}, // lv2-1_bg_outside_wagon_ladder_back
    {22, 1631, 0, 240, 468, -121.0762f, 234.0f, 1.0f}, // lv2-1_fg_far_ladder_front
    {5, 207, 1366, 389, 133, -198.5f, 66.0f, 1.0f}, // lv2-1_pit_tent_back_ring_centre_3
    {24, 0, 1042, 191, 982, -94.9239f, 489.9238f, 1.0f}, // lv2-1_fg_far_acrobat_pole
    {31, 1154, 1160, 759, 356, -379.5f, 178.0f, 1.0f}, // lv2-1_fg_far_strand_lights_3
    {22, 797, 0, 503, 568, -252.0f, 284.0f, 1.0f}, // lv2-1_bg_outside_homey_wagon_2
    {11, 0, 0, 468, 394, -234.0f, 197.0f, 1.0f}, // lv2-1_pit_tent_front_ring_right_1
    {1, 0, 0, 1524, 869, -764.0f, 433.5f, 1.0f}, // lv2-1_bg_outside_striped_tent
    {8, 1075, 1025, 397, 136, -198.5f, 68.0f, 1.0f}, // lv2-1_pit_tent_back_ring_centre_1
    {23, 1784, 1556, 220, 309, -110.0f, 154.5f, 1.0f}, // lv2-1_main_playable_trunk
    {27, 0, 0, 1032, 1315, -516.5f, 657.473f, 1.0f}, // lv2-1_pit_tent_front_curtain_teal_right
    {13, 657, 1451, 611, 585, -306.5f, 292.5f, 1.0f}, // lv2-1_bg_outside_circus_wagon_cage_2
    {28, 1336, 1740, 495, 280, -247.5f, 140.0f, 1.0f}, // lv2-1_bg_outside_patterned-platform_3
    {12, 0, 0, 1632, 39, -816.0f, 19.5f, 1.0f}, // lv2-1_pit_tent_ring_floor_edge_loop_2
    {8, 1474, 1025, 262, 176, -131.5f, 87.5f, 1.0f}, // lv2-1_main_playable_hanging_barrier_shadow_1
    {7, 1842, 0, 78, 909, -11.0f, 453.5f, 1.0f}, // lv2-1_tramp_tent_hanging_barrier_1_front
    {2, 1052, 0, 391, 498, -195.5f, 249.0f, 1.0f}, // lv2-1_bg_outside_elephant_poster
    {31, 0, 1284, 1152, 587, -577.0762f, 294.5f, 1.0f}, // lv2-1_fg_far_tree_leaves
    {23, 1456, 1927, 254, 118, -127.0f, 59.0f, 1.0f}, // lv2-1_pit_tent_ring_floor_edge_left
    {23, 923, 531, 1123, 1023, -561.0762f, 511.5f, 1.0f}, // lv2-1_fg_far_treetrunk_4
    {24, 454, 1352, 399, 396, -199.5f, 196.5f, 1.0f}, // lv2-1_pit_tent_drapey_curtain_2
    {9, 0, 1898, 445, 139, -222.5f, 69.0f, 1.0f}, // lv2-1_pit_tent_back_ring_right_2
    {53, 0, 0, 414, 400, -207.0f, 200.0f, 1.0f}, // lv2-1_bg_outside_T-001
    {26, 0, 1071, 974, 426, -488.0762f, 214.0762f, 1.0f}, // lv2-1_fg_far_treetop_5
    {51, 992, 1600, 449, 416, -224.5f, 206.9239f, 1.0f}, // lv2-1_bg_outside_A-001
    {47, 644, 1292, 1231, 641, -616.0249f, 319.4238f, 1.0f}, // lv2-1_fg_near_homey_wagon_top_3
    {7, 1922, 0, 107, 475, -57.0f, 25.5f, 1.0f}, // lv2-1_tramp_tent_hanging_barrier_1_middle
    {1, 0, 1273, 736, 613, -369.0f, 306.5f, 1.0f}, // lv2-1_bg_outside_homey_wagon_1
    {8, 0, 1768, 506, 261, -253.0f, 130.5f, 1.0f}, // lv2-1_pit_tent_draped_bunting_1
    {0, 0, 1916, 367, 99, -184.0f, 49.5f, 1.0f}, // lv2-1_bg_outside_poster_bunting_1
    {10, 0, 0, 411, 1327, -205.5f, 662.0f, 1.0f}, // lv2-1_pit_tent_beam_3
    {5, 0, 1258, 99, 779, -49.5f, 389.5f, 1.0f}, // lv2-1_pit_tent_back_tent_post_2
    {7, 0, 0, 1840, 1610, -901.5f, 805.0f, 1.0f}, // lv2-1_pit_tent_tent_shadow_left
    {28, 0, 1163, 703, 816, -351.5f, 408.5f, 1.0f}, // lv2-1_bg_outside_concession-stand
    {29, 1390, 958, 467, 299, -233.5f, 149.5f, 1.0f}, // lv2-1_bg_outside_patterned-platform_2
    {53, 0, 1232, 367, 404, -184.0f, 202.0f, 1.0f}, // lv2-1_bg_outside_C
    {8, 437, 1025, 636, 223, -318.0f, 111.5f, 1.0f}, // lv2-1_fg_far_strand_lights_2
    {7, 1842, 911, 127, 898, -67.0f, 455.5f, 1.0f}, // lv2-1_tramp_tent_hanging_barrier_1_back
    {27, 1034, 0, 636, 940, -319.0f, 469.5761f, 1.0f}, // lv2-1_fg_far_treetrunk4
    {10, 0, 1329, 976, 426, -488.0f, 214.0761f, 1.0f}, // lv2-1_fg_far_treetop_1_0
    {8, 985, 1250, 491, 353, -245.5f, 176.0267f, 1.0f}, // lv2-1_fg_far_ground_post
    {2, 1886, 0, 161, 333, -80.5f, 166.5f, 1.0f}, // lv2-1_bg_outside_balloons_far
    {24, 665, 0, 401, 282, -199.5f, 140.0f, 1.0f}, // lv2-1_fg_far_cannon_front
    {48, 0, 1883, 133, 152, -66.5f, 76.0f, 1.0f}, // level_world_1_exit_sign
    {27, 1034, 1176, 698, 304, -350.0269f, 153.0f, 1.0f}, // lv2-1_fg_far_grass_blades_1
    {15, 0, 0, 924, 1380, -462.0f, 690.5f, 1.0f}, // lv2-1_tramp_tent_front_curtain_red_left
    {0, 0, 958, 2044, 198, -1915.8505f, 185.5f, 1.8737f}, // lv2-1_bg_close-hills-loop
    {0, 0, 0, 2047, 738, -1981.8179f, 714.5001f, 1.9363f}, // lv_2-1_sky-loop
    {24, 1260, 0, 638, 312, -318.0f, 155.0f, 1.0f}, // lv2-1_fg_far_cannon_main
    {10, 868, 1757, 802, 216, -401.0f, 108.0f, 1.0f}, // lv2-1_pit_tent_strand_lights_3
    {1, 1930, 0, 89, 618, -44.5f, 309.0f, 1.0f}, // lv2-1_bg_outside_post_2
    {7, 1224, 1612, 550, 168, -275.0f, 84.0f, 1.0f}, // lv2-1_pit_tent_front_ring_left_2
    {26, 0, 855, 1144, 214, -572.0f, 106.0f, 1.0f}, // lv2-1_pit_tent_draped_curtain_teal_2
    {12, 701, 41, 1049, 400, -525.5f, 200.5f, 1.0f}, // lv2-1_fg_far_bush_2-001
    {23, 0, 1916, 409, 38, -204.5f, 19.0f, 1.0f}, // lv2-1_pit_tent_ring_floor_edge_loop_1
    {21, 0, 0, 1052, 1346, -526.0f, 674.0762f, 1.0f}, // lv2-1_tramp_tent_front_curtain_red_right
    {10, 978, 294, 782, 343, -391.0f, 171.5f, 1.0f}, // lv2-1_fg_far_strand_lights_4
    {7, 1224, 1811, 647, 166, -323.5f, 83.0f, 1.0f}, // lv2-1_pit_tent_strand_lights_2
    {23, 0, 531, 921, 1383, -460.5f, 691.9521f, 1.0f}, // lv2-1_pit_tent_front_curtain_teal_left
    {10, 978, 809, 529, 281, -264.0f, 139.5f, 1.0f}, // lv2-1_pit_tent_draped_rope_2
    {8, 985, 202, 824, 821, -413.0f, 410.5f, 1.0f}, // lv2-1_tramp_tent_tent_doorway
    {8, 437, 202, 477, 499, -239.5f, 249.4238f, 1.0f}, // lv2-1_pit_tent_front_ring_left_1
    {21, 0, 1583, 846, 232, -424.0f, 116.0f, 1.0f}, // lv2-1_tramp_tent_trampoline_ramp_right
    {32, 0, 0, 976, 497, -488.5f, 249.5f, 1.0f}, // lv2-1_fg_far_treetop_1_back
    {24, 454, 952, 804, 398, -403.0f, 200.0429f, 1.0f}, // lv2-1_fg_far_laundry
    {8, 437, 0, 1135, 200, -568.5f, 100.5f, 1.0f}, // lv2-1_tramp_tent_draped_curtain_red_2
    {10, 0, 1757, 866, 227, -433.0f, 113.5f, 1.0f}, // lv2-1_pit_tent_strand_lights_1
    {53, 0, 818, 362, 412, -182.0f, 206.0f, 1.0f}, // lv2-1_bg_outside_S-002
    {1, 1526, 0, 402, 816, -202.0f, 407.5f, 1.0f}, // lv2-1_fg_far_dark_balloons
    {12, 1538, 871, 75, 123, -37.5f, 61.5f, 1.0f}, // lv2-1_bg_outside_pail
    {28, 705, 1163, 629, 604, -314.5f, 302.0f, 1.0f}, // lv2-1_bg_outside_circus_wagon_red
    {12, 701, 443, 915, 232, -457.5f, 116.0f, 1.0f}, // lv2-1_pit_tent_draped_curtain_teal_1
    {8, 985, 1605, 284, 374, -142.0f, 187.0f, 1.0f}, // lv2-1_pit_tent_back_ring_left_1
    {29, 0, 1292, 455, 263, -227.5f, 130.9871f, 1.0f}, // lv2-1_bg_outside_patterned-platform_1
    {22, 0, 0, 795, 388, -398.543f, 194.0f, 1.0f}, // lv2-1_fg_far_bush_2
    {49, 1051, 0, 979, 612, -487.5f, 306.0f, 1.0f}, // lv2-1_bg_outside_hot_dog_stand
    {8, 1574, 0, 445, 138, -222.5f, 68.9238f, 1.0f}, // lv2-1_pit_tent_back_ring_left_2
    {10, 413, 0, 258, 1312, -129.0f, 655.5f, 1.0f}, // lv2-1_pit_tent_beam_1
    {53, 354, 402, 408, 386, -204.0f, 193.0f, 1.0f}, // lv2-1_bg_outside_T
    {8, 437, 703, 325, 291, -162.5f, 145.5f, 1.0f}, // lv2-1_tramp_tent_tent_window
    {29, 1070, 0, 318, 1108, -159.0f, 554.0f, 1.0f}, // lv2-1_bg_outside_rope-ladder
    {50, 416, 1103, 330, 584, -165.0f, 291.9239f, 1.0f}, // lv2-1_bg_outside_teal_umbrella
    {30, 0, 0, 1042, 1255, -521.0f, 627.5f, 1.0f}, // lv2-1_bg_outside_big_sign_start_lights
    {9, 0, 0, 1884, 1896, -941.5f, 950.0f, 1.0f}, // lv2-1_pit_tent_tent_shadow_right
    {1, 0, 871, 1049, 400, -524.5f, 200.0f, 1.0f}, // lv2-1_fg_far_bush
    {2, 0, 483, 397, 473, -198.5f, 236.5f, 1.0f}, // lv2-1_bg_outside_clown_poster
    {28, 1336, 1163, 617, 575, -308.5f, 287.5f, 1.0f}, // lv2-1_bg_outside_circus_wagon_cage_1
    {21, 1054, 0, 971, 1032, -486.5f, 517.0f, 1.0f}, // lv2-1_fg_far_treetrunk_3
    {12, 0, 41, 699, 1301, -350.0f, 653.9579f, 1.0f}, // lv2-1_fg_near_baloons
    {15, 376, 1382, 323, 561, -161.5f, 279.0f, 1.0f}, // lv2-1_bg_outside_ticket_booth
    {21, 848, 1583, 193, 252, -96.5f, 126.0f, 1.0f}, // lv2-1_bg_outside_wagon_ladder
    {12, 701, 677, 442, 623, -221.0f, 311.5f, 1.0f}, // lv2-1_main_playable_high_striker_1
    {22, 1631, 470, 387, 448, -193.5f, 224.0f, 1.0f}, // lv2-1_bg_outside_homey_wagon_3
    {26, 1449, 974, 441, 624, -220.0f, 312.0f, 1.0f}, // lv2-1_main_playable_high_striker_2
    {5, 101, 838, 104, 773, -52.0f, 386.5f, 1.0f}, // lv2-1_pit_tent_back_tent_post_1
    {21, 1752, 1034, 119, 872, -67.5f, 451.5f, 1.0f}, // lv2-1_tramp_tent_hanging_barrier_2_middle
    {23, 923, 1556, 859, 245, -429.5f, 121.5f, 1.0f}, // lv2-1_pit_tent_pit_ramp_left
    {12, 1618, 443, 390, 467, -195.5f, 233.5f, 1.0f}, // lv2-1_bg_outside_tightrope_poster
    {12, 0, 1639, 345, 304, -173.5f, 153.002f, 1.0f}, // lv2-1_fg_far_grass_blades_2
    {47, 644, 0, 1102, 1290, -551.5f, 645.0f, 1.0f}, // lv2-1_bg_outside_big_sign_end
    {29, 1390, 483, 388, 473, -194.0f, 235.5f, 1.0f}, // lv2-1_bg_outside_snake_poster
    {49, 0, 0, 1049, 359, -516.5f, 177.9238f, 1.0f}, // lv2-1_fg_near_poster_top_2
    {29, 437, 1557, 362, 409, -181.5f, 205.0f, 1.0f}, // lv2-1_bg_outside_S
    {21, 1054, 1034, 602, 1008, -302.0f, 510.5f, 1.0f}, // lv2-1_tramp_tent_tent_curtains_back_right
    {22, 1302, 0, 327, 479, -164.5f, 241.5f, 1.0f}, // lv2-1_fg_far_ladder_back
    {52, 1574, 495, 416, 389, -208.0f, 194.5f, 1.0f}, // lv2-1_bg_outside_R
    {27, 0, 1482, 391, 484, -194.5f, 242.0f, 1.0f}, // lv2-1_bg_outside_strongman-poster
    {26, 1466, 0, 555, 972, -277.5f, 486.0f, 1.0f}, // lv2-1_pit_tent_rope_ladder
    {53, 364, 790, 387, 386, -193.5f, 192.0f, 1.0f}, // lv2-1_bg_outside_K
    {23, 923, 1803, 531, 225, -265.5f, 112.5f, 1.0f}, // lv2-1_pit_tent_draped_rope_1
    {23, 0, 0, 1424, 529, -712.5f, 264.5f, 1.0f}, // lv2-1_fg_far_treetop_3
    {29, 1202, 1110, 157, 233, -78.5f, 116.5f, 1.0f}, // lv2-1_bg_outside_wagon_ladder_front
    {12, 1752, 0, 209, 310, -104.5f, 155.0f, 1.0f}, // lv2-1_fg_far_jug
    {45, 0, 1804, 830, 213, -415.0f, 106.0f, 1.0f}, // lv2-1_bg_outside_hot_dog_stand_front
    {23, 1426, 0, 510, 500, -255.0f, 250.0f, 1.0f}, // lv2-1_bg_outside_homey_wagon_4
    {47, 0, 0, 642, 1505, -322.0762f, 754.0f, 1.0f}, // lv2-1_fg_far_big_tree_1
    {29, 1390, 0, 402, 481, -201.0f, 240.5f, 1.0f}, // lv2-1_bg_outside_bearded_lady_poster
    {24, 1449, 1083, 216, 213, -106.9239f, 105.5f, 1.0f}, // lv2-1_fg_far_cannon_back
    {30, 1044, 0, 983, 1162, -491.5f, 581.0f, 1.0f}, // lv2-1_bg_outside_grid_start
    {24, 665, 314, 630, 526, -316.0f, 262.0f, 1.0f}, // lv2-1_bg_outside_rickety_green_wagon
    {48, 0, 0, 1073, 1277, -536.5f, 638.5f, 1.0f}, // lv2-1_bg_outside_big_sign_end_lights
    {31, 1154, 1518, 697, 304, -349.5f, 152.5f, 1.0f}, // lv2-1_fg_far_grass_blade_3
    {8, 1271, 1605, 320, 307, -159.5f, 153.0f, 1.0f}, // lv2-1_fg_far_ball
    {31, 0, 0, 1040, 1282, -521.5f, 640.5f, 1.0f}, // lv2-1_fg_far_treetrunk_2
    {26, 0, 1499, 916, 437, -459.0762f, 219.5f, 1.0f}, // lv2-1_fg_far_bush_1
    {26, 1146, 855, 301, 1028, -154.0f, 576.0f, 1.0f}, // lv2-1_pit_tent_tent_curtains_back_right
    {29, 0, 1557, 435, 389, -219.5f, 194.5f, 1.0f}, // lv2-1_bg_outside_A
    {49, 0, 1490, 646, 382, -323.5f, 190.0f, 1.0f}, // lv2-1_fg_near_ticket_booth_top
    {29, 801, 1292, 399, 385, -204.0f, 191.5f, 1.0f}, // lv2-1_bg_outside_N
    {52, 1545, 886, 407, 414, -203.5f, 207.0f, 1.0f}, // lv2-1_bg_outside_&
    {53, 753, 0, 376, 392, -188.0f, 196.0f, 1.0f}, // lv2-1_bg_outside_E
    {21, 0, 1348, 904, 233, -453.0f, 117.5f, 1.0f}, // lv2-1_tramp_tent_draped_curtain_red_1
    {21, 1873, 1034, 52, 828, -77.5f, 458.5f, 1.0f}, // lv2-1_tramp_tent_hanging_barrier_2_back
    {45, 1218, 1852, 364, 159, -251.0f, 168.0f, 1.0f}, // lv2-1_bg_outside_sweet_spot_front
    {24, 0, 0, 257, 1040, -128.5f, 520.0f, 1.0f}, // lv2-1_pit_tent_tent_curtains_back_left
    {22, 1302, 481, 235, 307, -117.5f, 153.5f, 1.0f}, // lv2-1_main_playable_locked_crate
    {49, 0, 361, 747, 418, -374.0f, 208.0f, 1.0f}, // lv2-1_fg_near_homey_wagon_top_1
    {46, 0, 0, 1562, 1161, -781.0f, 580.5f, 1.0f}, // lv2-1_bg_outside_grid_end
    {15, 0, 1382, 374, 659, -187.4238f, 328.9459f, 1.0f}, // lv2-1_fg_far_dark_teal_umbrella
    {27, 1734, 1176, 300, 248, -150.0f, 122.5f, 1.0f}, // lv2-1_pit_tent_ring_floor_edge_right
    {31, 1042, 0, 819, 1158, -410.0f, 579.0f, 1.0f}, // lv2-1_fg_far_treetrunk_1
    {15, 926, 1028, 859, 244, -430.5f, 122.0f, 1.0f}, // lv2-1_tramp_tent_trampoline_ramp_left
    {46, 0, 1163, 1401, 661, -701.0f, 329.4238f, 1.0f}, // lv2-1_fg_near_circus_wagon_cage_top_2
    {26, 1449, 1600, 312, 268, -155.5129f, 134.0f, 1.0f}, // lv2-1_bg_outside_carnival_sign
    {45, 0, 1172, 1402, 630, -701.5f, 314.5f, 1.0f}, // lv2-1_fg_near_circus_wagon_cage_top_1
    {17, 924, 1729, 102, 78, -144.0f, 31.0f, 1.0f}, // lv2-1_trampoline_idle_feet_left_0008
    {17, 1909, 1939, 137, 76, -163.0f, 27.0f, 1.0f}, // lv2-1_trampoline_idle_feet_left_0001
    {17, 1909, 1859, 137, 78, -155.9998f, 27.0f, 1.0f}, // lv2-1_trampoline_idle_feet_left_0002
    {16, 1921, 1550, 122, 62, -150.0f, 22.0f, 1.0f}, // lv2-1_trampoline_idle_feet_left_0003
    {16, 1311, 1471, 89, 65, 59.0f, 25.0f, 1.0f}, // lv2-1_trampoline_idle_feet_right_0008
    {16, 1921, 1614, 120, 84, 35.0f, 38.0199f, 1.0f}, // lv2-1_trampoline_idle_feet_right_0001
    {19, 1500, 87, 151, 85, 3.0f, 32.0f, 1.0f}, // lv2-1_trampoline_idle_feet_right_0002
    {19, 1903, 0, 135, 80, 13.9953f, 26.0f, 1.0f}, // lv2-1_trampoline_idle_feet_right_0003
    {16, 342, 377, 224, 37, -118.0f, -17.0f, 1.0f}, // lv2-1_trampoline_idle_shadow_0008
    {20, 270, 1980, 221, 63, -116.0f, 10.0f, 1.0f}, // lv2-1_trampoline_idle_shadow_0001
    {18, 234, 2005, 224, 39, -118.0f, -15.0f, 1.0f}, // lv2-1_trampoline_idle_shadow_0002
    {17, 239, 1997, 232, 39, -120.0f, -15.0f, 1.0f}, // lv2-1_trampoline_idle_shadow_0003
    {20, 1656, 752, 256, 94, -135.0f, 65.0f, 1.0f}, // lv2-1_trampoline_idle_0008
    {17, 0, 1780, 252, 93, -133.0f, 60.0f, 1.0f}, // lv2-1_trampoline_idle_0001
    {20, 1407, 1683, 249, 92, -132.0f, 57.0f, 1.0f}, // lv2-1_trampoline_idle_0002
    {20, 1626, 1094, 254, 96, -133.0f, 55.0f, 1.0f}, // lv2-1_trampoline_idle_0003
    {18, 460, 2001, 202, 32, -105.0f, -20.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0001
    {16, 599, 1563, 180, 27, -96.0f, -20.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0002
    {16, 1462, 2023, 169, 24, -90.0f, -22.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0003
    {18, 664, 1998, 157, 24, -84.0f, -21.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0004
    {16, 599, 1622, 170, 26, -92.0f, -20.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0005
    {16, 599, 1592, 178, 28, -95.0f, -20.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0006
    {16, 1826, 1430, 205, 32, -110.0f, -18.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0007
    {16, 1790, 1960, 252, 41, -134.0f, -15.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0008
    {16, 957, 1111, 322, 77, -165.0f, -14.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0009
    {16, 625, 743, 310, 76, -158.0f, -12.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0010
    {17, 315, 1885, 304, 107, -156.0f, 20.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0011
    {19, 724, 1920, 288, 123, -151.0f, 79.0f, 1.0f}, // lv2-1_trampoline_jump_0001
    {17, 604, 1751, 318, 124, -165.0f, 93.0f, 1.0f}, // lv2-1_trampoline_jump_0002
    {16, 1132, 1932, 328, 113, -169.0f, 94.0f, 1.0f}, // lv2-1_trampoline_jump_0003
    {16, 794, 1932, 336, 105, -173.0f, 98.0f, 1.0f}, // lv2-1_trampoline_jump_0004
    {15, 1190, 928, 333, 95, -171.0f, 92.0f, 1.0f}, // lv2-1_trampoline_jump_0005
    {16, 1462, 1836, 326, 185, -168.0f, 85.0f, 1.0f}, // lv2-1_trampoline_jump_0006
    {17, 255, 1777, 318, 106, -165.0f, 73.0f, 1.0f}, // lv2-1_trampoline_jump_0007
    {20, 1681, 530, 259, 110, -137.0f, 65.0f, 1.0f}, // lv2-1_trampoline_jump_0008
    {17, 0, 1885, 313, 110, -162.0f, 26.0f, 1.0f}, // lv2-1_trampoline_jump_0009
    {17, 621, 1877, 300, 92, -153.9346f, 9.0493f, 1.0f}, // lv2-1_trampoline_jump_0010
    {18, 1490, 1957, 292, 90, -152.0f, 10.0f, 1.0f}, // lv2-1_trampoline_jump_0011
    {18, 1192, 1964, 296, 74, -153.0f, -11.0494f, 1.0f}, // lv2-1_trampoline_jump_shadow_boil_0001
    {17, 621, 1971, 299, 71, -154.0f, -15.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_boil_0002
    {18, 893, 1964, 297, 74, -152.0f, -10.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_boil_0003
    {19, 0, 1930, 286, 92, -149.0f, 12.0f, 1.0f}, // lv2-1_trampoline_jump_boil_0001
    {19, 288, 1929, 285, 91, -148.0f, 12.0f, 1.0f}, // lv2-1_trampoline_jump_boil_0002
    {19, 1014, 1918, 285, 91, -148.0f, 12.0f, 1.0f}, // lv2-1_trampoline_jump_boil_0003
    {19, 1301, 1911, 285, 73, -146.0f, -7.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0012
    {15, 1525, 966, 259, 53, -132.0f, -16.0f, 1.0f}, // lv2-1_trampoline_jump_shadow_0013
    {19, 1588, 1910, 281, 93, -144.0f, 17.0f, 1.0f}, // lv2-1_trampoline_jump_0012
    {15, 846, 1932, 260, 102, -135.0f, 45.0f, 1.0f}, // lv2-1_trampoline_jump_0013
    {20, 1407, 1237, 203, 129, -160.0f, 25.0f, 1.0f}, // lv2-1_trampoline_idle_feet_left_0004
    {16, 1921, 1464, 122, 84, -167.0f, 38.0f, 1.0f}, // lv2-1_trampoline_idle_feet_left_0005
    {19, 1500, 0, 153, 85, -166.0f, 32.0f, 1.0f}, // lv2-1_trampoline_idle_feet_left_0006
    {17, 1909, 1777, 137, 80, -161.0f, 26.0f, 1.0f}, // lv2-1_trampoline_idle_feet_left_0007
    {15, 926, 1274, 103, 78, 29.0f, 31.0f, 1.0f}, // lv2-1_trampoline_idle_feet_right_0004
    {17, 1909, 1699, 138, 76, 15.0f, 27.0f, 1.0f}, // lv2-1_trampoline_idle_feet_right_0005
    {19, 1903, 194, 134, 78, 8.0f, 27.0f, 1.0f}, // lv2-1_trampoline_idle_feet_right_0006
    {16, 1921, 1700, 119, 62, 18.0f, 22.0f, 1.0f}, // lv2-1_trampoline_idle_feet_right_0007
    {16, 326, 1193, 238, 41, -124.0493f, -14.0f, 1.0f}, // lv2-1_trampoline_idle_shadow_0004
    {16, 1790, 2003, 243, 44, -127.0f, -13.0f, 1.0f}, // lv2-1_trampoline_idle_shadow_0005
    {17, 0, 1997, 237, 40, -121.0f, -15.0f, 1.0f}, // lv2-1_trampoline_idle_shadow_0006
    {18, 0, 2005, 232, 38, -121.0f, -16.0f, 1.0f}, // lv2-1_trampoline_idle_shadow_0007
    {20, 1656, 642, 259, 108, -137.0f, 72.9668f, 1.0f}, // lv2-1_trampoline_idle_0004
    {18, 1784, 1946, 263, 96, -139.0f, 64.0f, 1.0f}, // lv2-1_trampoline_idle_0005
    {20, 540, 1879, 268, 94, -141.0f, 65.0f, 1.0f}, // lv2-1_trampoline_idle_0006
    {20, 270, 1882, 268, 96, -139.9504f, 71.0f, 1.0f}, // lv2-1_trampoline_idle_0007
    {19, 1871, 1893, 172, 82, -184.0f, 34.0f, 1.0f}, // lv2-1_trampoline_idle_feet_left_0001_ALT
    {19, 575, 1929, 134, 110, -174.0f, 55.0f, 1.0f}, // lv2-1_trampoline_idle_feet_left_0003_ALT
    {18, 1566, 1628, 174, 87, -1.0f, 32.0f, 1.0f}, // lv2-1_trampoline_idle_feet_right_0002_ALT
    {18, 1566, 1717, 174, 87, -183.0f, 32.0f, 1.0f}, // lv2-1_trampoline_idle_feet_left_0006_ALT
    {18, 1566, 1806, 174, 83, 0.0f, 34.9841f, 1.0f}, // lv2-1_trampoline_idle_feet_right_0005_ALT
    {19, 1903, 82, 134, 110, 28.0f, 55.0f, 1.0f}, // lv2-1_trampoline_idle_feet_right_0007_ALT
    {20, 1626, 1192, 252, 114, -133.0f, 78.0f, 1.0f}, // lv2-1_trampoline_bounce_a_0005
    {20, 1617, 1308, 251, 132, -132.0f, 94.0f, 1.0f}, // lv2-1_trampoline_bounce_a_0006
    {20, 1656, 848, 254, 139, -133.0f, 95.0f, 1.0f}, // lv2-1_trampoline_bounce_a_0007
    {20, 1681, 400, 259, 128, -137.0f, 90.0164f, 1.0f}, // lv2-1_trampoline_bounce_a_0008
    {20, 1687, 280, 261, 118, -137.0f, 83.0f, 1.0f}, // lv2-1_trampoline_bounce_a_0009
    {20, 1079, 1865, 267, 105, -141.0f, 73.0f, 1.0f}, // lv2-1_trampoline_bounce_a_0010
    {20, 1348, 1863, 267, 96, -139.0f, 67.0f, 1.0f}, // lv2-1_trampoline_bounce_a_0011
    {20, 1687, 174, 263, 104, -139.0f, 69.0f, 1.0f}, // lv2-1_trampoline_bounce_b_0005
    {20, 0, 1884, 268, 120, -141.0f, 88.0f, 1.0f}, // lv2-1_trampoline_bounce_b_0006
    {20, 810, 1876, 267, 130, -139.0f, 101.0f, 1.0f}, // lv2-1_trampoline_bounce_b_0007
    {16, 1790, 1828, 256, 130, -135.0f, 97.0f, 1.0f}, // lv2-1_trampoline_bounce_b_0008
    {20, 1617, 1442, 250, 126, -133.0f, 90.0f, 1.0f}, // lv2-1_trampoline_bounce_b_0009
    {20, 1407, 1570, 249, 111, -132.0f, 73.0f, 1.0f}, // lv2-1_trampoline_bounce_b_0010
    {20, 1626, 989, 254, 103, -133.0f, 59.0f, 1.0f}, // lv2-1_trampoline_bounce_b_0011
    {15, 1623, 837, 388, 127, -196.0f, 22.0f, 1.0f}, // lv2-1_trampoline_jump_fx_0001
    {15, 701, 1800, 407, 130, -204.0f, 26.0f, 1.0f}, // lv2-1_trampoline_jump_fx_0002
    {15, 1190, 794, 431, 132, -217.0f, 28.0f, 1.0f}, // lv2-1_trampoline_jump_fx_0003
    {15, 1190, 658, 441, 134, -220.0f, 33.9752f, 1.0f}, // lv2-1_trampoline_jump_fx_0004
    {15, 1190, 523, 458, 133, -230.9507f, 36.9835f, 1.0f}, // lv2-1_trampoline_jump_fx_0005
    {15, 1190, 400, 459, 121, -232.0f, 32.0f, 1.0f}, // lv2-1_trampoline_jump_fx_0006
    {15, 1190, 111, 468, 116, -234.0f, 34.0f, 1.0f}, // lv2-1_trampoline_jump_fx_0007
    {15, 1190, 0, 471, 109, -237.0f, 38.0f, 1.0f}, // lv2-1_trampoline_jump_fx_0008
    {15, 376, 1945, 468, 93, -234.0f, 30.0f, 1.0f}, // lv2-1_trampoline_jump_fx_0009
    {15, 1190, 229, 466, 88, -231.9998f, 33.0f, 1.0f}, // lv2-1_trampoline_jump_fx_0010
    {15, 1190, 319, 466, 79, -232.0f, 39.0f, 1.0f}, // lv2-1_trampoline_jump_fx_0011
    {12, 1963, 118, 81, 116, -40.5f, 57.0f, 1.0f}, // lv2-1_high_stacker_bell_boil_0001
    {12, 932, 1875, 80, 116, -39.5f, 57.0f, 1.0f}, // lv2-1_high_stacker_bell_boil_0002
    {12, 1963, 0, 82, 116, -40.5f, 57.0f, 1.0f}, // lv2-1_high_stacker_bell_boil_0003
    {12, 918, 1633, 102, 121, -48.5f, 59.0f, 1.0f}, // lv2-1_high_stacker_bell_ring_0001
    {12, 780, 1509, 103, 128, -56.5f, 63.0f, 1.0f}, // lv2-1_high_stacker_bell_ring_0002
    {12, 1046, 1302, 99, 118, -48.5f, 60.0f, 1.0f}, // lv2-1_high_stacker_bell_ring_0003
    {12, 1437, 871, 99, 124, -50.5f, 64.0f, 1.0f}, // lv2-1_high_stacker_bell_ring_0004
    {12, 1007, 1426, 92, 121, -42.5f, 60.0f, 1.0f}, // lv2-1_high_stacker_bell_ring_0005
    {12, 932, 1756, 96, 117, -51.5f, 59.0f, 1.0f}, // lv2-1_high_stacker_bell_ring_0006
    {12, 793, 1846, 137, 193, -65.0f, 129.0f, 1.0f}, // lv2-1_ballroller_idle_idle_0001
    {12, 1294, 677, 141, 204, -66.0f, 131.0f, 1.0f}, // lv2-1_ballroller_idle_idle_0002
    {12, 347, 1639, 144, 220, -62.0f, 136.0f, 1.0f}, // lv2-1_ballroller_idle_idle_0003
    {12, 649, 1639, 145, 205, -67.9506f, 130.0002f, 1.0f}, // lv2-1_ballroller_idle_idle_0004
    {12, 493, 1857, 141, 191, -67.0f, 133.0f, 1.0f}, // lv2-1_ballroller_idle_idle_0005
    {12, 1437, 677, 140, 192, -66.0f, 131.0f, 1.0f}, // lv2-1_ballroller_idle_idle_0006
    {12, 1145, 677, 147, 204, -70.0f, 136.0f, 1.0f}, // lv2-1_ballroller_idle_idle_0007
    {12, 493, 1639, 154, 216, -74.0f, 138.0f, 1.0f}, // lv2-1_ballroller_idle_idle_0008
    {12, 780, 1302, 145, 205, -68.0f, 134.0f, 1.0f}, // lv2-1_ballroller_idle_idle_0009
    {12, 649, 1846, 142, 194, -68.0f, 130.0f, 1.0f}, // lv2-1_ballroller_idle_idle_0010
    {12, 1752, 312, 120, 125, -62.0f, -40.0f, 1.0f}, // lv2-1_ballroller_idle_ball_b_0001
    {12, 796, 1639, 120, 122, -62.0f, -43.0f, 1.0f}, // lv2-1_ballroller_idle_ball_b_0002
    {12, 347, 1861, 117, 125, -62.0f, -42.0f, 1.0f}, // lv2-1_ballroller_idle_ball_b_0003
    {12, 1874, 312, 120, 125, -62.0f, -40.0f, 1.0f}, // lv2-1_ballroller_idle_ball_a_0001
    {12, 885, 1509, 120, 122, -62.0f, -43.0f, 1.0f}, // lv2-1_ballroller_idle_ball_a_0002
    {12, 927, 1302, 117, 122, -62.0f, -43.0f, 1.0f}, // lv2-1_ballroller_idle_ball_a_0003
    {5, 1363, 249, 49, 294, -29.0f, 123.0f, 1.0f}, // lv2-1_magician_appear_0001
    {5, 1088, 808, 84, 278, -44.0f, 113.0f, 1.0f}, // lv2-1_magician_appear_0002
    {5, 1232, 1217, 106, 267, -56.0f, 107.0f, 1.0f}, // lv2-1_magician_appear_0003
    {5, 1357, 1550, 116, 263, -60.0f, 106.0f, 1.0f}, // lv2-1_magician_appear_0004
    {5, 1630, 1605, 124, 257, -63.0f, 104.0f, 1.0f}, // lv2-1_magician_appear_0005
    {5, 1890, 1345, 126, 258, -64.0f, 105.0f, 1.0f}, // lv2-1_magician_appear_0006
    {5, 1761, 1345, 127, 258, -65.0f, 104.0f, 1.0f}, // lv2-1_magician_appear_0007
    {5, 1985, 1108, 62, 109, -13.0f, 84.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0002
    {6, 691, 423, 125, 171, -74.0f, 87.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0004
    {6, 586, 1509, 148, 174, -78.0f, 90.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0005
    {6, 429, 1578, 155, 178, -81.0f, 89.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0006
    {6, 586, 0, 169, 185, -94.0f, 90.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0007
    {6, 554, 236, 176, 185, -101.0f, 90.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0008
    {6, 507, 457, 182, 194, -102.0f, 93.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0009
    {6, 419, 968, 164, 210, -90.0f, 102.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0010
    {6, 0, 1647, 130, 218, -54.0f, 99.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0011
    {6, 219, 1427, 132, 214, -59.0f, 91.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0012
    {6, 132, 1647, 113, 218, -44.0f, 90.0246f, 1.0f}, // lv2-1_magician_sparkle_fx_0013
    {6, 379, 476, 126, 220, -45.0494f, 87.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0014
    {5, 207, 1501, 145, 105, -57.0f, 72.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0015
    {5, 1446, 976, 147, 105, -60.0f, 70.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0016
    {5, 1092, 1924, 153, 111, -63.0f, 74.0f, 1.0f}, // lv2-1_magician_sparkle_fx_0017
    {5, 1475, 1550, 153, 259, -84.0f, 118.0f, 1.0f}, // lv2-1_magician_attack_0001
    {6, 386, 0, 198, 234, -106.0f, 129.0f, 1.0f}, // lv2-1_magician_attack_0002
    {6, 214, 251, 235, 223, -124.0f, 146.0f, 1.0f}, // lv2-1_magician_attack_0003
    {5, 1357, 1815, 258, 224, -134.0f, 144.0f, 1.0f}, // lv2-1_magician_attack_0004
    {5, 1340, 1317, 266, 231, -139.0f, 143.0f, 1.0f}, // lv2-1_magician_attack_0005
    {5, 963, 1217, 267, 233, -138.0f, 142.0f, 1.0f}, // lv2-1_magician_attack_0006
    {5, 1716, 1108, 267, 235, -136.0f, 143.0f, 1.0f}, // lv2-1_magician_attack_0007
    {5, 1092, 1689, 263, 233, -134.0f, 144.0f, 1.0f}, // lv2-1_magician_attack_0008
    {5, 1446, 1083, 268, 232, -139.0f, 145.0f, 1.0f}, // lv2-1_magician_attack_0009
    {5, 1345, 743, 278, 231, -140.0f, 147.0f, 1.0f}, // lv2-1_magician_attack_0010
    {5, 1628, 242, 289, 237, -145.0f, 151.0f, 1.0f}, // lv2-1_magician_attack_0011
    {5, 1628, 0, 292, 240, -146.0f, 150.0f, 1.0f}, // lv2-1_magician_attack_0012
    {5, 1201, 0, 295, 247, -149.0f, 153.0332f, 1.0f}, // lv2-1_magician_attack_0013
    {5, 101, 1781, 299, 253, -148.0f, 155.0f, 1.0f}, // lv2-1_magician_attack_0014
    {5, 943, 299, 296, 251, -149.9998f, 154.0f, 1.0f}, // lv2-1_magician_attack_0015
    {5, 943, 552, 295, 254, -147.0f, 151.0f, 1.0f}, // lv2-1_magician_attack_0016
    {5, 1414, 481, 285, 260, -140.0f, 159.0f, 1.0f}, // lv2-1_magician_attack_0017
    {5, 1701, 582, 281, 252, -138.0493f, 148.0f, 1.0f}, // lv2-1_magician_attack_0018
    {5, 1625, 836, 276, 245, -138.0f, 144.0f, 1.0f}, // lv2-1_magician_attack_0019
    {5, 1174, 976, 270, 239, -137.0f, 144.0f, 1.0f}, // lv2-1_magician_attack_0020
    {5, 963, 1452, 266, 235, -138.0f, 143.0f, 1.0f}, // lv2-1_magician_attack_0021
    {5, 1953, 1605, 72, 254, -43.0f, 123.0f, 1.0f}, // lv2-1_magician_smoke_fx_0001
    {5, 1903, 836, 84, 270, -46.0f, 132.0f, 1.0f}, // lv2-1_magician_smoke_fx_0002
    {5, 997, 808, 89, 278, -48.0f, 136.0f, 1.0f}, // lv2-1_magician_smoke_fx_0003
    {5, 1241, 546, 102, 283, -54.0f, 140.0f, 1.0f}, // lv2-1_magician_smoke_fx_0004
    {5, 1919, 293, 109, 287, -56.0249f, 142.9509f, 1.0f}, // lv2-1_magician_smoke_fx_0005
    {5, 1922, 0, 116, 291, -60.0f, 146.0f, 1.0f}, // lv2-1_magician_smoke_fx_0006
    {5, 1241, 249, 120, 295, -62.0f, 148.0f, 1.0f}, // lv2-1_magician_smoke_fx_0007
    {5, 1076, 0, 123, 296, -64.0f, 150.0f, 1.0f}, // lv2-1_magician_smoke_fx_0008
    {5, 1498, 0, 128, 295, -66.0f, 150.0f, 1.0f}, // lv2-1_magician_smoke_fx_0009
    {5, 734, 838, 132, 300, -69.0f, 152.0f, 1.0f}, // lv2-1_magician_smoke_fx_0010
    {5, 943, 0, 131, 297, -68.0f, 154.0f, 1.0f}, // lv2-1_magician_smoke_fx_0011
    {5, 868, 838, 127, 300, -67.0f, 156.0f, 1.0f}, // lv2-1_magician_smoke_fx_0012
    {5, 963, 1689, 127, 264, -69.0f, 160.0f, 1.0f}, // lv2-1_magician_smoke_fx_0013
    {5, 1630, 1345, 129, 258, -69.0f, 158.0f, 1.0f}, // lv2-1_magician_smoke_fx_0014
    {6, 195, 973, 222, 227, -107.5f, 110.5f, 1.0f}, // lv2-1_magician_magic_fx_motion_lines_0001
    {6, 0, 1205, 229, 220, -114.5f, 103.5f, 1.0f}, // lv2-1_magician_magic_fx_motion_lines_0002
    {6, 0, 255, 212, 250, -104.5f, 122.5f, 1.0f}, // lv2-1_magician_magic_fx_motion_lines_0003
    {6, 569, 653, 173, 165, -86.5f, 83.0f, 1.0f}, // lv2-1_magician_magic_fx_shapes_0001
    {6, 247, 1643, 180, 165, -92.5f, 82.9878f, 1.0f}, // lv2-1_magician_magic_fx_shapes_0002
    {6, 195, 1867, 182, 163, -88.5f, 83.0249f, 1.0f}, // lv2-1_magician_magic_fx_shapes_0003
    {6, 534, 1344, 177, 163, -88.5f, 82.0f, 1.0f}, // lv2-1_magician_magic_fx_shapes_0004
    {6, 559, 1758, 177, 163, -89.5488f, 81.0f, 1.0f}, // lv2-1_magician_magic_fx_shapes_0005
    {6, 379, 1810, 178, 163, -87.5f, 82.0002f, 1.0f}, // lv2-1_magician_magic_fx_shapes_0006
    {6, 353, 1414, 179, 162, -86.5f, 80.0f, 1.0f}, // lv2-1_magician_magic_fx_shapes_0007
    {6, 441, 1180, 179, 162, -88.5f, 81.0f, 1.0f}, // lv2-1_magician_magic_fx_shapes_0008
    {5, 1363, 545, 44, 47, 47.5f, 62.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0001
    {5, 908, 1849, 53, 51, 40.5f, 65.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0002
    {5, 1989, 582, 58, 60, 39.5f, 71.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0003
    {6, 0, 1867, 193, 146, -90.5f, 77.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0004
    {5, 1841, 1862, 206, 160, -97.5f, 82.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0005
    {5, 1414, 297, 209, 168, -102.5f, 85.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0006
    {5, 690, 1849, 216, 175, -106.5f, 88.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0007
    {5, 1617, 1864, 222, 184, -114.5f, 93.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0008
    {5, 734, 1140, 223, 189, -116.5494f, 94.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0009
    {6, 438, 698, 129, 199, -119.5f, 103.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0010
    {6, 231, 1202, 208, 210, -123.5f, 112.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0011
    {6, 0, 1427, 217, 218, -124.5f, 113.9753f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0012
    {6, 0, 973, 193, 230, -94.5f, 123.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0013
    {6, 179, 507, 198, 236, -95.5f, 125.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0014
    {6, 0, 507, 177, 243, -72.5f, 126.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0015
    {6, 199, 0, 185, 249, -75.5f, 129.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0016
    {5, 1756, 1605, 195, 255, -77.4751f, 130.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0017
    {6, 0, 0, 197, 253, -78.5f, 126.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0018
    {6, 451, 236, 101, 219, 18.5f, 90.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0019
    {6, 239, 745, 102, 223, 20.5f, 93.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0020
    {6, 343, 745, 93, 221, 25.5f, 89.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0021
    {6, 0, 752, 237, 219, -121.5f, 85.0f, 1.0f}, // lv2-1_magician_magic_fx_puffs_0022
    {18, 1764, 1623, 220, 321, -83.0f, 106.0f, 1.0f}, // lv2-1_balloon_boy_death_0001
    {20, 446, 1256, 246, 310, -77.0f, 101.0001f, 1.0f}, // lv2-1_balloon_boy_death_0002
    {20, 695, 938, 230, 309, -83.0f, 106.9509f, 1.0f}, // lv2-1_balloon_boy_death_0003
    {20, 447, 942, 246, 310, -77.0f, 101.0f, 1.0f}, // lv2-1_balloon_boy_death_0004
    {20, 1158, 933, 230, 308, -83.0f, 106.0f, 1.0f}, // lv2-1_balloon_boy_death_0005
    {19, 1667, 0, 234, 314, -84.0f, 108.0f, 1.0f}, // lv2-1_balloon_boy_death_0006
    {20, 699, 624, 230, 309, -83.0f, 106.9509f, 1.0f}, // lv2-1_balloon_boy_death_0007
    {19, 1430, 1594, 235, 314, -84.9999f, 108.0f, 1.0f}, // lv2-1_balloon_boy_death_0008
    {20, 694, 1254, 235, 309, -90.0f, 117.0f, 1.0f}, // lv2-1_balloon_boy_death_0009
    {19, 1667, 316, 234, 314, -84.0f, 108.0f, 1.0f}, // lv2-1_balloon_boy_death_0010
    {20, 471, 626, 226, 310, -90.0f, 117.0f, 1.0f}, // lv2-1_balloon_boy_death_0011
    {17, 554, 696, 252, 343, -104.0f, 137.9506f, 1.0f}, // lv2-1_balloon_boy_death_0012
    {20, 502, 312, 226, 310, -90.0f, 117.0f, 1.0f}, // lv2-1_balloon_boy_death_0013
    {18, 0, 670, 239, 333, -104.0f, 137.9509f, 1.0f}, // lv2-1_balloon_boy_death_0014
    {17, 0, 363, 258, 361, -117.0f, 155.0f, 1.0f}, // lv2-1_balloon_boy_death_0015
    {18, 214, 1005, 239, 332, -104.0f, 137.0f, 1.0f}, // lv2-1_balloon_boy_death_0016
    {16, 1660, 1465, 259, 361, -117.978f, 155.0f, 1.0f}, // lv2-1_balloon_boy_death_0017
    {18, 715, 0, 239, 326, -104.0f, 137.0f, 1.0f}, // lv2-1_balloon_boy_death_0018
    {17, 0, 0, 259, 361, -117.978f, 155.0f, 1.0f}, // lv2-1_balloon_boy_death_0019
    {16, 326, 821, 273, 370, -139.0f, 174.0f, 1.0f}, // lv2-1_balloon_boy_death_0020
    {16, 1565, 1101, 259, 362, -117.9779f, 155.0f, 1.0f}, // lv2-1_balloon_boy_death_0021
    {16, 606, 0, 273, 371, -139.0f, 174.9509f, 1.0f}, // lv2-1_balloon_boy_death_0022
    {17, 1441, 1022, 262, 337, -150.0f, 184.0f, 1.0f}, // lv2-1_balloon_boy_death_0023
    {16, 300, 1246, 297, 403, -157.0f, 227.0f, 1.0f}, // lv2-1_balloon_boy_death_0024
    {15, 1721, 1274, 324, 413, -169.0159f, 234.0f, 1.0f}, // lv2-1_balloon_boy_death_0025
    {15, 1043, 1274, 337, 416, -173.0f, 238.0f, 1.0f}, // lv2-1_balloon_boy_death_0026
    {16, 0, 0, 340, 414, -174.0f, 238.0f, 1.0f}, // lv2-1_balloon_boy_death_0027
    {15, 1110, 1692, 352, 356, -182.9756f, 243.0f, 1.0f}, // lv2-1_balloon_boy_death_0028
    {16, 1468, 736, 352, 363, -180.0f, 248.0493f, 1.0f}, // lv2-1_balloon_boy_death_0029
    {16, 599, 1193, 354, 368, -187.0f, 252.0f, 1.0f}, // lv2-1_balloon_boy_death_0030
    {16, 625, 373, 353, 368, -190.0f, 253.0f, 1.0f}, // lv2-1_balloon_boy_death_0031
    {19, 956, 1601, 220, 315, -79.0f, 107.0f, 1.0f}, // lv2-1_balloon_girl_idle_0002
    {19, 288, 1287, 222, 319, -79.0f, 107.0f, 1.0f}, // lv2-1_balloon_girl_idle_0003
    {19, 768, 1282, 229, 317, -79.0f, 108.0f, 1.0f}, // lv2-1_balloon_girl_idle_0004
    {20, 520, 0, 237, 309, -81.9998f, 109.0f, 1.0f}, // lv2-1_balloon_girl_idle_0005
    {18, 1594, 977, 233, 321, -79.0f, 108.0f, 1.0f}, // lv2-1_balloon_girl_idle_0006
    {19, 0, 322, 238, 320, -80.0f, 111.0f, 1.0f}, // lv2-1_balloon_girl_idle_0007
    {18, 1323, 1634, 241, 321, -79.0f, 109.0f, 1.0f}, // lv2-1_balloon_girl_idle_0008
    {18, 1793, 0, 251, 321, -82.0f, 107.0f, 1.0f}, // lv2-1_balloon_girl_idle_0009
    {19, 996, 960, 249, 316, -80.0f, 107.0f, 1.0f}, // lv2-1_balloon_girl_idle_0010
    {19, 997, 638, 248, 316, -79.0f, 111.0332f, 1.0f}, // lv2-1_balloon_girl_idle_0011
    {19, 1286, 633, 247, 313, -76.0f, 109.9768f, 1.0f}, // lv2-1_balloon_girl_idle_0012
    {20, 1162, 622, 246, 307, -78.0f, 109.0f, 1.0f}, // lv2-1_balloon_girl_idle_0013
    {20, 1410, 620, 244, 303, -78.9836f, 109.0f, 1.0f}, // lv2-1_balloon_girl_idle_0014
    {20, 1450, 0, 235, 301, -78.0332f, 111.0f, 1.0f}, // lv2-1_balloon_girl_idle_0015
    {20, 1167, 1243, 238, 305, -82.0396f, 111.0f, 1.0f}, // lv2-1_balloon_girl_idle_0016
    {20, 1390, 931, 234, 304, -80.0f, 112.0f, 1.0f}, // lv2-1_balloon_girl_idle_0017
    {20, 1221, 0, 227, 307, -80.0f, 113.0f, 1.0f}, // lv2-1_balloon_girl_idle_0018
    {20, 710, 1565, 227, 309, -78.0f, 113.0f, 1.0f}, // lv2-1_balloon_girl_idle_0019
    {19, 1045, 0, 222, 316, -79.0f, 117.0f, 1.0f}, // lv2-1_balloon_girl_idle_0020
    {18, 1829, 970, 219, 321, -77.0f, 117.0f, 1.0f}, // lv2-1_balloon_girl_idle_0021
    {18, 1218, 655, 218, 324, -79.0f, 120.0f, 1.0f}, // lv2-1_balloon_girl_idle_0022
    {18, 0, 1005, 212, 333, -76.0f, 120.0f, 1.0f}, // lv2-1_balloon_girl_idle_0023
    {17, 791, 1041, 210, 342, -75.0f, 122.0f, 1.0f}, // lv2-1_balloon_girl_idle_0024
    {17, 1183, 1029, 200, 340, -76.0f, 122.0f, 1.0f}, // lv2-1_balloon_girl_idle_0025
    {17, 353, 714, 199, 344, -76.0f, 122.0f, 1.0f}, // lv2-1_balloon_girl_idle_0026
    {16, 1822, 732, 183, 348, -72.0f, 123.0f, 1.0f}, // lv2-1_balloon_girl_idle_0027
    {17, 1157, 343, 171, 341, -72.0f, 123.0f, 1.0f}, // lv2-1_balloon_girl_idle_0028
    {17, 1330, 343, 177, 340, -76.0f, 122.0f, 1.0f}, // lv2-1_balloon_girl_idle_0031
    {17, 857, 1385, 172, 342, -76.0f, 122.0f, 1.0f}, // lv2-1_balloon_girl_idle_0032
    {17, 430, 1431, 172, 344, -75.0f, 122.0f, 1.0f}, // lv2-1_balloon_girl_idle_0033
    {17, 518, 0, 173, 344, -76.0f, 120.0f, 1.0f}, // lv2-1_balloon_girl_idle_0034
    {16, 1846, 0, 181, 346, -79.0f, 120.0f, 1.0f}, // lv2-1_balloon_girl_idle_0035
    {17, 1003, 1029, 178, 341, -77.0f, 117.0f, 1.0f}, // lv2-1_balloon_girl_idle_0036
    {17, 952, 0, 189, 341, -79.0f, 117.0f, 1.0f}, // lv2-1_balloon_girl_idle_0037
    {17, 1385, 1361, 186, 334, -78.0f, 113.0f, 1.0f}, // lv2-1_balloon_girl_idle_0038
    {18, 449, 1339, 190, 329, -80.0f, 113.0f, 1.0f}, // lv2-1_balloon_girl_idle_0039
    {18, 902, 328, 196, 326, -80.0f, 112.0f, 1.0f}, // lv2-1_balloon_girl_idle_0040
    {18, 1119, 1309, 199, 323, -82.0f, 111.0f, 1.0f}, // lv2-1_balloon_girl_idle_0041
    {18, 515, 0, 198, 327, -78.0f, 111.0f, 1.0f}, // lv2-1_balloon_girl_idle_0042
    {18, 647, 997, 204, 326, -78.0f, 109.0f, 1.0f}, // lv2-1_balloon_girl_idle_0043
    {18, 500, 332, 201, 327, -76.0f, 109.9838f, 1.0f}, // lv2-1_balloon_girl_idle_0044
    {18, 244, 1339, 203, 329, -79.0f, 111.0f, 1.0f}, // lv2-1_balloon_girl_idle_0045
    {18, 1318, 327, 206, 324, -80.0f, 107.0f, 1.0f}, // lv2-1_balloon_girl_idle_0046
    {18, 641, 1334, 216, 326, -82.0f, 107.9751f, 1.0f}, // lv2-1_balloon_girl_idle_0047
    {18, 893, 1639, 213, 323, -79.0332f, 109.0244f, 1.0f}, // lv2-1_balloon_girl_idle_0048
    {18, 1575, 0, 216, 322, -80.0f, 111.0f, 1.0f}, // lv2-1_balloon_girl_idle_0049
    {19, 1712, 1263, 216, 313, -79.0f, 108.0f, 1.0f}, // lv2-1_balloon_girl_idle_0050
    {19, 575, 0, 216, 318, -81.0f, 109.9751f, 1.0f}, // lv2-1_balloon_girl_idle_0051
    {19, 288, 1608, 216, 319, -79.0f, 108.0f, 1.0f}, // lv2-1_balloon_girl_idle_0052
    {20, 0, 942, 222, 312, -79.9999f, 107.0f, 1.0f}, // lv2-1_balloon_girl_idle_0001
    {18, 1373, 981, 219, 322, -82.0f, 107.0f, 1.0f}, // lv2-1_balloon_girl_death_0001
    {20, 0, 1256, 221, 312, -79.0f, 107.0f, 1.0f}, // lv2-1_balloon_girl_death_0002
    {20, 730, 311, 229, 309, -82.0f, 106.9507f, 1.0f}, // lv2-1_balloon_girl_death_0003
    {20, 0, 1570, 221, 312, -79.0f, 107.0f, 1.0f}, // lv2-1_balloon_girl_death_0004
    {20, 759, 0, 229, 309, -82.0f, 106.9507f, 1.0f}, // lv2-1_balloon_girl_death_0005
    {19, 0, 0, 286, 320, -136.0f, 113.9668f, 1.0f}, // lv2-1_balloon_girl_death_0006
    {20, 927, 935, 229, 309, -82.0f, 107.0f, 1.0f}, // lv2-1_balloon_girl_death_0007
    {19, 0, 1288, 286, 319, -136.0f, 113.0f, 1.0f}, // lv2-1_balloon_girl_death_0008
    {19, 1472, 1264, 238, 313, -93.0f, 121.0332f, 1.0f}, // lv2-1_balloon_girl_death_0009
    {19, 240, 322, 285, 319, -135.0f, 113.0f, 1.0f}, // lv2-1_balloon_girl_death_0010
    {19, 1667, 632, 229, 314, -93.0f, 121.0f, 1.0f}, // lv2-1_balloon_girl_death_0011
    {17, 260, 363, 255, 349, -107.0f, 143.9507f, 1.0f}, // lv2-1_balloon_girl_death_0012
    {19, 1286, 317, 230, 314, -93.9506f, 121.0f, 1.0f}, // lv2-1_balloon_girl_death_0013
    {17, 1765, 0, 242, 339, -107.0f, 143.9506f, 1.0f}, // lv2-1_balloon_girl_death_0014
    {16, 1234, 369, 255, 365, -119.0f, 166.0f, 1.0f}, // lv2-1_balloon_girl_death_0015
    {17, 1755, 681, 242, 338, -107.0f, 143.0f, 1.0f}, // lv2-1_balloon_girl_death_0016
    {16, 980, 369, 252, 366, -119.9779f, 166.9704f, 1.0f}, // lv2-1_balloon_girl_death_0017
    {18, 0, 335, 242, 333, -107.0f, 143.9509f, 1.0f}, // lv2-1_balloon_girl_death_0018
    {16, 1151, 1560, 253, 364, -119.978f, 166.0f, 1.0f}, // lv2-1_balloon_girl_death_0019
    {16, 530, 1651, 262, 375, -133.0f, 183.0f, 1.0f}, // lv2-1_balloon_girl_death_0020
    {16, 1238, 0, 252, 365, -119.0f, 166.9707f, 1.0f}, // lv2-1_balloon_girl_death_0021
    {16, 0, 1651, 263, 376, -133.0f, 183.0f, 1.0f}, // lv2-1_balloon_girl_death_0022
    {17, 1753, 1021, 263, 337, -150.9669f, 184.0161f, 1.0f}, // lv2-1_balloon_girl_death_0023
    {16, 326, 416, 297, 403, -157.0f, 227.0f, 1.0f}, // lv2-1_balloon_girl_death_0024
    {16, 0, 416, 324, 413, -169.0f, 234.0f, 1.0f}, // lv2-1_balloon_girl_death_0025
    {15, 1663, 0, 337, 417, -173.0f, 238.0f, 1.0f}, // lv2-1_balloon_girl_death_0026
    {15, 1651, 419, 340, 416, -174.0f, 240.0f, 1.0f}, // lv2-1_balloon_girl_death_0027
    {15, 1464, 1692, 352, 356, -182.9756f, 243.0f, 1.0f}, // lv2-1_balloon_girl_death_0028
    {16, 1491, 367, 352, 363, -180.0f, 248.0f, 1.0f}, // lv2-1_balloon_girl_death_0029
    {16, 955, 1191, 354, 367, -187.0f, 251.0f, 1.0f}, // lv2-1_balloon_girl_death_0030
    {16, 881, 0, 355, 367, -192.0f, 253.0f, 1.0f}, // lv2-1_balloon_girl_death_0031
    {20, 223, 1256, 221, 312, -79.0f, 107.0f, 1.0f}, // lv2-1_balloon_pink_idle_0001
    {19, 999, 1278, 220, 315, -79.0f, 107.0f, 1.0f}, // lv2-1_balloon_pink_idle_0002
    {19, 0, 966, 222, 320, -79.0f, 107.9999f, 1.0f}, // lv2-1_balloon_pink_idle_0003
    {19, 724, 1601, 230, 317, -79.9668f, 108.0f, 1.0f}, // lv2-1_balloon_pink_idle_0004
    {20, 472, 1568, 236, 309, -81.0f, 109.0f, 1.0f}, // lv2-1_balloon_pink_idle_0005
    {18, 1764, 1300, 233, 321, -79.0f, 108.0f, 1.0f}, // lv2-1_balloon_pink_idle_0006
    {19, 0, 644, 238, 320, -80.0f, 111.0f, 1.0f}, // lv2-1_balloon_pink_idle_0007
    {18, 1521, 1305, 241, 321, -79.0f, 109.0f, 1.0f}, // lv2-1_balloon_pink_idle_0008
    {18, 1745, 647, 251, 321, -82.0f, 107.0001f, 1.0f}, // lv2-1_balloon_pink_idle_0009
    {19, 793, 0, 250, 316, -80.9504f, 107.0001f, 1.0f}, // lv2-1_balloon_pink_idle_0010
    {19, 1036, 318, 248, 316, -79.0f, 111.0f, 1.0f}, // lv2-1_balloon_pink_idle_0011
    {20, 0, 314, 248, 312, -76.9504f, 109.0f, 1.0f}, // lv2-1_balloon_pink_idle_0012
    {20, 1192, 311, 246, 307, -78.0f, 109.0f, 1.0f}, // lv2-1_balloon_pink_idle_0013
    {20, 1162, 1556, 243, 305, -78.0168f, 111.0f, 1.0f}, // lv2-1_balloon_pink_idle_0014
    {20, 1440, 309, 239, 302, -82.0399f, 111.9751f, 1.0f}, // lv2-1_balloon_pink_idle_0015
    {20, 931, 1246, 234, 308, -80.0494f, 112.0f, 1.0f}, // lv2-1_balloon_pink_idle_0016
    {15, 1787, 966, 232, 306, -80.0f, 113.0f, 1.0f}, // lv2-1_balloon_pink_idle_0017
    {20, 939, 1556, 221, 307, -78.0f, 113.0496f, 1.0f}, // lv2-1_balloon_pink_idle_0018
    {19, 1718, 948, 228, 313, -79.0f, 117.0f, 1.0f}, // lv2-1_balloon_pink_idle_0019
    {19, 775, 963, 219, 317, -77.0f, 117.0f, 1.0f}, // lv2-1_balloon_pink_idle_0020
    {18, 470, 1670, 218, 326, -79.0f, 120.0f, 1.0f}, // lv2-1_balloon_pink_idle_0021
    {18, 1154, 0, 211, 325, -76.0f, 120.0f, 1.0f}, // lv2-1_balloon_pink_idle_0022
    {17, 1031, 1714, 210, 334, -75.9751f, 122.0f, 1.0f}, // lv2-1_balloon_pink_idle_0023
    {17, 946, 343, 209, 341, -76.0f, 122.0f, 1.0f}, // lv2-1_balloon_pink_idle_0024
    {17, 1239, 686, 200, 340, -76.0f, 122.0f, 1.0f}, // lv2-1_balloon_pink_idle_0025
    {17, 249, 1084, 195, 345, -72.0f, 123.0002f, 1.0f}, // lv2-1_balloon_pink_idle_0026
    {15, 1818, 1689, 186, 351, -75.0f, 126.0f, 1.0f}, // lv2-1_balloon_pink_idle_0027
    {17, 517, 350, 174, 344, -75.0f, 126.0f, 1.0f}, // lv2-1_balloon_pink_idle_0028
    {16, 1845, 365, 182, 347, -75.0f, 126.0f, 1.0f}, // lv2-1_balloon_pink_idle_0029
    {17, 1543, 1699, 176, 337, -72.0f, 123.0f, 1.0f}, // lv2-1_balloon_pink_idle_0030
    {17, 1334, 0, 175, 340, -76.0f, 122.0f, 1.0f}, // lv2-1_balloon_pink_idle_0031
    {17, 619, 1041, 170, 343, -76.0f, 122.0f, 1.0f}, // lv2-1_balloon_pink_idle_0032
    {17, 446, 1060, 171, 344, -75.0f, 122.0f, 1.0f}, // lv2-1_balloon_pink_idle_0033
    {17, 255, 1431, 173, 344, -76.0f, 120.0f, 1.0f}, // lv2-1_balloon_pink_idle_0034
    {16, 1826, 1082, 181, 346, -79.0f, 120.0f, 1.0f}, // lv2-1_balloon_pink_idle_0035
    {17, 1060, 686, 177, 341, -77.0f, 117.0f, 1.0f}, // lv2-1_balloon_pink_idle_0036
    {17, 1143, 0, 189, 341, -79.0f, 117.0f, 1.0f}, // lv2-1_balloon_pink_idle_0037
    {17, 1721, 1699, 186, 334, -78.0f, 113.0f, 1.0f}, // lv2-1_balloon_pink_idle_0038
    {18, 455, 1003, 190, 329, -80.0f, 113.0f, 1.0f}, // lv2-1_balloon_pink_idle_0039
    {18, 956, 0, 196, 326, -80.0f, 112.0f, 1.0f}, // lv2-1_balloon_pink_idle_0040
    {18, 1320, 1309, 199, 323, -82.0f, 111.0f, 1.0f}, // lv2-1_balloon_pink_idle_0041
    {18, 703, 329, 197, 327, -78.0f, 111.0f, 1.0f}, // lv2-1_balloon_pink_idle_0042
    {18, 763, 658, 204, 326, -78.0f, 109.0f, 1.0f}, // lv2-1_balloon_pink_idle_0043
    {18, 690, 1662, 201, 325, -76.0f, 109.0f, 1.0f}, // lv2-1_balloon_pink_idle_0044
    {18, 265, 1670, 203, 329, -79.0f, 111.0f, 1.0f}, // lv2-1_balloon_pink_idle_0045
    {18, 1367, 0, 206, 324, -80.0f, 107.0f, 1.0f}, // lv2-1_balloon_pink_idle_0046
    {18, 1100, 328, 216, 325, -82.0f, 107.0f, 1.0f}, // lv2-1_balloon_pink_idle_0047
    {18, 1108, 1639, 213, 323, -79.0f, 109.0f, 1.0f}, // lv2-1_balloon_pink_idle_0048
    {18, 1526, 326, 217, 322, -80.9999f, 111.0f, 1.0f}, // lv2-1_balloon_pink_idle_0049
    {19, 1712, 1578, 216, 313, -79.0f, 108.0f, 1.0f}, // lv2-1_balloon_pink_idle_0050
    {19, 779, 641, 216, 317, -81.0f, 109.0f, 1.0f}, // lv2-1_balloon_pink_idle_0051
    {19, 506, 1608, 216, 319, -79.0001f, 108.0f, 1.0f}, // lv2-1_balloon_pink_idle_0052
    {18, 1438, 653, 219, 322, -82.0f, 107.0f, 1.0f}, // lv2-1_balloon_pink_death_0001
    {20, 224, 942, 221, 312, -79.0f, 107.0f, 1.0f}, // lv2-1_balloon_pink_death_0002
    {20, 931, 622, 229, 309, -82.0f, 107.0f, 1.0f}, // lv2-1_balloon_pink_death_0003
    {20, 248, 628, 221, 312, -79.0f, 107.0f, 1.0f}, // lv2-1_balloon_pink_death_0004
    {20, 961, 311, 229, 309, -82.0f, 107.0f, 1.0f}, // lv2-1_balloon_pink_death_0005
    {19, 224, 966, 286, 319, -136.0f, 112.9668f, 1.0f}, // lv2-1_balloon_pink_death_0006
    {20, 990, 0, 229, 309, -82.0f, 107.0f, 1.0f}, // lv2-1_balloon_pink_death_0007
    {19, 288, 0, 285, 319, -135.0f, 113.0f, 1.0f}, // lv2-1_balloon_pink_death_0008
    {19, 1478, 948, 238, 313, -93.0f, 121.0f, 1.0f}, // lv2-1_balloon_pink_death_0009
    {19, 0, 1609, 286, 319, -136.0f, 112.9668f, 1.0f}, // lv2-1_balloon_pink_death_0010
    {19, 1269, 0, 229, 315, -93.0f, 121.0f, 1.0f}, // lv2-1_balloon_pink_death_0011
    {17, 261, 0, 255, 348, -107.0f, 143.0f, 1.0f}, // lv2-1_balloon_pink_death_0012
    {19, 1247, 948, 229, 314, -93.0f, 121.0f, 1.0f}, // lv2-1_balloon_pink_death_0013
    {17, 1509, 682, 242, 338, -107.0f, 143.0f, 1.0f}, // lv2-1_balloon_pink_death_0014
    {16, 957, 743, 256, 366, -119.978f, 166.9707f, 1.0f}, // lv2-1_balloon_pink_death_0015
    {17, 1511, 341, 242, 339, -107.0f, 143.9508f, 1.0f}, // lv2-1_balloon_pink_death_0016
    {16, 1215, 737, 251, 366, -119.0f, 166.0f, 1.0f}, // lv2-1_balloon_pink_death_0017
    {18, 0, 1340, 242, 332, -107.0f, 143.0f, 1.0f}, // lv2-1_balloon_pink_death_0018
    {16, 1406, 1471, 252, 363, -119.0f, 166.0f, 1.0f}, // lv2-1_balloon_pink_death_0019
    {16, 342, 0, 262, 375, -133.0f, 183.0001f, 1.0f}, // lv2-1_balloon_pink_death_0020
    {16, 1311, 1105, 252, 364, -119.0f, 166.0f, 1.0f}, // lv2-1_balloon_pink_death_0021
    {16, 265, 1651, 263, 376, -133.0f, 183.0f, 1.0f}, // lv2-1_balloon_pink_death_0022
    {17, 1705, 1360, 262, 337, -150.0f, 184.016f, 1.0f}, // lv2-1_balloon_pink_death_0023
    {16, 0, 1246, 298, 403, -157.9998f, 227.0f, 1.0f}, // lv2-1_balloon_pink_death_0024
    {16, 0, 831, 324, 413, -169.0f, 234.0f, 1.0f}, // lv2-1_balloon_pink_death_0025
    {15, 1382, 1274, 337, 416, -173.0493f, 237.0f, 1.0f}, // lv2-1_balloon_pink_death_0026
    {15, 701, 1382, 340, 416, -174.0f, 240.0f, 1.0f}, // lv2-1_balloon_pink_death_0027
    {17, 0, 726, 351, 356, -182.0f, 243.0f, 1.0f}, // lv2-1_balloon_pink_death_0028
    {16, 1492, 0, 352, 363, -180.0f, 248.0f, 1.0f}, // lv2-1_balloon_pink_death_0029
    {16, 601, 821, 354, 368, -187.0f, 252.0f, 1.0f}, // lv2-1_balloon_pink_death_0030
    {16, 794, 1563, 355, 367, -192.0f, 253.0f, 1.0f}, // lv2-1_balloon_pink_death_0031
    {20, 0, 628, 246, 312, -77.0f, 101.9509f, 1.0f}, // lv2-1_balloon_boy_idle_0002
    {20, 250, 314, 250, 310, -77.0f, 101.0f, 1.0f}, // lv2-1_balloon_boy_idle_0003
    {19, 1178, 1595, 250, 314, -78.0f, 101.0f, 1.0f}, // lv2-1_balloon_boy_idle_0004
    {19, 527, 321, 252, 318, -77.9504f, 101.0f, 1.0f}, // lv2-1_balloon_boy_idle_0005
    {19, 512, 1282, 254, 317, -77.9668f, 101.0f, 1.0f}, // lv2-1_balloon_boy_idle_0006
    {18, 859, 1313, 258, 324, -76.0f, 103.0f, 1.0f}, // lv2-1_balloon_boy_idle_0007
    {18, 853, 986, 260, 325, -76.0f, 104.0f, 1.0f}, // lv2-1_balloon_boy_idle_0008
    {18, 499, 668, 262, 327, -78.0f, 104.0f, 1.0f}, // lv2-1_balloon_boy_idle_0009
    {18, 257, 0, 256, 330, -75.0f, 105.0f, 1.0f}, // lv2-1_balloon_boy_idle_0010
    {18, 0, 0, 255, 333, -76.0f, 105.0f, 1.0f}, // lv2-1_balloon_boy_idle_0011
    {17, 1282, 1699, 259, 337, -73.9999f, 107.0f, 1.0f}, // lv2-1_balloon_boy_idle_0012
    {17, 1755, 341, 259, 338, -74.0f, 106.0f, 1.0f}, // lv2-1_balloon_boy_idle_0013
    {17, 693, 0, 257, 341, -76.0f, 107.0f, 1.0f}, // lv2-1_balloon_boy_idle_0014
    {17, 693, 343, 251, 341, -74.0f, 107.0002f, 1.0f}, // lv2-1_balloon_boy_idle_0015
    {17, 0, 1084, 247, 347, -73.9668f, 109.0f, 1.0f}, // lv2-1_balloon_boy_idle_0016
    {17, 1031, 1372, 249, 340, -72.9504f, 107.0f, 1.0f}, // lv2-1_balloon_boy_idle_0017
    {17, 604, 1406, 251, 343, -72.0f, 108.0001f, 1.0f}, // lv2-1_balloon_boy_idle_0018
    {17, 0, 1433, 253, 345, -72.0f, 108.0f, 1.0f}, // lv2-1_balloon_boy_idle_0019
    {17, 808, 686, 250, 341, -72.0f, 107.0f, 1.0f}, // lv2-1_balloon_boy_idle_0020
    {17, 1511, 0, 252, 339, -73.0f, 109.0496f, 1.0f}, // lv2-1_balloon_boy_idle_0021
    {18, 244, 335, 254, 331, -74.0f, 107.0f, 1.0f}, // lv2-1_balloon_boy_idle_0022
    {18, 241, 670, 256, 331, -76.0f, 107.0f, 1.0f}, // lv2-1_balloon_boy_idle_0023
    {18, 0, 1674, 263, 329, -74.0f, 106.0f, 1.0f}, // lv2-1_balloon_boy_idle_0024
    {18, 1115, 983, 256, 324, -73.0f, 107.0f, 1.0f}, // lv2-1_balloon_boy_idle_0025
    {18, 1745, 324, 267, 321, -76.0f, 105.0f, 1.0f}, // lv2-1_balloon_boy_idle_0026
    {19, 512, 643, 265, 318, -75.0f, 105.0f, 1.0f}, // lv2-1_balloon_boy_idle_0027
    {19, 240, 643, 270, 319, -78.9999f, 104.9999f, 1.0f}, // lv2-1_balloon_boy_idle_0028
    {19, 512, 963, 261, 317, -76.0f, 104.0f, 1.0f}, // lv2-1_balloon_boy_idle_0029
    {18, 969, 656, 247, 325, -76.0f, 103.0f, 1.0f}, // lv2-1_balloon_boy_idle_0030
    {19, 781, 320, 253, 316, -77.9507f, 101.9509f, 1.0f}, // lv2-1_balloon_boy_idle_0031
    {20, 0, 0, 269, 312, -77.0732f, 101.0f, 1.0f}, // lv2-1_balloon_boy_idle_0032
    {19, 1221, 1278, 249, 314, -78.0f, 101.9506f, 1.0f}, // lv2-1_balloon_boy_idle_0033
    {20, 271, 0, 247, 310, -77.0f, 101.0f, 1.0f}, // lv2-1_balloon_boy_idle_0034
    {20, 223, 1570, 247, 310, -77.0f, 101.0f, 1.0f}, // lv2-1_balloon_boy_idle_0001
    {15, 2002, 96, 44, 32, -21.5f, 13.5f, 1.0f}, // blimp_enemy_bullet_a_0001_0
    {15, 2013, 469, 34, 34, -16.5f, 15.5f, 1.0f}, // blimp_enemy_bullet_a_0002
    {15, 2013, 172, 29, 39, -12.5f, 20.5f, 1.0f}, // blimp_enemy_bullet_a_0003
    {15, 2013, 364, 35, 34, -13.5f, 18.5f, 1.0f}, // blimp_enemy_bullet_a_0004
    {15, 2006, 1855, 40, 28, -15.5f, 14.5f, 1.0f}, // blimp_enemy_bullet_a_0005
    {15, 2013, 435, 35, 32, -13.5f, 16.5f, 1.0f}, // blimp_enemy_bullet_a_0006
    {15, 2013, 130, 32, 40, -11.5f, 23.5f, 1.0f}, // blimp_enemy_bullet_a_0007
    {15, 2013, 400, 35, 33, -15.5f, 17.5f, 1.0f}, // blimp_enemy_bullet_a_0008
    {15, 2013, 0, 35, 47, -18.5f, 21.5f, 1.0f}, // blimp_enemy_bullet_b_0001
    {15, 2006, 1926, 39, 37, -17.5f, 14.5f, 1.0f}, // blimp_enemy_bullet_b_0002
    {15, 2006, 1965, 38, 38, -16.5f, 17.5f, 1.0f}, // blimp_enemy_bullet_b_0003
    {15, 2013, 49, 29, 45, -12.5f, 21.5f, 1.0f}, // blimp_enemy_bullet_b_0004
    {15, 2006, 1733, 40, 40, -21.5f, 18.5f, 1.0f}, // blimp_enemy_bullet_b_0005
    {15, 2006, 1775, 40, 38, -21.5f, 18.5f, 1.0f}, // blimp_enemy_bullet_b_0006
    {15, 1525, 928, 43, 36, -21.5f, 14.5f, 1.0f}, // blimp_enemy_bullet_c_0001
    {15, 2006, 1815, 40, 38, -18.5f, 15.5f, 1.0f}, // blimp_enemy_bullet_c_0002
    {15, 2006, 2005, 37, 38, -15.5f, 18.5f, 1.0f}, // blimp_enemy_bullet_c_0003
    {15, 2002, 289, 37, 36, -13.5f, 16.5f, 1.0f}, // blimp_enemy_bullet_c_0004
    {15, 2002, 213, 38, 34, -15.5f, 13.5f, 1.0f}, // blimp_enemy_bullet_c_0005
    {15, 1570, 928, 39, 34, -16.5f, 13.5f, 1.0f}, // blimp_enemy_bullet_c_0006
    {15, 2006, 1885, 39, 39, -19.5f, 17.5f, 1.0f}, // blimp_enemy_bullet_c_0007_0
    {15, 2013, 249, 33, 38, -16.5f, 16.5f, 1.0f}, // blimp_enemy_bullet_c_0008
    {15, 2006, 1689, 38, 42, -19.5f, 21.5f, 1.0f}, // blimp_enemy_bullet_c_0009
    {15, 2013, 327, 35, 35, -16.5f, 18.5f, 1.0f}, // blimp_enemy_bullet_c_0010
    {23, 834, 1916, 61, 118, -24.4999f, 63.0f, 1.0f}, // lv2-1_plank_platform_target_boil_0001
    {23, 1973, 1867, 62, 118, -24.5f, 63.0f, 1.0f}, // lv2-1_plank_platform_target_boil_0002
    {24, 1986, 254, 61, 117, -22.5f, 62.0f, 1.0f}, // lv2-1_plank_platform_target_boil_0003
    {23, 2006, 1556, 29, 116, -12.5f, 61.0f, 1.0f}, // lv2-1_plank_platform_target_spin_0001
    {24, 1594, 314, 65, 117, -24.5f, 62.0f, 1.0f}, // lv2-1_plank_platform_target_spin_0002
    {24, 1795, 1341, 101, 117, -41.5f, 60.0f, 1.0f}, // lv2-1_plank_platform_target_spin_0003
    {25, 1079, 118, 111, 117, -44.5f, 59.0f, 1.0f}, // lv2-1_plank_platform_target_spin_0004
    {24, 1795, 1460, 103, 115, -46.5f, 60.0f, 1.0f}, // lv2-1_plank_platform_target_spin_0005
    {24, 1963, 1876, 81, 117, -31.5f, 61.0f, 1.0f}, // lv2-1_plank_platform_target_spin_0006
    {24, 1594, 433, 70, 116, -25.5f, 61.0f, 1.0f}, // lv2-1_plank_platform_target_spin_0007
    {24, 1594, 551, 69, 115, -27.4999f, 58.0f, 1.0f}, // lv2-1_plank_platform_target_spin_0008
    {24, 604, 0, 59, 729, -31.5f, 376.0f, 1.0f}, // lv2-1_plank_platform_pole_boil_0001
    {24, 481, 0, 59, 760, -30.5f, 376.0f, 1.0f}, // lv2-1_plank_platform_pole_boil_0002
    {24, 542, 0, 60, 747, -30.5f, 376.0f, 1.0f}, // lv2-1_plank_platform_pole_boil_0003
    {23, 285, 1956, 278, 59, -119.0f, 147.5f, 1.0f}, // lv2-1_plank_platform_boil_0001
    {23, 0, 1956, 283, 58, -123.0f, 147.5f, 1.0f}, // lv2-1_plank_platform_boil_0002
    {23, 1456, 1803, 273, 59, -118.0f, 147.5f, 1.0f}, // lv2-1_plank_platform_boil_0003
    {23, 1456, 1864, 261, 61, -106.0f, 140.5f, 1.0f}, // lv2-1_plank_platform_drop_0001
    {23, 565, 1916, 267, 76, -112.0f, 133.5f, 1.0f}, // lv2-1_plank_platform_drop_0002
    {23, 1719, 1867, 252, 137, -105.0f, 128.5f, 1.0f}, // lv2-1_plank_platform_drop_0003
    {24, 1260, 842, 230, 239, -120.0f, 109.5f, 1.0f}, // lv2-1_plank_platform_drop_0004
    {24, 1068, 0, 181, 269, -135.0f, 118.5f, 1.0f}, // lv2-1_plank_platform_drop_0006
    {24, 1900, 254, 84, 250, -121.0f, 100.5f, 1.0f}, // lv2-1_plank_platform_drop_0007
    {24, 771, 1750, 98, 253, -123.0f, 107.4506f, 1.0f}, // lv2-1_plank_platform_drop_0008
    {23, 1938, 269, 107, 253, -122.0f, 107.5f, 1.0f}, // lv2-1_plank_platform_drop_0009
    {24, 1900, 0, 114, 252, -124.0f, 110.5f, 1.0f}, // lv2-1_plank_platform_drop_0010
    {24, 701, 1750, 68, 262, -125.0f, 111.5229f, 1.0f}, // lv2-1_plank_platform_drop_0011
    {24, 454, 1750, 181, 267, -134.9504f, 115.5f, 1.0f}, // lv2-1_plank_platform_down_boil_0001
    {23, 1938, 0, 62, 267, -134.0f, 113.5f, 1.0f}, // lv2-1_plank_platform_down_boil_0002
    {24, 637, 1750, 62, 266, -135.0f, 111.5f, 1.0f}, // lv2-1_plank_platform_down_boil_0003
    {24, 1260, 1083, 187, 239, -112.9999f, 111.5f, 1.0f}, // lv2-1_plank_platform_drop_0012
    {24, 871, 1615, 247, 183, -108.0494f, 125.5f, 1.0f}, // lv2-1_plank_platform_drop_0013
    {13, 1865, 1369, 151, 155, -71.5f, 84.0f, 1.0f}, // lv2-1_plank_platform_fx_0001
    {14, 0, 1092, 196, 206, -90.5f, 109.0f, 1.0f}, // lv2-1_plank_platform_fx_0002
    {13, 1612, 1161, 240, 245, -105.5f, 127.0f, 1.0f}, // lv2-1_plank_platform_fx_0003
    {13, 1327, 1161, 283, 277, -136.4792f, 145.0f, 1.0f}, // lv2-1_plank_platform_fx_0004
    {14, 0, 796, 294, 294, -143.4998f, 150.0f, 1.0f}, // lv2-1_plank_platform_fx_0005
    {24, 258, 1042, 30, 957, 36.0f, 478.0f, 1.0f}, // lv2-1_pole_guy_rope_right_boil_0001
    {24, 226, 1042, 30, 960, 36.0f, 480.0f, 1.0f}, // lv2-1_pole_guy_rope_right_boil_0002
    {24, 193, 1042, 31, 962, 36.0f, 482.0f, 1.0f}, // lv2-1_pole_guy_rope_right_boil_0003
    {24, 390, 952, 30, 945, -63.0f, 475.0f, 1.0f}, // lv2-1_pole_guy_rope_left_boil_0001
    {24, 422, 952, 30, 945, -62.0f, 475.0f, 1.0f}, // lv2-1_pole_guy_rope_left_boil_0002
    {24, 259, 0, 31, 953, -63.0f, 482.0f, 1.0f}, // lv2-1_pole_guy_rope_left_boil_0003
    {24, 1297, 466, 130, 150, -57.4504f, 76.4917f, 1.0f}, // lv2-1_pole_guy_idle_0001
    {24, 1297, 314, 133, 150, -61.5f, 80.5f, 1.0f}, // lv2-1_pole_guy_idle_0002
    {24, 1591, 1298, 133, 155, -60.5f, 84.5f, 1.0f}, // lv2-1_pole_guy_idle_0003
    {24, 1902, 1069, 132, 162, -59.5f, 89.5f, 1.0f}, // lv2-1_pole_guy_idle_0004
    {24, 1902, 1233, 130, 160, -58.5f, 85.5f, 1.0f}, // lv2-1_pole_guy_idle_0005
    {24, 1667, 1027, 132, 157, -58.5f, 82.5f, 1.0f}, // lv2-1_pole_guy_idle_0006
    {24, 1726, 1186, 133, 153, -60.5f, 81.5f, 1.0f}, // lv2-1_pole_guy_idle_0007
    {24, 1828, 1876, 133, 157, -59.5f, 84.5002f, 1.0f}, // lv2-1_pole_guy_idle_0008
    {24, 1902, 1556, 132, 158, -58.5f, 84.5f, 1.0f}, // lv2-1_pole_guy_idle_0009
    {24, 1902, 1716, 131, 158, -57.5f, 87.5f, 1.0f}, // lv2-1_pole_guy_idle_0010
    {24, 1902, 905, 133, 162, -59.5f, 92.5f, 1.0f}, // lv2-1_pole_guy_idle_0011
    {24, 1902, 1395, 132, 159, -59.5f, 87.5f, 1.0f}, // lv2-1_pole_guy_idle_0012
    {23, 448, 1916, 34, 38, 37.5f, 27.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0001
    {23, 1927, 2006, 33, 39, 37.5f, 29.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0002
    {23, 2006, 1756, 31, 38, 40.5f, 28.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0003
    {23, 484, 1916, 34, 38, 37.5f, 28.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0004
    {23, 1855, 2006, 34, 39, 36.5f, 30.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0005
    {23, 1712, 2006, 34, 40, 38.5f, 28.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0006
    {23, 1891, 2006, 34, 39, 37.5f, 29.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0007
    {23, 2006, 1715, 30, 39, 40.5f, 28.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0008
    {23, 2006, 1796, 34, 37, 38.5f, 28.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0009
    {23, 2002, 0, 34, 37, 38.5f, 29.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0010
    {23, 1748, 2006, 34, 40, 38.5f, 29.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0011
    {23, 411, 1916, 35, 38, 36.5f, 28.5f, 1.0f}, // lv2-1_pole_guy_idle_hand_top_0012
    {24, 1297, 632, 132, 201, -59.5f, 105.5f, 1.0f}, // lv2-1_pole_guy_fall_0001
    {24, 1667, 830, 132, 195, -59.4998f, 101.5f, 1.0f}, // lv2-1_pole_guy_fall_0002
    {24, 1695, 1793, 131, 177, -60.5f, 95.5002f, 1.0f}, // lv2-1_pole_guy_fall_0003
    {24, 1768, 1606, 132, 168, -59.5f, 89.5f, 1.0f}, // lv2-1_pole_guy_fall_0004
    {23, 520, 1916, 34, 38, 38.5f, 45.5f, 1.0f}, // lv2-1_pole_guy_fall_hand_top_0001
    {23, 1820, 2006, 33, 40, 37.5f, 41.5f, 1.0f}, // lv2-1_pole_guy_fall_hand_top_0002
    {23, 2006, 1674, 32, 39, 38.5f, 35.5f, 1.0f}, // lv2-1_pole_guy_fall_hand_top_0003
    {23, 1784, 2006, 34, 40, 38.5f, 32.5f, 1.0f}, // lv2-1_pole_guy_fall_hand_top_0004
    {24, 481, 762, 160, 184, -81.5f, 82.5f, 1.0f}, // lv2-1_pole_guy_death_0001
    {24, 1603, 1606, 163, 185, -82.5f, 89.5f, 1.0f}, // lv2-1_pole_guy_death_0002
    {24, 1534, 1795, 159, 190, -78.5f, 88.5f, 1.0f}, // lv2-1_pole_guy_death_0003
    {24, 1365, 1795, 167, 194, -82.5f, 93.5f, 1.0f}, // lv2-1_pole_guy_death_0004
    {24, 1431, 632, 161, 200, -78.5f, 99.5f, 1.0f}, // lv2-1_pole_guy_death_0005
    {24, 1873, 506, 167, 199, -80.5f, 98.5f, 1.0f}, // lv2-1_pole_guy_death_0006
    {24, 1842, 707, 171, 196, -84.5f, 97.5f, 1.0f}, // lv2-1_pole_guy_death_0007
    {24, 1492, 834, 173, 194, -85.5f, 93.5f, 1.0f}, // lv2-1_pole_guy_death_0008
    {24, 1667, 632, 173, 196, -83.5f, 95.5f, 1.0f}, // lv2-1_pole_guy_death_0009
    {24, 290, 955, 98, 952, -50.5f, 473.5f, 1.0f}, // lv2-1_cannon_board_boil_0001
    {24, 292, 0, 93, 950, -45.5f, 474.5f, 1.0f}, // lv2-1_cannon_board_boil_0002
    {24, 387, 0, 92, 950, -45.5f, 474.5f, 1.0f}, // lv2-1_cannon_board_boil_0003
    {24, 871, 1800, 246, 133, -118.5f, 67.0f, 1.0f}, // lv2-1_cannon_droop_0001
    {24, 290, 1909, 148, 120, -84.0f, 57.0001f, 1.0f}, // lv2-1_cannon_suction_backer_boil_0001
    {24, 1429, 466, 147, 121, -84.0f, 56.0f, 1.0f}, // lv2-1_cannon_suction_backer_boil_0002
    {24, 1432, 314, 142, 120, -82.0f, 59.0f, 1.0f}, // lv2-1_cannon_suction_backer_boil_0003
    {24, 855, 1352, 248, 130, -120.5f, 66.0f, 1.0f}, // lv2-1_cannon_shoot_0001
    {24, 1667, 475, 204, 155, -75.5f, 81.0f, 1.0f}, // lv2-1_cannon_shoot_0002
    {24, 1667, 314, 215, 159, -86.5f, 83.0f, 1.0f}, // lv2-1_cannon_shoot_0003
    {24, 1589, 1456, 204, 148, -75.5f, 77.0f, 1.0f}, // lv2-1_cannon_shoot_0004
    {24, 1364, 1456, 223, 131, -94.5f, 68.0f, 1.0f}, // lv2-1_cannon_shoot_0005
    {24, 1350, 1324, 239, 130, -111.5f, 68.0f, 1.0f}, // lv2-1_cannon_shoot_0006
    {24, 855, 1484, 248, 129, -119.5f, 67.0f, 1.0f}, // lv2-1_cannon_droop_0002
    {24, 1119, 1800, 244, 131, -115.5f, 68.0f, 1.0f}, // lv2-1_cannon_droop_0003
    {24, 1120, 1644, 240, 145, -112.5f, 69.0f, 1.0f}, // lv2-1_cannon_droop_0004
    {24, 1105, 1352, 243, 141, -115.5f, 67.0f, 1.0f}, // lv2-1_cannon_droop_0005
    {24, 1120, 1495, 242, 147, -113.4668f, 66.0249f, 1.0f}, // lv2-1_cannon_droop_0006
    {24, 1362, 1644, 239, 149, -110.5f, 65.0f, 1.0f}, // lv2-1_cannon_droop_0007
    {24, 833, 842, 95, 92, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_001
    {25, 1857, 96, 91, 90, -47.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_002
    {25, 1627, 282, 93, 91, -48.0159f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_003
    {24, 1801, 905, 93, 95, -48.0f, 47.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_004
    {25, 1692, 468, 92, 89, -48.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_005
    {25, 1660, 559, 92, 86, -48.0f, 43.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_006
    {25, 1277, 488, 88, 87, -46.0f, 43.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_007
    {25, 1942, 562, 91, 90, -47.0f, 44.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_008
    {24, 930, 842, 95, 92, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_009
    {25, 723, 237, 91, 90, -47.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_0010
    {25, 1692, 375, 92, 91, -48.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_0011
    {24, 1801, 1002, 93, 95, -48.0f, 47.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_0012
    {25, 1566, 470, 92, 89, -48.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_0013
    {25, 1754, 562, 92, 86, -48.0f, 43.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_0014
    {25, 1459, 486, 88, 87, -46.0f, 43.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_0015
    {25, 598, 238, 91, 90, -47.0f, 44.0f, 1.0f}, // lv2-1_cannon_projectile_one_b_0016
    {25, 1665, 0, 93, 94, -48.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0001
    {25, 1192, 211, 92, 93, -48.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0002
    {25, 1836, 284, 89, 93, -46.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0003
    {25, 1531, 205, 94, 89, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0004
    {25, 1192, 119, 94, 90, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0005
    {25, 1950, 0, 94, 92, -49.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0006
    {25, 1002, 237, 89, 91, -46.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0007
    {25, 1510, 296, 89, 93, -46.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0008
    {25, 1760, 0, 93, 94, -48.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0009
    {25, 1950, 94, 92, 94, -47.9668f, 46.9668f, 1.0f}, // lv2-1_cannon_projectile_two_a_0010
    {25, 1927, 285, 89, 93, -46.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0011
    {25, 1550, 112, 94, 91, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0012
    {25, 1761, 96, 94, 90, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0013
    {25, 1435, 113, 94, 91, -49.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0014
    {25, 1368, 486, 89, 89, -46.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0015
    {25, 1384, 297, 89, 93, -46.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_two_a_0016
    {24, 1027, 842, 95, 92, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0001
    {25, 816, 237, 91, 90, -46.9998f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0002
    {25, 1786, 379, 92, 91, -48.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0003
    {24, 643, 842, 93, 95, -48.0f, 47.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0004
    {25, 1880, 380, 92, 89, -48.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0005
    {25, 1848, 562, 92, 86, -48.0f, 43.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0006
    {25, 1549, 561, 88, 87, -46.0f, 43.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0007
    {25, 1093, 237, 91, 89, -47.0f, 44.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0008
    {24, 1124, 842, 95, 92, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0009
    {25, 909, 237, 91, 90, -47.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0010
    {25, 1377, 392, 92, 92, -48.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0011
    {24, 738, 842, 93, 95, -48.0f, 47.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0012
    {25, 1880, 471, 92, 89, -48.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0013
    {25, 1786, 472, 92, 88, -48.0f, 43.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0014
    {25, 1459, 575, 88, 87, -46.0f, 43.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0015
    {25, 1184, 399, 91, 88, -47.0f, 44.0f, 1.0f}, // lv2-1_cannon_projectile_two_b_0016
    {25, 725, 0, 117, 117, -61.0137f, 58.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0001
    {25, 486, 119, 118, 116, -62.0f, 57.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0002
    {25, 963, 118, 114, 117, -60.0f, 57.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0003
    {25, 241, 239, 118, 114, -62.0f, 56.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0004
    {25, 242, 120, 118, 117, -62.0f, 59.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0005
    {25, 0, 120, 119, 118, -62.0f, 59.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0006
    {25, 606, 120, 115, 116, -60.0f, 56.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0007
    {25, 725, 119, 116, 116, -60.0f, 58.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0008
    {25, 121, 238, 118, 117, -61.0137f, 58.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0009
    {25, 121, 120, 119, 116, -62.0f, 57.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0010
    {25, 1201, 0, 115, 117, -60.0f, 57.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0011
    {25, 0, 240, 118, 117, -62.0f, 57.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0012
    {25, 486, 0, 118, 117, -62.0f, 59.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0013
    {25, 123, 0, 120, 118, -62.0f, 59.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0014
    {25, 1318, 0, 115, 114, -60.0f, 56.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0015
    {25, 843, 119, 115, 116, -60.0f, 57.0f, 1.0f}, // lv2-1_cannon_projectile_pink_a_0016
    {25, 0, 0, 121, 118, -63.0f, 57.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0001
    {25, 963, 0, 117, 116, -60.0151f, 56.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0002
    {25, 362, 122, 116, 118, -60.0f, 57.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0003
    {25, 367, 0, 117, 120, -60.9504f, 59.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0004
    {24, 1119, 1933, 118, 115, -62.0f, 58.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0005
    {25, 480, 237, 116, 112, -61.0f, 55.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0006
    {25, 1435, 0, 113, 111, -59.0f, 55.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0007
    {24, 871, 1935, 116, 113, -60.0f, 56.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0008
    {25, 245, 0, 120, 118, -63.0f, 57.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0009
    {25, 844, 0, 117, 117, -60.0f, 57.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0010
    {25, 1082, 0, 117, 116, -61.0f, 57.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0011
    {25, 606, 0, 117, 118, -61.0f, 59.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0012
    {24, 1239, 1933, 118, 115, -62.0f, 58.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0013
    {25, 361, 242, 116, 111, -61.0299f, 55.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0014
    {25, 1550, 0, 113, 110, -59.0f, 55.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0015
    {24, 989, 1935, 116, 113, -60.0f, 56.0f, 1.0f}, // lv2-1_cannon_projectile_pink_b_0016
    {25, 1857, 190, 93, 92, -48.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0001
    {25, 1952, 190, 92, 93, -48.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0002
    {25, 1186, 306, 89, 91, -46.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0003
    {25, 1414, 206, 94, 89, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0004
    {25, 1761, 188, 94, 90, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0005
    {25, 1665, 96, 94, 92, -49.0f, 46.9999f, 1.0f}, // lv2-1_cannon_projectile_one_a_0006
    {25, 1093, 328, 89, 91, -46.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0007
    {25, 1286, 300, 89, 93, -46.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0008
    {25, 1855, 0, 93, 94, -48.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0009
    {25, 1742, 280, 92, 93, -48.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0010
    {25, 1601, 375, 89, 93, -46.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0011
    {25, 1288, 209, 94, 89, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0012
    {25, 1646, 190, 94, 90, -49.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0013
    {25, 1318, 116, 94, 91, -49.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0014
    {25, 1277, 395, 89, 91, -46.0f, 45.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0015
    {25, 1475, 391, 89, 93, -46.0f, 46.0f, 1.0f}, // lv2-1_cannon_projectile_one_a_0016
    {24, 1828, 1776, 72, 65, -33.0f, 30.0f, 1.0f}, // lv2-1_cannon_projectile_lines_0001
    {23, 1973, 1987, 56, 58, -28.0f, 26.0f, 1.0f}, // lv2-1_cannon_projectile_lines_0002
    {23, 565, 1994, 70, 53, -34.0f, 28.0f, 1.0f}, // lv2-1_cannon_projectile_lines_0003
    {37, 1292, 683, 465, 677, -260.0f, 246.5333f, 1.0f}, // lv2-1_arcade_machine_idle_0001
    {37, 901, 1362, 434, 671, -224.0f, 247.5f, 1.0f}, // lv2-1_arcade_machine_idle_0002
    {37, 867, 0, 423, 684, -214.0f, 256.5f, 1.0f}, // lv2-1_arcade_machine_idle_0003
    {37, 0, 0, 422, 695, -212.9368f, 261.5f, 1.0f}, // lv2-1_arcade_machine_idle_0004
    {36, 0, 1175, 419, 708, -213.0f, 279.5f, 1.0f}, // lv2-1_arcade_machine_idle_0005
    {36, 1553, 0, 420, 722, -207.0f, 290.5f, 1.0f}, // lv2-1_arcade_machine_idle_0006
    {36, 799, 463, 419, 710, -189.0f, 276.5f, 1.0f}, // lv2-1_arcade_machine_idle_0007
    {36, 421, 1175, 440, 704, -190.0f, 267.5f, 1.0f}, // lv2-1_arcade_machine_idle_0008
    {37, 424, 0, 441, 693, -182.0f, 258.5f, 1.0f}, // lv2-1_arcade_machine_idle_0009
    {37, 0, 697, 442, 693, -185.0f, 258.5f, 1.0f}, // lv2-1_arcade_machine_idle_0010
    {37, 444, 695, 455, 686, -187.0f, 252.5f, 1.0f}, // lv2-1_arcade_machine_idle_0011
    {39, 0, 1873, 237, 152, -367.0f, -150.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0001
    {38, 1153, 1878, 255, 151, -386.0f, -148.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0002
    {36, 1220, 463, 265, 157, -396.0f, -142.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0003
    {36, 552, 1881, 267, 132, -415.0001f, -127.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0004
    {36, 282, 1885, 268, 150, -415.0f, -96.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0005
    {36, 0, 1885, 280, 138, -427.0f, -73.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0006
    {37, 1759, 1217, 263, 130, -412.0f, -26.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0007
    {37, 901, 1220, 265, 118, -409.0f, 6.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0008
    {36, 863, 1175, 265, 136, -389.0f, 31.5235f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0009
    {33, 1774, 1479, 271, 162, -393.0f, 40.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0010
    {38, 1410, 1878, 249, 161, -380.0f, 46.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0011
    {39, 1071, 1806, 250, 194, -368.0f, 51.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0012
    {39, 1815, 270, 221, 207, -345.0f, 54.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0013
    {34, 1851, 1842, 176, 201, -319.0493f, 42.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0014
    {33, 1869, 1643, 160, 213, -306.0f, 16.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0015
    {38, 1838, 532, 169, 207, -310.0f, -21.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0016
    {39, 1323, 1806, 166, 181, -300.9834f, -67.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0017
    {39, 457, 1873, 181, 161, -328.0f, -109.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0018
    {39, 239, 1873, 216, 159, -341.0f, -145.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0019
    {38, 1838, 741, 205, 149, -351.0f, -151.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_left_0020
    {34, 1710, 1081, 280, 533, 92.0f, 265.533f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0001
    {34, 1756, 542, 284, 537, 88.0f, 262.5002f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0002
    {35, 1659, 0, 339, 537, 90.0f, 257.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0003
    {34, 1756, 0, 278, 540, 95.0f, 254.5496f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0004
    {37, 901, 686, 272, 532, 105.0f, 237.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0005
    {37, 1759, 683, 287, 532, 107.0f, 218.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0006
    {35, 1651, 1074, 304, 532, 112.0f, 206.4916f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0007
    {40, 1586, 545, 304, 524, 116.0f, 182.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0008
    {41, 1059, 0, 294, 523, 116.0f, 173.4438f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0009
    {40, 1700, 0, 279, 524, 118.0f, 165.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0010
    {41, 1069, 1065, 266, 523, 118.0f, 163.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0011
    {39, 1756, 1043, 258, 527, 116.0f, 164.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0012
    {40, 1592, 1071, 237, 524, 119.0f, 168.5249f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0013
    {35, 1659, 539, 223, 533, 112.9916f, 186.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0014
    {37, 670, 1383, 204, 529, 106.0f, 197.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0015
    {33, 1812, 0, 209, 599, 104.0494f, 213.4751f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0016
    {33, 1812, 601, 227, 536, 93.9668f, 227.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0017
    {38, 1775, 0, 240, 530, 93.0f, 232.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0018
    {39, 1756, 512, 253, 529, 93.0f, 242.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0019
    {38, 1739, 1187, 266, 529, 93.0f, 250.5f, 1.0f}, // lv2-1_arcade_machine_idle_arm_right_0020
    {34, 0, 860, 840, 744, -458.0f, 310.4509f, 1.0f}, // lv2-1_arcade_machine_attack_0001
    {35, 840, 0, 817, 789, -439.0f, 358.5f, 1.0f}, // lv2-1_arcade_machine_attack_0002
    {36, 0, 0, 797, 799, -424.0f, 363.5f, 1.0f}, // lv2-1_arcade_machine_attack_0003
    {35, 0, 820, 791, 801, -416.0f, 364.5f, 1.0f}, // lv2-1_arcade_machine_attack_0004
    {35, 840, 791, 809, 751, -450.0f, 322.5f, 1.0f}, // lv2-1_arcade_machine_attack_0005
    {35, 0, 0, 838, 818, -447.0f, 392.5f, 1.0f}, // lv2-1_arcade_machine_attack_0006
    {34, 883, 787, 825, 843, -434.0f, 414.5f, 1.0f}, // lv2-1_arcade_machine_attack_0007
    {34, 0, 0, 881, 858, -433.0f, 428.5496f, 1.0f}, // lv2-1_arcade_machine_attack_0008
    {33, 890, 789, 882, 864, -429.0f, 437.5f, 1.0f}, // lv2-1_arcade_machine_attack_0009
    {33, 0, 788, 888, 771, -430.0f, 343.5f, 1.0f}, // lv2-1_arcade_machine_attack_0010
    {34, 883, 0, 871, 785, -420.0f, 351.4616f, 1.0f}, // lv2-1_arcade_machine_attack_0011
    {33, 0, 0, 909, 786, -451.0f, 352.5f, 1.0f}, // lv2-1_arcade_machine_attack_0012
    {33, 911, 0, 899, 787, -436.0f, 358.5f, 1.0f}, // lv2-1_arcade_machine_attack_0013
    {36, 799, 0, 752, 461, -384.0f, 34.5f, 1.0f}, // lv2-1_arcade_machine_death_0001
    {35, 793, 1544, 773, 444, -392.0332f, 16.5f, 1.0f}, // lv2-1_arcade_machine_death_0002
    {34, 0, 1606, 778, 439, -397.0f, 8.5f, 1.0f}, // lv2-1_arcade_machine_death_0003
    {33, 0, 1561, 783, 439, -397.0f, 2.5f, 1.0f}, // lv2-1_arcade_machine_death_0004
    {35, 535, 1901, 149, 142, -97.0f, 84.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0001
    {40, 739, 1776, 141, 143, -92.0f, 83.6249f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0002
    {40, 1892, 526, 138, 148, -87.9508f, 86.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0003
    {40, 882, 1776, 131, 143, -85.0f, 82.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0004
    {40, 1892, 676, 129, 148, -80.0f, 83.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0005
    {36, 1920, 1036, 116, 153, -72.0f, 85.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0006
    {37, 1175, 840, 108, 152, -62.0f, 81.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0007
    {36, 1130, 1175, 77, 149, -41.0f, 79.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0008
    {33, 2002, 1139, 41, 146, -17.0f, 79.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0009
    {35, 1957, 1166, 85, 152, -26.9504f, 80.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0010
    {37, 1175, 686, 109, 152, -36.0f, 82.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0011
    {37, 1175, 994, 115, 148, -36.0f, 82.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0012
    {35, 1884, 854, 124, 154, -37.0f, 85.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0013
    {39, 640, 1869, 127, 151, -36.0001f, 85.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0014
    {40, 1892, 976, 133, 147, -37.0f, 84.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0015
    {40, 1831, 1274, 143, 145, -43.0f, 84.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0016
    {39, 908, 1869, 147, 148, -45.0f, 84.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0017
    {39, 769, 1869, 137, 150, -41.0f, 88.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0018
    {40, 1831, 1125, 132, 147, -36.0f, 91.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0019
    {40, 1892, 826, 118, 148, -35.0f, 92.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0020
    {36, 1920, 1191, 112, 152, -34.0f, 90.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0021
    {33, 1774, 1139, 93, 158, -26.0f, 92.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0022
    {35, 1957, 697, 79, 155, -24.0f, 92.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0023
    {35, 1957, 1320, 66, 152, -17.0f, 92.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0024
    {33, 2006, 1858, 42, 151, -14.0f, 92.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0025
    {35, 1884, 697, 66, 155, -33.0f, 92.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0026
    {35, 1957, 1010, 82, 154, -46.0f, 91.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0027
    {36, 1920, 880, 97, 154, -56.0f, 94.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0028
    {36, 1920, 724, 110, 154, -69.0f, 90.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0029
    {35, 1884, 539, 122, 156, -78.0401f, 95.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0030
    {39, 1491, 1806, 131, 151, -82.0f, 90.6496f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0031
    {40, 1831, 1421, 140, 145, -86.9751f, 89.6f, 1.0f}, // lv2-1_arcade_duck_shot_duck_fall_0032
    {40, 0, 1783, 250, 263, -123.0f, 161.6f, 1.0f}, // lv2-1_arcade_duck_shot_explode_0001
    {42, 1169, 1735, 285, 305, -141.0f, 192.6f, 1.0f}, // lv2-1_arcade_duck_shot_explode_0002
    {43, 1728, 1671, 317, 342, -152.0f, 217.6f, 1.0f}, // lv2-1_arcade_duck_shot_explode_0003
    {44, 740, 1227, 337, 366, -163.0f, 238.6f, 1.0f}, // lv2-1_arcade_duck_shot_explode_0004
    {44, 786, 381, 356, 391, -168.0f, 257.6f, 1.0f}, // lv2-1_arcade_duck_shot_explode_0005
    {44, 422, 829, 366, 396, -172.0f, 257.6f, 1.0f}, // lv2-1_arcade_duck_shot_explode_0006
    {44, 371, 1576, 367, 399, -174.0f, 253.6f, 1.0f}, // lv2-1_arcade_duck_shot_explode_0007
    {44, 0, 1576, 369, 402, -169.0f, 262.6f, 1.0f}, // lv2-1_arcade_duck_shot_explode_0008
    {33, 1869, 1858, 135, 187, -38.0f, -79.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0001
    {33, 1869, 1139, 131, 338, -49.0f, 74.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0002
    {41, 1534, 1708, 433, 277, -202.0f, 87.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0003
    {41, 1069, 1708, 463, 308, -236.0f, 159.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0004
    {42, 960, 0, 510, 350, -276.0f, 216.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0005
    {34, 1317, 1632, 532, 359, -300.0f, 231.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0006
    {42, 0, 1046, 516, 464, -295.0f, 232.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0007
    {40, 1078, 1668, 529, 364, -279.0f, 236.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0008
    {41, 539, 1084, 520, 370, -262.0f, 231.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0009
    {41, 1512, 450, 525, 366, -250.0f, 230.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0010
    {41, 1512, 818, 525, 366, -226.9707f, 233.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0011
    {42, 522, 859, 501, 373, -207.0f, 234.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0012
    {36, 0, 801, 529, 367, -226.0f, 237.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0013
    {33, 785, 1655, 543, 360, -253.0f, 235.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0014
    {33, 1330, 1655, 537, 356, -264.0f, 234.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0015
    {34, 780, 1632, 535, 360, -285.0f, 239.0f, 1.0f}, // lv2-1_arcade_duck_shot_intro_0016
    {45, 1584, 1852, 291, 175, -145.0f, -102.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0001
    {46, 0, 1826, 325, 217, -164.0f, -97.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0002
    {46, 1403, 1820, 377, 226, -184.0f, -98.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0003
    {45, 832, 1804, 384, 235, -187.0f, -94.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0004
    {48, 1201, 1743, 382, 301, -185.0249f, -33.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0005
    {53, 0, 1638, 391, 381, -185.0f, 44.0496f, 1.0f}, // lv2-1_pretzel_jump_loop_0006
    {47, 1877, 1016, 155, 396, -79.0f, 155.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0007
    {53, 889, 1171, 200, 281, -94.0f, 207.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0008
    {53, 1061, 1699, 224, 248, -100.0f, 244.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0009
    {46, 764, 1826, 215, 218, -104.0f, 277.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0010
    {53, 1358, 245, 223, 228, -114.0f, 289.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0011
    {53, 846, 1565, 213, 281, -107.0f, 314.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0012
    {53, 393, 1567, 215, 386, -116.0f, 327.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0013
    {53, 1085, 775, 221, 277, -124.0f, 329.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0014
    {53, 1384, 0, 222, 228, -123.0f, 327.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0015
    {53, 1332, 875, 221, 228, -122.0f, 328.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0016
    {53, 1312, 1294, 223, 231, -124.0f, 328.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0017
    {53, 1308, 644, 223, 229, -124.0f, 330.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0018
    {53, 1533, 475, 224, 223, -127.0f, 319.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0019
    {46, 552, 1826, 210, 222, -113.0f, 300.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0020
    {46, 1782, 1820, 227, 228, -117.0f, 248.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0021
    {53, 369, 1178, 228, 387, -112.0332f, 243.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0022
    {52, 840, 1567, 225, 459, -110.0232f, 216.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0023
    {53, 599, 1178, 288, 385, -132.0f, 142.0f, 1.0f}, // lv2-1_pretzel_jump_loop_0024
    {50, 0, 552, 585, 549, -290.5f, 192.5f, 1.0f}, // lv2-1_hotdog_death_0001
    {50, 641, 0, 611, 580, -299.5f, 226.5494f, 1.0f}, // lv2-1_hotdog_death_0002
    {49, 1268, 1203, 620, 646, -308.5f, 292.5f, 1.0f}, // lv2-1_hotdog_death_0003
    {45, 1404, 1172, 603, 678, -299.5f, 324.5f, 1.0f}, // lv2-1_hotdog_death_0004
    {49, 0, 781, 650, 707, -306.5f, 352.4667f, 1.0f}, // lv2-1_hotdog_death_0005
    {49, 652, 1203, 614, 654, -306.5f, 300.5f, 1.0f}, // lv2-1_hotdog_death_0006
    {46, 1403, 1163, 618, 655, -310.5f, 299.5f, 1.0f}, // lv2-1_hotdog_death_0007
    {47, 0, 1507, 613, 379, -307.5f, 300.5f, 1.0f}, // lv2-1_hotdog_death_0008
    {50, 748, 1677, 249, 368, -57.5f, 176.0f, 1.0f}, // lv2-1_hotdog_death_explode_0001
    {51, 435, 1641, 457, 401, -247.5f, 195.0f, 1.0f}, // lv2-1_hotdog_death_explode_0002
    {52, 0, 1568, 482, 427, -258.5151f, 210.0f, 1.0f}, // lv2-1_hotdog_death_explode_0003
    {51, 1474, 1578, 528, 465, -273.5f, 237.0f, 1.0f}, // lv2-1_hotdog_death_explode_0004
    {51, 442, 568, 555, 485, -284.5f, 251.0f, 1.0f}, // lv2-1_hotdog_death_explode_0005
    {50, 587, 582, 582, 516, -297.5f, 271.0f, 1.0f}, // lv2-1_hotdog_death_explode_0006
    {50, 0, 0, 639, 550, -313.5f, 289.9819f, 1.0f}, // lv2-1_hotdog_death_explode_0007
    {49, 749, 614, 708, 587, -349.5f, 311.0f, 1.0f}, // lv2-1_hotdog_death_explode_0008
    {48, 1201, 1101, 758, 640, -373.4998f, 336.0f, 1.0f}, // lv2-1_hotdog_death_explode_0009
    {48, 1201, 449, 791, 650, -394.5f, 331.0f, 1.0f}, // lv2-1_hotdog_death_explode_0010
    {50, 1254, 0, 329, 584, -398.5267f, 248.0138f, 1.0f}, // lv2-1_hotdog_death_explode_0011
    {53, 1091, 1054, 239, 238, -131.0f, 114.0f, 1.0f}, // lv2-1_hotdog_death_fx_0001
    {53, 1131, 0, 251, 243, -132.0f, 121.0f, 1.0f}, // lv2-1_hotdog_death_fx_0002
    {53, 1094, 394, 262, 248, -132.0f, 123.0f, 1.0f}, // lv2-1_hotdog_death_fx_0003
    {50, 1591, 1742, 283, 271, -139.014f, 139.0f, 1.0f}, // lv2-1_hotdog_death_fx_0004
    {50, 1295, 1742, 294, 288, -141.9998f, 154.0f, 1.0f}, // lv2-1_hotdog_death_fx_0005
    {50, 416, 1689, 297, 321, -137.0f, 172.0f, 1.0f}, // lv2-1_hotdog_death_fx_0006
    {53, 753, 790, 330, 379, -152.0f, 216.0f, 1.0f}, // lv2-1_hotdog_death_fx_0007
    {52, 1647, 1302, 352, 414, -135.0f, 263.0001f, 1.0f}, // lv2-1_hotdog_death_fx_0008
    {50, 1876, 1742, 172, 256, -55.0f, 184.0f, 1.0f}, // lv2-1_hotdog_death_crumbs_0001
    {48, 1784, 1743, 184, 288, -69.9998f, 190.9507f, 1.0f}, // lv2-1_hotdog_death_crumbs_0002
    {48, 1585, 1743, 197, 300, -86.0f, 190.0f, 1.0f}, // lv2-1_hotdog_death_crumbs_0003
    {50, 0, 1690, 215, 344, -113.0f, 203.0429f, 1.0f}, // lv2-1_hotdog_death_crumbs_0004
    {53, 610, 1565, 234, 379, -127.0f, 216.0f, 1.0f}, // lv2-1_hotdog_death_crumbs_0005
    {52, 1378, 1467, 267, 418, -148.0f, 239.9999f, 1.0f}, // lv2-1_hotdog_death_crumbs_0006
    {52, 1067, 1488, 309, 442, -167.0f, 232.9751f, 1.0f}, // lv2-1_hotdog_death_crumbs_0007
    {52, 484, 1568, 354, 471, -190.9771f, 246.0f, 1.0f}, // lv2-1_hotdog_death_crumbs_0008
    {51, 999, 512, 380, 516, -203.0f, 263.0f, 1.0f}, // lv2-1_hotdog_death_crumbs_0009
    {52, 955, 517, 405, 521, -208.07f, 268.0f, 1.0f}, // lv2-1_hotdog_death_crumbs_0010
    {53, 1287, 1699, 241, 238, -146.0f, 112.0f, 1.0f}, // lv2-1_hotdog_death_fx_low_0001
    {53, 1061, 1454, 249, 243, -143.0164f, 110.0494f, 1.0f}, // lv2-1_hotdog_death_fx_low_0002
    {49, 749, 361, 263, 250, -145.9998f, 113.0f, 1.0f}, // lv2-1_hotdog_death_fx_low_0003
    {52, 1647, 1718, 281, 271, -150.0f, 118.0f, 1.0f}, // lv2-1_hotdog_death_fx_low_0004
    {50, 999, 1742, 294, 293, -154.9998f, 122.0246f, 1.0f}, // lv2-1_hotdog_death_fx_low_0005
    {51, 0, 1702, 298, 319, -150.9999f, 135.0f, 1.0f}, // lv2-1_hotdog_death_fx_low_0006
    {53, 764, 394, 328, 379, -163.0f, 151.0002f, 1.0f}, // lv2-1_hotdog_death_fx_low_0007
    {53, 0, 402, 352, 414, -168.0f, 163.0f, 1.0f}, // lv2-1_hotdog_death_fx_low_0008
    {52, 0, 538, 535, 508, -267.5f, 154.5f, 1.0f}, // lv2-1_hotdog_dance_0001
    {52, 1050, 0, 522, 515, -255.5f, 160.5f, 1.0f}, // lv2-1_hotdog_dance_0002
    {52, 526, 1048, 522, 517, -259.5f, 166.5249f, 1.0f}, // lv2-1_hotdog_dance_0003
    {52, 500, 0, 453, 535, -230.5f, 181.5f, 1.0f}, // lv2-1_hotdog_dance_0004
    {51, 417, 0, 420, 566, -198.5f, 215.5f, 1.0f}, // lv2-1_hotdog_dance_0005
    {50, 1585, 0, 405, 583, -189.5f, 234.5f, 1.0f}, // lv2-1_hotdog_dance_0006
    {46, 1564, 0, 386, 595, -184.5f, 244.5f, 1.0f}, // lv2-1_hotdog_dance_0007
    {49, 1459, 614, 396, 587, -187.5f, 237.5f, 1.0f}, // lv2-1_hotdog_dance_0008
    {50, 0, 1103, 414, 585, -205.5f, 234.5165f, 1.0f}, // lv2-1_hotdog_dance_0009
    {50, 1557, 1170, 439, 570, -217.5f, 219.5f, 1.0f}, // lv2-1_hotdog_dance_0010
    {51, 1389, 505, 511, 544, -258.5f, 191.5f, 1.0f}, // lv2-1_hotdog_dance_0011
    {51, 1474, 1051, 542, 525, -270.5f, 172.5496f, 1.0f}, // lv2-1_hotdog_dance_0012
    {51, 435, 1140, 555, 499, -276.4756f, 145.5332f, 1.0f}, // lv2-1_hotdog_dance_0013
    {51, 1389, 0, 546, 503, -271.5f, 151.5f, 1.0f}, // lv2-1_hotdog_dance_0014
    {51, 839, 0, 548, 510, -270.5f, 157.5001f, 1.0f}, // lv2-1_hotdog_dance_0015
    {51, 992, 1055, 480, 543, -234.5f, 185.5f, 1.0f}, // lv2-1_hotdog_dance_0016
    {51, 0, 1140, 433, 560, -223.5f, 209.5f, 1.0f}, // lv2-1_hotdog_dance_0017
    {50, 1151, 1166, 404, 573, -196.5f, 220.5f, 1.0f}, // lv2-1_hotdog_dance_0018
    {50, 748, 1100, 401, 575, -189.5f, 226.5f, 1.0f}, // lv2-1_hotdog_dance_0019
    {51, 0, 0, 415, 570, -199.5f, 219.5f, 1.0f}, // lv2-1_hotdog_dance_0020
    {46, 1564, 597, 436, 563, -213.5f, 212.5f, 1.0f}, // lv2-1_hotdog_dance_0021
    {51, 0, 572, 440, 566, -213.5f, 210.5f, 1.0f}, // lv2-1_hotdog_dance_0022
    {52, 0, 0, 498, 536, -250.5f, 182.5f, 1.0f}, // lv2-1_hotdog_dance_0023
    {52, 0, 1048, 524, 518, -264.5f, 167.5197f, 1.0f}, // lv2-1_hotdog_dance_0024
    {47, 1748, 0, 292, 515, -93.5f, 244.5f, 1.0f}, // lv2-1_hotdog_dance_mid_cover_0007
    {50, 1585, 585, 313, 583, -105.5f, 237.5f, 1.0f}, // lv2-1_hotdog_dance_mid_cover_0008
    {50, 1171, 586, 331, 578, -123.5f, 234.5f, 1.0f}, // lv2-1_hotdog_dance_mid_cover_0009
    {47, 1748, 517, 288, 497, -77.5f, 226.5f, 1.0f}, // lv2-1_hotdog_dance_mid_cover_0019
    {52, 537, 537, 286, 497, -71.5f, 219.5f, 1.0f}, // lv2-1_hotdog_dance_mid_cover_0020
    {52, 1574, 0, 292, 493, -70.5f, 212.5f, 1.0f}, // lv2-1_hotdog_dance_mid_cover_0021
    {49, 1857, 614, 187, 459, 14.4999f, 198.5f, 1.0f}, // lv2-1_hotdog_dance_top_cover_0007
    {52, 1050, 1040, 182, 446, 25.5332f, 185.5f, 1.0f}, // lv2-1_hotdog_dance_top_cover_0008
    {52, 1868, 0, 179, 433, 28.5f, 175.4507f, 1.0f}, // lv2-1_hotdog_dance_top_cover_0009
    {52, 1234, 1040, 308, 425, -97.5f, 190.5f, 1.0f}, // lv2-1_hotdog_dance_top_cover_0019
    {52, 1362, 517, 181, 421, 34.4999f, 185.5f, 1.0f}, // lv2-1_hotdog_dance_top_cover_0020
    {53, 416, 0, 335, 399, -113.5f, 175.5f, 1.0f}, // lv2-1_hotdog_dance_top_cover_0021
    {46, 981, 1826, 218, 53, -112.0f, 24.0f, 1.0f}, // lv2-1_hotdog_ketchup_0001
    {47, 216, 1992, 214, 52, -111.0f, 25.0f, 1.0f}, // lv2-1_hotdog_ketchup_0002
    {47, 645, 1935, 207, 56, -107.0f, 27.0f, 1.0f}, // lv2-1_hotdog_ketchup_0003
    {47, 432, 1993, 210, 52, -111.0f, 25.0f, 1.0f}, // lv2-1_hotdog_ketchup_0004
    {47, 432, 1935, 211, 56, -113.0f, 24.0f, 1.0f}, // lv2-1_hotdog_ketchup_0005
    {47, 0, 1935, 215, 55, -107.0f, 23.0f, 1.0f}, // lv2-1_hotdog_ketchup_0006
    {46, 327, 1826, 223, 60, -110.0f, 24.0f, 1.0f}, // lv2-1_hotdog_ketchup_0007
    {46, 327, 1943, 220, 56, -108.0f, 26.0f, 1.0f}, // lv2-1_hotdog_ketchup_0008
    {47, 217, 1935, 213, 53, -104.0f, 25.0f, 1.0f}, // lv2-1_hotdog_ketchup_0009
    {47, 0, 1992, 214, 53, -108.0f, 23.0f, 1.0f}, // lv2-1_hotdog_ketchup_0010
    {47, 644, 1993, 209, 54, -106.0f, 21.0f, 1.0f}, // lv2-1_hotdog_ketchup_0011
    {46, 981, 1986, 216, 57, -109.0f, 24.0f, 1.0f}, // lv2-1_hotdog_ketchup_0012
    {46, 327, 1888, 222, 53, -108.0f, 22.0f, 1.0f}, // lv2-1_hotdog_ketchup_0013
    {46, 327, 2001, 216, 47, -107.0f, 20.0f, 1.0f}, // lv2-1_hotdog_ketchup_0014
    {46, 981, 1881, 218, 52, -109.0f, 20.0f, 1.0f}, // lv2-1_hotdog_ketchup_0015
    {46, 981, 1935, 217, 49, -110.0f, 22.0f, 1.0f}, // lv2-1_hotdog_ketchup_0016
    {48, 432, 1938, 141, 51, -85.0f, 22.0f, 1.0f}, // lv2-1_hotdog_mustard_0001
    {48, 432, 1883, 143, 53, -82.0f, 24.0f, 1.0f}, // lv2-1_hotdog_mustard_0002
    {47, 1696, 1997, 142, 51, -76.0f, 24.0f, 1.0f}, // lv2-1_hotdog_mustard_0003
    {47, 1849, 1942, 150, 56, -76.0f, 25.0f, 1.0f}, // lv2-1_hotdog_mustard_0004
    {47, 1542, 1942, 152, 56, -75.0f, 22.0f, 1.0f}, // lv2-1_hotdog_mustard_0005
    {47, 1877, 1883, 153, 57, -74.0f, 23.0f, 1.0f}, // lv2-1_hotdog_mustard_0006
    {47, 1877, 1823, 153, 58, -74.0f, 22.0f, 1.0f}, // lv2-1_hotdog_mustard_0007
    {48, 135, 1883, 149, 60, -71.0f, 25.0f, 1.0f}, // lv2-1_hotdog_mustard_0008
    {47, 1388, 1942, 152, 58, -74.0f, 24.0f, 1.0f}, // lv2-1_hotdog_mustard_0009
    {47, 1877, 1642, 158, 57, -77.0f, 25.0f, 1.0f}, // lv2-1_hotdog_mustard_0010
    {47, 1877, 1761, 155, 60, -76.0f, 24.0f, 1.0f}, // lv2-1_hotdog_mustard_0011
    {47, 1696, 1935, 151, 60, -78.0f, 25.0f, 1.0f}, // lv2-1_hotdog_mustard_0012
    {48, 135, 1945, 148, 57, -75.0f, 23.0f, 1.0f}, // lv2-1_hotdog_mustard_0013
    {48, 286, 1883, 144, 54, -76.0f, 23.0f, 1.0f}, // lv2-1_hotdog_mustard_0014
    {48, 432, 1991, 137, 52, -75.0f, 21.0f, 1.0f}, // lv2-1_hotdog_mustard_0015
    {48, 285, 1945, 145, 54, -79.0f, 23.0f, 1.0f}, // lv2-1_hotdog_mustard_0016
    {47, 1877, 1701, 157, 58, -96.0f, 28.0f, 1.0f}, // lv2-1_hotdog_relish_0001
    {47, 1877, 1524, 160, 59, -93.0f, 29.0f, 1.0f}, // lv2-1_hotdog_relish_0002
    {47, 1877, 1472, 163, 50, -91.0f, 23.0f, 1.0f}, // lv2-1_hotdog_relish_0003
    {47, 1877, 1585, 160, 55, -87.0f, 28.0f, 1.0f}, // lv2-1_hotdog_relish_0004
    {47, 1877, 1414, 164, 56, -87.9753f, 27.0f, 1.0f}, // lv2-1_hotdog_relish_0005
    {45, 1877, 1911, 168, 66, -87.0f, 33.0f, 1.0f}, // lv2-1_hotdog_relish_0006
    {47, 1213, 1935, 173, 63, -93.0f, 31.0f, 1.0f}, // lv2-1_hotdog_relish_0007
    {47, 854, 1935, 179, 55, -91.0f, 25.0f, 1.0f}, // lv2-1_hotdog_relish_0008
    {46, 1201, 1826, 183, 53, -90.0f, 20.0f, 1.0f}, // lv2-1_hotdog_relish_0009
    {46, 1199, 1986, 185, 55, -92.0f, 25.0f, 1.0f}, // lv2-1_hotdog_relish_0010
    {46, 1201, 1881, 181, 56, -88.0f, 20.0f, 1.0f}, // lv2-1_hotdog_relish_0011
    {47, 1035, 1935, 176, 52, -90.0f, 20.0f, 1.0f}, // lv2-1_hotdog_relish_0012
    {47, 855, 1992, 178, 49, -96.0f, 20.0f, 1.0f}, // lv2-1_hotdog_relish_0013
    {47, 1035, 1989, 172, 55, -93.0f, 23.0f, 1.0f}, // lv2-1_hotdog_relish_0014
    {45, 1877, 1852, 171, 57, -98.0f, 26.9752f, 1.0f}, // lv2-1_hotdog_relish_0015
    {45, 1877, 1979, 167, 56, -95.0f, 26.0f, 1.0f}, // lv2-1_hotdog_relish_0016
    {46, 1952, 0, 78, 52, -40.5f, 29.5f, 1.0f}, // lv2-1_hotdog_ketchup_splash_0001
    {46, 1952, 262, 68, 46, -35.5f, 26.5f, 1.0f}, // lv2-1_hotdog_ketchup_splash_0002
    {46, 1337, 1939, 61, 42, -32.5f, 23.5f, 1.0f}, // lv2-1_hotdog_ketchup_splash_0003
    {45, 1218, 2013, 56, 34, -29.5f, 18.5f, 1.0f}, // lv2-1_hotdog_ketchup_splash_0004
    {45, 1334, 2013, 53, 33, -26.5f, 18.5f, 1.0f}, // lv2-1_hotdog_ketchup_splash_0005
    {45, 105, 2019, 32, 29, -7.5f, 18.5f, 1.0f}, // lv2-1_hotdog_ketchup_splash_0006
    {46, 1952, 54, 77, 54, -36.5f, 26.5f, 1.0f}, // lv2-1_hotdog_mustard_splash_0001
    {45, 1293, 1804, 70, 44, -34.5f, 21.5f, 1.0f}, // lv2-1_hotdog_mustard_splash_0002
    {46, 1952, 310, 59, 43, -27.5f, 20.5f, 1.0f}, // lv2-1_hotdog_mustard_splash_0003
    {46, 1952, 355, 57, 36, -27.5f, 17.5f, 1.0f}, // lv2-1_hotdog_mustard_splash_0004
    {45, 1276, 2013, 56, 34, -26.5f, 15.5f, 1.0f}, // lv2-1_hotdog_mustard_splash_0005
    {45, 69, 2019, 34, 27, -6.5f, 13.5f, 1.0f}, // lv2-1_hotdog_mustard_splash_0006
    {46, 1952, 110, 75, 52, -37.5f, 22.5083f, 1.0f}, // lv2-1_hotdog_relish_splash_0001
    {46, 1952, 164, 75, 47, -34.5494f, 24.5f, 1.0f}, // lv2-1_hotdog_relish_splash_0002
    {46, 1952, 213, 75, 47, -34.5f, 27.5f, 1.0f}, // lv2-1_hotdog_relish_splash_0003
    {45, 1218, 1804, 73, 39, -31.5f, 27.5f, 1.0f}, // lv2-1_hotdog_relish_splash_0004
    {46, 1200, 1939, 68, 39, -28.5f, 30.5f, 1.0f}, // lv2-1_hotdog_relish_splash_0005
    {46, 1270, 1939, 65, 38, -29.5f, 31.5f, 1.0f}, // lv2-1_hotdog_relish_splash_0006
    {45, 0, 2019, 67, 28, -33.5f, 25.5f, 1.0f}, // lv2-1_hotdog_relish_splash_0007
    {2, 737, 1345, 64, 136, -34.5f, 65.5f, 1.0f}, // level_coin_0001
    {2, 1067, 1894, 67, 135, -36.5f, 64.5f, 1.0f}, // level_coin_0002
    {1, 605, 1888, 71, 138, -38.5f, 66.5f, 1.0f}, // level_coin_0003
    {1, 1590, 1879, 78, 136, -40.5f, 65.5f, 1.0f}, // level_coin_0004
    {1, 1955, 900, 86, 138, -43.5f, 66.5f, 1.0f}, // level_coin_0005
    {1, 1955, 620, 89, 138, -45.5f, 66.5f, 1.0f}, // level_coin_0006
    {1, 1936, 1789, 92, 136, -48.5f, 64.5f, 1.0f}, // level_coin_0007
    {1, 1496, 1879, 92, 136, -48.5f, 65.5f, 1.0f}, // level_coin_0008
    {1, 1936, 1373, 98, 137, -50.5f, 65.5f, 1.0f}, // level_coin_0009
    {1, 1936, 1651, 94, 136, -49.5f, 65.5f, 1.0f}, // level_coin_0010
    {1, 1955, 1180, 90, 137, -46.5f, 65.5f, 1.0f}, // level_coin_0011
    {1, 1936, 1512, 88, 137, -45.5f, 65.5f, 1.0f}, // level_coin_0012
    {1, 1955, 760, 87, 138, -45.5f, 65.5f, 1.0f}, // level_coin_0013
    {1, 1415, 1879, 79, 137, -41.5f, 65.5f, 1.0f}, // level_coin_0014
    {1, 1955, 1040, 72, 138, -36.5f, 65.5f, 1.0f}, // level_coin_0015
    {2, 737, 1207, 68, 136, -35.5f, 64.5f, 1.0f}, // level_coin_0016
    {1, 166, 1888, 143, 151, -69.5f, 78.5f, 1.0f}, // level_coin_death_0001
    {4, 838, 570, 173, 178, -81.5f, 91.5f, 1.0f}, // level_coin_death_0002
    {0, 1012, 1819, 215, 206, -98.5f, 103.5f, 1.0f}, // level_coin_death_0003
    {4, 0, 1810, 240, 230, -113.5f, 115.5f, 1.0f}, // level_coin_death_0004
    {4, 567, 601, 269, 248, -123.4507f, 124.5f, 1.0f}, // level_coin_death_0005
    {3, 0, 1783, 286, 263, -133.5f, 133.5f, 1.0f}, // level_coin_death_0006
    {4, 293, 319, 302, 280, -141.5f, 143.5f, 1.0f}, // level_coin_death_0007
    {2, 1432, 1791, 323, 236, -151.4668f, 149.5f, 1.0f}, // level_coin_death_0008
    {4, 802, 1175, 186, 180, -84.5f, 85.5f, 1.0f}, // level_coin_death_0009
    {4, 839, 302, 168, 178, -83.5f, 77.5f, 1.0f}, // level_coin_death_0010
    {4, 242, 1810, 174, 189, -84.5f, 84.5f, 1.0f}, // level_coin_death_0011
    {2, 1847, 1218, 172, 194, -88.5f, 87.5f, 1.0f}, // level_coin_death_0012
    {1, 1102, 1879, 167, 165, -80.4839f, 86.5f, 1.0f}, // level_coin_death_0013
    {1, 1670, 1927, 126, 120, -68.5001f, 40.5f, 1.0f}, // level_coin_death_0014
    {1, 1798, 1927, 98, 121, -34.5332f, 34.5f, 1.0f}, // level_coin_death_0015
    {1, 1967, 1927, 76, 120, -32.5f, 30.5f, 1.0f}, // level_coin_death_0016
    {0, 1012, 2030, 16, 18, -25.5f, -71.5f, 1.0f}, // level_coin_death_0017
    {1, 311, 1888, 143, 151, -73.0f, 75.0f, 1.0f}, // generic_sm_explosion_a_0001
    {4, 844, 0, 172, 175, -87.0248f, 81.0f, 1.0f}, // generic_sm_explosion_a_0002
    {0, 1445, 1819, 186, 209, -96.0f, 91.0f, 1.0f}, // generic_sm_explosion_a_0003
    {3, 1835, 1664, 207, 241, -105.0f, 106.0f, 1.0f}, // generic_sm_explosion_a_0004
    {4, 578, 1175, 222, 249, -111.0f, 112.0f, 1.0f}, // generic_sm_explosion_a_0005
    {4, 597, 302, 240, 266, -121.0f, 120.0f, 1.0f}, // generic_sm_explosion_a_0006
    {4, 0, 1244, 295, 277, -173.9916f, 125.016f, 1.0f}, // generic_sm_explosion_a_0007
    {4, 301, 601, 264, 291, -135.0f, 131.0f, 1.0f}, // generic_sm_explosion_a_0008
    {4, 308, 0, 264, 302, -133.0f, 131.9838f, 1.0f}, // generic_sm_explosion_a_0009
    {3, 1766, 0, 279, 326, -142.0f, 139.0f, 1.0f}, // generic_sm_explosion_a_0010
    {3, 330, 1051, 284, 344, -142.0f, 145.0f, 1.0f}, // generic_sm_explosion_a_0011
    {3, 938, 1372, 297, 331, -151.0f, 143.0f, 1.0f}, // generic_sm_explosion_a_0012
    {3, 1676, 1075, 306, 342, -156.9668f, 151.0f, 1.0f}, // generic_sm_explosion_a_0013
    {3, 1018, 673, 309, 352, -158.0f, 163.0f, 1.0f}, // generic_sm_explosion_a_0014
    {3, 1726, 720, 311, 353, -161.0f, 164.0f, 1.0f}, // generic_sm_explosion_a_0015
    {3, 668, 736, 319, 350, -165.0f, 166.0f, 1.0f}, // generic_sm_explosion_a_0016
    {3, 314, 1397, 299, 340, -168.0f, 167.0f, 1.0f}, // generic_sm_explosion_a_0017
    {1, 1271, 1879, 142, 144, -79.0f, 75.0f, 1.0f}, // generic_sm_explosion_b_0001
    {4, 832, 851, 162, 181, -88.0f, 98.0f, 1.0f}, // generic_sm_explosion_b_0002
    {0, 1802, 1819, 185, 208, -103.0f, 112.0f, 1.0f}, // generic_sm_explosion_b_0003
    {0, 374, 1819, 208, 229, -116.0f, 125.0f, 1.0f}, // generic_sm_explosion_b_0004
    {4, 783, 1781, 224, 252, -121.0f, 138.0f, 1.0f}, // generic_sm_explosion_b_0005
    {2, 1809, 1485, 238, 259, -131.0f, 143.0f, 1.0f}, // generic_sm_explosion_b_0006
    {3, 615, 1432, 257, 271, -138.0f, 145.0f, 1.0f}, // generic_sm_explosion_b_0007
    {4, 564, 894, 266, 279, -145.0f, 151.0f, 1.0f}, // generic_sm_explosion_b_0008
    {4, 280, 945, 282, 293, -149.0f, 155.0f, 1.0f}, // generic_sm_explosion_b_0009
    {4, 0, 637, 299, 306, -161.0f, 161.0f, 1.0f}, // generic_sm_explosion_b_0010
    {4, 0, 0, 306, 317, -164.0f, 168.0f, 1.0f}, // generic_sm_explosion_b_0011
    {3, 916, 1705, 317, 327, -172.0f, 172.0f, 1.0f}, // generic_sm_explosion_b_0012
    {3, 1297, 1311, 321, 340, -171.0159f, 179.0f, 1.0f}, // generic_sm_explosion_b_0013
    {3, 0, 740, 328, 357, -173.0f, 194.0f, 1.0f}, // generic_sm_explosion_b_0014
    {3, 350, 323, 331, 366, -169.0f, 197.0f, 1.0f}, // generic_sm_explosion_b_0015
    {2, 346, 1600, 336, 383, -177.0f, 208.0f, 1.0f}, // generic_sm_explosion_b_0016
    {2, 0, 1485, 344, 396, -177.0f, 217.0f, 1.0f}, // generic_sm_explosion_b_0017
    {2, 0, 958, 365, 401, -195.0f, 219.0f, 1.0f}, // generic_sm_explosion_b_0018
    {2, 1441, 735, 357, 409, -189.0f, 224.0f, 1.0f}, // generic_sm_explosion_b_0019
    {2, 367, 1207, 368, 391, -191.0f, 220.0f, 1.0f}, // generic_sm_explosion_b_0020
    {1, 456, 1888, 147, 143, -77.0f, 68.0f, 1.0f}, // generic_sm_explosion_c_0001
    {1, 0, 1888, 164, 160, -92.0f, 80.0f, 1.0f}, // generic_sm_explosion_c_0002
    {3, 1620, 1419, 170, 192, -91.0f, 89.0f, 1.0f}, // generic_sm_explosion_c_0003
    {2, 1847, 1010, 193, 206, -108.0f, 100.0f, 1.0f}, // generic_sm_explosion_c_0004
    {0, 584, 1819, 203, 223, -110.0f, 110.0f, 1.0f}, // generic_sm_explosion_c_0005
    {2, 807, 883, 216, 246, -121.0f, 124.0f, 1.0f}, // generic_sm_explosion_c_0006
    {2, 1201, 1190, 225, 256, -125.0f, 128.0f, 1.0f}, // generic_sm_explosion_c_0007
    {2, 1800, 735, 242, 273, -134.0f, 138.0f, 1.0f}, // generic_sm_explosion_c_0008
    {4, 0, 1523, 253, 285, -140.0f, 142.0f, 1.0f}, // generic_sm_explosion_c_0009
    {4, 574, 0, 268, 300, -148.0f, 151.0426f, 1.0f}, // generic_sm_explosion_c_0010
    {3, 299, 1739, 274, 308, -149.0f, 157.0f, 1.0f}, // generic_sm_explosion_c_0011
    {4, 0, 319, 291, 316, -159.0f, 162.0f, 1.0f}, // generic_sm_explosion_c_0012
    {3, 615, 1705, 299, 330, -161.0f, 168.0f, 1.0f}, // generic_sm_explosion_c_0013
    {3, 989, 1027, 306, 343, -163.0f, 170.0f, 1.0f}, // generic_sm_explosion_c_0014
    {3, 1726, 364, 321, 354, -170.0f, 178.0f, 1.0f}, // generic_sm_explosion_c_0015
    {3, 1066, 309, 330, 362, -175.0f, 184.0f, 1.0f}, // generic_sm_explosion_c_0016
    {3, 726, 0, 338, 371, -179.0f, 187.0f, 1.0f}, // generic_sm_explosion_c_0017
    {3, 0, 0, 348, 374, -188.0f, 191.0f, 1.0f}, // generic_sm_explosion_c_0018
    {2, 1067, 1516, 363, 376, -193.0f, 194.0f, 1.0f}, // generic_sm_explosion_c_0019
    {0, 1229, 1819, 214, 200, -95.5f, 99.5f, 1.0f}, // sm_generic_lightning_0001
    {2, 1757, 1791, 284, 241, -143.5f, 134.5f, 1.0f}, // sm_generic_lightning_0002
    {3, 1329, 722, 347, 287, -183.5f, 165.5f, 1.0f}, // sm_generic_lightning_0003
    {3, 350, 0, 374, 321, -196.5f, 184.5f, 1.0f}, // sm_generic_lightning_0004
    {2, 1445, 372, 410, 361, -220.5f, 197.5f, 1.0f}, // sm_generic_lightning_0005
    {2, 1445, 0, 439, 370, -217.5f, 194.5f, 1.0f}, // sm_generic_lightning_0006
    {2, 536, 460, 491, 421, -256.5f, 221.5f, 1.0f}, // sm_generic_lightning_0007
    {2, 536, 0, 514, 458, -267.5f, 229.5f, 1.0f}, // sm_generic_lightning_0008
    {2, 0, 0, 534, 481, -281.5f, 242.5f, 1.0f}, // sm_generic_lightning_0009
    {1, 1102, 1379, 554, 498, -290.5f, 252.5f, 1.0f}, // sm_generic_lightning_0010
    {1, 1102, 871, 577, 506, -303.5f, 256.5f, 1.0f}, // sm_generic_lightning_0011
    {1, 1898, 1927, 67, 121, -56.0f, 61.0f, 1.0f}, // sm_generic_star_a_0001
    {0, 1633, 1819, 167, 209, -110.0328f, 107.0001f, 1.0f}, // sm_generic_star_a_0002
    {4, 537, 1781, 244, 265, -145.0f, 146.0f, 1.0f}, // sm_generic_star_a_0003
    {4, 297, 1240, 279, 275, -151.0f, 152.0f, 1.0f}, // sm_generic_star_a_0004
    {3, 1512, 1653, 321, 291, -161.0f, 163.0f, 1.0f}, // sm_generic_star_a_0005
    {3, 1329, 1011, 345, 298, -163.0f, 164.0f, 1.0f}, // sm_generic_star_a_0006
    {3, 1066, 0, 363, 307, -167.0f, 171.0f, 1.0f}, // sm_generic_star_a_0007
    {2, 684, 1600, 381, 312, -170.9504f, 173.0f, 1.0f}, // sm_generic_star_a_0008
    {2, 807, 1190, 392, 324, -174.0f, 175.0f, 1.0f}, // sm_generic_star_a_0009
    {2, 1439, 1146, 406, 337, -181.0f, 185.0f, 1.0f}, // sm_generic_star_a_0010
    {2, 1029, 847, 408, 341, -180.0f, 183.0494f, 1.0f}, // sm_generic_star_a_0011
    {2, 1029, 500, 410, 345, -177.0f, 182.0f, 1.0f}, // sm_generic_star_a_0012
    {2, 399, 883, 406, 322, -171.0f, 176.0f, 1.0f}, // sm_generic_star_a_0013
    {2, 1432, 1485, 375, 304, -147.0f, 174.0f, 1.0f}, // sm_generic_star_a_0014
    {2, 1857, 372, 171, 201, 54.0f, 77.0f, 1.0f}, // sm_generic_star_a_0015
    {2, 106, 1361, 85, 104, -42.9937f, 48.0f, 1.0f}, // sm_generic_star_b_0001
    {4, 1009, 177, 141, 173, -79.0f, 73.0399f, 1.0f}, // sm_generic_star_b_0002
    {3, 1835, 1419, 205, 243, -102.0f, 113.0f, 1.0f}, // sm_generic_star_b_0003
    {4, 0, 945, 278, 297, -142.0959f, 148.0f, 1.0f}, // sm_generic_star_b_0004
    {3, 1235, 1705, 275, 323, -133.0f, 161.0f, 1.0f}, // sm_generic_star_b_0005
    {3, 0, 1444, 297, 337, -150.0f, 169.0f, 1.0f}, // sm_generic_star_b_0006
    {3, 0, 1099, 312, 343, -161.0f, 171.0f, 1.0f}, // sm_generic_star_b_0007
    {3, 1398, 364, 326, 356, -167.0f, 177.0f, 1.0f}, // sm_generic_star_b_0008
    {3, 683, 373, 333, 361, -173.0f, 179.0f, 1.0f}, // sm_generic_star_b_0009
    {3, 0, 376, 333, 362, -173.0f, 180.0f, 1.0f}, // sm_generic_star_b_0010
    {3, 1431, 0, 333, 362, -181.0f, 175.0f, 1.0f}, // sm_generic_star_b_0011
    {3, 335, 691, 331, 358, -178.0f, 171.0f, 1.0f}, // sm_generic_star_b_0012
    {3, 616, 1088, 320, 342, -176.0f, 161.0f, 1.0f}, // sm_generic_star_b_0013
    {4, 255, 1523, 280, 277, -172.0f, 101.0f, 1.0f}, // sm_generic_star_b_0014
    {38, 1739, 1718, 273, 311, -117.5f, 157.5f, 1.0f}, // generic_lg_explosion_a_0001
    {43, 467, 486, 455, 479, -211.5f, 236.5f, 1.0f}, // generic_lg_explosion_a_0002
    {42, 960, 352, 463, 505, -221.5f, 243.5f, 1.0f}, // generic_lg_explosion_a_0003
    {42, 0, 0, 478, 522, -232.5f, 250.5f, 1.0f}, // generic_lg_explosion_a_0004
    {41, 0, 548, 484, 542, -238.4506f, 259.5f, 1.0f}, // generic_lg_explosion_a_0005
    {40, 1078, 1111, 512, 555, -256.5f, 264.5f, 1.0f}, // generic_lg_explosion_a_0006
    {40, 1075, 548, 509, 561, -252.5f, 267.5f, 1.0f}, // generic_lg_explosion_a_0007
    {40, 552, 601, 521, 570, -258.5f, 270.5f, 1.0f}, // generic_lg_explosion_a_0008
    {40, 542, 1195, 534, 579, -264.5f, 277.5f, 1.0f}, // generic_lg_explosion_a_0009
    {40, 0, 601, 550, 592, -273.5f, 283.5f, 1.0f}, // generic_lg_explosion_a_0010
    {39, 1199, 578, 555, 603, -273.5244f, 290.5f, 1.0f}, // generic_lg_explosion_a_0011
    {39, 1071, 1197, 564, 607, -282.5f, 291.5f, 1.0f}, // generic_lg_explosion_a_0012
    {39, 491, 1251, 578, 616, -286.5f, 298.5f, 1.0f}, // generic_lg_explosion_a_0013
    {39, 0, 626, 579, 623, -286.5f, 303.5f, 1.0f}, // generic_lg_explosion_a_0014
    {38, 1153, 1239, 584, 637, -288.5332f, 314.5f, 1.0f}, // generic_lg_explosion_a_0015
    {38, 568, 1312, 583, 645, -300.5f, 317.5f, 1.0f}, // generic_lg_explosion_a_0016
    {38, 0, 1312, 566, 648, -298.5273f, 321.4998f, 1.0f}, // generic_lg_explosion_a_0017
    {38, 0, 660, 568, 650, -297.4506f, 319.5f, 1.0f}, // generic_lg_explosion_a_0018
    {38, 665, 0, 487, 644, -306.5f, 319.5f, 1.0f}, // generic_lg_explosion_a_0019
    {39, 0, 1251, 489, 620, -307.5f, 311.5f, 1.0f}, // generic_lg_explosion_a_0020
    {41, 1355, 0, 141, 140, -74.5f, 58.5f, 1.0f}, // generic_lg_explosion_b_0001
    {35, 535, 1623, 246, 276, -153.5f, 85.5f, 1.0f}, // generic_lg_explosion_b_0002
    {42, 860, 1752, 307, 288, -151.5332f, 129.5331f, 1.0f}, // generic_lg_explosion_b_0003
    {42, 1025, 859, 377, 339, -187.5f, 161.5f, 1.0f}, // generic_lg_explosion_b_0004
    {44, 0, 1210, 407, 364, -194.5f, 168.5f, 1.0f}, // generic_lg_explosion_b_0005
    {43, 1367, 944, 432, 380, -209.5f, 169.5f, 1.0f}, // generic_lg_explosion_b_0006
    {43, 924, 479, 443, 399, -216.5f, 186.5f, 1.0f}, // generic_lg_explosion_b_0007
    {43, 0, 984, 483, 450, -238.5f, 215.5f, 1.0f}, // generic_lg_explosion_b_0008
    {43, 897, 0, 478, 477, -242.5491f, 232.5f, 1.0f}, // generic_lg_explosion_b_0009
    {43, 0, 494, 465, 488, -250.5f, 238.5f, 1.0f}, // generic_lg_explosion_b_0010
    {42, 1003, 1234, 463, 499, -250.5f, 243.5f, 1.0f}, // generic_lg_explosion_b_0011
    {42, 480, 0, 478, 519, -256.4958f, 254.5f, 1.0f}, // generic_lg_explosion_b_0012
    {41, 1023, 533, 487, 530, -262.5f, 258.5f, 1.0f}, // generic_lg_explosion_b_0013
    {41, 554, 0, 503, 531, -271.5f, 264.5f, 1.0f}, // generic_lg_explosion_b_0014
    {38, 1838, 892, 186, 183, -106.5f, 98.5f, 1.0f}, // generic_lg_explosion_c_0001
    {44, 0, 0, 368, 437, -204.5f, 196.5f, 1.0f}, // generic_lg_explosion_c_0002
    {43, 0, 0, 422, 492, -231.5f, 240.5f, 1.0f}, // generic_lg_explosion_c_0003
    {36, 1561, 1412, 478, 555, -276.5f, 271.5f, 1.0f}, // generic_lg_explosion_c_0004
    {40, 0, 1195, 540, 586, -306.5f, 286.5f, 1.0f}, // generic_lg_explosion_c_0005
    {40, 0, 0, 572, 599, -330.5f, 296.5f, 1.0f}, // generic_lg_explosion_c_0006
    {39, 0, 0, 607, 624, -348.5f, 307.5f, 1.0f}, // generic_lg_explosion_c_0007
    {38, 1154, 0, 619, 637, -353.5f, 311.5f, 1.0f}, // generic_lg_explosion_c_0008
    {38, 0, 0, 663, 658, -380.5f, 322.5496f, 1.0f}, // generic_lg_explosion_c_0009
    {37, 1337, 1362, 668, 669, -381.5f, 325.5f, 1.0f}, // generic_lg_explosion_c_0010
    {37, 1292, 0, 679, 681, -386.5f, 334.4933f, 1.0f}, // generic_lg_explosion_c_0011
    {36, 1220, 724, 698, 686, -401.5f, 341.5f, 1.0f}, // generic_lg_explosion_c_0012
    {39, 609, 0, 612, 576, -403.5f, 250.5f, 1.0f}, // generic_lg_explosion_c_0013
    {39, 581, 626, 616, 569, -405.4368f, 241.5f, 1.0f}, // generic_lg_explosion_c_0014
    {43, 424, 0, 471, 484, -252.5f, 251.5f, 1.0f}, // generic_lg_explosion_c_0015
    {42, 518, 1234, 483, 500, -255.5f, 262.5f, 1.0f}, // generic_lg_explosion_c_0016
    {42, 1472, 0, 502, 505, -268.4505f, 262.5f, 1.0f}, // generic_lg_explosion_c_0017
    {42, 0, 524, 520, 520, -274.5f, 272.5f, 1.0f}, // generic_lg_explosion_c_0018
    {41, 1337, 1186, 522, 520, -272.5f, 272.5f, 1.0f}, // generic_lg_explosion_c_0019
    {41, 486, 548, 535, 534, -279.5f, 282.5f, 1.0f}, // generic_lg_explosion_c_0020
    {41, 0, 0, 552, 546, -289.5f, 288.5f, 1.0f}, // generic_lg_explosion_c_0021
    {40, 1138, 0, 560, 543, -289.5f, 294.5f, 1.0f}, // generic_lg_explosion_c_0022
    {40, 574, 0, 562, 546, -291.5f, 300.5f, 1.0f}, // generic_lg_explosion_c_0023
    {40, 480, 1783, 257, 243, -114.0f, 122.0f, 1.0f}, // lg_generic_lightning_0001
    {42, 518, 1752, 340, 287, -173.0f, 160.0f, 1.0f}, // lg_generic_lightning_0002
    {44, 0, 862, 420, 346, -221.0f, 198.0f, 1.0f}, // lg_generic_lightning_0003
    {43, 913, 967, 452, 387, -237.0f, 222.0f, 1.0f}, // lg_generic_lightning_0004
    {42, 1468, 918, 494, 434, -266.0f, 238.0f, 1.0f}, // lg_generic_lightning_0005
    {41, 1512, 0, 526, 448, -261.0f, 236.0f, 1.0f}, // lg_generic_lightning_0006
    {39, 1223, 0, 590, 510, -309.0f, 267.0f, 1.0f}, // lg_generic_lightning_0007
    {38, 1216, 639, 620, 546, -323.0f, 274.0f, 1.0f}, // lg_generic_lightning_0008
    {38, 570, 660, 644, 577, -339.0f, 292.0f, 1.0f}, // lg_generic_lightning_0009
    {37, 0, 1392, 668, 600, -350.9999f, 304.0f, 1.0f}, // lg_generic_lightning_0010
    {36, 863, 1412, 696, 611, -366.0f, 310.0051f, 1.0f}, // lg_generic_lightning_0011
    {33, 1774, 1299, 90, 156, -73.0f, 76.0f, 1.0f}, // lg_generic_star_a_0001
    {39, 1815, 0, 219, 268, -143.0f, 136.0f, 1.0f}, // lg_generic_star_a_0002
    {43, 1728, 1326, 320, 343, -190.0f, 187.0f, 1.0f}, // lg_generic_star_a_0003
    {44, 791, 0, 367, 357, -200.0f, 197.0f, 1.0f}, // lg_generic_star_a_0004
    {44, 370, 0, 419, 379, -210.0f, 212.0f, 1.0f}, // lg_generic_star_a_0005
    {43, 881, 1433, 454, 389, -215.0f, 214.0f, 1.0f}, // lg_generic_star_a_0006
    {35, 1568, 1608, 472, 400, -217.9836f, 220.0f, 1.0f}, // lg_generic_star_a_0007
    {42, 1425, 507, 502, 409, -225.0f, 224.0f, 1.0f}, // lg_generic_star_a_0008
    {42, 0, 1512, 516, 423, -230.0f, 228.0f, 1.0f}, // lg_generic_star_a_0009
    {41, 536, 1545, 531, 443, -238.0f, 241.0f, 1.0f}, // lg_generic_star_a_0010
    {41, 0, 1545, 534, 445, -238.0f, 238.0f, 1.0f}, // lg_generic_star_a_0011
    {41, 0, 1092, 537, 451, -231.0f, 237.0f, 1.0f}, // lg_generic_star_a_0012
    {35, 0, 1623, 533, 420, -224.0f, 229.0f, 1.0f}, // lg_generic_star_a_0013
    {42, 1468, 1354, 493, 396, -194.0f, 226.0332f, 1.0f}, // lg_generic_star_a_0014
    {40, 252, 1783, 226, 258, 69.0f, 96.0f, 1.0f}, // lg_generic_star_a_0015
    {37, 670, 1914, 111, 134, -58.0f, 61.0f, 1.0f}, // lg_generic_star_b_0001
    {34, 1851, 1616, 185, 224, -103.0f, 94.0f, 1.0f}, // lg_generic_star_b_0002
    {36, 531, 801, 266, 319, -132.0f, 147.0f, 1.0f}, // lg_generic_star_b_0003
    {44, 365, 439, 419, 388, -243.0f, 193.0f, 1.0f}, // lg_generic_star_b_0004
    {44, 0, 439, 363, 421, -176.0f, 209.0f, 1.0f}, // lg_generic_star_b_0005
    {43, 1337, 1356, 389, 438, -196.0f, 219.0f, 1.0f}, // lg_generic_star_b_0006
    {39, 1637, 1572, 408, 451, -210.0f, 223.0f, 1.0f}, // lg_generic_star_b_0007
    {43, 485, 967, 426, 464, -218.0f, 230.0f, 1.0f}, // lg_generic_star_b_0008
    {43, 1377, 0, 437, 471, -226.0f, 233.0f, 1.0f}, // lg_generic_star_b_0009
    {43, 441, 1436, 438, 475, -229.0f, 234.0f, 1.0f}, // lg_generic_star_b_0010
    {43, 0, 1436, 439, 476, -237.0f, 228.0f, 1.0f}, // lg_generic_star_b_0011
    {43, 1377, 473, 433, 469, -236.0f, 222.0f, 1.0f}, // lg_generic_star_b_0012
    {40, 1609, 1597, 421, 446, -233.0f, 207.0f, 1.0f}, // lg_generic_star_b_0013
    {44, 790, 774, 365, 363, -224.0f, 128.0032f, 1.0f}, // lg_generic_star_b_0014
    {13, 1865, 1161, 164, 206, -78.0f, 101.0f, 1.0f}, // boss_explosion_0001
    {14, 0, 466, 330, 328, -161.0f, 159.0f, 1.0f}, // boss_explosion_0002
    {14, 0, 0, 452, 464, -220.0f, 229.0f, 1.0f}, // boss_explosion_0003
    {13, 1270, 1449, 593, 590, -273.0f, 286.0f, 1.0f}, // boss_explosion_0004
    {13, 1352, 0, 671, 662, -310.0f, 323.0f, 1.0f}, // boss_explosion_0005
    {13, 674, 0, 676, 706, -315.0f, 349.0f, 1.0f}, // boss_explosion_0006
    {13, 0, 0, 672, 724, -315.0f, 368.0f, 1.0f}, // boss_explosion_0007
    {13, 664, 726, 661, 721, -304.0f, 363.9507f, 1.0f}, // boss_explosion_0008
    {13, 0, 726, 662, 723, -307.0493f, 364.9752f, 1.0f}, // boss_explosion_0009
    {13, 0, 1451, 655, 559, -309.9821f, 302.0001f, 1.0f}, // boss_explosion_0010
    {13, 1352, 664, 646, 495, -301.0036f, 237.9508f, 1.0f}, // boss_explosion_0011
    {0, 789, 1819, 221, 219, -1.12f, 1.11f, 0.01f}, // death_card_mugshot_lvl2_1
};
static constexpr Decor decor[] = {
    {87, 4543.9f, 1118.0f, 0.65f, -0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1300, 0, -1, false, 5065.5227f, 20899.6202f}, // LevelArt/Sky/lv_2-1_sky-loop (1)
    {87, 582.9f, 1118.0f, 0.65f, -0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1300, 0, -1, false, -6251.6202f, 9582.4773f}, // LevelArt/Sky/lv_2-1_sky-loop
    {87, 8503.9f, 1118.0f, 0.65f, -0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1300, 0, -1, false, 16379.8084f, 32213.9059f}, // LevelArt/Sky/lv_2-1_sky-loop (2)
    {13, 22468.6f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -800, 0, -1, false, 34034.5606f, 40860.7728f}, // lArt/Fairground/FarHills/lv2-1_bg_far_hills_loop (9)
    {13, 17434.6f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -800, 0, -1, false, 25644.5606f, 32470.7728f}, // lArt/Fairground/FarHills/lv2-1_bg_far_hills_loop (7)
    {13, -184.4f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -800, 0, -1, false, -3720.4394f, 3105.7728f}, // LevelArt/Fairground/FarHills/lv2-1_bg_far_hills_loop
    {13, 4849.6f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -800, 0, -1, false, 4669.5606f, 11495.7728f}, // lArt/Fairground/FarHills/lv2-1_bg_far_hills_loop (2)
    {13, 12400.6f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -800, 0, -1, false, 17254.5606f, 24080.7728f}, // lArt/Fairground/FarHills/lv2-1_bg_far_hills_loop (5)
    {13, 19951.6f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -800, 0, -1, false, 29839.5606f, 36665.7728f}, // lArt/Fairground/FarHills/lv2-1_bg_far_hills_loop (8)
    {13, 14917.6f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -800, 0, -1, false, 21449.5606f, 28275.7728f}, // lArt/Fairground/FarHills/lv2-1_bg_far_hills_loop (6)
    {13, 9883.6f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -800, 0, -1, false, 13059.5606f, 19885.7728f}, // lArt/Fairground/FarHills/lv2-1_bg_far_hills_loop (4)
    {13, 7366.6f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -800, 0, -1, false, 8864.5606f, 15690.7728f}, // lArt/Fairground/FarHills/lv2-1_bg_far_hills_loop (3)
    {13, 2332.6f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -800, 0, -1, false, 474.5606f, 7300.7728f}, // lArt/Fairground/FarHills/lv2-1_bg_far_hills_loop (1)
    {86, 8134.3f, 254.5f, 0.25f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, false, 7239.0671f, 14452.3995f}, // elArt/Fairground/Hills/lv2-1_bg_close-hills-loop (2)
    {86, 19618.0f, 254.5f, 0.25f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, false, 22550.6671f, 29763.9995f}, // elArt/Fairground/Hills/lv2-1_bg_close-hills-loop (5)
    {86, 11962.2f, 254.5f, 0.25f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, false, 12342.9338f, 19556.2662f}, // elArt/Fairground/Hills/lv2-1_bg_close-hills-loop (3)
    {86, 4306.4f, 254.5f, 0.25f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, false, 2135.2005f, 9348.5329f}, // elArt/Fairground/Hills/lv2-1_bg_close-hills-loop (1)
    {86, 15790.1f, 254.5f, 0.25f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, false, 17446.8005f, 24660.1329f}, // elArt/Fairground/Hills/lv2-1_bg_close-hills-loop (4)
    {86, 478.5f, 254.5f, 0.25f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -500, 0, -1, false, -2968.6662f, 4244.6662f}, // LevelArt/Fairground/Hills/lv2-1_bg_close-hills-loop
    {35, 18341.637f, 385.0f, 0.2f, 0.2f, 0.5129f, 0.5129f, 0.0f, 255, 255, 255, 255, -400, 0, -1, false, 21708.8257f, 24145.2668f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_balloons (1)
    {35, 20743.6f, 611.0f, 0.2f, 0.2f, 0.5129f, 0.5129f, 0.0f, 255, 255, 255, 255, -400, 0, -1, false, 24711.278f, 27147.722f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_balloons
    {81, 19516.633f, 302.0f, 0.2f, 0.2f, 0.96f, 0.96f, 0.0f, 255, 255, 255, 255, -400, 0, -1, false, 23209.5548f, 25582.0277f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_balloons_far
    {121, 21108.0f, 322.8f, 0.2f, 0.2f, 0.5581f, 0.5581f, 0.0f, 255, 255, 255, 255, -400, 0, -1, false, 25194.8173f, 27575.1827f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_teal_umbrella
    {155, 22379.6f, 379.75f, 0.2f, 0.2f, 1.0f, 1.0f, 0.0f, 255, 213, 254, 255, -400, 0, -1, false, 26045.5635f, 29903.4365f}, // LevelArt/Fairground/BG/lv2-1_fg_far_big_tree_1
    {35, 16865.842f, 298.0f, 0.2f, 0.2f, 0.6f, 0.6f, 0.0f, 255, 255, 255, 255, -400, 0, -1, false, 19824.7313f, 22339.8737f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_balloons (2)
    {47, 22037.611f, 234.3669f, 0.15f, 0.15f, 0.8059f, 0.8059f, 0.0f, 255, 255, 255, 255, -300, 0, -1, false, 24273.7891f, 27579.4132f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_striped_tent
    {26, 19951.3478f, 152.5496f, 0.15f, 0.15f, 0.7187f, 0.7187f, 0.0f, 255, 255, 255, 255, -300, 0, -1, false, 22282.0699f, 24662.2779f}, // outside_posterSet_duo_01/lv2-1_bg_outside_post_1 (1)
    {56, 19810.4817f, 103.6777f, 0.15f, 0.15f, 0.7187f, 0.7187f, 0.0f, 255, 255, 255, 255, -300, 0, -1, false, 22167.5f, 24445.3982f}, // de_posterSet_duo_01/lv2-1_bg_outside_elephant_poster
    {67, 20488.805f, 139.0f, 0.15f, 0.15f, 0.95f, 0.9f, 0.0f, 255, 255, 255, 255, -300, 0, -1, false, 22763.6539f, 25445.2991f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_homey_wagon_1
    {21, 19291.5769f, 123.0827f, 0.15f, 0.15f, 0.7187f, 0.7187f, 0.0f, 255, 255, 255, 255, -300, 0, -1, false, 21532.926f, 23859.0197f}, // ide_posterSet_duo_01/lv2-1_bg_outside_post_rope_left
    {103, -492.5964f, 577.25f, 0.15f, 0.15f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -300, 0, -1, false, -2082.6419f, 923.5915f}, // LevelArt/Fairground/BG/lv2-1_fg_far_treetop_1_back
    {69, 19807.6069f, 283.4976f, 0.15f, 0.15f, 0.7187f, 0.7187f, -0.8311f, 255, 255, 255, 255, -300, 0, -1, false, 22219.0776f, 24387.0562f}, // e_posterSet_duo_01/lv2-1_bg_outside_poster_bunting_1
    {125, 19534.4991f, 90.741f, 0.15f, 0.15f, 0.7187f, 0.7187f, 0.0f, 255, 255, 255, 255, -300, 0, -1, false, 21853.3838f, 24110.1436f}, // tside_posterSet_duo_01/lv2-1_bg_outside_clown_poster
    {2, 20045.4981f, 120.2079f, 0.15f, 0.15f, 0.7187f, 0.7187f, 0.0f, 255, 255, 255, 255, -300, 0, -1, false, 22421.1605f, 24744.7175f}, // de_posterSet_duo_01/lv2-1_bg_outside_post_rope_right
    {124, 23754.377f, 339.6322f, 0.15f, 0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -300, 0, -1, false, 26400.8562f, 29491.7955f}, // LevelArt/BigSign/FG/lv2-1_fg_far_bush (1)
    {37, 19530.1869f, 285.51f, 0.15f, 0.15f, 0.7187f, 0.7187f, 0.6303f, 255, 255, 255, 255, -300, 0, -1, false, 21891.0101f, 24062.3708f}, // e_posterSet_duo_01/lv2-1_bg_outside_poster_bunting_2
    {26, 19393.633f, 151.8309f, 0.15f, 0.15f, 0.7187f, 0.7187f, 0.0f, 255, 255, 255, 255, -300, 0, -1, false, 21625.9348f, 24006.1428f}, // _bg_outside_posterSet_duo_01/lv2-1_bg_outside_post_1
    {90, 19673.9278f, 149.6748f, 0.15f, 0.15f, 0.7187f, 0.7187f, 0.0f, 255, 255, 255, 255, -300, 0, -1, false, 21956.1162f, 24335.4786f}, // _bg_outside_posterSet_duo_01/lv2-1_bg_outside_post_2
    {51, 19844.588f, 135.0f, 0.1f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -200, 0, -1, false, 20832.1542f, 23266.9302f}, // lArt/BigSign/BG/lv2-1_bg_outside_circus_wagon_cage_2
    {69, 22272.138f, 310.465f, 0.1f, 0.1f, 0.85f, 0.85f, 0.0f, 255, 255, 255, 255, -200, 0, -1, false, 23696.2098f, 25797.4302f}, // _posterSet_solo_01/lv2-1_bg_outside_poster_bunting_1
    {21, 21989.938f, 114.2f, 0.1f, 0.1f, 0.85f, 0.85f, 0.0f, 255, 255, 255, 255, -200, 0, -1, false, 23294.3487f, 25572.1802f}, // de_posterSet_solo_01/lv2-1_bg_outside_post_rope_left
    {81, 9405.127f, 477.75f, 0.1f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -200, 0, -1, false, 9388.3087f, 11511.9736f}, // LevelArt/Fairground/BG/lv2-1_bg_outside_balloons_far
    {2, 22552.723f, 117.515f, 0.1f, 0.1f, 0.85f, 0.85f, 0.0f, 255, 255, 255, 255, -200, 0, -1, false, 23921.082f, 26196.0802f}, // e_posterSet_solo_01/lv2-1_bg_outside_post_rope_right
    {81, 17595.79f, 589.6f, 0.1f, -0.045f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -200, 0, -1, false, 18489.0453f, 20612.7102f}, // lArt/Fairground/BG/lv2-1_bg_outside_balloons_far (1)
    {26, 22111.488f, 153.215f, 0.1f, 0.1f, 0.85f, 0.85f, 0.0f, 255, 255, 255, 255, -200, 0, -1, false, 23399.182f, 25737.458f}, // bg_outside_posterSet_solo_01/lv2-1_bg_outside_post_1
    {35, 16507.467f, 493.5f, 0.1f, 0.1f, 0.6687f, 0.6687f, 0.0f, 255, 255, 255, 255, -200, 0, -1, false, 17196.2067f, 19487.0533f}, // LevelArt/Fairground/BG/lv2-1_bg_outside_balloons
    {90, 22443.838f, 149.05f, 0.1f, 0.1f, 0.85f, 0.85f, 0.0f, 255, 255, 255, 255, -200, 0, -1, false, 23768.932f, 26106.2636f}, // bg_outside_posterSet_solo_01/lv2-1_bg_outside_post_2
    {137, 22274.688f, 78.5f, 0.1f, 0.1f, 0.85f, 0.85f, 0.0f, 255, 255, 255, 255, -200, 0, -1, false, 23652.2931f, 25847.0136f}, // _posterSet_solo_01/lv2-1_bg_outside_tightrope_poster
    {126, 19280.426f, 121.0f, 0.1f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -195, 0, -1, false, 20203.0853f, 22642.3058f}, // lArt/BigSign/BG/lv2-1_bg_outside_circus_wagon_cage_1
    {18, 448.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, -1296.6492f, 2192.6492f}, // Gameplay/Fairground/lv2-1_main_playable_ground_loop
    {18, 4260.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, 2515.3508f, 6004.6492f}, // eplay/Fairground/lv2-1_main_playable_ground_loop (2)
    {18, 8072.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, 6327.3508f, 9816.6492f}, // eplay/Fairground/lv2-1_main_playable_ground_loop (4)
    {18, 20106.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, 18361.3508f, 21850.6492f}, // eplay/Fairground/lv2-1_main_playable_ground_loop (9)
    {18, 16298.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, 14553.3508f, 18042.6492f}, // play/Fairground/lv2-1_main_playable_ground_loop (11)
    {18, 18202.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, 16457.3508f, 19946.6492f}, // play/Fairground/lv2-1_main_playable_ground_loop (10)
    {18, 9976.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, 8231.3508f, 11720.6492f}, // eplay/Fairground/lv2-1_main_playable_ground_loop (3)
    {18, -1460.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, -3204.6492f, 284.6492f}, // play/Fairground/lv2-1_main_playable_ground_loop (15)
    {18, 11882.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, 10137.3508f, 13626.6492f}, // play/Fairground/lv2-1_main_playable_ground_loop (13)
    {18, 14389.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, 12644.3508f, 16133.6492f}, // play/Fairground/lv2-1_main_playable_ground_loop (14)
    {18, 2356.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, 611.3508f, 4100.6492f}, // eplay/Fairground/lv2-1_main_playable_ground_loop (1)
    {18, 6168.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -50, 0, -1, false, 4423.3508f, 7912.6492f}, // eplay/Fairground/lv2-1_main_playable_ground_loop (5)
    {26, 913.0f, 288.4f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -48, 0, -1, false, -154.6992f, 1980.6992f}, // outside_posterSet_duo_01/lv2-1_bg_outside_post_1 (1)
    {129, 1325.0f, 224.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -48, 0, -1, false, 253.8508f, 2396.1492f}, // LevelArt/Fairground/BG/lv2-1_bg_outside_ticket_booth
    {26, 214.6f, 287.5f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -48, 0, -1, false, -853.0992f, 1282.2992f}, // _bg_outside_posterSet_duo_01/lv2-1_bg_outside_post_1
    {90, 565.6f, 284.8f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -48, 0, -1, false, -501.6492f, 1632.8492f}, // _bg_outside_posterSet_duo_01/lv2-1_bg_outside_post_2
    {45, 5886.078f, 306.0f, 0.05f, 0.05f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -47, 0, -1, false, 5066.2408f, 7325.5023f}, // Art/TrampolineTent/BG/lv2-1_bg_outside_homey_wagon_2
    {21, 86.8f, 251.5f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -47, 0, -1, false, -952.0992f, 1125.6992f}, // ide_posterSet_duo_01/lv2-1_bg_outside_post_rope_left
    {56, 736.6f, 227.2f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -47, 0, -1, false, -276.6492f, 1749.8492f}, // de_posterSet_duo_01/lv2-1_bg_outside_elephant_poster
    {2, 1030.9f, 247.9f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -47, 0, -1, false, -6.6492f, 2068.4492f}, // de_posterSet_duo_01/lv2-1_bg_outside_post_rope_right
    {125, 391.0f, 211.0f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -47, 0, -1, false, -610.9992f, 1392.9992f}, // tside_posterSet_duo_01/lv2-1_bg_outside_clown_poster
    {35, 4110.873f, 419.0f, 0.1f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -46, 0, -1, false, 3289.1232f, 5846.1502f}, // LevelArt/TrampolineTent/BG/lv2-1_bg_outside_balloons
    {4, 944.0f, 58.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -45, 0, -1, false, 21.8508f, 1866.1492f}, // Art/Fairground/BG/lv2-1_bg_outside_opening_soon_sign
    {15, 2033.0f, 427.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -45, 0, -1, false, 805.3508f, 3260.6492f}, // LevelArt/TrampolineTent/BG/lv2-1_pit_tent_tent_back
    {15, 5131.0f, 427.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -45, 0, -1, false, 3903.3508f, 6358.6492f}, // elArt/TrampolineTent/BG/lv2-1_pit_tent_tent_back (3)
    {15, 3610.0f, 427.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -45, 0, -1, false, 2382.3508f, 4837.6492f}, // elArt/TrampolineTent/BG/lv2-1_pit_tent_tent_back (2)
    {15, 6633.0f, 427.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -45, 0, -1, false, 5405.3508f, 7860.6492f}, // elArt/TrampolineTent/BG/lv2-1_pit_tent_tent_back (1)
    {100, 5864.0f, 453.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -45, 0, -1, false, 4661.8508f, 7066.1492f}, // /TrampolineTent/BG/lv2-1_tramp_tent_tent_doorway (2)
    {154, 9845.873f, 307.75f, 0.05f, 0.05f, 0.9159f, 0.9159f, 0.0f, 255, 255, 255, 255, -45, 0, -1, false, 9287.5579f, 11440.5957f}, // evelArt/Fairground/BG/lv2-1_bg_outside_homey_wagon_4
    {100, 2817.0f, 453.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -45, 0, -1, false, 1614.8508f, 4019.1492f}, // lArt/TrampolineTent/BG/lv2-1_tramp_tent_tent_doorway
    {159, 8922.401f, 299.75f, 0.05f, 0.05f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, -45, 0, -1, false, 8295.2124f, 10488.7897f}, // t/Fairground/BG/lv2-1_bg_outside_rickety_green_wagon
    {100, 4356.0f, 453.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -45, 0, -1, false, 3153.8508f, 5558.1492f}, // /TrampolineTent/BG/lv2-1_tramp_tent_tent_doorway (1)
    {15, 15549.0f, 471.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -40, 0, -1, false, 14321.3508f, 16776.6492f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_tent_back (6)
    {15, 12462.0f, 471.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -40, 0, -1, false, 11234.3508f, 13689.6492f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_tent_back (2)
    {15, 13234.0f, 471.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -40, 0, -1, false, 12006.3508f, 14461.6492f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_tent_back (3)
    {15, 11691.0f, 471.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -40, 0, -1, false, 10463.3508f, 12918.6492f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_tent_back (1)
    {15, 10922.0f, 471.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -40, 0, -1, false, 9694.3508f, 12149.6492f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_tent_back
    {15, 14775.0f, 471.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -40, 0, -1, false, 13547.3508f, 16002.6492f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_tent_back (5)
    {15, 14003.0f, 471.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -40, 0, -1, false, 12775.3508f, 15230.6492f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_tent_back (4)
    {87, 8503.9f, 1118.0f, 0.65f, -0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -39, 0, -1, true, 16379.8084f, 32213.9059f}, // LevelArt/Sky_TentMasked/lv_2-1_sky-loop (3)
    {87, 582.8999f, 1118.0f, 0.65f, -0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -39, 0, -1, true, -6251.6205f, 9582.4771f}, // LevelArt/Sky_TentMasked/lv_2-1_sky-loop (3)
    {71, 14401.0f, 342.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -39, 0, -1, false, 13222.3508f, 15579.6492f}, // elArt/PitTent/BG/lv2-1_pit_tent_back_tent_post_2 (5)
    {134, 15166.0f, 367.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -39, 0, -1, false, 13990.3508f, 16341.6492f}, // elArt/PitTent/BG/lv2-1_pit_tent_back_tent_post_1 (5)
    {134, 12084.0f, 367.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -39, 0, -1, false, 10908.3508f, 13259.6492f}, // elArt/PitTent/BG/lv2-1_pit_tent_back_tent_post_1 (3)
    {71, 12858.0f, 342.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -39, 0, -1, false, 11679.3508f, 14036.6492f}, // elArt/PitTent/BG/lv2-1_pit_tent_back_tent_post_2 (4)
    {87, 4543.9f, 1118.0f, 0.65f, -0.6f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -39, 0, -1, true, 5065.5227f, 20899.6202f}, // LevelArt/Sky_TentMasked/lv_2-1_sky-loop (4)
    {71, 11319.0f, 342.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -39, 0, -1, false, 10140.3508f, 12497.6492f}, // elArt/PitTent/BG/lv2-1_pit_tent_back_tent_post_2 (3)
    {134, 13623.0f, 367.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -39, 0, -1, false, 12447.3508f, 14798.6492f}, // elArt/PitTent/BG/lv2-1_pit_tent_back_tent_post_1 (4)
    {13, 4849.6f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -38, 0, -1, true, 4669.5606f, 11495.7728f}, // ound/FarHills_TentMasked/lv2-1_bg_far_hills_loop (7)
    {13, 2332.6f, 315.5f, 0.4f, 0.06f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -38, 0, -1, true, 474.5606f, 7300.7728f}, // ound/FarHills_TentMasked/lv2-1_bg_far_hills_loop (8)
    {86, 4306.4f, 254.5f, 0.25f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -37, 0, -1, true, 2135.2005f, 9348.5329f}, // ground/HillsTentMasked/lv2-1_bg_close-hills-loop (6)
    {86, 478.5f, 254.5f, 0.25f, 0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -37, 0, -1, true, -2968.6662f, 4244.6662f}, // ground/HillsTentMasked/lv2-1_bg_close-hills-loop (6)
    {119, 3493.0f, 368.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -35, 0, -1, false, 2541.3508f, 4444.6492f}, // elArt/TrampolineTent/BG/lv2-1_tramp_tent_tent_window
    {119, 5256.0f, 368.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -35, 0, -1, false, 4304.3508f, 6207.6492f}, // t/TrampolineTent/BG/lv2-1_tramp_tent_tent_window (1)
    {40, 18811.287f, 109.9f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -31, 0, -1, false, 17910.0878f, 19712.4862f}, // Art/Fairground/BG/lv2-1_bg_outside_wagon_ladder_back
    {47, 8770.0f, 372.0f, 0.0f, 0.0f, 0.7795f, 0.7795f, 0.0f, 255, 255, 255, 255, -30, 0, -1, false, 7385.3023f, 10154.6977f}, // LevelArt/Fairground/BG/lv2-1_bg_outside_striped_tent
    {110, 18571.0f, 282.0f, 0.0f, 0.0f, 0.85f, 0.85f, 0.0f, 255, 255, 255, 255, -30, 0, -1, false, 17514.5258f, 19627.4742f}, // lArt/Fairground/BG/lv2-1_bg_outside_circus_wagon_red
    {126, 18481.22f, 291.35f, 0.05f, -0.03f, 0.8f, 0.8f, 0.0f, 249, 255, 235, 255, -30, 0, -1, false, 18363.4429f, 20544.3886f}, // t/Fairground/BG/lv2-1_bg_outside_circus_wagon_cage_1
    {132, 7435.551f, 281.75f, 0.05f, 0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -30, 0, -1, false, 6760.4229f, 8893.3686f}, // evelArt/Fairground/BG/lv2-1_bg_outside_homey_wagon_3
    {51, 16514.064f, 335.75f, 0.05f, 0.05f, 0.85f, 0.85f, 0.0f, 255, 255, 255, 255, -30, 0, -1, false, 16278.3051f, 18488.1455f}, // t/Fairground/BG/lv2-1_bg_outside_circus_wagon_cage_2
    {151, 18787.29f, 106.2f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -29, 0, -1, false, 17893.2908f, 19681.2892f}, // rt/Fairground/BG/lv2-1_bg_outside_wagon_ladder_front
    {10, 7613.0425f, 128.95f, 0.05f, 0.05f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -29, 0, -1, false, 7119.3614f, 8908.0965f}, // LevelArt/Fairground/BG/lv2-1_bg_outside_paintcan (1)
    {10, 18746.828f, 57.4f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -28, 0, -1, false, 17897.1788f, 19596.4772f}, // LevelArt/Fairground/BG/lv2-1_bg_outside_paintcan
    {81, 6495.809f, 507.5f, 0.1f, 0.1f, 1.2666f, 1.2666f, 0.0f, 255, 255, 255, 255, -28, 0, -1, false, 6106.4126f, 8328.7185f}, // lArt/Fairground/BG/lv2-1_bg_outside_balloons_far (2)
    {74, 18919.254f, 119.669f, 0.05f, -0.02f, 0.7699f, 0.7699f, 0.0f, 245, 255, 229, 255, -25, 0, -1, false, 18895.0887f, 20934.9197f}, // /Fairground/BG/lv2-1_bg_outside_patterned-platform_2
    {147, 15555.0f, 483.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -25, 0, -1, false, 14279.8508f, 16830.1492f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_rope_ladder
    {23, 16704.674f, 406.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -20, 0, -1, false, 15183.5248f, 18225.8232f}, // round/BG/lv2-1_bg_outside_striped_tent_with_entrance
    {67, 7437.0f, 294.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -20, 0, -1, false, 6278.8508f, 8595.1492f}, // evelArt/Fairground/BG/lv2-1_bg_outside_homey_wagon_1
    {109, 9905.091f, 150.5876f, 0.05f, -0.02f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -20, 0, -1, false, 9530.9914f, 11321.8318f}, // LevelArt/Fairground/BG/lv2-1_bg_outside_pail (1)
    {109, 19060.188f, 104.0f, 0.05f, -0.02f, 1.0f, 1.0f, 0.0f, 209, 225, 188, 255, -20, 0, -1, false, 19167.9356f, 20958.776f}, // LevelArt/Fairground/BG/lv2-1_bg_outside_pail
    {83, 27033.0f, 603.7f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -19, 0, -1, false, 26167.8508f, 27898.1492f}, // Gameplay/BigSign/Exit
    {130, 7593.3f, 86.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -15, 0, -1, false, 6678.1508f, 8508.4492f}, // _outside_homey_wagon_1/lv2-1_bg_outside_wagon_ladder
    {4, 20456.0f, 49.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -15, 0, -1, false, 19533.8508f, 21378.1492f}, // Fairground/BG/lv2-1_bg_outside_opening_soon_sign (1)
    {90, 17734.5409f, 275.5129f, 0.0f, 0.0f, 0.9f, 0.9f, 0.2344f, 255, 255, 255, 255, -10, 0, -1, false, 16667.2917f, 18801.7901f}, // bg_outside_posterSet_trio_01/lv2-1_bg_outside_post_2
    {90, 18432.024f, 281.0667f, 0.0f, 0.0f, 0.9f, 0.9f, 0.2344f, 255, 255, 255, 255, -10, 0, -1, false, 17364.7748f, 19499.2732f}, // utside_posterSet_trio_01/lv2-1_bg_outside_post_2 (1)
    {90, 9973.1f, 296.7f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -10, 0, -1, false, 8905.8508f, 11040.3492f}, // bg_outside_posterSet_solo_01/lv2-1_bg_outside_post_2
    {26, 9621.2f, 301.11f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -10, 0, -1, false, 8553.5008f, 10688.8992f}, // bg_outside_posterSet_solo_01/lv2-1_bg_outside_post_1
    {26, 17381.7365f, 275.8695f, 0.0f, 0.0f, 0.9f, 0.9f, 0.2344f, 255, 255, 255, 255, -10, 0, -1, false, 16314.0373f, 18449.4357f}, // bg_outside_posterSet_trio_01/lv2-1_bg_outside_post_1
    {26, 18080.127f, 279.6269f, 0.0f, 0.0f, 0.9f, 0.9f, 0.2344f, 255, 255, 255, 255, -10, 0, -1, false, 17012.4278f, 19147.8262f}, // utside_posterSet_trio_01/lv2-1_bg_outside_post_1 (1)
    {2, 10088.39f, 263.31f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -9, 0, -1, false, 9050.8408f, 11125.9392f}, // e_posterSet_solo_01/lv2-1_bg_outside_post_rope_right
    {21, 17255.8922f, 237.5543f, 0.0f, 0.0f, 0.9f, 0.9f, 0.2344f, 255, 255, 255, 255, -9, 0, -1, false, 16216.993f, 18294.7914f}, // de_posterSet_trio_01/lv2-1_bg_outside_post_rope_left
    {69, 17552.0538f, 443.0677f, 0.0f, 0.0f, 0.9f, 0.9f, 0.2344f, 255, 255, 255, 255, -9, 0, -1, false, 16597.3046f, 18506.803f}, // terSet_trio_01/lv2-1_bg_outside_poster_bunting_1 (1)
    {69, 9791.3f, 467.61f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -9, 0, -1, false, 8836.5508f, 10746.0492f}, // _posterSet_solo_01/lv2-1_bg_outside_poster_bunting_1
    {37, 17902.1362f, 448.1001f, 0.0f, 0.0f, 0.9f, 0.9f, 0.2344f, 255, 255, 255, 255, -9, 0, -1, false, 16945.587f, 18858.6854f}, // _posterSet_trio_01/lv2-1_bg_outside_poster_bunting_2
    {137, 9794.0f, 222.0f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -9, 0, -1, false, 8794.7008f, 10793.2992f}, // _posterSet_solo_01/lv2-1_bg_outside_tightrope_poster
    {140, 17902.2341f, 204.1984f, 0.0f, 0.0f, 0.9f, 0.9f, 0.2344f, 255, 255, 255, 255, -9, 0, -1, false, 16899.3349f, 18905.1333f}, // side_posterSet_trio_01/lv2-1_bg_outside_snake_poster
    {146, 17555.7149f, 208.1807f, 0.0f, 0.0f, 0.9f, 0.9f, 0.2344f, 255, 255, 255, 255, -9, 0, -1, false, 16548.7657f, 18562.6641f}, // _posterSet_trio_01/lv2-1_bg_outside_strongman-poster
    {156, 18251.398f, 213.7271f, 0.0f, 0.0f, 0.9f, 0.9f, 0.2344f, 255, 255, 255, 255, -9, 0, -1, false, 17245.7988f, 19256.9972f}, // sterSet_trio_01/lv2-1_bg_outside_bearded_lady_poster
    {69, 18251.3333f, 449.5288f, 0.0f, 0.0f, 0.9f, 0.9f, 0.9705f, 255, 255, 255, 255, -9, 0, -1, false, 17296.5841f, 19206.0825f}, // _posterSet_trio_01/lv2-1_bg_outside_poster_bunting_1
    {2, 18548.2556f, 249.142f, 0.0f, 0.0f, 0.9f, 0.9f, 0.2344f, 255, 255, 255, 255, -9, 0, -1, false, 17510.7064f, 19585.8048f}, // e_posterSet_trio_01/lv2-1_bg_outside_post_rope_right
    {21, 9492.5f, 259.8f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, -9, 0, -1, false, 8453.6008f, 10531.3992f}, // de_posterSet_solo_01/lv2-1_bg_outside_post_rope_left
    {18, 27731.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, false, 25986.3508f, 29475.6492f}, // play/Fairground/lv2-1_main_playable_ground_loop (12)
    {18, 22014.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, false, 20269.3508f, 23758.6492f}, // eplay/Fairground/lv2-1_main_playable_ground_loop (6)
    {18, 25822.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, false, 24077.3508f, 27566.6492f}, // eplay/Fairground/lv2-1_main_playable_ground_loop (8)
    {18, 23918.0f, -86.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -5, 0, -1, false, 22173.3508f, 25662.6492f}, // eplay/Fairground/lv2-1_main_playable_ground_loop (7)
    {20, 15018.0f, -27.0f, 0.0f, 0.0f, 0.8877f, 1.0f, 0.0f, 255, 255, 255, 255, -4, 0, -1, false, 13839.8508f, 16196.1492f}, // Gameplay/PitTent/lv2-1_pit_tent_ring_pit_loop (5)
    {20, 11225.0f, -27.0f, 0.0f, 0.0f, 0.8875f, 1.0f, 0.0f, 255, 255, 255, 255, -4, 0, -1, false, 10046.8508f, 12403.1492f}, // Gameplay/PitTent/lv2-1_pit_tent_ring_pit_loop
    {20, 13508.7f, -27.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -4, 0, -1, false, 12330.5508f, 14686.8492f}, // Gameplay/PitTent/lv2-1_pit_tent_ring_pit_loop (3)
    {20, 11957.2f, -27.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -4, 0, -1, false, 10779.0508f, 13135.3492f}, // Gameplay/PitTent/lv2-1_pit_tent_ring_pit_loop (1)
    {20, 12734.0f, -27.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -4, 0, -1, false, 11555.8508f, 13912.1492f}, // Gameplay/PitTent/lv2-1_pit_tent_ring_pit_loop (2)
    {20, 14285.0f, -27.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -3, 0, -1, false, 13106.8508f, 15463.1492f}, // Gameplay/PitTent/lv2-1_pit_tent_ring_pit_loop (4)
    {94, 13357.4f, 112.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -3, 0, -1, false, 12363.7508f, 14351.0492f}, // ay/PitTent/lv2-1_pit_tent_ring_floor_edge_loop_1 (1)
    {94, 11318.6f, 112.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -3, 0, -1, false, 10324.9508f, 12312.2492f}, // meplay/PitTent/lv2-1_pit_tent_ring_floor_edge_loop_1
    {53, 14377.08f, 111.7f, 0.0f, 0.0f, 1.0f, 1.0f, -0.05f, 255, 255, 255, 255, -2, 0, -1, false, 12771.9308f, 15982.2292f}, // ay/PitTent/lv2-1_pit_tent_ring_floor_edge_loop_2 (1)
    {58, 10996.4f, 80.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.3928f, 255, 255, 255, 255, -2, 0, -1, false, 10080.2508f, 11912.5492f}, // Gameplay/PitTent/lv2-1_pit_tent_ring_floor_edge_left
    {53, 12338.0f, 112.4f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -2, 0, -1, false, 10732.8508f, 13943.1492f}, // meplay/PitTent/lv2-1_pit_tent_ring_floor_edge_loop_2
    {7, 21783.0f, 805.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, false, 20011.8508f, 23554.1492f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_grid_loop
    {7, 23746.5f, 805.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, false, 21975.3508f, 25517.6492f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_grid_loop (1)
    {158, 20311.0f, 805.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, false, 18940.8508f, 21681.1492f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_grid_start
    {177, 25508.0f, 805.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, false, 23937.8508f, 27078.1492f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_grid_end
    {179, 15248.2f, 46.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -1, 0, -1, false, 14309.0508f, 16187.3492f}, // ameplay/PitTent/lv2-1_pit_tent_ring_floor_edge_right
    {11, 1607.0f, 423.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, false, 304.8508f, 2909.1492f}, // lineTent/BG/lv2-1_tramp_tent_tent_curtains_back_left
    {48, 11707.7f, 180.8f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, false, 10720.0508f, 12695.3492f}, // meplay/PitTent/lv2-1_pit_tent_back_ring_centre_1 (5)
    {62, 0.0f, 193.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 2, false, 24495.8508f, 26488.1492f}, // Gameplay/BigSign/Platform_Floating_T2/Letter (1)
    {64, -15.7f, 190.6f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 4, false, 24004.6508f, 26031.9492f}, // Gameplay/BigSign/Platform_Floating_A2/Letter (1)
    {75, -33.0f, 224.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 3, false, 20612.8508f, 22595.1492f}, // Gameplay/BigSign/Platform_Floating_C1/Letter (1)
    {107, 0.0f, 211.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 11, false, 21536.8508f, 23527.1492f}, // Gameplay/BigSign/Platform_Floating_S1/Letter (1)
    {112, 10983.9f, 33.9f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, false, 10007.7508f, 11960.0492f}, // Gameplay/PitTent/lv2-1_pit_tent_back_ring_left_1 (1)
    {118, 0.0f, 195.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 1, false, 22678.8508f, 24665.1492f}, // Gameplay/BigSign/Platform_Floating_T1/Letter (1)
    {48, 12718.7f, 180.8f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, false, 11731.0508f, 13706.3492f}, // meplay/PitTent/lv2-1_pit_tent_back_ring_centre_1 (4)
    {30, 15251.4f, 109.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, false, 14312.2508f, 16190.5492f}, // ameplay/PitTent/lv2-1_pit_tent_back_ring_right_1 (1)
    {142, 0.0f, 200.7f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 12, false, 24941.8508f, 26930.1492f}, // Gameplay/BigSign/Platform_Floating_S2/Letter (1)
    {143, 6931.0f, 409.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, false, 5631.3508f, 8230.6492f}, // ineTent/BG/lv2-1_tramp_tent_tent_curtains_back_right
    {145, -12.1f, 193.4f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 9, false, 23139.7508f, 25134.0492f}, // Gameplay/BigSign/Platform_Floating_R1/Letter (1)
    {148, -13.9f, 214.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 0, false, 21092.9508f, 23059.2492f}, // Gameplay/BigSign/Platform_Floating_K1/Letter (1)
    {48, 13735.7f, 180.8f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, false, 12748.0508f, 14723.3492f}, // meplay/PitTent/lv2-1_pit_tent_back_ring_centre_1 (3)
    {165, 16008.0f, 366.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, false, 14642.8508f, 17373.1492f}, // t/PitTent/BG/lv2-1_pit_tent_tent_curtains_back_right
    {166, 0.0f, 199.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 7, false, 20166.3508f, 22183.6492f}, // Gameplay/BigSign/Platform_Floating_A1/Letter
    {22, 10805.0f, -173.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, false, 9930.3508f, 11679.6492f}, // LevelArt/PitTent/FG/lv2-1_fg_far_tophat
    {168, 0.0f, 207.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 5, false, 19725.8508f, 21712.1492f}, // Gameplay/BigSign/Platform_Floating_N1/Letter
    {169, 0.0f, 210.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 6, false, 22114.8508f, 24107.1492f}, // Gameplay/BigSign/Platform_Floating_&/Letter (1)
    {170, -17.0f, 192.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 10, false, 23579.8508f, 25550.1492f}, // Gameplay/BigSign/Platform_Floating_E1/Letter (1)
    {174, 10493.0f, 452.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, -1, false, 9183.8508f, 11802.1492f}, // rt/PitTent/BG/lv2-1_pit_tent_tent_curtains_back_left
    {142, 0.0f, 209.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 0, 8, false, 19260.8508f, 21249.1492f}, // Gameplay/BigSign/Platform_Floating_S1/Letter
    {0, 27631.0f, 361.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 26402.8938f, 28859.1062f}, // Gameplay/BigSign/lv2-1_bg_outside_sweet_spot
    {8, 13037.0f, 181.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 12104.8508f, 13969.1492f}, // meplay/PitTent/lv2-1_pit_tent_back_ring_centre_2 (6)
    {28, 15709.0f, -67.4f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 14537.3508f, 16880.6492f}, // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_right
    {61, 14898.4f, 181.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 13886.7508f, 15910.0492f}, // ameplay/PitTent/lv2-1_pit_tent_back_ring_right_2 (1)
    {8, 14054.0f, 181.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 13121.8508f, 14986.1492f}, // meplay/PitTent/lv2-1_pit_tent_back_ring_centre_2 (5)
    {71, 4753.0f, 468.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 3574.3508f, 5931.6492f}, // rampolineTent/BG/lv2-1_pit_tent_back_tent_post_2 (1)
    {71, 3230.0f, 468.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 2051.3508f, 4408.6492f}, // rt/TrampolineTent/BG/lv2-1_pit_tent_back_tent_post_2
    {113, 19946.0f, -84.0f, 0.0f, 0.0f, 0.9f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 18929.3508f, 20962.6492f}, // meplay/BigSign/lv2-1_bg_outside_patterned-platform_1
    {116, 11325.5f, 180.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 10313.8508f, 12337.1492f}, // Gameplay/PitTent/lv2-1_pit_tent_back_ring_left_2 (1)
    {71, 6257.0f, 468.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 5078.3508f, 7435.6492f}, // rampolineTent/BG/lv2-1_pit_tent_back_tent_post_2 (2)
    {8, 12026.0f, 181.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 11093.8508f, 12958.1492f}, // meplay/PitTent/lv2-1_pit_tent_back_ring_centre_2 (7)
    {136, 10615.0f, -67.4f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 9396.3508f, 11833.6492f}, // Gameplay/PitTent/lv2-1_pit_tent_pit_ramp_left
    {134, 2427.0f, 468.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 1251.3508f, 3602.6492f}, // rt/TrampolineTent/BG/lv2-1_pit_tent_back_tent_post_1
    {8, 14563.0f, 181.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 13630.8508f, 15495.1492f}, // meplay/PitTent/lv2-1_pit_tent_back_ring_centre_2 (4)
    {134, 4006.0f, 468.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 2830.3508f, 5181.6492f}, // rampolineTent/BG/lv2-1_pit_tent_back_tent_post_1 (1)
    {134, 5510.0f, 468.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 0, -1, false, 4334.3508f, 6685.6492f}, // rampolineTent/BG/lv2-1_pit_tent_back_tent_post_1 (2)
    {115, 26851.0f, 391.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 0, -1, false, 25570.3508f, 28131.6492f}, // Gameplay/BigSign/lv2-1_bg_outside_hot_dog_stand
    {42, 14379.0f, 182.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 0, -1, false, 13391.3508f, 15366.6492f}, // meplay/PitTent/lv2-1_pit_tent_back_ring_centre_3 (3)
    {42, 12351.0f, 182.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 0, -1, false, 11363.3508f, 13338.6492f}, // meplay/PitTent/lv2-1_pit_tent_back_ring_centre_3 (5)
    {42, 13362.0f, 182.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 0, -1, false, 12374.3508f, 14349.6492f}, // meplay/PitTent/lv2-1_pit_tent_back_ring_centre_3 (4)
    {5, 6200.0f, 632.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 3, 0, -1, false, 5147.8508f, 7252.1492f}, // rampolineTent/BG/lv2-1_pit_tent_drapey_curtain_1 (2)
    {5, 3894.0f, 736.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 3, 0, -1, false, 2841.8508f, 4946.1492f}, // rampolineTent/BG/lv2-1_pit_tent_drapey_curtain_1 (1)
    {36, 20209.0f, 805.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 3, 0, -1, false, 18774.3508f, 21643.6492f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_big_sign_start
    {60, 12853.0f, 725.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 3, 0, -1, false, 11864.3508f, 13841.6492f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_drapey_curtain_2
    {139, 25922.0f, 812.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 3, 0, -1, false, 24487.8508f, 27356.1492f}, // LevelArt/BigSign/BG/lv2-1_bg_outside_big_sign_end
    {5, 11285.0f, 725.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 3, 0, -1, false, 10232.8508f, 12337.1492f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_drapey_curtain_1
    {5, 2305.0f, 646.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 3, 0, -1, false, 1252.8508f, 3357.1492f}, // rt/TrampolineTent/BG/lv2-1_pit_tent_drapey_curtain_1
    {5, 14664.0f, 679.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 3, 0, -1, false, 13611.8508f, 15716.1492f}, // elArt/PitTent/BG/lv2-1_pit_tent_drapey_curtain_1 (1)
    {122, 20196.0f, 814.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 4, 0, -1, false, 18779.3508f, 21612.6492f}, // ig_sign_start/lv2-1_bg_outside_big_sign_start_lights
    {160, 25922.0f, 812.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 4, 0, -1, false, 24494.3508f, 27349.6492f}, // de_big_sign_end/lv2-1_bg_outside_big_sign_end_lights
    {9, 0.0f, 7.0f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 5, 0, 9, false, 23137.5508f, 25160.4492f}, // Gameplay/BigSign/Platform_Floating_R1/Plank (1)
    {12, 0.0f, 7.5f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 5, 0, 12, false, 24923.6508f, 26948.3492f}, // Gameplay/BigSign/Platform_Floating_S2/Plank (1)
    {17, 0.0f, 20.0f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 5, 0, 6, false, 22099.1008f, 24122.8992f}, // Gameplay/BigSign/Platform_Floating_&/Plank (1)
    {17, 0.0f, 7.0f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 5, 0, 10, false, 23570.1008f, 25593.8992f}, // Gameplay/BigSign/Platform_Floating_E1/Plank (1)
    {17, 0.0f, 13.8f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 5, 0, 8, false, 19243.1008f, 21266.8992f}, // Gameplay/BigSign/Platform_Floating_S1/Plank
    {12, 11.0f, 13.8f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 5, 0, 5, false, 19717.6508f, 21742.3492f}, // Gameplay/BigSign/Platform_Floating_N1/Plank
    {39, 11110.0f, -155.0f, 0.0f, 0.0f, -0.6761f, 0.6761f, -11.535f, 255, 255, 255, 255, 5, 0, -1, false, 10157.5686f, 12062.4314f}, // LevelArt/PitTent/FG/lv2-1_fg_far_ladder
    {12, 0.0f, 20.8f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 5, 0, 0, false, 21077.6508f, 23102.3492f}, // Gameplay/BigSign/Platform_Floating_K1/Plank (1)
    {12, 0.0f, 6.8f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 5, 0, 2, false, 24479.6508f, 26504.3492f}, // Gameplay/BigSign/Platform_Floating_T2/Plank (1)
    {9, 9.0f, 6.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 5, 0, 7, false, 20147.8508f, 22220.1492f}, // Gameplay/BigSign/Platform_Floating_A1/Plank
    {120, 19836.0f, 626.0f, 0.0f, 0.0f, 0.82f, 0.82f, 0.0f, 255, 255, 255, 255, 5, 0, -1, false, 18592.5708f, 21079.4292f}, // Gameplay/BigSign/lv2-1_bg_outside_rope-ladder
    {17, 0.0f, 20.0f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 5, 0, 3, false, 20625.1008f, 22648.8992f}, // Gameplay/BigSign/Platform_Floating_C1/Plank (1)
    {9, 0.0f, 17.8f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 5, 0, 11, false, 21520.5508f, 23543.4492f}, // Gameplay/BigSign/Platform_Floating_S1/Plank (1)
    {9, 0.0f, 7.9f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 5, 0, 4, false, 23997.8508f, 26070.1492f}, // Gameplay/BigSign/Platform_Floating_A2/Plank (1)
    {12, 0.0f, 5.8f, 0.0f, 0.0f, 0.9f, 0.9f, 0.0f, 255, 255, 255, 255, 5, 0, 1, false, 22659.6508f, 24684.3492f}, // Gameplay/BigSign/Platform_Floating_T1/Plank (1)
    {183, 17007.0f, 75.0f, 0.0f, 0.0f, 0.8664f, 0.8664f, 0.0f, 255, 255, 255, 255, 15, 0, -1, false, 16082.2691f, 17931.7309f}, // evelArt/Fairground/BG/lv2-1_bg_outside_carnival_sign
    {24, 6084.8f, -34.7f, 0.0f, 0.0f, 0.66f, 1.0f, 0.0f, 255, 255, 255, 255, 85, 0, -1, false, 4684.6508f, 7484.9492f}, // /TrampolineTent/lv2-1_tramp_tent_ring_floor_loop (3)
    {24, 5073.0f, -34.7f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 85, 0, -1, false, 3672.8508f, 6473.1492f}, // /TrampolineTent/lv2-1_tramp_tent_ring_floor_loop (2)
    {24, 2636.0f, -34.7f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 86, 0, -1, false, 1235.8508f, 4036.1492f}, // play/TrampolineTent/lv2-1_tramp_tent_ring_floor_loop
    {24, 3855.0f, -34.7f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 86, 0, -1, false, 2454.8508f, 5255.1492f}, // /TrampolineTent/lv2-1_tramp_tent_ring_floor_loop (1)
    {34, 4948.0686f, -4.255f, 0.0f, 0.0f, 1.0f, 0.94f, -0.6708f, 255, 255, 255, 255, 87, 0, -1, false, 4026.9194f, 5869.2178f}, // rrier_2/lv2-1_main_playable_hanging_barrier_shadow_2
    {30, 6386.4f, 100.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 90, 0, -1, false, 5447.2508f, 7325.5492f}, // play/TrampolineTent/lv2-1_pit_tent_back_ring_right_1
    {48, 3853.7f, 172.1f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 90, 0, -1, false, 2866.0508f, 4841.3492f}, // TrampolineTent/lv2-1_pit_tent_back_ring_centre_1 (1)
    {112, 2114.9f, 25.2f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 90, 0, -1, false, 1138.7508f, 3091.0492f}, // eplay/TrampolineTent/lv2-1_pit_tent_back_ring_left_1
    {48, 4870.7f, 172.1f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 90, 0, -1, false, 3883.0508f, 5858.3492f}, // TrampolineTent/lv2-1_pit_tent_back_ring_centre_1 (2)
    {48, 2838.7f, 172.1f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 90, 0, -1, false, 1851.0508f, 3826.3492f}, // lay/TrampolineTent/lv2-1_pit_tent_back_ring_centre_1
    {8, 4172.0f, 172.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 91, 0, -1, false, 3239.8508f, 5104.1492f}, // TrampolineTent/lv2-1_pit_tent_back_ring_centre_2 (1)
    {61, 6033.4f, 172.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 91, 0, -1, false, 5021.7508f, 7045.0492f}, // play/TrampolineTent/lv2-1_pit_tent_back_ring_right_2
    {8, 5698.0f, 172.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 91, 0, -1, false, 4765.8508f, 6630.1492f}, // TrampolineTent/lv2-1_pit_tent_back_ring_centre_2 (3)
    {8, 3157.0f, 172.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 91, 0, -1, false, 2224.8508f, 4089.1492f}, // lay/TrampolineTent/lv2-1_pit_tent_back_ring_centre_2
    {116, 2456.5f, 171.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 91, 0, -1, false, 1444.8508f, 3468.1492f}, // eplay/TrampolineTent/lv2-1_pit_tent_back_ring_left_2
    {8, 5189.0f, 172.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 91, 0, -1, false, 4256.8508f, 6121.1492f}, // TrampolineTent/lv2-1_pit_tent_back_ring_centre_2 (2)
    {42, 5514.0f, 173.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 92, 0, -1, false, 4526.3508f, 6501.6492f}, // TrampolineTent/lv2-1_pit_tent_back_ring_centre_3 (2)
    {102, 6804.0f, -78.7f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 92, 0, -1, false, 5590.8508f, 8017.1492f}, // rampolineTent/lv2-1_tramp_tent_trampoline_ramp_right
    {42, 3482.0f, 173.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 92, 0, -1, false, 2494.3508f, 4469.6492f}, // lay/TrampolineTent/lv2-1_pit_tent_back_ring_centre_3
    {77, 2874.0f, 400.0f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 95, 0, -1, false, 1629.3508f, 4118.6492f}, // ng_barrier_1/lv2-1_tramp_tent_hanging_barrier_1_back
    {77, 3751.0f, 400.0f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 95, 0, -1, false, 2506.3508f, 4995.6492f}, // arrier_1 (2)/lv2-1_tramp_tent_hanging_barrier_1_back
    {77, 5705.6f, 400.0f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 95, 0, -1, false, 4460.9508f, 6950.2492f}, // arrier_1 (1)/lv2-1_tramp_tent_hanging_barrier_1_back
    {172, 4939.0f, 417.0f, 0.0f, 0.0f, 1.0f, 0.94f, -0.6708f, 255, 255, 255, 255, 95, 0, -1, false, 3691.3508f, 6186.6492f}, // ng_barrier_2/lv2-1_tramp_tent_hanging_barrier_2_back
    {181, 1726.0f, -78.7f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 95, 0, -1, false, 506.3508f, 2945.6492f}, // TrampolineTent/lv2-1_tramp_tent_trampoline_ramp_left
    {54, 2896.0f, -10.13f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 97, 0, -1, false, 1975.3508f, 3816.6492f}, // rrier_1/lv2-1_main_playable_hanging_barrier_shadow_1
    {54, 3773.0f, -10.13f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 97, 0, -1, false, 2852.3508f, 4693.6492f}, // r_1 (2)/lv2-1_main_playable_hanging_barrier_shadow_1
    {54, 5727.6f, -10.13f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 97, 0, -1, false, 4806.9508f, 6648.2492f}, // r_1 (1)/lv2-1_main_playable_hanging_barrier_shadow_1
    {33, 17503.0f, 3.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 105, 0, -1, false, 16559.3508f, 18446.6492f}, // Gameplay/Fairground/lv2-1_main_playable_wooden_crate
    {49, 8862.0f, 14.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 105, 0, -1, false, 7918.3508f, 9805.6492f}, // Gameplay/Fairground/lv2-1_main_playable_trunk
    {66, 2874.0f, 400.0f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 105, 0, -1, false, 1635.3508f, 4112.6492f}, // _barrier_1/lv2-1_tramp_tent_hanging_barrier_1_middle
    {131, 18508.0f, 80.0f, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, 105, 0, -1, false, 17469.6508f, 19546.3492f}, // ay/Fairground/lv2-1_main_playable_high_striker_1 (1)
    {131, 9978.0f, 79.3f, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, 105, 0, -1, false, 8939.6508f, 11016.3492f}, // meplay/Fairground/lv2-1_main_playable_high_striker_1
    {133, 16733.0f, 77.0f, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f, 255, 255, 255, 255, 105, 0, -1, false, 15694.2508f, 17771.7492f}, // meplay/Fairground/lv2-1_main_playable_high_striker_2
    {135, 4939.0f, 417.0f, 0.0f, 0.0f, 1.0f, 0.94f, -0.6708f, 255, 255, 255, 255, 105, 0, -1, false, 3698.3508f, 6179.6492f}, // _barrier_2/lv2-1_tramp_tent_hanging_barrier_2_middle
    {66, 3751.0f, 400.0f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 105, 0, -1, false, 2512.3508f, 4989.6492f}, // rier_1 (2)/lv2-1_tramp_tent_hanging_barrier_1_middle
    {175, 7888.0f, 15.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 105, 0, -1, false, 6945.3508f, 8830.6492f}, // Gameplay/Fairground/lv2-1_main_playable_locked_crate
    {66, 5705.6f, 400.0f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 105, 0, -1, false, 4466.9508f, 6944.2492f}, // rier_1 (1)/lv2-1_tramp_tent_hanging_barrier_1_middle
    {37, 385.6f, 454.9f, 0.0f, 0.0f, 0.9f, 0.9f, 0.6303f, 255, 255, 255, 255, 0, 1, -1, false, -570.9492f, 1342.1492f}, // e_posterSet_duo_01/lv2-1_bg_outside_poster_bunting_2
    {69, 733.0f, 452.38f, 0.0f, 0.0f, 0.9f, 0.9f, -0.8311f, 255, 255, 255, 255, 0, 1, -1, false, -221.7492f, 1687.7492f}, // e_posterSet_duo_01/lv2-1_bg_outside_poster_bunting_1
    {42, 4497.0f, 173.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 1, -1, false, 3509.3508f, 5484.6492f}, // TrampolineTent/lv2-1_pit_tent_back_ring_centre_3 (1)
    {3, 4939.0f, 417.0f, 0.0f, 0.0f, 1.0f, 0.94f, -0.6708f, 255, 255, 255, 255, 50, 5, -1, false, 3689.3508f, 6188.6492f}, // g_barrier_2/lv2-1_tramp_tent_hanging_barrier_2_front
    {55, 2874.0f, 400.0f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 50, 5, -1, false, 1629.3508f, 4118.6492f}, // g_barrier_1/lv2-1_tramp_tent_hanging_barrier_1_front
    {55, 5705.6f, 400.0f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 50, 5, -1, false, 4460.9508f, 6950.2492f}, // rrier_1 (1)/lv2-1_tramp_tent_hanging_barrier_1_front
    {55, 3751.0f, 400.0f, 0.0f, 0.0f, 1.0f, 0.93f, 0.0f, 255, 255, 255, 255, 50, 5, -1, false, 2506.3508f, 4995.6492f}, // rrier_1 (2)/lv2-1_tramp_tent_hanging_barrier_1_front
    {73, 20763.0f, 8.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, -10, 7, -1, false, 19565.3508f, 21960.6492f}, // Gameplay/BigSign/lv2-1_bg_outside_concession-stand
    {46, 6357.8f, -184.7f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, -1, false, 5334.6508f, 7380.9492f}, // lay/TrampolineTent/lv2-1_pit_tent_front_ring_right_1
    {101, 2216.9999f, -104.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, -1, false, 1178.2746f, 3255.7253f}, // play/TrampolineTent/lv2-1_pit_tent_front_ring_left_1
    {101, 11086.0f, -95.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, -1, false, 10047.2746f, 12124.7254f}, // ameplay/PitTent/lv2-1_pit_tent_front_ring_left_1 (1)
    {153, 26927.5f, 538.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, -1, false, 25723.3508f, 28131.6492f}, // e_hot_dog_stand/lv2-1_bg_outside_hot_dog_stand_front
    {173, 27818.1f, 416.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, -1, false, 26777.9508f, 28858.2492f}, // outside_sweet_spot/lv2-1_bg_outside_sweet_spot_front
    {46, 15222.8f, -176.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 0, 7, -1, false, 14199.6508f, 16245.9492f}, // meplay/PitTent/lv2-1_pit_tent_front_ring_right_1 (1)
    {16, 13693.0f, -207.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 7, -1, false, 12629.3508f, 14756.6492f}, // meplay/PitTent/lv2-1_pit_tent_front_ring_right_2 (4)
    {16, 14764.0f, -207.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 7, -1, false, 13700.3508f, 15827.6492f}, // meplay/PitTent/lv2-1_pit_tent_front_ring_right_2 (3)
    {39, 2207.0f, -257.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 7, -1, false, 1176.3508f, 3237.6492f}, // LevelArt/TrampolineTent/FG/lv2-1_fg_far_ladder
    {91, 2683.0f, -220.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 7, -1, false, 1618.8508f, 3747.1492f}, // play/TrampolineTent/lv2-1_pit_tent_front_ring_left_2
    {16, 4828.0f, -216.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 7, -1, false, 3764.3508f, 5891.6492f}, // TrampolineTent/lv2-1_pit_tent_front_ring_right_2 (1)
    {91, 11552.0f, -211.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 7, -1, false, 10487.8508f, 12616.1492f}, // ameplay/PitTent/lv2-1_pit_tent_front_ring_left_2 (1)
    {16, 3755.0f, -218.0f, 0.0f, 0.0f, 1.0f, 1.0f, -0.0466f, 255, 255, 255, 255, 1, 7, -1, false, 2691.3508f, 4818.6492f}, // lay/TrampolineTent/lv2-1_pit_tent_front_ring_right_2
    {16, 5899.0f, -216.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 7, -1, false, 4835.3508f, 6962.6492f}, // TrampolineTent/lv2-1_pit_tent_front_ring_right_2 (2)
    {16, 12624.0f, -207.3f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 1, 7, -1, false, 11560.3508f, 13687.6492f}, // meplay/PitTent/lv2-1_pit_tent_front_ring_right_2 (5)
    {1, 4294.0f, -217.0f, 0.0f, 0.0f, 1.05f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 7, -1, false, 3227.6508f, 5360.3492f}, // /TrampolineTent/lv2-1_pit_tent_front_ring_centre (1)
    {1, 12088.0f, -208.3f, 0.0f, 0.0f, 1.05f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 7, -1, false, 11021.6508f, 13154.3492f}, // ameplay/PitTent/lv2-1_pit_tent_front_ring_centre (5)
    {1, 5365.0f, -217.0f, 0.0f, 0.0f, 1.05f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 7, -1, false, 4298.6508f, 6431.3492f}, // /TrampolineTent/lv2-1_pit_tent_front_ring_centre (2)
    {1, 13159.0f, -208.3f, 0.0f, 0.0f, 1.05f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 7, -1, false, 12092.6508f, 14225.3492f}, // ameplay/PitTent/lv2-1_pit_tent_front_ring_centre (4)
    {1, 14230.0f, -208.3f, 0.0f, 0.0f, 1.05f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 7, -1, false, 13163.6508f, 15296.3492f}, // ameplay/PitTent/lv2-1_pit_tent_front_ring_centre (3)
    {1, 3219.0f, -217.0f, 0.0f, 0.0f, 1.05f, 1.0f, 0.0f, 255, 255, 255, 255, 2, 7, -1, false, 2152.6508f, 4285.3492f}, // play/TrampolineTent/lv2-1_pit_tent_front_ring_centre
    {39, 15320.0f, -278.0f, 0.0f, 0.0f, -1.0f, 1.0f, 2.7175f, 255, 255, 255, 255, 5, 7, -1, false, 14289.3508f, 16350.6492f}, // LevelArt/PitTent/FG/lv2-1_fg_far_ladder (1)
    {38, 11142.473f, 157.0f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 95, 7, -1, false, 9257.4512f, 11966.3069f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_beam_2
    {70, 16622.068f, 220.0f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 95, 7, -1, false, 14445.637f, 17215.445f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_beam_3
    {68, 11442.292f, 576.0f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 95, 7, -1, false, 9904.8979f, 11889.944f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_draped_bunting_1
    {19, 16107.32f, 662.0f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 97, 7, -1, false, 14298.2579f, 16382.3516f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_draped_bunting_3
    {72, 11473.738f, -22.4114f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 99, 7, -1, false, 9281.9893f, 12572.7497f}, // nt_curtain_teal_left/lv2-1_pit_tent_tent_shadow_left
    {123, 15922.426f, 216.7138f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 99, 7, -1, false, 13507.8827f, 16820.5478f}, // _curtain_teal_right/lv2-1_pit_tent_tent_shadow_right
    {50, 16410.426f, 216.7138f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 100, 7, -1, false, 14251.1903f, 17006.764f}, // t/PitTent/FG/lv2-1_pit_tent_front_curtain_teal_right
    {52, 20540.188f, -294.75f, -0.05f, -0.05f, 1.2453f, 1.2453f, 0.0f, 160, 174, 174, 255, 100, 7, -1, false, 18516.9668f, 20607.2009f}, // /Fairground/FG/lv2-1_bg_outside_patterned-platform_3
    {98, 11266.738f, 140.5886f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 100, 7, -1, false, 9319.654f, 12140.7994f}, // rt/PitTent/FG/lv2-1_pit_tent_front_curtain_teal_left
    {117, 7275.252f, 303.4541f, -0.05f, -0.05f, 1.0f, 1.0f, 3.9942f, 255, 255, 255, 255, 100, 7, -1, false, 5552.0027f, 8305.6202f}, // LevelArt/TrampolineTent/FG/lv2-1_pit_tent_beam_1
    {106, 13390.935f, 657.0f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 100, 7, -1, false, 11589.3198f, 13917.223f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_strand_lights_1
    {162, 6969.811f, -209.75f, -0.05f, -0.05f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 100, 7, -1, false, 5733.4874f, 7542.343f}, // LevelArt/TrampolineTent/FG/lv2-1_fg_far_ball (1)
    {163, -1008.3f, 103.25f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 100, 7, -1, false, -2322.8088f, 402.2373f}, // LevelArt/Fairground/FG/lv2-1_fg_far_treetrunk_2
    {38, 1837.082f, 187.5879f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 100, 7, -1, false, 395.1741f, 3104.0297f}, // LevelArt/TrampolineTent/FG/lv2-1_pit_tent_beam_2
    {180, -701.3f, 196.25f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 100, 7, -1, false, -1970.904f, 635.0945f}, // LevelArt/Fairground/FG/lv2-1_fg_far_treetrunk_1
    {31, 18381.143f, -136.1f, -0.3f, -0.3f, -1.0f, 1.0f, 0.0f, 255, 214, 210, 255, 146, 7, -1, false, 13446.9183f, 14831.7632f}, // LevelArt/PitTent/FG/lv2-1_fg_far_tophat_bouquet
    {25, 15564.052f, 216.0f, -0.1f, -0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 200, 7, -1, false, 12859.9116f, 15438.3647f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_rope
    {29, 5633.954f, -317.0f, -0.1f, -0.1f, 1.0f, 1.0f, -2.5732f, 255, 255, 255, 255, 200, 7, -1, false, 4061.6407f, 6181.912f}, // Art/TrampolineTent/FG/lv2-1_fg_far_dark_red_umbrella
    {93, 10499.946f, -280.5f, -0.1f, -0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 200, 7, -1, false, 8350.2698f, 10740.5411f}, // LevelArt/Fairground/FG/lv2-1_fg_far_bush_2-001 (2)
    {149, 13135.679f, 621.0f, -0.1f, -0.1f, 1.0f, 1.0f, 5.3033f, 255, 255, 255, 255, 200, 7, -1, false, 10982.7544f, 12900.2984f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_draped_rope_1
    {97, 12401.514f, 629.0f, -0.1f, -0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 200, 7, -1, false, 10262.6044f, 12285.6029f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_strand_lights_2
    {99, 7066.5674f, 664.0f, -0.1f, -0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 200, 7, -1, false, 5465.8347f, 7382.4696f}, // elArt/TrampolineTent/FG/lv2-1_pit_tent_draped_rope_2
    {162, 3126.5906f, -205.0f, -0.1f, -0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 200, 7, -1, false, 1979.0376f, 3705.6725f}, // LevelArt/TrampolineTent/FG/lv2-1_fg_far_ball
    {76, -630.6f, 348.5f, -0.1f, -0.1f, 1.0f, 1.0f, -2.7939f, 255, 255, 255, 255, 205, 7, -1, false, -1579.772f, 433.2265f}, // LevelArt/Fairground/FG/lv2-1_fg_far_strand_lights_2
    {6, 4519.753f, 637.0f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 2777.4816f, 5082.9584f}, // rt/TrampolineTent/FG/lv2-1_pit_tent_draped_bunting_2
    {19, 6937.183f, 622.0f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 5080.899f, 6983.7671f}, // rt/TrampolineTent/FG/lv2-1_pit_tent_draped_bunting_3
    {31, 2741.7205f, -197.29f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 1601.3663f, 3166.8432f}, // velArt/TrampolineTent/FG/lv2-1_fg_far_tophat_bouquet
    {43, 13293.684f, -55.0f, -0.15f, -0.15f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 10445.6161f, 12673.8343f}, // LevelArt/PitTent/FG/lv2-1_fg_far_acrobat_pole
    {57, -579.6f, 571.5f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, -1692.0221f, 684.0221f}, // LevelArt/Fairground/FG/lv2-1_fg_far_tree_leaves
    {63, 18975.85f, 533.75f, -0.15f, -0.15f, -0.9053f, 0.9053f, 7.6405f, 153, 171, 208, 255, 300, 7, -1, false, 15430.3095f, 17571.1688f}, // LevelArt/Fairground/FG/lv2-1_fg_far_treetop_5
    {84, 19952.39f, -237.25f, -0.15f, -0.15f, -1.0f, 1.0f, -10.8473f, 255, 255, 255, 255, 300, 7, -1, false, 16359.3165f, 18340.4922f}, // velArt/Fairground/FG/lv2-1_fg_far_grass_blades_1 (1)
    {89, 13817.439f, 610.0f, -0.15f, -0.15f, 1.0f, 1.0f, 5.7541f, 255, 255, 255, 255, 300, 7, -1, false, 10980.252f, 13050.0767f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_strand_lights_3
    {93, 23454.4f, -298.8988f, -0.15f, -0.15f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 19251.9572f, 21538.3037f}, // LevelArt/Fairground/FG/lv2-1_fg_far_bush_2-001 (1)
    {97, 15967.902f, 606.0f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 12917.6111f, 14852.6532f}, // velArt/PitTent/FG/lv2-1_pit_tent_strand_lights_2 (1)
    {106, 5329.5015f, 625.0f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 3571.6107f, 5697.0876f}, // Art/TrampolineTent/FG/lv2-1_pit_tent_strand_lights_1
    {124, -1021.9f, -163.25f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, -2030.9123f, 253.695f}, // LevelArt/Fairground/FG/lv2-1_fg_far_bush
    {117, 16421.63f, 293.0f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 13022.592f, 15536.7645f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_beam_1
    {124, 30380.55f, 327.25f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 25275.5659f, 27560.1732f}, // LevelArt/BigSign/FG/lv2-1_fg_far_bush
    {80, 9026.547f, -158.25f, -0.15f, -0.15f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 6949.4763f, 8748.8663f}, // LevelArt/Fairground/FG/lv2-1_fg_far_ground_post (1)
    {14, 10504.977f, 548.75f, -0.15f, -0.15f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 8020.285f, 10249.2402f}, // FG/lv2-1_fg_laundryTree_1/lv2-1_fg_far_treetop_1 (1)
    {14, 9530.977f, 501.7501f, -0.15f, -0.15f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 7173.3285f, 9402.2837f}, // und/FG/lv2-1_fg_laundryTree_1/lv2-1_fg_far_treetop_1
    {138, 10648.1455f, -121.25f, -0.15f, -0.15f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 300, 7, -1, false, 8422.1707f, 10096.3432f}, // LevelArt/Fairground/FG/lv2-1_fg_far_grass_blades_2
    {93, 21237.488f, -364.0f, -0.15f, -0.15f, -1.0f, 1.0f, -17.6953f, 255, 255, 255, 255, 300, 7, -1, false, 17324.2077f, 19610.554f}, // LevelArt/Fairground/FG/lv2-1_fg_far_bush_2-001 (4)
    {178, 4700.5015f, -290.0f, -0.15f, -0.15f, 1.0f, 1.0f, -6.6361f, 255, 255, 255, 255, 300, 7, -1, false, 3114.1723f, 5060.6129f}, // rt/TrampolineTent/FG/lv2-1_fg_far_dark_teal_umbrella
    {44, -683.9f, 604.75f, -0.15f, -0.15f, 1.0f, 1.0f, 5.727f, 255, 255, 255, 255, 301, 7, -1, false, -1610.9123f, 421.521f}, // LevelArt/Fairground/FG/lv2-1_fg_far_strand_lights_3
    {96, 9715.903f, 518.0f, -0.2f, -0.2f, -1.0f, 1.0f, -4.6779f, 255, 255, 255, 255, 390, 7, -1, false, 7113.1282f, 9080.0435f}, // -1_fg_laundryTree_1/lv2-1_fg_far_strand_lights_4 (1)
    {59, 11053.114f, 154.75f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 398, 7, -1, false, 8085.0341f, 10336.8225f}, // d/FG/lv2-1_fg_laundryTree_1/lv2-1_fg_far_treetrunk_4
    {144, 9962.514f, -222.1f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 398, 7, -1, false, 7443.2207f, 9160.9693f}, // d/FG/lv2-1_fg_laundryTree_1/lv2-1_fg_far_ladder_back
    {127, 10021.457f, 162.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 399, 7, -1, false, 7262.7565f, 9439.6718f}, // d/FG/lv2-1_fg_laundryTree_1/lv2-1_fg_far_treetrunk_3
    {22, 4146.9946f, -609.0f, -0.2f, -0.2f, 1.3172f, 1.3172f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 2704.3518f, 4207.3059f}, // LevelArt/TrampolineTent/FG/lv2-1_fg_far_tophat
    {29, 4720.9946f, -371.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 2962.3712f, 4905.9532f}, // TrampolineTent/FG/lv2-1_fg_far_dark_red_umbrella (1)
    {68, 3314.0068f, 617.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 1893.2147f, 3630.13f}, // rt/TrampolineTent/FG/lv2-1_pit_tent_draped_bunting_1
    {76, 10243.589f, 421.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 7613.6998f, 9458.9485f}, // /lv2-1_fg_laundryTree_1/lv2-1_fg_far_strand_lights_2
    {78, 19797.16f, 122.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 15447.9891f, 17547.2776f}, // LevelArt/Fairground/FG/lv2-1_fg_far_treetrunk4
    {93, 20985.318f, -331.0f, -0.2f, -0.2f, -1.0f, 1.0f, 14.3732f, 255, 255, 255, 255, 400, 7, -1, false, 16392.224f, 18583.306f}, // LevelArt/Fairground/FG/lv2-1_fg_far_bush_2-001 (3)
    {104, 10653.758f, 281.75f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 7884.674f, 9871.5893f}, // round/FG/lv2-1_fg_laundryTree_1/lv2-1_fg_far_laundry
    {89, 6628.829f, 607.0f, -0.2f, -0.2f, 1.0f, 1.0f, 3.7149f, 255, 255, 255, 255, 400, 7, -1, false, 4532.2332f, 6515.8152f}, // Art/TrampolineTent/FG/lv2-1_pit_tent_strand_lights_3
    {19, 16399.484f, 645.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 12754.4457f, 14578.0277f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_draped_bunting_3
    {108, 2205.0469f, 106.4674f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 839.4981f, 2835.5801f}, // evelArt/TrampolineTent/FG/lv2-1_fg_far_dark_balloons
    {97, 4048.0952f, 583.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 2446.205f, 4300.6203f}, // Art/TrampolineTent/FG/lv2-1_pit_tent_strand_lights_2
    {6, 15213.8545f, 688.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 11573.5044f, 13782.9197f}, // LevelArt/PitTent/BG/lv2-1_pit_tent_draped_bunting_2
    {138, 21864.318f, -180.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 17418.0573f, 19022.4727f}, // LevelArt/Fairground/FG/lv2-1_fg_far_grass_blades_2
    {161, -534.2f, -172.0f, -0.2f, -0.2f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, -1394.041f, 503.7077f}, // LevelArt/Fairground/FG/lv2-1_fg_far_grass_blade_3
    {25, 4389.6562f, 248.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 2476.2558f, 4839.8378f}, // LevelArt/TrampolineTent/FG/lv2-1_pit_tent_rope (1)
    {29, 16717.793f, -340.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 12959.7032f, 14903.2852f}, // LevelArt/PitTent/FG/lv2-1_fg_far_dark_red_umbrella
    {25, 7438.6562f, 248.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 400, 7, -1, false, 5017.0892f, 7380.6712f}, // LevelArt/TrampolineTent/FG/lv2-1_pit_tent_rope
    {41, 9998.213f, -228.8f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 401, 7, -1, false, 7479.2198f, 9184.4685f}, // /FG/lv2-1_fg_laundryTree_1/lv2-1_fg_far_ladder_front
    {96, 19804.602f, 502.0f, -0.2f, -0.2f, 0.9159f, 0.9159f, -15.5157f, 255, 255, 255, 255, 402, 7, -1, false, 15547.7937f, 17459.8763f}, // LevelArt/Fairground/FG/lv2-1_fg_far_strand_lights_4
    {79, 19805.16f, 581.0f, -0.2f, -0.2f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 405, 7, -1, false, 15440.009f, 17568.591f}, // LevelArt/Fairground/FG/lv2-1_fg_far_treetop_1 (1)
    {157, 15990.749f, -154.0f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 499, 7, -1, false, 12074.019f, 13511.1794f}, // tTent/FG/lv2-1_fg_far_canon/lv2-1_fg_far_cannon_back
    {14, -965.5f, 711.25f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, -1797.7194f, 252.9194f}, // LevelArt/Fairground/FG/lv2-1_fg_far_treetop_1
    {27, 28269.127f, 19.0f, -0.25f, -0.25f, 0.8362f, 0.8362f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 21017.6803f, 24212.9229f}, // LevelArt/BigSign/FG/lv2-1_fg_near_striped_tent_top
    {32, 32182.633f, 585.0f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 24634.787f, 26857.4258f}, // LevelArt/BigSign/FG/lv2-1_fg_near_homey_wagon_top_4
    {22, 7360.881f, -164.0f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 5188.9854f, 6588.4242f}, // LevelArt/TrampolineTent/FG/lv2-1_fg_far_tophat (1)
    {85, 2023.1267f, 137.75f, -0.1f, -0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 494.0705f, 3184.3417f}, // olineTent/FG/lv2-1_tramp_tent_front_curtain_red_left
    {88, 15959.749f, -88.0f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 11880.4798f, 13655.1186f}, // tTent/FG/lv2-1_fg_far_canon/lv2-1_fg_far_cannon_main
    {95, 7076.9097f, 145.0f, -0.05f, -0.05f, 1.0f, 1.0f, 2.8113f, 255, 255, 255, 255, 500, 7, -1, false, 5346.366f, 8133.462f}, // lineTent/FG/lv2-1_tramp_tent_front_curtain_red_right
    {123, 6556.9097f, 145.0f, -0.05f, -0.05f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 4588.3433f, 7901.0085f}, // t_curtain_red_right/lv2-1_pit_tent_tent_shadow_right
    {105, 4215.3945f, 672.0f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 2286.1962f, 4458.435f}, // mpolineTent/FG/lv2-1_tramp_tent_draped_curtain_red_2
    {84, 20662.951f, -164.75f, -0.25f, -0.25f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 15619.02f, 17441.7016f}, // LevelArt/Fairground/FG/lv2-1_fg_far_grass_blades_1
    {150, 11506.522f, 647.25f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 8003.8982f, 10406.537f}, // und/FG/lv2-1_fg_laundryTree_1/lv2-1_fg_far_treetop_3
    {72, 2246.0768f, -3.25f, -0.1f, -0.1f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 471.2978f, 3612.4782f}, // ont_curtain_red_left/lv2-1_pit_tent_tent_shadow_left
    {152, 10614.227f, -220.75f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 7736.0622f, 9246.701f}, // airground/FG/lv2-1_fg_laundryTree_1/lv2-1_fg_far_jug
    {138, 25370.334f, -111.8313f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 19526.1478f, 21066.3866f}, // velArt/Fairground/FG/lv2-1_fg_far_grass_blades_2 (1)
    {171, 6702.1445f, 687.0f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 500, 7, -1, false, 4367.9962f, 6355.435f}, // mpolineTent/FG/lv2-1_tramp_tent_draped_curtain_red_1
    {82, 16097.749f, -181.0f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 501, 7, -1, false, 12085.6798f, 13670.7186f}, // Tent/FG/lv2-1_fg_far_canon/lv2-1_fg_far_cannon_front
    {96, 11282.821f, 635.25f, -0.25f, -0.25f, 1.0f, 1.0f, -20.8052f, 255, 255, 255, 255, 504, 7, -1, false, 8082.1374f, 9970.3762f}, // /lv2-1_fg_laundryTree_1/lv2-1_fg_far_strand_lights_4
    {152, 22865.785f, -221.75f, -0.25f, -0.25f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 504, 7, -1, false, 17537.3086f, 19047.9474f}, // LevelArt/Fairground/FG/lv2-1_fg_far_jug
    {79, 10417.521f, 559.25f, -0.25f, -0.25f, 1.1428f, 1.1428f, 0.0f, 255, 255, 255, 255, 505, 7, -1, false, 7256.5479f, 9411.4857f}, // FG/lv2-1_fg_laundryTree_1/lv2-1_fg_far_treetop_1 (2)
    {65, 36510.1f, 746.0f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, -1, false, 27003.7892f, 29165.5955f}, // LevelArt/BigSign/FG/lv2-1_fg_near_homey_wagon_top_3
    {80, 647.2f, -131.5f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, -1, false, -298.0378f, 1293.7302f}, // LevelArt/Fairground/FG/lv2-1_fg_far_ground_post
    {99, 14986.533f, 776.0f, -0.3f, -0.3f, -1.0f, 1.0f, -16.1481f, 255, 255, 255, 255, 600, 7, -1, false, 10717.2183f, 12338.9863f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_draped_rope_2
    {105, 6495.2227f, 730.5f, -0.3f, -0.3f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, -1, false, 3951.9796f, 6040.6707f}, // ineTent/FG/lv2-1_tramp_tent_draped_curtain_red_2 (1)
    {111, 15302.202f, 699.0f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, -1, false, 10811.9637f, 12729.8855f}, // lArt/PitTent/FG/lv2-1_pit_tent_draped_curtain_teal_1
    {114, 9493.285f, -214.5f, -0.3f, -0.3f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, -1, false, 6388.9176f, 8216.1363f}, // LevelArt/Fairground/FG/lv2-1_fg_far_bush_2
    {108, 26577.182f, 324.4703f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, -1, false, 19522.7175f, 21365.2548f}, // LevelArt/BigSign/FG/lv2-1_fg_far_dark_balloons
    {38, 7870.485f, 193.0f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, -1, false, 4960.2583f, 7148.1802f}, // LevelArt/TrampolineTent/FG/lv2-1_pit_tent_beam_2 (1)
    {111, 18314.732f, 725.0f, -0.3f, -0.3f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, -1, false, 13129.2945f, 15047.2163f}, // /PitTent/FG/lv2-1_pit_tent_draped_curtain_teal_1 (1)
    {128, 12294.137f, -469.5f, -0.3f, -0.3f, 0.8594f, 0.8594f, 0.0f, 255, 255, 255, 255, 600, 7, -1, false, 8417.6967f, 10496.3602f}, // LevelArt/Fairground/FG/lv2-1_fg_near_baloons
    {93, 21344.742f, -237.5f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, -1, false, 15407.7637f, 17430.3009f}, // LevelArt/Fairground/FG/lv2-1_fg_far_bush_2-001
    {43, 17644.314f, 54.0f, -0.3f, -0.3f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 600, 7, -1, false, 12586.9912f, 14558.1073f}, // LevelArt/PitTent/FG/lv2-1_fg_far_acrobat_pole (1)
    {70, 5499.79f, 260.0f, -0.35f, -0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 700, 7, -1, false, 2996.771f, 5151.0661f}, // LevelArt/TrampolineTent/FG/lv2-1_pit_tent_beam_3
    {164, 23421.094f, -267.25f, -0.35f, -0.35f, -1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 700, 7, -1, false, 16424.3471f, 18273.5699f}, // LevelArt/Fairground/FG/lv2-1_fg_far_bush_1
    {167, 35863.7f, 697.25f, -0.35f, -0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 700, 7, -1, false, 25741.5191f, 27389.8883f}, // LevelArt/BigSign/FG/lv2-1_fg_near_ticket_booth_top
    {182, 32121.572f, 448.0f, -0.35f, -0.35f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 700, 7, -1, false, 22689.9428f, 24897.5713f}, // Art/BigSign/FG/lv2-1_fg_near_circus_wagon_cage_top_2
    {106, 19876.49f, 708.0f, -0.35f, -0.35f, 1.0f, 1.0f, 4.1167f, 255, 255, 255, 255, 705, 7, -1, false, 13818.0302f, 15628.6216f}, // velArt/PitTent/FG/lv2-1_pit_tent_strand_lights_1 (1)
    {92, 18704.309f, 730.0f, -0.4f, -0.4f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 800, 7, -1, false, 12387.9713f, 14332.4701f}, // lArt/PitTent/FG/lv2-1_pit_tent_draped_curtain_teal_2
    {99, 20819.562f, 775.0f, -0.4f, -0.4f, -1.0f, 1.0f, -11.5693f, 255, 255, 255, 255, 800, 7, -1, false, 14118.152f, 15624.0794f}, // LevelArt/PitTent/FG/lv2-1_pit_tent_draped_rope_2 (1)
    {92, 20339.682f, 735.0f, -0.4f, -0.4f, -1.0f, 1.0f, 2.896f, 255, 255, 255, 255, 800, 7, -1, false, 13556.0949f, 15500.5937f}, // /PitTent/FG/lv2-1_pit_tent_draped_curtain_teal_2 (1)
    {184, 34859.293f, 532.0f, -0.4f, -0.4f, 0.9512f, 0.9512f, 0.0f, 255, 255, 255, 255, 800, 7, -1, false, 23859.2002f, 25939.7898f}, // Art/BigSign/FG/lv2-1_fg_near_circus_wagon_cage_top_1
    {128, 33914.42f, 427.0f, -0.45f, -0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 900, 7, -1, false, 22394.0089f, 24384.5014f}, // LevelArt/BigSign/FG/lv2-1_fg_near_baloons
    {141, 31259.135f, 779.0f, -0.45f, -0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 900, 7, -1, false, 20646.5419f, 22469.5063f}, // LevelArt/BigSign/FG/lv2-1_fg_near_poster_top_2
    {176, 30828.334f, 664.0f, -0.45f, -0.45f, 1.0f, 1.0f, 0.0f, 255, 255, 255, 255, 900, 7, -1, false, 20458.7481f, 22063.0919f}, // LevelArt/BigSign/FG/lv2-1_fg_near_homey_wagon_top_1
};
/// Transform de lo que no viene en circus_enemy_view, en el orden del core (por x).
static constexpr float dunk_at[][2] = {{11180.0f, -116.0f}, {11562.0f, -352.0f}, {11894.0f, -116.0f}, {12188.0f, 116.0f}, {12347.0f, -342.0f}, {12929.0f, -116.0f}, {13315.0f, 116.0f}, {13391.0f, -352.0f}, {13789.0f, -116.0f}, {14374.0f, 116.0f}, {14457.0f, -352.0f}, {14744.0f, -116.0f}};
static constexpr float rope_at[][2] = {{12614.0f, 342.0f}, {14046.0f, 343.0f}};
static constexpr float coin_at[][2] = {{4388.0f, 490.0f}, {8721.0f, 417.0f}, {13458.425f, 165.1966f}, {17168.0f, 95.0f}, {23100.764f, 1185.0f}};
/// Ventanas de la carpa: izquierda, arriba, derecha, abajo.
static constexpr float windows[][4] = {{3343.5f, 457.5f, 3637.5f, 258.5f}, {5106.5f, 457.5f, 5400.5f, 258.5f}};
/// Primer decorado por delante del jugador.
constexpr int decor_front = 269;
/// PlatformingLevel._bossPortrait (tarjeta de derrota).
constexpr uint16_t mugshot = 1383;
enum Group { Always, GateArcade, GatePit, TentArcade, FairSign, PitSign, GateTent, TentFair, FairPit, PitArcade, ArcadeSign, Gate, Arcade, Sign, GROUPS };
static constexpr int group_first[] = {0, 5, 7, 9, 12, 13, 15, 21, 23, 26, 28, 31, 33, 45};
static constexpr int group_count[] = {5, 2, 2, 3, 1, 2, 6, 2, 3, 2, 3, 2, 12, 9};
/// x de camara entre las que hace falta cada grupo.
static constexpr float group_cam[][2] = {{-1000000.0f, 1000000.0f}, {-1000000.0f, 20400.0f}, {-1000000.0f, 16600.0f}, {1200.0f, 20400.0f}, {6000.0f, 1000000.0f}, {9800.0f, 1000000.0f}, {-1000000.0f, 7600.0f}, {1200.0f, 11200.0f}, {6000.0f, 16600.0f}, {9800.0f, 20400.0f}, {15000.0f, 1000000.0f}, {-1000000.0f, 2600.0f}, {15000.0f, 20400.0f}, {18900.0f, 1000000.0f}};
}
