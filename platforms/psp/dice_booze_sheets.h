#pragma once
// platforms/psp/pack_dice_booze.py. Include atlas_types.h first.
namespace dice_booze_art {
constexpr int pages = 19;
enum Clip { DecanterIdle, DecanterAttack, DecanterDeath, MartiniIdle, MartiniAttack, MartiniDeath, TumblerIdle, TumblerStart, TumblerHold, TumblerAttack, TumblerDeath, Wave, Spray, OliveAppear, OliveFly, OliveSpit, OliveDeath, Pimento, PimentoPink, Portrait, DecanterIntro, MartiniIntro, TumblerIntro };
inline constexpr SpriteAnimDef clips[] = {
{0,20,24.00000f,true}, // DecanterIdle
{20,42,24.00000f,false}, // DecanterAttack
{62,13,24.00000f,true}, // DecanterDeath
{75,20,24.00000f,true}, // MartiniIdle
{95,38,24.00000f,true}, // MartiniAttack
{133,20,24.00000f,true}, // MartiniDeath
{153,20,24.00000f,true}, // TumblerIdle
{173,20,24.00000f,true}, // TumblerStart
{193,2,24.00000f,true}, // TumblerHold
{195,19,24.00000f,false}, // TumblerAttack
{214,18,24.00000f,true}, // TumblerDeath
{232,19,24.00000f,false}, // Wave
{251,25,24.00000f,false}, // Spray
{276,3,24.00000f,true}, // OliveAppear
{279,23,24.00000f,true}, // OliveFly
{302,28,24.00000f,true}, // OliveSpit
{330,26,24.00000f,false}, // OliveDeath
{356,8,24.00000f,true}, // Pimento
{364,8,24.00000f,true}, // PimentoPink
{372,1,12.00000f,true}, // Portrait
{373,30,24.00000f,true}, // DecanterIntro
{403,25,24.00000f,true}, // MartiniIntro
{428,28,24.00000f,false}, // TumblerIntro
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_booze_bg {
constexpr int pages = 3;
enum Clip { Backdrop, DemonPair, Table4, Spotlight4, Table3, TiredDemon, CigarAshtray, Spotlight3, LeftPlant, PottedPlant, Ghost, Table2, MobCouple, Drinks2, HorseSkeleton, Spotlight2, FloatingDemon, Table1, BeastLady, DemonLord, Drinks1, Spotlight1, FurStoleWoman, DemonLordArm, FancyCouple, Ground, Front };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // Backdrop
{1,1,12.00000f,true}, // DemonPair
{2,1,12.00000f,true}, // Table4
{3,1,12.00000f,true}, // Spotlight4
{4,1,12.00000f,true}, // Table3
{5,1,12.00000f,true}, // TiredDemon
{6,1,12.00000f,true}, // CigarAshtray
{7,1,12.00000f,true}, // Spotlight3
{8,1,12.00000f,true}, // LeftPlant
{9,1,12.00000f,true}, // PottedPlant
{10,1,12.00000f,true}, // Ghost
{11,1,12.00000f,true}, // Table2
{12,1,12.00000f,true}, // MobCouple
{13,1,12.00000f,true}, // Drinks2
{14,1,12.00000f,true}, // HorseSkeleton
{15,1,12.00000f,true}, // Spotlight2
{16,1,12.00000f,true}, // FloatingDemon
{17,1,12.00000f,true}, // Table1
{18,1,12.00000f,true}, // BeastLady
{19,1,12.00000f,true}, // DemonLord
{20,1,12.00000f,true}, // Drinks1
{21,1,12.00000f,true}, // Spotlight1
{22,1,12.00000f,true}, // FurStoleWoman
{23,1,12.00000f,true}, // DemonLordArm
{24,1,12.00000f,true}, // FancyCouple
{25,1,12.00000f,true}, // Ground
{26,1,12.00000f,true}, // Front
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_booze_tab {
constexpr unsigned bytes = 18578;
// Reparte la memoria donde se leyo assets/dice_booze.tab.
inline void use(const unsigned char* at) {
    dice_booze_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    dice_booze_art::parts = reinterpret_cast<const SpritePart*>(at + 6384);
    dice_booze_art::first = reinterpret_cast<const uint16_t*>(at + 16632);
    dice_booze_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 17544);
    dice_booze_bg::parts = reinterpret_cast<const SpritePart*>(at + 17922);
    dice_booze_bg::first = reinterpret_cast<const uint16_t*>(at + 18524);
}
}
