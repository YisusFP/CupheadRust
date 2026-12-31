#pragma once
// platforms/psp/pack_dice_rey.py. Include atlas_types.h first.
namespace dice_rey_art {
constexpr int pages = 80;
enum Clip { Idle, Marker, MarkerMove, Portrait, Empty, Intro, Reveal, Reveal2, EagerStart, EagerLeft, ToRight, EagerRight, ToLeft, EagerToReveal, EagerLeftBody, ToRightBody, EagerRightBody, ToLeftBody, EagerToRevealBody, Spin1, Spin2, Spin3, Back1, Back2, Back3, Choice1, Choice2, Choice3, DieGone, Heart, Eat, EatEnd, EatMouth, AttackLeft, LoopLeft, EndLeft, AttackRight, LoopRight, EndRight, Death, AttackLeftBody, LoopLeftBody, AttackRightBody, LoopRightBody, ClubIn, ClubWalk, PinkIn, PinkWalk };
inline constexpr SpriteAnimDef clips[] = {
{0,32,24.00000f,true}, // Idle
{32,12,30.00000f,true}, // Marker
{44,10,24.00000f,false}, // MarkerMove
{54,1,24.00000f,false}, // Portrait
{55,1,24.00000f,false}, // Empty
{56,50,24.00000f,true}, // Intro
{106,21,24.00000f,true}, // Reveal
{127,58,24.00000f,true}, // Reveal2
{185,6,24.00000f,true}, // EagerStart
{191,19,24.00000f,true}, // EagerLeft
{210,4,24.00000f,true}, // ToRight
{214,18,24.00000f,true}, // EagerRight
{232,7,24.00000f,true}, // ToLeft
{239,6,24.00000f,true}, // EagerToReveal
{245,19,24.00000f,true}, // EagerLeftBody
{264,4,24.00000f,true}, // ToRightBody
{268,18,24.00000f,true}, // EagerRightBody
{286,7,24.00000f,true}, // ToLeftBody
{293,6,24.00000f,true}, // EagerToRevealBody
{299,8,30.00000f,false}, // Spin1
{307,8,30.00000f,false}, // Spin2
{315,8,30.00000f,false}, // Spin3
{323,8,30.00000f,false}, // Back1
{331,8,30.00000f,false}, // Back2
{339,8,30.00000f,false}, // Back3
{347,35,24.00000f,false}, // Choice1
{382,35,24.00000f,false}, // Choice2
{417,35,24.00000f,false}, // Choice3
{452,18,24.00000f,false}, // DieGone
{470,39,24.00000f,false}, // Heart
{509,40,24.00000f,false}, // Eat
{549,1,24.00000f,true}, // EatEnd
{550,40,24.00000f,false}, // EatMouth
{590,24,24.00000f,true}, // AttackLeft
{614,32,24.00000f,true}, // LoopLeft
{646,9,24.00000f,true}, // EndLeft
{655,24,24.00000f,true}, // AttackRight
{679,32,24.00000f,true}, // LoopRight
{711,9,24.00000f,true}, // EndRight
{720,15,24.00000f,true}, // Death
{735,24,24.00000f,true}, // AttackLeftBody
{759,32,24.00000f,true}, // LoopLeftBody
{791,24,24.00000f,true}, // AttackRightBody
{815,32,24.00000f,true}, // LoopRightBody
{847,5,24.00000f,true}, // ClubIn
{852,16,24.00000f,true}, // ClubWalk
{868,5,24.00000f,true}, // PinkIn
{873,16,24.00000f,true}, // PinkWalk
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
struct Dark { int16_t x, y, w, h; };
inline constexpr Dark dark[] = {
{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},
{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},
{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},
{0,0,0,0},{0,0,0,0},{0,0,0,0},{-339,-100,736,128},{-375,-124,792,160},{-405,-164,888,208},{-445,-196,992,240},{-477,-228,1056,280},
{-525,-244,1144,296},{-557,-252,1208,320},{-589,-268,1280,352},{-557,-324,1184,456},{-605,-404,1248,592},{-677,-476,1368,728},{-717,-508,1496,816},{-765,-508,1544,896},
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_rey_bg {
constexpr int pages = 3;
constexpr int half_pages = 2; // Desde esta, a la mitad.
enum Clip { Painting, Table, ChipsLeft, ChipsRight, Vignette, Space, Cleared, Odds, SpaceHeart };
inline constexpr SpriteAnimDef clips[] = {
{0,1,24.00000f,false}, // Painting
{1,1,24.00000f,false}, // Table
{2,1,24.00000f,false}, // ChipsLeft
{3,1,24.00000f,false}, // ChipsRight
{4,1,24.00000f,false}, // Vignette
{5,11,24.00000f,false}, // Space
{16,11,24.00000f,false}, // Cleared
{27,9,24.00000f,false}, // Odds
{36,9,24.00000f,false}, // SpaceHeart
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_rey_tab {
constexpr unsigned bytes = 39514;
// Reparte la memoria donde se leyo assets/dice_rey.tab.
inline void use(const unsigned char* at) {
    dice_rey_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    dice_rey_art::parts = reinterpret_cast<const SpritePart*>(at + 12446);
    dice_rey_art::first = reinterpret_cast<const uint16_t*>(at + 36316);
    dice_rey_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 38094);
    dice_rey_bg::parts = reinterpret_cast<const SpritePart*>(at + 38724);
    dice_rey_bg::first = reinterpret_cast<const uint16_t*>(at + 39424);
}
}
