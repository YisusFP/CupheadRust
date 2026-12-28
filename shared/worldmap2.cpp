#include "worldmap.h"
#include "render.h"
#include "menu_profile.h"
#include "world2_map_atlas.h"
#include "world3_map_atlas.h"
#include <algorithm>

// Inkwell Isle Two y Three (scene_map_world_2.unity y scene_map_world_3.unity). El terreno fijo viene horneado en
// isle_base; lo demas son capas ya en orden: las del suelo, las que se ordenan con el jugador por su altura (MapSprite
// pone z = y) y las que siempre van encima.
namespace
{
struct IsleArt
{
    float left, right, top, bottom;
    int columns, rows, pages, gates, bosses, flags; // las primeras `bosses` compuertas son jefes; luego van los Run & Gun
    const SpriteFrame *frames;
    const IsleStep *steps;
    const IsleAnim *anims;
    const IsleLayer *layers;
    int layer_count;
    const uint8_t *flag_anims;
    const IsleFlagSpot *flag_spots;
    const float (*poof)[2];
    float coin_x, coin_y, coin_scale;
};
constexpr int MAX_FLAGS = 9;

#define ISLE_ART(W, BOSSES) \
    {W##_LEFT, W##_RIGHT, W##_TOP, W##_BOTTOM, W##_COLUMNS, W##_ROWS, W##_PAGES, W##_GATES, BOSSES, W##_FLAG_COUNT, \
     W##_FRAMES, W##_STEPS, W##_ANIMS, W##_LAYERS, W##_LAYER_COUNT, W##_FLAG_ANIMS, W##_FLAG_SPOTS, W##_POOF, \
     W##_COIN_X, W##_COIN_Y, W##_COIN_SCALE}
const IsleArt ISLES[2] = {ISLE_ART(W2, 5), ISLE_ART(W3, 7)};
#undef ISLE_ART
static_assert(W2_PAGES <= MAP_ISLE_PAGES && W3_PAGES <= MAP_ISLE_PAGES, "hojas de la isla (tools/world_map_pack.py)");
static_assert(W2_COLUMNS * W2_ROWS <= MAP_ISLE_TILES && W3_COLUMNS * W3_ROWS <= MAP_ISLE_TILES, "mosaico del terreno");
static_assert(W2_FLAG_COUNT <= MAX_FLAGS && W3_FLAG_COUNT <= MAX_FLAGS, "banderas");

const IsleArt &art_of(uint8_t world) { return ISLES[world == 3 ? 1 : 0]; }

enum Flash : uint8_t { FLASH_NONE, FLASH_WHITE, FLASH_BLACK };

float screen_x(const MapState &ms, float wx) { return (wx - ms.cam_x) * MAP_PX_PER_UNIT + 640.0f; }
float screen_y(const MapState &ms, float wy) { return 360.0f - (wy - ms.cam_y) * MAP_PX_PER_UNIT; }

uint32_t mix(uint32_t v)
{
    v = (v ^ (v >> 15)) * 2246822519u;
    v = (v ^ (v >> 13)) * 3266489917u;
    return v ^ (v >> 16);
}

void draw_step(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, const IsleStep &step, float wx, float wy,
               Flash flash = FLASH_NONE)
{
    const SpriteFrame *frames = art_of(ms.world).frames;
    const float px = screen_x(ms, wx), py = screen_y(ms, wy);
    for (int i = step.first; i < step.first + step.count; ++i)
    {
        const SpriteFrame &f = frames[i];
        const SDL_FRect dst = {px + (float)f.ox, py + (float)f.oy, (float)f.w, (float)f.h};
        if (dst.x >= 1280.0f || dst.y >= 720.0f || dst.x + dst.w <= 0.0f || dst.y + dst.h <= 0.0f)
            continue;
        SDL_Texture *tex = assets.isle_pages[f.page].tex;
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

const IsleStep &anim_step(const IsleArt &art, int anim, float time)
{
    const IsleAnim &a = art.anims[anim];
    return art.steps[a.first + (a.steps > 1 ? (int)(time * a.fps) % a.steps : 0)];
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
bool gate_visible(int gate, IsleWhen when, uint16_t gates, const MapObstacleAnimState *anim)
{
    const bool open = (gates >> gate & 1) != 0;
    if (anim && open && anim->active_gate == gate)
    {
        const float t = anim->phase == 0 ? -1.0f : anim->phase == 1 ? anim->phase_t : 9.0f;
        return when == ISLE_OPEN ? t >= 0.25f : when == ISLE_OPEN_LATE ? t >= 0.61f : t < 0.61f;
    }
    const bool shown = open && !(anim && (anim->pending_gates >> gate & 1));
    return shown == (when != ISLE_CLOSED);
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

void draw_layer(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, const MapIsleView &view,
                const MapObstacleAnimState *anim, int i)
{
    const IsleArt &art = art_of(ms.world);
    const IsleLayer &l = art.layers[i];
    Flash flash = FLASH_NONE;
    if (l.gate == art.gates) // el mausoleo
    {
        if (view.mausoleum_cleared != (l.when != ISLE_CLOSED))
            return;
    }
    else if (l.gate >= 0)
    {
        if (!gate_visible(l.gate, l.when, view.gates, anim))
            return;
        flash = gate_flash(l.gate, anim);
    }
    draw_step(r, ms, assets, anim_step(art, l.anim, l.wave ? wave_time(i, ms.world_time) : ms.world_time), l.wx, l.wy, flash);
}

// MapFlagpole.Init
IsleFlag flag_kind(const MapIsleView &view, int level, int bosses)
{
    const uint8_t grade = view.grades ? view.grades[level] : 0;
    if (level >= bosses)
        return grade >= 14 ? ISLE_FLAG_RUN_P : grade >= 10 ? ISLE_FLAG_RUN_A : ISLE_FLAG_RUN;
    if (view.expert >> level & 1)
        return grade >= 13 ? ISLE_FLAG_EXPERT_S : ISLE_FLAG_EXPERT;
    if (view.contracts >> level & 1)
        return grade >= 10 ? ISLE_FLAG_CONTRACT_A : ISLE_FLAG_CONTRACT;
    return ISLE_FLAG_NONE;
}
} // namespace

MapIsleView profile_isle_view(const SlotProgress &p)
{
    const auto view = [&](const auto &q) {
        // Los mausoleos II y III todavia no existen: siempre enteros.
        return MapIsleView{profile_unlocked_gates(p), (uint8_t)q.contracts, (uint8_t)q.expert, q.grade, q.hidden_coin, false};
    };
    return profile_map_world(p) == 3 ? view(p.isle3) : view(p.isle2);
}

uint8_t map_entry_coins(const SlotProgress &p, uint8_t entry)
{
    switch (entry)
    {
    case MAP_ENTRY_FOREST: return p.forest_coins;
    case MAP_ENTRY_TREE: return p.tree_coins;
    case MAP_ENTRY_CIRCUS: return p.isle2.coins[0];
    case MAP_ENTRY_FUNHOUSE: return p.isle2.coins[1];
    case MAP_ENTRY_HARBOUR: return p.isle3.coins[0];
    case MAP_ENTRY_MOUNTAIN: return p.isle3.coins[1];
    default: return 0;
    }
}

int worldmap_isle_pages(uint8_t world) { return art_of(world).pages; }
int worldmap_isle_tiles(uint8_t world) { return art_of(world).columns * art_of(world).rows; }
int worldmap_isle_gates(uint8_t world) { return art_of(world).gates; }

void worldmap_isle_gate_spot(uint8_t world, int gate, float &wx, float &wy)
{
    wx = art_of(world).poof[gate][0];
    wy = art_of(world).poof[gate][1];
}

void worldmap_isle_bounds(uint8_t world, float out[4])
{
    const IsleArt &art = art_of(world);
    out[0] = art.left;
    out[1] = art.right;
    out[2] = art.bottom;
    out[3] = art.top;
}

void worldmap_render_isle(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, const MapIsleView &view,
                          const MapObstacleAnimState *obs_anim, bool show_debug, bool present)
{
    const IsleArt &art = art_of(ms.world);
    SDL_SetRenderDrawColor(r, 125, 195, 224, 255);
    SDL_RenderClear(r);
    const int width = (int)((art.right - art.left) * MAP_PX_PER_UNIT + 0.5f), height = (int)((art.top - art.bottom) * MAP_PX_PER_UNIT + 0.5f);
    for (int i = 0; i < art.columns * art.rows; ++i)
    {
        // Los mismos cortes que tools/world_map_pack.py: divisiones enteras.
        const int c = i % art.columns, row = i / art.columns;
        const int x0 = width * c / art.columns, y0 = height * row / art.rows;
        const SDL_FRect dst = {screen_x(ms, art.left) + (float)x0, screen_y(ms, art.top) + (float)y0,
                               (float)(width * (c + 1) / art.columns - x0), (float)(height * (row + 1) / art.rows - y0)};
        if (assets.isle_base[i].tex && dst.x < 1280.0f && dst.y < 720.0f && dst.x + dst.w > 0.0f && dst.y + dst.h > 0.0f)
            SDL_RenderCopyF(r, assets.isle_base[i].tex, nullptr, &dst);
    }

    const auto draw_flag = [&](int i) {
        const IsleFlagSpot &spot = art.flag_spots[i];
        draw_step(r, ms, assets, anim_step(art, art.flag_anims[flag_kind(view, i, art.bosses)], ms.world_time), spot.wx, spot.wy);
    };
    int layer = 0;
    for (; layer < art.layer_count && art.layers[layer].band == ISLE_GROUND; ++layer)
        draw_layer(r, ms, assets, view, obs_anim, layer);
    for (int i = 0; i < art.bosses; ++i)
        if (view.gates >> i & 1)
            draw_step(r, ms, assets, anim_step(art, art.flag_anims[ISLE_FLAG_SHADOW], ms.world_time), art.flag_spots[i].shadow_x, art.flag_spots[i].shadow_y);
    if (!view.coin_taken)
    {
        // MapCoin: la misma moneda de los Run & Gun, mas chica.
        const Sprite &coin = assets.card_coin[(int)(ms.world_time / 0.07f) % 16];
        const float w = (float)coin.w * art.coin_scale, h = (float)coin.h * art.coin_scale;
        const SDL_FRect dst = {screen_x(ms, art.coin_x) - w * 0.5f, screen_y(ms, art.coin_y) - h * 0.5f, w, h};
        if (coin.tex && dst.x < 1280.0f && dst.y < 720.0f && dst.x + w > 0.0f && dst.y + h > 0.0f)
            SDL_RenderCopyF(r, coin.tex, nullptr, &dst);
    }

    // Las capas ya vienen de lejos a cerca: basta con intercalar al jugador y las banderas.
    struct Item { float depth; int8_t flag; }; // flag -1: el jugador
    Item items[MAX_FLAGS + 1];
    int count = 0;
    if (!ms.hidden && ms.over == 0)
        items[count++] = {ms.y, -1};
    for (int i = 0; i < art.flags; ++i)
        if ((view.gates >> i & 1) && art.flag_spots[i].over == 0)
            items[count++] = {art.flag_spots[i].depth, (int8_t)i};
    std::sort(items, items + count, [](const Item &a, const Item &b) {
        return a.depth != b.depth ? a.depth > b.depth : a.flag > b.flag;
    });
    int next = 0;
    const auto draw_items = [&](float down_to) {
        for (; next < count && items[next].depth > down_to; ++next)
        {
            if (items[next].flag < 0)
                worldmap_draw_player(r, ms, assets);
            else
                draw_flag(items[next].flag);
        }
    };
    for (; layer < art.layer_count && art.layers[layer].band == ISLE_SORTED; ++layer)
    {
        draw_items(art.layers[layer].depth);
        draw_layer(r, ms, assets, view, obs_anim, layer);
    }
    draw_items(-1000.0f);
    // Lo de encima, con el jugador en el hueco que le toca si un MapLayerChanger lo subio.
    bool raised = !ms.hidden && ms.over != 0;
    for (; layer < art.layer_count; ++layer)
    {
        if (raised && art.layers[layer].order > ms.over)
        {
            worldmap_draw_player(r, ms, assets);
            raised = false;
        }
        draw_layer(r, ms, assets, view, obs_anim, layer);
    }
    if (raised)
        worldmap_draw_player(r, ms, assets);
    for (int i = 0; i < art.flags; ++i)
        if ((view.gates >> i & 1) && art.flag_spots[i].over != 0)
            draw_flag(i);

    if (obs_anim && obs_anim->active_gate >= 0 && obs_anim->active_gate < art.gates && obs_anim->phase == 1)
        worldmap_draw_poof(r, ms, assets, obs_anim->phase_t, art.poof[obs_anim->active_gate][0], art.poof[obs_anim->active_gate][1]);
    if (show_debug)
        draw_box(r, (int)screen_x(ms, ms.x) - 15, (int)screen_y(ms, ms.y) - 15, 30, 30, 80, 255, 80);
    if (present)
        SDL_RenderPresent(r);
}
