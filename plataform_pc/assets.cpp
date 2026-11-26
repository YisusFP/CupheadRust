#include "assets.h"
#include <atomic>
#include <cstdio>
#include <thread>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

static const int MAX_PRELOAD_PAGES = 24;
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

static Sprite create_texture_from_rgba(SDL_Renderer *r, unsigned char *pixels, int w, int h, SDL_BlendMode blend)
{
    Sprite s = {nullptr, 0, 0};
    if (!pixels)
        return s;
    SDL_Surface *surf = SDL_CreateRGBSurfaceFrom(
        pixels, w, h, 32, w * 4, 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000);
    SDL_Texture *tex = surf ? SDL_CreateTextureFromSurface(r, surf) : nullptr;
    if (surf)
        SDL_FreeSurface(surf);
    stbi_image_free(pixels);
    if (!tex)
        return s;
    SDL_SetTextureBlendMode(tex, blend);
    return {tex, w, h};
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

static void upload_next_pages(SDL_Renderer *r, Sprite *dst, int count, int max_per_frame)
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

static void load_atlas_pages(SDL_Renderer *r, Sprite *pages, int count, const char *pattern)
{
    char path[64];
    for (int i = 0; i < count; i++)
    {
        if (pages[i].tex)
            continue;
        std::snprintf(path, sizeof(path), pattern, i);
        pages[i] = load_sprite(r, path);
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

static void finish_preload(SDL_Renderer *r, int target_id, bool &loaded_flag, Sprite *dst, int count, const char *pattern)
{
    if (loaded_flag)
        return;
    if (g_loader.target_phase == target_id)
    {
        if (g_loader.worker.joinable())
            g_loader.worker.join();
        upload_next_pages(r, dst, count, count);
        stop_preloader();
    }
    load_atlas_pages(r, dst, count, pattern);
    loaded_flag = true;
}

Sprite load_sprite(SDL_Renderer *r, const char *path, SDL_BlendMode blend)
{
    int w = 0, h = 0, ch = 0;
    unsigned char *pixels = stbi_load(path, &w, &h, &ch, 4);
    if (!pixels)
        std::fprintf(stderr, "No se pudo cargar %s: %s\n", path, stbi_failure_reason());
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

Assets load_level_assets(SDL_Renderer *r)
{
    Assets assets = {};
    load_atlas_pages(r, assets.cuphead, CUPHEAD_ATLAS_PAGES, "assets/cuphead_atlas_%d.png");
    assets.hud = load_sprite(r, "assets/hud_atlas.png");
    assets.sky = load_sprite(r, "assets/veggies_sky.png", SDL_BLENDMODE_NONE);
    assets.far_bg = load_sprite(r, "assets/veggies_far.png");
    assets.bg = load_sprite(r, "assets/veggies_bg.png");
    assets.mid = load_sprite(r, "assets/veggies_mid.png");
    assets.fg = load_sprite(r, "assets/veggies_fg.png");
    load_atlas_pages(r, assets.potato, POTATO_ATLAS_PAGES, "assets/potato_atlas_%d.png");
    load_atlas_pages(r, assets.dirt, DIRT_ATLAS_PAGES, "assets/dirt_atlas_%d.png");
    load_atlas_pages(r, assets.explo, EXPLO_ATLAS_PAGES, "assets/explo_atlas_%d.png");
    load_atlas_pages(r, assets.ui, UI_ATLAS_PAGES, "assets/ui_atlas_%d.png");
    g_phase_loaded[0] = true;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = true;
    g_radish_loaded = false;
    return assets;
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
    if (state.enemy.phase == 0 && state.enemy.anim_id == 5)
    {
        if (!g_phase_loaded[1])
        {
            start_preloader(1, ONION_ATLAS_PAGES, "assets/onion_atlas_%d.png");
            upload_next_pages(r, assets.onion, ONION_ATLAS_PAGES, 1);
            if (g_loader.uploaded_count >= ONION_ATLAS_PAGES)
            {
                stop_preloader();
                g_phase_loaded[1] = true;
            }
        }
    }
    else if (state.enemy.phase == 1)
    {
        finish_preload(r, 1, g_phase_loaded[1], assets.onion, ONION_ATLAS_PAGES, "assets/onion_atlas_%d.png");
        if (!has_active_enemy_bullet(state, 0) && !has_active_potato_vfx(state))
            free_atlas_staggered(assets.potato, POTATO_ATLAS_PAGES, 2);

        if (state.enemy.anim_id == 7 && !g_radish_loaded)
        {
            load_atlas_pages(r, assets.radish, RADISH_ATLAS_PAGES, "assets/radish_atlas_%d.png");
            g_radish_loaded = true;
        }
        if ((state.enemy.anim_id == 5 || state.enemy.anim_id == 7) && !g_phase_loaded[2])
        {
            start_preloader(2, CARROT_ATLAS_PAGES, "assets/carrot_atlas_%d.png");
            upload_next_pages(r, assets.carrot, CARROT_ATLAS_PAGES, 1);
            if (g_loader.uploaded_count >= CARROT_ATLAS_PAGES)
            {
                stop_preloader();
                g_phase_loaded[2] = true;
            }
        }
    }
    else if (state.enemy.phase >= 2)
    {
        finish_preload(r, 2, g_phase_loaded[2], assets.carrot, CARROT_ATLAS_PAGES, "assets/carrot_atlas_%d.png");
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
            load_atlas_pages(r, assets.radish, RADISH_ATLAS_PAGES, "assets/radish_atlas_%d.png");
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
    free_atlas_staggered(assets.onion, ONION_ATLAS_PAGES, ONION_ATLAS_PAGES);
    free_atlas_staggered(assets.carrot, CARROT_ATLAS_PAGES, CARROT_ATLAS_PAGES);
    free_atlas_staggered(assets.dirt, DIRT_ATLAS_PAGES, DIRT_ATLAS_PAGES);
    free_atlas_staggered(assets.radish, RADISH_ATLAS_PAGES, RADISH_ATLAS_PAGES);
    load_atlas_pages(r, assets.potato, POTATO_ATLAS_PAGES, "assets/potato_atlas_%d.png");
    load_atlas_pages(r, assets.dirt, DIRT_ATLAS_PAGES, "assets/dirt_atlas_%d.png");
    g_phase_loaded[0] = true;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = true;
    g_radish_loaded = false;
}

void free_level_assets(Assets &assets)
{
    stop_preloader();
    free_atlas_staggered(assets.cuphead, CUPHEAD_ATLAS_PAGES, CUPHEAD_ATLAS_PAGES);
    free_sprite(assets.hud);
    free_sprite(assets.sky);
    free_sprite(assets.far_bg);
    free_sprite(assets.bg);
    free_sprite(assets.mid);
    free_sprite(assets.fg);
    free_atlas_staggered(assets.potato, POTATO_ATLAS_PAGES, POTATO_ATLAS_PAGES);
    free_atlas_staggered(assets.onion, ONION_ATLAS_PAGES, ONION_ATLAS_PAGES);
    free_atlas_staggered(assets.carrot, CARROT_ATLAS_PAGES, CARROT_ATLAS_PAGES);
    free_atlas_staggered(assets.dirt, DIRT_ATLAS_PAGES, DIRT_ATLAS_PAGES);
    free_atlas_staggered(assets.explo, EXPLO_ATLAS_PAGES, EXPLO_ATLAS_PAGES);
    free_atlas_staggered(assets.radish, RADISH_ATLAS_PAGES, RADISH_ATLAS_PAGES);
    free_atlas_staggered(assets.ui, UI_ATLAS_PAGES, UI_ATLAS_PAGES);
    g_phase_loaded[0] = false;
    g_phase_loaded[1] = false;
    g_phase_loaded[2] = false;
    g_dirt_loaded = false;
    g_radish_loaded = false;
}
