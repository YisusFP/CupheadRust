#pragma once
#include <cstdint>
#include "cuphead_atlas.h"
#include "hud_atlas.h"
#include "potato_atlas.h"
#include "onion_atlas.h"
#include "carrot_atlas.h"
#include "radish_atlas.h"
#include "dirt_atlas.h"
#include "explo_atlas.h"

struct TextureSlice {
    uint16_t *pixels;
    int w;
    int h;
    int tw;
    int th;
};

struct Texture2D {
    int w;
    int h;
    int psm;
    int slice_count;
    TextureSlice slices[4];
};

enum AssetPhaseState {
    ASSET_UNLOADED = 0,
    ASSET_LOADING = 1,
    ASSET_READY = 2,
};

struct Assets {
    Texture2D cuphead[16];
    int cuphead_count;

    Texture2D sky;
    Texture2D far;
    Texture2D bg;
    Texture2D mid;
    Texture2D fg;

    Texture2D explo[EXPLO_ATLAS_PAGES];
    Texture2D dirt[DIRT_ATLAS_PAGES];
    Texture2D radish[RADISH_ATLAS_PAGES];

    Texture2D potato[POTATO_ATLAS_PAGES];
    Texture2D onion[ONION_ATLAS_PAGES];
    Texture2D carrot[CARROT_ATLAS_PAGES];

    Texture2D hud;

    volatile int potato_state;
    volatile int onion_state;
    volatile int carrot_state;
};

bool load_resident_assets(Assets &a);
void preload_phase(Assets &a, int phase);
void start_bg_preload_phase(Assets &a, int phase);
void poll_bg_preload(Assets &a);
void unload_phase_assets(Assets &a, int phase);
void free_assets(Assets &a);
