#pragma once
// platforms/psp/pack_dice_chips.py. Include atlas_types.h first.
namespace dice_chips_art {
constexpr int pages = 9;
enum Clip { Idle, Bounce, Open1, Open2, Open3, Open4, Open5, Open6, Open7, Open8, Close1, Close2, Close3, Close4, Close5, Close6, Close7, Close8, CloseBody, Fall, Crash, Laid, HatStart, HatFloat, HatLand, Portrait, Intro };
inline constexpr SpriteAnimDef clips[] = {
{0,7,24.00000f,true}, // Idle
{7,12,24.00000f,true}, // Bounce
{19,24,24.00000f,true}, // Open1
{43,24,24.00000f,true}, // Open2
{67,24,24.00000f,true}, // Open3
{91,24,24.00000f,true}, // Open4
{115,24,24.00000f,true}, // Open5
{139,24,24.00000f,true}, // Open6
{163,24,24.00000f,true}, // Open7
{187,24,24.00000f,true}, // Open8
{211,22,24.00000f,true}, // Close1
{233,22,24.00000f,true}, // Close2
{255,22,24.00000f,true}, // Close3
{277,22,24.00000f,true}, // Close4
{299,22,24.00000f,true}, // Close5
{321,22,24.00000f,true}, // Close6
{343,22,24.00000f,true}, // Close7
{365,22,24.00000f,true}, // Close8
{387,22,24.00000f,true}, // CloseBody
{409,4,24.00000f,true}, // Fall
{413,15,24.00000f,true}, // Crash
{428,3,24.00000f,true}, // Laid
{431,32,24.00000f,true}, // HatStart
{463,16,24.00000f,true}, // HatFloat
{479,3,12.00000f,true}, // HatLand
{482,1,12.00000f,true}, // Portrait
{483,53,24.00000f,true}, // Intro
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_chips_bg {
constexpr int pages = 11;
constexpr int half_pages = 3; // Desde esta, a la mitad.
enum Clip { Far, Main, Arm, Pile, Hands, Cigar, Cigar2, Smoke, Smoke2 };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // Far
{1,1,12.00000f,true}, // Main
{2,1,12.00000f,true}, // Arm
{3,1,12.00000f,true}, // Pile
{4,1,12.00000f,true}, // Hands
{5,168,12.00000f,true}, // Cigar
{173,168,12.00000f,true}, // Cigar2
{341,71,12.00000f,true}, // Smoke
{412,71,12.00000f,true}, // Smoke2
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_chips_tab {
constexpr unsigned bytes = 23962;
// Reparte la memoria donde se leyo assets/dice_chips.tab.
inline void use(const unsigned char* at) {
    dice_chips_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    dice_chips_art::parts = reinterpret_cast<const SpritePart*>(at + 7504);
    dice_chips_art::first = reinterpret_cast<const uint16_t*>(at + 11144);
    dice_chips_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 12216);
    dice_chips_bg::parts = reinterpret_cast<const SpritePart*>(at + 18978);
    dice_chips_bg::first = reinterpret_cast<const uint16_t*>(at + 22996);
}
}
