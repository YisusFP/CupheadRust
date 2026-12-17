#pragma once
#include "atlas_types.h"
#include "cuphead_atlas.h"
// Auto-generado por tools/extract_player_scared.py (Intro_Scared, atlas_player de Cuphead_Data)

// La pagina va en el hueco extra de Assets::cuphead (solo se carga en The Devil).
const int PLAYER_SCARED_PAGE = CUPHEAD_ATLAS_PAGES;
const int ANIM_PLAYER_SCARED = ANIM_COUNT; // id fuera de CUPHEAD_ANIMS
const float PLAYER_SCARED_FPS = 24.0f;

static const SpriteFrame PLAYER_SCARED_FRAMES[11] = {
    { PLAYER_SCARED_PAGE,  137,  779,  145,  167,   -75,  -167 }, // player_ch_scared_0001
    { PLAYER_SCARED_PAGE,  284,  682,  147,  158,   -76,  -158 }, // player_ch_scared_0002
    { PLAYER_SCARED_PAGE,    2,  779,  133,  226,   -65,  -226 }, // player_ch_scared_0003
    { PLAYER_SCARED_PAGE,    2,    2,  221,  263,   -99,  -263 }, // player_ch_scared_0004
    { PLAYER_SCARED_PAGE,  242,  258,  235,  253,   -97,  -257 }, // player_ch_scared_0005
    { PLAYER_SCARED_PAGE,    2,  524,  251,  253,  -106,  -257 }, // player_ch_scared_0006
    { PLAYER_SCARED_PAGE,    2,  267,  238,  255,   -98,  -258 }, // player_ch_scared_0007
    { PLAYER_SCARED_PAGE,  225,    2,  240,  254,   -98,  -257 }, // player_ch_scared_0008
    { PLAYER_SCARED_PAGE,  467,    2,  197,  247,   -96,  -251 }, // player_ch_scared_0009
    { PLAYER_SCARED_PAGE,  386,  513,  139,  157,   -73,  -159 }, // player_ch_scared_0010
    { PLAYER_SCARED_PAGE,  255,  513,  129,  167,   -64,  -170 }, // player_ch_scared_0011
};

// >= 0: PLAYER_SCARED_FRAMES; < 0: cuphead_idle_000N (N = -valor) del atlas normal
static const int8_t PLAYER_SCARED_SEQ[45] = {0, 1, 2, 3, 4, 5, 6, 7, 4, 5, 6, 7, 4, 5, 6, 7, 4, 5, 6, 7, 4, 5, 6, 7, 4, 5, 6, 7, 4, 5, 6, 7, 4, 5, 6, 7, 8, 9, 10, -5, -4, -3, -2, -1, -1};
