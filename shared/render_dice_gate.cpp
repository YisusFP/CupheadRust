#include "render.h"
#include "render_anim.h"
#include "dice_gate_atlas.h"
#include "isle1_dialogue.h"
#include "isle2_dialogue.h"
#include "bitmap_font.h"
#include "lang.h"
#include "ffi_core.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace
{
BitmapFontBank g_dice_fonts;
bool g_dice_fonts_loaded = false;
Sprite g_dice_atlas[DICE_SPR_ATLAS_PAGES] = {};
bool g_dice_atlas_tried = false;
Sprite g_dice_w2 = {}; // lo que se ve por la ventana al pasar de la isla 2 a la 3
bool g_dice_w2_tried = false;

struct DiceAudioBank
{
    bool loaded;
    SoundClip exit_sfx;
    SoundClip talk_sfx;
    SoundClip laugh_sfx;
};
DiceAudioBank g_dice_audio = {};
uint8_t g_prev_exiting = 0;
uint8_t g_prev_dlg_open = 0;
uint8_t g_prev_dlg_page = 255;

void ensure_dice_assets(SDL_Renderer *r)
{
    if (!g_dice_fonts_loaded)
    {
        g_dice_fonts_loaded = true;
        bmf_load(r, g_dice_fonts, BMF_MEMPHIS_MEDIUM);
        bmf_load(r, g_dice_fonts, BMF_VOGUE_EXTRABOLD);
    }
    if (!g_dice_atlas_tried)
    {
        g_dice_atlas_tried = true;
        char path[64];
        for (int i = 0; i < DICE_SPR_ATLAS_PAGES; ++i)
        {
            std::snprintf(path, sizeof(path), "assets/dice_gate_atlas_%d.png", i);
            g_dice_atlas[i] = load_sprite(r, path);
        }
    }
}

void ensure_dice_audio()
{
    if (g_dice_audio.loaded)
        return;
    g_dice_audio.loaded = true;
    g_dice_audio.exit_sfx = load_wav("assets/audio/sfx_dice_exit.wav");
    g_dice_audio.talk_sfx = load_wav("assets/audio/sfx_dice_talk_01.wav");
    g_dice_audio.laugh_sfx = load_wav("assets/audio/sfx_dice_laugh_01.wav");
}

void draw_dice_dialogue(SDL_Renderer *r, uint8_t variant, uint8_t page)
{
    const char *const *lines = KINGDICE_W1_FIRST;
    int total = 6;
    if (variant == DICE_DLG_RETURN)
    {
        lines = KINGDICE_W1_RETURN;
        total = 4;
    }
    else if (variant == DICE_DLG_COMPLETE)
    {
        lines = KINGDICE_W1_DONE;
        total = 4;
    }
    else if (variant == DICE_DLG_W2_INCOMPLETE || variant == DICE_DLG_W2_COMPLETE)
    {
        lines = variant == DICE_DLG_W2_COMPLETE ? KINGDICE_W2_DONE : KINGDICE_W2_FIRST;
        total = 4;
    }
    const int p = std::min(total - 1, std::max(0, (int)page));

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    // Burbuja crema vintage estilo Cuphead SpeechBubble
    SDL_SetRenderDrawColor(r, 42, 30, 24, 185);
    SDL_FRect shadow = {196.0f, 514.0f, 900.0f, 152.0f};
    SDL_RenderFillRectF(r, &shadow);
    SDL_SetRenderDrawColor(r, 242, 229, 200, 248);
    SDL_FRect box = {190.0f, 508.0f, 900.0f, 152.0f};
    SDL_RenderFillRectF(r, &box);
    SDL_SetRenderDrawColor(r, 64, 46, 34, 255);
    SDL_RenderDrawRectF(r, &box);
    SDL_FRect inner = {196.0f, 514.0f, 888.0f, 140.0f};
    SDL_RenderDrawRectF(r, &inner);

    bmf_draw_text(r, g_dice_fonts, BMF_VOGUE_EXTRABOLD, tr("KING DICE"),
                  220.0f, 536.0f, 22.0f, SDL_Color{156, 48, 34, 255}, false);
    bmf_draw_text_wrapped(r, g_dice_fonts, BMF_MEMPHIS_MEDIUM, tr(lines[p]),
                          640.0f, 588.0f, 23.0f, 820.0f, SDL_Color{36, 30, 26, 255}, true, 1.08f);

    char hint[48];
    std::snprintf(hint, sizeof(hint), "Z (%d/%d)", p + 1, total);
    bmf_draw_text_right(r, g_dice_fonts, BMF_VOGUE_EXTRABOLD, hint,
                        1068.0f, 638.0f, 18.0f, SDL_Color{110, 82, 60, 240});
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

void draw_floating_prompt(SDL_Renderer *r, float sx, float sy, const char *msg)
{
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    msg = tr(msg);
    const float w = std::max(220.0f, bmf_measure_line(BMF_VOGUE_EXTRABOLD, msg, msg + std::strlen(msg),
                                                      18.0f / (float)BMF_DEFS[BMF_VOGUE_EXTRABOLD].size) + 28.0f);
    const float h = 36.0f;
    const float x = std::max(24.0f, std::min(1280.0f - w - 24.0f, sx - w * 0.5f));
    const float y = std::max(24.0f, sy - h);
    SDL_SetRenderDrawColor(r, 30, 30, 34, 235);
    SDL_FRect pill = {x, y, w, h};
    SDL_RenderFillRectF(r, &pill);
    SDL_SetRenderDrawColor(r, 240, 232, 210, 245);
    SDL_RenderDrawRectF(r, &pill);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    bmf_draw_text(r, g_dice_fonts, BMF_VOGUE_EXTRABOLD, msg, x + w * 0.5f, y + h * 0.5f, 18.0f,
                  SDL_Color{255, 246, 220, 255}, true);
}
} // namespace

void dice_gate_tick_audio(AudioEngine &audio, const GameState &state, float sfx_vol)
{
    DiceGateView dv;
    if (!dice_gate_view(&state, &dv))
        return;
    ensure_dice_audio();

    if (state.world_time < 0.08f)
    {
        g_prev_exiting = dv.king_dice_exiting;
        g_prev_dlg_open = 0;
        g_prev_dlg_page = 255;
    }

    if (dv.dlg_open && (!g_prev_dlg_open || dv.dlg_page != g_prev_dlg_page))
    {
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        audio_play_sfx_unlocked(&audio, &g_dice_audio.talk_sfx, 0.72f * sfx_vol);
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }
    g_prev_dlg_open = dv.dlg_open;
    g_prev_dlg_page = dv.dlg_page;

    if (dv.king_dice_exiting && !g_prev_exiting)
    {
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        audio_play_sfx_unlocked(&audio, &g_dice_audio.exit_sfx, 0.85f * sfx_vol);
        audio_play_sfx_unlocked(&audio, &g_dice_audio.laugh_sfx, 0.75f * sfx_vol);
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }
    g_prev_exiting = dv.king_dice_exiting;
}

void draw_dice_gate_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    ensure_dice_assets(r);
    // scene_level_dice_gate.unity: LevelCamera zoom=0.96, paneo horizontal suave
    g_cam_zoom = 0.96f;
    g_cam_x = std::max(-150.0f, std::min(150.0f, state.x * 0.28f));
    g_cam_y = 0.0f;

    SDL_SetRenderDrawColor(r, 18, 12, 24, 255);
    SDL_RenderClear(r);

    DiceGateView dv = {};
    const bool has_view = dice_gate_view(&state, &dv) != 0;
    const float org_x = to_screen_fx(0.0f);
    const float org_y = to_screen_fy(0.0f);

    // 1. Fondo exterior de la isla + ambas capas de nubes sin costura
    if (g_dice_atlas[0].tex)
    {
        if (dv.world == 2)
        {
            if (!g_dice_w2_tried)
            {
                g_dice_w2_tried = true;
                g_dice_w2 = load_sprite(r, "assets/dice_gate_w2.png");
            }
            if (g_dice_w2.tex)
                draw_sprite_frame(r, &g_dice_w2, DICE_W2_BG, org_x, org_y, false, false);
        }
        else
            draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_DIE_HOUSE_WORLD1_BG], org_x, org_y, false, false);
        const float scroll_b = std::fmod(state.world_time * 9.0f, 1293.0f);
        draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_DIE_HOUSE_CLOUDS_B],
                          org_x - scroll_b * g_cam_zoom, org_y, false, false);
        draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_DIE_HOUSE_CLOUDS_B],
                          org_x + 1293.0f * g_cam_zoom - scroll_b * g_cam_zoom, org_y, false, false);
        const float scroll_a = std::fmod(state.world_time * 16.0f, 1280.0f);
        draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_DIE_HOUSE_CLOUDS_A],
                          org_x - scroll_a * g_cam_zoom, org_y, false, false);
        draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_DIE_HOUSE_CLOUDS_A],
                          org_x + 1280.0f * g_cam_zoom - scroll_a * g_cam_zoom, org_y, false, false);
        draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_DIE_HOUSE_BG], org_x, org_y, false, false);
    }

    // 2. Pizarron de deudores de la isla (tachados conforme se cobran contratos 0..4)
    if (has_view && g_dice_atlas[0].tex)
    {
        for (int i = 0; i < 5; ++i)
        {
            if ((dv.contracts_mask & (1u << i)) != 0)
            {
                draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_DIE_HOUSE_CROSSED_OUT_0001 + i],
                                  to_screen_fx(150.55f), to_screen_fy(-45.74f), false, false);
            }
        }
    }

    // 3. King Dice (idle / talk con boca en (306.0, -56.7) / disappear)
    if (has_view && !dv.king_dice_gone && g_dice_atlas[0].tex)
    {
        const float kx = to_screen_fx(303.9f);
        const float ky = to_screen_fy(-54.8f);
        if (dv.king_dice_exiting)
        {
            const int df = std::min(30, std::max(0, (int)(dv.king_dice_exit_t * 24.0f)));
            draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0001 + df],
                              kx, ky, false, false);
        }
        else if (dv.dlg_open)
        {
            const int tf = ((int)(state.world_time * 18.0f)) % 3;
            const int mf = ((int)(state.world_time * 24.0f)) % 21;
            draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_KINGDICE_HOUSE_TALK_0001 + tf],
                              kx, ky, false, false);
            draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0001 + mf],
                              to_screen_fx(306.0f), to_screen_fy(-56.7f), false, false);
        }
        else
        {
            const int kf = ping_pong_frame((int)(state.world_time * 18.0f), 9);
            draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_KINGDICE_HOUSE_IDLE_0001 + kf],
                              kx, ky, false, false);
        }
    }

    // 4. Jugador dentro de la Die House
    draw_player_shadow(r, state, assets.cuphead);
    draw_player(r, state, assets.cuphead);

    // 5. Foreground y vineta
    if (g_dice_atlas[0].tex)
    {
        draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_DIE_HOUSE_FG], org_x, org_y, false, false);
        draw_sprite_frame(r, g_dice_atlas, DICE_SPR_FRAMES[DICE_SPR_DIE_HOUSE_VIGNETTE], org_x, org_y, false, false);
    }

    // 6. Burbuja flotante sobre el jugador o dialogo crema de King Dice
    const float saved_zoom = g_cam_zoom;
    g_cam_zoom = 1.0f;
    if (has_view)
    {
        if (dv.dlg_open)
        {
            draw_dice_dialogue(r, dv.dlg_variant, dv.dlg_page);
        }
        else if (dv.prompt != DICE_PROMPT_NONE)
        {
            const float px = (state.x - g_cam_x) * saved_zoom + 640.0f;
            const float py = 360.0f - (state.y + 150.0f) * saved_zoom;
            const char *msg = (dv.prompt == DICE_PROMPT_PREV) ? (dv.world == 2 ? "Z: INKWELL ISLE II" : "Z: INKWELL ISLE I")
                            : (dv.prompt == DICE_PROMPT_NEXT) ? (dv.world == 2 ? "Z: INKWELL ISLE III" : "Z: INKWELL ISLE II")
                                                              : "Z: TALK TO KING DICE";
            draw_floating_prompt(r, px, py, msg);
        }
    }
    g_cam_zoom = saved_zoom;
}
