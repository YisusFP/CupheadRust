#pragma once
// platforms/psp/pack_dice_memory.py. Include atlas_types.h first.
#include "mermaid_sheets.h"
namespace dice_memory_art {
constexpr int pages = 25;
constexpr int boss_pages = 11;
enum Clip { IntroLoop, Intro, Closed, Shake, AttackA, AttackB, BraceA, BraceB, Release, Opening, Open, Closing, Death, ClawIntroLoop, ClawIntro, ClawClosed, ClawShake, ClawAttackA, ClawAttackB, ClawBraceA, ClawBraceB, ClawRelease, ClawOpening, ClawOpen, ClawClosing, ClawDeath, CardBack, CardFace, PinkDot, NoteLoop, NoteDeath, NoteBurst, PuffA, PuffB, PuffC, ShrinkFx, Magnet, MagnetZap, MagnetPop, MagnetTrailA, MagnetTrailB, MagnetTrailC, MagnetTrailD, MagnetTrailE, MagnetTrailF, Bomb, BombBlast, BombDust, ExSpark, SmallDeathA, SmallDeathB, GrowFx, HitDust, HitSpark, Portrait };
inline constexpr SpriteAnimDef clips[] = {
{0,14,24.00000f,true}, // IntroLoop
{14,34,24.00000f,false}, // Intro
{48,47,24.00000f,true}, // Closed
{95,70,24.00000f,true}, // Shake
{165,7,24.00000f,false}, // AttackA
{172,6,24.00000f,false}, // AttackB
{178,2,24.00000f,true}, // BraceA
{180,2,24.00000f,true}, // BraceB
{182,3,24.00000f,true}, // Release
{185,6,24.00000f,false}, // Opening
{191,24,24.00000f,true}, // Open
{215,47,24.00000f,false}, // Closing
{262,50,24.00000f,true}, // Death
{312,1,12.00000f,true}, // ClawIntroLoop
{313,1,12.00000f,true}, // ClawIntro
{314,47,24.00000f,true}, // ClawClosed
{361,70,24.00000f,true}, // ClawShake
{431,7,24.00000f,false}, // ClawAttackA
{438,6,24.00000f,false}, // ClawAttackB
{444,2,24.00000f,true}, // ClawBraceA
{446,2,24.00000f,true}, // ClawBraceB
{448,3,24.00000f,true}, // ClawRelease
{451,6,24.00000f,false}, // ClawOpening
{457,24,24.00000f,true}, // ClawOpen
{481,47,24.00000f,false}, // ClawClosing
{528,50,24.00000f,true}, // ClawDeath
{578,1,12.00000f,true}, // CardBack
{579,6,12.00000f,true}, // CardFace
{585,1,12.00000f,true}, // PinkDot
{586,5,24.00000f,true}, // NoteLoop
{591,18,24.00000f,false}, // NoteDeath
{609,9,24.00000f,false}, // NoteBurst
{618,7,24.00000f,true}, // PuffA
{625,7,24.00000f,true}, // PuffB
{632,7,24.00000f,true}, // PuffC
{639,4,24.00000f,true}, // ShrinkFx
{643,20,24.00000f,true}, // Magnet
{663,20,24.00000f,true}, // MagnetZap
{683,17,24.00000f,true}, // MagnetPop
{700,19,24.00000f,false}, // MagnetTrailA
{719,17,24.00000f,false}, // MagnetTrailB
{736,19,24.00000f,false}, // MagnetTrailC
{755,14,24.00000f,false}, // MagnetTrailD
{769,17,24.00000f,false}, // MagnetTrailE
{786,16,24.00000f,false}, // MagnetTrailF
{802,7,24.00000f,true}, // Bomb
{809,14,24.00000f,true}, // BombBlast
{823,14,24.00000f,true}, // BombDust
{837,15,24.00000f,false}, // ExSpark
{852,4,24.00000f,true}, // SmallDeathA
{856,4,24.00000f,true}, // SmallDeathB
{860,4,24.00000f,true}, // GrowFx
{864,11,24.00000f,true}, // HitDust
{875,9,24.00000f,true}, // HitSpark
{884,1,12.00000f,true}, // Portrait
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_memory_bg {
constexpr int pages = 4;
enum Clip { Far, Glass, Box, Bars, CardFrame, BackPlush, MidPlush, FrontPlush };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // Far
{1,1,12.00000f,true}, // Glass
{2,1,12.00000f,true}, // Box
{3,1,12.00000f,true}, // Bars
{4,1,12.00000f,true}, // CardFrame
{5,1,12.00000f,true}, // BackPlush
{6,1,12.00000f,true}, // MidPlush
{7,1,12.00000f,true}, // FrontPlush
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_memory_plane {
// Primera hoja de cada grupo; las del super, a 1/4, van al final.
constexpr int common = 11, cuphead = 13, mugman = 16, super = 19;
using mermaid_plane::main_clips;
using mermaid_plane::extra_clips;
using mermaid_plane::parry_clips;
inline const SpriteFrame* main_frames;
inline const SpriteFrame* mug_frames;
inline const SpriteFrame* extra_frames;
inline const SpriteFrame* parry_frames;
}
namespace dice_memory_tab {
constexpr unsigned bytes = 33902;
// Reparte la memoria donde se leyo assets/dice_memory.tab.
inline void use(const unsigned char* at) {
    dice_memory_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    dice_memory_art::parts = reinterpret_cast<const SpritePart*>(at + 12390);
    dice_memory_art::first = reinterpret_cast<const uint16_t*>(at + 21714);
    dice_memory_plane::main_frames = reinterpret_cast<const SpriteFrame*>(at + 23484);
    dice_memory_plane::mug_frames = reinterpret_cast<const SpriteFrame*>(at + 26886);
    dice_memory_plane::extra_frames = reinterpret_cast<const SpriteFrame*>(at + 30288);
    dice_memory_plane::parry_frames = reinterpret_cast<const SpriteFrame*>(at + 33102);
    dice_memory_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 33144);
    dice_memory_bg::parts = reinterpret_cast<const SpritePart*>(at + 33256);
    dice_memory_bg::first = reinterpret_cast<const uint16_t*>(at + 33886);
}
}
