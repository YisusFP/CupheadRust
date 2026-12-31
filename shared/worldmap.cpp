#include "worldmap.h"
#include "lang.h"
#include "equip_menu.h"
#include "equip_atlas.h"
#ifdef __PSP__
#include "../equip_native.h" // platforms/psp
#endif
#include "menu_profile.h"
#include "worldmap_depth.h"
#ifndef __PSP__
#include "map_mugman_atlas.h"
#endif
#include "render.h"
#include "render_anim.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#ifdef __PSP__
extern const SpriteFrame *w1_nat_ent_frames();
extern const SpriteFrame *w1_nat_obs_frames();
extern const uint16_t *w1_nat_wat_starts();
extern const uint16_t *w1_nat_wat_counts();
extern const SpriteFrame *w1_nat_wat_cells();
extern void w1_nat_set_scale(Sprite *pages, int n);
static inline const SpriteFrame *w1_ent_frames() { return w1_nat_ent_frames(); }
static inline const SpriteFrame *w1_obs_frames() { return w1_nat_obs_frames(); }
#else
static inline const SpriteFrame *w1_ent_frames() { return W1_ENT_FRAMES; }
static inline const SpriteFrame *w1_obs_frames() { return W1_OBS_FRAMES; }
#endif

static inline float map_to_screen_x(const MapState &ms, float wx)
{
    return (wx - ms.cam_x) * MAP_PX_PER_UNIT + 640.0f;
}

static inline float map_to_screen_y(const MapState &ms, float wy)
{
    return 360.0f - (wy - ms.cam_y) * MAP_PX_PER_UNIT;
}

// Se puede repetir con el mapa abierto: el idioma tambien cambia desde la pausa.
void worldmap_load_titles(SDL_Renderer *r, WorldMapAssets &assets)
{
    // La tabla de textos da el nombre de la imagen en cada idioma.
    static const char *const TITLES[MAP_CARD_TITLES] = {
        "title_botanic", "title_ruse", "title_frogs", "title_blimp", "title_flower",
        "title_w2_baroness", "title_w2_genie", "title_w2_clown", "title_w2_dragon", "title_w2_bird",
        "title_w3_bee", "title_w3_pirate", "title_w3_sally", "title_w3_mouse", "title_w3_robot", "title_w3_mermaid", "title_w3_train",
        "title_w4_king_dice", "title_w4_devil"};
    static const int FIRST[5] = {0, 5, 10, 17, MAP_CARD_TITLES}; // donde empiezan los de cada mapa
    const int first = FIRST[assets.world - 1], last = FIRST[assets.world];
    for (int i = 0; i < MAP_CARD_TITLES; ++i)
        if (i < first || i >= last)
            free_sprite(assets.card_title[i]);
    for (int i = first; i < last; ++i)
    {
        char path[64];
        std::snprintf(path, sizeof(path), "assets/map_ui/%s.png", tr(TITLES[i]));
        free_sprite(assets.card_title[i]);
        assets.card_title[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    assets.card_title_language = tr(TITLES[first]) != TITLES[first] ? lang_current() : 0;
}

// Terreno, edificios y agua de una isla. Lo demas (tarjetas, letras, contratos) sirve para todas.
static void load_world(SDL_Renderer *r, WorldMapAssets &assets, uint8_t world)
{
    char path[96];
    assets.world = world;
#ifdef __PSP__
    if (world == 4) // El terreno va en las mismas hojas (pack_world4_native.py).
    {
        for (int i = 0; i < worldmap_isle_pages(world); ++i)
        {
            std::snprintf(path, sizeof(path), "assets/w4_nat_atlas_%d.png", i);
            assets.isle_pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
        }
        return;
    }
#endif
    if (world != 1)
    {
        for (int i = 0; i < worldmap_isle_tiles(world); ++i)
        {
            std::snprintf(path, sizeof(path), "assets/map_w%d_base_%d.png", world, i);
            assets.isle_base[i] = load_sprite(r, path, SDL_BLENDMODE_NONE);
        }
        for (int i = 0; i < worldmap_isle_pages(world); ++i)
        {
            std::snprintf(path, sizeof(path), "assets/map_w%d_atlas_%d.png", world, i);
            assets.isle_pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
        }
        return;
    }
    for (int i = 0; i < MAP_TILE_COUNT; i++)
    {
#ifdef __PSP__
        std::snprintf(path, sizeof(path), "assets/map_w1_nat_base_%d.png", i);
        assets.base_tiles[i] = load_sprite(r, path, SDL_BLENDMODE_NONE);
        std::snprintf(path, sizeof(path), "assets/map_w1_nat_top_%d.png", i);
        assets.top_tiles[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
#else
        std::snprintf(path, sizeof(path), "assets/map_w1_base_%d.png", i);
        assets.base_tiles[i] = load_sprite(r, path, SDL_BLENDMODE_NONE);
        std::snprintf(path, sizeof(path), "assets/map_w1_top_%d.png", i);
        assets.top_tiles[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
#endif
    }
    for (int i = 0; i < W1_ENT_PAGES; i++)
    {
#ifdef __PSP__
        std::snprintf(path, sizeof(path), "assets/w1_ent_nat_atlas_%d.png", i);
#else
        std::snprintf(path, sizeof(path), "assets/world1_sprites/w1_entities_atlas_%d.png", i);
#endif
        assets.ent_pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    for (int i = 0; i < W1_WAT_PAGES; i++)
    {
#ifdef __PSP__
        std::snprintf(path, sizeof(path), "assets/w1_wat_nat_atlas_%d.png", i);
#else
        std::snprintf(path, sizeof(path), "assets/world1_sprites/w1_water_atlas_%d.png", i);
#endif
        assets.wat_pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
#ifdef __PSP__
    w1_nat_set_scale(assets.ent_pages, W1_ENT_PAGES);
    w1_nat_set_scale(assets.wat_pages, W1_WAT_PAGES);
#endif
}

static void free_world(WorldMapAssets &assets)
{
    for (int i = 0; i < MAP_TILE_COUNT; i++)
    {
        free_sprite(assets.base_tiles[i]);
        free_sprite(assets.top_tiles[i]);
    }
    for (int i = 0; i < W1_ENT_PAGES; i++)
        free_sprite(assets.ent_pages[i]);
    for (int i = 0; i < W1_WAT_PAGES; i++)
        free_sprite(assets.wat_pages[i]);
    for (Sprite &s : assets.isle_base)
        free_sprite(s);
    for (Sprite &s : assets.isle_pages)
        free_sprite(s);
}

// Cuphead o Mugman con su polvo. Sin la hoja de Mugman (y en PSP, que la cambia al dibujar), la de Cuphead repintada.
static void load_map_player(SDL_Renderer *r, WorldMapAssets &assets, bool mugman)
{
    assets.cuphead_is_mugman = mugman;
    assets.cuphead_frames = MAP_CUP_FRAMES;
#ifndef __PSP__
    if (mugman)
    {
        assets.cuphead = load_sprite(r, "assets/map_mugman_atlas.png", SDL_BLENDMODE_BLEND);
        if (assets.cuphead.tex)
        {
            assets.cuphead_frames = MAP_MM_FRAMES;
            return;
        }
    }
#endif
    assets.cuphead = load_sprite(r, "assets/map_cuphead_atlas.png", SDL_BLENDMODE_BLEND, mugman);
}

void worldmap_load_assets(SDL_Renderer *r, WorldMapAssets &assets, bool mugman_palette, uint8_t world)
{
    world = world >= 2 && world <= LAST_WORLD ? world : 1;
    if (assets.loaded)
    {
        if (assets.world != world)
        {
            free_world(assets);
            load_world(r, assets, world);
            worldmap_load_titles(r, assets);
        }
        if (assets.cuphead_is_mugman != mugman_palette)
        {
            free_sprite(assets.cuphead);
            load_map_player(r, assets, mugman_palette);
        }
        return;
    }
    char path[96];
    load_world(r, assets, world);
    for (int i = 0; i < W1_OBS_ATLAS_PAGES; i++)
    {
#ifdef __PSP__
        std::snprintf(path, sizeof(path), "assets/w1_obs_nat_atlas_%d.png", i);
#else
        std::snprintf(path, sizeof(path), "assets/world1_obstacles_atlas_%d.png", i);
#endif
        assets.obs_pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
#ifdef __PSP__
    w1_nat_set_scale(assets.obs_pages, W1_OBS_ATLAS_PAGES);
#endif
    load_map_player(r, assets, mugman_palette);
    assets.entry_font_pages[0] = load_sprite(r, "assets/end_atlas_0.png", SDL_BLENDMODE_BLEND);
    for (int i = 0; i < 4; i++)
    {
        std::snprintf(path, sizeof(path), "assets/map_ui/bubble_%03d.png", i + 1);
        assets.bubble[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    assets.bubble_stem = load_sprite(r, "assets/map_ui/bubble_stem.png", SDL_BLENDMODE_BLEND);
    assets.speech_box = load_sprite(r, "assets/map_ui/speech_bubble_box.png", SDL_BLENDMODE_BLEND);
    assets.speech_tail = load_sprite(r, "assets/map_ui/speech_bubble_tail.png", SDL_BLENDMODE_BLEND);
    assets.speech_arrow = load_sprite(r, "assets/map_ui/speech_bubble_arrow.png", SDL_BLENDMODE_BLEND);
    assets.glyph_box = load_sprite(r, "assets/map_ui/glyph_box.png", SDL_BLENDMODE_BLEND);
    assets.glyph_tail = load_sprite(r, "assets/map_ui/glyph_tail.png", SDL_BLENDMODE_BLEND);
    assets.sfx_card_move = load_wav("assets/audio/sfx_menu_move.wav");
    assets.sfx_card_confirm = load_wav("assets/audio/sfx_menu_confirm.wav");
    assets.sfx_card_back = load_wav("assets/audio/sfx_menu_back.wav");
    assets.card_bg = load_sprite(r, "assets/map_ui/card_bg.png", SDL_BLENDMODE_BLEND);
    assets.card_bg_general = load_sprite(r, "assets/map_ui/card_bg_general.png", SDL_BLENDMODE_BLEND);
    assets.card_in = load_sprite(r, "assets/map_ui/card_in.png", SDL_BLENDMODE_BLEND);
    assets.card_tilde = load_sprite(r, "assets/map_ui/card_tilde.png", SDL_BLENDMODE_BLEND);
    assets.card_legal = load_sprite(r, "assets/map_ui/card_legal.png", SDL_BLENDMODE_BLEND);
    assets.card_fader = load_sprite(r, "assets/map_ui/card_fader.png", SDL_BLENDMODE_BLEND);
#ifdef __PSP__
    static const char *const WORDS[MAP_CARD_WORDS] = {"difficulty", "simple", "regular", "expert", "confirm", "key"};
    for (int i = 0; i < MAP_CARD_WORDS; ++i)
    {
        std::snprintf(path, sizeof(path), "assets/map_ui/word_%s.png", WORDS[i]);
        assets.card_words[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
#endif
    assets.glyph_circle = load_sprite(r, "assets/map_ui/glyph_circle.png", SDL_BLENDMODE_BLEND);
    for (int i = 0; i < 3; i++)
    {
        std::snprintf(path, sizeof(path), "assets/map_ui/card_selector_%d.png", i);
        assets.card_selector[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    bmf_load(r, assets.fonts, BMF_MEMPHIS_MEDIUM);
    bmf_load(r, assets.fonts, BMF_VOGUE_EXTRABOLD);
    bmf_load(r, assets.fonts, BMF_FELIX_REGULAR);
    worldmap_load_titles(r, assets);
    for (int i = 0; i < 6; i++)
    {
        std::snprintf(path, sizeof(path), "assets/audio/sfx_map_step_%02d.wav", i + 1);
        assets.sfx_step[i] = load_wav(path);
    }
    assets.sfx_bridge_poof = load_wav("assets/audio/sfx_worldmap_bridge_poof.wav");
    assets.card_bg_platforming = load_sprite(r, "assets/map_ui/card_bg_platforming.png", SDL_BLENDMODE_BLEND);
    for (int i = 0; i < 5; i++)
    {
        std::snprintf(path, sizeof(path), "assets/map_ui/card_empty_slot_%d.png", i);
        assets.card_empty_slot[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    for (int i = 0; i < 16; i++)
    {
        std::snprintf(path, sizeof(path), "assets/map_ui/card_coin_%02d.png", i + 1);
        assets.card_coin[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    for (int i = 0; i < CONTRACT_SPR_ATLAS_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/contract_atlas_%d.png", i);
        assets.contract_pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    assets.sfx_contract_open = load_wav("assets/audio/sfx_soul_contract_open.wav");
    assets.sfx_contract_shimmer = load_wav("assets/audio/sfx_soul_contract_shimmer.wav");
    assets.sfx_notif_super_open = load_wav("assets/audio/sfx_worldmap_super_open.wav");
    assets.sfx_notif_super_loop = load_wav("assets/audio/sfx_worldmap_super_loop.wav");
    assets.sfx_notif_coin_open = load_wav("assets/audio/sfx_worldmap_coin_open.wav");
    assets.sfx_mausoleum_destr = load_wav("assets/audio/sfx_worldmap_mausoleum_destruction.wav");
    assets.loaded = true;
}

void worldmap_free_assets(WorldMapAssets &assets)
{
    if (!assets.loaded)
        return;
    free_world(assets);
    for (int i = 0; i < W1_OBS_ATLAS_PAGES; i++)
        free_sprite(assets.obs_pages[i]);
    free_sprite(assets.cuphead);
    free_sprite(assets.entry_font_pages[0]);
    for (int i = 0; i < 4; i++)
        free_sprite(assets.bubble[i]);
    free_sprite(assets.bubble_stem);
    free_sprite(assets.speech_box);
    free_sprite(assets.speech_tail);
    free_sprite(assets.speech_arrow);
    free_sprite(assets.glyph_box);
    free_sprite(assets.glyph_tail);
    free_wav(&assets.sfx_card_move);
    free_wav(&assets.sfx_card_confirm);
    free_wav(&assets.sfx_card_back);
    free_sprite(assets.card_bg);
    free_sprite(assets.card_bg_general);
    free_sprite(assets.card_in);
    free_sprite(assets.card_tilde);
    free_sprite(assets.card_legal);
    free_sprite(assets.card_fader);
    free_sprite(assets.glyph_circle);
    for (int i = 0; i < 3; i++)
        free_sprite(assets.card_selector[i]);
    bmf_free_all(assets.fonts);
    for (int i = 0; i < MAP_CARD_TITLES; i++)
        free_sprite(assets.card_title[i]);
    for (int i = 0; i < 6; i++)
        free_wav(&assets.sfx_step[i]);
    free_wav(&assets.sfx_bridge_poof);
    free_sprite(assets.card_bg_platforming);
    for (int i = 0; i < 5; i++)
        free_sprite(assets.card_empty_slot[i]);
    for (int i = 0; i < 16; i++)
        free_sprite(assets.card_coin[i]);
    for (int i = 0; i < CONTRACT_SPR_ATLAS_PAGES; i++)
        free_sprite(assets.contract_pages[i]);
    free_wav(&assets.sfx_contract_open);
    free_wav(&assets.sfx_contract_shimmer);
    free_wav(&assets.sfx_notif_super_open);
    free_wav(&assets.sfx_notif_super_loop);
    free_wav(&assets.sfx_notif_coin_open);
    free_wav(&assets.sfx_mausoleum_destr);
    assets.loaded = false;
}

static uint32_t g_map_step_idx = 0;

void worldmap_play_step_sfx(AudioEngine &audio, const WorldMapAssets &assets, const MapState &ms, float sfx_scale)
{
    if (!ms.step_sfx || !assets.loaded)
        return;
    const SoundClip &clip = assets.sfx_step[g_map_step_idx % 6];
    g_map_step_idx++;
    if (!clip.data)
        return;
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    audio_play_sfx_unlocked(&audio, &clip, 0.35f * sfx_scale, 1.0f);
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

static void draw_tile_grid(SDL_Renderer *r, const MapState &ms, const Sprite tiles[MAP_TILE_COUNT])
{
    float org_sx = map_to_screen_x(ms, MAP_ORG_X);
    float org_sy = map_to_screen_y(ms, MAP_ORG_Y);
    for (int idx = 0; idx < MAP_TILE_COUNT; idx++)
    {
        if (!tiles[idx].tex)
            continue;
        const SDL_Rect tr = map_tile_rect(idx);
        float x = org_sx + (float)tr.x;
        float y = org_sy + (float)tr.y;
        if (x + (float)tr.w < 0.0f || x > 1280.0f || y + (float)tr.h < 0.0f || y > 720.0f)
            continue;
        SDL_FRect dst = {x, y, (float)tr.w, (float)tr.h};
        SDL_RenderCopyF(r, tiles[idx].tex, nullptr, &dst);
    }
}

static void draw_water_animations(SDL_Renderer *r, const MapState &ms, const Sprite wat_pages[])
{
#ifdef __PSP__
    const uint16_t *starts = w1_nat_wat_starts();
    const uint16_t *counts = w1_nat_wat_counts();
    const SpriteFrame *cells = w1_nat_wat_cells();
    if (!starts || !counts || !cells)
        return;
    for (int i = 0; i < W1_WATER_COUNT; i++)
    {
        const W1WaterInstance &wi = W1_WATERS[i];
        const SpriteAnimDef &a = W1_WAT_ANIMS[wi.anim_id];
        int local = pick_anim_frame(a, ms.world_time, false);
        const int fi = W1_WAT_SEQ[a.start + local];
        const float ox0 = map_to_screen_x(ms, wi.wx);
        const float oy0 = map_to_screen_y(ms, wi.wy);
        const int s = starts[fi], c = counts[fi];
        for (int k = 0; k < c; ++k)
        {
            const SpriteFrame &f = cells[s + k];
            SDL_Texture *tex = wat_pages[f.page].tex;
            if (!tex)
                continue;
            const float sx = ox0 + (float)f.ox;
            const float sy = oy0 + (float)f.oy;
            if (sx + (float)f.w < -40.0f || sx > 1320.0f || sy + (float)f.h < -40.0f || sy > 760.0f)
                continue;
            const SDL_Rect src = {f.x, f.y, f.w, f.h};
            const SDL_FRect dst = {sx, sy, (float)f.w, (float)f.h};
            SDL_RenderCopyF(r, tex, &src, &dst);
        }
    }
#else
    for (int i = 0; i < W1_WATER_COUNT; i++)
    {
        const W1WaterInstance &wi = W1_WATERS[i];
        const SpriteAnimDef &a = W1_WAT_ANIMS[wi.anim_id];
        int local = pick_anim_frame(a, ms.world_time, false);
        const W1WatFrame &f = W1_WAT_FRAMES[W1_WAT_SEQ[a.start + local]];
        SDL_Texture *tex = wat_pages[f.page].tex;
        if (!tex)
            continue;
        float sc = f.inv_scale;
        float w = (float)f.w * sc;
        float h = (float)f.h * sc;
        float sx = map_to_screen_x(ms, wi.wx) + (float)f.ox * sc;
        float sy = map_to_screen_y(ms, wi.wy) + (float)f.oy * sc;
        if (sx + w < -60.0f || sx > 1340.0f || sy + h < -60.0f || sy > 780.0f)
            continue;
        SDL_Rect src = {f.x, f.y, f.w, f.h};
        SDL_FRect dst = {sx, sy, w, h};
        SDL_RenderCopyF(r, tex, &src, &dst);
    }
#endif
}

static void draw_map_entity(SDL_Renderer *r, const MapState &ms, const Sprite ent_pages[],
                            const W1EntityInstance &ei)
{
    const SpriteFrame *ef = w1_ent_frames();
    if (!ef)
        return;
    const SpriteAnimDef &a = W1_ENT_ANIMS[ei.anim_id];
    int local = pick_anim_frame(a, ms.world_time, false);
    const SpriteFrame &f = ef[W1_ENT_SEQ[a.start + local]];
    SDL_Texture *tex = ent_pages[f.page].tex;
    if (!tex)
        return;
    const float sc = ei.scale;
    const float w = (float)f.w * sc;
    const float h = (float)f.h * sc;
    const float sx = map_to_screen_x(ms, ei.wx) + (float)f.ox * sc;
    const float sy = map_to_screen_y(ms, ei.wy) + (float)f.oy * sc;
    if (sx + w < -40.0f || sx > 1320.0f || sy + h < -40.0f || sy > 760.0f)
        return;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {sx, sy, w, h};
    SDL_RenderCopyF(r, tex, &src, &dst);
}

static void draw_top_tile_region(SDL_Renderer *r, const MapState &ms, const Sprite tiles[],
                                 int tile, const SDL_Rect &region)
{
    if (!tiles[tile].tex)
        return;
    const float x = map_to_screen_x(ms, MAP_ORG_X) + region.x;
    const float y = map_to_screen_y(ms, MAP_ORG_Y) + region.y;
    if (x + region.w <= 0.0f || x >= 1280.0f || y + region.h <= 0.0f || y >= 720.0f)
        return;
    const SDL_Rect tile_rect = map_tile_rect(tile);
    const SDL_Rect src = {region.x - tile_rect.x, region.y - tile_rect.y, region.w, region.h};
    const SDL_FRect dst = {x, y, (float)region.w, (float)region.h};
    SDL_RenderCopyF(r, tiles[tile].tex, &src, &dst);
}

static void draw_fixed_foreground(SDL_Renderer *r, const MapState &ms, const Sprite top_tiles[])
{
    struct TileRegion { int tile; SDL_Rect rect; };
    static const std::vector<TileRegion> regions = [] {
        std::vector<TileRegion> result;
        for (int tile = 0; tile < MAP_TILE_COUNT; ++tile)
        {
            std::vector<SDL_Rect> pieces = {map_tile_rect(tile)};
            subtract_map_rect(pieces, MAP_NORTH_PLATEAU_PATCH);
            for (const MapDepthRegion &bridge : MAP_BRIDGE_DEPTH)
                subtract_map_rect(pieces, bridge.map_rect);
            for (const SDL_Rect &piece : pieces)
                result.push_back({tile, piece});
        }
        return result;
    }();

    for (const TileRegion &region : regions)
        draw_top_tile_region(r, ms, top_tiles, region.tile, region.rect);
}

static void draw_bridge_region(SDL_Renderer *r, const MapState &ms, const Sprite top_tiles[],
                               const SDL_Rect &region)
{
    for (int tile = 0; tile < MAP_TILE_COUNT; ++tile)
    {
        const SDL_Rect tile_rect = map_tile_rect(tile);
        SDL_Rect overlap;
        if (SDL_IntersectRect(&tile_rect, &region, &overlap))
            draw_top_tile_region(r, ms, top_tiles, tile, overlap);
    }
}

static void draw_map_dust(SDL_Renderer *r, const MapState &ms, SDL_Texture *cup_tex, const SpriteFrame *frames)
{
    if (!cup_tex)
        return;
    const SpriteAnimDef &da = MAP_CUP_ANIMS[MAP_DUST];
    for (int i = 0; i < MAX_MAP_DUST; i++)
    {
        const MapDust &d = ms.dust[i];
        if (!d.active)
            continue;
        int fidx = da.start + pick_anim_frame(da, d.anim_time, false);
        const SpriteFrame &f = frames[fidx];
        float sx = map_to_screen_x(ms, d.x) + (float)f.ox * d.scale;
        float sy = map_to_screen_y(ms, d.y) + (float)f.oy * d.scale;
        SDL_Rect src = {f.x, f.y, f.w, f.h};
        SDL_FRect dst = {sx, sy, (float)f.w * d.scale, (float)f.h * d.scale};
        Uint8 a = (Uint8)(d.alpha * 255.0f);
        SDL_SetTextureAlphaMod(cup_tex, a);
        SDL_RenderCopyF(r, cup_tex, &src, &dst);
    }
    SDL_SetTextureAlphaMod(cup_tex, 255);
}

static void draw_map_cuphead(SDL_Renderer *r, const MapState &ms, SDL_Texture *cup_tex, const SpriteFrame *frames)
{
    if (!cup_tex)
        return;
    int dir = (ms.dir <= 4) ? (int)ms.dir : 4;
    int aid = (ms.walking ? MAP_WALK_UP : MAP_IDLE_UP) + dir;
    const SpriteAnimDef &anim = MAP_CUP_ANIMS[aid];
    int local = pick_anim_frame(anim, ms.anim_time, false);
    const SpriteFrame &f = frames[anim.start + local];
    float sx = map_to_screen_x(ms, ms.x);
    float sy = map_to_screen_y(ms, ms.y);
    float draw_x = ms.flip_x ? (sx - (float)f.ox - (float)f.w) : (sx + (float)f.ox);
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {draw_x, sy + (float)f.oy, (float)f.w, (float)f.h};
    SDL_RendererFlip flip = ms.flip_x ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
    if (ms.shade != 255) // ChangeLightingZone
        SDL_SetTextureColorMod(cup_tex, ms.shade, ms.shade, ms.shade);
    SDL_RenderCopyExF(r, cup_tex, &src, &dst, 0.0, nullptr, flip);
    if (ms.shade != 255)
        SDL_SetTextureColorMod(cup_tex, 255, 255, 255);
}

void worldmap_draw_player(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets)
{
    draw_map_dust(r, ms, assets.cuphead.tex, assets.cuphead_frames);
    draw_map_cuphead(r, ms, assets.cuphead.tex, assets.cuphead_frames);
}

static void draw_boss_flag(SDL_Renderer *r, const MapState &ms, const Sprite ent_pages[],
                           float wx, float wy, uint8_t grade, bool has_contract, bool is_expert)
{
    const SpriteFrame *ef = w1_ent_frames();
    if (!ef)
        return;
    // Shadow: W1_ENT_FRAMES[12..14] (boss_flag_shadow_0001..0003)
    const int sf = 12 + ((int)(ms.world_time * 12.0f) % 3);
    const SpriteFrame &sh = ef[sf];
    if (SDL_Texture *tex = ent_pages[sh.page].tex)
    {
        const SDL_Rect src = {sh.x, sh.y, sh.w, sh.h};
        const SDL_FRect dst = {map_to_screen_x(ms, wx) + (float)sh.ox,
                               map_to_screen_y(ms, wy) + (float)sh.oy,
                               (float)sh.w, (float)sh.h};
        SDL_RenderCopyF(r, tex, &src, &dst);
    }
    // MapFlagpole.cs:75-94 (noA_noContract=0, ANY_expert=15, S_expert=27, A_contract=39, noA_contract=51)
    const int base = (is_expert && grade >= 13) ? 27
                   : is_expert ? 15
                   : (has_contract && grade >= 10) ? 39
                   : has_contract ? 51
                   : 0;
    const SpriteFrame &fl = ef[base + ((int)(ms.world_time * 12.0f) % 12)];
    if (SDL_Texture *tex = ent_pages[fl.page].tex)
    {
        const SDL_Rect src = {fl.x, fl.y, fl.w, fl.h};
        const SDL_FRect dst = {map_to_screen_x(ms, wx + 0.30f) + (float)fl.ox,
                               map_to_screen_y(ms, wy + 0.85f) + (float)fl.oy,
                               (float)fl.w, (float)fl.h};
        SDL_RenderCopyF(r, tex, &src, &dst);
    }
}

static void draw_run_and_gun_flag(SDL_Renderer *r, const MapState &ms, const Sprite obs_pages[],
                                  float wx, float wy, uint8_t grade)
{
    const SpriteFrame *of = w1_obs_frames();
    if (!of)
        return;
    // Flags/Flag_1-1 & Flag_1-2 (scene_map_world_1.unity): level_flag_* en offset (+0.139, +0.509), 24 fps sin sombra de jefe
    const int base = (grade >= 14) ? W1_OBS_FLAG_P_START
                   : (grade >= 10) ? W1_OBS_FLAG_A_START
                                   : W1_OBS_FLAG_NOA_START;
    const SpriteFrame &fl = of[base + ((int)(ms.world_time * 24.0f) % 10)];
    SDL_Texture *tex = obs_pages ? obs_pages[fl.page].tex : nullptr;
    if (!tex)
        return;
    const SDL_Rect src = {fl.x, fl.y, fl.w, fl.h};
    const SDL_FRect dst = {map_to_screen_x(ms, wx + 0.139f) + (float)fl.ox,
                           map_to_screen_y(ms, wy + 0.509f) + (float)fl.oy,
                           (float)fl.w, (float)fl.h};
    SDL_RenderCopyF(r, tex, &src, &dst);
}

// Estado de flash para MapLevelDependentObstacle: 0=normal, 1=blanco (additivo), 2=negro (silueta oscura)
static int obstacle_flash_mode(int gate_idx, const MapObstacleAnimState *obs_anim)
{
    if (!obs_anim || obs_anim->active_gate != gate_idx || obs_anim->phase != 1)
        return 0;
    const float t = obs_anim->phase_t - 0.25f;
    if (t < 0.0f)
        return 0;
    // MapLevelDependentObstacle.cs: 0.04s wait, luego 4 ciclos de 0.04s white / 0.04s black
    if (t < 0.04f)
        return 1;
    const float ft = t - 0.04f;
    if (ft < 0.32f)
        return (((int)(ft / 0.04f)) & 1) == 0 ? 1 : 2;
    return 0;
}

static void draw_obs_frame(SDL_Renderer *r, const MapState &ms, const Sprite obs_pages[],
                           int spr_idx, float wx, float wy, float scale, int flash_mode)
{
    const SpriteFrame *of = w1_obs_frames();
    if (spr_idx < 0 || !obs_pages || !of)
        return;
    const SpriteFrame &f = of[spr_idx];
    SDL_Texture *tex = obs_pages[f.page].tex;
    if (!tex)
        return;
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = {map_to_screen_x(ms, wx) + (float)f.ox * scale,
                           map_to_screen_y(ms, wy) + (float)f.oy * scale,
                           (float)f.w * scale, (float)f.h * scale};
    if (flash_mode == 2)
    {
        SDL_SetTextureColorMod(tex, 18, 18, 18);
        SDL_RenderCopyF(r, tex, &src, &dst);
        SDL_SetTextureColorMod(tex, 255, 255, 255);
    }
    else if (flash_mode == 1)
    {
        SDL_RenderCopyF(r, tex, &src, &dst);
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
        SDL_SetTextureAlphaMod(tex, 210);
        SDL_RenderCopyF(r, tex, &src, &dst);
        SDL_SetTextureAlphaMod(tex, 255);
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    }
    else
    {
        SDL_RenderCopyF(r, tex, &src, &dst);
    }
}

static bool obstacle_is_visible(int gate_idx, uint8_t unlocked_gates, const MapObstacleAnimState *obs_anim)
{
    const uint8_t bit = W1_OBSTACLES[gate_idx].gate_bit;
    if ((unlocked_gates & bit) == 0)
        return false;
    if (!obs_anim)
        return true;
    if (obs_anim->active_gate == gate_idx)
        return (obs_anim->phase == 1 && obs_anim->phase_t >= 0.25f) || obs_anim->phase >= 2;
    if ((obs_anim->pending_gates & bit) != 0)
        return false;
    return true;
}

static void draw_obstacle_backgrounds(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets,
                                      uint8_t unlocked_gates, const MapObstacleAnimState *obs_anim)
{
    for (int i = 0; i < W1_OBS_COUNT; ++i)
    {
        if (!obstacle_is_visible(i, unlocked_gates, obs_anim))
            continue;
        const W1ObstacleDef &o = W1_OBSTACLES[i];
        draw_obs_frame(r, ms, assets.obs_pages, o.bg_spr, o.bg_wx, o.bg_wy, 1.0f, obstacle_flash_mode(i, obs_anim));
    }
}

void worldmap_draw_poof(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, float phase_t, float wx, float wy)
{
    if (phase_t < 0.0f || phase_t >= (float)W1_OBS_POOF_FRAMES / 24.0f)
        return;
    const int frame = std::min(W1_OBS_POOF_FRAMES - 1, (int)(phase_t * 24.0f));
    // Map_Poof_Effect.prefab: scale 0.01 (empaquetado 0.5x -> draw scale 2.0), Sprite localPos (0, +285, 0) -> y - 2.85 world
    draw_obs_frame(r, ms, assets.obs_pages, W1_OBS_POOF_START + frame, wx, wy + 2.85f, 2.0f, 0);
}

static void draw_obstacle_poof(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets,
                               const MapObstacleAnimState *obs_anim)
{
    if (!obs_anim || obs_anim->active_gate < 0 || obs_anim->active_gate >= W1_OBS_COUNT || obs_anim->phase != 1)
        return;
    const W1ObstacleDef &o = W1_OBSTACLES[obs_anim->active_gate];
    worldmap_draw_poof(r, ms, assets, obs_anim->phase_t, o.poof_wx, o.poof_wy);
}

static inline float clampf_val(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline float smoothstep01(float u) { u = clampf_val(u, 0.0f, 1.0f); return u * u * (3.0f - 2.0f * u); }

static int gate_count(const MapState &ms) { return ms.world != 1 ? worldmap_isle_gates(ms.world) : W1_OBS_COUNT; }

void worldmap_begin_unlock_check(MapObstacleAnimState &anim, const MapState &ms, uint16_t unlocked_gates)
{
    anim.pending_gates = (uint16_t)(unlocked_gates & ~anim.seen_gates);
    anim.active_gate = -1;
    anim.phase = 0;
    anim.phase_t = 0.0f;
    anim.sfx_played = false;
    anim.cam_from_x = ms.cam_x;
    anim.cam_from_y = ms.cam_y;
    for (int i = 0; i < gate_count(ms); ++i)
    {
        if (anim.pending_gates & (1u << i))
        {
            anim.active_gate = i;
            break;
        }
    }
}

bool worldmap_step_unlock_anim(MapObstacleAnimState &anim, MapState &ms, AudioEngine &audio,
                               const WorldMapAssets &assets, float dt, float sfx_scale)
{
    if (anim.active_gate < 0 || anim.active_gate >= gate_count(ms))
        return false;
    // Map.cameraProperties.bounds de cada isla: izquierda, derecha, abajo, arriba
    float b[4] = {-21.5f, 19.1f, -12.2f, 10.3f};
    float spot_x, spot_y;
    if (ms.world != 1)
    {
        worldmap_isle_bounds(ms.world, b);
        worldmap_isle_gate_spot(ms.world, anim.active_gate, spot_x, spot_y);
    }
    else
    {
        spot_x = W1_OBSTACLES[anim.active_gate].poof_wx;
        spot_y = W1_OBSTACLES[anim.active_gate].poof_wy;
    }
    const uint16_t gate_bit = (uint16_t)(1u << anim.active_gate);
    const float tgt_x = clampf_val(spot_x, b[0] + 6.4f, b[1] - 6.4f);
    const float tgt_y = clampf_val(spot_y, b[2] + 3.6f, b[3] - 3.6f);
    const float ret_x = clampf_val(ms.x, b[0] + 6.4f, b[1] - 6.4f);
    const float ret_y = clampf_val(ms.y, b[2] + 3.6f, b[3] - 3.6f);

    anim.phase_t += dt;
    if (anim.phase == 0)
    {
        const float u = smoothstep01(anim.phase_t / 0.50f);
        ms.cam_x = anim.cam_from_x + (tgt_x - anim.cam_from_x) * u;
        ms.cam_y = anim.cam_from_y + (tgt_y - anim.cam_from_y) * u;
        if (anim.phase_t >= 0.50f)
        {
            ms.cam_x = tgt_x;
            ms.cam_y = tgt_y;
            anim.phase = 1;
            anim.phase_t = 0.0f;
            anim.sfx_played = false;
        }
    }
    else if (anim.phase == 1)
    {
        ms.cam_x = tgt_x;
        ms.cam_y = tgt_y;
        if (!anim.sfx_played)
        {
            anim.sfx_played = true;
            if (assets.sfx_bridge_poof.data)
            {
                if (audio.dev) SDL_LockAudioDevice(audio.dev);
                audio_play_sfx_unlocked(&audio, &assets.sfx_bridge_poof, 0.85f * sfx_scale);
                if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
            }
        }
        if (anim.phase_t >= 0.82f)
        {
            anim.phase = 2;
            anim.phase_t = 0.0f;
        }
    }
    else if (anim.phase == 2)
    {
        ms.cam_x = tgt_x;
        ms.cam_y = tgt_y;
        if (anim.phase_t >= 0.35f)
        {
            anim.phase = 3;
            anim.phase_t = 0.0f;
        }
    }
    else if (anim.phase == 3)
    {
        const float u = smoothstep01(anim.phase_t / 0.75f);
        ms.cam_x = tgt_x + (ret_x - tgt_x) * u;
        ms.cam_y = tgt_y + (ret_y - tgt_y) * u;
        if (anim.phase_t >= 0.75f)
        {
            ms.cam_x = ret_x;
            ms.cam_y = ret_y;
            anim.seen_gates |= gate_bit;
            anim.pending_gates &= (uint16_t)~gate_bit;
            anim.active_gate = -1;
            for (int i = 0; i < gate_count(ms); ++i)
            {
                if (anim.pending_gates & (1u << i))
                {
                    anim.active_gate = i;
                    anim.phase = 0;
                    anim.phase_t = 0.0f;
                    anim.cam_from_x = ms.cam_x;
                    anim.cam_from_y = ms.cam_y;
                    anim.sfx_played = false;
                    break;
                }
            }
        }
    }
    return anim.active_gate >= 0;
}

static void draw_map_depth_layers(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets,
                                  bool root_pack_cleared, bool slime_cleared,
                                  uint8_t root_pack_grade, uint8_t slime_grade,
                                  bool frogs_cleared, uint8_t frogs_grade,
                                  bool blimp_cleared, uint8_t blimp_grade,
                                  bool flower_cleared, uint8_t flower_grade,
                                  bool forest_cleared, bool tree_cleared,
                                  uint8_t unlocked_gates,
                                  uint8_t forest_grade, uint8_t tree_grade,
                                  const MapObstacleAnimState *obs_anim,
                                  uint8_t contracts_mask, uint8_t expert_mask,
                                  bool mausoleum1_cleared, bool chip_relocated)
{
    enum class Kind { Bridge, ObsTop, Entity, Flag, RgFlag, Player };
    struct DrawItem { float depth; Kind kind; int index; };
    struct FlagInstance { float wx, wy; uint8_t grade; bool is_rg; bool has_contract; bool is_expert; };
    FlagInstance flags[7];
    int flag_count = 0;
    if (root_pack_cleared)
        flags[flag_count++] = {-3.51f, -4.73f, root_pack_grade, false, (contracts_mask & (1u << 0)) != 0, (expert_mask & (1u << 0)) != 0};
    if (slime_cleared)
        flags[flag_count++] = {1.05f, 2.85f, slime_grade, false, (contracts_mask & (1u << 1)) != 0, (expert_mask & (1u << 1)) != 0};
    if (frogs_cleared)
        flags[flag_count++] = {-0.378f, -7.985f, frogs_grade, false, (contracts_mask & (1u << 4)) != 0, (expert_mask & (1u << 4)) != 0};
    if (blimp_cleared)
        flags[flag_count++] = {12.790f, 6.640f, blimp_grade, false, (contracts_mask & (1u << 2)) != 0, (expert_mask & (1u << 2)) != 0};
    if (flower_cleared)
        flags[flag_count++] = {14.860f, 1.920f, flower_grade, false, (contracts_mask & (1u << 3)) != 0, (expert_mask & (1u << 3)) != 0};
    if (forest_cleared)
        flags[flag_count++] = {-0.825f, 1.428f, forest_grade, true, false, false};
    if (tree_cleared)
        flags[flag_count++] = {6.790f, 2.941f, tree_grade, true, false, false};

    constexpr int bridge_count = sizeof(MAP_BRIDGE_DEPTH) / sizeof(MAP_BRIDGE_DEPTH[0]);
    DrawItem items[bridge_count + W1_ENTITY_COUNT + 32];
    int count = 0;
    const float player_x = (ms.x - MAP_ORG_X) * MAP_PX_PER_UNIT;
    // The animation pivot is above the soles in the map atlas.
    const float player_foot_depth = (MAP_ORG_Y - ms.y) * MAP_PX_PER_UNIT + 15.0f;

    for (int i = 0; i < bridge_count; ++i)
        items[count++] = {MAP_BRIDGE_DEPTH[i].depth_at(player_x), Kind::Bridge, i};

    for (int i = 0; i < W1_OBS_COUNT; ++i)
    {
        if (!obstacle_is_visible(i, unlocked_gates, obs_anim))
            continue;
        const W1ObstacleDef &o = W1_OBSTACLES[i];
        if (o.top0_spr >= 0)
            items[count++] = {(MAP_ORG_Y - o.top0_sort_y) * MAP_PX_PER_UNIT, Kind::ObsTop, i * 2};
        if (o.top1_spr >= 0)
            items[count++] = {(MAP_ORG_Y - o.top1_sort_y) * MAP_PX_PER_UNIT, Kind::ObsTop, i * 2 + 1};
    }

    for (int i = 0; i < W1_ENTITY_COUNT; ++i)
    {
        const W1EntityInstance &entity = W1_ENTITIES[i];
        if (entity.ground_decal)
            draw_map_entity(r, ms, assets.ent_pages, entity);
        else
        {
            const float sy = (chip_relocated && entity.anim_id == 8) ? 0.52f : entity.sort_y;
            items[count++] = {(MAP_ORG_Y - sy) * MAP_PX_PER_UNIT, Kind::Entity, i};
        }
    }
    for (int i = 0; i < flag_count; ++i)
    {
        items[count++] = {
            (MAP_ORG_Y - flags[i].wy) * MAP_PX_PER_UNIT,
            flags[i].is_rg ? Kind::RgFlag : Kind::Flag,
            i,
        };
    }
    if (ms.over == 0)
        items[count++] = {player_foot_depth, Kind::Player, 0};

    std::sort(items, items + count, [](const DrawItem &a, const DrawItem &b) {
        if (a.depth != b.depth)
            return a.depth < b.depth;
        if (a.kind != b.kind)
            return a.kind < b.kind;
        return a.index < b.index;
    });

    for (int i = 0; i < count; ++i)
    {
        const DrawItem &item = items[i];
        switch (item.kind)
        {
            case Kind::Bridge:
                draw_bridge_region(r, ms, assets.top_tiles, MAP_BRIDGE_DEPTH[item.index].map_rect);
                break;
            case Kind::ObsTop:
            {
                const int gi = item.index / 2;
                const W1ObstacleDef &o = W1_OBSTACLES[gi];
                const bool second = (item.index & 1) != 0;
                const int spr = second ? o.top1_spr : o.top0_spr;
                const float wx = second ? o.top1_wx : o.top0_wx;
                const float wy = second ? o.top1_wy : o.top0_wy;
                draw_obs_frame(r, ms, assets.obs_pages, spr, wx, wy, 1.0f, obstacle_flash_mode(gi, obs_anim));
                break;
            }
            case Kind::Entity:
            {
                W1EntityInstance ei = W1_ENTITIES[item.index];
                if (chip_relocated && ei.anim_id == 8)
                {
                    ei.wx = 10.96f;
                    ei.wy = 0.52f;
                }
                if (mausoleum1_cleared && ei.anim_id == 13)
                    draw_obs_frame(r, ms, assets.obs_pages, W1_OBS_BROKEN_MAUSOLEUM, ei.wx, ei.wy, ei.scale, 0);
                else
                    draw_map_entity(r, ms, assets.ent_pages, ei);
                break;
            }
            case Kind::Flag:
                draw_boss_flag(r, ms, assets.ent_pages, flags[item.index].wx, flags[item.index].wy,
                               flags[item.index].grade, flags[item.index].has_contract, flags[item.index].is_expert);
                break;
            case Kind::RgFlag:
                draw_run_and_gun_flag(r, ms, assets.obs_pages, flags[item.index].wx, flags[item.index].wy,
                                       flags[item.index].grade);
                break;
            case Kind::Player:
                worldmap_draw_player(r, ms, assets);
                break;
        }
    }
}

static void draw_map_film_grain(SDL_Renderer *r, SDL_Texture *grain_tex, float world_time)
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

void worldmap_render(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets,
                     SDL_Texture *film_grain, bool show_debug, bool present,
                     bool root_pack_cleared, bool slime_cleared,
                     uint8_t root_pack_grade, uint8_t slime_grade,
                     bool frogs_cleared, uint8_t frogs_grade,
                     bool blimp_cleared, uint8_t blimp_grade,
                     bool flower_cleared, uint8_t flower_grade,
                     bool hidden_coin_taken,
                     bool forest_cleared, bool tree_cleared,
                     uint8_t unlocked_gates,
                     uint8_t forest_grade, uint8_t tree_grade,
                     const MapObstacleAnimState *obs_anim,
                     uint8_t contracts_mask, uint8_t expert_mask,
                     bool mausoleum1_cleared, bool chip_relocated)
{
    (void)hidden_coin_taken;
    SDL_SetRenderDrawColor(r, 125, 195, 224, 255);
    SDL_RenderClear(r);

    draw_tile_grid(r, ms, assets.base_tiles);
    draw_water_animations(r, ms, assets.wat_pages);
    draw_obstacle_backgrounds(r, ms, assets, unlocked_gates, obs_anim);
    draw_map_depth_layers(r, ms, assets, root_pack_cleared, slime_cleared, root_pack_grade, slime_grade,
                          frogs_cleared, frogs_grade, blimp_cleared, blimp_grade, flower_cleared, flower_grade,
                          forest_cleared, tree_cleared, unlocked_gates, forest_grade, tree_grade, obs_anim,
                          contracts_mask, expert_mask, mausoleum1_cleared, chip_relocated);
    draw_fixed_foreground(r, ms, assets.top_tiles);
    if (ms.over != 0) // MapLayerChanger: sobre la meseta norte va por encima de la capa superior
        worldmap_draw_player(r, ms, assets);
    draw_obstacle_poof(r, ms, assets, obs_anim);

    draw_map_film_grain(r, film_grain, ms.world_time);

    if (show_debug)
    {
        int px = (int)map_to_screen_x(ms, ms.x);
        int py = (int)map_to_screen_y(ms, ms.y);
        draw_box(r, px - 15, py - 15, 30, 30, 80, 255, 80);
    }

    if (present)
        SDL_RenderPresent(r);
}

void worldmap_draw_coin_hud(SDL_Renderer *r, const WorldMapAssets &assets, uint16_t coins, uint8_t contracts, float t)
{
    (void)contracts;
    const int cf = (int)(t / 0.07f) % 16;
    if (assets.card_coin[cf].tex)
    {
        const SDL_FRect cdst = {26.0f, 22.0f, 36.0f, 36.0f};
        SDL_RenderCopyF(r, assets.card_coin[cf].tex, nullptr, &cdst);
    }
    char hud[16];
    std::snprintf(hud, sizeof(hud), "x %d", (int)coins);
    bmf_draw_text(r, assets.fonts, BMF_VOGUE_EXTRABOLD, hud, 72.0f, 42.0f, 26.0f,
                  SDL_Color{32, 24, 18, 220}, false);
    bmf_draw_text(r, assets.fonts, BMF_VOGUE_EXTRABOLD, hud, 70.0f, 40.0f, 26.0f,
                  SDL_Color{255, 232, 135, 255}, false);
}

namespace
{
void draw_nine_slice(SDL_Renderer *r, const Sprite &spr, float x, float y, float w, float h, int border)
{
    if (!spr.tex || spr.w <= 0 || spr.h <= 0)
        return;
    const int b = std::min(border, std::min(spr.w, spr.h) / 3);
    const int sx[4] = {0, b, spr.w - b, spr.w};
    const int sy[4] = {0, b, spr.h - b, spr.h};
    const float bw = std::min((float)b, w * 0.5f);
    const float bh = std::min((float)b, h * 0.5f);
    const float dx[4] = {x, x + bw, x + w - bw, x + w};
    const float dy[4] = {y, y + bh, y + h - bh, y + h};
    for (int row = 0; row < 3; ++row)
    {
        for (int col = 0; col < 3; ++col)
        {
            const int sw = sx[col + 1] - sx[col];
            const int sh = sy[row + 1] - sy[row];
            const float dw = dx[col + 1] - dx[col];
            const float dh = dy[row + 1] - dy[row];
            if (sw <= 0 || sh <= 0 || dw <= 0.0f || dh <= 0.0f)
                continue;
            const SDL_Rect src = {sx[col], sy[row], sw, sh};
            const SDL_FRect dst = {dx[col], dy[row], dw, dh};
            SDL_RenderCopyF(r, spr.tex, &src, &dst);
        }
    }
}

void npc_world_anchor(const MapState &ms, uint8_t npc_id, float &out_wx, float &out_wy, bool chip_relocated)
{
    switch (npc_id)
    {
    case MAP_NPC_APPLE:      out_wx = -4.27f;  out_wy = 0.94f;   break;
    case MAP_NPC_MONEYMAN:   out_wx = 1.67f;   out_wy = -4.47f;  break;
    case MAP_NPC_CANTEEN:    out_wx = 4.66f;   out_wy = 8.02f;   break;
    case MAP_NPC_AXEMAN:     out_wx = chip_relocated ? 10.96f : 10.60f; out_wy = chip_relocated ? 0.52f : 0.77f; break;
    case MAP_NPC_FISHGIRL:   out_wx = 6.99f;   out_wy = -7.89f;  break;
    case MAP_NPC_CIRCUSGIRL: out_wx = -9.422f; out_wy = 1.116f;  break;
    case MAP_NPC_QUARTET:    out_wx = -2.008f; out_wy = -6.449f; break; // el de en medio
    case MAP_NPC_LOSTBARBER: out_wx = -14.653f;out_wy = 0.266f;  break;
    case MAP_NPC_SCHOLAR:    out_wx = -0.656f; out_wy = 6.061f;  break;
    case MAP_NPC_QUADRATUS:  out_wx = 9.200f;  out_wy = -8.630f; break;
    case MAP_NPC_JUGGLER:    out_wx = 7.985f;  out_wy = 2.255f;  break;
    case MAP_NPC_CANTEEN_2:  out_wx = -8.047f; out_wy = -2.448f; break;
    case MAP_NPC_PIRATEGIRL: out_wx = -3.241f; out_wy = -13.363f;break;
    case MAP_NPC_WOLFGANG:   out_wx = -5.470f; out_wy = 4.731f;  break;
    case MAP_NPC_LUDWIG:     out_wx = -9.570f; out_wy = -2.475f; break;
    case MAP_NPC_PROFESSIONAL:out_wx = -5.308f;out_wy = -4.045f; break;
    case MAP_NPC_PACIFIST:   out_wx = 8.706f;  out_wy = -4.087f; break;
    default:                 out_wx = ms.x;    out_wy = ms.y;    break;
    }
}
} // namespace

void worldmap_draw_dialogue(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets,
                            uint8_t npc_id, const char *speaker, const char *body, float anim_t,
                            bool chip_relocated)
{
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);

    body = tr(body);
    std::string raw;
    if (npc_id == MAP_NPC_NONE && speaker && *speaker)
    {
        raw.append(speaker);
        raw.push_back('\n');
    }
    if (body)
        raw.append(body);
    upper_text(raw);

    const BitmapFontId fid = assets.fonts.tex[BMF_FELIX_REGULAR].tex ? BMF_FELIX_REGULAR : BMF_MEMPHIS_MEDIUM;
    const float target_size = 28.0f;
    const float line_spacing = 1.08f;
    const float scale = target_size / (float)BMF_DEFS[fid].size;
    const float line_h = (float)BMF_DEFS[fid].line_height * scale * line_spacing;
    const float max_text_w = 590.0f;

    std::vector<std::string> lines;
    std::string line;
    const char *p = raw.c_str();
    while (*p)
    {
        if (*p == '\n')
        {
            lines.push_back(line);
            line.clear();
            ++p;
            continue;
        }
        while (*p == ' ')
            ++p;
        if (!*p || *p == '\n')
            continue;
        const char *ws = p;
        while (*p && *p != ' ' && *p != '\n')
            ++p;
        std::string word(ws, (size_t)(p - ws));
        std::string cand = line.empty() ? word : (line + ' ' + word);
        if (!line.empty() && bmf_measure_line(fid, cand.c_str(), cand.c_str() + cand.size(), scale) > max_text_w)
        {
            lines.push_back(line);
            line = word;
        }
        else
        {
            line = cand;
        }
    }
    if (!line.empty() || lines.empty())
        lines.push_back(line);

    float max_lw = 0.0f;
    float last_lw = 0.0f;
    std::string joined;
    for (size_t i = 0; i < lines.size(); ++i)
    {
        const float lw = bmf_measure_line(fid, lines[i].c_str(), lines[i].c_str() + lines[i].size(), scale);
        max_lw = std::max(max_lw, lw);
        last_lw = lw;
        if (i > 0)
            joined.push_back('\n');
        joined.append(lines[i]);
    }

    const float pad_x = 34.0f;
    const float pad_y = 24.0f;
    const float arrow_reserve = 58.0f;
    const float inner_w = std::max(max_lw, last_lw + arrow_reserve);
    const float bw = std::max(260.0f, std::min(690.0f, inner_w + 2.0f * pad_x));
    const float bh = std::max(106.0f, (float)lines.size() * line_h + 2.0f * pad_y);

    float wx = ms.x, wy = ms.y;
    npc_world_anchor(ms, npc_id, wx, wy, chip_relocated);
    const float anchor_sx = map_to_screen_x(ms, wx);
    const float anchor_sy = map_to_screen_y(ms, wy);

    const float bx = std::max(32.0f, std::min(1248.0f - bw, anchor_sx - bw * 0.55f));
    const float by = std::max(24.0f, std::min(610.0f - bh, anchor_sy - 96.0f - bh));

    if (assets.speech_box.tex)
    {
        draw_nine_slice(r, assets.speech_box, bx, by, bw, bh, 28);
    }
    else
    {
        SDL_SetRenderDrawColor(r, 240, 240, 236, 250);
        const SDL_FRect dst = {bx, by, bw, bh};
        SDL_RenderFillRectF(r, &dst);
        SDL_SetRenderDrawColor(r, 18, 18, 18, 255);
        SDL_RenderDrawRectF(r, &dst);
    }

    if (assets.speech_tail.tex)
    {
        const float tw = (float)assets.speech_tail.w;
        const float th = (float)assets.speech_tail.h;
        const float min_tx = bx + 34.0f;
        const float max_tx = std::max(min_tx, bx + bw - 34.0f - tw);
        const float tx = std::max(min_tx, std::min(max_tx, anchor_sx - tw * 0.5f));
        const float ty = by + bh - 6.0f;
        const SDL_FRect tdst = {tx, ty, tw, th};
        const bool flip = anchor_sx > (tx + tw * 0.5f);
        SDL_RenderCopyExF(r, assets.speech_tail.tex, nullptr, &tdst, 0.0, nullptr,
                          flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
    }

    bmf_draw_text(r, assets.fonts, fid, joined.c_str(), bx + pad_x, by + bh * 0.5f - 2.0f, target_size,
                  SDL_Color{12, 12, 12, 255}, false, line_spacing);

    if (assets.speech_arrow.tex)
    {
        const float aw = (float)assets.speech_arrow.w;
        const float ah = (float)assets.speech_arrow.h;
        const float bob = std::sin(anim_t * 6.0f) * 3.0f;
        const SDL_FRect adst = {bx + bw - pad_x - aw + 6.0f + bob, by + bh - pad_y - ah + 4.0f, aw, ah};
        SDL_RenderCopyF(r, assets.speech_arrow.tex, nullptr, &adst);
    }

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

void worldmap_notif_start(MapContractState &st, uint8_t kind, uint8_t sub_idx)
{
    st = {};
    st.active = true;
    st.kind = kind;
    st.boss_idx = sub_idx;
    st.phase = 0;
}

void worldmap_contract_start(MapContractState &st, uint8_t boss_idx)
{
    worldmap_notif_start(st, MAP_NOTIF_CONTRACT, boss_idx);
}

bool worldmap_contract_update(MapContractState &st, bool confirm_pressed, float dt, AudioEngine &audio,
                              const WorldMapAssets &assets, float sfx_scale)
{
    if (!st.active)
        return false;
    const bool super = map_notif_super(st.kind) > 0;
    const SoundClip &open_clip = (st.kind == MAP_NOTIF_CONTRACT) ? assets.sfx_contract_open
                               : super                           ? assets.sfx_notif_super_open
                                                                 : assets.sfx_notif_coin_open;
    const SoundClip &loop_clip = super ? assets.sfx_notif_super_loop : assets.sfx_contract_shimmer;
    if (!st.open_sfx_played)
    {
        st.open_sfx_played = true;
        if (open_clip.data)
        {
            if (audio.dev) SDL_LockAudioDevice(audio.dev);
            audio_play_sfx_unlocked(&audio, &open_clip, 0.85f * sfx_scale, 1.0f);
            if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
        }
        if (loop_clip.data)
        {
            if (audio.dev) SDL_LockAudioDevice(audio.dev);
            audio_play_sfx_loop_unlocked(&audio, &loop_clip, 0.45f * sfx_scale);
            if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
            st.shimmer_active = true;
        }
    }

    st.t += dt;
    const bool is_contract = (st.kind == MAP_NOTIF_CONTRACT);
    if (st.phase == 0)
    {
        const float confirm_start = is_contract ? 1.292f : 0.30f;
        const float open_dur = is_contract ? 1.792f : 0.55f;
        if (st.t >= confirm_start)
            st.confirm_a = std::min(1.0f, st.confirm_a + dt * 5.0f);
        if (st.t >= open_dur)
        {
            st.phase = 1;
            st.t = 0.0f;
            st.confirm_a = 1.0f;
        }
    }
    else if (st.phase == 1)
    {
        st.confirm_a = std::min(1.0f, st.confirm_a + dt * 5.0f);
        if (confirm_pressed)
        {
            if (st.shimmer_active)
            {
                if (audio.dev) SDL_LockAudioDevice(audio.dev);
                audio_stop_clip(&audio, &loop_clip);
                if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
                st.shimmer_active = false;
            }
            if (assets.sfx_card_confirm.data)
            {
                if (audio.dev) SDL_LockAudioDevice(audio.dev);
                audio_play_sfx_unlocked(&audio, &assets.sfx_card_confirm, 0.80f * sfx_scale, 1.0f);
                if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
            }
            st.phase = 2;
            st.t = 0.0f;
        }
    }
    else
    {
        const float close_dur = is_contract ? 0.917f : 0.35f;
        if (st.t >= close_dur)
        {
            st.active = false;
            return true;
        }
    }
    return false;
}

static void draw_contract_frame(SDL_Renderer *r, const WorldMapAssets &assets, int id, float cx, float cy, float sc, Uint8 alpha = 255)
{
    if (id < 0 || id >= CONTRACT_SPR_FRAME_COUNT)
        return;
    const SpriteFrame &f = CONTRACT_SPR_FRAMES[id];
    if (f.page < 0 || f.page >= CONTRACT_SPR_ATLAS_PAGES)
        return;
    SDL_Texture *tex = assets.contract_pages[f.page].tex;
    if (!tex)
        return;
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = {cx + (float)f.ox * sc, cy + (float)f.oy * sc, (float)f.w * sc, (float)f.h * sc};
    SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyF(r, tex, &src, &dst);
    SDL_SetTextureAlphaMod(tex, 255);
}

void worldmap_draw_contract(SDL_Renderer *r, const MapContractState &st, const WorldMapAssets &assets,
                            const EquipMenuAssets *equip_assets)
{
    if (!st.active)
        return;

    if (st.kind != MAP_NOTIF_CONTRACT)
    {
        float bar_u = 1.0f;
        float content_a = 1.0f;
        if (st.phase == 0)
        {
            bar_u = std::min(1.0f, st.t / 0.22f);
            content_a = std::min(1.0f, st.t / 0.25f);
        }
        else if (st.phase == 2)
        {
            bar_u = std::max(0.0f, 1.0f - st.t / 0.32f);
            content_a = bar_u;
        }

        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(r, 0, 0, 0, (Uint8)(165.0f * bar_u));
        SDL_Rect full = {0, 0, 1280, 720};
        SDL_RenderFillRect(r, &full);

        const float bar_h = 88.0f * bar_u;
        SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
        SDL_FRect top_bar = {0.0f, 0.0f, 1280.0f, bar_h};
        SDL_FRect bot_bar = {0.0f, 720.0f - bar_h, 1280.0f, bar_h};
        SDL_RenderFillRectF(r, &top_bar);
        SDL_RenderFillRectF(r, &bot_bar);

        const float cx = 640.0f;
        const float cy = 320.0f;
        const Uint8 ca_u8 = (Uint8)(content_a * 255.0f);
        const float pulse_t = (st.phase == 0) ? st.t : (0.55f + st.t);
        const int fx_step = ((int)(pulse_t * 24.0f)) % 14;
        draw_contract_frame(r, assets, CONTRACT_SPR_SCROLL_CONTRACT_FX_0002 + fx_step, cx, cy, 0.85f,
                            (Uint8)(content_a * 220.0f));

        const char *title = nullptr;
        const char *msg = nullptr;
        if (const int super = map_notif_super(st.kind))
        {
            title = super == 3 ? "SUPER ART III" : super == 2 ? "SUPER ART II" : "SUPER ART I";
            msg = super == 3   ? "You acquired Super Art III - Giant Ghost!"
                  : super == 2 ? "You acquired Super Art II - Invincibility!"
                               : "You acquired Super Art I - Energy Beam!";
            if (equip_assets && equip_assets->loaded)
            {
                const int bf = ((int)(pulse_t / 0.07f)) % 3;
                const int icon = (super == 3 ? EQ_S_GHOST : super == 2 ? EQ_S_INVINCIBLE : EQ_S_BEAM) + bf;
#ifdef __PSP__
                equip_nat::super_icon(r, icon, cx, cy, ca_u8);
#else
                const SpriteFrame &ef = EQUIP_FRAMES[icon];
                SDL_Texture *etex = equip_assets->atlas[ef.page].tex;
                if (etex)
                {
                    const float sc = 2.2f;
                    const SDL_Rect src = {ef.x, ef.y, ef.w, ef.h};
                    const SDL_FRect dst = {cx - ef.w * sc * 0.5f, cy - ef.h * sc * 0.5f, ef.w * sc, ef.h * sc};
                    SDL_SetTextureAlphaMod(etex, ca_u8);
                    SDL_RenderCopyF(r, etex, &src, &dst);
                    SDL_SetTextureAlphaMod(etex, 255);
                }
#endif
            }
        }
        else if (st.kind == MAP_NOTIF_COIN || st.kind == MAP_NOTIF_THREE_COINS || st.kind == MAP_NOTIF_NPC_COIN)
        {
            const int n = (st.kind == MAP_NOTIF_THREE_COINS) ? 3 : 1;
            const int cf = ((int)(pulse_t / 0.07f)) % 16;
            const Sprite &c = assets.card_coin[cf];
            if (c.tex)
            {
                const float w = (float)c.w * 1.35f;
                const float h = (float)c.h * 1.35f;
                SDL_SetTextureAlphaMod(c.tex, ca_u8);
                for (int i = 0; i < n; ++i)
                {
                    const float dx = (n == 3) ? ((float)(i - 1) * 116.0f) : 0.0f;
                    const SDL_FRect dst = {cx + dx - w * 0.5f, cy - h * 0.5f, w, h};
                    SDL_RenderCopyF(r, c.tex, nullptr, &dst);
                }
                SDL_SetTextureAlphaMod(c.tex, 255);
            }
            if (st.kind == MAP_NOTIF_NPC_COIN)
            {
                title = "COIN RECEIVED!";
                msg = "You received a coin!";
            }
            else
            {
                title = (n == 3) ? "THREE COINS!" : "HIDDEN COIN!";
                msg = (n == 3) ? "You received 3 coins from Mac!" : "You found a hidden coin!";
            }
        }
        else if (st.kind == MAP_NOTIF_FILTER_TWOSTRIP)
        {
            title = "TWO-STRIP FILTER UNLOCKED!";
            msg = "Visit Options to try the vintage Two-Strip look!";
        }
        else if (st.kind == MAP_NOTIF_FILTER_BW)
        {
            title = "BLACK & WHITE UNLOCKED!";
            msg = "Visit Options to play in classic Black & White!";
        }
        else if (st.kind == MAP_NOTIF_PIANO)
        {
            title = "PIANO MODE UNLOCKED!";
            msg = "Talk to Ludwig or Wolfgang to switch music styles!";
        }
        else
        {
            title = "MINI-BOMBS UNLOCKED!";
            msg = "Press Q in plane levels to switch between Peashot and Mini-Bombs!";
        }

        if (title)
        {
            const SDL_Color gold = {252, 210, 82, ca_u8};
            bmf_draw_text(r, assets.fonts, BMF_VOGUE_EXTRABOLD, tr(title), 640.0f, 452.0f, 34.0f, gold, true);
        }
        if (msg)
        {
            const SDL_Color cream = {240, 232, 210, ca_u8};
            bmf_draw_text(r, assets.fonts, BMF_MEMPHIS_MEDIUM, tr(msg), 640.0f, 676.0f, 25.0f, cream, true);
        }
        if (st.confirm_a > 0.01f)
        {
            const Uint8 ca = (Uint8)(st.confirm_a * content_a * 255.0f);
            const SDL_Color gcol = {245, 224, 150, ca};
            bmf_draw_text_right(r, assets.fonts, BMF_MEMPHIS_MEDIUM, tr("Z : CONFIRM"), 1244.0f, 676.0f, 19.0f, gcol);
        }
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
        return;
    }

    static const char *const BOSS_UPPER[MAP_CARD_TITLES] = {
        "THE ROOT PACK", "GOOPY LE GRANDE", "HILDA BERG", "CAGNEY CARNATION", "RIBBY AND CROAKS",
        "BARONESS VON BON BON", "DJIMMI THE GREAT", "BEPPI THE CLOWN", "GRIM MATCHSTICK", "WALLY WARBLES",
        "RUMOR HONEYBOTTOMS", "CAPTAIN BRINEYBEARD", "SALLY STAGEPLAY", "WERNER WERMAN", "DR. KAHL'S ROBOT", "CALA MARIA", "PHANTOM EXPRESS"
    };
    static const char *const BOSS_PROPER[MAP_CARD_TITLES] = {
        "The Root Pack", "Goopy Le Grande", "Hilda Berg", "Cagney Carnation", "Ribby and Croaks",
        "Baroness Von Bon Bon", "Djimmi the Great", "Beppi the Clown", "Grim Matchstick", "Wally Warbles",
        "Rumor Honeybottoms", "Captain Brineybeard", "Sally Stageplay", "Werner Werman", "Dr. Kahl's Robot", "Cala Maria", "Phantom Express"
    };
    const int bi = (st.boss_idx < MAP_CARD_TITLES) ? st.boss_idx : 0;

    float bar_u = 1.0f;
    float text_a = 0.0f;
    float name_a = 0.0f;
    int scroll_id = -1;
    int fx_id = -1;

    if (st.phase == 0)
    {
        bar_u = std::min(1.0f, st.t / 0.22f);
        if (st.t >= 0.208f)
        {
            const int step = std::min(9, std::max(0, (int)((st.t - 0.208f) * 12.0f)));
            scroll_id = CONTRACT_SPR_SCROLL_CONTRACT_0001 + step;
        }
        if (st.t >= 0.542f)
            name_a = std::min(1.0f, (st.t - 0.542f) / 0.20f);
        if (st.t >= 0.958f && st.t < 1.542f)
        {
            const int fx_step = std::min(13, std::max(0, (int)((st.t - 0.958f) * 24.0f)));
            fx_id = CONTRACT_SPR_SCROLL_CONTRACT_FX_0002 + fx_step;
        }
        if (st.t >= 1.292f)
            text_a = std::min(1.0f, (st.t - 1.292f) / 0.25f);
    }
    else if (st.phase == 1)
    {
        bar_u = 1.0f;
        scroll_id = CONTRACT_SPR_SCROLL_CONTRACT_0010;
        name_a = 1.0f;
        text_a = 1.0f;
        const float sp_mod = std::fmod(st.t, 1.8f);
        if (sp_mod < 14.0f / 24.0f)
        {
            const int fx_step = std::min(13, std::max(0, (int)(sp_mod * 24.0f)));
            fx_id = CONTRACT_SPR_SCROLL_CONTRACT_FX_0002 + fx_step;
        }
    }
    else
    {
        static const int END_SEQ[6] = {9, 8, 6, 4, 2, 0};
        const int step = (int)(st.t * 12.0f);
        if (step < 6)
            scroll_id = CONTRACT_SPR_SCROLL_CONTRACT_0001 + END_SEQ[step];
        bar_u = std::max(0.0f, 1.0f - std::max(0.0f, st.t - 0.38f) / 0.30f);
    }

    // Fondo atenuado + bandas negras de cine (LetterboxTop / LetterboxBottom de Map_UI.prefab)
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 0, 0, 0, (Uint8)(165.0f * bar_u));
    SDL_Rect full = {0, 0, 1280, 720};
    SDL_RenderFillRect(r, &full);

    const float bar_h = 88.0f * bar_u;
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_FRect top_bar = {0.0f, 0.0f, 1280.0f, bar_h};
    SDL_FRect bot_bar = {0.0f, 720.0f - bar_h, 1280.0f, bar_h};
    SDL_RenderFillRectF(r, &top_bar);
    SDL_RenderFillRectF(r, &bot_bar);

    const float cx = 640.0f;
    const float cy = 344.0f;
    const float sc = 0.78f;
    if (scroll_id >= 0)
        draw_contract_frame(r, assets, scroll_id, cx, cy, sc);

    if (name_a > 0.01f)
    {
        const SDL_Color ink = {44, 34, 28, (Uint8)(name_a * 245.0f)};
        const char *title = tr(BOSS_UPPER[bi]);
        bmf_draw_text(r, assets.fonts, BMF_VOGUE_EXTRABOLD, title, cx + 19.0f * sc, cy - 74.0f * sc,
                      bmf_fit(BMF_VOGUE_EXTRABOLD, title, 27.0f, 320.0f * sc), ink, true);
    }
    if (fx_id >= 0)
        draw_contract_frame(r, assets, fx_id, cx, cy, sc);

    if (text_a > 0.01f)
    {
        char msg[128];
        std::snprintf(msg, sizeof(msg), tr("You got the %s soul contract!"), tr(BOSS_PROPER[bi]));
        const SDL_Color cream = {240, 232, 210, (Uint8)(text_a * 255.0f)};
        bmf_draw_text(r, assets.fonts, BMF_MEMPHIS_MEDIUM, msg, 640.0f, 676.0f, 26.0f, cream, true);
    }
    if (st.confirm_a > 0.01f)
    {
        const Uint8 ca = (Uint8)(st.confirm_a * 255.0f);
        const SDL_Color gcol = {245, 224, 150, ca};
        bmf_draw_text_right(r, assets.fonts, BMF_MEMPHIS_MEDIUM, tr("Z : CONFIRM"), 1244.0f, 676.0f, 19.0f, gcol);
    }

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}
