#include "assets.h"
#include "slime_rays.h"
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
static constexpr auto SLIME_ATLAS = atlas_spec("assets/slime_atlas_%d.png", SLIME_FRAMES);
static constexpr auto SLIME_BG_ATLAS = atlas_spec("assets/slime_bg_atlas_%d.png", SLIME_BG_FRAMES);
static constexpr auto FROGS_ATLAS = atlas_spec("assets/frogs_atlas_%d.png", FROGS_FRAMES);
static constexpr auto FROGS_MORPH_ATLAS = atlas_spec("assets/frogs_morph_atlas_%d.png", FROGS_MORPH_FRAMES);
static constexpr auto FROGS_BG_ATLAS = atlas_spec("assets/frogs_bg_atlas_%d.png", FROGS_BG_FRAMES);
static constexpr auto FLOWER_ATLAS = atlas_spec("assets/flower_atlas_%d.png", FLOWER_FRAMES);
static constexpr auto BLIMP_ATLAS = atlas_spec("assets/blimp_atlas_%d.png", BLIMP_FRAMES);
static constexpr auto BLIMP_EXTRA_ATLAS = atlas_spec("assets/blimp_extra_atlas_%d.png", BLIMP_EXTRA_FRAMES);
static bool g_flower_loaded = false;
static bool g_frogs_morph_loaded = false;
static bool g_frogs_main_loaded = false;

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

static void upload_next_raw_pages(SDL_Renderer *r, Sprite *dst, int count, int max_per_frame)
{
    int uploaded = 0;
    while (g_loader.uploaded_count < count && uploaded < max_per_frame)
    {
        int i = g_loader.uploaded_count;
        if (!g_loader.pages[i].ready.load(std::memory_order_acquire))
            break;
        if (!dst[i].tex && g_loader.pages[i].pixels)
        {
            dst[i] = create_texture_from_rgba(
                r, g_loader.pages[i].pixels, g_loader.pages[i].w, g_loader.pages[i].h, SDL_BLENDMODE_BLEND);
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
        else if (mugman)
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
    load_atlas_pages(r, assets.flower, FLOWER_ATLAS_PAGES, FLOWER_ATLAS);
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
    return assets;
}

void step_frogs_assets(SDL_Renderer *r, Assets &assets, const GameState &state)
{
    if (state.level_id != LEVEL_FROGS)
        return;
    FrogsView v;
    if (!frogs_view(&state, &v))
        return;
    // La maquina se necesita desde que las ranas empiezan a transformarse (state == Morph).
    if (v.state == 2 && !g_frogs_morph_loaded)
    {
        load_atlas_pages(r, assets.frogs_morph, FROGS_MORPH_ATLAS_PAGES, FROGS_MORPH_ATLAS);
        g_frogs_morph_loaded = true;
    }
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
    free_sprite(assets.winscreen_bg);
    free_sprite(assets.defeat_background);
    assets.defeat_background_captured = false;
    g_end_loaded = false;
    if (assets.flower[0].tex != nullptr || g_flower_loaded)
    {
        // Cagney Carnation: vuelve a cargar las paginas que faltan.
        char path[64];
        for (int i = 0; i < FLOWER_ATLAS_PAGES; i++)
        {
            if (!assets.flower[i].tex)
            {
                std::snprintf(path, sizeof(path), "assets/flower_atlas_%d.png", i);
                assets.flower[i] = load_sprite(r, path);
            }
        }
        g_flower_loaded = true;
        return;
    }
    if (assets.frogs_bg[0].tex != nullptr)
    {
        // Ribby & Croaks: vuelve a empezar con las ranas; la maquina se recarga al transformarse.
        free_atlas_staggered(assets.frogs_morph, FROGS_MORPH_ATLAS_PAGES, FROGS_MORPH_ATLAS_PAGES);
        g_frogs_morph_loaded = false;
        char path[64];
        for (int i = 0; i < FROGS_ATLAS_PAGES; i++)
        {
            if (!assets.frogs[i].tex)
            {
                std::snprintf(path, sizeof(path), "assets/frogs_atlas_%d.png", i);
                assets.frogs[i] = load_sprite(r, path);
            }
        }
        g_frogs_main_loaded = true;
        return;
    }
    if (assets.devil_bg[0].tex != nullptr)
    {
        devil_assets_initial(r, assets);
        g_devil_p3_loaded = false;
        return;
    }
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

Assets load_blimp_assets(SDL_Renderer *r, bool mugman_palette)
{
    Assets assets = {};
    load_atlas_pages(r, assets.cuphead, CUPHEAD_ATLAS_PAGES, CUPHEAD_ATLAS, mugman_palette);
    assets.hud = load_sprite(r, "assets/hud_atlas.png");
    load_atlas_pages(r, assets.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS);
    load_atlas_pages(r, assets.ui, UI_ATLAS_PAGES, UI_ATLAS);
    assets.film_grain = load_film_grain(r);
    load_atlas_pages(r, assets.blimp, BLIMP_ATLAS_PAGES, BLIMP_ATLAS);
    load_atlas_pages(r, assets.blimp_extra, BLIMP_EXTRA_ATLAS_PAGES, BLIMP_EXTRA_ATLAS);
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
    return assets;
}

void free_level_assets(Assets &assets)
{
    stop_preloader();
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
    free_atlas_staggered(assets.flower, FLOWER_ATLAS_PAGES, FLOWER_ATLAS_PAGES);
    free_atlas_staggered(assets.blimp, BLIMP_ATLAS_PAGES, BLIMP_ATLAS_PAGES);
    free_atlas_staggered(assets.blimp_extra, BLIMP_EXTRA_ATLAS_PAGES, BLIMP_EXTRA_ATLAS_PAGES);
    g_flower_loaded = false;
    g_frogs_main_loaded = false;
    g_frogs_morph_loaded = false;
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
