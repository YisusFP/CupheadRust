#include "title_menu.h"
#include "render.h"
#include "render_anim.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace
{
const float MDHR_PRE_WAIT = 1.0f;
const float MDHR_FADE_IN = 1.0f;
const float MDHR_ANIM_END = 1.0f + 1.0f + 100.0f / 24.0f; // 6.166667s
const float PSEL_ZOOM_DUR = 0.125f;

static float player_select_visibility(const MenuState &ms)
{
    const float progress = std::min(1.0f, std::max(0.0f, ms.pselect_timer / PSEL_ZOOM_DUR));
    if (ms.pselect_phase == PSEL_ZOOM_IN)
        return progress;
    if (ms.pselect_phase == PSEL_ZOOM_OUT)
        return 1.0f - progress;
    return 1.0f;
}

// anim_level_ui_playerselect_cuphead_zoom.anim: (0->0, 1/3->0.85, 2/3->0.95, 1->1.0)
static float player_select_alpha(const MenuState &ms)
{
    const float u = player_select_visibility(ms);
    if (u <= 0.0f) return 0.0f;
    if (u >= 1.0f) return 1.0f;
    if (u < 1.0f / 3.0f)
        return 0.85f * (u * 3.0f);
    if (u < 2.0f / 3.0f)
        return 0.85f + 0.10f * ((u - 1.0f / 3.0f) * 3.0f);
    return 0.95f + 0.05f * ((u - 2.0f / 3.0f) * 3.0f);
}

static float hash_grad1d(int ix)
{
    uint32_t h = (uint32_t)ix * 374761393u + 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= (h >> 16);
    return (float)(int)(h & 255u) / 127.5f - 1.0f;
}

static float perlin1d(float x)
{
    int i0 = (int)std::floor(x);
    float f = x - (float)i0;
    float u = f * f * f * (f * (f * 6.0f - 15.0f) + 10.0f);
    float g0 = hash_grad1d(i0) * f;
    float g1 = hash_grad1d(i0 + 1) * (f - 1.0f);
    return g0 + (g1 - g0) * u;
}

static void compute_smooth_shake(float t, float amount, float period, int octaves, float &out_x, float &out_y)
{
    float x = 0.0f;
    float y = 0.0f;
    for (int i = 0; i < octaves; i++)
    {
        float scale = std::pow(2.0f, (float)i);
        x += perlin1d((t + 1000.0f) * scale / period) * (amount / scale);
        y += perlin1d((t + 2000.0f) * scale / period) * (amount / scale);
    }
    out_x = x;
    out_y = y;
}

static void draw_menu_film_grain(SDL_Renderer *r, SDL_Texture *grain_tex, float world_time)
{
    // El grano ahora lo dibuja film_grain.cpp una sola vez por cuadro, despues de la aberracion cromatica.
    (void)r; (void)grain_tex;
    return;
    if (!grain_tex)
        return;
    int step = (int)(world_time / 0.025f);
    if (step < 0)
        step = 0;
    const int CYCLE = 7 * 24 + 32;
    int cycle_idx = step / CYCLE;
    int in_cycle = step % CYCLE;
    int loop_idx, frame;
    if (in_cycle < 7 * 24)
    {
        loop_idx = cycle_idx * 8 + (in_cycle / 24);
        frame = in_cycle % 24;
    }
    else
    {
        loop_idx = cycle_idx * 8 + 7;
        frame = in_cycle - 7 * 24;
    }
    uint32_t h = (uint32_t)loop_idx * 2654435761u;
    int flip_bits = 0;
    if (h & 1u) flip_bits |= SDL_FLIP_HORIZONTAL;
    if (h & 2u) flip_bits |= SDL_FLIP_VERTICAL;
    SDL_Rect src = {(frame % 4) * 512, (frame / 4) * 256, 512, 256};
    SDL_FRect dst = {0.0f, 0.0f, 1280.0f, 720.0f};
    SDL_RenderCopyExF(r, grain_tex, &src, &dst, 0.0, nullptr, (SDL_RendererFlip)flip_bits);
}

static void free_mdhr_cache(TitleMenuAssets &a)
{
    for (int i = 0; i < 2; i++)
    {
        free_sprite(a.mdhr_cache[i]);
        a.mdhr_cached_page[i] = -1;
    }
    a.mdhr_lru_next = 0;
}

static SDL_Texture *get_mdhr_page(SDL_Renderer *r, TitleMenuAssets &a, int page)
{
    for (int i = 0; i < 2; i++)
    {
        if (a.mdhr_cached_page[i] == page && a.mdhr_cache[i].tex)
            return a.mdhr_cache[i].tex;
    }
    int slot = a.mdhr_lru_next & 1;
    a.mdhr_lru_next ^= 1;
    free_sprite(a.mdhr_cache[slot]);
    char path[96];
    std::snprintf(path, sizeof(path), "assets/title_menu/mdhr_splash_atlas_%d.png", page);
    a.mdhr_cache[slot] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    a.mdhr_cached_page[slot] = page;
    return a.mdhr_cache[slot].tex;
}

static void ensure_iris_loaded(SDL_Renderer *r, TitleMenuAssets &a)
{
    if (a.iris_loaded)
        return;
    char path[64];
    for (int i = 0; i < UI_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/ui_atlas_%d.png", i);
        a.iris_pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    a.iris_loaded = true;
}

static void ensure_vignette_loaded(SDL_Renderer *r, TitleMenuAssets &a)
{
    if (a.vignette_tex)
        return;
    const int VW = 320;
    const int VH = 180;
    a.vignette_tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, VW, VH);
    if (!a.vignette_tex)
        return;
    uint32_t *buf = (uint32_t *)std::malloc((size_t)(VW * VH) * sizeof(uint32_t));
    if (!buf)
        return;
    for (int y = 0; y < VH; y++)
    {
        float ny = ((float)y + 0.5f) / (float)VH * 2.0f - 1.0f;
        for (int x = 0; x < VW; x++)
        {
            float nx = ((float)x + 0.5f) / (float)VW * 2.0f - 1.0f;
            float r2 = nx * nx * 0.92f + ny * ny * 1.08f;
            float d = std::sqrt(r2);
            float v = 1.0f - std::max(0.0f, (d - 0.52f) / 0.85f) * 0.44f;
            if (v < 0.52f) v = 0.52f;
            if (v > 1.0f) v = 1.0f;
            uint8_t c = (uint8_t)(v * 255.0f + 0.5f);
            buf[y * VW + x] = 0xFF000000u | ((uint32_t)c << 16) | ((uint32_t)c << 8) | (uint32_t)c;
        }
    }
    SDL_UpdateTexture(a.vignette_tex, nullptr, buf, VW * 4);
    SDL_SetTextureBlendMode(a.vignette_tex, SDL_BLENDMODE_MOD);
    std::free(buf);
}

static void draw_slot_spr(SDL_Renderer *r, const Sprite &page, int spr_idx, float cx, float cy,
                          float scale = 1.0f, Uint8 alpha = 255)
{
    if (!page.tex)
        return;
    const SpriteFrame &f = SLOT_SPRITES[spr_idx];
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {cx + (float)f.ox * scale, cy + (float)f.oy * scale, (float)f.w * scale, (float)f.h * scale};
    if (alpha != 255)
        SDL_SetTextureAlphaMod(page.tex, alpha);
    SDL_RenderCopyF(r, page.tex, &src, &dst);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(page.tex, 255);
}

static void draw_ui_spr(SDL_Renderer *r, const Sprite &sheet, int ui_idx, float cx, float cy,
                        Uint8 alpha = 255, float scale = 1.0f)
{
    if (!sheet.tex)
        return;
    const SpriteFrame &f = MENU_UI_SPRITES[ui_idx];
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {cx + (float)f.ox * scale, cy + (float)f.oy * scale, (float)f.w * scale, (float)f.h * scale};
    if (alpha != 255)
        SDL_SetTextureAlphaMod(sheet.tex, alpha);
    SDL_RenderCopyF(r, sheet.tex, &src, &dst);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(sheet.tex, 255);
}

static void draw_slot_pct_line(SDL_Renderer *r, const Sprite &sheet, int prefix_idx, uint8_t pct,
                               bool add_qmark, float cx, float cy, float scale, Uint8 cr, Uint8 cg, Uint8 cb)
{
    if (!sheet.tex)
        return;
    char buf[16];
    if (add_qmark)
        std::snprintf(buf, sizeof(buf), "%u%%?", (unsigned)pct);
    else
        std::snprintf(buf, sizeof(buf), "%u%%", (unsigned)pct);

    // Con digitos tight=True (1px de borde por lado), avance = w - 1 da espaciado natural sin huecos ("27%")
    const float space_after_dash = 6.0f * scale;
    float digs_w = 0.0f;
    for (const char *p = buf; *p; p++)
    {
        int d = (*p >= '0' && *p <= '9') ? (*p - '0') : (*p == '%') ? 10 : 11;
        digs_w += (float)std::max(4, MENU_UI_SPRITES[UI_DIG_0 + d].w - 1) * scale;
    }

    const float pref_w = (float)MENU_UI_SPRITES[prefix_idx].w * scale;
    const float total_w = pref_w + space_after_dash + digs_w;
    draw_ui_spr(r, sheet, prefix_idx, cx - (space_after_dash + digs_w) * 0.5f, cy, 255, scale);

    float pen_x = cx - total_w * 0.5f + pref_w + space_after_dash;
    SDL_SetTextureColorMod(sheet.tex, cr, cg, cb);
    for (const char *p = buf; *p; p++)
    {
        int d = (*p >= '0' && *p <= '9') ? (*p - '0') : (*p == '%') ? 10 : 11;
        const SpriteFrame &df = MENU_UI_SPRITES[UI_DIG_0 + d];
        SDL_Rect src = {df.x, df.y, df.w, df.h};
        SDL_FRect dst = {pen_x, cy + (float)df.oy * scale, (float)df.w * scale, (float)df.h * scale};
        SDL_RenderCopyF(r, sheet.tex, &src, &dst);
        pen_x += (float)std::max(4, df.w - 1) * scale;
    }
    SDL_SetTextureColorMod(sheet.tex, 255, 255, 255);
}

static inline int pick_bi(int en_sel_id, uint8_t lang, bool selected)
{
    return en_sel_id + (selected ? 0 : 2) + (lang ? 1 : 0);
}

static void fill_overlay(SDL_Renderer *r, Uint8 cr, Uint8 cg, Uint8 cb, Uint8 ca)
{
    if (ca == 0)
        return;
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, cr, cg, cb, ca);
    SDL_Rect full = {0, 0, 1280, 720};
    SDL_RenderFillRect(r, &full);
}

static void draw_bottom_prompts(SDL_Renderer *r, const Sprite &sheet, uint8_t L, bool show_back, bool show_delete)
{
    // Alinear dinamicamente de derecha a izquierda por ancho real con 26px de aire para que EN y ES nunca choquen
    int ids[3];
    int n = 0;
    ids[n++] = L ? UI_PROMPT_CONFIRM_ES : UI_PROMPT_CONFIRM_EN;
    if (show_back)
        ids[n++] = L ? UI_PROMPT_BACK_ES : UI_PROMPT_BACK_EN;
    if (show_delete)
        ids[n++] = L ? UI_PROMPT_DELETE_ES : UI_PROMPT_DELETE_EN;

    const float gap = 35.0f; // scene_slot_select.unity Prompts m_Spacing = 35
    float right_x = 1244.0f;
    const float y = 688.0f;
    for (int k = n - 1; k >= 0; k--)
    {
        const float w = (float)MENU_UI_SPRITES[ids[k]].w;
        const float cx = std::round(right_x - w * 0.5f);
        draw_ui_spr(r, sheet, ids[k], cx, y);
        right_x -= w + gap;
    }
}

static void draw_title_stage_bg(SDL_Renderer *r, const MenuState &ms, const TitleMenuAssets &a)
{
    SDL_SetRenderDrawColor(r, 60, 10, 10, 255);
    SDL_RenderClear(r);

    const SpriteFrame &bg = TITLE_SPRITES[TITLE_SPR_BG];
    if (a.title_pages[bg.page].tex)
    {
        SDL_Rect src = {bg.x, bg.y, bg.w, bg.h};
        SDL_FRect dst = {0.0f, 0.0f, 1280.0f, 720.0f};
        SDL_RenderCopyF(r, a.title_pages[bg.page].tex, &src, &dst);
    }

    int step = (int)(ms.world_time * 24.0f) % TITLE_ANIM_COUNT;
    const SpriteFrame &cf = TITLE_SPRITES[TITLE_IDLE_SEQ[step]];
    if (a.title_pages[cf.page].tex)
    {
        SDL_Rect src = {cf.x, cf.y, cf.w, cf.h};
        SDL_FRect dst = {640.0f + (float)cf.ox, 398.0f + (float)cf.oy, (float)cf.w, (float)cf.h};
        SDL_RenderCopyF(r, a.title_pages[cf.page].tex, &src, &dst);
    }

    const SpriteFrame &ch = TITLE_SPRITES[TITLE_SPR_CHIPS];
    if (a.title_pages[ch.page].tex)
    {
        SDL_Rect src = {ch.x, ch.y, ch.w, ch.h};
        SDL_FRect dst = {640.0f + (float)ch.ox, 360.0f + (float)ch.oy, (float)ch.w, (float)ch.h};
        SDL_RenderCopyF(r, a.title_pages[ch.page].tex, &src, &dst);
    }
}

static void draw_options_card_bg(SDL_Renderer *r, const MenuState &ms, const TitleMenuAssets &a)
{
    if (ms.screen == MENU_SCREEN_OPTIONS || ms.screen == MENU_SCREEN_OPT_LANGUAGE)
        draw_ui_spr(r, a.ui_official, UI_PAUSE_CARD, 640.0f, 360.0f, 255, 1.0f);
    else if (ms.screen == MENU_SCREEN_OPT_VISUAL || ms.screen == MENU_SCREEN_OPT_AUDIO || ms.screen == MENU_SCREEN_OPT_CONTROLS)
        draw_ui_spr(r, a.ui_official, UI_OPTIONS_CARD, 640.0f, 360.0f, 255, 1.0f);
}

static void draw_options_labels(SDL_Renderer *r, const MenuState &ms, const TitleMenuAssets &a)
{
    uint8_t L = (ms.language != 0) ? 1 : 0;

    if (ms.screen == MENU_SCREEN_OPTIONS)
    {
        // Options.prefab: Pause card 514x299 escala 1.0, filas centradas arriba de "© 1930, MDHR, INC., Pause" (~y=476)
        static const int CATS[5] = {
            UI_OPT_CAT_AUDIO_EN_SEL,
            UI_OPT_CAT_VISUAL_EN_SEL,
            UI_OPT_CAT_CONTROLS_EN_SEL,
            UI_OPT_CAT_LANGUAGE_EN_SEL,
            UI_OPT_BACK_EN_SEL
        };
        for (int i = 0; i < 5; i++)
        {
            float y = (i == 4) ? 416.0f : (248.0f + (float)i * 40.0f);
            draw_ui_spr(r, a.ui_official, pick_bi(CATS[i], L, ms.opt_cursor == (uint8_t)i), 640.0f, y);
        }
    }
    else if (ms.screen == MENU_SCREEN_OPT_AUDIO)
    {
        static const int LBLS[3] = {UI_OPT_MASTER_EN_SEL, UI_OPT_SFX_EN_SEL, UI_OPT_MUSIC_EN_SEL};
        const uint8_t vols[3] = {ms.master_vol, ms.sfx_vol, ms.music_vol};
        for (int i = 0; i < 3; i++)
        {
            bool sel = (ms.sub_cursor == (uint8_t)i);
            float y = 212.0f + (float)i * 58.0f;
            int v = (vols[i] <= 10) ? (int)vols[i] : 10;
            draw_ui_spr(r, a.ui_official, pick_bi(LBLS[i], L, false), 510.0f, y);
            draw_ui_spr(r, a.ui_official, UI_SLIDER_0_SEL + v * 2 + (sel ? 0 : 1), 768.0f, y);
        }
        bool s3 = (ms.sub_cursor == 3);
        draw_ui_spr(r, a.ui_official, pick_bi(UI_OPT_VINTAGE_EN_SEL, L, false), 510.0f, 386.0f);
        draw_ui_spr(r, a.ui_official, pick_bi(ms.vintage_mode ? UI_VAL_ON_EN_SEL : UI_VAL_OFF_EN_SEL, L, s3), 768.0f, 386.0f);
        draw_ui_spr(r, a.ui_official, pick_bi(UI_OPT_BACK_EN_SEL, L, ms.sub_cursor == 4), 640.0f, 512.0f);
    }
    else if (ms.screen == MENU_SCREEN_OPT_VISUAL)
    {
        static const int VIS_LBLS[7] = {
            UI_OPT_RESOLUTION_EN_SEL, UI_OPT_DISPLAY_EN_SEL, UI_OPT_VSYNC_EN_SEL,
            UI_OPT_OVERSCAN_EN_SEL, UI_OPT_BRIGHTNESS_EN_SEL, UI_OPT_COLORBLEED_EN_SEL,
            UI_OPT_FILTER_EN_SEL
        };
        static const int RES_VALS[3] = {UI_VAL_RES_720_EN_SEL, UI_VAL_RES_900_EN_SEL, UI_VAL_RES_1080_EN_SEL};
        static const int FILTS[3]    = {UI_VAL_F_NONE_EN_SEL, UI_VAL_F_2STRIP_EN_SEL, UI_VAL_F_BW_EN_SEL};
        for (int i = 0; i < 7; i++)
        {
            bool sel = (ms.sub_cursor == (uint8_t)i);
            float y = 180.0f + (float)i * 44.0f;
            draw_ui_spr(r, a.ui_official, pick_bi(VIS_LBLS[i], L, false), 502.0f, y);
            if (i == 0)
                draw_ui_spr(r, a.ui_official, pick_bi(RES_VALS[ms.resolution % 3], L, sel), 768.0f, y);
            else if (i == 1)
                draw_ui_spr(r, a.ui_official, pick_bi(ms.fullscreen ? UI_VAL_FULLSCREEN_EN_SEL : UI_VAL_WINDOWED_EN_SEL, L, sel), 768.0f, y);
            else if (i == 2)
                draw_ui_spr(r, a.ui_official, pick_bi(ms.vsync ? UI_VAL_ON_EN_SEL : UI_VAL_OFF_EN_SEL, L, sel), 768.0f, y);
            else if (i == 3 || i == 4 || i == 5)
            {
                uint8_t raw = (i == 3) ? ms.overscan : (i == 4) ? ms.brightness : ms.color_bleed;
                int v = (raw <= 10) ? (int)raw : 10;
                draw_ui_spr(r, a.ui_official, UI_SLIDER_0_SEL + v * 2 + (sel ? 0 : 1), 768.0f, y);
            }
            else
                draw_ui_spr(r, a.ui_official, pick_bi(FILTS[ms.filter % 3], L, sel), 768.0f, y);
        }
        draw_ui_spr(r, a.ui_official, pick_bi(UI_OPT_BACK_EN_SEL, L, ms.sub_cursor == 7), 640.0f, 522.0f);
    }
    else if (ms.screen == MENU_SCREEN_OPT_CONTROLS)
    {
        draw_ui_spr(r, a.ui_official, L ? UI_CONTROLS_SHEET_ES : UI_CONTROLS_SHEET_EN, 640.0f, 336.0f);
        draw_ui_spr(r, a.ui_official, pick_bi(UI_OPT_BACK_EN_SEL, L, true), 640.0f, 544.0f);
    }
    else if (ms.screen == MENU_SCREEN_OPT_LANGUAGE)
    {
        // Options.prefab: LANGUAGE header size 18 centrado arriba de ENGLISH size 32 y BACK abajo
        bool s0 = (ms.sub_cursor == 0);
        draw_ui_spr(r, a.ui_official, L ? UI_OPT_LANG_HDR_ES : UI_OPT_LANG_HDR_EN, 640.0f, 294.0f);
        int base_lang = (ms.language == 0) ? UI_LANG_EN_SEL : (ms.language == 1) ? UI_LANG_ES_LA_SEL : UI_LANG_ES_EU_SEL;
        draw_ui_spr(r, a.ui_official, base_lang + (s0 ? 0 : 1), 640.0f, 334.0f);
        draw_ui_spr(r, a.ui_official, pick_bi(UI_OPT_BACK_EN_SEL, L, ms.sub_cursor == 1), 640.0f, 404.0f);
    }

    draw_bottom_prompts(r, a.ui_official, L, true, false);
}

static void draw_pause_labels(SDL_Renderer *r, const MenuState &ms, const TitleMenuAssets &a)
{
    uint8_t L = (ms.language != 0) ? 1 : 0;
    int items[6];
    int n = 0;
    items[n++] = UI_PAUSE_RESUME_EN_SEL;
    if (ms.pause_has_retry)
        items[n++] = UI_PAUSE_RETRY_EN_SEL;
    items[n++] = UI_PAUSE_OPTIONS_EN_SEL;
    if (ms.pause_has_map)
        items[n++] = UI_PAUSE_EXIT_MAP_EN_SEL;
    items[n++] = UI_PAUSE_EXIT_TITLE_EN_SEL;
    items[n++] = UI_PAUSE_QUIT_EN_SEL;

    float step_y = (n >= 6) ? 33.0f : 38.0f;
    float start_y = 334.0f - ((float)(n - 1) * step_y) * 0.5f;
    for (int i = 0; i < n; i++)
    {
        bool sel = (ms.pause_cursor == (uint8_t)i);
        draw_ui_spr(r, a.ui_official, pick_bi(items[i], L, sel), 640.0f, start_y + (float)i * step_y, 255, 0.85f);
    }
    draw_bottom_prompts(r, a.ui_official, L, true, false);
}
} // namespace

void title_menu_load_base(SDL_Renderer *r, TitleMenuAssets &a)
{
    if (a.loaded)
        return;
    a.mdhr_cached_page[0] = -1;
    a.mdhr_cached_page[1] = -1;
    a.mdhr_lru_next = 0;
    a.slot_move_idx = 0;
    a.ui_official = load_sprite(r, "assets/title_menu/menu_ui_official.png", SDL_BLENDMODE_BLEND);
    bmf_load(r, a.fonts, BMF_VOGUE_EXTRABOLD);
    a.sfx_mdhr_sting = load_wav("assets/audio/sfx_mdhr_sting.wav");
    a.sfx_optical_start = load_wav("assets/audio/sfx_optical_start.wav");
    a.optical_played = false;
    a.sfx_player_confirm = load_wav("assets/audio/sfx_player_confirm.wav");
    a.sfx_level_select = load_wav("assets/audio/sfx_level_select.wav");
    a.sfx_menu_move = load_wav("assets/audio/sfx_menu_move.wav");
    a.sfx_menu_select = load_wav("assets/audio/sfx_menu_select.wav");
    a.sfx_menu_confirm = load_wav("assets/audio/sfx_menu_confirm.wav");
    a.sfx_menu_back = load_wav("assets/audio/sfx_menu_back.wav");
    a.sfx_menu_locked = load_wav("assets/audio/sfx_menu_locked.wav");
    for (int i = 0; i < 3; i++)
    {
        char p[64];
        std::snprintf(p, sizeof(p), "assets/audio/sfx_slot_move_%02d.wav", i + 1);
        a.sfx_slot_move[i] = load_wav(p);
    }
    ensure_iris_loaded(r, a);
    ensure_vignette_loaded(r, a);
    a.loaded = true;
}

void title_menu_sync_stage(SDL_Renderer *r, TitleMenuAssets &a, uint8_t screen)
{
    if (!a.loaded)
        title_menu_load_base(r, a);

    if (screen == MENU_SCREEN_SPLASH || screen == MENU_SCREEN_TITLE)
    {
        if (!a.title_loaded)
        {
            char path[96];
            int loaded_now = 0;
            bool all_ready = true;
            int budget = (screen == MENU_SCREEN_SPLASH) ? 2 : TITLE_ATLAS_PAGES;
            for (int i = 0; i < TITLE_ATLAS_PAGES; i++)
            {
                if (!a.title_pages[i].tex)
                {
                    if (loaded_now < budget)
                    {
                        std::snprintf(path, sizeof(path), "assets/title_menu/title_screen_atlas_%d.png", i);
                        a.title_pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
                        loaded_now++;
                    }
                    else
                    {
                        all_ready = false;
                    }
                }
            }
            if (all_ready)
                a.title_loaded = true;
        }
    }

    if (screen != MENU_SCREEN_SPLASH)
        free_mdhr_cache(a);

    if (screen == MENU_SCREEN_TITLE)
    {
        if (a.slot_loaded)
        {
            free_sprite(a.slot_page);
            a.slot_loaded = false;
        }
    }
    else if (screen >= MENU_SCREEN_MAIN && screen <= MENU_SCREEN_OPT_LANGUAGE)
    {
        if (a.title_loaded)
        {
            for (int i = 0; i < TITLE_ATLAS_PAGES; i++)
                free_sprite(a.title_pages[i]);
            a.title_loaded = false;
        }
        if (!a.slot_loaded)
        {
            a.slot_page = load_sprite(r, "assets/title_menu/slot_select_atlas_0.png", SDL_BLENDMODE_BLEND);
            a.slot_loaded = true;
        }
    }
}

void title_menu_free_assets(TitleMenuAssets &a)
{
    if (!a.loaded)
        return;
    free_mdhr_cache(a);
    for (int i = 0; i < TITLE_ATLAS_PAGES; i++)
        free_sprite(a.title_pages[i]);
    free_sprite(a.slot_page);
    free_sprite(a.ui_official);
    bmf_free_all(a.fonts);
    for (int i = 0; i < UI_ATLAS_PAGES; i++)
        free_sprite(a.iris_pages[i]);
    if (a.postfx_target) { SDL_DestroyTexture(a.postfx_target); a.postfx_target = nullptr; }
    if (a.postfx_stream) { SDL_DestroyTexture(a.postfx_stream); a.postfx_stream = nullptr; }
    if (a.vignette_tex)  { SDL_DestroyTexture(a.vignette_tex);  a.vignette_tex  = nullptr; }
    std::free(a.postfx_buf);
    a.postfx_buf = nullptr;
    free_wav(&a.sfx_mdhr_sting);
    free_wav(&a.sfx_optical_start);
    free_wav(&a.sfx_player_confirm);
    free_wav(&a.sfx_level_select);
    free_wav(&a.sfx_menu_move);
    free_wav(&a.sfx_menu_select);
    free_wav(&a.sfx_menu_confirm);
    free_wav(&a.sfx_menu_back);
    free_wav(&a.sfx_menu_locked);
    for (int i = 0; i < 3; i++)
        free_wav(&a.sfx_slot_move[i]);
    a.title_loaded = false;
    a.slot_loaded = false;
    a.iris_loaded = false;
    a.loaded = false;
}

void title_menu_dispatch_audio(AudioEngine &audio, TitleMenuAssets &a, const MenuState &ms, float sfx_scale)
{
    if (!a.loaded)
        return;
    if (!a.optical_played && ms.screen == MENU_SCREEN_SPLASH)
    {
        a.optical_played = true;
        if (a.sfx_optical_start.data)
            audio_play_sfx(audio, a.sfx_optical_start, 0.18f * sfx_scale);
    }
    uint32_t f = ms.sfx_flags;
    if (!f)
        return;
    float mscale = menu_slider_gain(ms.master_vol) * menu_slider_gain(ms.music_vol);
    if (f & MENU_SFX_START_BGM)
        music_open_stream_playlist(&audio, "assets/audio/bgm_title.wav", "assets/audio/bgm_title_inst.wav", 0.24f * mscale);
    if (f & MENU_SFX_ALT_BGM)
    {
        // StartScreenAudio.cs: el codigo secreto cambia la musica del titulo. Solo suena si
        // existe el WAV extraido (assets/audio/bgm_title_alt.wav); sin el, no se toca la musica.
        if (FILE *fp = std::fopen("assets/audio/bgm_title_alt.wav", "rb"))
        {
            std::fclose(fp);
            music_open_stream(&audio, "assets/audio/bgm_title_alt.wav", 0.50f * mscale); // MUS_Intro_DontDealWithDevil_Vocal_666 (bgmAlt2)
        }
    }
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    if (f & MENU_SFX_MDHR_STING)   audio_play_sfx_unlocked(&audio, &a.sfx_mdhr_sting, 0.75f * sfx_scale, 1.0f);
    if (f & MENU_SFX_MOVE)         audio_play_sfx_unlocked(&audio, &a.sfx_menu_move, 0.65f * sfx_scale, 1.0f);
    if (f & MENU_SFX_SLOT_MOVE)
    {
        const SoundClip *clip = &a.sfx_slot_move[a.slot_move_idx % 3];
        a.slot_move_idx = (uint8_t)((a.slot_move_idx + 1) % 3);
        audio_play_sfx_unlocked(&audio, clip, 0.68f * sfx_scale, 1.0f);
    }
    if (f & MENU_SFX_SELECT)       audio_play_sfx_unlocked(&audio, &a.sfx_menu_select, 0.70f * sfx_scale, 1.0f);
    if (f & MENU_SFX_CONFIRM)      audio_play_sfx_unlocked(&audio, &a.sfx_player_confirm, 0.85f * sfx_scale, 1.0f);
    if (f & MENU_SFX_LEVEL_SELECT) audio_play_sfx_unlocked(&audio, &a.sfx_level_select, 0.72f * sfx_scale, 1.0f);
    if (f & MENU_SFX_PLAYER_OK)    audio_play_sfx_unlocked(&audio, &a.sfx_menu_confirm, 0.80f * sfx_scale, 1.0f);
    if (f & MENU_SFX_BACK)         audio_play_sfx_unlocked(&audio, &a.sfx_menu_back, 0.65f * sfx_scale, 1.0f);
    if (f & MENU_SFX_LOCKED)       audio_play_sfx_unlocked(&audio, &a.sfx_menu_locked, 0.65f * sfx_scale, 1.0f);
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

void title_menu_draw_iris(SDL_Renderer *r, TitleMenuAssets &a, float norm_progress, bool opening)
{
    ensure_iris_loaded(r, a);
    draw_iris(r, a.iris_pages, norm_progress, opening);
}

void title_menu_draw_projector(SDL_Renderer *, TitleMenuAssets &, float, bool)
{
    // Intencionalmente vacio: el original solo aplica ChromaticAberrationFilmGrain (grano + aberracion).
    // La vineta, el parpadeo de lampara, los rayones y el polvo que habia aqui no existen en el juego original.
}

bool title_menu_needs_postfx(const MenuState &ms, bool in_menu)
{
    return in_menu || (ms.filter != 0) || (ms.brightness != 5) || (ms.color_bleed > 0) || (ms.overscan != 0);
}

bool title_menu_begin_postfx(SDL_Renderer *r, const MenuState &ms, TitleMenuAssets &a, bool in_menu)
{
    if (!title_menu_needs_postfx(ms, in_menu))
        return false;
    if (!a.postfx_target)
    {
        a.postfx_target = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, 1280, 720);
        if (a.postfx_target)
            SDL_SetTextureScaleMode(a.postfx_target, SDL_ScaleModeLinear);
    }
    if (!a.postfx_stream)
        a.postfx_stream = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 1280, 720);
    if (!a.postfx_buf)
        a.postfx_buf = (uint32_t *)std::malloc(1280u * 720u * sizeof(uint32_t));
    if (!a.postfx_target || !a.postfx_stream || !a.postfx_buf)
        return false;
    if (SDL_SetRenderTarget(r, a.postfx_target) != 0)
        return false;
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);
    return true;
}

static inline int sample_bilinear_chan(const uint32_t *buf, float fx, float fy, int shift_bits)
{
    if (fx < 0.0f) fx = 0.0f;
    if (fx > 1279.0f) fx = 1279.0f;
    if (fy < 0.0f) fy = 0.0f;
    if (fy > 719.0f) fy = 719.0f;
    int x0 = (int)fx;
    int y0 = (int)fy;
    int x1 = (x0 < 1279) ? (x0 + 1) : 1279;
    int y1 = (y0 < 719) ? (y0 + 1) : 719;
    int tx = (int)((fx - (float)x0) * 256.0f);
    int ty = (int)((fy - (float)y0) * 256.0f);
    int c00 = (buf[y0 * 1280 + x0] >> shift_bits) & 0xFF;
    int c10 = (buf[y0 * 1280 + x1] >> shift_bits) & 0xFF;
    int c01 = (buf[y1 * 1280 + x0] >> shift_bits) & 0xFF;
    int c11 = (buf[y1 * 1280 + x1] >> shift_bits) & 0xFF;
    int top = c00 * (256 - tx) + c10 * tx;
    int bot = c01 * (256 - tx) + c11 * tx;
    return (top * (256 - ty) + bot * ty) >> 16;
}

void title_menu_draw_grain(SDL_Renderer *r, SDL_Texture *film_grain, float world_time)
{
    draw_menu_film_grain(r, film_grain, world_time);
}

void title_menu_end_postfx(SDL_Renderer *r, const MenuState &ms, TitleMenuAssets &a, bool in_menu,
                           bool apply_chroma, bool apply_tone, float chroma_weight, const ChromaShift *shift)
{
    if (!a.postfx_target || !a.postfx_stream || !a.postfx_buf)
    {
        SDL_SetRenderTarget(r, nullptr);
        return;
    }

    const int bleed_scale = (int)ms.color_bleed;
    const bool use_chroma = shift || (apply_chroma && (chroma_weight > 0.01f) && (bleed_scale > 0));
    const bool use_tone = apply_tone && ((ms.filter != 0) || (ms.brightness != 5));
    const bool need_pixel_pass = use_chroma || use_tone;

    const float bleed_unit = (bleed_scale <= 0) ? 0.0f
                           : (bleed_scale <= 5) ? (0.5f + (float)(bleed_scale - 1) * 0.125f)
                                                : (1.0f + (float)(bleed_scale - 5) * 0.10f);
    const float cs = bleed_unit * chroma_weight;
    const ChromaShift by = shift ? *shift : ChromaShift{0.0f, -1.333f * cs, -0.667f * cs, 0.0f, 2.0f * cs, 0.0f, 0.0f};
    const float os_scale = apply_tone ? (1.0f - 0.10f * ((float)ms.overscan / 10.0f)) : 1.0f;
    const SDL_FRect dst = {
        (1280.0f - 1280.0f * os_scale) * 0.5f,
        (720.0f - 720.0f * os_scale) * 0.5f,
        1280.0f * os_scale,
        720.0f * os_scale
    };

    // Via rapida en GPU cuando solo hay aberracion cromatica (evita SDL_RenderReadPixels ~25ms/cuadro).
    if (use_chroma && !use_tone)
    {
        SDL_SetRenderTarget(r, nullptr);
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
        SDL_RenderClear(r);
        SDL_Rect clip = {
            (int)std::floor(dst.x + 0.5f),
            (int)std::floor(dst.y + 0.5f),
            (int)std::floor(dst.w + 0.5f),
            (int)std::floor(dst.h + 0.5f)
        };
        const bool clipped = (os_scale < 0.999f);
        if (clipped)
            SDL_RenderSetClipRect(r, &clip);
        SDL_SetTextureBlendMode(a.postfx_target, SDL_BLENDMODE_ADD);

        // Con desenfoque, cada color va en cinco copias: la del centro y cuatro alrededor.
        const float d = by.blur * 2.4f;
        const float tap[5][2] = {{0.0f, 0.0f}, {d, 0.0f}, {-d, 0.0f}, {0.0f, d}, {0.0f, -d}};
        const float move[3][2] = {{by.r_dx, by.r_dy}, {by.g_dx, by.g_dy}, {by.b_dx, by.b_dy}};
        for (int c = 0; c < 3; ++c)
            for (int k = 0; k < (by.blur > 0.0f ? 5 : 1); ++k)
            {
                const Uint8 w = by.blur <= 0.0f ? 255 : k ? 38 : 103;
                SDL_SetTextureColorMod(a.postfx_target, c == 0 ? w : 0, c == 1 ? w : 0, c == 2 ? w : 0);
                const SDL_FRect at = {dst.x + (tap[k][0] - move[c][0]) * os_scale, dst.y + (tap[k][1] - move[c][1]) * os_scale,
                                      dst.w, dst.h};
                SDL_RenderCopyF(r, a.postfx_target, nullptr, &at);
                if (!shift)
                    continue;
                // La textura de Unity se repite en su borde: la primera y la ultima fila tapan el hueco que deja el vaiven.
                const SDL_Rect first = {0, 0, 1280, 1}, last = {0, 719, 1280, 1};
                const SDL_FRect above = {at.x, at.y - 24.0f, at.w, 24.0f}, below = {at.x, at.y + at.h, at.w, 24.0f};
                SDL_RenderCopyF(r, a.postfx_target, &first, &above);
                SDL_RenderCopyF(r, a.postfx_target, &last, &below);
            }

        SDL_SetTextureColorMod(a.postfx_target, 255, 255, 255);
        SDL_SetTextureBlendMode(a.postfx_target, SDL_BLENDMODE_NONE);
        if (clipped)
            SDL_RenderSetClipRect(r, nullptr);
        return;
    }

    if (need_pixel_pass && SDL_RenderReadPixels(r, nullptr, SDL_PIXELFORMAT_ARGB8888, a.postfx_buf, 1280 * 4) == 0)
    {
        float gamma = use_tone ? std::pow(1.4f, -((float)((int)ms.brightness - 5) / 5.0f)) : 1.0f;
        uint8_t glut[256];
        for (int i = 0; i < 256; i++)
        {
            if (use_tone)
            {
                int v = (int)(std::pow((float)i / 255.0f, gamma) * 255.0f + 0.5f);
                glut[i] = (uint8_t)std::max(0, std::min(255, v));
            }
            else
            {
                glut[i] = (uint8_t)i;
            }
        }

        // RenderCamera.prefab + ChromaticAberrationFilmGrain.cs: r=(0,-2), g=(-1,0), b=(+3,0) * 720/1080
        // Con muestreo bilinear subpixel: mantiene suavidad cinematografica en lugar de bloques neon enteros

        uint32_t *px = a.postfx_buf;
        static uint32_t *scratch_row_buf = nullptr;
        static int scratch_cap = 0;
        if (use_chroma && scratch_cap < 1280 * 720)
        {
            scratch_row_buf = (uint32_t *)std::realloc(scratch_row_buf, 1280u * 720u * sizeof(uint32_t));
            scratch_cap = 1280 * 720;
        }
        const uint32_t *src_all = px;
        if (use_chroma && scratch_row_buf)
        {
            std::memcpy(scratch_row_buf, px, 1280u * 720u * sizeof(uint32_t));
            src_all = scratch_row_buf;
        }

        for (int y = 0; y < 720; y++)
        {
            const uint32_t *row_c = src_all + y * 1280;
            uint32_t *out_row = px + y * 1280;
            for (int x = 0; x < 1280; x++)
            {
                int rch, gch, bch;
                if (use_chroma)
                {
                    rch = sample_bilinear_chan(src_all, (float)x + by.r_dx, (float)y + by.r_dy, 16);
                    gch = sample_bilinear_chan(src_all, (float)x + by.g_dx, (float)y + by.g_dy, 8);
                    bch = sample_bilinear_chan(src_all, (float)x + by.b_dx, (float)y + by.b_dy, 0);
                }
                else
                {
                    uint32_t p = row_c[x];
                    rch = (p >> 16) & 0xFF;
                    gch = (p >> 8) & 0xFF;
                    bch = p & 0xFF;
                }

                int or_c = rch, og_c = gch, ob_c = bch;
                if (use_tone && ms.filter == 2)
                {
                    int lum = (77 * rch + 150 * gch + 29 * bch) >> 8;
                    lum = ((lum - 128) * 286 >> 8) + 128;
                    lum = std::max(0, std::min(255, lum));
                    or_c = og_c = ob_c = lum;
                }
                else if (use_tone && ms.filter == 1)
                {
                    int rr = (218 * rch + 38 * gch) >> 8;
                    int gg = (30 * rch + 134 * gch + 92 * bch) >> 8;
                    int bb = (20 * rch + 96 * gch + 140 * bch) >> 8;
                    or_c = std::max(0, std::min(255, rr));
                    og_c = std::max(0, std::min(255, gg));
                    ob_c = std::max(0, std::min(255, bb));
                }

                out_row[x] = 0xFF000000u | ((uint32_t)glut[or_c] << 16) | ((uint32_t)glut[og_c] << 8) | (uint32_t)glut[ob_c];
            }
        }
        SDL_UpdateTexture(a.postfx_stream, nullptr, a.postfx_buf, 1280 * 4);
    }

    SDL_SetRenderTarget(r, nullptr);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);
    SDL_RenderCopyF(r, need_pixel_pass ? a.postfx_stream : a.postfx_target, nullptr, &dst);
}

void title_menu_render_bg(SDL_Renderer *r, const MenuState &ms, TitleMenuAssets &a, SDL_Texture *film_grain)
{
    title_menu_sync_stage(r, a, ms.screen);

    if (ms.screen == MENU_SCREEN_SPLASH)
    {
        if (ms.timer >= MDHR_ANIM_END)
        {
            draw_title_stage_bg(r, ms, a);
            const SpriteFrame &f = MDHR_SPRITES[MDHR_LOGO_SEQ[MDHR_FRAME_COUNT - 1]];
            SDL_Texture *tex = get_mdhr_page(r, a, f.page);
            float u = 1.0f - (ms.timer - MDHR_ANIM_END) / 0.4f;
            if (u < 0.0f) u = 0.0f;
            if (tex)
            {
                SDL_SetTextureAlphaMod(tex, (Uint8)(u * 255.0f));
                SDL_Rect src = {f.x, f.y, f.w, f.h};
                SDL_FRect dst = {0.0f, 0.0f, 1280.0f, 720.0f};
                SDL_RenderCopyF(r, tex, &src, &dst);
                SDL_SetTextureAlphaMod(tex, 255);
            }
        }
        else if (ms.timer < MDHR_PRE_WAIT)
        {
            SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
            SDL_RenderClear(r);
        }
        else
        {
            SDL_SetRenderDrawColor(r, 248, 212, 54, 255);
            SDL_RenderClear(r);

            float anim_t = ms.timer - (MDHR_PRE_WAIT + MDHR_FADE_IN);
            int fidx = (anim_t <= 0.0f) ? 0 : (int)(anim_t * 24.0f);
            if (fidx >= MDHR_FRAME_COUNT)
                fidx = MDHR_FRAME_COUNT - 1;
            const SpriteFrame &f = MDHR_SPRITES[MDHR_LOGO_SEQ[fidx]];
            SDL_Texture *tex = get_mdhr_page(r, a, f.page);
            if (tex)
            {
                SDL_Rect src = {f.x, f.y, f.w, f.h};
                SDL_FRect dst = {0.0f, 0.0f, 1280.0f, 720.0f};
                SDL_RenderCopyF(r, tex, &src, &dst);
            }

            if (ms.timer < MDHR_PRE_WAIT + MDHR_FADE_IN)
            {
                float u = 1.0f - (ms.timer - MDHR_PRE_WAIT) / MDHR_FADE_IN;
                fill_overlay(r, 0, 0, 0, (Uint8)(u * 255.0f));
            }
        }

        draw_menu_film_grain(r, film_grain, ms.world_time);
        return;
    }

    if (ms.screen == MENU_SCREEN_TITLE)
    {
        draw_title_stage_bg(r, ms, a);
        return;
    }

    SDL_SetRenderDrawColor(r, 6, 8, 12, 255);
    SDL_RenderClear(r);

    float sway_x = 0.0f, sway_y = 0.0f;
    compute_smooth_shake(ms.world_time, 8.0f, 3.0f, 2, sway_x, sway_y);
    draw_slot_spr(r, a.slot_page, SLOT_SPR_BG_TEACUP, 640.0f + sway_x, 360.0f + sway_y, 1.04f);

    if (ms.screen == MENU_SCREEN_SLOTS || ms.screen == MENU_SCREEN_PLAYER_SELECT || ms.screen == MENU_SCREEN_CONFIRM_DELETE)
    {
        draw_slot_spr(r, a.slot_page, SLOT_SPR_CARD, 640.0f, 360.0f, 1.0f);

        static const float SLOT_Y[3] = {174.0f, 331.0f, 487.0f};
        const bool in_psel = (ms.screen == MENU_SCREEN_PLAYER_SELECT) || (ms.pselect_phase == PSEL_ZOOM_OUT);
        const bool hide_other_noise = in_psel || (ms.slot_noise_timer > 0.0f);

        for (int i = 0; i < 3; i++)
        {
            if (ms.slot_cursor == (uint8_t)i)
                continue;
            const SaveSlot &sl = ms.slots[i];
            draw_slot_spr(r, a.slot_page, SLOT_SPR_BOX_UNSEL, 640.0f, SLOT_Y[i], 1.0f);
            if (!hide_other_noise)
                draw_slot_spr(r, a.slot_page, SLOT_SPR_BOX_UNSEL_CHAOS, 640.0f, SLOT_Y[i], 1.0f);
            if (sl.used)
            {
                if (sl.percent >= 200)
                    draw_slot_spr(r, a.slot_page, SLOT_SPR_BOX_A_COMPLETE, 640.0f, SLOT_Y[i], 1.0f);
                else if (sl.percent >= 100)
                    draw_slot_spr(r, a.slot_page, SLOT_SPR_BOX_A_EXPERT, 640.0f, SLOT_Y[i], 1.0f);
            }
        }

        if (in_psel)
        {
            const float visibility = player_select_visibility(ms);
            fill_overlay(r, 0, 0, 0, static_cast<Uint8>(120.0f * visibility));
            draw_slot_spr(r, a.slot_page, (ms.player_cursor == 1) ? SLOT_SPR_BOTTOM_MM : SLOT_SPR_BOTTOM_CH,
                          640.0f, 602.0f, 1.0f, static_cast<Uint8>(255.0f * visibility));
        }

        {
            int i = (ms.slot_cursor < 3) ? (int)ms.slot_cursor : 0;
            const SaveSlot &sl = ms.slots[i];
            bool mug = in_psel ? (ms.player_cursor == 1) : sl.is_mugman;
            if (in_psel)
            {
                const float visibility = player_select_visibility(ms);
                const float zoom = 1.0f + 0.10f * (1.0f - visibility);
                const Uint8 alpha = static_cast<Uint8>(255.0f * player_select_alpha(ms));

                // Caja subyacente por si el panel esta en Zoom_In / Zoom_Out
                if (alpha < 255)
                    draw_slot_spr(r, a.slot_page, SLOT_SPR_BOX_UNSEL, 640.0f, SLOT_Y[i], 1.0f);

                draw_slot_spr(r, a.slot_page, mug ? SLOT_SPR_BOX_SEL_MM : SLOT_SPR_BOX_SEL_CH, 640.0f, SLOT_Y[i], zoom, alpha);
                if (ms._p2 == 0)
                    draw_slot_spr(r, a.slot_page, mug ? SLOT_SPR_BOX_SEL_MM_CHAOS : SLOT_SPR_BOX_SEL_CH_CHAOS,
                                  640.0f, SLOT_Y[i], zoom, alpha);

                bool pick_mm = (ms.player_cursor == 1);
                int f6 = (int)(ms.world_time * 24.0f) % 6;
                int ch_spr = pick_mm ? SLOT_CH_LINES_SEQ[f6] : SLOT_CH_IDLE_SEQ[f6];
                int mm_spr = pick_mm ? SLOT_MM_IDLE_SEQ[f6] : SLOT_MM_LINES_SEQ[f6];
                if (ms.pselect_phase == PSEL_CONFIRM || ms.pselect_phase == PSEL_LAUNCH)
                {
                    int k = (int)(ms.pselect_timer * 24.0f);
                    if (sl.percent >= 200)
                    {
                        const int n = (int)(sizeof(SLOT_CH_100_SEQ) / sizeof(SLOT_CH_100_SEQ[0]));
                        if (!pick_mm) ch_spr = SLOT_CH_100_SEQ[std::min(k, n - 1)];
                        else          mm_spr = SLOT_MM_100_SEQ[std::min(k, n - 1)];
                    }
                    else if (sl.percent >= 100)
                    {
                        const int n = (int)(sizeof(SLOT_CH_DEVIL_SEQ) / sizeof(SLOT_CH_DEVIL_SEQ[0]));
                        if (!pick_mm) ch_spr = SLOT_CH_DEVIL_SEQ[std::min(k, n - 1)];
                        else          mm_spr = SLOT_MM_DEVIL_SEQ[std::min(k, n - 1)];
                    }
                    else
                    {
                        const int n = (int)(sizeof(SLOT_CH_DEFAULT_SEQ) / sizeof(SLOT_CH_DEFAULT_SEQ[0]));
                        if (!pick_mm) ch_spr = SLOT_CH_DEFAULT_SEQ[std::min(k, n - 1)];
                        else          mm_spr = SLOT_MM_DEFAULT_SEQ[std::min(k, n - 1)];
                    }
                }
                const float dx_ch = 45.0f * zoom;
                const float dx_mm = 171.0f * zoom;
                const float dy_p = -22.0f * zoom;
                draw_slot_spr(r, a.slot_page, ch_spr, 640.0f + dx_ch, SLOT_Y[i] + dy_p, zoom, alpha);
                draw_slot_spr(r, a.slot_page, mm_spr, 640.0f + dx_mm, SLOT_Y[i] + dy_p, zoom, alpha);
            }
            else
            {
                draw_slot_spr(r, a.slot_page, mug ? SLOT_SPR_BOX_SEL_MM : SLOT_SPR_BOX_SEL_CH, 640.0f, SLOT_Y[i], 1.0f);
                draw_slot_spr(r, a.slot_page, mug ? SLOT_SPR_BOX_SEL_MM_CHAOS : SLOT_SPR_BOX_SEL_CH_CHAOS, 640.0f, SLOT_Y[i], 1.0f);
                if (sl.used)
                {
                    if (sl.percent >= 200)
                        draw_slot_spr(r, a.slot_page, SLOT_SPR_BOX_B_COMPLETE, 640.0f, SLOT_Y[i], 1.0f);
                    else if (sl.percent >= 100)
                        draw_slot_spr(r, a.slot_page, SLOT_SPR_BOX_B_EXPERT, 640.0f, SLOT_Y[i], 1.0f);
                }
            }
        }

        if (ms.screen == MENU_SCREEN_CONFIRM_DELETE)
        {
            fill_overlay(r, 0, 0, 0, 128);
            draw_slot_spr(r, a.slot_page, SLOT_SPR_WARNING, 640.0f, 360.0f, 1.0f);
            draw_slot_spr(r, a.slot_page, SLOT_SPR_WARNING_CHAOS, 640.0f, 360.0f, 1.0f);
        }
    }
    else if (ms.screen >= MENU_SCREEN_OPTIONS && ms.screen <= MENU_SCREEN_OPT_LANGUAGE)
    {
        draw_options_card_bg(r, ms, a);
    }
}

void title_menu_render_labels(SDL_Renderer *r, const MenuState &ms, const TitleMenuAssets &a)
{
    uint8_t L = (ms.language != 0) ? 1 : 0;

    if (ms.screen == MENU_SCREEN_TITLE)
    {
        // FlashingPrompt.cs: 0.75s ON / 0.75s OFF en amarillo dorado #FBD263
        if (std::fmod(ms.timer, 1.5f) < 0.75f)
        {
            const char *msg = L ? "Presiona cualquier bot\xC3\xB3n" : "Press Any Button";
            bmf_draw_text(r, a.fonts, BMF_VOGUE_EXTRABOLD, msg, 641.0f, 687.0f, 42.0f, SDL_Color{0, 0, 0, 81}, true);
            bmf_draw_text(r, a.fonts, BMF_VOGUE_EXTRABOLD, msg, 640.0f, 686.0f, 42.0f, SDL_Color{251, 210, 99, 255}, true);
        }
        if (ms.title_fading)
            draw_iris(r, a.iris_pages, ms.title_fade, false);
        return;
    }

    if (ms.screen == MENU_SCREEN_SPLASH)
        return;

    if (ms.screen == MENU_SCREEN_MAIN)
    {
        static const int MAINS[3] = {UI_MAIN_START_EN_SEL, UI_MAIN_OPTIONS_EN_SEL, UI_MAIN_EXIT_EN_SEL};
        for (int i = 0; i < 3; i++)
        {
            bool sel = (ms.main_cursor == (uint8_t)i);
            float y = 284.0f + (float)i * 40.0f;
            draw_ui_spr(r, a.ui_official, pick_bi(MAINS[i], L, sel), 640.0f, y);
        }
        draw_bottom_prompts(r, a.ui_official, L, false, false);

        if (ms.timer < 0.40f)
            fill_overlay(r, 0, 0, 0, (Uint8)((1.0f - ms.timer / 0.40f) * 255.0f));
    }
    else if (ms.screen == MENU_SCREEN_SLOTS || ms.screen == MENU_SCREEN_PLAYER_SELECT || ms.screen == MENU_SCREEN_CONFIRM_DELETE)
    {
        static const float SLOT_Y[3] = {174.0f, 331.0f, 487.0f};
        static const int SLOT_CH_SEL[3]   = {UI_SLOT_CH_A_SEL, UI_SLOT_CH_B_SEL, UI_SLOT_CH_C_SEL};
        static const int SLOT_CH_UNSEL[3] = {UI_SLOT_CH_A_UNSEL, UI_SLOT_CH_B_UNSEL, UI_SLOT_CH_C_UNSEL};
        static const int SLOT_MM_SEL[3]   = {UI_SLOT_MM_A_SEL, UI_SLOT_MM_B_SEL, UI_SLOT_MM_C_SEL};
        static const int SLOT_MM_UNSEL[3] = {UI_SLOT_MM_A_UNSEL, UI_SLOT_MM_B_UNSEL, UI_SLOT_MM_C_UNSEL};
        static const int WORLDS[4] = {UI_SLOT_ISLE1_EN_SEL, UI_SLOT_ISLE2_EN_SEL, UI_SLOT_ISLE3_EN_SEL, UI_SLOT_ISLE4_EN_SEL};
        const bool in_psel = (ms.screen == MENU_SCREEN_PLAYER_SELECT) || (ms.pselect_phase == PSEL_ZOOM_OUT);
        const float visibility = in_psel ? player_select_visibility(ms) : 0.0f;
        const float psel_zoom = 1.0f + 0.10f * (1.0f - visibility);
        const Uint8 psel_alpha = in_psel ? static_cast<Uint8>(255.0f * player_select_alpha(ms)) : 255;

        for (int i = 0; i < 3; i++)
        {
            const SaveSlot &sl = ms.slots[i];
            const bool sel = (ms.slot_cursor == (uint8_t)i);
            const Uint8 dim_alpha = sel ? 255 : static_cast<Uint8>(255.0f - 115.0f * visibility);

            if (sel && in_psel)
            {
                draw_ui_spr(r, a.ui_official, L ? UI_PLEASE_SELECT_ES : UI_PLEASE_SELECT_EN,
                            640.0f - 151.5f * psel_zoom, SLOT_Y[i], psel_alpha, psel_zoom);
            }
            else if (!sl.used)
            {
                draw_ui_spr(r, a.ui_official, pick_bi(UI_SLOT_NEW_EN_SEL, L, sel), 640.0f, SLOT_Y[i], dim_alpha);
            }
            else
            {
                int hdr = sl.is_mugman ? (sel ? SLOT_MM_SEL[i] : SLOT_MM_UNSEL[i])
                                       : (sel ? SLOT_CH_SEL[i] : SLOT_CH_UNSEL[i]);
                Uint8 rc = sel ? 214 : static_cast<Uint8>(46.0f - 20.0f * visibility);
                Uint8 gc = sel ? 197 : static_cast<Uint8>(45.0f - 20.0f * visibility);
                Uint8 bc = sel ? 180 : static_cast<Uint8>(44.0f - 20.0f * visibility);
                draw_slot_pct_line(r, a.ui_official, hdr, sl.percent, false, 640.0f, SLOT_Y[i] - 19.0f, 1.0f, rc, gc, bc);
                int widx = (sl.world >= 2 && sl.world <= 4) ? (sl.world - 1) : 0;
                draw_ui_spr(r, a.ui_official, pick_bi(WORLDS[widx], L, sel), 640.0f, SLOT_Y[i] + 23.0f, dim_alpha);
            }
        }

        if (ms.screen == MENU_SCREEN_CONFIRM_DELETE)
        {
            draw_ui_spr(r, a.ui_official, L ? UI_DEL_PROMPT_ES : UI_DEL_PROMPT_EN, 640.0f, 294.0f);
            int si = (ms.slot_cursor < 3) ? (int)ms.slot_cursor : 0;
            static const int DEL_CH[3] = {UI_DEL_CH_A, UI_DEL_CH_B, UI_DEL_CH_C};
            static const int DEL_MM[3] = {UI_DEL_MM_A, UI_DEL_MM_B, UI_DEL_MM_C};
            draw_slot_pct_line(r, a.ui_official, ms.slots[si].is_mugman ? DEL_MM[si] : DEL_CH[si],
                               ms.slots[si].percent, true, 640.0f, 352.0f, 0.92f, 46, 45, 44);
            bool yes_sel = (ms.delete_cursor == 0);
            draw_ui_spr(r, a.ui_official, pick_bi(UI_DEL_YES_EN_SEL, L, yes_sel),  640.0f, 400.0f);
            draw_ui_spr(r, a.ui_official, pick_bi(UI_DEL_NO_EN_SEL,  L, !yes_sel), 640.0f, 442.0f);
        }

        draw_bottom_prompts(r, a.ui_official, L, true, ms.screen == MENU_SCREEN_SLOTS);
    }
    else if (ms.screen >= MENU_SCREEN_OPTIONS && ms.screen <= MENU_SCREEN_OPT_LANGUAGE)
    {
        draw_options_labels(r, ms, a);
    }
}

void title_menu_render(SDL_Renderer *r, const MenuState &ms, TitleMenuAssets &a, SDL_Texture *film_grain)
{
    title_menu_render_bg(r, ms, a, film_grain);
    title_menu_render_labels(r, ms, a);
    if (ms.screen != MENU_SCREEN_SPLASH)
        draw_menu_film_grain(r, film_grain, ms.world_time);
}

void title_menu_render_overlay(SDL_Renderer *r, const MenuState &ms, const TitleMenuAssets &a, bool bg_only)
{
    static bool s_prev_paused = false;
    static Uint32 s_pause_ticks = 0;
    if (ms.in_pause && !s_prev_paused)
        s_pause_ticks = SDL_GetTicks();
    s_prev_paused = (ms.in_pause != 0);
    const float fade_u = ms.in_pause ? std::min(1.0f, (float)(SDL_GetTicks() - s_pause_ticks) / 150.0f) : 1.0f;
    const Uint8 fade_a = (Uint8)(fade_u * 255.0f);
    fill_overlay(r, 0, 0, 0, (Uint8)(145.0f * fade_u));
    if (ms.screen == MENU_SCREEN_PAUSE)
    {
        draw_ui_spr(r, a.ui_official, UI_PAUSE_CARD, 640.0f, 360.0f, fade_a, 1.0f);
        if (!bg_only)
            draw_pause_labels(r, ms, a);
    }
    else if (ms.screen >= MENU_SCREEN_OPTIONS && ms.screen <= MENU_SCREEN_OPT_LANGUAGE)
    {
        draw_options_card_bg(r, ms, a);
        if (!bg_only)
            draw_options_labels(r, ms, a);
    }
}

void title_menu_render_overlay_labels(SDL_Renderer *r, const MenuState &ms, const TitleMenuAssets &a)
{
    if (ms.screen == MENU_SCREEN_PAUSE)
        draw_pause_labels(r, ms, a);
    else if (ms.screen >= MENU_SCREEN_OPTIONS && ms.screen <= MENU_SCREEN_OPT_LANGUAGE)
        draw_options_labels(r, ms, a);
}
