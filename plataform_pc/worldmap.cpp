#include "worldmap.h"
#include "worldmap_depth.h"
#include "render.h"
#include "render_anim.h"
#include <cstdio>

static inline float map_to_screen_x(const MapState &ms, float wx)
{
    return (wx - ms.cam_x) * MAP_PX_PER_UNIT + 640.0f;
}

static inline float map_to_screen_y(const MapState &ms, float wy)
{
    return 360.0f - (wy - ms.cam_y) * MAP_PX_PER_UNIT;
}

void worldmap_load_assets(SDL_Renderer *r, WorldMapAssets &assets, bool mugman_palette)
{
    if (assets.loaded)
    {
        if (assets.cuphead_is_mugman != mugman_palette)
        {
            free_sprite(assets.cuphead);
            assets.cuphead = load_sprite(r, "assets/map_cuphead_atlas.png", SDL_BLENDMODE_BLEND, mugman_palette);
            assets.cuphead_is_mugman = mugman_palette;
        }
        return;
    }
    char path[96];
    for (int i = 0; i < MAP_TILE_COUNT; i++)
    {
        std::snprintf(path, sizeof(path), "assets/map_w1_base_%d.png", i);
        assets.base_tiles[i] = load_sprite(r, path, SDL_BLENDMODE_NONE);
        std::snprintf(path, sizeof(path), "assets/map_w1_top_%d.png", i);
        assets.top_tiles[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    for (int i = 0; i < W1_ENT_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/world1_sprites/w1_entities_atlas_%d.png", i);
        assets.ent_pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    for (int i = 0; i < W1_WAT_PAGES; i++)
    {
        std::snprintf(path, sizeof(path), "assets/world1_sprites/w1_water_atlas_%d.png", i);
        assets.wat_pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    assets.cuphead = load_sprite(r, "assets/map_cuphead_atlas.png", SDL_BLENDMODE_BLEND, mugman_palette);
    assets.cuphead_is_mugman = mugman_palette;
    assets.entry_font_pages[0] = load_sprite(r, "assets/end_atlas_0.png", SDL_BLENDMODE_BLEND);
    for (int i = 0; i < 4; i++)
    {
        std::snprintf(path, sizeof(path), "assets/map_ui/bubble_%03d.png", i + 1);
        assets.bubble[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    assets.bubble_stem = load_sprite(r, "assets/map_ui/bubble_stem.png", SDL_BLENDMODE_BLEND);
    assets.sfx_card_move = load_wav("assets/audio/sfx_menu_move.wav");
    assets.sfx_card_confirm = load_wav("assets/audio/sfx_menu_confirm.wav");
    assets.sfx_card_back = load_wav("assets/audio/sfx_menu_back.wav");
    assets.card_bg = load_sprite(r, "assets/map_ui/card_bg.png", SDL_BLENDMODE_BLEND);
    assets.card_in = load_sprite(r, "assets/map_ui/card_in.png", SDL_BLENDMODE_BLEND);
    assets.card_tilde = load_sprite(r, "assets/map_ui/card_tilde.png", SDL_BLENDMODE_BLEND);
    assets.card_legal = load_sprite(r, "assets/map_ui/card_legal.png", SDL_BLENDMODE_BLEND);
    assets.card_fader = load_sprite(r, "assets/map_ui/card_fader.png", SDL_BLENDMODE_BLEND);
    assets.glyph_circle = load_sprite(r, "assets/map_ui/glyph_circle.png", SDL_BLENDMODE_BLEND);
    assets.card_title[0] = load_sprite(r, "assets/map_ui/title_botanic.png", SDL_BLENDMODE_BLEND);
    assets.card_title[1] = load_sprite(r, "assets/map_ui/title_ruse.png", SDL_BLENDMODE_BLEND);
    for (int i = 0; i < 6; i++)
    {
        std::snprintf(path, sizeof(path), "assets/audio/sfx_map_step_%02d.wav", i + 1);
        assets.sfx_step[i] = load_wav(path);
    }
    assets.loaded = true;
}

void worldmap_free_assets(WorldMapAssets &assets)
{
    if (!assets.loaded)
        return;
    for (int i = 0; i < MAP_TILE_COUNT; i++)
    {
        free_sprite(assets.base_tiles[i]);
        free_sprite(assets.top_tiles[i]);
    }
    for (int i = 0; i < W1_ENT_PAGES; i++)
        free_sprite(assets.ent_pages[i]);
    for (int i = 0; i < W1_WAT_PAGES; i++)
        free_sprite(assets.wat_pages[i]);
    free_sprite(assets.cuphead);
    free_sprite(assets.entry_font_pages[0]);
    for (int i = 0; i < 4; i++)
        free_sprite(assets.bubble[i]);
    free_sprite(assets.bubble_stem);
    free_wav(&assets.sfx_card_move);
    free_wav(&assets.sfx_card_confirm);
    free_wav(&assets.sfx_card_back);
    free_sprite(assets.card_bg);
    free_sprite(assets.card_in);
    free_sprite(assets.card_tilde);
    free_sprite(assets.card_legal);
    free_sprite(assets.card_fader);
    free_sprite(assets.glyph_circle);
    free_sprite(assets.card_title[0]);
    free_sprite(assets.card_title[1]);
    for (int i = 0; i < 6; i++)
        free_wav(&assets.sfx_step[i]);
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
    for (int row = 0; row < 2; row++)
    {
        for (int col = 0; col < 2; col++)
        {
            int idx = row * 2 + col;
            if (!tiles[idx].tex)
                continue;
            float x = org_sx + (float)(col * MAP_TILE_W);
            float y = org_sy + (float)(row * MAP_TILE_H);
            if (x + (float)MAP_TILE_W < 0.0f || x > 1280.0f || y + (float)MAP_TILE_H < 0.0f || y > 720.0f)
                continue;
            SDL_FRect dst = {x, y, (float)MAP_TILE_W, (float)MAP_TILE_H};
            SDL_RenderCopyF(r, tiles[idx].tex, nullptr, &dst);
        }
    }
}

static void draw_water_animations(SDL_Renderer *r, const MapState &ms, const Sprite wat_pages[])
{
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
}

static void draw_map_entity(SDL_Renderer *r, const MapState &ms, const Sprite ent_pages[],
                            const W1EntityInstance &ei)
{
    const SpriteAnimDef &a = W1_ENT_ANIMS[ei.anim_id];
    int local = pick_anim_frame(a, ms.world_time, false);
    const SpriteFrame &f = W1_ENT_FRAMES[W1_ENT_SEQ[a.start + local]];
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

static void draw_map_dust(SDL_Renderer *r, const MapState &ms, SDL_Texture *cup_tex)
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
        const SpriteFrame &f = MAP_CUP_FRAMES[fidx];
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

static void draw_map_cuphead(SDL_Renderer *r, const MapState &ms, SDL_Texture *cup_tex)
{
    if (!cup_tex)
        return;
    int dir = (ms.dir <= 4) ? (int)ms.dir : 4;
    int aid = (ms.walking ? MAP_WALK_UP : MAP_IDLE_UP) + dir;
    const SpriteAnimDef &anim = MAP_CUP_ANIMS[aid];
    int local = pick_anim_frame(anim, ms.anim_time, false);
    const SpriteFrame &f = MAP_CUP_FRAMES[anim.start + local];
    float sx = map_to_screen_x(ms, ms.x);
    float sy = map_to_screen_y(ms, ms.y);
    float draw_x = ms.flip_x ? (sx - (float)f.ox - (float)f.w) : (sx + (float)f.ox);
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {draw_x, sy + (float)f.oy, (float)f.w, (float)f.h};
    SDL_RendererFlip flip = ms.flip_x ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
    SDL_RenderCopyExF(r, cup_tex, &src, &dst, 0.0, nullptr, flip);
}

static void draw_map_depth_layers(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets)
{
    enum class Kind { Bridge, Entity, Player };
    struct DrawItem { float depth; Kind kind; int index; };
    constexpr int bridge_count = sizeof(MAP_BRIDGE_DEPTH) / sizeof(MAP_BRIDGE_DEPTH[0]);
    DrawItem items[bridge_count + W1_ENTITY_COUNT + 1];
    int count = 0;
    const float player_x = (ms.x - MAP_ORG_X) * MAP_PX_PER_UNIT;
    // The animation pivot is above the soles in the map atlas.
    const float player_foot_depth = (MAP_ORG_Y - ms.y) * MAP_PX_PER_UNIT + 15.0f;

    for (int i = 0; i < bridge_count; ++i)
        items[count++] = {MAP_BRIDGE_DEPTH[i].depth_at(player_x), Kind::Bridge, i};

    for (int i = 0; i < W1_ENTITY_COUNT; ++i)
    {
        const W1EntityInstance &entity = W1_ENTITIES[i];
        if (entity.ground_decal)
            draw_map_entity(r, ms, assets.ent_pages, entity);
        else
            items[count++] = {(MAP_ORG_Y - entity.sort_y) * MAP_PX_PER_UNIT, Kind::Entity, i};
    }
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
            case Kind::Entity:
                draw_map_entity(r, ms, assets.ent_pages, W1_ENTITIES[item.index]);
                break;
            case Kind::Player:
                draw_map_dust(r, ms, assets.cuphead.tex);
                draw_map_cuphead(r, ms, assets.cuphead.tex);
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
                     SDL_Texture *film_grain, bool show_debug, bool present, bool root_pack_cleared)
{
    SDL_SetRenderDrawColor(r, 125, 195, 224, 255);
    SDL_RenderClear(r);

    draw_tile_grid(r, ms, assets.base_tiles);
    draw_water_animations(r, ms, assets.wat_pages);
    if (root_pack_cleared)
    {
        constexpr int CLEAR_FLAG_FRAME = 153; // level_flag_noA_0011
        const SpriteFrame &flag = W1_ENT_FRAMES[CLEAR_FLAG_FRAME];
        if (SDL_Texture *tex = assets.ent_pages[flag.page].tex)
        {
            const SDL_Rect src = {flag.x, flag.y, flag.w, flag.h};
            const SDL_FRect dst = {map_to_screen_x(ms, -2.33f) + flag.ox,
                                   map_to_screen_y(ms, -4.45f) + flag.oy,
                                   (float)flag.w, (float)flag.h};
            SDL_RenderCopyF(r, tex, &src, &dst);
        }
    }
    draw_map_depth_layers(r, ms, assets);
    draw_fixed_foreground(r, ms, assets.top_tiles);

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
