#include "render.h"
#include "render_anim.h"
#include "mausoleum_atlas.h"
#include "isle1_dialogue.h"
#include "bitmap_font.h"
#include "ffi_core.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace
{
BitmapFontBank g_mausoleum_fonts;
bool g_mausoleum_fonts_loaded = false;

Sprite g_maus_atlas[MAUS_ATLAS_PAGES] = {};
bool g_maus_atlas_tried = false;

struct MausAudioBank
{
    bool loaded;
    SoundClip victory;
    SoundClip jar_shake;
    SoundClip jar_travel;
    SoundClip queen_appear;
    SoundClip jar_burst;
    SoundClip power_up;
    SoundClip ghost_death;
};
MausAudioBank g_maus_audio = {};
uint32_t g_prev_maus_sfx = 0;
uint8_t g_prev_ghosts_left = 255;
bool g_maus_win_bgm_started = false;

void ensure_maus_assets(SDL_Renderer *r)
{
    if (!g_mausoleum_fonts_loaded)
    {
        g_mausoleum_fonts_loaded = true;
        bmf_load(r, g_mausoleum_fonts, BMF_MEMPHIS_MEDIUM);
        bmf_load(r, g_mausoleum_fonts, BMF_VOGUE_EXTRABOLD);
    }
    if (!g_maus_atlas_tried)
    {
        g_maus_atlas_tried = true;
        char path[64];
        for (int i = 0; i < MAUS_ATLAS_PAGES; ++i)
        {
            std::snprintf(path, sizeof(path), "assets/mausoleum_atlas_%d.png", i);
            g_maus_atlas[i] = load_sprite(r, path);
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
    g_maus_audio.ghost_death = load_wav("assets/audio/sfx_maus_ghost_death.wav");
}

void draw_dialogue_box(SDL_Renderer *r, const char *text, int page, int total)
{
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    // Burbuja crema vintage estilo Cuphead SpeechBubble
    SDL_SetRenderDrawColor(r, 52, 38, 28, 185);
    SDL_FRect shadow = {196.0f, 514.0f, 900.0f, 152.0f};
    SDL_RenderFillRectF(r, &shadow);
    SDL_SetRenderDrawColor(r, 242, 229, 200, 248);
    SDL_FRect box = {190.0f, 508.0f, 900.0f, 152.0f};
    SDL_RenderFillRectF(r, &box);
    SDL_SetRenderDrawColor(r, 64, 46, 34, 255);
    SDL_RenderDrawRectF(r, &box);
    SDL_FRect inner = {196.0f, 514.0f, 888.0f, 140.0f};
    SDL_RenderDrawRectF(r, &inner);

    bmf_draw_text(r, g_mausoleum_fonts, BMF_VOGUE_EXTRABOLD, "LEGENDARY CHALICE",
                  220.0f, 536.0f, 22.0f, SDL_Color{156, 48, 34, 255}, false);
    bmf_draw_text_wrapped(r, g_mausoleum_fonts, BMF_MEMPHIS_MEDIUM, text,
                          640.0f, 588.0f, 23.0f, 820.0f, SDL_Color{36, 30, 26, 255}, true, 1.08f);

    char hint[48];
    std::snprintf(hint, sizeof(hint), "Z (%d/%d)", page + 1, total);
    bmf_draw_text_right(r, g_mausoleum_fonts, BMF_VOGUE_EXTRABOLD, hint,
                        1068.0f, 638.0f, 18.0f, SDL_Color{110, 82, 60, 240});
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

int ghost_base_id(uint8_t kind, int &count)
{
    // Mapeo exacto desde Mausoleum_*_Ghost.prefab:
    // 0 Regular -> ghost_c (20f), 1 Sine -> ghost_e (22f), 2 Big -> ghost_a (25f),
    // 3 Circle -> ghost_b (24f), 4 Dash/Delay -> ghost_d (24f)
    switch (kind)
    {
    case 1: count = 22; return MAUS_MAUSOLEUM_GHOST_E_0001;
    case 2: count = 25; return MAUS_MAUSOLEUM_GHOST_A_0001;
    case 3: count = 24; return MAUS_MAUSOLEUM_GHOST_B_0001;
    case 4: count = 24; return MAUS_MAUSOLEUM_GHOST_D_0001;
    default: count = 20; return MAUS_MAUSOLEUM_GHOST_C_0001;
    }
}
} // namespace

void mausoleum_tick_audio(AudioEngine &audio, const GameState &state, float sfx_vol)
{
    MausoleumView mv;
    if (!mausoleum_view(&state, &mv))
        return;
    ensure_maus_audio();

    if (state.world_time < 0.08f)
    {
        g_prev_maus_sfx = 0;
        g_prev_ghosts_left = mv.ghosts_left;
        g_maus_win_bgm_started = false;
    }

    if (mv.ghosts_left < g_prev_ghosts_left && mv.won == 0)
        audio_play_sfx_unlocked(&audio, &g_maus_audio.ghost_death, 0.72f * sfx_vol);
    g_prev_ghosts_left = mv.ghosts_left;

    const uint32_t rising = mv.sfx_flags & ~g_prev_maus_sfx;
    g_prev_maus_sfx = mv.sfx_flags;

    if (rising & MAUS_SFX_VICTORY)
        audio_play_sfx_unlocked(&audio, &g_maus_audio.victory, 0.80f * sfx_vol);
    if (rising & MAUS_SFX_JAR_SHAKE)
        audio_play_sfx_unlocked(&audio, &g_maus_audio.jar_shake, 0.75f * sfx_vol);
    if (rising & MAUS_SFX_LID_POP)
        audio_play_sfx_unlocked(&audio, &g_maus_audio.jar_burst, 0.78f * sfx_vol);
    if (rising & MAUS_SFX_JAR_TRAVEL)
        audio_play_sfx_unlocked(&audio, &g_maus_audio.jar_travel, 0.75f * sfx_vol);
    if (rising & MAUS_SFX_QUEEN_APPEAR)
        audio_play_sfx_unlocked(&audio, &g_maus_audio.queen_appear, 0.80f * sfx_vol);
    if (rising & MAUS_SFX_POWER_UP)
        audio_play_sfx_unlocked(&audio, &g_maus_audio.power_up, 0.85f * sfx_vol);
    if (rising & MAUS_SFX_JAR_BURST)
        audio_play_sfx_unlocked(&audio, &g_maus_audio.jar_burst, 0.82f * sfx_vol);

    if (mv.won && !g_maus_win_bgm_started && mv.chalice_state >= CHALICE_STATE_DIALOGUE)
    {
        g_maus_win_bgm_started = true;
        music_open_stream(&audio, "assets/audio/bgm_mausoleum_win.wav", 0.42f);
    }
}

void draw_mausoleum_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    ensure_maus_assets(r);
    // scene_level_mausoleum.unity: LevelCamera zoom=0.9, seguimiento horizontal suave
    g_cam_zoom = 0.9f;
    g_cam_x = std::max(-140.0f, std::min(140.0f, state.x * 0.25f)) + state.shake_x;
    g_cam_y = state.shake_y;

    SDL_SetRenderDrawColor(r, 20, 14, 30, 255);
    SDL_RenderClear(r);

    // Fondo oficial Mausoleum World 1 (Background_WORLD1 en (9, -6))
    if (g_maus_atlas[MAUS_FRAMES[MAUS_MAUSOLEUM_BG_W1].page].tex)
        draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_MAUSOLEUM_BG_W1],
                          to_screen_fx(9.0f), to_screen_fy(-6.0f), false, false);

    MausoleumView mv;
    if (mausoleum_view(&state, &mv))
    {
        const float ux = to_screen_fx(mv.urn_x);
        const float uy = to_screen_fy(mv.urn_y);

        // Cartel HelpSign en (5.7, 122.2)
        if (mv.help_sign_out)
        {
            const int hf = ((int)(state.world_time * 16.0f)) % 6;
            draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_CHALICE_HELP_0001 + hf],
                              to_screen_fx(5.7f), to_screen_fy(122.2f), false, false);
        }

        // Urna central: VIBRATE* y SHAKE ya traen tapa incluida (evita doble tapa y omite SHAKE0022 2x3)
        const bool hit_flash = (mv.urn_state == 2);
        const bool static_urn = (!mv.won && mv.urn_shake_kind == 0) || (mv.won && mv.chalice_state != CHALICE_STATE_SPARKLE);
        if (g_maus_atlas[MAUS_FRAMES[MAUS_MAUSOLEUM_MG_W1_URN].page].tex)
        {
            draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_MAUSOLEUM_MG_W1_URN_BACK], ux, uy, false, hit_flash);
            if (!mv.won && mv.urn_shake_kind == 1)
            {
                const int sf = ((int)(state.world_time * 24.0f)) % 12;
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0001 + sf],
                                  ux, uy, false, hit_flash);
            }
            else if (!mv.won && mv.urn_shake_kind == 2)
            {
                const int bf = ((int)(state.world_time * 24.0f)) % 23;
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0001 + bf],
                                  ux, uy, false, hit_flash);
            }
            else if (mv.won && mv.chalice_state == CHALICE_STATE_SPARKLE)
            {
                const int kf = ((int)(mv.chalice_t * 24.0f)) % 21;
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0001 + kf],
                                  ux, uy, false, false);
                const int sp = ((int)(mv.chalice_t * 18.0f)) % 17;
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_CHALICE_URN_SPARKLES_0001 + sp],
                                  ux, uy - 25.0f * g_cam_zoom, false, false);
            }
            else
            {
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_MAUSOLEUM_MG_W1_URN], ux, uy, false, hit_flash);
            }

            // Tapa en (5.4, 48.4) solo en estado estatico o saltando durante LID_POP
            if (static_urn && !mv.won)
            {
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_MAUSOLEUM_MG_W1_URN_LID],
                                  to_screen_fx(5.4f), to_screen_fy(48.4f), false, hit_flash);
            }
            else if (mv.won && mv.chalice_state == CHALICE_STATE_LID_POP)
            {
                const float pop_y = mv.chalice_t * 220.0f;
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_MAUSOLEUM_MG_W1_URN_LID],
                                  to_screen_fx(5.4f), to_screen_fy(48.4f + pop_y), false, false);
            }
        }

        // Fantasmas rosas oficiales con sprite correcto por tipo
        for (int i = 0; i < mv.ghost_count; ++i)
        {
            const MausoleumGhostView &gh = mv.ghosts[i];
            if (!gh.active)
                continue;
            int cnt = 20;
            const int base = ghost_base_id(gh.kind, cnt);
            const int fid = base + (((int)(gh.anim_t * 24.0f)) % cnt);
            const float gx = to_screen_fx(gh.x);
            const float gy_scr = to_screen_fy(gh.y);
            draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[fid], gx, gy_scr, gh.x > mv.urn_x, false);
        }

        // Cuphead + VFX
        draw_player_shadow(r, state, assets.cuphead);
        draw_vfx(r, state, assets, true);
        draw_player(r, state, assets.cuphead);
        draw_vfx(r, state, assets, false);

        // Legendary Chalice durante secuencia post-victoria
        if (mv.won)
        {
            const float cx = to_screen_fx(mv.chalice_x);
            const float cy = to_screen_fy(mv.chalice_y);
            if (mv.chalice_state == CHALICE_STATE_ARC)
            {
                const int af = std::min(9, (int)(mv.chalice_t * 20.0f) % 10);
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_CHALICE_APPEAR_0001 + af], cx, cy, false, false);
            }
            else if (mv.chalice_state == CHALICE_STATE_DIALOGUE)
            {
                const int tf = ((int)(state.world_time * 24.0f)) % 40;
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_LEGENDARY_GHOST_TALK_0001 + tf], cx, cy, false, false);
            }
            else if (mv.chalice_state == CHALICE_STATE_MAGIC_BURST)
            {
                const int mf = std::min(51, (int)(mv.chalice_t * 36.0f));
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_LEGENDARY_GHOST_MAGIC_0002 + mf], cx, cy, false, false);
                const int sf = ((int)(mv.chalice_t * 24.0f)) % 14;
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_CHALICE_SPARK_0001 + sf],
                                  cx - 60.0f * g_cam_zoom, cy - 20.0f * g_cam_zoom, false, false);
            }
            else if (mv.chalice_state >= CHALICE_STATE_DONE)
            {
                const int idf = ((int)(state.world_time * 24.0f)) % 24;
                draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_LEGENDARY_GHOST_IDLE_0001 + idf], cx, cy, false, false);
            }
        }

        // Foreground columnas Mausoleum W1 en su coordenada exacta (2.1, 7.3)
        if (g_maus_atlas[MAUS_FRAMES[MAUS_MAUSOLEUM_FG_W1].page].tex)
            draw_sprite_frame(r, g_maus_atlas, MAUS_FRAMES[MAUS_MAUSOLEUM_FG_W1],
                              to_screen_fx(2.1f), to_screen_fy(7.3f), false, false);

        // Dialogo multi-pagina verbatim (sin marco HUD/wave artificial)
        const float saved_zoom = g_cam_zoom;
        g_cam_zoom = 1.0f;
        if (mv.won && mv.chalice_state == CHALICE_STATE_DIALOGUE)
        {
            if (mv.no_chalice)
            {
                draw_dialogue_box(r, CHALICE_R1_SECOND[0], 0, 1);
            }
            else
            {
                const int page = std::min(5, (int)mv.chalice_page);
                draw_dialogue_box(r, CHALICE_R1_FIRST[page], page, 6);
            }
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
