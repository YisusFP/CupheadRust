#pragma once
#include <SDL.h>
#include <cstdint>
#include "assets.h"
#include "audio.h"
#include "intro_cutscene_atlas.h"
#include "title_menu.h"

enum IntroCutscenePhase : uint8_t
{
    ICUT_OPENING = 0,
    ICUT_HOLD = 1,
    ICUT_TURNING = 2,
    ICUT_ENDING = 3,
    ICUT_DONE = 4,
};

struct IntroCutsceneAssets
{
    bool loaded;
    Sprite pages[INTRO_CUTSCENE_PAGES];
    Sprite open_sheets[INTRO_OPEN_SHEETS];
    Sprite turn_sheets[10];
    Sprite arrow;
    SoundClip sfx_pageturn[3];
    SoundClip sfx_devil_laugh;
    SoundClip sfx_dice_roll;
    SoundClip sfx_devil_slam;
    SoundClip sfx_devil_kick;
};

struct IntroCutsceneState
{
    IntroCutscenePhase phase;
    int page;
    float phase_t;
    float wait_t; // Desde la ultima pulsacion: la flecha sale a 1.75 s aunque la hoja siga girando.
    float total_t;
    bool arrow_visible;
    float arrow_alpha;
    bool skipped;
    int end_key; // Cuadro que se ve durante el fundido final.
    uint32_t rng;
};

void intro_cutscene_load_assets(SDL_Renderer *r, IntroCutsceneAssets &a);
void intro_cutscene_free_assets(IntroCutsceneAssets &a);
void intro_cutscene_init(IntroCutsceneState &s, uint32_t seed);
bool intro_cutscene_update(IntroCutsceneState &s, AudioEngine &audio, const SoundBank &bank,
                           const IntroCutsceneAssets &a, bool any_btn_pressed, bool pause_pressed, float dt);
// Cuadro del clip original que toca ahora: 0 = portada, INTRO_KEYS[0] = primer cuadro del primer giro, etc.
int intro_cutscene_key(const IntroCutsceneState &s);
void intro_cutscene_render(SDL_Renderer *r, const IntroCutsceneState &s, const IntroCutsceneAssets &a,
                           SDL_Texture *film_grain);
// Flecha y fundido final, encima del cuadro del libro.
void intro_cutscene_render_overlay(SDL_Renderer *r, const IntroCutsceneState &s, const IntroCutsceneAssets &a);
