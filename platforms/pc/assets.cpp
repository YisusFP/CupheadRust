#include "assets.h"
#include "wally_atlas.h"
#include "wally_bg_atlas.h"
#include "djimmi_bg_atlas.h"
#include "jpeg_loop.h"
#include "grim_atlas.h"
#include "grim_bg_atlas.h"
#include "baroness_atlas.h"
#include "baroness_bg_atlas.h"
#include "clown_atlas.h"
#include "clown_bg_atlas.h"
#include "slime_rays.h"
#include "render_player_body.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <thread>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

static const int MAX_PRELOAD_PAGES = 44;
static_assert(POTATO_ATLAS_PAGES <= MAX_PRELOAD_PAGES, "POTATO_ATLAS_PAGES excede MAX_PRELOAD_PAGES");
static_assert(ONION_ATLAS_PAGES <= MAX_PRELOAD_PAGES, "ONION_ATLAS_PAGES excede MAX_PRELOAD_PAGES");
static_assert(CARROT_ATLAS_PAGES <= MAX_PRELOAD_PAGES, "CARROT_ATLAS_PAGES excede MAX_PRELOAD_PAGES");
static_assert(DIRT_ATLAS_PAGES <= MAX_PRELOAD_PAGES, "DIRT_ATLAS_PAGES excede MAX_PRELOAD_PAGES");
static_assert(RADISH_ATLAS_PAGES <= MAX_PRELOAD_PAGES, "RADISH_ATLAS_PAGES excede MAX_PRELOAD_PAGES");

struct DecodedPage
{
    unsigned char *pixels;
    int w;
    int h;
    std::atomic<bool> ready;
};

struct PhasePreloader
{
    std::thread worker;
    std::atomic<bool> cancel{false};
    int target_phase = -1; // 1 = Onion, 2 = Carrot, 3 = Dirt
    int page_count = 0;
    int uploaded_count = 0;
    DecodedPage pages[MAX_PRELOAD_PAGES];
};

static PhasePreloader g_loader;
static bool g_phase_loaded[3] = {false, false, false};
static bool g_dirt_loaded = false;
static bool g_radish_loaded = false;
static bool g_end_loaded = false;
static bool g_devil_p3_loaded = false;

struct AtlasSpec
{
    const char *pattern;
    const SpriteFrame *frames;
    int frame_count;
};

template <size_t N>
constexpr AtlasSpec atlas_spec(const char *pattern, const SpriteFrame (&frames)[N])
{
    return {pattern, frames, (int)N};
}

static constexpr auto CUPHEAD_ATLAS = atlas_spec("assets/cuphead_atlas_%d.png", CUPHEAD_FRAMES);
static constexpr auto POTATO_ATLAS = atlas_spec("assets/potato_atlas_%d.png", POTATO_FRAMES);
static constexpr auto ONION_ATLAS = atlas_spec("assets/onion_atlas_%d.png", ONION_FRAMES);
static constexpr auto CARROT_ATLAS = atlas_spec("assets/carrot_atlas_%d.png", CARROT_FRAMES);
static constexpr auto DIRT_ATLAS = atlas_spec("assets/dirt_atlas_%d.png", DIRT_FRAMES);
static constexpr auto EXPLO_ATLAS = atlas_spec("assets/explo_atlas_%d.png", EXPLO_FRAMES);
static constexpr auto RADISH_ATLAS = atlas_spec("assets/radish_atlas_%d.png", RADISH_FRAMES);
static constexpr auto UI_ATLAS = atlas_spec("assets/ui_atlas_%d.png", UI_FRAMES);
static constexpr auto END_ATLAS = atlas_spec("assets/end_atlas_%d.png", END_FRAMES);
static constexpr auto WINSCREEN_ATLAS = atlas_spec("assets/winscreen_atlas_%d.png", WINSCREEN_FRAMES);
static constexpr auto SLIME_ATLAS = atlas_spec("assets/slime_atlas_%d.png", SLIME_FRAMES);
static constexpr auto SLIME_BG_ATLAS = atlas_spec("assets/slime_bg_atlas_%d.png", SLIME_BG_FRAMES);
static constexpr auto FROGS_ATLAS = atlas_spec("assets/frogs_atlas_%d.png", FROGS_FRAMES);
static constexpr auto FROGS_MORPH_ATLAS = atlas_spec("assets/frogs_morph_atlas_%d.png", FROGS_MORPH_FRAMES);
static constexpr auto FROGS_BG_ATLAS = atlas_spec("assets/frogs_bg_atlas_%d.png", FROGS_BG_FRAMES);
static constexpr auto FLOWER_ATLAS = atlas_spec("assets/flower_atlas_%d.png", FLOWER_FRAMES);
static constexpr auto BLIMP_ATLAS = atlas_spec("assets/blimp_atlas_%d.png", BLIMP_FRAMES);
static constexpr auto BLIMP_EXTRA_ATLAS = atlas_spec("assets/blimp_extra_atlas_%d.png", BLIMP_EXTRA_FRAMES);
static constexpr auto FOREST_ATLAS = atlas_spec("assets/forest_atlas_%d.png", FOREST_FRAMES);
static constexpr auto FOREST_EN_ATLAS = atlas_spec("assets/forest_en_atlas_%d.png", FOREST_EN_FRAMES);
static constexpr auto TREE_ATLAS = atlas_spec("assets/tree_atlas_%d.png", TREE_FRAMES);
static constexpr auto TREE_EN_ATLAS = atlas_spec("assets/tree_en_atlas_%d.png", TREE_EN_FRAMES);
static constexpr auto RG_UI_ATLAS = atlas_spec("assets/rg_ui_atlas_%d.png", RG_UI_FRAMES);
static constexpr auto FLOWER_PUFF_ATLAS = atlas_spec("assets/flower_puff_atlas_%d.png", FLOWER_PUFF_FRAMES);
static bool g_flower_loaded = false;
static bool g_frogs_morph_loaded = false;
static bool g_frogs_main_loaded = false;
static uint8_t g_loaded_level = LEVEL_VEGGIES;

void (*g_load_progress_cb)() = nullptr;

static Sprite create_texture_from_rgba(SDL_Renderer *r, unsigned char *pixels, int w, int h, SDL_BlendMode blend, int pitch = 0)
{
    Sprite s = {nullptr, 0, 0};
    if (!pixels)
        return s;
    SDL_Surface *surf = SDL_CreateRGBSurfaceFrom(
        pixels, w, h, 32, pitch ? pitch : w * 4, 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000);
    SDL_Texture *tex = surf ? SDL_CreateTextureFromSurface(r, surf) : nullptr;
    if (surf)
        SDL_FreeSurface(surf);
    stbi_image_free(pixels);
    if (g_load_progress_cb)
        g_load_progress_cb();
    if (!tex)
        return s;
    SDL_SetTextureBlendMode(tex, blend);
    return {tex, w, h};
}

static Sprite upload_atlas_page(SDL_Renderer *r, unsigned char *pixels, int width, int height,
                                const AtlasSpec &atlas, int page)
{
    int used_width = 0;
    int used_height = 0;
    for (int i = 0; i < atlas.frame_count; ++i)
    {
        const SpriteFrame &frame = atlas.frames[i];
        if (frame.page == page)
        {
            used_width = std::max(used_width, frame.x + frame.w);
            used_height = std::max(used_height, frame.y + frame.h);
        }
    }

    if (used_width > 0 && used_width <= width && used_height > 0 && used_height <= height)
    {
        // Keep atlas coordinates and a two-pixel gutter for texture filtering.
        return create_texture_from_rgba(r, pixels, std::min(width, used_width + 2),
            std::min(height, used_height + 2), SDL_BLENDMODE_BLEND, width * 4);
    }
    return create_texture_from_rgba(r, pixels, width, height, SDL_BLENDMODE_BLEND);
}

static void stop_preloader()
{
    if (g_loader.worker.joinable())
    {
        g_loader.cancel.store(true);
        g_loader.worker.join();
    }
    g_loader.cancel.store(false);
    for (int i = 0; i < MAX_PRELOAD_PAGES; i++)
    {
        if (g_loader.pages[i].pixels)
        {
            stbi_image_free(g_loader.pages[i].pixels);
            g_loader.pages[i].pixels = nullptr;
        }
        g_loader.pages[i].w = 0;
        g_loader.pages[i].h = 0;
        g_loader.pages[i].ready.store(false);
    }
    g_loader.target_phase = -1;
    g_loader.page_count = 0;
    g_loader.uploaded_count = 0;
}

static void start_preloader(int phase, int count, const char *pattern)
{
    if (g_loader.target_phase == phase || count > MAX_PRELOAD_PAGES)
        return;
    stop_preloader();
    g_loader.target_phase = phase;
    g_loader.page_count = count;
    g_loader.uploaded_count = 0;
    g_loader.worker = std::thread([count, pattern]() {
        char path[64];
        for (int i = 0; i < count; i++)
        {
            if (g_loader.cancel.load())
                break;
            std::snprintf(path, sizeof(path), pattern, i);
            int w = 0, h = 0, ch = 0;
            unsigned char *px = stbi_load(path, &w, &h, &ch, 4);
            if (!px)
                std::fprintf(stderr, "No se pudo cargar %s: %s\n", path, stbi_failure_reason());
            g_loader.pages[i].pixels = px;
            g_loader.pages[i].w = w;
            g_loader.pages[i].h = h;
            g_loader.pages[i].ready.store(true, std::memory_order_release);
        }
    });
}

static void upload_next_pages(SDL_Renderer *r, Sprite *dst, int count, int max_per_frame, const AtlasSpec &atlas)
{
    int uploaded = 0;
    while (g_loader.uploaded_count < count && uploaded < max_per_frame)
    {
        int i = g_loader.uploaded_count;
        if (!g_loader.pages[i].ready.load(std::memory_order_acquire))
            break;
        if (!dst[i].tex && g_loader.pages[i].pixels)
        {
            dst[i] = upload_atlas_page(
                r, g_loader.pages[i].pixels, g_loader.pages[i].w, g_loader.pages[i].h, atlas, i);
            g_loader.pages[i].pixels = nullptr;
        }
        else if (g_loader.pages[i].pixels)
        {
            stbi_image_free(g_loader.pages[i].pixels);
            g_loader.pages[i].pixels = nullptr;
        }
        g_loader.uploaded_count++;
        uploaded++;
    }
}

static void swap_mugman_palette(unsigned char *px, int w, int h)
{
    if (!px || w <= 0 || h <= 0)
        return;
    const size_t total = (size_t)w * (size_t)h * 4u;
    for (size_t i = 0; i < total; i += 4)
    {
        unsigned char a = px[i + 3];
        if (a < 8)
            continue;
        int r = px[i];
        int g = px[i + 1];
        int b = px[i + 2];
        // Remap Cuphead rojo vivo (pantalon, nariz, rayas del popote) a azul Mugman sin tocar crema/piel
        if (r > 70 && r > g + 34 && r > b + 34)
        {
            int nr = std::min(255, b / 2 + 12);
            int ng = std::min(255, g + (r - g) / 2);
            int nb = std::min(255, r + 10);
            px[i] = (unsigned char)nr;
            px[i + 1] = (unsigned char)ng;
            px[i + 2] = (unsigned char)nb;
        }
    }
}

static void load_atlas_pages(SDL_Renderer *r, Sprite *pages, int count, const AtlasSpec &atlas, bool mugman = false)
{
    char path[64];
    for (int i = 0; i < count; i++)
    {
        if (pages[i].tex)
            continue;
        std::snprintf(path, sizeof(path), atlas.pattern, i);
        int width = 0;
        int height = 0;
        unsigned char *pixels = stbi_load(path, &width, &height, nullptr, 4);
        if (!pixels)
            std::fprintf(stderr, "No se pudo cargar %s: %s\n", path, stbi_failure_reason());
        else if (mugman && !player_body_exists()) // con player_body, de aqui solo salen los efectos
            swap_mugman_palette(pixels, width, height);
        pages[i] = upload_atlas_page(r, pixels, width, height, atlas, i);
    }
}

static void free_atlas_staggered(Sprite *pages, int count, int max_per_frame)
{
    int freed = 0;
    for (int i = 0; i < count && freed < max_per_frame; i++)
    {
        if (pages[i].tex)
        {
            free_sprite(pages[i]);
            freed++;
        }
    }
}

static bool has_active_enemy_bullet(const GameState &state, uint8_t kind)
{
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        if (state.enemy_Bullets[i].active && state.enemy_Bullets[i].kind == kind)
            return true;
    }
    return false;
}

static void finish_preload(SDL_Renderer *r, int target_id, bool &loaded_flag, Sprite *dst, int count, const AtlasSpec &atlas)
{
    if (loaded_flag)
        return;
    if (g_loader.target_phase == target_id)
    {
        if (g_loader.worker.joinable())
            g_loader.worker.join();
        upload_next_pages(r, dst, count, count, atlas);
        stop_preloader();
    }
    load_atlas_pages(r, dst, count, atlas);
    loaded_flag = true;
}

Sprite sprite_from_rgba(SDL_Renderer *r, unsigned char *pixels, int w, int h)
{
    return create_texture_from_rgba(r, pixels, w, h, SDL_BLENDMODE_BLEND);
}

Sprite load_sprite(SDL_Renderer *r, const char *path, SDL_BlendMode blend, bool mugman_palette)
{
    int w = 0, h = 0, ch = 0;
    unsigned char *pixels = stbi_load(path, &w, &h, &ch, 4);
    if (!pixels)
        std::fprintf(stderr, "No se pudo cargar %s: %s\n", path, stbi_failure_reason());
    else if (mugman_palette)
        swap_mugman_palette(pixels, w, h);
    return create_texture_from_rgba(r, pixels, w, h, blend);
}

void free_sprite(Sprite &s)
{
    if (s.tex)
    {
        SDL_DestroyTexture(s.tex);
        s.tex = nullptr;
    }
    s.w = 0;
    s.h = 0;
}

static Sprite load_veggies_background(SDL_Renderer *r)
{
    int width = 0;
    int height = 0;
    unsigned char *pixels = stbi_load("assets/veggies_bg_atlas.png", &width, &height, nullptr, 4);
    const BgLayerSprite &cloud = VEGGIES_BG_SPRITES[BG_SPR_VEGGIE_BG_CLOUDS_0007];
    constexpr int FEATHER_WIDTH = 16;
    if (pixels && cloud.sw >= FEATHER_WIDTH && cloud.sx + cloud.sw <= width && cloud.sy + cloud.sh <= height)
    {
        // The edge of this crop becomes visible when the cloud scrolls into the arena.
        for (int x = 0; x < FEATHER_WIDTH; ++x)
        {
            const float t = (float)x / (FEATHER_WIDTH - 1);
            const float opacity = t * t * (3.0f - 2.0f * t);
            for (int y = cloud.sy; y < cloud.sy + cloud.sh; ++y)
            {
                unsigned char &alpha = pixels[(y * width + cloud.sx + x) * 4 + 3];
                alpha = (unsigned char)(alpha * opacity);
            }
        }
    }
    return create_texture_from_rgba(r, pixels, width, height, SDL_BLENDMODE_BLEND);
}

static Sprite load_film_grain(SDL_Renderer *r)
{
    int width = 0;
    int height = 0;
    unsigned char *pixels = stbi_load("assets/film_grain_atlas.png", &width, &height, nullptr, 4);
    if (pixels)
    {
        for (int i = 0; i < width * height * 4; i += 4)
        {
            const int gray = (pixels[i] + 2 * pixels[i + 1] + pixels[i + 2]) / 4;
            const int deficit = (255 - gray) * 7 / 4;
            const auto value = (unsigned char)(deficit < 255 ? 255 - deficit : 0);
            pixels[i] = pixels[i + 1] = pixels[i + 2] = value;
        }
    }
    return create_texture_from_rgba(r, pixels, width, height, SDL_BLENDMODE_MOD);
}

Assets load_level_assets(SDL_Renderer *r, bool mugman_palette)
{
    Assets assets = {};
    load_atlas_pages(r, assets.cuphead, CUPHEAD_ATLAS_PAGES, CUPHEAD_ATLAS, mugman_palette);
    assets.hud = load_sprite(r, "assets/hud_atlas.png");
    assets.veggies_bg = load_veggies_background(r);
    load_atlas_pages(r, assets.potato, POTATO_ATLAS_PAGES, POTATO_ATLAS);
    load_atlas_pages(r, assets.dirt, DIRT_ATLAS_PAGES, DIRT_ATLAS);
    load_atlas_pages(r, assets.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS);
    load_atlas_pages(r, assets.ui, UI_ATLAS_PAGES, UI_ATLAS);
    assets.film_grain = load_film_grain(r);
    g_phase_loaded[0] = true;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = true;
    g_radish_loaded = false;
    g_end_loaded = false;
    g_loaded_level = LEVEL_VEGGIES;
    return assets;
}

// Intro_Scared del jugador: una pagina chica que solo usa The Devil (inicio y llegada a Fase 2).
static Sprite load_player_scared(SDL_Renderer *r, bool mugman)
{
    int w = 0, h = 0;
    unsigned char *px = stbi_load("assets/player_scared_atlas.png", &w, &h, nullptr, 4);
    if (!px)
    {
        std::fprintf(stderr, "No se pudo cargar assets/player_scared_atlas.png\n");
        return {nullptr, 0, 0};
    }
    if (mugman)
        swap_mugman_palette(px, w, h);
    return sprite_from_rgba(r, px, w, h);
}

Assets load_devil_assets(SDL_Renderer *r, bool mugman_palette)
{
    Assets assets = {};
    load_atlas_pages(r, assets.cuphead, CUPHEAD_ATLAS_PAGES, CUPHEAD_ATLAS, mugman_palette);
    if (!player_body_exists())
        assets.cuphead[CUPHEAD_ATLAS_PAGES] = load_player_scared(r, mugman_palette);
    assets.hud = load_sprite(r, "assets/hud_atlas.png");
    load_atlas_pages(r, assets.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS);
    load_atlas_pages(r, assets.ui, UI_ATLAS_PAGES, UI_ATLAS);
    assets.film_grain = load_film_grain(r);

    devil_assets_initial(r, assets); // fondos y devil_p1/devil_p3 se cargan por partes (devil_assets.cpp)
    g_phase_loaded[0] = false;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = false;
    g_radish_loaded = false;
    g_end_loaded = false;
    g_devil_p3_loaded = false;
    g_loaded_level = LEVEL_DEVIL;
    return assets;
}

Assets load_slime_assets(SDL_Renderer *r, bool mugman_palette)
{
    Assets assets = {};
    load_atlas_pages(r, assets.cuphead, CUPHEAD_ATLAS_PAGES, CUPHEAD_ATLAS, mugman_palette);
    assets.hud = load_sprite(r, "assets/hud_atlas.png");
    load_atlas_pages(r, assets.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS);
    load_atlas_pages(r, assets.ui, UI_ATLAS_PAGES, UI_ATLAS);
    assets.film_grain = load_film_grain(r);
    load_atlas_pages(r, assets.slime, SLIME_ATLAS_PAGES, SLIME_ATLAS);
    load_atlas_pages(r, assets.slime_bg, SLIME_BG_ATLAS_PAGES, SLIME_BG_ATLAS);
    g_phase_loaded[0] = false;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = false;
    g_radish_loaded = false;
    g_end_loaded = false;
    g_devil_p3_loaded = false;
    g_loaded_level = LEVEL_SLIME;
    return assets;
}

Assets load_frogs_assets(SDL_Renderer *r, bool mugman_palette)
{
    Assets assets = {};
    load_atlas_pages(r, assets.cuphead, CUPHEAD_ATLAS_PAGES, CUPHEAD_ATLAS, mugman_palette);
    assets.hud = load_sprite(r, "assets/hud_atlas.png");
    load_atlas_pages(r, assets.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS);
    load_atlas_pages(r, assets.ui, UI_ATLAS_PAGES, UI_ATLAS);
    assets.film_grain = load_film_grain(r);
    load_atlas_pages(r, assets.frogs, FROGS_ATLAS_PAGES, FROGS_ATLAS);
    load_atlas_pages(r, assets.frogs_bg, FROGS_BG_ATLAS_PAGES, FROGS_BG_ATLAS);
    assets.frogs_slot = load_sprite(r, "assets/frogs_slot.png", SDL_BLENDMODE_BLEND);
    assets.frogs_slot_flash = load_sprite(r, "assets/frogs_slot_flash.png", SDL_BLENDMODE_BLEND);
    g_phase_loaded[0] = false;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = false;
    g_radish_loaded = false;
    g_end_loaded = false;
    g_devil_p3_loaded = false;
    g_frogs_main_loaded = true;
    g_frogs_morph_loaded = false;
    g_loaded_level = LEVEL_FROGS;
    return assets;
}

Assets load_flower_assets(SDL_Renderer *r, bool mugman_palette)
{
    Assets assets = {};
    load_atlas_pages(r, assets.cuphead, CUPHEAD_ATLAS_PAGES, CUPHEAD_ATLAS, mugman_palette);
    assets.hud = load_sprite(r, "assets/hud_atlas.png");
    load_atlas_pages(r, assets.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS);
    load_atlas_pages(r, assets.ui, UI_ATLAS_PAGES, UI_ATLAS);
    assets.film_grain = load_film_grain(r);
    flower_assets_initial(r, assets);
    load_atlas_pages(r, assets.flower_puff, FLOWER_PUFF_ATLAS_PAGES, FLOWER_PUFF_ATLAS);
    g_phase_loaded[0] = false;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = false;
    g_radish_loaded = false;
    g_end_loaded = false;
    g_devil_p3_loaded = false;
    g_frogs_main_loaded = false;
    g_frogs_morph_loaded = false;
    g_flower_loaded = true;
    g_loaded_level = LEVEL_FLOWER;
    return assets;
}

void step_frogs_assets(SDL_Renderer *r, Assets &assets, const GameState &state)
{
    if (state.level_id != LEVEL_FROGS)
        return;
    FrogsView v;
    if (!frogs_view(&state, &v))
        return;
    // Precarga en hilo secundario durante el Morph (v.state == 2); si la maquina ya arranca, termina sincrono.
    if (v.state == 2 && !g_frogs_morph_loaded)
    {
        start_preloader(10, FROGS_MORPH_ATLAS_PAGES, "assets/frogs_morph_atlas_%d.png");
        upload_next_pages(r, assets.frogs_morph, FROGS_MORPH_ATLAS_PAGES, 1, FROGS_MORPH_ATLAS);
        if (g_loader.uploaded_count >= FROGS_MORPH_ATLAS_PAGES)
        {
            stop_preloader();
            g_frogs_morph_loaded = true;
        }
    }
    if (v.morph_active && !g_frogs_morph_loaded)
        finish_preload(r, 10, g_frogs_morph_loaded, assets.frogs_morph, FROGS_MORPH_ATLAS_PAGES, FROGS_MORPH_ATLAS);
    // Con la maquina ya activa las ranas, el fuego y las luciernagas no se vuelven a dibujar.
    if (v.morph_active && g_frogs_main_loaded && v.tall_hidden && v.short_hidden)
    {
        free_atlas_staggered(assets.frogs, FROGS_ATLAS_PAGES, FROGS_ATLAS_PAGES);
        g_frogs_main_loaded = false;
    }
}

void ensure_end_assets(SDL_Renderer *r, Assets &assets)
{
    if (g_end_loaded)
        return;
    load_atlas_pages(r, assets.end_pages, END_ATLAS_PAGES, END_ATLAS);
    assets.death_card_extra = load_sprite(r, "assets/death_card_extra.png", SDL_BLENDMODE_BLEND);
    load_atlas_pages(r, assets.winscreen_atlas, WINSCREEN_ATLAS_PAGES, WINSCREEN_ATLAS);
    assets.winscreen_bg = load_sprite(r, "assets/winscreen_bg.png", SDL_BLENDMODE_NONE);
    g_end_loaded = true;
}

static bool has_active_radish_vfx(const GameState &state)
{
    for (int i = 0; i < MAX_VFX; i++)
    {
        if (state.vfx[i].active && (state.vfx[i].kind == VFX_RADISH_POOF || state.vfx[i].kind == VFX_RADISH_BIT))
            return true;
    }
    return false;
}

// Efectos que dibujan con el atlas de la Papa / la Cebolla: no se puede descargar el atlas
// mientras alguno siga vivo (draw_atlas_vfx los omite en silencio si la textura no esta).
static bool has_active_vfx_of(const GameState &state, uint8_t kind_a, uint8_t kind_b, uint8_t kind_c)
{
    for (int i = 0; i < MAX_VFX; i++)
    {
        if (!state.vfx[i].active)
            continue;
        uint8_t k = state.vfx[i].kind;
        if (k == kind_a || k == kind_b || k == kind_c)
            return true;
    }
    return false;
}

static bool has_active_potato_vfx(const GameState &state)
{
    return has_active_vfx_of(state, VFX_POTATO_SPIT, VFX_POTATO_SHOT_DIE, VFX_POTATO_PINK_DIE);
}

static bool has_active_onion_vfx(const GameState &state)
{
    return has_active_vfx_of(state, VFX_ONION_TEAR_DIE, VFX_ONION_PINK_DIE, VFX_ONION_PINK_DIE);
}

void step_level_phase_assets(SDL_Renderer *r, Assets &assets, const GameState &state)
{
    if (state.level_id == LEVEL_DEVIL)
    {
        devil_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_BLIMP)
    {
        blimp_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_SHMUP_TUTORIAL)
    {
        shmup_tutorial_paper_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_FLOWER)
    {
        flower_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_DJIMMI)
    {
        djimmi_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_BEE)
    {
        bee_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_TRAIN)
    {
        train_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_SALLY)
    {
        sally_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_PIRATE)
    {
        pirate_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_MOUSE)
    {
        mouse_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_MERMAID)
    {
        mermaid_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_ROBOT)
    {
        robot_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_CIRCUS)
    {
        circus_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_MOUNTAIN)
    {
        mountain_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_FUNHOUSE)
    {
        funhouse_assets_step(r, assets, state);
        return;
    }
    if (state.level_id == LEVEL_HARBOUR)
    {
        harbour_assets_step(r, assets, state);
        return;
    }
    if (state.level_id != LEVEL_VEGGIES)
        return;
    if (state.enemy.phase == 0 && state.enemy.anim_id == 5 && state.difficulty == 0)
    {
        // Simple: sin cebolla, la papa da paso directo a la zanahoria
        if (!g_phase_loaded[2])
        {
            start_preloader(2, CARROT_ATLAS_PAGES, "assets/carrot_atlas_%d.png");
            upload_next_pages(r, assets.carrot, CARROT_ATLAS_PAGES, 1, CARROT_ATLAS);
            if (g_loader.uploaded_count >= CARROT_ATLAS_PAGES)
            {
                stop_preloader();
                g_phase_loaded[2] = true;
            }
        }
    }
    else if (state.enemy.phase == 0 && state.enemy.anim_id == 5)
    {
        if (!g_phase_loaded[1])
        {
            start_preloader(1, ONION_ATLAS_PAGES, "assets/onion_atlas_%d.png");
            upload_next_pages(r, assets.onion, ONION_ATLAS_PAGES, 1, ONION_ATLAS);
            if (g_loader.uploaded_count >= ONION_ATLAS_PAGES)
            {
                stop_preloader();
                g_phase_loaded[1] = true;
            }
        }
    }
    else if (state.enemy.phase == 1)
    {
        finish_preload(r, 1, g_phase_loaded[1], assets.onion, ONION_ATLAS_PAGES, ONION_ATLAS);
        if (!has_active_enemy_bullet(state, 0) && !has_active_potato_vfx(state))
            free_atlas_staggered(assets.potato, POTATO_ATLAS_PAGES, 2);

        if (state.enemy.anim_id == 7 && !g_radish_loaded)
        {
            load_atlas_pages(r, assets.radish, RADISH_ATLAS_PAGES, RADISH_ATLAS);
            g_radish_loaded = true;
        }
        if ((state.enemy.anim_id == 5 || state.enemy.anim_id == 7) && !g_phase_loaded[2])
        {
            start_preloader(2, CARROT_ATLAS_PAGES, "assets/carrot_atlas_%d.png");
            upload_next_pages(r, assets.carrot, CARROT_ATLAS_PAGES, 1, CARROT_ATLAS);
            if (g_loader.uploaded_count >= CARROT_ATLAS_PAGES)
            {
                stop_preloader();
                g_phase_loaded[2] = true;
            }
        }
    }
    else if (state.enemy.phase >= 2)
    {
        finish_preload(r, 2, g_phase_loaded[2], assets.carrot, CARROT_ATLAS_PAGES, CARROT_ATLAS);
        // Simple salta la cebolla: la papa se libera aqui en vez de en la fase 1
        if (!has_active_enemy_bullet(state, 0) && !has_active_potato_vfx(state))
            free_atlas_staggered(assets.potato, POTATO_ATLAS_PAGES, 2);
        if (g_dirt_loaded)
        {
            free_atlas_staggered(assets.dirt, DIRT_ATLAS_PAGES, DIRT_ATLAS_PAGES);
            g_dirt_loaded = false;
        }
        // onion_atlas se descarga inmediatamente tras Cebolla incluso si el Rábano secreto sigue vivo
        if (!has_active_enemy_bullet(state, 1) && !has_active_onion_vfx(state))
            free_atlas_staggered(assets.onion, ONION_ATLAS_PAGES, 2);
        if (state.veggies.radish.active && !g_radish_loaded)
        {
            load_atlas_pages(r, assets.radish, RADISH_ATLAS_PAGES, RADISH_ATLAS);
            g_radish_loaded = true;
        }
        else if (!state.veggies.radish.active && !has_active_radish_vfx(state) && g_radish_loaded)
        {
            free_atlas_staggered(assets.radish, RADISH_ATLAS_PAGES, RADISH_ATLAS_PAGES);
            g_radish_loaded = false;
        }
    }
}

void reload_retry_assets(SDL_Renderer *r, Assets &assets)
{
    stop_preloader();
    free_atlas_staggered(assets.end_pages, END_ATLAS_PAGES, END_ATLAS_PAGES);
    free_sprite(assets.death_card_extra);
    free_atlas_staggered(assets.winscreen_atlas, WINSCREEN_ATLAS_PAGES, WINSCREEN_ATLAS_PAGES);
    free_sprite(assets.winscreen_bg);
    free_sprite(assets.defeat_background);
    assets.defeat_background_captured = false;
    g_end_loaded = false;
    if (g_loaded_level == LEVEL_FLOWER)
    {
        flower_assets_initial(r, assets);
        g_flower_loaded = true;
        return;
    }
    if (g_loaded_level == LEVEL_FROGS)
    {
        free_atlas_staggered(assets.frogs_morph, FROGS_MORPH_ATLAS_PAGES, FROGS_MORPH_ATLAS_PAGES);
        g_frogs_morph_loaded = false;
        load_atlas_pages(r, assets.frogs, FROGS_ATLAS_PAGES, FROGS_ATLAS);
        g_frogs_main_loaded = true;
        return;
    }
    if (g_loaded_level == LEVEL_DEVIL)
    {
        devil_assets_initial(r, assets);
        g_devil_p3_loaded = false;
        return;
    }
    if (g_loaded_level == LEVEL_BLIMP)
    {
        blimp_assets_initial(r, assets);
        return;
    }
    if ((g_loaded_level >= LEVEL_CLOWN && g_loaded_level <= LEVEL_GRIM) || g_loaded_level == LEVEL_BEE || g_loaded_level == LEVEL_PIRATE ||
        g_loaded_level == LEVEL_MOUSE || g_loaded_level == LEVEL_MERMAID || g_loaded_level == LEVEL_SALLY || g_loaded_level == LEVEL_TRAIN || (g_loaded_level >= LEVEL_CIRCUS && g_loaded_level <= LEVEL_HARBOUR))
        return;
    if (g_loaded_level == LEVEL_KING_DICE) // el palacio: palace_assets_load pone las del nivel
        return;
    if (g_loaded_level == LEVEL_SLIME || level_is_mausoleum(g_loaded_level))
        return;
    free_atlas_staggered(assets.onion, ONION_ATLAS_PAGES, ONION_ATLAS_PAGES);
    free_atlas_staggered(assets.carrot, CARROT_ATLAS_PAGES, CARROT_ATLAS_PAGES);
    free_atlas_staggered(assets.dirt, DIRT_ATLAS_PAGES, DIRT_ATLAS_PAGES);
    free_atlas_staggered(assets.radish, RADISH_ATLAS_PAGES, RADISH_ATLAS_PAGES);
    load_atlas_pages(r, assets.potato, POTATO_ATLAS_PAGES, POTATO_ATLAS);
    load_atlas_pages(r, assets.dirt, DIRT_ATLAS_PAGES, DIRT_ATLAS);
    g_phase_loaded[0] = true;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = true;
    g_radish_loaded = false;
}

Assets load_isle2_assets(SDL_Renderer *r, uint8_t level, bool mugman)
{
    Assets a = {};
    if (level == LEVEL_DJIMMI || level == LEVEL_WALLY || level == LEVEL_MERMAID || level == LEVEL_ROBOT || level == LEVEL_CUSTOM) // niveles de avion
        a = load_blimp_assets(r, mugman);
    else
    {
        load_atlas_pages(r, a.cuphead, CUPHEAD_ATLAS_PAGES, CUPHEAD_ATLAS, mugman);
        a.hud = load_sprite(r, "assets/hud_atlas.png");
        load_atlas_pages(r, a.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS);
        load_atlas_pages(r, a.ui, UI_ATLAS_PAGES, UI_ATLAS);
        a.film_grain = load_film_grain(r);
    }
    switch (level)
    {
    case LEVEL_CLOWN:
        load_atlas_pages(r, a.isle2, clown_art::pages, atlas_spec("assets/clown_atlas_%d.png", clown_art::frames));
        load_atlas_pages(r, a.isle2_bg, clown_bg::pages, atlas_spec("assets/clown_bg_atlas_%d.png", clown_bg::frames));
        break;
    case LEVEL_BARONESS:
        load_atlas_pages(r, a.isle2, baroness_art::pages, atlas_spec("assets/baroness_atlas_%d.png", baroness_art::frames));
        load_atlas_pages(r, a.isle2_bg, baroness_bg::pages, atlas_spec("assets/baroness_bg_atlas_%d.png", baroness_bg::frames));
        break;
    case LEVEL_GRIM:
        load_atlas_pages(r, a.isle2, grim_art::pages, atlas_spec("assets/grim_atlas_%d.png", grim_art::frames));
        load_atlas_pages(r, a.isle2_bg, grim_bg::pages, atlas_spec("assets/grim_bg_atlas_%d.png", grim_bg::frames));
        break;
    case LEVEL_DJIMMI:
        djimmi_assets_initial(r, a);
        load_atlas_pages(r, a.isle2_bg, djimmi_bg::pages, atlas_spec("assets/djimmi_bg_atlas_%d.png", djimmi_bg::frames));
        break;
    case LEVEL_WALLY:
        load_atlas_pages(r, a.isle2, wally_art::pages, atlas_spec("assets/wally_atlas_%d.png", wally_art::frames));
        load_atlas_pages(r, a.isle2_bg, wally_bg::pages, atlas_spec("assets/wally_bg_atlas_%d.png", wally_bg::frames));
        break;
    case LEVEL_CUSTOM: // un nivel custom de avion: el humo, las bombas y las chispas del avion estan en las hojas de Wally
        load_atlas_pages(r, a.isle2, wally_art::pages, atlas_spec("assets/wally_atlas_%d.png", wally_art::frames));
        break;
    case LEVEL_BEE:
        bee_assets_initial(r, a);
        break;
    case LEVEL_SALLY:
        sally_assets_initial(r, a);
        break;
    case LEVEL_TRAIN:
        train_assets_initial(r, a);
        break;
    case LEVEL_PIRATE:
        pirate_assets_initial(r, a);
        break;
    case LEVEL_MOUSE:
        mouse_assets_initial(r, a);
        break;
    case LEVEL_MERMAID:
        mermaid_assets_initial(r, a);
        break;
    case LEVEL_ROBOT:
        robot_assets_initial(r, a);
        break;
    case LEVEL_CIRCUS:
        load_atlas_pages(r, a.rg_ui, RG_UI_ATLAS_PAGES, RG_UI_ATLAS);
        circus_assets_initial(r, a);
        break;
    case LEVEL_MOUNTAIN:
        load_atlas_pages(r, a.rg_ui, RG_UI_ATLAS_PAGES, RG_UI_ATLAS);
        mountain_assets_initial(r, a);
        break;
    case LEVEL_FUNHOUSE:
        load_atlas_pages(r, a.rg_ui, RG_UI_ATLAS_PAGES, RG_UI_ATLAS);
        funhouse_assets_initial(r, a);
        break;
    case LEVEL_HARBOUR:
        load_atlas_pages(r, a.rg_ui, RG_UI_ATLAS_PAGES, RG_UI_ATLAS);
        harbour_assets_initial(r, a);
        break;
    case LEVEL_MAUSOLEUM:
    case LEVEL_MAUSOLEUM_2:
    case LEVEL_MAUSOLEUM_3:
        mausoleum_assets_initial(r, mausoleum_isle(level));
        break;
    default: break;
    }
    g_loaded_level = level;
    g_end_loaded = false;
    return a;
}

Assets load_blimp_assets(SDL_Renderer *r, bool mugman_palette)
{
    Assets assets = {};
    load_atlas_pages(r, assets.cuphead, CUPHEAD_ATLAS_PAGES, CUPHEAD_ATLAS, mugman_palette);
    assets.hud = load_sprite(r, "assets/hud_atlas.png");
    load_atlas_pages(r, assets.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS);
    load_atlas_pages(r, assets.ui, UI_ATLAS_PAGES, UI_ATLAS);
    assets.film_grain = load_film_grain(r);
    blimp_assets_initial(r, assets);
    load_atlas_pages(r, assets.blimp_extra, BLIMP_EXTRA_ATLAS_PAGES, BLIMP_EXTRA_ATLAS);
    assets.plane_bomb = load_sprite(r, "assets/plane_bomb_atlas_0.png");
    g_phase_loaded[0] = false;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = false;
    g_radish_loaded = false;
    g_end_loaded = false;
    g_devil_p3_loaded = false;
    g_frogs_main_loaded = false;
    g_frogs_morph_loaded = false;
    g_flower_loaded = false;
    g_loaded_level = LEVEL_BLIMP;
    return assets;
}

void plane_sheets_load(SDL_Renderer *r, Assets &assets)
{
    blimp_assets_plane(r, assets);
    load_atlas_pages(r, assets.blimp_extra, BLIMP_EXTRA_ATLAS_PAGES, BLIMP_EXTRA_ATLAS);
}

void plane_sheets_free(Assets &assets)
{
    blimp_assets_reset(assets);
    free_atlas_staggered(assets.blimp_extra, BLIMP_EXTRA_ATLAS_PAGES, BLIMP_EXTRA_ATLAS_PAGES);
    free_sprite(assets.plane_bomb);
}

// Forest Follies: por ahora se carga todo al entrar (18 paginas de decorado y 15 de enemigos). Pendiente: cargar por
// tramos segun la camara (las paginas no estan agrupadas por zona todavia).
Assets load_forest_assets(SDL_Renderer *r, bool mugman_palette)
{
    Assets assets = {};
    load_atlas_pages(r, assets.cuphead, CUPHEAD_ATLAS_PAGES, CUPHEAD_ATLAS, mugman_palette);
    assets.hud = load_sprite(r, "assets/hud_atlas.png");
    load_atlas_pages(r, assets.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS);
    load_atlas_pages(r, assets.ui, UI_ATLAS_PAGES, UI_ATLAS);
    assets.film_grain = load_film_grain(r);
    load_atlas_pages(r, assets.forest, FOREST_ATLAS_PAGES, FOREST_ATLAS);
    load_atlas_pages(r, assets.forest_en, FOREST_EN_ATLAS_PAGES, FOREST_EN_ATLAS);
    load_atlas_pages(r, assets.rg_ui, RG_UI_ATLAS_PAGES, RG_UI_ATLAS);
    g_phase_loaded[0] = false;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = false;
    g_radish_loaded = false;
    g_end_loaded = false;
    g_devil_p3_loaded = false;
    g_frogs_main_loaded = false;
    g_frogs_morph_loaded = false;
    g_flower_loaded = false;
    g_loaded_level = LEVEL_FOREST;
    return assets;
}

// Treetop Trouble: como Forest Follies, todo al entrar (decorado y enemigos); el reparto por tramos queda para la
// optimizacion de memoria.
Assets load_tree_assets(SDL_Renderer *r, bool mugman_palette)
{
    Assets assets = {};
    load_atlas_pages(r, assets.cuphead, CUPHEAD_ATLAS_PAGES, CUPHEAD_ATLAS, mugman_palette);
    assets.hud = load_sprite(r, "assets/hud_atlas.png");
    load_atlas_pages(r, assets.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS);
    load_atlas_pages(r, assets.ui, UI_ATLAS_PAGES, UI_ATLAS);
    assets.film_grain = load_film_grain(r);
    load_atlas_pages(r, assets.tree, TREE_ATLAS_PAGES, TREE_ATLAS);
    load_atlas_pages(r, assets.tree_en, TREE_EN_ATLAS_PAGES, TREE_EN_ATLAS);
    load_atlas_pages(r, assets.rg_ui, RG_UI_ATLAS_PAGES, RG_UI_ATLAS);
    g_phase_loaded[0] = false;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = false;
    g_radish_loaded = false;
    g_end_loaded = false;
    g_devil_p3_loaded = false;
    g_frogs_main_loaded = false;
    g_frogs_morph_loaded = false;
    g_flower_loaded = false;
    g_loaded_level = LEVEL_TREE;
    return assets;
}

void free_level_assets(Assets &assets)
{
    stop_preloader();
    djimmi_assets_reset(assets);
    bee_assets_reset(assets);
    sally_assets_reset(assets);
    pirate_assets_reset(assets);
    mouse_assets_reset(assets);
    mermaid_assets_reset(assets);
    robot_assets_reset(assets);
    train_assets_reset(assets);
    circus_assets_reset(assets);
    mountain_assets_reset(assets);
    funhouse_assets_reset(assets);
    harbour_assets_reset(assets);
    mausoleum_assets_reset();
    if (g_loaded_level == LEVEL_KING_DICE)
        palace_assets_free(assets);
    jpeg_loop_close(assets.isle2_loop);
    free_atlas_staggered(assets.isle2, 64, 64);
    free_atlas_staggered(assets.isle2_bg, 32, 32);
    free_atlas_staggered(assets.cuphead, CUPHEAD_ATLAS_PAGES + 1, CUPHEAD_ATLAS_PAGES + 1);
    free_sprite(assets.hud);
    free_sprite(assets.veggies_bg);
    free_atlas_staggered(assets.potato, POTATO_ATLAS_PAGES, POTATO_ATLAS_PAGES);
    free_atlas_staggered(assets.onion, ONION_ATLAS_PAGES, ONION_ATLAS_PAGES);
    free_atlas_staggered(assets.carrot, CARROT_ATLAS_PAGES, CARROT_ATLAS_PAGES);
    free_atlas_staggered(assets.dirt, DIRT_ATLAS_PAGES, DIRT_ATLAS_PAGES);
    free_atlas_staggered(assets.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS_PAGES);
    free_atlas_staggered(assets.radish, RADISH_ATLAS_PAGES, RADISH_ATLAS_PAGES);
    free_atlas_staggered(assets.ui, UI_ATLAS_PAGES, UI_ATLAS_PAGES);
    free_atlas_staggered(assets.end_pages, END_ATLAS_PAGES, END_ATLAS_PAGES);
    free_atlas_staggered(assets.devil_bg, DEVIL_BG_ATLAS_PAGES, DEVIL_BG_ATLAS_PAGES);
    free_atlas_staggered(assets.devil_p1, DEVIL_P1_ATLAS_PAGES, DEVIL_P1_ATLAS_PAGES);
    devil_assets_reset(assets);
    free_atlas_staggered(assets.slime, SLIME_ATLAS_PAGES, SLIME_ATLAS_PAGES);
    free_atlas_staggered(assets.slime_bg, SLIME_BG_ATLAS_PAGES, SLIME_BG_ATLAS_PAGES);
    slime_rays_free();
    free_atlas_staggered(assets.frogs, FROGS_ATLAS_PAGES, FROGS_ATLAS_PAGES);
    free_atlas_staggered(assets.frogs_morph, FROGS_MORPH_ATLAS_PAGES, FROGS_MORPH_ATLAS_PAGES);
    free_atlas_staggered(assets.frogs_bg, FROGS_BG_ATLAS_PAGES, FROGS_BG_ATLAS_PAGES);
    free_sprite(assets.frogs_slot);
    free_sprite(assets.frogs_slot_flash);
    flower_assets_reset(assets);
    free_atlas_staggered(assets.flower_puff, FLOWER_PUFF_ATLAS_PAGES, FLOWER_PUFF_ATLAS_PAGES);
    blimp_assets_reset(assets);
    free_atlas_staggered(assets.blimp_extra, BLIMP_EXTRA_ATLAS_PAGES, BLIMP_EXTRA_ATLAS_PAGES);
    free_sprite(assets.plane_bomb);
    free_atlas_staggered(assets.forest, FOREST_ATLAS_PAGES, FOREST_ATLAS_PAGES);
    free_atlas_staggered(assets.forest_en, FOREST_EN_ATLAS_PAGES, FOREST_EN_ATLAS_PAGES);
    free_atlas_staggered(assets.tree, TREE_ATLAS_PAGES, TREE_ATLAS_PAGES);
    free_atlas_staggered(assets.tree_en, TREE_EN_ATLAS_PAGES, TREE_EN_ATLAS_PAGES);
    free_atlas_staggered(assets.rg_ui, RG_UI_ATLAS_PAGES, RG_UI_ATLAS_PAGES);
    g_flower_loaded = false;
    g_frogs_main_loaded = false;
    g_frogs_morph_loaded = false;
    free_atlas_staggered(assets.winscreen_atlas, WINSCREEN_ATLAS_PAGES, WINSCREEN_ATLAS_PAGES);
    free_sprite(assets.death_card_extra);
    free_sprite(assets.winscreen_bg);
    free_sprite(assets.defeat_background);
    assets.defeat_background_captured = false;
    free_sprite(assets.film_grain);
    g_phase_loaded[0] = false;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = false;
    g_radish_loaded = false;
    g_end_loaded = false;
    g_devil_p3_loaded = false;
}
