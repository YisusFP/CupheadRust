#include "shop_scene.h"
#include "lang.h"
#include "equip_menu_data.h"
#include "render_anim.h"
#include "shop_atlas.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace
{
Sprite g_shop_atlas[SHOP_SPR_ATLAS_PAGES] = {};
bool g_shop_atlas_tried = false;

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
float g_buy_puff_t = -1.0f;
int g_buy_puff_slot = 0;
float g_drop_puff_t = -1.0f;
int g_drop_puff_slot = 0;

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

float ease_out_sine(float t)
{
    const float c = std::max(0.0f, std::min(1.0f, t));
    return std::sin(c * 1.5707963f);
}

int anim_step_12(float t, int count)
{
    return count <= 1 ? 0 : (int)(t * 12.0f) % count;
}

bool shop_item_has_sold_sprite(uint8_t kind, uint8_t id)
{
    if (kind == SHOP_KIND_WEAPON)
        return id == WEAPON_SPREAD || id == WEAPON_HOMING;
    return id <= 2;
}

float shop_item_y_offset(uint8_t kind, uint8_t id)
{
    if (kind == SHOP_KIND_CHARM)
    {
        if (id == 3) return 60.0f; // P. Sugar
        if (id == 4) return 35.0f; // Twin Heart
        if (id == 5) return 85.0f; // Whetstone
    }
    return 0.0f;
}

int shop_item_sprite(uint8_t kind, uint8_t id, int anim_f, bool purchased, bool selected)
{
    const int f = (anim_f < 0 || anim_f >= 3) ? 0 : anim_f;
    if (kind == SHOP_KIND_WEAPON)
    {
        switch (id)
        {
        case WEAPON_SPREAD:
            return purchased ? SHOP_SPR_SHOP_WEAPON_SPREAD_SOLD
                             : (selected ? (SHOP_SPR_SHOP_WEAPON_SPREAD_0001_GLOW + f) : SHOP_SPR_SHOP_WEAPON_SPREAD_DIM);
        case WEAPON_HOMING:
            return purchased ? SHOP_SPR_SHOP_WEAPON_HOMING_SOLD
                             : (selected ? (SHOP_SPR_SHOP_WEAPON_HOMING_0001_GLOW + f) : SHOP_SPR_SHOP_WEAPON_HOMING_DIM);
        case WEAPON_BOUNCER:
            return (!purchased && selected) ? (SHOP_SPR_SHOP_WEAPON_BOUNCE_0001_GLOW + f) : SHOP_SPR_SHOP_WEAPON_BOUNCE_DIM;
        case WEAPON_CHARGE:
            return (!purchased && selected) ? (SHOP_SPR_SHOP_WEAPON_CHARGE_0001_GLOW + f) : SHOP_SPR_SHOP_WEAPON_CHARGE_DIM;
        case WEAPON_BOOMERANG:
            return (!purchased && selected) ? (SHOP_SPR_SHOP_WEAPON_BOOMERANG_0001_GLOW + f) : SHOP_SPR_SHOP_WEAPON_BOOMERANG_DIM;
        default:
            return SHOP_SPR_SHOP_WEAPON_SPREAD_DIM;
        }
    }
    switch (id)
    {
    case 0:
        return purchased ? SHOP_SPR_SHOP_CHARM_HP_ONE_SOLD
                         : (selected ? (SHOP_SPR_SHOP_CHARM_HP_ONE_0001 + f) : SHOP_SPR_SHOP_CHARM_HP_ONE_DIM);
    case 1:
    {
        static const int COFFEE_GLOW[3] = {
            SHOP_SPR_SHOP_CHARM_COFFEE_0001,
            SHOP_SPR_SHOP_CHARM_COFFEE_0002,
            SHOP_SPR_SHOP_CHARM_COFFEE_0003,
        };
        return purchased ? SHOP_SPR_SHOP_CHARM_COFFEE_SOLD
                         : (selected ? COFFEE_GLOW[f] : SHOP_SPR_SHOP_CHARM_COFFEE_DIM);
    }
    case 2:
        return purchased ? SHOP_SPR_SHOP_CHARM_SMOKE_DASH_SOLD
                         : (selected ? (SHOP_SPR_SHOP_CHARM_SMOKE_DASH_0001 + f) : SHOP_SPR_SHOP_CHARM_SMOKE_DASH_DIM);
    case 3:
        return (!purchased && selected) ? (SHOP_SPR_SHOP_ITEM_SUGARCUBE_0001_GLOW + f) : SHOP_SPR_SHOP_ITEM_SUGARCUBE_0001_DIM;
    case 4:
        return (!purchased && selected) ? (SHOP_SPR_SHOP_ITEM_HP2_0001_GLOW + f) : SHOP_SPR_SHOP_ITEM_HP2_0001_DIM;
    case 5:
        return (!purchased && selected) ? (SHOP_SPR_SHOP_ITEM_WHETSTONE_0001_GLOW + f) : SHOP_SPR_SHOP_ITEM_WHETSTONE_0001_DIM;
    default:
        return SHOP_SPR_SHOP_CHARM_HP_ONE_DIM;
    }
}

void draw_shop_spr(SDL_Renderer *r, int frame_id, float cx, float cy, float scale = 1.0f, Uint8 mod_rgb = 255, Uint8 alpha = 255)
{
#ifdef __PSP__
    const int n = room_tab_count(1, frame_id);
    const SpriteFrame *parts = room_tab_parts(1, frame_id);
    for (int i = 0; i < n; ++i)
    {
        const SpriteFrame &f = parts[i];
        SDL_Texture *tex = g_shop_atlas[f.page].tex;
        if (!tex)
            continue;
        SDL_Rect src = {f.x, f.y, f.w, f.h};
        SDL_FRect dst = {cx + (float)f.ox * scale, cy + (float)f.oy * scale, (float)f.w * scale, (float)f.h * scale};
        SDL_SetTextureColorMod(tex, mod_rgb, mod_rgb, mod_rgb);
        SDL_SetTextureAlphaMod(tex, alpha);
        SDL_RenderCopyF(r, tex, &src, &dst);
        SDL_SetTextureColorMod(tex, 255, 255, 255);
        SDL_SetTextureAlphaMod(tex, 255);
    }
#else
    const SpriteFrame &f = SHOP_SPR_FRAMES[frame_id];
    SDL_Texture *tex = g_shop_atlas[f.page].tex;
    if (!tex)
        return;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {cx + (float)f.ox * scale, cy + (float)f.oy * scale, (float)f.w * scale, (float)f.h * scale};
    SDL_SetTextureColorMod(tex, mod_rgb, mod_rgb, mod_rgb);
    SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyF(r, tex, &src, &dst);
    SDL_SetTextureColorMod(tex, 255, 255, 255);
    SDL_SetTextureAlphaMod(tex, 255);
#endif
}

void draw_price_digit(SDL_Renderer *r, int val, float cx, float cy, Uint8 cr, Uint8 cg, Uint8 cb)
{
    if (val < 1 || val > 9)
        return;
#ifdef __PSP__
    const int fid = SHOP_SPR_SHOPKEEP_NUMBERS_1 + (val - 1);
    const int n = room_tab_count(1, fid);
    const SpriteFrame *parts = room_tab_parts(1, fid);
    for (int i = 0; i < n; ++i)
    {
        const SpriteFrame &f = parts[i];
        SDL_Texture *tex = g_shop_atlas[f.page].tex;
        if (!tex)
            continue;
        SDL_Rect src = {f.x, f.y, f.w, f.h};
        SDL_FRect dst = {cx + (float)f.ox, cy + (float)f.oy, (float)f.w, (float)f.h};
        SDL_SetTextureColorMod(tex, cr, cg, cb);
        SDL_RenderCopyF(r, tex, &src, &dst);
        SDL_SetTextureColorMod(tex, 255, 255, 255);
    }
#else
    const SpriteFrame &f = SHOP_SPR_FRAMES[SHOP_SPR_SHOPKEEP_NUMBERS_1 + (val - 1)];
    SDL_Texture *tex = g_shop_atlas[f.page].tex;
    if (!tex)
        return;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {cx + (float)f.ox, cy + (float)f.oy, (float)f.w, (float)f.h};
    SDL_SetTextureColorMod(tex, cr, cg, cb);
    SDL_RenderCopyF(r, tex, &src, &dst);
    SDL_SetTextureColorMod(tex, 255, 255, 255);
#endif
}
} // namespace

void shop_scene_open(ShopSceneState &sc, uint16_t coins, uint8_t owned_weapons, uint8_t owned_charms)
{
    sc = {};
    const uint8_t clamped_coins = coins > 255 ? 255 : (uint8_t)coins;
    shop_init(&sc.shop, clamped_coins, owned_weapons, owned_charms);
    g_welcome_pending = true;
    g_buy_puff_t = -1.0f;
    g_drop_puff_t = -1.0f;
}

bool shop_scene_update(ShopSceneState &sc, const MenuInput &in, float dt, AudioEngine &audio,
                       const EquipMenuAssets &eq_assets, float sfx_vol)
{
    ensure_shop_audio();
    sc.anim_t += dt;
    if (sc.feedback_t > 0.0f)
        sc.feedback_t = std::max(0.0f, sc.feedback_t - dt);
    if (g_buy_puff_t >= 0.0f)
    {
        g_buy_puff_t += dt;
        if (g_buy_puff_t >= 0.45f)
            g_buy_puff_t = -1.0f;
    }
    if (g_drop_puff_t >= 0.0f)
    {
        g_drop_puff_t += dt;
        if (g_drop_puff_t >= 0.42f)
            g_drop_puff_t = -1.0f;
    }

    if (g_welcome_pending)
    {
        g_welcome_pending = false;
        play_clip_vol(audio, g_shop_audio.welcome, 0.80f * sfx_vol);
    }

    const uint8_t prev_state = sc.shop.state;
    shop_tick(&sc.shop, dt);

    bool bought = false;
    if (sc.shop.state == SHOP_STATE_INIT || sc.shop.state == SHOP_STATE_SELECTING || sc.shop.state == SHOP_STATE_PURCHASING)
    {
        const bool want_exit = in.back || in.delete_pressed
                            || (sc.shop.state == SHOP_STATE_SELECTING && sc.shop.sold_out != 0 && in.confirm);
        if (want_exit)
        {
            shop_exit(&sc.shop);
            play_clip_vol(audio, g_shop_audio.close, 0.72f * sfx_vol);
        }
        else if (sc.shop.state == SHOP_STATE_SELECTING)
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
                if (shop_buy(&sc.shop))
                {
                    sc.feedback_t = 0.40f;
                    sc.feedback_ok = true;
                    g_buy_puff_t = 0.0f;
                    const int ci = std::min<int>(sc.shop.cursor, 4);
                    g_buy_puff_slot = std::min<int>(sc.shop.shelf_pos_idx[ci], 4);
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
        if (sc.shop.restock_slot < sc.shop.shelf_count && sc.shop.restock_slot < 5)
        {
            g_drop_puff_t = 0.0f;
            g_drop_puff_slot = std::min<int>(sc.shop.shelf_pos_idx[sc.shop.restock_slot], 4);
        }
    }
    if (sf & SHOP_SFX_BYE)
        play_clip_vol(audio, g_shop_audio.bye, 0.82f * sfx_vol);

    if (prev_state != SHOP_STATE_EXITED && sc.shop.state == SHOP_STATE_EXITED)
        sc.exit_requested = true;

    return bought;
}

void shop_scene_render(SDL_Renderer *r, const ShopSceneState &sc, const EquipMenuAssets &eq_assets,
                       const WorldMapAssets &map_assets)
{
    ensure_shop_sprites(r);

    SDL_SetRenderDrawColor(r, 26, 16, 12, 255);
    SDL_RenderClear(r);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);

    // scene_shop.unity: todos los layers ambientales centrados en (0, 0) = (640, 360) a escala 1.0
    if (g_shop_atlas[0].tex)
    {
        draw_shop_spr(r, SHOP_SPR_SHOP_BACKGROUND, 640.0f, 360.0f);

        // Porkrind detras del mostrador
        int pig_fid = SHOP_SPR_PIG_IDLE_0001;
        if (sc.shop.pig_state == PIG_WELCOME)
            pig_fid = SHOP_SPR_PIG_WELCOME_0001 + std::min(26, (int)(sc.shop.pig_t * 24.0f));
        else if (sc.shop.pig_state == PIG_NOD)
            pig_fid = SHOP_SPR_PIG_NOD_0000 + std::min(13, (int)(sc.shop.pig_t * 24.0f));
        else if (sc.shop.pig_state == PIG_BYE)
            pig_fid = SHOP_SPR_PIG_GOODBYE_0001 + std::min(33, (int)(sc.shop.pig_t * 24.0f));
        else if (sc.shop.pig_state == PIG_CLOCK)
            pig_fid = SHOP_SPR_PIG_CLOCK_0001 + std::min(22, (int)(sc.shop.pig_t * 20.0f));
        else
            pig_fid = SHOP_SPR_PIG_IDLE_0001 + ping_pong_frame((int)(sc.shop.pig_t * 14.0f), 6);
        draw_shop_spr(r, pig_fid, 640.0f, 360.0f);

        // Pizarron debajo del hueco de la mesa
        draw_shop_spr(r, SHOP_SPR_SHOP_TABLE_CHALKBOARD, 640.0f, 360.0f);

        // Texto del pizarron dentro de la ventana izquierda de la mesa (Solo 1P, revelado al abrir drawers)
        if (!sc.shop.sold_out && sc.shop.shelf_count > 0 && sc.shop.door_t > 0.05f)
        {
            const int ci = std::min<int>(sc.shop.cursor, sc.shop.shelf_count - 1);
            const bool bought_cur = sc.shop.shelf_purchased[ci] != 0;
            const bool can_afford = !bought_cur && sc.shop.coins >= sc.shop.shelf_price[ci];
            const EquipItemText &txt = (sc.shop.shelf_kind[ci] == SHOP_KIND_WEAPON && sc.shop.shelf_id[ci] < EQUIP_WEAPON_COUNT)
                                           ? EQUIP_WEAPON_TEXT[sc.shop.shelf_id[ci]]
                                           : EQUIP_CHARM_TEXT[std::min<int>(sc.shop.shelf_id[ci], EQUIP_CHARM_COUNT - 1)];
            bmf_draw_text_wrapped(r, eq_assets.fonts, BMF_VOGUE_EXTRABOLD, tr(txt.name), 332.3f, 526.0f, 32.0f, 420.0f,
                                  SDL_Color{245, 240, 228, 255}, true);
            bmf_draw_text_wrapped(r, eq_assets.fonts, BMF_VOGUE_EXTRABOLD, tr(bought_cur ? "PURCHASED" : txt.subtext),
                                  342.3f, 566.0f, 22.0f, 460.0f,
                                  bought_cur ? SDL_Color{150, 235, 165, 255} : SDL_Color{240, 224, 178, 255}, true);
            bmf_draw_text_wrapped(r, eq_assets.fonts, BMF_MEMPHIS_MEDIUM,
                                  tr(bought_cur ? "Equip it from the world map!" : txt.desc),
                                  342.3f, 620.0f, 19.0f, 460.0f,
                                  SDL_Color{232, 228, 216, 255}, true, 1.05f);
            if (!bought_cur)
            {
                draw_shop_spr(r, SHOP_SPR_SHOP_CHALK_COIN, 640.0f - 64.3f, 360.0f + 151.1f);
                draw_price_digit(r, sc.shop.shelf_price[ci], 640.0f - 64.2f, 360.0f + 157.8f,
                                 can_afford ? 255 : 230, can_afford ? 235 : 95, can_afford ? 130 : 95);
            }
        }
        else if (sc.shop.sold_out || sc.shop.shelf_count == 0)
        {
            bmf_draw_text(r, eq_assets.fonts, BMF_VOGUE_EXTRABOLD, tr("SOLD OUT!"), 335.0f, 545.0f, 42.0f,
                          SDL_Color{255, 224, 128, 255}, true);
        }

        // Puerta corrediza 1P izquierda (-505, 0) animada; puerta 2P derecha cerrada en 1 jugador
        draw_shop_spr(r, SHOP_SPR_SHOP_DRAWER_RIGHT, 640.0f, 360.0f);
        if (sc.shop.door_t < 0.99f)
        {
            const float clamped = std::max(0.0f, std::min(1.0f, sc.shop.door_t));
            const float bounce = 1.0f - ease_out_bounce(1.0f - clamped);
            draw_shop_spr(r, SHOP_SPR_SHOP_DRAWER_LEFT, 640.0f - 505.0f * bounce, 360.0f);
        }

        // Mesa (marco con ventana transparente) y tela superior
        draw_shop_spr(r, SHOP_SPR_SHOP_TABLE, 640.0f, 360.0f);
        draw_shop_spr(r, SHOP_SPR_SHOP_DRAPED_FABRIC, 640.0f, 360.0f);
    }

    // 5 articulos exactos de PlayerOne/Items sobre la mesa (trasera 0,2,4 luego delantera 1,3)
    if (!sc.shop.sold_out && sc.shop.shelf_count > 0 && g_shop_atlas[0].tex)
    {
        struct ItemSlotPos
        {
            float wx, wy, sh_dx, sh_dy, sh_scale;
            int depth;
        };
        static const ItemSlotPos SLOTS[5] = {
            {-547.8f, 81.5f,  4.9f, -125.0f, 1.00f, 0},
            {-494.5f, 69.3f,  1.0f, -130.3f, 0.65f, 1},
            {-413.2f, 87.8f,  0.7f, -126.1f, 1.10f, 0},
            {-329.4f, 72.0f,  0.0f, -130.1f, 0.70f, 1},
            {-278.7f, 84.8f,  1.6f, -115.9f, 1.15f, 0},
        };
        for (int pass = 0; pass < 2; ++pass)
        {
            for (int i = 0; i < sc.shop.shelf_count && i < 5; ++i)
            {
                const int pos_idx = std::min<int>(sc.shop.shelf_pos_idx[i], 4);
                if (SLOTS[pos_idx].depth != pass)
                    continue;
                const float sx = 640.0f + SLOTS[pos_idx].wx;
                const float sy = 360.0f - SLOTS[pos_idx].wy;
                const bool restocking = (sc.shop.restock_phase != 0 && i == (int)sc.shop.restock_slot);
                const bool sel = (i == (int)sc.shop.cursor) && !restocking;
                const bool bought = sc.shop.shelf_purchased[i] != 0;
                const float fease = ease_out_sine(sc.shop.item_float[i]);
                const float lift = fease * 40.0f;
                const float deny_dip = (sel && sc.shop.cant_buy_t > 0.0f)
                                           ? std::sin(sc.shop.cant_buy_t / 0.35f * 3.1415926f) * 14.0f
                                           : 0.0f;
                const float drop_lift = restocking ? sc.shop.restock_y : 0.0f;
                const float sh_restock = restocking ? sc.shop.restock_shadow : 1.0f;
                const float sh_scale = SLOTS[pos_idx].sh_scale * (1.0f - 0.2f * fease) * sh_restock;
                if (sh_scale > 0.01f)
                {
                    draw_shop_spr(r, SHOP_SPR_SHOP_SHADOW_A_0001,
                                  sx + SLOTS[pos_idx].sh_dx, sy - SLOTS[pos_idx].sh_dy, sh_scale, 255, bought ? 110 : 210);
                }

                const int boil = anim_step_12(sc.anim_t, 3);
                const int spr_id = shop_item_sprite(sc.shop.shelf_kind[i], sc.shop.shelf_id[i], boil, bought, sel);
                const Uint8 tint = (bought && !shop_item_has_sold_sprite(sc.shop.shelf_kind[i], sc.shop.shelf_id[i])) ? 110 : 255;
                const float base_dy = shop_item_y_offset(sc.shop.shelf_kind[i], sc.shop.shelf_id[i]);
                draw_shop_spr(r, spr_id, sx, sy + base_dy - lift - drop_lift + deny_dip, 1.0f, tint, 255);
            }
            for (int pos = 0; pos < 5; ++pos)
            {
                if (SLOTS[pos].depth != pass)
                    continue;
                const float px = 640.0f + SLOTS[pos].wx;
                const float py = 360.0f - SLOTS[pos].wy;
                if (g_buy_puff_t >= 0.0f && g_buy_puff_slot == pos)
                {
                    const int pf = std::min(9, (int)(g_buy_puff_t * 24.0f));
                    const int cf = std::min(7, (int)(g_buy_puff_t * 22.0f));
                    draw_shop_spr(r, SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0001 + pf, px, py - 28.0f);
                    draw_shop_spr(r, SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_A_0001 + cf, px, py - 50.0f);
                }
                if (g_drop_puff_t >= 0.0f && g_drop_puff_slot == pos)
                {
                    const int pf = std::min(9, (int)(g_drop_puff_t * 24.0f));
                    draw_shop_spr(r, SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0001 + pf, px, py + 70.0f, 0.80f, 255, 220);
                }
            }
        }
    }

    // Contador de monedas arriba a la derecha con card_coin funcional
    {
        const int cf = (int)(sc.anim_t / 0.07f) % 16;
        if (map_assets.card_coin[cf].tex)
        {
            const SDL_FRect cdst = {1126.0f, 32.0f, 44.0f, 44.0f};
            SDL_RenderCopyF(r, map_assets.card_coin[cf].tex, nullptr, &cdst);
        }
        char coins_buf[16];
        std::snprintf(coins_buf, sizeof(coins_buf), "x %d", (int)sc.shop.coins);
        bmf_draw_text_right(r, eq_assets.fonts, BMF_VOGUE_EXTRABOLD, coins_buf, 1248.0f, 54.0f, 34.0f,
                            SDL_Color{255, 232, 130, 255});
    }
    if (sc.shop.state == SHOP_STATE_SELECTING)
    {
        const char *hint = sc.shop.sold_out ? "ESC / X / Z: EXIT" : "LEFT/RIGHT: BROWSE   Z: BUY   ESC / X: EXIT";
        bmf_draw_text_right(r, eq_assets.fonts, BMF_VOGUE_EXTRABOLD, tr(hint), 1246.0f, 686.0f, 18.0f,
                            SDL_Color{235, 224, 198, 215});
    }
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}
