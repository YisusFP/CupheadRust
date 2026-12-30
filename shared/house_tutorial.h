#pragma once
#include <SDL.h>
#include <cstdint>
#include "assets.h"
#include "audio.h"
#include "bitmap_font.h"
#include "ffi_core.h"
#include "house_scene_atlas.h"
#include "house_voices.h"
#include "tutorial_atlas.h"

const int MAX_INTRO_BULLETS = 24;
const int MAX_INTRO_EX = 4;
const int MAX_INTRO_VFX = 24;

const uint8_t HOUSE_ZONE_NONE = 0;
const uint8_t HOUSE_ZONE_EXIT = 1;
const uint8_t HOUSE_ZONE_TUTORIAL = 2;
const uint8_t HOUSE_ZONE_TALK = 3;

const uint8_t HOUSE_ACT_NONE = 0;
const uint8_t HOUSE_ACT_EXIT_WORLDMAP = 1;
const uint8_t HOUSE_ACT_ENTER_TUTORIAL = 2;

const uint8_t HOUSE_SFX_TALK = 1 << 0;
const uint8_t HOUSE_SFX_POTION = 1 << 1;
const uint8_t HOUSE_SFX_REVEAL = 1 << 2;

// HouseState._h0: conversacion que toca segun el avance de la partida.
const uint8_t HOUSE_TALK_INITIAL = 0;
const uint8_t HOUSE_TALK_POST = 1;
const uint8_t HOUSE_TALK_TUTORIAL_DONE = 2;
const uint8_t HOUSE_TALK_SOME_BOSSES = 3;
const uint8_t HOUSE_TALK_ISLE_DONE = 4;
const uint8_t HOUSE_STAGE_TALK = 0; // HouseState._h1

const uint8_t TUT_ACT_NONE = 0;
const uint8_t TUT_ACT_EXIT_HOUSE = 1;

const uint8_t TUT_SFX_EXPLODE = 1 << 0;
const uint8_t TUT_SFX_COIN = 1 << 1;
const uint8_t TUT_SFX_REVIVE = 1 << 2;

struct IntroBullet
{
    float x, y, vx, vy;
    bool active;
    uint8_t _p0, _p1, _p2;
};

struct IntroExBullet
{
    float x, y, vx, vy;
    float anim_time, total_damage, hit_cd, freeze_timer;
    bool active, dead;
    uint8_t _p0, _p1;
};

struct IntroVfx
{
    float x, y, anim_time;
    uint8_t kind;
    bool active;
    int8_t facing;
    uint8_t follow;
};

struct IntroPlayer
{
    float x, y, y_norm;
    float jump_timer, dash_timer, dash_cooldown, fire_timer, anim_time;
    float turn_timer, duck_trans_timer, parry_timer, ex_timer;
    float super_meter, hitstop_timer, drop_timer, world_time;
    int8_t facing, dash_dir, aim_x, aim_y;
    int8_t ex_aim_x, ex_aim_y;
    uint8_t anim_id, shot_wave_idx;
    bool grounded, jump_holding, air_dash_used, locked;
    bool ducking, is_shooting, parry_ready, ex_fired;
    bool ex_air_able;
    uint8_t jump_buffer, landing;
    uint8_t animator[7]; // PlayerAnimator (core/src/player/animator.rs)
    uint32_t sfx_flags;
    uint32_t rng;
};

struct HouseState
{
    IntroPlayer player;
    IntroBullet bullets[MAX_INTRO_BULLETS];
    IntroExBullet ex_bullets[MAX_INTRO_EX];
    IntroVfx vfx[MAX_INTRO_VFX];
    float ek_anim_time;
    float notes_anim_time;
    float exit_timer;
    bool dialogue_active;
    uint8_t dialogue_page;
    uint8_t prompt;
    uint8_t action;
    bool can_shoot;
    uint8_t house_sfx;
    uint8_t _h0, _h1;
    float cam_x;
    float ek_t;      // Tiempo dentro de ek_clip.
    float page_lock; // Falta para que el boton pase de pagina.
    float power_t;   // Power_Up del jugador (< 0: no corre).
    float cue_t;
    uint8_t cue;
    uint8_t ek_clip; // Fila de HOUSE_CLIP_*.
    uint8_t ek_loops, ek_flags;
    uint8_t voice; // Fila de HOUSE_VOICE_GROUP.
    uint8_t voice_alt;
    int8_t walk;
    uint8_t _h2;
};

struct TutorialState
{
    IntroPlayer player;
    IntroBullet bullets[MAX_INTRO_BULLETS];
    IntroExBullet ex_bullets[MAX_INTRO_EX];
    IntroVfx vfx[MAX_INTRO_VFX];
    float cam_x;
    float target_hp;
    float target_flash;
    float target_anim_time;
    float ghost_y;
    float ghost_anim_time;
    float ghost_revive_timer;
    float coin_anim_time;
    bool pyramid_alive;
    uint8_t active_sphere;
    bool ghost_reviving;
    bool coin_collected;
    bool prompt_exit;
    uint8_t action;
    uint8_t tut_sfx;
    uint8_t _t0;
};

static_assert(sizeof(IntroBullet) == 20, "FFI IntroBullet size mismatch");
static_assert(sizeof(IntroExBullet) == 36, "FFI IntroExBullet size mismatch");
static_assert(sizeof(IntroVfx) == 16, "FFI IntroVfx size mismatch");
static_assert(sizeof(IntroPlayer) == 100, "FFI IntroPlayer size mismatch");
static_assert(sizeof(HouseState) == 1156, "FFI HouseState size mismatch");
static_assert(sizeof(TutorialState) == 1148, "FFI TutorialState size mismatch");

extern "C"
{
    void house_init(HouseState *state, uint32_t seed, uint8_t spawn_mode);
    void house_update(HouseState *state, const InputState *input, bool interact_pressed, float dt);
    void house_set_talk(HouseState *state, uint8_t talk);
    void tutorial_init(TutorialState *state, uint32_t seed);
    void tutorial_update(TutorialState *state, const InputState *input, bool interact_pressed, float dt);
}

struct HouseAssets
{
    bool loaded;
    bool mugman;
    Sprite bg;
    Sprite fg;
    Sprite kettle[HOUSE_KETTLE_PAGES];
    Sprite power_up[POWER_UP_PAGES];
    Sprite cuphead[CUPHEAD_ATLAS_PAGES];
    Sprite hud;
    Sprite bubble[4];
    Sprite bubble_stem;
    Sprite speech_box, speech_tail, speech_arrow;
    Sprite glyph_box;
    Sprite glyph_tail;
    Sprite glyph_circle;
    BitmapFontBank fonts;
    SoundClip voices; // Todas juntas; ek_voice son tramos de este.
    SoundClip ek_voice[HOUSE_VOICE_CLIPS];
    SoundClip sfx_potion_poof;
    SoundClip sfx_potion_reveal;
    SoundClip sfx_powerup;
};

struct TutorialAssets
{
    bool loaded;
    Sprite bg;
    Sprite fg;
    Sprite atlas[TUTORIAL_ATLAS_PAGES];
    Sprite cuphead[CUPHEAD_ATLAS_PAGES];
    Sprite explo[EXPLO_ATLAS_PAGES];
    Sprite hud;
    Sprite bubble[4];
    Sprite bubble_stem;
    Sprite speech_box, speech_tail, speech_arrow;
    Sprite glyph_box;
    Sprite glyph_tail;
    Sprite glyph_circle;
    BitmapFontBank fonts;
    SoundClip sfx_explode;
    SoundClip sfx_coin;
    SoundClip sfx_revive;
};

#ifdef CUPHEAD_PSP_OPT
// El dibujo del boton de la consola que tiene asignado esa accion.
enum PspAction { PAD_JUMP, PAD_SHOOT, PAD_DASH, PAD_EX, PAD_SWITCH, PAD_LOCK, PAD_DOWN };
void draw_pad_symbol(SDL_Renderer *r, const BitmapFontBank &fonts, int action, float cx, float cy, float size,
                     SDL_Color ink = {30, 30, 33, 255});
#endif

// SpeechBubble.cs. base: speechBubblePosition del interlocutor, ya en pantalla.
struct SpeechArt
{
    const Sprite *box, *tail, *arrow;
    const BitmapFontBank *fonts;
};
void draw_speech_bubble(SDL_Renderer *r, const SpeechArt &art, const char *raw_txt, float base_sx, float base_sy,
                        bool show_arrow, float anim_t);

// Recorta un WAV con varias voces en clips que comparten sus muestras. Solo se libera el entero.
void split_wav(const SoundClip &whole, const uint32_t spans[][2], int count, SoundClip *out);

// anim_player_powerup y su version con el destello del caliz. false: ese cuadro usa el dibujo normal del jugador.
bool draw_power_up(SDL_Renderer *r, const Sprite *pages, bool mugman, bool super, float t, float sx, float sy, bool flip_x);

void house_load_assets(SDL_Renderer *r, HouseAssets &assets, bool mugman_palette = false);
void house_free_assets(HouseAssets &assets);
void house_dispatch_audio(AudioEngine &audio, const SoundBank &bank, const HouseAssets &ha,
                          const HouseState &hs, bool &prev_shoot);
void house_render(SDL_Renderer *r, const HouseState &hs, const HouseAssets &ha,
                  SDL_Texture *film_grain, bool show_debug, bool present = true);

void tutorial_load_assets(SDL_Renderer *r, TutorialAssets &assets, bool mugman_palette = false);
void tutorial_free_assets(TutorialAssets &assets);
void tutorial_dispatch_audio(AudioEngine &audio, const SoundBank &bank, const TutorialAssets &ta,
                             const TutorialState &ts, bool &prev_shoot);
void tutorial_render(SDL_Renderer *r, const TutorialState &ts, const TutorialAssets &ta,
                     SDL_Texture *film_grain, bool show_debug, bool present = true);
