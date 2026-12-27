#include "worldmap.h"
#include "render.h"
#include "world2_map_atlas.h"
#include <algorithm>

// Inkwell Isle Two (scene_map_world_2.unity). El terreno fijo viene horneado en w2_base; lo demas son las capas de
// W2_LAYERS, ya en orden: las del suelo, las que se ordenan con el jugador por su altura (MapSprite pone z = y) y las
// que siempre van encima.
static_assert(W2_PAGES == MAP2_ATLAS_PAGES, "hojas del mapa 2 (tools/pack_world2_map.py)");
static_assert(MAP2_TILES == 4, "mosaico de 2x2");

namespace
{
constexpr int8_t GATE_MAUSOLEUM = W2_GATES;
constexpr int BOSSES = 5; // las compuertas 0 a 4 son jefes; las otras dos, Run & Gun

enum Flash : uint8_t { FLASH_NONE, FLASH_WHITE, FLASH_BLACK };

float screen_x(const MapState &ms, float wx) { return (wx - ms.cam_x) * MAP_PX_PER_UNIT + 640.0f; }
float screen_y(const MapState &ms, float wy) { return 360.0f - (wy - ms.cam_y) * MAP_PX_PER_UNIT; }

uint32_t mix(uint32_t v)
{
    v = (v ^ (v >> 15)) * 2246822519u;
    v = (v ^ (v >> 13)) * 3266489917u;
    return v ^ (v >> 16);
}

void draw_step(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, const W2Step &step, float wx, float wy,
               Flash flash = FLASH_NONE)
{
    const float px = screen_x(ms, wx), py = screen_y(ms, wy);
    for (int i = step.first; i < step.first + step.count; ++i)
    {
        const SpriteFrame &f = W2_FRAMES[i];
        const SDL_FRect dst = {px + (float)f.ox, py + (float)f.oy, (float)f.w, (float)f.h};
        if (dst.x >= 1280.0f || dst.y >= 720.0f || dst.x + dst.w <= 0.0f || dst.y + dst.h <= 0.0f)
            continue;
        SDL_Texture *tex = assets.w2_pages[f.page].tex;
        if (!tex)
            continue;
        const SDL_Rect src = {f.x, f.y, f.w, f.h};
        if (flash == FLASH_BLACK)
            SDL_SetTextureColorMod(tex, 18, 18, 18);
        SDL_RenderCopyF(r, tex, &src, &dst);
        if (flash == FLASH_BLACK)
            SDL_SetTextureColorMod(tex, 255, 255, 255);
        if (flash == FLASH_WHITE)
        {
            SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
            SDL_SetTextureAlphaMod(tex, 210);
            SDL_RenderCopyF(r, tex, &src, &dst);
            SDL_SetTextureAlphaMod(tex, 255);
            SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
        }
    }
}

const W2Step &anim_step(int anim, float time)
{
    const W2Anim &a = W2_ANIMS[anim];
    return W2_STEPS[a.first + (a.steps > 1 ? (int)(time * a.fps) % a.steps : 0)];
}

// MapWaterWave.wave_cr: la ola gira sin parar y cada segundo y pico salta a otro punto de su primer tercio.
float wave_time(int layer, float time)
{
    const uint32_t seed = mix((uint32_t)layer + 1u);
    const float period = 0.9f + (float)(seed & 255u) / 255.0f * 0.45f; // lo que queda del clip y de 0.4 a 1 s de espera
    const float t = time + (float)((seed >> 8) & 255u) / 255.0f * period;
    const int turn = (int)(t / period);
    return t - (float)turn * period + (float)(mix(seed + (uint32_t)turn) & 255u) / 255.0f * 0.15f;
}

// MapLevelDependentObstacle.transition_cr: a los 0.25 s aparece lo nuevo, parpadea en blanco y negro 0.36 s y se quita lo viejo.
bool gate_visible(int gate, W2When when, uint8_t gates, const MapObstacleAnimState *anim)
{
    const bool open = (gates >> gate & 1) != 0;
    if (anim && open && anim->active_gate == gate)
    {
        const float t = anim->phase == 0 ? -1.0f : anim->phase == 1 ? anim->phase_t : 9.0f;
        return when == W2_OPEN ? t >= 0.25f : t < 0.61f;
    }
    const bool shown = open && !(anim && (anim->pending_gates >> gate & 1));
    return shown == (when == W2_OPEN);
}

Flash gate_flash(int gate, const MapObstacleAnimState *anim)
{
    if (!anim || anim->active_gate != gate || anim->phase != 1)
        return FLASH_NONE;
    const float t = anim->phase_t - 0.25f;
    if (t < 0.0f || t >= 0.36f)
        return FLASH_NONE;
    return t < 0.04f || ((int)((t - 0.04f) / 0.04f) & 1) == 0 ? FLASH_WHITE : FLASH_BLACK;
}

void draw_layer(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, const MapWorld2View &view,
                const MapObstacleAnimState *anim, int i)
{
    const W2Layer &l = W2_LAYERS[i];
    Flash flash = FLASH_NONE;
    if (l.gate == GATE_MAUSOLEUM)
    {
        if (view.mausoleum_cleared != (l.when == W2_OPEN))
            return;
    }
    else if (l.gate >= 0)
    {
        if (!gate_visible(l.gate, l.when, view.gates, anim))
            return;
        flash = gate_flash(l.gate, anim);
    }
    draw_step(r, ms, assets, anim_step(l.anim, l.wave ? wave_time(i, ms.world_time) : ms.world_time), l.wx, l.wy, flash);
}

// MapFlagpole.Init
int flag_anim(const MapWorld2View &view, int level)
{
    const uint8_t grade = view.grades ? view.grades[level] : 0;
    if (level >= BOSSES)
        return grade >= 14 ? W2_FLAG_RUN_P : grade >= 10 ? W2_FLAG_RUN_A : W2_FLAG_RUN;
    if (view.expert >> level & 1)
        return grade >= 13 ? W2_FLAG_EXPERT_S : W2_FLAG_EXPERT;
    if (view.contracts >> level & 1)
        return grade >= 10 ? W2_FLAG_CONTRACT_A : W2_FLAG_CONTRACT;
    return W2_FLAG_NONE;
}
} // namespace

int worldmap2_gate_count() { return W2_GATES; }

void worldmap2_gate_spot(int gate, float &wx, float &wy)
{
    wx = W2_POOF[gate][0];
    wy = W2_POOF[gate][1];
}

void worldmap_render_world2(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, const MapWorld2View &view,
                            const MapObstacleAnimState *obs_anim, bool show_debug, bool present)
{
    SDL_SetRenderDrawColor(r, 125, 195, 224, 255);
    SDL_RenderClear(r);
    for (int i = 0; i < MAP2_TILES; ++i)
    {
        const SDL_FRect dst = {screen_x(ms, W2_LEFT) + (float)(i % 2 * W2_TILE_W),
                               screen_y(ms, W2_TOP) + (float)(i / 2 * W2_TILE_H), (float)W2_TILE_W, (float)W2_TILE_H};
        if (assets.w2_base[i].tex && dst.x < 1280.0f && dst.y < 720.0f && dst.x + dst.w > 0.0f && dst.y + dst.h > 0.0f)
            SDL_RenderCopyF(r, assets.w2_base[i].tex, nullptr, &dst);
    }

    int layer = 0;
    for (; layer < W2_LAYER_COUNT && W2_LAYERS[layer].band == W2_GROUND; ++layer)
        draw_layer(r, ms, assets, view, obs_anim, layer);
    for (int i = 0; i < BOSSES; ++i)
        if (view.gates >> i & 1)
            draw_step(r, ms, assets, anim_step(W2_FLAG_SHADOW, ms.world_time), W2_FLAG_SPOTS[i].shadow_x, W2_FLAG_SPOTS[i].shadow_y);
    if (!view.coin_taken)
    {
        // MapCoin: la misma moneda de los Run & Gun a la mitad, entre los arbustos.
        const Sprite &coin = assets.card_coin[(int)(ms.world_time / 0.07f) % 16];
        const float w = (float)coin.w * W2_COIN_SCALE, h = (float)coin.h * W2_COIN_SCALE;
        const SDL_FRect dst = {screen_x(ms, W2_COIN_X) - w * 0.5f, screen_y(ms, W2_COIN_Y) - h * 0.5f, w, h};
        if (coin.tex && dst.x < 1280.0f && dst.y < 720.0f && dst.x + w > 0.0f && dst.y + h > 0.0f)
            SDL_RenderCopyF(r, coin.tex, nullptr, &dst);
    }

    // Las capas ya vienen de lejos a cerca: basta con intercalar al jugador y las banderas.
    struct Item { float depth; int8_t flag; }; // flag -1: el jugador
    Item items[W2_GATES + 1];
    int count = 0;
    if (!ms.hidden)
        items[count++] = {ms.y, -1};
    for (int i = 0; i < W2_GATES; ++i)
        if (view.gates >> i & 1)
            items[count++] = {W2_FLAG_SPOTS[i].depth, (int8_t)i};
    std::sort(items, items + count, [](const Item &a, const Item &b) {
        return a.depth != b.depth ? a.depth > b.depth : a.flag > b.flag;
    });
    int next = 0;
    const auto draw_items = [&](float down_to) {
        for (; next < count && items[next].depth > down_to; ++next)
        {
            const int flag = items[next].flag;
            if (flag < 0)
                worldmap_draw_player(r, ms, assets);
            else
                draw_step(r, ms, assets, anim_step(flag_anim(view, flag), ms.world_time), W2_FLAG_SPOTS[flag].wx, W2_FLAG_SPOTS[flag].wy);
        }
    };
    for (; layer < W2_LAYER_COUNT && W2_LAYERS[layer].band == W2_SORTED; ++layer)
    {
        draw_items(W2_LAYERS[layer].depth);
        draw_layer(r, ms, assets, view, obs_anim, layer);
    }
    draw_items(-1000.0f);
    for (; layer < W2_LAYER_COUNT; ++layer)
        draw_layer(r, ms, assets, view, obs_anim, layer);

    if (obs_anim && obs_anim->active_gate >= 0 && obs_anim->active_gate < W2_GATES && obs_anim->phase == 1)
        worldmap_draw_poof(r, ms, assets, obs_anim->phase_t, W2_POOF[obs_anim->active_gate][0], W2_POOF[obs_anim->active_gate][1]);
    if (show_debug)
        draw_box(r, (int)screen_x(ms, ms.x) - 15, (int)screen_y(ms, ms.y) - 15, 30, 30, 80, 255, 80);
    if (present)
        SDL_RenderPresent(r);
}
