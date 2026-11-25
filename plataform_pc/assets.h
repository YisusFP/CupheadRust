#pragma once
#include <SDL.h>
#include "audio.h"
#include "carrot_atlas.h"
#include "cuphead_atlas.h"
#include "dirt_atlas.h"
#include "explo_atlas.h"
#include "ffi_core.h"
#include "hud_atlas.h"
#include "onion_atlas.h"
#include "potato_atlas.h"
#include "radish_atlas.h"
#include "ui_atlas.h"

struct Sprite
{
    SDL_Texture *tex;
    int w;
    int h;
};

struct Assets
{
    Sprite cuphead[CUPHEAD_ATLAS_PAGES];
    Sprite hud;
    Sprite sky;
    Sprite far_bg;
    Sprite bg;
    Sprite mid;
    Sprite fg;
    Sprite potato[POTATO_ATLAS_PAGES];
    Sprite onion[ONION_ATLAS_PAGES];
    Sprite carrot[CARROT_ATLAS_PAGES];
    Sprite dirt[DIRT_ATLAS_PAGES];
    Sprite explo[EXPLO_ATLAS_PAGES];
    Sprite radish[RADISH_ATLAS_PAGES];
    Sprite ui[UI_ATLAS_PAGES]; // tarjetas READY? / WALLOP! / KNOCKOUT (siempre residentes)
};

struct SoundBank
{
    SoundClip sfx_jump;
    SoundClip sfx_dash;
    SoundClip sfx_shoot;
    SoundClip sfx_shoot_loop;
    SoundClip sfx_parry;
    SoundClip sfx_hit[5];              // player_hit: el AudioManager original elige al azar
    SoundClip sfx_potato_spit[3];      // Potato_Spit_01/002/003
    SoundClip sfx_carrot_beam[2];      // MindMeld_BeamFire_01/02
    SoundClip sfx_carrot_bomb[4];      // Carrot_Bomb_Explode_01..04 (mini-zanahoria destruida)
    SoundClip sfx_knockout;
    SoundClip sfx_ex_fire;
    SoundClip sfx_ex_hit;
    SoundClip sfx_parry_full;
    SoundClip sfx_land;
    SoundClip sfx_parry_power;
    SoundClip sfx_damage_crack[4];     // player_damage_crack_level1..4 (segun vida restante)
    SoundClip sfx_potato_ground;
    SoundClip sfx_potato_worm[2];      // Potato_Spit_Worm_01/02
    SoundClip sfx_worm_explode[2];     // Potato_Worm_Explode_01/02 (lombriz rosa destruida)
    SoundClip sfx_onion_rise;
    SoundClip sfx_onion_crying;
    SoundClip sfx_onion_teardrop[6];   // Onion_Teardrop_01..06
    SoundClip sfx_onion_die;
    SoundClip sfx_onion_bashful;
    SoundClip sfx_radish_start;
    SoundClip sfx_radish_end;
    SoundClip sfx_radish_voice_death;
    SoundClip sfx_radish_death;
    SoundClip sfx_carrot_rise;
    SoundClip sfx_carrot_mindmeld;
    SoundClip sfx_carrot_die;
    SoundClip sfx_boss_explo;
    SoundClip sfx_ko_voice;            // level_announcer_knockout
    SoundClip sfx_defeat_sting;        // level_boss_defeat_sting (silbato de derrota, 1.4s tras KO)
    SoundClip sfx_announcer_ready;     // level_announcer_ready (inicio de pelea)
    SoundClip sfx_announcer_begin;     // level_announcer_begin ("Wallop!")
};

Sprite load_sprite(SDL_Renderer *r, const char *path, SDL_BlendMode blend = SDL_BLENDMODE_BLEND);
void free_sprite(Sprite &s);
Assets load_level_assets(SDL_Renderer *r);
void step_level_phase_assets(SDL_Renderer *r, Assets &assets, const GameState &state);
void reload_retry_assets(SDL_Renderer *r, Assets &assets);
void free_level_assets(Assets &assets);

SoundBank load_sound_bank();
void free_sound_bank(SoundBank &bank);
