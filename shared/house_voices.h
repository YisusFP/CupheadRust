#pragma once
// Generado por tools/pack_house_voices.py: tramos de sfx_ek_voices.wav en muestras.
#include <cstdint>

static const int HOUSE_VOICE_CLIPS = 25;
static const uint32_t HOUSE_VOICE_SPAN[25][2] = {
    {0, 47460},
    {47460, 71424},
    {118884, 106497},
    {225381, 73752},
    {299133, 148765},
    {447898, 259003},
    {706901, 56779},
    {763680, 66160},
    {829840, 61669},
    {891509, 37711},
    {929220, 51427},
    {980647, 50215},
    {1030862, 33963},
    {1064825, 48011},
    {1112836, 22632},
    {1135468, 16514},
    {1151982, 49683},
    {1201665, 16398},
    {1218063, 21200},
    {1239263, 20741},
    {1260004, 25466},
    {1285470, 32845},
    {1318315, 38625},
    {1356940, 41330},
    {1398270, 50115},
};
// Primera y cuantas, por grupo HOUSE_VOICE_*.
static const uint8_t HOUSE_VOICE_GROUP[6][2] = {{0, 3}, {3, 3}, {6, 2}, {8, 2}, {10, 8}, {18, 7}};

// sfx_maus_speech.wav
static const uint32_t CHALICE_SPEECH_SPAN[6][2] = {{0, 44185}, {44185, 37527}, {81712, 45442}, {127154, 42476}, {169630, 36147}, {205777, 47902}};
