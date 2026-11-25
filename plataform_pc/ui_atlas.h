#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_ui_atlas.py (tarjetas READY? / WALLOP! / KNOCKOUT)

const int UI_ATLAS_PAGES = 1;

enum UiSprite {
    UI_FRAME_READY = 0,
    UI_FRAME_WALLOP = 1,
    UI_FRAME_KO = 2,
    UI_FRAME_COUNT = 3
};

static const SpriteFrame UI_FRAMES[UI_FRAME_COUNT] = {
    { 0,   2,   2, 513, 289, -257, -145 }, // ui_ready
    { 0, 1032,   2, 513, 288, -257, -144 }, // ui_wallop
    { 0, 517,   2, 513, 289, -257, -145 }, // ui_ko
};
