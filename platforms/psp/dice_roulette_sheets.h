#pragma once
// platforms/psp/pack_dice_roulette.py. Include atlas_types.h first.
namespace dice_roulette_art {
constexpr int pages = 13;
enum Clip { Wait, Intro, Travel, AttackStart, AttackLoop, AttackEnd, Death, AttackTop, IdleA, SheenA, TurnA, OpenA, IdleB, SheenB, TurnB, OpenB, TurnPink, Sparkles, Launch, Fall, SplashA, SplashB, SplashC, Portrait };
inline constexpr SpriteAnimDef clips[] = {
{0,1,24.00000f,false}, // Wait
{1,11,24.00000f,false}, // Intro
{12,22,24.00000f,true}, // Travel
{34,15,24.00000f,false}, // AttackStart
{49,6,24.00000f,true}, // AttackLoop
{55,16,24.00000f,false}, // AttackEnd
{71,35,24.00000f,true}, // Death
{106,6,24.00000f,true}, // AttackTop
{112,26,24.00000f,true}, // IdleA
{138,26,24.00000f,true}, // SheenA
{164,8,24.00000f,false}, // TurnA
{172,3,12.00000f,true}, // OpenA
{175,25,24.00000f,true}, // IdleB
{200,25,24.00000f,true}, // SheenB
{225,8,24.00000f,false}, // TurnB
{233,3,12.00000f,true}, // OpenB
{236,8,24.00000f,false}, // TurnPink
{244,18,24.00000f,true}, // Sparkles
{262,18,24.00000f,false}, // Launch
{280,3,12.00000f,false}, // Fall
{283,12,24.00000f,false}, // SplashA
{295,10,24.00000f,false}, // SplashB
{305,14,24.00000f,false}, // SplashC
{319,1,24.00000f,false}, // Portrait
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline constexpr float half[][2] = {
    {0.5f, 0.0f}, // Wait
    {0.5f, 0.0f}, // Intro
    {0.5f, 0.0f}, // Travel
    {0.5f, 0.0f}, // AttackStart
    {0.5f, 0.0f}, // AttackLoop
    {0.5f, 0.0f}, // AttackEnd
    {0.5f, 0.0f}, // Death
    {0.5f, 0.0f}, // AttackTop
    {0.0f, 0.5f}, // IdleA
    {0.0f, 0.5f}, // SheenA
    {0.0f, 0.5f}, // TurnA
    {0.0f, 0.5f}, // OpenA
    {0.0f, 0.5f}, // IdleB
    {0.0f, 0.5f}, // SheenB
    {0.0f, 0.5f}, // TurnB
    {0.0f, 0.5f}, // OpenB
    {0.0f, 0.5f}, // TurnPink
    {0.0f, 0.5f}, // Sparkles
    {0.0f, 0.0f}, // Launch
    {0.0f, 0.0f}, // Fall
    {0.0f, 0.0f}, // SplashA
    {0.0f, 0.0f}, // SplashB
    {0.0f, 0.0f}, // SplashC
    {0.0f, 0.0f}, // Portrait
};
}
namespace dice_roulette_bg {
inline constexpr float half[][2] = {
    {0.5f, 0.5f}, // Back
    {0.0f, 0.0f}, // Ground
    {0.5f, 0.0f}, // Curtains
    {0.0f, 0.0f}, // Hand1
    {0.0f, 0.0f}, // Hand2
    {0.0f, 0.5f}, // Hand3
    {0.0f, 0.5f}, // Hand4
    {0.5f, 0.0f}, // Hand5
    {0.0f, 0.5f}, // Chips
    {0.5f, 0.0f}, // StripA
    {0.0f, 0.0f}, // StripB
};
struct Key { float t, v, into, out; };
inline constexpr Key keys[] = {
    {0.f, 29.3104f, 0.f, 0.f},
    {5.005f, 29.3104f, 0.f, 0.f},
    {10.f, 29.3104f, 0.f, 0.f},
    {0.f, 25.71045f, 0.f, -2.5974f},
    {5.005f, 12.71045f, 0.0026f, 0.0026f},
    {10.f, 25.71045f, 2.6026f, 0.f},
    {0.f, 0.f, 0.f, 0.f},
    {0.f, 1.f, 0.f, -0.008f},
    {5.f, 0.96f, 0.f, 0.f},
    {10.f, 1.f, 0.008f, 0.f},
    {0.f, -262.241f, 0.f, 12.f},
    {1.f, -250.241f, 6.f, 6.f},
    {2.f, -250.241f, -5.f, -5.f},
    {3.f, -260.241f, -6.f, -6.f},
    {4.f, -262.241f, -2.f, 0.f},
    {0.f, 115.7104f, 0.f, 0.f},
    {1.f, 115.7104f, -7.f, -7.f},
    {2.f, 101.7104f, -7.f, -7.f},
    {3.f, 101.7104f, 7.f, 7.f},
    {4.f, 115.7104f, 14.f, 0.f},
    {0.f, 0.f, 0.f, 1.81104f},
    {2.f, 3.62209f, -0.f, 0.f},
    {4.f, 0.f, -1.81104f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {0.f, 114.759f, 0.f, -9.5f},
    {2.f, 95.759f, -9.75f, -9.75f},
    {4.f, 75.759f, 4.75f, 4.75f},
    {6.f, 114.759f, 19.5f, 0.f},
    {0.f, 127.7104f, 0.f, -7.f},
    {2.f, 113.7104f, 1.5f, 1.5f},
    {4.f, 133.7105f, 3.5f, 3.5f},
    {6.f, 127.7104f, -3.f, 0.f},
    {0.f, 0.f, 0.f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {0.f, 260.759f, 0.f, -16.33333f},
    {3.f, 211.759f, -4.55023f, -4.55023f},
    {6.04167f, 233.759f, 8.17982f, 8.17982f},
    {9.f, 260.759f, 9.12676f, 0.f},
    {0.f, 11.71045f, 0.f, -5.33333f},
    {3.f, -4.28955f, -3.65297f, -3.65297f},
    {6.04167f, -10.28955f, 2.73201f, 2.73201f},
    {9.f, 11.71045f, 7.43662f, 0.f},
    {0.f, 0.f, 0.f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {0.f, 433.759f, 0.f, 0.33333f},
    {3.f, 434.759f, 0.f, 0.f},
    {6.f, 433.759f, -0.33333f, 0.f},
    {0.f, 8.71045f, 0.f, 3.66667f},
    {3.f, 19.71045f, 0.f, 0.f},
    {6.f, 8.71045f, -3.66667f, 0.f},
    {0.f, 0.f, 0.f, 2.55013f},
    {3.f, 7.65039f, 0.f, 0.f},
    {6.f, 0.f, -2.55013f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {0.f, -554.241f, 0.f, 10.5f},
    {2.f, -533.241f, 5.25001f, 5.25001f},
    {4.f, -533.241f, -4.5f, -4.5f},
    {6.f, -551.241f, -5.25001f, -5.25001f},
    {8.f, -554.241f, -1.5f, 0.f},
    {0.f, 68.71045f, 0.f, 0.f},
    {2.f, 68.71045f, 5.5f, 5.5f},
    {4.f, 90.71045f, 5.5f, 5.5f},
    {6.f, 90.71045f, -5.5f, -5.5f},
    {8.f, 68.71045f, -11.f, 0.f},
    {0.f, 0.f, 0.f, 3.75f},
    {4.f, 15.f, 0.f, 0.f},
    {8.f, 0.f, -3.75f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
};
// Curvas de x, y, giro y escala: primera clave y cuantas.
struct Sway { float len; uint8_t curve[4][2]; };
enum SwayId { SwayBack, SwayHand1, SwayHand2, SwayHand3, SwayHand4, SwayHand5 };
inline constexpr Sway sways[] = {
    {10.f, {{0, 3}, {3, 3}, {6, 1}, {7, 3}}}, // SwayBack
    {4.f, {{10, 5}, {15, 5}, {20, 3}, {23, 1}}}, // SwayHand1
    {6.f, {{24, 4}, {28, 4}, {32, 1}, {33, 1}}}, // SwayHand2
    {9.f, {{34, 4}, {38, 4}, {42, 1}, {43, 1}}}, // SwayHand3
    {6.f, {{44, 3}, {47, 3}, {50, 3}, {53, 1}}}, // SwayHand4
    {8.f, {{54, 5}, {59, 5}, {64, 3}, {67, 1}}}, // SwayHand5
};
}
namespace dice_roulette_art {
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_roulette_bg {
constexpr int pages = 3;
enum Clip { Back, Ground, Curtains, Hand1, Hand2, Hand3, Hand4, Hand5, Chips, StripA, StripB };
inline constexpr SpriteAnimDef clips[] = {
{0,1,24.00000f,false}, // Back
{1,1,24.00000f,false}, // Ground
{2,1,24.00000f,false}, // Curtains
{3,1,24.00000f,false}, // Hand1
{4,1,24.00000f,false}, // Hand2
{5,1,24.00000f,false}, // Hand3
{6,1,24.00000f,false}, // Hand4
{7,1,24.00000f,false}, // Hand5
{8,1,24.00000f,false}, // Chips
{9,1,24.00000f,false}, // StripA
{10,1,24.00000f,false}, // StripB
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_roulette_tab {
constexpr unsigned bytes = 12590;
// Reparte la memoria donde se leyo assets/dice_roulette.tab.
inline void use(const unsigned char* at) {
    dice_roulette_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    dice_roulette_art::parts = reinterpret_cast<const SpritePart*>(at + 4480);
    dice_roulette_art::first = reinterpret_cast<const uint16_t*>(at + 11438);
    dice_roulette_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 12078);
    dice_roulette_bg::parts = reinterpret_cast<const SpritePart*>(at + 12232);
    dice_roulette_bg::first = reinterpret_cast<const uint16_t*>(at + 12568);
}
}
