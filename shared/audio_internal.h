// Ayudas compartidas por los archivos audio_*.cpp (internas: main.cpp usa audio_dispatch.h).
#pragma once
#include <SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "assets.h"
#include "audio.h"
#include "debug_draw.h"
#include "hourglass_atlas.h"
#include "ffi_core.h"
#include "greybox.h"
#include "input.h"
#include "render.h"
#include "render_end.h"
#include "overworld.h"
#include "worldmap.h"
#include "equip_menu.h"
#include "shop_scene.h"
#include "isle1_dialogue.h"
#include "render_weapons.h"
#include "weapon_sfx.h"
#include "menu_profile.h"
#include "house_tutorial.h"
#include "intro_cutscene.h"
#include "title_menu.h"
#include "film_grain.h"
#include "frogs_sfx_table.h"
#include "flower_sfx_table.h"
#include "blimp_sfx_table.h"
#include "forest_sfx_table.h"
#include "tree_sfx_table.h"
#include "audio_dispatch.h"

// El AudioManager original mapea cada key a varias tomas y elige una al azar
// (Level_Audio.prefab); replicamos esa variacion con un contador determinista.
extern uint32_t g_sfx_variant;
// audio_stop_sfx (pausa, retry, cambio de modo) corta tambien los bucles de Hilda Berg (pedaleo, rueda de
// Geminis, motor, disparo, tic-tac del super): al volver hay que reiniciarlos aunque el estado no cambie.
extern bool g_blimp_audio_resync;
// Lo mismo con los bucles de las ranas (s_frogs_loops).
extern bool g_frogs_audio_resync;
// Bucles de Treetop Trouble que estan sonando (bits TREE_SFX_*); stop_all_sfx los corta y se vuelven a pedir.
extern uint32_t g_tree_loops;
// Y los de Funfair Fever (bits CIRCUS_SFX_*).
extern uint32_t g_circus_loops;
extern uint32_t g_mountain_loops;

const SoundClip *pick_variant(const SoundClip *set, int count);
void stop_variant_set(AudioEngine &audio, const SoundClip *set, int count);
void play_variant(AudioEngine &audio, const SoundClip *set, int count, float vol);
void play_variant_pitched(AudioEngine &audio, const SoundClip *set, const float *pitches, int count, float vol);

void sync_ambient_loops(AudioEngine &audio, const SoundBank &bank, const GameState &state, IntroAudio &st);
void play_forest_sfx(AudioEngine &audio, const SoundBank &bank, uint32_t fs);
void play_tree_sfx(AudioEngine &audio, const SoundBank &bank, uint32_t ts, uint32_t loops);
void play_circus_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state);
void play_mountain_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state);
void play_ground_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state, uint32_t flags);
void play_devil_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state, uint32_t dflags,
                    uint32_t p3flags);
void play_frogs_sfx(AudioEngine &audio, const SoundBank &bank, uint32_t fflags, uint32_t floops);
void play_flower_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state, uint32_t wflags);
void play_slime_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state, uint32_t sflags);
void play_super_beam_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state, float dt);
void play_super_arts_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state);
