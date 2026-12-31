#pragma once
// platforms/psp/pack_dice_horse.py. Include atlas_types.h first.
#include "mermaid_sheets.h"
namespace dice_horse_art {
constexpr int pages = 26;
constexpr int boss_pages = 12;
enum Clip { Hidden, Intro, IntroBody, Idle, Attack, Death, Gift, GiftBurst, ShoeA, ShoeB, ShoePinkA, ShoePinkB, RunA, RunB, CaddyA, CaddyB, CaddyC, Cloaked, Crouch, Leap, LeapLoop, Spring, PuffA, PuffB, PuffC, ShrinkFx, Magnet, MagnetZap, MagnetPop, MagnetTrailA, MagnetTrailB, MagnetTrailC, MagnetTrailD, MagnetTrailE, MagnetTrailF, ExSpark, SmallDeathA, SmallDeathB, GrowFx, Bomb, BombBlast, BombDust, HitDust, HitSpark, ParrySpark, Portrait };
inline constexpr SpriteAnimDef clips[] = {
{0,3,12.00000f,true}, // Hidden
{3,28,24.00000f,true}, // Intro
{31,28,24.00000f,true}, // IntroBody
{59,14,24.00000f,true}, // Idle
{73,41,24.00000f,true}, // Attack
{114,11,24.00000f,true}, // Death
{125,8,24.00000f,true}, // Gift
{133,14,24.00000f,false}, // GiftBurst
{147,8,24.00000f,true}, // ShoeA
{155,8,24.00000f,true}, // ShoeB
{163,8,24.00000f,true}, // ShoePinkA
{171,8,24.00000f,true}, // ShoePinkB
{179,16,24.00000f,true}, // RunA
{195,16,24.00000f,true}, // RunB
{211,16,24.00000f,true}, // CaddyA
{227,16,24.00000f,true}, // CaddyB
{243,16,24.00000f,true}, // CaddyC
{259,16,24.00000f,true}, // Cloaked
{275,4,24.00000f,false}, // Crouch
{279,8,24.00000f,true}, // Leap
{287,10,24.00000f,true}, // LeapLoop
{297,8,24.00000f,true}, // Spring
{305,7,24.00000f,true}, // PuffA
{312,7,24.00000f,true}, // PuffB
{319,7,24.00000f,true}, // PuffC
{326,4,24.00000f,true}, // ShrinkFx
{330,20,24.00000f,true}, // Magnet
{350,20,24.00000f,true}, // MagnetZap
{370,17,24.00000f,true}, // MagnetPop
{387,19,24.00000f,false}, // MagnetTrailA
{406,17,24.00000f,false}, // MagnetTrailB
{423,19,24.00000f,false}, // MagnetTrailC
{442,14,24.00000f,false}, // MagnetTrailD
{456,17,24.00000f,false}, // MagnetTrailE
{473,16,24.00000f,false}, // MagnetTrailF
{489,15,24.00000f,false}, // ExSpark
{504,4,24.00000f,true}, // SmallDeathA
{508,4,24.00000f,true}, // SmallDeathB
{512,4,24.00000f,true}, // GrowFx
{516,7,24.00000f,true}, // Bomb
{523,14,24.00000f,true}, // BombBlast
{537,14,24.00000f,true}, // BombDust
{551,11,24.00000f,false}, // HitDust
{562,9,24.00000f,false}, // HitSpark
{571,9,24.00000f,false}, // ParrySpark
{580,1,24.00000f,false}, // Portrait
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_horse_bg {
constexpr int pages = 8;
constexpr int half_pages = 5; // Desde esta, a la mitad.
enum Clip { FarSky, FarBushesLoop, FarTrees03Loop, FarTrees02Loop, FarTrees01Loop, FarSmallPorch01, FarSmallPorch02, FarSmallPorch03, FarBigPorch01, FarBigPorch02, FarBigPorch03, FarBleachers01, FarBleachers02, FarBleachers03, FarGhostLoop, FarGrassLoop, FarFenceFence, MidTrackBelowLoop, FarTrackLoop, NearTrackBelowLoop, NearTrackLoop, NearLampLight02, NearLampLight01, NearGhostLoop, NearVeryCloseTrees02, NearVeryCloseTrees01, NearBleacher, NearBigPorch, NearLamp02, NearTrees03Loop, NearTrees02Loop, NearLamp01, NearGrassLoop, NearBushesLoop, NearTrees01Loop, Vignette };
inline constexpr SpriteAnimDef clips[] = {
{0,1,1.0f,false}, // FarSky
{1,1,1.0f,false}, // FarBushesLoop
{2,1,1.0f,false}, // FarTrees03Loop
{3,1,1.0f,false}, // FarTrees02Loop
{4,1,1.0f,false}, // FarTrees01Loop
{5,1,1.0f,false}, // FarSmallPorch01
{6,1,1.0f,false}, // FarSmallPorch02
{7,1,1.0f,false}, // FarSmallPorch03
{8,1,1.0f,false}, // FarBigPorch01
{9,1,1.0f,false}, // FarBigPorch02
{10,1,1.0f,false}, // FarBigPorch03
{11,1,1.0f,false}, // FarBleachers01
{12,1,1.0f,false}, // FarBleachers02
{13,1,1.0f,false}, // FarBleachers03
{14,1,1.0f,false}, // FarGhostLoop
{15,1,1.0f,false}, // FarGrassLoop
{16,1,1.0f,false}, // FarFenceFence
{17,1,1.0f,false}, // MidTrackBelowLoop
{18,1,1.0f,false}, // FarTrackLoop
{19,1,1.0f,false}, // NearTrackBelowLoop
{20,1,1.0f,false}, // NearTrackLoop
{21,1,1.0f,false}, // NearLampLight02
{22,1,1.0f,false}, // NearLampLight01
{23,1,1.0f,false}, // NearGhostLoop
{24,1,1.0f,false}, // NearVeryCloseTrees02
{25,1,1.0f,false}, // NearVeryCloseTrees01
{26,1,1.0f,false}, // NearBleacher
{27,1,1.0f,false}, // NearBigPorch
{28,1,1.0f,false}, // NearLamp02
{29,1,1.0f,false}, // NearTrees03Loop
{30,1,1.0f,false}, // NearTrees02Loop
{31,1,1.0f,false}, // NearLamp01
{32,1,1.0f,false}, // NearGrassLoop
{33,1,1.0f,false}, // NearBushesLoop
{34,1,1.0f,false}, // NearTrees01Loop
{35,1,1.0f,false}, // Vignette
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
// Como en shared/dice_horse_atlas.h. `step`: de una copia a la siguiente. `left` y `top`, ya en la escena.
struct Layer { uint8_t clip; bool front, twice; float start, x, y, left, top, step, size, speed; };
inline constexpr Layer layers[] = {
{FarSky,false,true,5.807f,-8.239f,257.000f,-668.500f,235.293f,1327.000f,1327.000f,250.000f},
{FarBushesLoop,false,true,8.239f,-8.239f,64.000f,-678.000f,51.500f,1356.000f,1356.000f,350.000f},
{FarTrees03Loop,false,true,-11.000f,-8.239f,212.000f,-750.500f,225.500f,1501.000f,1501.000f,305.000f},
{FarTrees02Loop,false,true,3375.000f,-8.239f,221.000f,-1127.000f,225.740f,4254.000f,4254.000f,305.000f},
{FarTrees01Loop,false,true,1479.000f,-8.239f,212.000f,-750.500f,225.500f,2501.000f,2501.000f,305.000f},
{FarSmallPorch01,false,true,-439.000f,-8.239f,219.000f,-155.000f,223.500f,10310.000f,10310.000f,400.000f},
{FarSmallPorch02,false,true,299.000f,-8.239f,201.000f,-138.000f,223.500f,10276.000f,10276.000f,400.000f},
{FarSmallPorch03,false,true,1213.000f,-8.239f,166.000f,-138.000f,228.500f,10276.000f,10276.000f,400.000f},
{FarBigPorch01,false,true,2358.000f,-8.239f,172.000f,-264.000f,231.000f,10528.000f,10528.000f,400.000f},
{FarBigPorch02,false,true,7401.000f,-8.239f,191.000f,-213.500f,223.000f,10427.000f,10427.000f,400.000f},
{FarBigPorch03,false,true,3724.000f,-8.239f,171.000f,-213.000f,212.000f,10426.000f,10426.000f,400.000f},
{FarBleachers01,false,true,4911.000f,-8.239f,142.000f,-190.500f,169.500f,10381.000f,10381.000f,400.000f},
{FarBleachers02,false,true,8985.000f,-8.239f,185.000f,-192.000f,182.500f,10384.000f,10384.000f,400.000f},
{FarBleachers03,false,true,5999.000f,-8.239f,153.000f,-192.000f,220.500f,10384.000f,10384.000f,400.000f},
{FarGhostLoop,false,true,-92.783f,-8.239f,61.000f,-1246.500f,91.593f,2493.000f,2493.000f,500.000f},
{FarGrassLoop,false,true,-55.812f,-8.239f,31.000f,-2054.500f,66.500f,4109.000f,4109.000f,520.000f},
{FarFenceFence,false,true,28.858f,-8.239f,-3.000f,-926.000f,27.000f,1852.000f,1852.000f,700.000f},
{MidTrackBelowLoop,false,true,8.239f,-8.239f,-141.000f,-1094.742f,53.908f,2189.484f,1320.000f,700.000f},
{FarTrackLoop,false,true,58.292f,-8.239f,-57.000f,-2075.000f,43.634f,4150.000f,4150.000f,700.000f},
{NearTrackBelowLoop,false,true,16.851f,-8.239f,-329.000f,-980.500f,48.500f,1961.000f,1961.000f,-800.000f},
{NearTrackLoop,false,true,171.375f,-8.239f,-275.000f,-2050.000f,102.500f,4100.000f,4100.000f,-800.000f},
{NearLampLight02,true,false,19224.000f,-607.922f,-476.075f,-736.000f,744.500f,30472.000f,30472.000f,-3200.000f},
{NearLampLight02,true,false,12783.000f,-607.922f,-476.075f,-736.000f,744.500f,30472.000f,30472.000f,-3200.000f},
{NearLampLight01,true,false,2883.000f,460.432f,-382.035f,-736.000f,744.500f,30472.000f,30472.000f,-3200.000f},
{NearGhostLoop,true,true,68.148f,-65.568f,-254.035f,-1440.052f,146.248f,2903.000f,2903.000f,-1000.000f},
{NearVeryCloseTrees02,true,true,22742.000f,-65.568f,-31.035f,-1927.000f,445.108f,33854.000f,33854.000f,-3200.000f},
{NearVeryCloseTrees01,true,true,15406.000f,-65.568f,-31.035f,-1669.000f,445.000f,33338.000f,33338.000f,-3200.000f},
{NearBleacher,true,true,26186.000f,-65.568f,-52.035f,-719.000f,924.180f,31438.000f,31438.000f,-3200.000f},
{NearBigPorch,true,true,6647.000f,-65.568f,-80.035f,-804.000f,1158.510f,31608.000f,31608.000f,-3200.000f},
{NearLamp02,true,true,12783.000f,-65.568f,-245.035f,-236.000f,701.000f,30472.000f,30472.000f,-3200.000f},
{NearTrees03Loop,true,true,9466.000f,-65.568f,46.965f,-1929.500f,351.300f,33859.000f,33859.000f,-3200.000f},
{NearTrees02Loop,true,true,-9270.000f,-65.568f,17.965f,-2900.000f,351.300f,35800.000f,35800.000f,-3200.000f},
{NearLamp02,true,true,19224.000f,-65.568f,-245.035f,-236.000f,701.000f,30472.000f,30472.000f,-3200.000f},
{NearLamp01,true,true,2883.000f,-65.568f,-159.035f,-236.000f,701.000f,30472.000f,30472.000f,-3200.000f},
{NearGrassLoop,true,true,172.000f,-65.568f,-279.035f,-842.000f,110.500f,1669.000f,1669.000f,-1100.000f},
{NearBushesLoop,true,true,81.396f,-65.568f,-374.035f,-1720.000f,129.672f,3395.000f,3395.000f,-1200.000f},
{NearTrees01Loop,true,true,-2622.000f,-65.568f,-48.035f,-1933.500f,351.674f,33867.000f,33867.000f,-3200.000f},
{Vignette,true,false,73.418f,-65.568f,-40.807f,-805.500f,445.500f,0.000f,0.000f,0.000f},
};
}
namespace dice_horse_plane {
// Primera hoja de cada grupo; las del super, a 1/4, van al final.
constexpr int common = 12, cuphead = 14, mugman = 17, super = 20;
using mermaid_plane::main_clips;
using mermaid_plane::extra_clips;
using mermaid_plane::parry_clips;
inline const SpriteFrame* main_frames;
inline const SpriteFrame* mug_frames;
inline const SpriteFrame* extra_frames;
inline const SpriteFrame* parry_frames;
}
namespace dice_horse_tab {
constexpr unsigned bytes = 32104;
// Reparte la memoria donde se leyo assets/dice_horse.tab.
inline void use(const unsigned char* at) {
    dice_horse_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    dice_horse_art::parts = reinterpret_cast<const SpritePart*>(at + 8134);
    dice_horse_art::first = reinterpret_cast<const uint16_t*>(at + 17822);
    dice_horse_plane::main_frames = reinterpret_cast<const SpriteFrame*>(at + 18984);
    dice_horse_plane::mug_frames = reinterpret_cast<const SpriteFrame*>(at + 22386);
    dice_horse_plane::extra_frames = reinterpret_cast<const SpriteFrame*>(at + 25788);
    dice_horse_plane::parry_frames = reinterpret_cast<const SpriteFrame*>(at + 28602);
    dice_horse_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 28644);
    dice_horse_bg::parts = reinterpret_cast<const SpritePart*>(at + 29148);
    dice_horse_bg::first = reinterpret_cast<const uint16_t*>(at + 32032);
}
}
