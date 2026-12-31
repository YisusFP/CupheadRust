#pragma once
#include "plane_voices.h"
// platforms/psp/pack_sfx.py: que clips de fight35.bin toca cada sonido.
namespace dice_memory_voices {
constexpr int boss = 10; // Los de platforms/pc/palace_sfx.h. Detras, los del avion (PlaneVoice).
constexpr VoiceTakes list[] = {
    {0,4,0.282f},
    {4,3,0.141f},
    {7,1,0.403f},
    {8,1,0.020f},
    {9,4,0.302f},
    {13,0,0.000f},
    {13,7,0.121f},
    {20,3,0.202f},
    {23,2,0.161f},
    {25,4,0.282f},
    {29,1,0.025f},
    {30,1,0.105f},
    {31,2,0.074f},
    {33,3,0.620f},
    {36,1,0.279f},
    {37,1,0.620f},
    {38,2,0.434f},
    {40,2,0.434f},
    {42,3,0.112f},
    {45,1,0.372f},
    {46,3,0.496f},
    {49,1,0.620f},
    {50,3,0.620f},
    {53,3,0.620f},
    {56,1,0.620f},
    {57,1,0.403f},
    {58,1,0.434f},
    {59,1,0.496f},
    {60,1,0.496f},
    {61,3,0.620f},
    {64,2,0.620f},
    {66,2,0.620f},
    {68,1,0.620f},
    {69,1,0.620f},
    {70,1,0.496f},
};
}
