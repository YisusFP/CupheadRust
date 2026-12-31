#include "shop_scene.h"
#include "lang.h"
#include "equip_menu_data.h"
#include "shop_atlas.h"
#include "shop_extra_atlas.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <utility>

namespace
{
Sprite g_shop_atlas[SHOP_SPR_ATLAS_PAGES] = {};
bool g_shop_atlas_tried = false;
#ifndef __PSP__
Sprite g_shop_extra = {}; // en la PSP va dentro de shop_nat
#endif

struct ShopAudioBank
{
    bool loaded;
    SoundClip welcome;
    SoundClip bye;
    SoundClip nod;
    SoundClip open;
    SoundClip close;
    SoundClip move;
    SoundClip buy;
    SoundClip drop;
};
ShopAudioBank g_shop_audio = {};
bool g_welcome_pending = false;

// Lo que suelta un articulo al comprarlo (BuyAnimation.prefab) y al caer el siguiente (Poof_Dust.prefab).
struct Puff
{
    float t = -1.0f; // menos de 0: no hay
    float x, y;      // en unidades, desde el centro de la pantalla y hacia arriba
    bool charm;      // los amuletos van delante de las armas
};
struct FlyingCoin // ShopSceneBuyCoin
{
    float vx, vy, spin_x, spin_y;
    bool side; // CoinB
};
Puff g_buy, g_dust;
FlyingCoin g_coins[3];
uint32_t g_seed = 1;

void ensure_shop_sprites(SDL_Renderer *r)
{
    if (g_shop_atlas_tried)
        return;
    g_shop_atlas_tried = true;
    char path[64];
    for (int i = 0; i < SHOP_SPR_ATLAS_PAGES; ++i)
    {
#ifdef __PSP__
        std::snprintf(path, sizeof(path), "assets/shop_nat_atlas_%d.png", i);
#else
        std::snprintf(path, sizeof(path), "assets/shop_atlas_%d.png", i);
#endif
        g_shop_atlas[i] = load_sprite(r, path);
    }
#ifndef __PSP__
    g_shop_extra = load_sprite(r, "assets/shop_extra_atlas.png");
#endif
}

void ensure_shop_audio()
{
    if (g_shop_audio.loaded)
        return;
    g_shop_audio.loaded = true;
    g_shop_audio.welcome = load_wav("assets/audio/sfx_shop_welcome.wav");
    g_shop_audio.bye = load_wav("assets/audio/sfx_shop_bye.wav");
    g_shop_audio.nod = load_wav("assets/audio/sfx_shop_nod.wav");
    g_shop_audio.open = load_wav("assets/audio/sfx_shop_open.wav");
    g_shop_audio.close = load_wav("assets/audio/sfx_shop_close.wav");
    g_shop_audio.move = load_wav("assets/audio/sfx_shop_move.wav");
    g_shop_audio.buy = load_wav("assets/audio/sfx_shop_buy.wav");
    g_shop_audio.drop = load_wav("assets/audio/sfx_shop_item_drop.wav");
}

void play_clip_vol(AudioEngine &audio, const SoundClip &clip, float vol)
{
    if (!clip.data)
        return;
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    audio_play_sfx_unlocked(&audio, &clip, vol);
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

float ease_out_bounce(float t)
{
    if (t < 1.0f / 2.75f)
        return 7.5625f * t * t;
    if (t < 2.0f / 2.75f)
    {
        t -= 1.5f / 2.75f;
        return 7.5625f * t * t + 0.75f;
    }
    if (t < 2.5f / 2.75f)
    {
        t -= 2.25f / 2.75f;
        return 7.5625f * t * t + 0.9375f;
    }
    t -= 2.625f / 2.75f;
    return 7.5625f * t * t + 0.984375f;
}

float ease_in_out_sine(float t)
{
    return 0.5f - 0.5f * std::cos(std::max(0.0f, std::min(1.0f, t)) * 3.1415926f);
}

float random_between(float lo, float hi)
{
    g_seed = g_seed * 1664525u + 1013904223u;
    return lo + (hi - lo) * (float)(g_seed >> 16) / 65535.0f;
}

const int EXTRA = SHOP_SPR_FRAME_COUNT; // los dibujos de shop_extra_atlas van detras de los de shop_atlas

// Cada prefab de articulo. Las alturas son de sus hijos Inactive/Selected; la sombra se queda en la mesa.
struct ItemArt
{
    int dim, glow[3];
    float y;                    // Inactive y Selected
    float puff_x, puff_y;       // centro del dibujo apagado: ahi sale BuyAnimation
    int shadow;
    float shadow_x, shadow_y, shadow_scale;
    Uint8 shadow_alpha;
};
#define GLOW(a) {SHOP_SPR_SHOP_##a##_0001_GLOW, SHOP_SPR_SHOP_##a##_0002_GLOW, SHOP_SPR_SHOP_##a##_0003_GLOW}
#define PLAIN(a) {SHOP_SPR_SHOP_##a##_0001, SHOP_SPR_SHOP_##a##_0002, SHOP_SPR_SHOP_##a##_0003}
const ItemArt WEAPON_ART[EQUIP_WEAPON_COUNT] = { // por WEAPON_*
    {},
    {SHOP_SPR_SHOP_WEAPON_SPREAD_DIM, GLOW(WEAPON_SPREAD), 0.0f, 0.0f, -23.0f, SHOP_SPR_SHOP_SHADOW_B_0001, 0.7f, -126.1f, 1.2f, 255},
    {SHOP_SPR_SHOP_WEAPON_HOMING_DIM, GLOW(WEAPON_HOMING), 0.0f, 6.5f, 2.5f, SHOP_SPR_SHOP_SHADOW_C_0001, 4.9f, -125.0f, 1.0f, 255},
    {SHOP_SPR_SHOP_WEAPON_BOUNCE_DIM, GLOW(WEAPON_BOUNCE), 0.0f, 1.5f, -33.5f, SHOP_SPR_SHOP_SHADOW_C_0001, -2.8f, -123.0f, 1.1f, 255},
    {SHOP_SPR_SHOP_WEAPON_CHARGE_DIM, GLOW(WEAPON_CHARGE), 0.0f, -1.0f, -15.5f, SHOP_SPR_SHOP_SHADOW_C_0001, -1.9f, -122.0f, 0.95f, 255},
    {SHOP_SPR_SHOP_WEAPON_BOOMERANG_DIM, GLOW(WEAPON_BOOMERANG), 0.0f, 3.0f, -5.0f, SHOP_SPR_SHOP_SHADOW_C_0001, 1.6f, -115.9f, 1.3f, 255},
};
const ItemArt CHARM_ART[EQUIP_CHARM_COUNT] = { // en el orden de EQUIP_CHARM_TEXT
    {SHOP_SPR_SHOP_CHARM_HP_ONE_DIM, PLAIN(CHARM_HP_ONE), 0.0f, 1.5f, -35.5f, SHOP_SPR_SHOP_SHADOW_B_0001, 1.0f, -130.3f, 0.6f, 255},
    {SHOP_SPR_SHOP_CHARM_COFFEE_0001_DIM, GLOW(CHARM_COFFEE), -64.0f, 1.0f, -69.0f, SHOP_SPR_SHOP_SHADOW_C_0001, 0.6f, -128.1f, 1.0f, 255},
    {SHOP_SPR_SHOP_CHARM_SMOKE_DASH_DIM, PLAIN(CHARM_SMOKE_DASH), 0.0f, 5.5f, -74.0f, SHOP_SPR_SHOP_SHADOW_A_0001, 0.0f, -130.1f, 0.7f, 255},
    {SHOP_SPR_SHOP_ITEM_SUGARCUBE_0001_DIM, GLOW(ITEM_SUGARCUBE), -68.7f, -3.5f, -68.7f, SHOP_SPR_SHOP_SHADOW_A_0001, -2.2f, -130.7f, 1.0f, 213},
    {SHOP_SPR_SHOP_ITEM_HP2_0001_DIM, GLOW(ITEM_HP2), -40.6f, -2.0f, -35.1f, SHOP_SPR_SHOP_SHADOW_B_0001, -0.1f, -132.9f, 0.65f, 255},
    {SHOP_SPR_SHOP_ITEM_WHETSTONE_0001_DIM, GLOW(ITEM_WHETSTONE), -89.6f, -2.5f, -92.6f, SHOP_SPR_SHOP_SHADOW_B_0001, -0.7f, -125.7f, 1.25f, 255},
};
#undef GLOW
#undef PLAIN

const float ITEM_LIFT = 40.0f; // ShopSceneItem.Init: endPosition
// Los cinco articulos de PlayerOne/Items: arma, amuleto, arma, amuleto, arma.
const float SLOT_POS[5][2] = {{-547.8f, 81.5f}, {-494.5f, 69.3f}, {-413.2f, 87.8f}, {-329.4f, 72.0f}, {-278.7f, 84.8f}};

const ItemArt &item_art(const ShopState &st, int i)
{
    return st.shelf_kind[i] == SHOP_KIND_WEAPON ? WEAPON_ART[std::min<int>(st.shelf_id[i], EQUIP_WEAPON_COUNT - 1)]
                                                : CHARM_ART[std::min<int>(st.shelf_id[i], EQUIP_CHARM_COUNT - 1)];
}

const float *slot_pos(const ShopState &st, int i)
{
    return SLOT_POS[std::min<int>(st.shelf_pos_idx[i], 4)];
}

/// El elegido brilla; el que viene cayendo tambien (su prefab trae Selected encendido).
bool item_glows(const ShopState &st, int i)
{
    if (st.restock_phase != 0 && i == (int)st.restock_slot)
        return true;
    return i == (int)st.cursor && (st.state == SHOP_STATE_SELECTING || (st.state == SHOP_STATE_INIT && st.door_t > 0.0f));
}

/// cantBuy_cr: baja 10 unidades a 1 por cuadro, espera 0,1 s y sube a 1,5 por cuadro.
float cant_buy_dip(float left)
{
    const float up = left * 90.0f; // lo que falta por subir
    const float down = (10.0f / 60.0f + 0.1f + 7.0f / 60.0f - left) * 60.0f;
    return left > 0.0f ? std::max(0.0f, std::min(10.0f, std::min(up, down))) : 0.0f;
}

/// Altura del articulo sobre su sitio en la mesa.
float item_height(const ShopState &st, int i)
{
    float y = st.item_float[i] * ITEM_LIFT;
    if (st.restock_phase != 0 && i == (int)st.restock_slot)
        y += st.restock_y;
    if (i == (int)st.cursor)
        y -= cant_buy_dip(st.cant_buy_t);
    return y;
}

/// Un dibujo con su pivote en (x, y), en unidades desde el centro de la pantalla y hacia arriba, como en la escena.
void draw(SDL_Renderer *r, int frame, float x, float y, float sx = 1.0f, float sy = 1.0f, Uint8 alpha = 255)
{
#ifdef __PSP__
    // Hojas de pack_shop.py: un texel por pixel. El pivote cae en un pixel entero; a medio camino se emborrona.
    const float px = std::floor(240.0f + x * 480.0f / 1280.0f + 0.5f), py = std::floor(136.0f - y * 272.0f / 720.0f + 0.5f);
    const float ux = 1280.0f / 480.0f, uy = 720.0f / 272.0f;
    const SpriteFrame *f = room_tab_parts(ROOM_SHOP, frame);
    for (int n = room_tab_count(ROOM_SHOP, frame); n > 0; --n, ++f)
    {
        SDL_Texture *tex = g_shop_atlas[f->page].tex;
        const SDL_FRect dst = {(px + (float)f->ox * sx) * ux, (py + (float)f->oy * sy) * uy, (float)f->w * sx * ux, (float)f->h * sy * uy};
#else
    const SpriteFrame *f = frame < EXTRA ? &SHOP_SPR_FRAMES[frame] : &SHOP_EXTRA_FRAMES[frame - EXTRA];
    {
        SDL_Texture *tex = frame < EXTRA ? g_shop_atlas[f->page].tex : g_shop_extra.tex;
        const SDL_FRect dst = {640.0f + x + (float)f->ox * sx, 360.0f - y + (float)f->oy * sy, (float)f->w * sx, (float)f->h * sy};
#endif
        if (tex)
        {
            const SDL_Rect src = {f->x, f->y, f->w, f->h};
            SDL_SetTextureAlphaMod(tex, alpha);
            SDL_RenderCopyF(r, tex, &src, &dst);
            SDL_SetTextureAlphaMod(tex, 255);
        }
    }
}

#ifdef __PSP__
/// Las letras de la pizarra ya vienen a su tamano en shop_nat: ni se encogen ni hay que leer la hoja comun.
bool native_glyph(SDL_Renderer *r, BitmapFontId id, float size, int glyph, float x, float baseline, SDL_Color col)
{
    const int first = id == BMF_VOGUE_EXTRABOLD && size == SHOP_NAT_NAME_SIZE  ? SHOP_NAT_NAME
                      : id == BMF_VOGUE_EXTRABOLD && size == SHOP_NAT_SUB_SIZE ? SHOP_NAT_SUB
                      : id == BMF_MEMPHIS_MEDIUM && size == SHOP_NAT_DESC_SIZE ? SHOP_NAT_DESC
                      : id == BMF_MEMPHIS_MEDIUM && size == SHOP_NAT_HINT_SIZE ? SHOP_NAT_HINT
                                                                               : -1;
    if (first < 0)
        return false;
    if (room_tab_count(ROOM_SHOP, first + glyph) == 0)
        return true;
    SDL_Texture *tex = g_shop_atlas[room_tab_parts(ROOM_SHOP, first + glyph)->page].tex;
    if (tex)
        SDL_SetTextureColorMod(tex, col.r, col.g, col.b);
    draw(r, first + glyph, x - 640.0f, 360.0f - baseline, 1.0f, 1.0f, col.a);
    if (tex)
        SDL_SetTextureColorMod(tex, 255, 255, 255);
    return true;
}
#endif

/// Cuadro de anim_shop_pig_*, todas a 24 por segundo.
int pig_frame(const ShopState &st)
{
    static const uint8_t IDLE[15] = {0, 0, 0, 1, 2, 3, 4, 4, 5, 5, 5, 4, 3, 2, 1};
    static const uint8_t CLOCK[26] = {0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12,
                                      13, 13, 14, 14, 14, 15, 16, 17, 18, 19, 20, 21, 22};
    const int f = (int)(st.pig_t * 24.0f);
    switch (st.pig_state)
    {
    case PIG_WELCOME:
        return SHOP_SPR_PIG_WELCOME_0001 + std::min(26, f);
    case PIG_NOD:
        return SHOP_SPR_PIG_NOD_0000 + std::min(13, f);
    case PIG_CLOCK:
        return SHOP_SPR_PIG_CLOCK_0001 + CLOCK[std::min(25, f)];
    case PIG_BYE: // el septimo dura dos
        return SHOP_SPR_PIG_GOODBYE_0001 + std::min(33, f > 6 ? f - 1 : f);
    default:
        return SHOP_SPR_PIG_IDLE_0001 + IDLE[f % 15];
    }
}

void start_buy_puff(const ShopState &st)
{
    const int i = std::min<int>(st.cursor, 4);
    const ItemArt &art = item_art(st, i);
    g_buy.t = 0.0f;
    g_buy.x = slot_pos(st, i)[0] + art.puff_x;
    g_buy.y = slot_pos(st, i)[1] + item_height(st, i) + art.puff_y;
    g_buy.charm = st.shelf_kind[i] == SHOP_KIND_CHARM;
    // ShopSceneBuyAnimation enciende tres de seis monedas: tres de cada clase.
    uint8_t left[6] = {0, 0, 0, 1, 1, 1};
    for (int k = 0; k < 3; ++k)
    {
        std::swap(left[k], left[std::min(5, k + (int)random_between(0.0f, (float)(6 - k)))]);
        g_coins[k] = {random_between(-500.0f, 500.0f), random_between(500.0f, 1000.0f), random_between(-500.0f, 500.0f),
                      random_between(-500.0f, 500.0f), left[k] != 0};
    }
}

void start_dust(const ShopState &st)
{
    const int i = std::min<int>(st.restock_slot, 4);
    g_dust.charm = st.shelf_kind[i] == SHOP_KIND_CHARM;
    g_dust.t = 0.0f;
    g_dust.x = slot_pos(st, i)[0];
    // poofOffset. P. Sugar es el unico amuleto que lo trae a -120.
    g_dust.y = slot_pos(st, i)[1] - (g_dust.charm && st.shelf_id[i] != 3 ? 100.0f : 120.0f);
}

void step_puff(Puff &p, float dt, float end)
{
    if (p.t >= 0.0f && (p.t += dt) >= end)
        p.t = -1.0f;
}

void draw_items(SDL_Renderer *r, const ShopSceneState &sc)
{
    const ShopState &st = sc.shop;
    const int count = std::min<int>(st.shelf_count, 5);
    for (int i = 0; i < count; ++i) // las sombras, debajo de todos
    {
        if (st.shelf_purchased[i])
            continue;
        const ItemArt &art = item_art(st, i);
        const bool falling = st.restock_phase != 0 && i == (int)st.restock_slot;
        const float scale = art.shadow_scale * (1.0f - 0.2f * st.item_float[i]) * (falling ? st.restock_shadow : 1.0f);
        if (scale > 0.01f)
            draw(r, art.shadow, slot_pos(st, i)[0] + art.shadow_x, slot_pos(st, i)[1] + art.shadow_y, scale, scale, art.shadow_alpha);
    }
    for (int kind = 0; kind < 2; ++kind) // armas (399 y 400), amuletos (499 y 500); en cada grupo, el que brilla va delante
    {
        const bool charm = kind == 1;
        for (int glow = 0; glow < 2; ++glow)
        {
            for (int i = 0; i < count; ++i)
            {
                if ((st.shelf_kind[i] == SHOP_KIND_CHARM) != charm || st.shelf_purchased[i] || item_glows(st, i) != (glow != 0))
                    continue;
                const ItemArt &art = item_art(st, i);
                draw(r, glow ? art.glow[(int)(sc.anim_t * 12.0f) % 3] : art.dim, slot_pos(st, i)[0],
                     slot_pos(st, i)[1] + art.y + item_height(st, i));
            }
        }
        if (g_dust.t >= 0.0f && g_dust.charm == charm)
            draw(r, EXTRA + SHOP_EXTRA_DUST + std::min(3, (int)(g_dust.t * 12.0f)), g_dust.x, g_dust.y);
        if (g_buy.t >= 0.0f && g_buy.t < 10.0f / 24.0f && g_buy.charm == charm)
            draw(r, SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0001 + (int)(g_buy.t * 24.0f), g_buy.x, g_buy.y);
    }
    if (g_buy.t < 0.0f)
        return;
    for (const FlyingCoin &c : g_coins)
    {
        const float n = g_buy.t * 60.0f; // cada cuadro la gravedad suma 100 a la caida
        const float y = g_buy.y + c.vy * g_buy.t - 50.0f * n * (n - 1.0f) / 60.0f;
        if (y < -420.0f)
            continue;
        const float turn = g_buy.t * 0.0174533f;
        draw(r, (c.side ? SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_B_0001 : SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_A_0001) + (int)(g_buy.t * 24.0f) % 8,
             g_buy.x + (c.vx - 300.0f) * g_buy.t, y, std::fabs(std::cos(c.spin_y * turn)), std::fabs(std::cos(c.spin_x * turn)),
             (Uint8)(255.0f * (1.0f - ease_in_out_sine(g_buy.t))));
    }
}

/// PlayerOne/ShopCanvas: nombre, frase y descripcion, con los tamanos y colores de sus TextMeshPro.
void draw_board(SDL_Renderer *r, const ShopState &st, const EquipMenuAssets &eq)
{
    const char *name = "OUT OF STOCK", *sub = "You've purchased everything!", *desc = "";
    if (st.shelf_count > 0)
    {
        const int i = std::min<int>(st.cursor, st.shelf_count - 1);
        const EquipItemText &txt = st.shelf_kind[i] == SHOP_KIND_WEAPON ? EQUIP_WEAPON_TEXT[std::min<int>(st.shelf_id[i], EQUIP_WEAPON_COUNT - 1)]
                                                                        : EQUIP_CHARM_TEXT[std::min<int>(st.shelf_id[i], EQUIP_CHARM_COUNT - 1)];
        const bool bought = st.state == SHOP_STATE_PURCHASING; // hasta que se elige el siguiente
        name = bought ? "PURCHASED" : txt.name;
        sub = bought ? "Item no longer available!" : txt.subtext;
        desc = bought ? "" : txt.desc;
        draw(r, SHOP_SPR_SHOP_CHALK_COIN, -64.3f, -151.1f);
        const int price = st.shelf_price[i];
        if (price >= 1 && price <= 9)
            draw(r, SHOP_SPR_SHOPKEEP_NUMBERS_1 + price - 1, -64.2f, -157.8f);
    }
    const SDL_Color grey = {226, 226, 226, 255}, white = {255, 255, 255, 255};
    bmf_draw_text(r, eq.fonts, BMF_VOGUE_EXTRABOLD, tr(name), 332.3f, 525.9f, 41.5f, grey);
    bmf_draw_text(r, eq.fonts, BMF_VOGUE_EXTRABOLD, tr(sub), 342.3f, 566.4f, 32.0f, white);
    // DescriptionText va de 26 a 23,1 y encoge hasta caber en su caja: con dos renglones queda en 23,7.
    const char *text = tr(desc);
    const bool tight = bmf_wrapped_lines(BMF_MEMPHIS_MEDIUM, text, 23.7f, 490.0f) > 2;
    bmf_draw_text_wrapped(r, eq.fonts, BMF_MEMPHIS_MEDIUM, text, 342.3f, 613.0f, tight ? 22.0f : 23.7f, 490.0f, white, true, tight ? 0.86f : 1.0f);
}

/// PlayerOne/CurrencyCanvas: la moneda y el numero crecen y vuelven al pagar (scaleCoin_cr).
void draw_currency(SDL_Renderer *r, const ShopState &st)
{
    float scale = 1.21f;
    if (st.state == SHOP_STATE_PURCHASING && st.restock_phase == 0)
    {
        const float n = std::floor(st.state_t * 60.0f + 0.5f);
        scale += 0.03f * std::max(0.0f, n <= 17.0f ? n : 34.0f - n);
    }
    const float x = -568.887f - 16.097f * scale, y = 303.929f + 8.566f * scale;
#ifdef __PSP__
    const float k = scale / SHOP_NAT_HUD, kn = k;
#else
    const float k = scale, kn = scale * 74.8f / 73.0f; // CurrencyNb_Image estira un poco su dibujo
#endif
    draw(r, EXTRA + SHOP_EXTRA_COIN, x, y, k, k);
    draw(r, EXTRA + SHOP_EXTRA_NUMBER + std::min<int>(st.coins, SHOP_EXTRA_COIN - 1), x + 43.8f * scale, y + scale, kn, kn);
}

#ifdef __PSP__
/// UI/Canvas/Layout: CONFIRM y BACK con su boton, pegados a la derecha.
void draw_hints(SDL_Renderer *r, const EquipMenuAssets &eq)
{
    static const struct { const char *text; int button; } HINTS[2] = {{"BACK", SHOP_NAT_CIRCLE}, {"CONFIRM", SHOP_NAT_CROSS}};
    float x = 1248.0f;
    for (const auto &h : HINTS)
    {
        draw(r, h.button, x - 20.0f - 640.0f, 360.0f - 691.0f);
        bmf_draw_text_right(r, eq.fonts, BMF_MEMPHIS_MEDIUM, tr(h.text), x - 50.0f, 691.0f, 22.0f, SDL_Color{255, 255, 255, 255});
        const char *text = tr(h.text);
        x -= 80.0f + bmf_measure_line(BMF_MEMPHIS_MEDIUM, text, text + std::strlen(text), 22.0f / (float)BMF_DEFS[BMF_MEMPHIS_MEDIUM].size);
    }
}
#endif
} // namespace

void shop_scene_open(ShopSceneState &sc, uint16_t coins, uint8_t owned_weapons, uint8_t owned_charms)
{
    sc = {};
    const uint8_t clamped_coins = coins > 255 ? 255 : (uint8_t)coins;
    shop_init(&sc.shop, clamped_coins, owned_weapons, owned_charms);
    ensure_shop_audio(); // con la carga delante: son ocho lecturas de la tarjeta, y en el primer cuadro se notaban
    g_welcome_pending = true;
    g_buy.t = g_dust.t = -1.0f;
}

bool shop_scene_update(ShopSceneState &sc, const MenuInput &in, float dt, AudioEngine &audio,
                       const EquipMenuAssets &eq_assets, float sfx_vol)
{
    ensure_shop_audio();
    sc.anim_t += dt;
    if (sc.feedback_t > 0.0f)
        sc.feedback_t = std::max(0.0f, sc.feedback_t - dt);
    step_puff(g_buy, dt, 1.0f);          // lo que tardan en borrarse las monedas
    step_puff(g_dust, dt, 7.0f / 24.0f); // Poof_Dust sale a 0,5385 de sus 13 cuadros
    ++g_seed;

    if (g_welcome_pending)
    {
        g_welcome_pending = false;
        play_clip_vol(audio, g_shop_audio.welcome, 0.80f * sfx_vol);
    }

    const uint8_t prev_state = sc.shop.state;
    shop_tick(&sc.shop, dt);

    bool bought = false;
    if (sc.shop.state == SHOP_STATE_SELECTING)
    {
        if (in.back || in.delete_pressed)
        {
            shop_exit(&sc.shop);
            play_clip_vol(audio, g_shop_audio.close, 0.72f * sfx_vol);
        }
        else
        {
            if (in.left)
            {
                shop_move(&sc.shop, -1);
            }
            else if (in.right)
            {
                shop_move(&sc.shop, 1);
            }
            else if (in.confirm)
            {
                const ShopState before = sc.shop; // el humo sale de donde estaba flotando
                if (shop_buy(&sc.shop))
                {
                    sc.feedback_t = 0.40f;
                    sc.feedback_ok = true;
                    start_buy_puff(before);
                    bought = true;
                }
                else
                {
                    sc.feedback_t = 0.35f;
                    sc.feedback_ok = false;
                }
            }
        }
    }

    const uint32_t sf = sc.shop.sfx_flags;
    if (sf & SHOP_SFX_OPEN)
        play_clip_vol(audio, g_shop_audio.open, 0.75f * sfx_vol);
    if (sf & SHOP_SFX_MOVE)
        play_clip_vol(audio, g_shop_audio.move, 0.75f * sfx_vol);
    if (sf & SHOP_SFX_BUY)
        play_clip_vol(audio, g_shop_audio.buy, 0.85f * sfx_vol);
    if (sf & SHOP_SFX_NOD)
        play_clip_vol(audio, g_shop_audio.nod, 0.78f * sfx_vol);
    if (sf & SHOP_SFX_CANT_BUY)
        play_clip_vol(audio, eq_assets.sfx_locked, 0.75f * sfx_vol);
    if (sf & SHOP_SFX_DROP)
    {
        play_clip_vol(audio, g_shop_audio.drop, 0.82f * sfx_vol);
        start_dust(sc.shop);
    }
    if (sf & SHOP_SFX_BYE)
        play_clip_vol(audio, g_shop_audio.bye, 0.82f * sfx_vol);

    if (prev_state != SHOP_STATE_EXITED && sc.shop.state == SHOP_STATE_EXITED)
        sc.exit_requested = true;

    return bought;
}

void shop_scene_render(SDL_Renderer *r, const ShopSceneState &sc, const EquipMenuAssets &eq_assets,
                       const WorldMapAssets &)
{
    ensure_shop_sprites(r);
    const ShopState &st = sc.shop;

    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
#ifdef __PSP__
    g_bmf_glyph_hook = native_glyph;
#endif

    // En el orden de scene_shop.unity (m_SortingLayer y m_SortingOrder): Porkrind va delante de la mesa, con el brazo encima.
    draw(r, SHOP_SPR_SHOP_BACKGROUND, 0.0f, 0.0f);
    if (st.door_t > 0.0f) // con la puerta cerrada no se ve la pizarra
    {
        draw(r, SHOP_SPR_SHOP_TABLE_CHALKBOARD, 0.0f, 0.0f);
        draw_board(r, st, eq_assets);
    }
    draw(r, SHOP_SPR_SHOP_DRAWER_RIGHT, 0.0f, 0.0f); // la del segundo jugador no se abre
    // Las dos veces es TweenValue con easeOutBounce, asi que rebota al abrir y tambien al cerrar.
    const float door = st.state == SHOP_STATE_EXITING || st.state == SHOP_STATE_EXITED ? 1.0f - ease_out_bounce(1.0f - st.door_t)
                                                                                      : ease_out_bounce(st.door_t);
    draw(r, SHOP_SPR_SHOP_DRAWER_LEFT, -505.0f * door, 0.0f);
    draw(r, SHOP_SPR_SHOP_TABLE, 0.0f, 0.0f);
    draw(r, SHOP_SPR_SHOP_DRAPED_FABRIC, 0.0f, 0.0f);
    draw(r, pig_frame(st), 0.0f, 0.0f);
    draw_items(r, sc);
    draw_currency(r, st);
#ifdef __PSP__
    draw_hints(r, eq_assets);
    g_bmf_glyph_hook = nullptr;
#else
    char hint[96];
    std::snprintf(hint, sizeof(hint), "Z  %s      ESC  %s", tr("CONFIRM"), tr("BACK"));
    bmf_draw_text_right(r, eq_assets.fonts, BMF_MEMPHIS_MEDIUM, hint, 1248.0f, 691.0f, 22.0f, SDL_Color{255, 255, 255, 255});
#endif
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}
