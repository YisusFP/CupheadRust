#include "worldmap.h"
#include "render.h"
#include "menu_profile.h"
#include "world2_map_atlas.h"
#include "world3_map_atlas.h"
#include "world4_map_atlas.h"
#ifdef __PSP__
#include "../world4_native_sheets.h"
#endif
#include <algorithm>
#include <cmath>

// Inkwell Isle Two, Three y Hell (scene_map_world_2.unity a scene_map_world_4.unity). El terreno fijo viene horneado en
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
    // Lo que solo tiene el infierno
    float coin_angle;
    const IsleParallax *front;
    int front_count;
    float cam[4]; // Map.cameraProperties.bounds, si no es lo mismo que lo horneado: izquierda, derecha, abajo, arriba
};
constexpr int MAX_FLAGS = 9;

#define ISLE_ART(W, BOSSES) \
    {W##_LEFT, W##_RIGHT, W##_TOP, W##_BOTTOM, W##_COLUMNS, W##_ROWS, W##_PAGES, W##_GATES, BOSSES, W##_FLAG_COUNT, \
     W##_FRAMES, W##_STEPS, W##_ANIMS, W##_LAYERS, W##_LAYER_COUNT, W##_FLAG_ANIMS, W##_FLAG_SPOTS, W##_POOF, \
     W##_COIN_X, W##_COIN_Y, W##_COIN_SCALE, 0.0f, nullptr, 0, {W##_LEFT, W##_RIGHT, W##_BOTTOM, W##_TOP}}
#ifdef __PSP__
// El infierno trae sus propias hojas y tabla, en pixeles de la consola; de W4_* solo se usan las capas y los tiempos.
const SpriteFrame *g_hell_frames = nullptr;
const IsleStep *g_hell_steps = nullptr;
#define HELL_SHEETS W4_NAT_PAGES
#define HELL_FRAMES nullptr
#define HELL_STEPS nullptr
static_assert(sizeof(SpriteFrame) == 14 && sizeof(IsleStep) == 4, "w4_nat.tab");
static_assert(sizeof(W4_STEPS) / sizeof(*W4_STEPS) == W4_NAT_GROUND, "repite pack_world4_native.py");
#else
#define HELL_SHEETS W4_PAGES
#define HELL_FRAMES W4_FRAMES
#define HELL_STEPS W4_STEPS
#endif
#define HELL_ART(W, BOSSES) \
    {W##_LEFT, W##_RIGHT, W##_TOP, W##_BOTTOM, W##_COLUMNS, W##_ROWS, HELL_SHEETS, W##_GATES, BOSSES, W##_FLAG_COUNT, \
     HELL_FRAMES, HELL_STEPS, W##_ANIMS, W##_LAYERS, W##_LAYER_COUNT, W##_FLAG_ANIMS, W##_FLAG_SPOTS, W##_POOF, \
     W##_COIN_X, W##_COIN_Y, W##_COIN_SCALE, W##_COIN_ANGLE, W##_FRONT, W##_FRONT_COUNT, \
     {W##_CAM_LEFT, W##_CAM_RIGHT, W##_CAM_BOTTOM, W##_CAM_TOP}}
const IsleArt ISLES[3] = {ISLE_ART(W2, 5), ISLE_ART(W3, 7), HELL_ART(W4, ISLE4_BOSSES)};
#undef HELL_ART
static_assert(HELL_SHEETS <= MAP_ISLE_PAGES && W4_COLUMNS * W4_ROWS <= MAP_ISLE_TILES && W4_FLAG_COUNT <= MAX_FLAGS, "infierno");
#undef ISLE_ART
static_assert(W2_PAGES <= MAP_ISLE_PAGES && W3_PAGES <= MAP_ISLE_PAGES, "hojas de la isla (tools/world_map_pack.py)");
static_assert(W2_COLUMNS * W2_ROWS <= MAP_ISLE_TILES && W3_COLUMNS * W3_ROWS <= MAP_ISLE_TILES, "mosaico del terreno");
static_assert(W2_FLAG_COUNT <= MAX_FLAGS && W3_FLAG_COUNT <= MAX_FLAGS, "banderas");

const IsleArt &art_of(uint8_t world) { return ISLES[world >= 2 && world <= LAST_WORLD ? world - 2 : 0]; }

enum Flash : uint8_t { FLASH_NONE, FLASH_WHITE, FLASH_BLACK };

// Lo que se ve, en pixeles del mapa: 1280x720 salvo cuando la camara se aleja en el infierno.
float g_view_w = 1280.0f, g_view_h = 720.0f;

float screen_x(const MapState &ms, float wx) { return (wx - ms.cam_x) * MAP_PX_PER_UNIT + 640.0f; }
float screen_y(const MapState &ms, float wy) { return 360.0f - (wy - ms.cam_y) * MAP_PX_PER_UNIT; }

uint32_t mix(uint32_t v)
{
    v = (v ^ (v >> 15)) * 2246822519u;
    v = (v ^ (v >> 13)) * 3266489917u;
    return v ^ (v >> 16);
}

struct Pose { IsleStep step; float scale; }; // un cuadro de una animacion y a cuanto se dibuja

void draw_piece(SDL_Renderer *r, SDL_Texture *tex, const SDL_Rect &src, const SDL_FRect &dst, Flash flash)
{
    if (!tex)
        return;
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

#ifdef __PSP__
constexpr float PSP_X = 480.0f / 1280.0f, PSP_Y = 272.0f / 720.0f;
// Un punto del mapa en pixeles enteros de la consola desde su esquina: lo mismo que `pivot_px` de pack_world4_native.py.
float hell_px(float wx) { return std::floor((wx - W4_LEFT) * MAP_PX_PER_UNIT * PSP_X + 0.5f); }
float hell_py(float wy) { return std::floor((W4_TOP - wy) * MAP_PX_PER_UNIT * PSP_Y + 0.5f); }
// Con la camara en su distancia de siempre, la esquina del mapa cae en un pixel entero, y con ella todo lo demas.
void snap_camera(MapState &ms)
{
    const float x = (W4_LEFT - ms.cam_x) * MAP_PX_PER_UNIT * PSP_X, y = (ms.cam_y - W4_TOP) * MAP_PX_PER_UNIT * PSP_Y;
    ms.cam_x += (x - std::floor(x + 0.5f)) / (MAP_PX_PER_UNIT * PSP_X);
    ms.cam_y -= (y - std::floor(y + 0.5f)) / (MAP_PX_PER_UNIT * PSP_Y);
}

// Un paso del infierno con su pivote en (px, py), en pixeles de la consola desde la esquina del mapa. pose.scale: pixeles por texel.
void draw_hell_step(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, const Pose &pose, float px, float py, Flash flash)
{
    if (!g_hell_frames)
        return;
    const float left = screen_x(ms, W4_LEFT) + px / PSP_X, top = screen_y(ms, W4_TOP) + py / PSP_Y;
    for (int i = pose.step.first; i < pose.step.first + pose.step.count; ++i)
    {
        const SpriteFrame &f = g_hell_frames[i];
        const SDL_FRect dst = {left + (float)f.ox / PSP_X, top + (float)f.oy / PSP_Y, (float)f.w * pose.scale / PSP_X,
                               (float)f.h * pose.scale / PSP_Y};
        if (dst.x < g_view_w && dst.y < g_view_h && dst.x + dst.w > 0.0f && dst.y + dst.h > 0.0f)
            draw_piece(r, assets.isle_pages[f.page].tex, {f.x, f.y, f.w, f.h}, dst, flash);
    }
}
#endif

void draw_step(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, const Pose &pose, float wx, float wy,
               Flash flash = FLASH_NONE)
{
#ifdef __PSP__
    if (ms.world == 4)
        return draw_hell_step(r, ms, assets, pose, hell_px(wx), hell_py(wy), flash);
#endif
    const IsleStep &step = pose.step;
    const SpriteFrame *frames = art_of(ms.world).frames;
    const float px = screen_x(ms, wx), py = screen_y(ms, wy);
    for (int i = step.first; i < step.first + step.count; ++i)
    {
        const SpriteFrame &f = frames[i];
        const SDL_FRect dst = {px + (float)f.ox * pose.scale, py + (float)f.oy * pose.scale, (float)f.w * pose.scale, (float)f.h * pose.scale};
        if (dst.x >= g_view_w || dst.y >= g_view_h || dst.x + dst.w <= 0.0f || dst.y + dst.h <= 0.0f)
            continue;
        draw_piece(r, assets.isle_pages[f.page].tex, {f.x, f.y, f.w, f.h}, dst, flash);
    }
}

Pose anim_step(const IsleArt &art, int anim, float time)
{
    const IsleAnim &a = art.anims[anim];
#ifdef __PSP__
    if (art.anims == W4_ANIMS)
    {
        if (!g_hell_steps)
            return {{0, 0}, 1.0f};
        return {g_hell_steps[a.first + (a.steps > 1 ? (int)(time * a.fps) % a.steps : 0)], (float)W4_NAT_TEXEL[anim]};
    }
#endif
    return {art.steps[a.first + (a.steps > 1 ? (int)(time * a.fps) % a.steps : 0)], a.scale};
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
        return MapIsleView{profile_unlocked_gates(p), (uint8_t)q.contracts, (uint8_t)q.expert, q.grade, q.hidden_coin,
                           profile_mausoleum_cleared(p, profile_map_world(p))};
    };
    return profile_map_world(p) == 4 ? view(p.isle4) : profile_map_world(p) == 3 ? view(p.isle3) : view(p.isle2);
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

#ifdef __PSP__
void worldmap_hell_table(const SpriteFrame *frames, const IsleStep *steps)
{
    g_hell_frames = frames;
    g_hell_steps = frames ? steps : nullptr;
}
#endif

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
    std::copy(art_of(world).cam, art_of(world).cam + 4, out);
}

void worldmap_render_isle(SDL_Renderer *r, const MapState &state, const WorldMapAssets &assets, const MapIsleView &view,
                          const MapObstacleAnimState *obs_anim, bool show_debug, bool present)
{
    const IsleArt &art = art_of(state.world);
    // MapZoomOut: todo el mapa se dibuja a escala `zoom`. El centro de la pantalla pasa de (640, 360) a la mitad de lo que
    // se ve; en vez de cambiar cada cuenta, se corre la camara lo mismo.
    MapState ms = state;
    const float zoom = worldmap_zoom(state);
    float scale_x = 1.0f, scale_y = 1.0f;
    if (zoom != 1.0f)
    {
        SDL_RenderGetScale(r, &scale_x, &scale_y);
        SDL_RenderSetScale(r, scale_x * zoom, scale_y * zoom);
        g_view_w = 1280.0f / zoom;
        g_view_h = 720.0f / zoom;
        ms.cam_x -= (g_view_w - 1280.0f) * 0.5f / MAP_PX_PER_UNIT;
        ms.cam_y += (g_view_h - 720.0f) * 0.5f / MAP_PX_PER_UNIT;
    }
#ifdef __PSP__
    else if (state.world == 4)
        snap_camera(ms);
#endif
    if (state.world == 4)
        SDL_SetRenderDrawColor(r, 0, 0, 0, 255); // MapCamera.m_BackGroundColor
    else
        SDL_SetRenderDrawColor(r, 125, 195, 224, 255);
    SDL_RenderClear(r);
#ifdef __PSP__
    if (state.world == 4 && g_hell_steps)
        draw_hell_step(r, ms, assets, {g_hell_steps[W4_NAT_GROUND], 1.0f}, 0.0f, 0.0f, FLASH_NONE);
#endif
    const int width = (int)((art.right - art.left) * MAP_PX_PER_UNIT + 0.5f), height = (int)((art.top - art.bottom) * MAP_PX_PER_UNIT + 0.5f);
    for (int i = 0; i < art.columns * art.rows; ++i)
    {
        // Los mismos cortes que tools/world_map_pack.py: divisiones enteras.
        const int c = i % art.columns, row = i / art.columns;
        const int x0 = width * c / art.columns, y0 = height * row / art.rows;
        const SDL_FRect dst = {screen_x(ms, art.left) + (float)x0, screen_y(ms, art.top) + (float)y0,
                               (float)(width * (c + 1) / art.columns - x0), (float)(height * (row + 1) / art.rows - y0)};
        if (assets.isle_base[i].tex && dst.x < g_view_w && dst.y < g_view_h && dst.x + dst.w > 0.0f && dst.y + dst.h > 0.0f)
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
        if (coin.tex && dst.x < g_view_w && dst.y < g_view_h && dst.x + w > 0.0f && dst.y + h > 0.0f)
        {
            if (art.coin_angle != 0.0f)
                SDL_RenderCopyExF(r, coin.tex, nullptr, &dst, -art.coin_angle, nullptr, SDL_FLIP_NONE);
            else
                SDL_RenderCopyF(r, coin.tex, nullptr, &dst);
        }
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
    // MapParallaxLayer.LateUpdate usa el centro de la camara, sin importar cuanto se aleje.
    for (int i = 0; i < art.front_count; ++i)
    {
        const IsleParallax &p = art.front[i];
        draw_step(r, ms, assets, anim_step(art, p.anim, 0.0f), p.wx + state.cam_x * p.rate, p.wy + state.cam_y * p.rate);
    }
    if (show_debug)
        draw_box(r, (int)screen_x(ms, ms.x) - 15, (int)screen_y(ms, ms.y) - 15, 30, 30, 80, 255, 80);
    if (zoom != 1.0f)
    {
        SDL_RenderSetScale(r, scale_x, scale_y);
        g_view_w = 1280.0f;
        g_view_h = 720.0f;
    }
    if (present)
        SDL_RenderPresent(r);
}
