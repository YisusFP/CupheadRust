#pragma once
#include "plane_voices.h"
// platforms/psp/pack_sfx.py: que clips de fight34.bin toca cada sonido.
namespace dice_horse_voices {
constexpr int boss = 7; // Los de platforms/pc/palace_sfx.h. Detras, los del avion (PlaneVoice).
constexpr VoiceTakes list[] = {
    {0,4,0.343f},
    {4,1,0.302f},
    {5,1,0.282f},
    {6,5,0.403f},
    {11,10,0.040f},
    {21,1,0.222f},
    {22,4,0.222f},
    {26,1,0.025f},
    {27,1,0.105f},
    {28,2,0.074f},
    {30,3,0.620f},
    {33,1,0.279f},
    {34,1,0.620f},
    {35,2,0.434f},
    {37,2,0.434f},
    {39,3,0.112f},
    {42,1,0.372f},
    {43,3,0.496f},
    {46,1,0.620f},
    {47,3,0.620f},
    {50,3,0.620f},
    {53,1,0.620f},
    {54,1,0.403f},
    {55,1,0.434f},
    {56,1,0.496f},
    {57,1,0.496f},
    {58,3,0.620f},
    {61,2,0.620f},
    {63,2,0.620f},
    {65,1,0.620f},
    {66,1,0.620f},
    {67,1,0.496f},
};
}
