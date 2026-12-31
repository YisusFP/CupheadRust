#pragma once
// platforms/psp/pack_dice_rabbit.py. Include atlas_types.h first.
namespace dice_rabbit_art {
constexpr int pages = 15;
enum Clip { Intro, IntroContinue, IdleStart, Idle, AttackStart, Attack, AttackEnd, Death, HandContinue, HandIdle, HatBack, HatFront, Platform, OrbBlue, OrbGold, Dust, Spade, SpadeFly, Clover, CloverFly, Diamond, DiamondFly, Heart, HeartFly, Portrait };
inline constexpr SpriteAnimDef clips[] = {
{0,3,24.00000f,true}, // Intro
{3,32,24.00000f,false}, // IntroContinue
{35,22,24.00000f,true}, // IdleStart
{57,22,24.00000f,true}, // Idle
{79,20,24.00000f,true}, // AttackStart
{99,8,24.00000f,true}, // Attack
{107,18,24.00000f,true}, // AttackEnd
{125,74,24.00000f,true}, // Death
{199,32,24.00000f,false}, // HandContinue
{231,22,24.00000f,true}, // HandIdle
{253,3,24.00000f,true}, // HatBack
{256,3,24.00000f,true}, // HatFront
{259,3,12.00000f,false}, // Platform
{262,49,24.00000f,true}, // OrbBlue
{311,20,24.00000f,true}, // OrbGold
{331,18,24.00000f,false}, // Dust
{349,16,24.00000f,true}, // Spade
{365,6,24.00000f,true}, // SpadeFly
{371,16,24.00000f,true}, // Clover
{387,6,24.00000f,true}, // CloverFly
{393,16,24.00000f,true}, // Diamond
{409,6,24.00000f,true}, // DiamondFly
{415,16,24.00000f,true}, // Heart
{431,6,24.00000f,true}, // HeartFly
{437,1,12.00000f,true}, // Portrait
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_rabbit_bg {
constexpr int pages = 5;
constexpr int half_pages = 4; // Desde esta, a la mitad.
enum Clip { Back, Fog, Rose, Cards, Roses, Ground, Banners, Yellow, Blue, Skull, Flowers, Mist };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // Back
{1,1,12.00000f,true}, // Fog
{2,1,12.00000f,true}, // Rose
{3,1,12.00000f,true}, // Cards
{4,1,12.00000f,true}, // Roses
{5,1,12.00000f,true}, // Ground
{6,1,12.00000f,true}, // Banners
{7,1,12.00000f,true}, // Yellow
{8,1,12.00000f,true}, // Blue
{9,1,12.00000f,true}, // Skull
{10,1,12.00000f,true}, // Flowers
{11,1,12.00000f,true}, // Mist
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_rabbit_tab {
constexpr unsigned bytes = 15642;
// Reparte la memoria donde se leyo assets/dice_rabbit.tab.
inline void use(const unsigned char* at) {
    dice_rabbit_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    dice_rabbit_art::parts = reinterpret_cast<const SpritePart*>(at + 6132);
    dice_rabbit_art::first = reinterpret_cast<const uint16_t*>(at + 13944);
    dice_rabbit_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 14820);
    dice_rabbit_bg::parts = reinterpret_cast<const SpritePart*>(at + 14988);
    dice_rabbit_bg::first = reinterpret_cast<const uint16_t*>(at + 15618);
}
}
