#pragma once
#include "atlas_types.h"

enum HouseAnim {
    HOUSE_EK_IDLE = 0,
    HOUSE_EK_TALK = 1,
    HOUSE_NOTES = 2,
    HOUSE_FIRE_GLOW = 3,
    HOUSE_PROMPT_EXIT = 4,
    HOUSE_PROMPT_TUTORIAL = 5,
    HOUSE_PROMPT_TALK = 6,
    HOUSE_DLG_0 = 7,
    HOUSE_DLG_1 = 8,
    HOUSE_DLG_2 = 9,
    HOUSE_ANIM_COUNT = 10
};

static const SpriteAnimDef HOUSE_ANIMS[HOUSE_ANIM_COUNT] = {
    {   0, 14, 24.0f, true  }, // HOUSE_EK_IDLE
    {  14, 17, 12.0f, true  }, // HOUSE_EK_TALK
    {  31, 19, 24.0f, true  }, // HOUSE_NOTES
    {  50,  1, 1.0f, false }, // HOUSE_FIRE_GLOW
    {  51,  1, 1.0f, false }, // HOUSE_PROMPT_EXIT
    {  52,  1, 1.0f, false }, // HOUSE_PROMPT_TUTORIAL
    {  53,  1, 1.0f, false }, // HOUSE_PROMPT_TALK
    {  54,  1, 1.0f, false }, // HOUSE_DLG_0
    {  55,  1, 1.0f, false }, // HOUSE_DLG_1
    {  56,  1, 1.0f, false }, // HOUSE_DLG_2
};

static const SpriteFrame HOUSE_FRAMES[57] = {
    { 0,  690,    2,  169,  271,  -176,  -281 }, // HOUSE_EK_IDLE
    { 0, 1545,    2,  167,  271,  -174,  -280 }, // HOUSE_EK_IDLE
    { 0, 1550,  275,  167,  269,  -175,  -279 }, // HOUSE_EK_IDLE
    { 0,  170,  546,  173,  267,  -180,  -277 }, // HOUSE_EK_IDLE
    { 0,  520,  546,  169,  263,  -178,  -272 }, // HOUSE_EK_IDLE
    { 0,  862,  546,  171,  262,  -180,  -270 }, // HOUSE_EK_IDLE
    { 0, 1035,  546,  171,  262,  -179,  -272 }, // HOUSE_EK_IDLE
    { 0, 1208,  546,  171,  262,  -179,  -272 }, // HOUSE_EK_IDLE
    { 0, 1381,  546,  171,  262,  -180,  -270 }, // HOUSE_EK_IDLE
    { 0,  691,  546,  169,  263,  -178,  -272 }, // HOUSE_EK_IDLE
    { 0,  345,  546,  173,  267,  -180,  -277 }, // HOUSE_EK_IDLE
    { 0, 1719,  275,  167,  269,  -175,  -279 }, // HOUSE_EK_IDLE
    { 0, 1714,    2,  167,  271,  -174,  -280 }, // HOUSE_EK_IDLE
    { 0,  861,    2,  169,  271,  -176,  -281 }, // HOUSE_EK_IDLE
    { 0,    2,  275,  170,  269,  -176,  -281 }, // HOUSE_EK_TALK
    { 0,  174,  275,  170,  269,  -179,  -282 }, // HOUSE_EK_TALK
    { 0,    2,    2,  170,  271,  -175,  -284 }, // HOUSE_EK_TALK
    { 0,  346,  275,  170,  269,  -176,  -281 }, // HOUSE_EK_TALK
    { 0,  518,  275,  170,  269,  -179,  -282 }, // HOUSE_EK_TALK
    { 0, 1032,    2,  169,  271,  -176,  -280 }, // HOUSE_EK_TALK
    { 0,    2,  546,  166,  269,  -175,  -281 }, // HOUSE_EK_TALK
    { 0, 1203,    2,  169,  271,  -176,  -280 }, // HOUSE_EK_TALK
    { 0, 1374,    2,  169,  271,  -176,  -280 }, // HOUSE_EK_TALK
    { 0,  690,  275,  170,  269,  -176,  -281 }, // HOUSE_EK_TALK
    { 0,  862,  275,  170,  269,  -179,  -282 }, // HOUSE_EK_TALK
    { 0,  174,    2,  170,  271,  -175,  -284 }, // HOUSE_EK_TALK
    { 0, 1034,  275,  170,  269,  -176,  -281 }, // HOUSE_EK_TALK
    { 0,  346,    2,  170,  271,  -175,  -284 }, // HOUSE_EK_TALK
    { 0, 1206,  275,  170,  269,  -179,  -282 }, // HOUSE_EK_TALK
    { 0, 1378,  275,  170,  269,  -176,  -281 }, // HOUSE_EK_TALK
    { 0,  518,    2,  170,  271,  -175,  -284 }, // HOUSE_EK_TALK
    { 0,  724, 1033,   46,  136,     6,   -53 }, // HOUSE_NOTES
    { 0,  678, 1033,   44,  141,     4,   -55 }, // HOUSE_NOTES
    { 0,  631, 1033,   45,  146,     0,   -57 }, // HOUSE_NOTES
    { 0,  584, 1033,   45,  150,    -3,   -61 }, // HOUSE_NOTES
    { 0,  561,  817,   44,  157,    -5,   -65 }, // HOUSE_NOTES
    { 0,  517,  817,   42,  165,    -6,   -68 }, // HOUSE_NOTES
    { 0,  472,  817,   43,  172,   -11,   -73 }, // HOUSE_NOTES
    { 0,  426,  817,   44,  181,   -16,   -78 }, // HOUSE_NOTES
    { 0,  236,  817,   49,  187,   -26,   -85 }, // HOUSE_NOTES
    { 0,  188,  817,   46,  191,   -30,   -87 }, // HOUSE_NOTES
    { 0,  134,  817,   52,  199,   -35,   -92 }, // HOUSE_NOTES
    { 0,   72,  817,   60,  207,   -43,   -97 }, // HOUSE_NOTES
    { 0,    2,  817,   68,  214,   -48,  -102 }, // HOUSE_NOTES
    { 0, 1969,  546,   71,  219,   -49,  -106 }, // HOUSE_NOTES
    { 0, 1890,  546,   77,  222,   -55,  -107 }, // HOUSE_NOTES
    { 0, 1812,  546,   76,  223,   -54,  -109 }, // HOUSE_NOTES
    { 0, 1727,  546,   83,  227,   -59,  -112 }, // HOUSE_NOTES
    { 0, 1642,  546,   83,  229,   -57,  -115 }, // HOUSE_NOTES
    { 0, 1554,  546,   86,  230,   -58,  -116 }, // HOUSE_NOTES
    { 0,  287,  817,  137,  183,   -68,   -91 }, // HOUSE_FIRE_GLOW
    { 0, 1156, 1033,  149,   58,   -75,   -58 }, // HOUSE_PROMPT_EXIT
    { 0,  772, 1033,  201,   59,  -101,   -59 }, // HOUSE_PROMPT_TUTORIAL
    { 0,  975, 1033,  179,   58,   -90,   -58 }, // HOUSE_PROMPT_TALK
    { 0,  607,  817,  580,  152,  -290,  -152 }, // HOUSE_DLG_0
    { 0, 1189,  817,  580,  152,  -290,  -152 }, // HOUSE_DLG_1
    { 0,    2, 1033,  580,  152,  -290,  -152 }, // HOUSE_DLG_2
};
