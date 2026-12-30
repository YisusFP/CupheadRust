#include "render.h"
#include "render_mausoleum2.h"
#include "isle1_dialogue.h"
#include "bitmap_font.h"
#include "house_tutorial.h"
#include "ffi_core.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace
{
BitmapFontBank g_mausoleum_fonts;
bool g_mausoleum_fonts_loaded = false;

#ifdef __PSP__
Sprite g_maus_atlas[MAUS_NAT_PAGES] = {}; // los tres mausoleos: aqui solo cuesta el nombre
#endif
bool g_maus_art_tried = false;
Sprite g_maus_beam[CHALICE_BEAM_PAGES] = {};
Sprite g_maus_burst;
Sprite g_maus_power[POWER_UP_PAGES] = {};
bool g_maus_power_mugman = false;
Sprite g_maus_box, g_maus_tail, g_maus_arrow; // SpeechBubble
float g_maus_talk_since = 0.0f;               // Chalice_orb_transition arranca al llegar el caliz.

struct MausAudioBank
{
    bool loaded;
    SoundClip victory;
    SoundClip jar_shake;
    SoundClip jar_travel;
    SoundClip queen_appear;
    SoundClip jar_burst;
    SoundClip power_up;
    SoundClip lid_pop;
    SoundClip speech;
};
MausAudioBank g_maus_audio = {};
uint32_t g_prev_maus_sfx = 0;
SoundClip g_maus_speech[6] = {}; // Tramos de g_maus_audio.speech.
bool g_maus_win_bgm_started = false;

void ensure_maus_assets(SDL_Renderer *r)
{
    if (!g_mausoleum_fonts_loaded)
    {
        g_mausoleum_fonts_loaded = true;
        bmf_load(r, g_mausoleum_fonts, BMF_FELIX_REGULAR);
        bmf_load(r, g_mausoleum_fonts, BMF_VOGUE_BOLD);
    }
    if (!g_maus_art_tried)
    {
        g_maus_art_tried = true;
        char path[64];
#ifdef __PSP__
        for (int i = 0; i < MAUS_NAT_PAGES; ++i)
        {
            std::snprintf(path, sizeof(path), "assets/mausoleum_nat_atlas_%d.png", i);
            g_maus_atlas[i] = load_sprite(r, path);
        }
        maus::g_sheets = g_maus_atlas;
#else
        maus::g_rays = load_sprite(r, "assets/mausoleum_rays.png");
        if (maus::g_rays.tex)
            SDL_SetTextureScaleMode(maus::g_rays.tex, SDL_ScaleModeLinear);
#endif
        for (int i = 0; i < CHALICE_BEAM_PAGES; ++i)
        {
            std::snprintf(path, sizeof(path), "assets/mausoleum_beam_%d.png", i);
            g_maus_beam[i] = load_sprite(r, path);
        }
        g_maus_burst = load_sprite(r, "assets/mausoleum_burst.png");
        g_maus_box = load_sprite(r, "assets/map_ui/speech_bubble_box.png");
        g_maus_tail = load_sprite(r, "assets/map_ui/speech_bubble_tail.png");
        g_maus_arrow = load_sprite(r, "assets/map_ui/speech_bubble_arrow.png");
    }
    const bool mugman = render_player_is_mugman();
    if (!g_maus_power[0].tex || g_maus_power_mugman != mugman)
    {
        g_maus_power_mugman = mugman;
        for (int i = 0; i < POWER_UP_PAGES; ++i)
        {
            char path[64];
            std::snprintf(path, sizeof(path), "assets/house_power_%s_%d.png", mugman ? "mm" : "ch", i);
            free_sprite(g_maus_power[i]);
            g_maus_power[i] = load_sprite(r, path);
        }
    }
}

void ensure_maus_audio()
{
    if (g_maus_audio.loaded)
        return;
    g_maus_audio.loaded = true;
    g_maus_audio.victory = load_wav("assets/audio/sfx_maus_victory.wav");
    g_maus_audio.jar_shake = load_wav("assets/audio/sfx_maus_jar_shake.wav");
    g_maus_audio.jar_travel = load_wav("assets/audio/sfx_maus_jar_travel.wav");
    g_maus_audio.queen_appear = load_wav("assets/audio/sfx_maus_queen_appear.wav");
    g_maus_audio.jar_burst = load_wav("assets/audio/sfx_maus_jar_burst.wav");
    g_maus_audio.power_up = load_wav("assets/audio/sfx_maus_power_up.wav");
    g_maus_audio.lid_pop = load_wav("assets/audio/sfx_maus_lid_pop.wav");
    g_maus_audio.speech = load_wav("assets/audio/sfx_maus_speech.wav");
    split_wav(g_maus_audio.speech, CHALICE_SPEECH_SPAN, 6, g_maus_speech);
}

/// Los dibujos miran a la izquierda: los prefabs llevan FlipX = 1 y flipY solo se suma al salir por la derecha.
constexpr bool GHOST_FLIP_X = true;

/// Lo que dice el caliz segun los mausoleos ganados antes (CHALICE_TALKS del core).
const char *chalice_line(const MausoleumView &mv)
{
    if (mv.talk)
    {
        const char *const *talk = CHALICE_R2; // sin `(a ? R2 : R3)[i]`: GCC 13 devuelve siempre la primera de R3
        if (mv.talk != 1)
            talk = CHALICE_R3;
        return talk[std::min(3, (int)mv.chalice_page)];
    }
    return CHALICE_R1_FIRST[std::min(5, (int)mv.chalice_page)];
}

/// Mausoleum_Regular_Ghost.prefab alterna dos dibujos; Mausoleum_Sine_Ghost.prefab usa ghost_e.
int ghost_frame(const MausoleumGhostView &gh)
{
    const float t = gh.anim_t + 1.0f / 60.0f; // El Animator ya avanzo en el cuadro en que nace.
    if (gh.kind == MAUS_GHOST_CIRCLE) // este y el grande, en las hojas de su isla
        return maus::piece(MAUS_CIRCLE, (int)(t * 24.0f) % 24);
    if (gh.kind == MAUS_GHOST_BIG)
        return maus::piece(MAUS_BIG, (int)(t * 24.0f) % 25);
    if (gh.kind == 1)
        return MAUS_GHOST_E + (int)(t * 24.0f) % 22;
    // El controlador empieza en Pick, un estado vacio de 0.1 s que deja a la vista el sprite del prefab.
    const float clip = t - 0.1f;
    if (clip < 0.0f)
        return MAUS_GHOST_C;
    return gh.variant ? MAUS_GHOST_D + (int)(clip * 24.0f) % 24
                      : MAUS_GHOST_C + (int)(clip * 24.0f) % 20;
}

/// Chalice_Character. Los clips van a 24 cuadros por segundo; la rafaga magica cuelga de Magic_Burst_Offset.
void draw_chalice(SDL_Renderer *r, const MausoleumView &mv, float world_time)
{
    const float x = mv.chalice_x, y = mv.chalice_y;
    const int f = (int)(mv.chalice_t * 24.0f);
    int magic = -1;
    switch (mv.chalice_state)
    {
    case CHALICE_STATE_LID_POP:
    case CHALICE_STATE_ARC:
        maus::draw(r, MAUS_APPEAR + (int)(world_time * 24.0f) % 3, x, y);
        return;
    case CHALICE_STATE_MAGIC_BURST:
        magic = f; // Chalice_Magic_Burst (10) y _mid (17)
        break;
    default:
        if (mv.power_t >= 0.0f && mv.power_t < 28.0f / 24.0f)
            magic = 27 + (int)(mv.power_t * 24.0f); // Chalice_Magic_Burst_End
        break;
    }
    if (magic == 0)
    {
        maus::draw(r, MAUS_IDLE, x, y);
        return;
    }
    if (magic > 0)
    {
        // Las hojas 0011 y 0015 no existen: el clip repite la 0010 y sostiene la 0014.
        static const uint8_t MID[17] = {8, 9, 10, 11, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23};
        const int id = magic < 10 ? magic - 1 : magic < 27 ? MID[magic - 10] : std::min(51, magic - 27 + 24);
        maus::draw(r, MAUS_MAGIC + id, x + 11.0f, y + 244.0f);
        return;
    }
    int t = (int)((world_time - g_maus_talk_since) * 24.0f);
    if (mv.power_t >= 28.0f / 24.0f)
        t = (int)(mv.power_t * 24.0f) + 1; // Termina _End con un Chalice_Idle entero.
    if (t < 7)
    {
        if (t >= 5)
            maus::draw(r, MAUS_IDLE + t - 5, x, y);
        maus::draw(r, MAUS_APPEAR + 3 + std::max(0, t), x, y);
    }
    else if (t < 53) // Chalice_orb_transition y una vuelta de Chalice_Idle
        maus::draw(r, MAUS_IDLE + (t < 29 ? t - 5 : t - 29), x, y);
    else
    {
        const int k = (t - 53) % 48; // Chalice_Talk y Chalice_IdleTransition
        maus::draw(r, k < 40 ? MAUS_TALK + k : MAUS_IDLE + 16 + k - 40, x, y);
    }
}

/// URN_WORLD2 y URN_WORLD3, con los destellos de las hojas comunes.
void draw_urn2(SDL_Renderer *r, const MausoleumView &mv, bool front)
{
    const bool popped = maus::popped(mv);
    if (!front)
    {
        maus::draw_urn_back(r, mv, popped);
        return;
    }
    if (maus::urn_shake(mv) >= 0)
        return;
    const maus::Stage &s = maus::stage();
    if (mv.won && mv.chalice_state == CHALICE_STATE_SPARKLE)
        maus::draw(r, MAUS_URN_SPARKLES + (int)(mv.chalice_t * 24.0f) % 17, s.root.x + s.sparkles.x, s.root.y + s.sparkles.y);
    if (mv.won && mv.chalice_state == CHALICE_STATE_LID_POP && mv.chalice_t < 14.0f / 24.0f)
        maus::draw(r, MAUS_SPARK + (int)(mv.chalice_t * 24.0f), s.root.x + s.spark.x, s.root.y + s.spark.y);
    maus::draw_urn_front(r, mv, popped);
}

/// URN_WORLD1. Las tres vibraciones van a 12 cuadros por segundo y ya traen la tapa. Shake.anim deja fuera su ultima hoja.
void draw_urn(SDL_Renderer *r, const MausoleumView &mv, bool front)
{
    if (mv.isle >= 2)
        return draw_urn2(r, mv, front);
    const float x = 0.0f, y = -20.0f;
    const bool flash = mv.urn_state == 2;
    const bool popped = maus::popped(mv);
    static const int CLIPS[4][2] = {{0, 0}, {MAUS_URN_SHAKE, 21}, {MAUS_URN_SMALL, 12}, {MAUS_URN_BIG, 23}};
    const int *clip = CLIPS[mv.urn_shake_kind & 3];
    const int sf = (int)(mv.urn_shake_t * 12.0f);
    const bool shaking = !mv.won && !mv.no_chalice && sf >= 0 && sf < clip[1];
    const bool dull = popped || mv.no_chalice; // NoGlow.anim: sin brillo ni tapa si ya se gano
    if (!front)
    {
        if (shaking)
            maus::draw(r, maus::piece((MausIslePiece)clip[0], sf), x, y, flash);
        else
            maus::draw(r, maus::piece(dull ? MAUS_URN_BACK_NO_GLOW : MAUS_URN_BACK), x, y, flash);
        return;
    }
    if (shaking)
        return;
    if (mv.won && mv.chalice_state == CHALICE_STATE_SPARKLE)
        maus::draw(r, MAUS_URN_SPARKLES + (int)(mv.chalice_t * 24.0f) % 17, -12.1f, -11.5f); // aun sin mover
    if (mv.won && mv.chalice_state == CHALICE_STATE_LID_POP && mv.chalice_t < 14.0f / 24.0f)
        maus::draw(r, MAUS_SPARK + (int)(mv.chalice_t * 24.0f), 5.7f, 25.9f);
    if (!dull)
        maus::draw(r, maus::piece(MAUS_URN_LID), 5.4f, 48.4f, flash);
    else if (mv.chalice_state == CHALICE_STATE_LID_POP && mv.chalice_t < 0.9166667f)
        maus::draw(r, maus::piece(MAUS_URN_LID_NO_GLOW), 5.4f, 48.4f + mv.chalice_t * 478.0f / 0.9166667f);
    maus::draw(r, maus::piece(dull ? MAUS_URN_NO_GLOW : MAUS_URN), x, y, flash);
}
} // namespace

/// Los sonidos abren ocho archivos: que sea en la pantalla de carga y no al empezar a jugar.
void mausoleum_load_audio()
{
    ensure_maus_audio();
}

#ifdef __PSP__
int mausoleum_pages(SDL_Renderer *r, uint8_t isle, bool finale, Sprite *out)
{
    ensure_maus_assets(r);
    int n = 0;
    const auto add = [&](int group) {
        for (int i = 0; i < MAUS_NAT_GROUP_COUNT[group]; ++i)
            out[n++] = g_maus_atlas[MAUS_NAT_GROUP_FIRST[group] + i];
    };
    if (!finale)
    {
        add(MAUS_GROUP_FIGHT);
        add(MAUS_GROUP_ISLE1 + isle - 1);
        add(MAUS_NAT_GROUP_RAYS);
        return n;
    }
    add(MAUS_GROUP_FINALE);
    for (const Sprite &s : {g_maus_box, g_maus_tail, g_maus_arrow, g_maus_power[0], g_maus_beam[0], g_maus_burst})
        out[n++] = s;
    return n;
}
#else
void mausoleum_load_art(SDL_Renderer *r)
{
    ensure_maus_assets(r);
}

void mausoleum_free_art()
{
    for (Sprite *s : {&maus::g_rays, &g_maus_beam[0], &g_maus_burst, &g_maus_box, &g_maus_tail, &g_maus_arrow, &g_maus_power[0]})
        free_sprite(*s);
    static_assert(CHALICE_BEAM_PAGES == 1 && POWER_UP_PAGES == 1, "faltan hojas por soltar");
    g_maus_art_tried = false;
}
#endif

void mausoleum_tick_audio(AudioEngine &audio, const GameState &state, float sfx_vol)
{
    MausoleumView mv;
    if (!mausoleum_view(&state, &mv))
        return;
    ensure_maus_audio();

    if (state.world_time < 0.08f)
    {
        g_prev_maus_sfx = 0;
        g_maus_win_bgm_started = false;
    }

    const uint32_t rising = mv.sfx_flags & ~g_prev_maus_sfx;
    g_prev_maus_sfx = mv.sfx_flags;

#ifdef CUPHEAD_PSP_OPT
    const float vol = 1.77f * sfx_vol; // Cada clip llega normalizado a 0.62 de pico.
#else
    const float vol = sfx_vol;
#endif
    // Volumenes de AudioManager. La muerte de los fantasmas no aparece: en el juego su volumen es 0.
    if (rising)
    {
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        if (rising & MAUS_SFX_VICTORY)
            audio_play_sfx_unlocked(&audio, &g_maus_audio.victory, 0.80f * sfx_vol);
        if (rising & MAUS_SFX_JAR_SHAKE)
            audio_play_sfx_unlocked(&audio, &g_maus_audio.jar_shake, 0.15f * vol);
        if (rising & MAUS_SFX_LID_POP)
            audio_play_sfx_unlocked(&audio, &g_maus_audio.lid_pop, 0.45f * vol);
        if (rising & MAUS_SFX_JAR_TRAVEL)
            audio_play_sfx_unlocked(&audio, &g_maus_audio.jar_travel, 0.35f * vol);
        if (rising & MAUS_SFX_QUEEN_APPEAR)
            audio_play_sfx_unlocked(&audio, &g_maus_audio.queen_appear, 0.35f * vol);
        if (rising & MAUS_SFX_POWER_UP)
            audio_play_sfx_unlocked(&audio, &g_maus_audio.power_up, std::min(1.2f * sfx_vol, vol));
        if (rising & MAUS_SFX_JAR_BURST)
            audio_play_sfx_unlocked(&audio, &g_maus_audio.jar_burst, 0.35f * vol);
        if (rising & MAUS_SFX_SPEECH)
        {
            for (const auto &clip : g_maus_speech)
                audio_stop_clip(&audio, &clip);
            audio_play_sfx_unlocked(&audio, &g_maus_speech[mv.chalice_page % 6], 0.20f * vol);
        }
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }

    // legendarychaliceappear_cr: la musica cambia en cuanto cae el ultimo fantasma.
    if (mv.won && !g_maus_win_bgm_started && mv.chalice_state != CHALICE_STATE_NO_CHALICE)
    {
        g_maus_win_bgm_started = true;
        music_open_stream(&audio, "assets/audio/bgm_mausoleum_win.wav", 0.42f);
    }
}

void draw_mausoleum_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    ensure_maus_assets(r);
    // scene_level_mausoleum.unity: LevelCamera zoom=0.9 y seguimiento Relative (levels/hooks.rs).
    g_cam_zoom = 0.9f;
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;

    SDL_SetRenderDrawColor(r, 20, 14, 30, 255);
    SDL_RenderClear(r);

    MausoleumView mv;
    const bool playing = mausoleum_view(&state, &mv) != 0;
    const bool later = playing && mv.isle >= 2; // el II y el III
    maus::g_isle = playing ? mv.isle : 1;
#ifndef __PSP__
    if (playing)
        maus::g_sheets = mausoleum_assets_step(r, mv);
    if (!maus::g_sheets)
        return;
#endif
    maus::draw(r, maus::piece(MAUS_BG), 9.0f, -6.0f); // Background_WORLDn
    if (maus::g_isle == 3)
    {
        maus::draw(r, maus::piece(MAUS_TORCH_BACK), 0.0f, 0.0f);
        maus::draw(r, maus::piece(MAUS_TORCH_FRONT), 0.0f, 0.0f);
    }

    if (playing)
    {
        if (mv.chalice_state < CHALICE_STATE_DIALOGUE)
            g_maus_talk_since = state.world_time;

        // Capa Background: fondo de la urna, cartel, caliz y frente de la urna.
        draw_urn(r, mv, false);
        if (mv.help_sign_out)
            maus::draw(r, MAUS_HELP + ((int)(state.world_time * 16.0f)) % 6, 5.7f, 122.2f);
        const bool magic = mv.chalice_state == CHALICE_STATE_MAGIC_BURST || mv.power_t >= 0.0f;
        const bool chalice = maus::popped(mv);
        if (chalice && !magic)
            draw_chalice(r, mv, state.world_time);
        draw_urn(r, mv, true);

        // OnBurst, a 0.375 s de Power_Up: el aro de chispas rodea al jugador durante 14 cuadros.
        const int ring = mv.power_t >= 0.375f ? (int)((mv.power_t - 0.375f) * 24.0f) : 14;
        const auto draw_ring = [&](int frame) {
            if (g_maus_burst.tex)
                draw_sprite_frame(r, &g_maus_burst, CHALICE_BURST[frame], to_screen_fx(state.x), to_screen_fy(state.y + 53.0f),
                                  false, false);
        };
        if (ring >= 2 && ring < 14)
            draw_ring(14 + ring - 2);

        // Cuphead + VFX
        if (!draw_power_up(r, g_maus_power, g_maus_power_mugman, true, mv.power_t, to_screen_fx(state.x), to_screen_fy(state.y),
                           state.facing < 0))
        {
            draw_player_shadow(r, state, assets.cuphead);
            draw_vfx(r, state, assets, true);
            draw_player(r, state, assets.cuphead);
        }
        draw_vfx(r, state, assets, false);

        // Capa Projectiles: los fantasmas pasan por delante, girados hacia la urna.
        for (int i = 0; i < mv.ghost_count; ++i)
        {
            const MausoleumGhostView &gh = mv.ghosts[i];
            if (!gh.active)
                continue;
            maus::draw_turned(r, ghost_frame(gh), to_screen_fx(gh.x), to_screen_fy(gh.y), -gh.angle * 57.29578f, gh.flip_y != 0,
                              gh.kind == MAUS_GHOST_SMALL ? 0.7f : 1.0f, GHOST_FLIP_X);
        }
        maus::draw_hats(r, mv);

        // Capa Effects: la magia del caliz y el rayo que cae sobre el jugador (PlaySuperPowerup).
        if (chalice && magic)
            draw_chalice(r, mv, state.world_time);
        if (chalice)
            maus::draw_sparkle(r, mv);
        if (ring < 14)
            draw_ring(ring);
        const int bf = (int)(mv.power_t * 24.0f);
        if (mv.power_t >= 0.0f && bf < 36 && g_maus_beam[0].tex)
            draw_rotated_sprite_frame(r, g_maus_beam, CHALICE_BEAM[bf], to_screen_fx(state.x - 10.0f),
                                      to_screen_fy(state.y < -195.0f ? 146.0f : 368.0f), 0.0, false, 1.0f / CHALICE_BEAM_SCALE);

        maus::draw_window_light(r, state.world_time);
        // Foreground_WORLDn, con ParallaxLayer (Comparative, -0.2): se corre al reves que la camara.
        const maus::Spot fg = later ? maus::stage().fg : maus::Spot{2.1f, 7.3f};
        maus::draw(r, maus::piece(MAUS_FG), fg.x - 0.2f * g_cam_x, fg.y - 0.2f * g_cam_y);

        // DialogueInteraction (405.7, 45.9) + speechBubblePosition (0, 200)
        const float bx = to_screen_fx(405.7f), by = to_screen_fy(245.9f);
        const float saved_zoom = g_cam_zoom;
        g_cam_zoom = 1.0f;
        if (mv.talking)
        {
            const SpeechArt art = {&g_maus_box, &g_maus_tail, &g_maus_arrow, &g_mausoleum_fonts};
            draw_speech_bubble(r, art, chalice_line(mv), bx, by, !magic, state.world_time);
        }
        g_cam_zoom = saved_zoom;
    }
    else
    {
        draw_player_shadow(r, state, assets.cuphead);
        draw_player(r, state, assets.cuphead);
    }
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

/// Retrato de la tarjeta de derrota de los mausoleos II y III (_bossPortraitNormal y Hard). En pantalla.
void draw_mausoleum_mugshot(SDL_Renderer *r, uint8_t isle, float x, float y, float scale, float angle)
{
    if (!maus::g_sheets) // salen con la pelea, que se dibuja detras
        return;
    maus::g_isle = isle;
    const float saved = g_cam_zoom;
    g_cam_zoom = scale;
    maus::draw_turned(r, maus::piece(MAUS_MUGSHOT), x, y, angle);
    g_cam_zoom = saved;
}
