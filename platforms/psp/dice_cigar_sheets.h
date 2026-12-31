#pragma once
// platforms/psp/pack_dice_cigar.py. Include atlas_types.h first.
namespace dice_cigar_art {
constexpr int pages = 14;
enum Clip { Intro, Wake, Idle, Attack, Vanish, Hidden, Appear, Death, DeathLoop, IntroArm, IntroFlame, WakeArm, WakeFlame, RestTop, RestBottom, VanishTop, VanishBottom, HiddenTop, HiddenBottom, AppearTop, AppearBottom, LeftoverTop, LeftoverBottom, Spit, Trail, Ghost, WispA, WispB, WispC, SmokeA, SmokeABack, SmokeB, SmokeBBack, Portrait };
inline constexpr SpriteAnimDef clips[] = {
{0,6,24.00000f,true}, // Intro
{6,24,24.00000f,true}, // Wake
{30,17,24.00000f,true}, // Idle
{47,31,24.00000f,true}, // Attack
{78,41,24.00000f,true}, // Vanish
{119,2,24.00000f,true}, // Hidden
{121,41,24.00000f,true}, // Appear
{162,15,24.00000f,true}, // Death
{177,14,24.00000f,true}, // DeathLoop
{191,6,24.00000f,true}, // IntroArm
{197,6,24.00000f,true}, // IntroFlame
{203,24,24.00000f,true}, // WakeArm
{227,24,24.00000f,true}, // WakeFlame
{251,1,12.00000f,true}, // RestTop
{252,1,12.00000f,true}, // RestBottom
{253,41,24.00000f,true}, // VanishTop
{294,41,24.00000f,true}, // VanishBottom
{335,2,24.00000f,true}, // HiddenTop
{337,2,24.00000f,true}, // HiddenBottom
{339,41,24.00000f,true}, // AppearTop
{380,41,24.00000f,true}, // AppearBottom
{421,1,12.00000f,true}, // LeftoverTop
{422,1,12.00000f,true}, // LeftoverBottom
{423,16,24.00000f,true}, // Spit
{439,16,24.00000f,false}, // Trail
{455,20,24.00000f,true}, // Ghost
{475,16,24.00000f,false}, // WispA
{491,16,24.00000f,false}, // WispB
{507,16,24.00000f,false}, // WispC
{523,13,24.00000f,false}, // SmokeA
{536,13,24.00000f,false}, // SmokeABack
{549,18,24.00000f,false}, // SmokeB
{567,18,24.00000f,false}, // SmokeBBack
{585,1,12.00000f,true}, // Portrait
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline constexpr float ghost_root[50][2] = {{-7.60f, -54.70f}, {-10.11f, -55.58f}, {-14.10f, -56.94f}, {-15.15f, -56.89f}, {-15.28f, -55.26f}, {-15.50f, -54.20f}, {-16.28f, -54.38f}, {-17.48f, -54.65f}, {-18.82f, -54.42f}, {-20.52f, -52.70f}, {-21.40f, -50.60f}, {-20.45f, -48.54f}, {-18.98f, -46.45f}, {-18.79f, -44.88f}, {-19.28f, -43.69f}, {-19.60f, -43.20f}, {-17.03f, -43.60f}, {-12.21f, -44.46f}, {-9.14f, -45.34f}, {-7.65f, -46.33f}, {-4.90f, -47.30f}, {2.17f, -48.36f}, {11.72f, -49.25f}, {19.99f, -49.37f}, {27.88f, -49.20f}, {33.40f, -49.00f}, {36.13f, -48.88f}, {37.50f, -48.73f}, {37.74f, -48.11f}, {37.78f, -46.13f}, {37.80f, -44.90f}, {37.55f, -45.46f}, {37.17f, -46.33f}, {37.12f, -46.28f}, {37.23f, -44.92f}, {37.30f, -43.20f}, {36.92f, -41.05f}, {36.15f, -39.04f}, {35.55f, -38.80f}, {35.12f, -39.45f}, {34.30f, -40.40f}, {32.02f, -41.43f}, {28.80f, -42.74f}, {26.42f, -44.85f}, {24.95f, -48.07f}, {22.20f, -49.80f}, {12.71f, -49.20f}, {1.53f, -48.28f}, {-0.50f, -48.10f}, {-0.50f, -48.10f}};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_cigar_bg {
constexpr int pages = 15;
constexpr int half_pages = 8; // Desde esta, a la mitad.
enum Clip { SmokersL, SmokersR, SmokeBottom, SmokeLeft, SmokeRight, SmokeFront, LeftTray, LeftTrayFront, RightTray, RightTrayFront, FireFar, FireMid, FireNear, SmokeTopL, SmokeTopR };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // SmokersL
{1,1,12.00000f,true}, // SmokersR
{2,1,12.00000f,true}, // SmokeBottom
{3,1,12.00000f,true}, // SmokeLeft
{4,1,12.00000f,true}, // SmokeRight
{5,1,12.00000f,true}, // SmokeFront
{6,1,12.00000f,true}, // LeftTray
{7,1,12.00000f,true}, // LeftTrayFront
{8,1,12.00000f,true}, // RightTray
{9,1,12.00000f,true}, // RightTrayFront
{10,9,24.00000f,true}, // FireFar
{19,9,24.00000f,true}, // FireMid
{28,9,24.00000f,true}, // FireNear
{37,71,12.00000f,true}, // SmokeTopL
{108,71,12.00000f,true}, // SmokeTopR
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_cigar_tab {
constexpr unsigned bytes = 26338;
// Reparte la memoria donde se leyo assets/dice_cigar.tab.
inline void use(const unsigned char* at) {
    dice_cigar_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    dice_cigar_art::parts = reinterpret_cast<const SpritePart*>(at + 8204);
    dice_cigar_art::first = reinterpret_cast<const uint16_t*>(at + 16016);
    dice_cigar_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 17188);
    dice_cigar_bg::parts = reinterpret_cast<const SpritePart*>(at + 19694);
    dice_cigar_bg::first = reinterpret_cast<const uint16_t*>(at + 25980);
}
}
