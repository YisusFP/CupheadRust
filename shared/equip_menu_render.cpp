#include "equip_menu.h"
#include "equip_menu_data.h"
#include "lang.h"
#include "checklist_atlas.h"
#include "render_end.h"
#include "ffi_core.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#ifdef __PSP__
#include "../equip_native.h" // platforms/psp: todo a la resolucion de la consola.
#endif

// Dibujo de MapEquipUICard: la tarjeta (Front o Back_Select) se arma en una textura de 595x668 con las posiciones de
// Map_UI.prefab y luego se copia con la rotacion Y del Container (ancho * |cos|) y el roll de la tarjeta.

namespace
{
constexpr float FRAME_DELAY = 0.07f; // AbstractMapCardIcon.FRAME_DELAY
constexpr float HALF_W = EQUIP_CARD_W * 0.5f;
constexpr float HALF_H = EQUIP_CARD_H * 0.5f;

// Raiz (transform.position) de cada icono del reverso: ahi se ponen el cursor y la marca de equipado.
const float BACK6_ROOT[6][2] = {{-100.0f, 100.0f}, {0.0f, 100.0f}, {100.0f, 100.0f}, {-102.0f, 7.0f}, {0.0f, 7.0f}, {96.0f, 7.0f}};
const float BACK_SUPER_ROOT[3][2] = {{-100.0f, 100.0f}, {0.0f, 100.0f}, {100.0f, 100.0f}};
const float BACK_CURSOR_DX = -3.1499953f, BACK_CURSOR_DY = -0.900007f; // Back_Select/Cursor/Image

#ifdef __PSP__
bool g_back = false; // Cara que se esta dibujando: sus iconos son de otro tamano.
#endif

int anim_frame(float t, int count)
{
    return count <= 1 ? 0 : (int)(t / FRAME_DELAY) % count;
}

// Image de Unity UI: el rect completo del sprite se estira a (w, h) centrado en (lx, ly) (y hacia arriba).
void blit(SDL_Renderer *r, const EquipMenuAssets &a, int frame, float lx, float ly, float w, float h, Uint8 alpha = 255)
{
    if (frame < 0 || frame >= EQ_FRAME_COUNT)
        return;
#ifdef __PSP__
    // Los fondos ya traen su textura (y el 1P de Mugman); los iconos van a su tamano de cada cara.
    switch (frame)
    {
        case EQ_FRONT_CH: case EQ_FRONT_MM: return equip_nat::part(r, equip_nat::Front, HALF_W, HALF_H);
        case EQ_BACK_CH: case EQ_BACK_MM: return equip_nat::part(r, equip_nat::Back, HALF_W, HALF_H);
        case EQ_BACK_6: return equip_nat::part(r, equip_nat::RingSix, HALF_W, HALF_H);
        case EQ_BACK_SUPER: return equip_nat::part(r, equip_nat::RingSuper, HALF_W, HALF_H);
        case EQ_FRONT_NOISE: case EQ_FRONT_MM_1P: case EQ_BACK_NOISE_CH: case EQ_BACK_NOISE_MM: return;
    }
    const bool cursor = frame >= EQ_SELECTOR && frame < EQ_EMPTY;
    const float drawn = !g_back ? (cursor ? 100.0f : EQUIP_FRONT_ICON_SIZE)
                      : cursor  ? 100.0f * EQUIP_BACK_CURSOR_SCALE
                      : frame >= EQ_EQUIP_E && frame < EQ_W_PEASHOT ? EQUIP_E_W : EQUIP_BACK_ICON_SIZE;
    equip_nat::icon(r, frame, g_back, HALF_W + lx, HALF_H - ly, w / drawn, alpha);
#else
    const SpriteFrame &f = EQUIP_FRAMES[frame];
    const EquipRect &rc = EQUIP_RECTS[frame];
    SDL_Texture *tex = a.atlas[f.page].tex;
    if (!tex || rc.w <= 0 || rc.h <= 0)
        return;
    const float ux = w / (float)rc.w, uy = h / (float)rc.h;
    const float x = HALF_W + lx - w * 0.5f + (float)f.ox * ux;
    const float y = HALF_H - ly - h * 0.5f + (float)f.oy * uy;
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = {x, y, (float)f.w * ux, (float)f.h * uy};
    SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyF(r, tex, &src, &dst);
    SDL_SetTextureAlphaMod(tex, 255);
#endif
}

// Una frase con su tamano ya decidido. En PSP, con las letras dibujadas a ese tamano; las que no estan (una traduccion
// encogida o con acentos) salen de la hoja comun.
void line(SDL_Renderer *r, const EquipMenuAssets &a, BitmapFontId id, const char *s, float x, float y, float size,
          SDL_Color col, bool centered)
{
#ifdef __PSP__
    if (equip_nat::text(r, id, s, x, y, size, col, centered))
        return;
#endif
    bmf_draw_text(r, a.fonts, id, s, x, y, size, col, centered);
}

void text(SDL_Renderer *r, const EquipMenuAssets &a, BitmapFontId id, const char *s, float lx, float ly, float size,
          SDL_Color col)
{
    const char *shown = tr(s);
    if (shown != s)
    {
        const float max_w = EQUIP_CARD_W - 95.0f;
        const float fit = bmf_fit(id, shown, size, max_w);
        if (fit < size * 0.85f)
        {
            const float least = size * 0.8f;
            while (size > least && bmf_wrapped_lines(id, shown, size, max_w) > 2)
                size *= 0.96f;
            bmf_draw_text_wrapped(r, a.fonts, id, shown, HALF_W + lx, HALF_H - ly, size,
                                  bmf_balanced_width(id, shown, size, max_w), col, true);
            return;
        }
        size = fit;
    }
    line(r, a, id, shown, HALF_W + lx, HALF_H - ly, size, col, true);
}

// MapEquipUICursor: animacion Locked = sacudida horizontal corta
float locked_shake(const EquipMenuState &st)
{
    return st.locked_t > 0.0f ? std::sin(st.locked_t * 80.0f) * 6.0f * (st.locked_t / 0.25f) : 0.0f;
}

void draw_selector(SDL_Renderer *r, const EquipMenuAssets &a, const EquipMenuState &st, float lx, float ly, float size)
{
    lx += locked_shake(st);
    // Select: el cursor late un instante al equipar
    const float pulse = st.select_t > 0.0f ? 1.0f + 0.08f * (st.select_t / 0.25f) : 1.0f;
    blit(r, a, EQ_SELECTOR + anim_frame(st.anim_t, 3), lx, ly, size * pulse, size * pulse);
    // Shine: 5 cuadros de brillo y luego una pausa
    const float cycle = std::fmod(st.anim_t, 1.4f);
    if (cycle < 5 * FRAME_DELAY)
        blit(r, a, EQ_SHEEN + (int)(cycle / FRAME_DELAY), lx, ly, size, size);
}

int weapon_icon(uint8_t w, float t, bool grey)
{
    if (w > WEAPON_BOOMERANG)
        return EQ_EMPTY;
    return (grey ? EQUIP_WEAPON_ICON_GREY[w] : EQUIP_WEAPON_ICON[w]) + anim_frame(t, 3);
}

int charm_idx_from_id(uint8_t c)
{
    for (int i = 0; i < EQUIP_CHARM_COUNT; ++i)
        if (EQUIP_CHARM_IDS[i] == c)
            return i;
    return -1;
}

int super_idx_from_id(uint8_t s)
{
    for (int i = 0; i < EQUIP_SUPER_COUNT; ++i)
        if (EQUIP_SUPER_IDS[i] == s)
            return i;
    return -1;
}

const char *front_title(const EquipMenuState &st)
{
    switch (st.front_index)
    {
        case EQUIP_SLOT_SHOT_A: return st.shot_a <= WEAPON_BOOMERANG ? EQUIP_WEAPON_TEXT[st.shot_a].name : EQUIP_EMPTY_NAME;
        case EQUIP_SLOT_SHOT_B: return st.shot_b <= WEAPON_BOOMERANG ? EQUIP_WEAPON_TEXT[st.shot_b].name : EQUIP_EMPTY_NAME;
        case EQUIP_SLOT_SUPER:
        {
            const int si = super_idx_from_id(st.super_art);
            return si >= 0 ? EQUIP_SUPER_TEXT[si].name : EQUIP_EMPTY_NAME;
        }
        case EQUIP_SLOT_CHARM:
        {
            const int ci = charm_idx_from_id(st.charm);
            return ci >= 0 ? EQUIP_CHARM_TEXT[ci].name : EQUIP_EMPTY_NAME;
        }
        case EQUIP_SLOT_LIST: return "CHECKLIST";
        default: return EQUIP_EMPTY_NAME;
    }
}

void draw_front(SDL_Renderer *r, const EquipMenuAssets &a, const EquipMenuState &st, bool mugman)
{
#ifdef __PSP__
    g_back = false;
#endif
    blit(r, a, mugman ? EQ_FRONT_MM : EQ_FRONT_CH, 0.0f, 0.0f, EQUIP_CARD_W, EQUIP_CARD_H);
    if (mugman)
        blit(r, a, EQ_FRONT_MM_1P, 218.0f, 247.5f, 111.0f, 133.0f); // Mugman1POverlay (un jugador)
    blit(r, a, EQ_FRONT_NOISE, 0.0f, 0.0f, EQUIP_CARD_W, EQUIP_CARD_H);

    const int ci = charm_idx_from_id(st.charm), si = super_idx_from_id(st.super_art);
    const int icons[5] = {
        weapon_icon(st.shot_a, st.anim_t, false),
        weapon_icon(st.shot_b, st.anim_t, false),
        si >= 0 ? EQUIP_SUPER_ICON[si] + anim_frame(st.anim_t, 3) : EQ_EMPTY,
        ci >= 0 ? EQUIP_CHARM_ICON[ci] + anim_frame(st.anim_t, 3) : EQ_EMPTY,
        EQ_LIST + anim_frame(st.anim_t, 4),
    };
    for (int i = 0; i < 5; ++i)
        blit(r, a, icons[i], EQUIP_FRONT_ICON_X0 + EQUIP_FRONT_ICON_DX * i, EQUIP_FRONT_ICON_Y, EQUIP_FRONT_ICON_SIZE,
             EQUIP_FRONT_ICON_SIZE);
    draw_selector(r, a, st, EQUIP_FRONT_ICON_X0 + EQUIP_FRONT_ICON_DX * st.front_index + EQUIP_FRONT_CURSOR_DX,
                  EQUIP_FRONT_ICON_Y + EQUIP_FRONT_CURSOR_DY, 100.0f);
    text(r, a, BMF_VOGUE_EXTRABOLD, front_title(st), 0.0f, EQUIP_FRONT_TEXT_Y, 34.0f, SDL_Color{75, 75, 75, 255});
}

void draw_back(SDL_Renderer *r, const EquipMenuAssets &a, const EquipMenuState &st, bool mugman)
{
#ifdef __PSP__
    g_back = true;
#endif
    blit(r, a, mugman ? EQ_BACK_MM : EQ_BACK_CH, 0.0f, 0.0f, EQUIP_CARD_W, EQUIP_CARD_H);
    blit(r, a, mugman ? EQ_BACK_NOISE_MM : EQ_BACK_NOISE_CH, 0.0f, EQUIP_BACK_NOISE_Y, EQUIP_CARD_W, 162.0f);
    text(r, a, BMF_MEMPHIS_MEDIUM, EQUIP_SLOT_TITLE[st.back_slot & 3], 0.0f, EQUIP_BACK_HEADER_Y, 50.0f,
         SDL_Color{211, 195, 181, 255});

    const bool super = (st.back_slot == EQUIP_SLOT_SUPER);
    const bool weapons = (st.back_slot == EQUIP_SLOT_SHOT_A || st.back_slot == EQUIP_SLOT_SHOT_B);
    blit(r, a, super ? EQ_BACK_SUPER : EQ_BACK_6, 0.0f, 0.0f, EQUIP_CARD_W, EQUIP_CARD_H);

    const int n = super ? EQUIP_SUPER_COUNT : 6;
    const float (*img)[2] = super ? EQUIP_BACK_SUPER_POS : EQUIP_BACK6_POS;
    const float (*root)[2] = super ? BACK_SUPER_ROOT : BACK6_ROOT;
    int equipped = -1;
    for (int i = 0; i < n; ++i)
    {
        int icon = EQ_EMPTY;
        Uint8 alpha = 255;
        if (weapons)
        {
            const uint8_t w = EQUIP_WEAPON_IDS[i];
            const bool owned = (st.owned_weapons & (1u << w)) != 0;
            const uint8_t mine = (st.back_slot == EQUIP_SLOT_SHOT_A) ? st.shot_a : st.shot_b;
            const uint8_t other = (st.back_slot == EQUIP_SLOT_SHOT_A) ? st.shot_b : st.shot_a;
            if (owned)
            {
                if (w == mine)
                    equipped = i;
                icon = weapon_icon(w, st.anim_t, w == other);
            }
            else
            {
                icon = EQ_EMPTY;
                alpha = 180;
            }
        }
        else if (super)
        {
            const bool owned = (st.unlocked_supers & (1u << i)) != 0;
            if (owned)
            {
                if (st.super_art == EQUIP_SUPER_IDS[i])
                    equipped = i;
                icon = EQUIP_SUPER_ICON[i] + anim_frame(st.anim_t, 3);
            }
            else
            {
                icon = EQ_EMPTY;
                alpha = 180;
            }
        }
        else
        {
            const bool owned = (st.owned_charms & (1u << i)) != 0;
            if (owned)
            {
                if (st.charm == EQUIP_CHARM_IDS[i])
                    equipped = i;
                icon = EQUIP_CHARM_ICON[i] + anim_frame(st.anim_t, 3);
            }
            else
            {
                icon = EQ_EMPTY;
                alpha = 180;
            }
        }
        blit(r, a, icon, img[i][0], img[i][1], EQUIP_BACK_ICON_SIZE, EQUIP_BACK_ICON_SIZE, alpha);
    }
    const int ci = std::min<int>(st.back_index, n - 1);
    draw_selector(r, a, st, root[ci][0] + BACK_CURSOR_DX, root[ci][1] + BACK_CURSOR_DY, 100.0f * EQUIP_BACK_CURSOR_SCALE);
    if (equipped >= 0)
        blit(r, a, EQ_EQUIP_E + anim_frame(st.anim_t, 4), root[equipped][0] + EQUIP_E_DX, root[equipped][1] + EQUIP_E_DY,
             EQUIP_E_W, EQUIP_E_H);

    const bool sel_owned = weapons ? ((st.owned_weapons & (1u << EQUIP_WEAPON_IDS[ci])) != 0)
                         : super   ? ((st.unlocked_supers & (1u << ci)) != 0)
                                   : ((st.owned_charms & (1u << ci)) != 0);
    const EquipItemText locked_txt = {
        "???",
        "",
        super ? "Beat a Mausoleum to unlock." : "Available at Porkrind's Emporium.",
    };
    const EquipItemText &t = !sel_owned ? locked_txt
                           : weapons    ? EQUIP_WEAPON_TEXT[EQUIP_WEAPON_IDS[ci]]
                           : super      ? EQUIP_SUPER_TEXT[ci]
                                        : EQUIP_CHARM_TEXT[ci];
    const SDL_Color dark = {54, 54, 54, 255};
    text(r, a, BMF_VOGUE_EXTRABOLD, t.name, 0.0f, EQUIP_BACK_TITLE_Y, 37.0f, dark);
    text(r, a, BMF_VOGUE_EXTRABOLD, t.subtext, 0.0f, EQUIP_BACK_EX_Y, 28.0f, dark);
    text(r, a, BMF_MEMPHIS_MEDIUM, t.desc, 0.0f, EQUIP_BACK_DESC_Y, 24.0f, dark);
}

Sprite g_chk_atlas = {};
[[maybe_unused]] bool g_chk_atlas_tried = false;

void ensure_chk_atlas(SDL_Renderer *r)
{
#ifdef __PSP__
    // Va en la hoja de la tarjeta. Sus rotulos estan en ingles: con otro idioma se escriben (draw_checklist).
    g_chk_atlas.tex = std::strcmp(tr("CHECKLIST"), "CHECKLIST") ? nullptr : equip_nat::card_sheet();
#else
    if (!g_chk_atlas_tried)
    {
        g_chk_atlas_tried = true;
        g_chk_atlas = load_sprite(r, "assets/checklist_atlas_0.png");
    }
#endif
}

void draw_chk_spr(SDL_Renderer *r, int id, float lx, float ly,
                  Uint8 cr = 255, Uint8 cg = 255, Uint8 cb = 255, Uint8 ca = 255)
{
    if (id < 0 || id >= CHK_FRAME_COUNT)
        return;
#ifdef __PSP__
    // Las casillas y sus marcas no llevan letras: salen en todos los idiomas.
    if (g_chk_atlas.tex || id >= CHK_EQUIP_CHECKLIST_BOX_0001)
        equip_nat::check(r, id, HALF_W + lx, HALF_H - ly, {cr, cg, cb, ca});
#else
    if (!g_chk_atlas.tex)
        return;
    const SpriteFrame &f = CHK_FRAMES[id];
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = {HALF_W + lx + (float)f.ox, HALF_H - ly + (float)f.oy, (float)f.w, (float)f.h};
    SDL_SetTextureColorMod(g_chk_atlas.tex, cr, cg, cb);
    SDL_SetTextureAlphaMod(g_chk_atlas.tex, ca);
    SDL_RenderCopyF(r, g_chk_atlas.tex, &src, &dst);
    SDL_SetTextureColorMod(g_chk_atlas.tex, 255, 255, 255);
    SDL_SetTextureAlphaMod(g_chk_atlas.tex, 255);
#endif
}

const char *chk_grade_str(uint8_t g)
{
    if (g >= 1 && g <= 13)
        return level_grade_name(g);
    if (g == 14)
        return "P";
    return "?";
}

void draw_checklist(SDL_Renderer *r, const EquipMenuAssets &a, const EquipMenuState &st, const SlotProgress *p)
{
    const int world = p ? profile_map_world(*p) : 1; // la lista es la de la isla en la que esta el jugador
    ensure_chk_atlas(r);
    if (g_chk_atlas.tex)
        draw_chk_spr(r, CHK_EQUIP_CHECKLIST_BG, 0.0f, 0.0f);
    else
    {
        // Sin el atlas (o traducido, en PSP) los encabezados se escriben, y asi tambien siguen el idioma.
        blit(r, a, EQ_BACK_CH, 0.0f, 0.0f, EQUIP_CARD_W, EQUIP_CARD_H);
        blit(r, a, EQ_BACK_NOISE_CH, 0.0f, EQUIP_BACK_NOISE_Y, EQUIP_CARD_W, 162.0f);
        text(r, a, BMF_MEMPHIS_MEDIUM, "CHECKLIST", 0.0f, EQUIP_BACK_HEADER_Y, 50.0f, SDL_Color{211, 195, 181, 255});
        const SDL_Color head = {54, 54, 54, 255};
        text(r, a, BMF_VOGUE_EXTRABOLD, world == 4 ? "FINALE" : world == 3 ? "WORLD 3" : world == 2 ? "WORLD 2" : "WORLD 1", 0.0f, 129.0f, 28.0f, head);
        const char *contracts = tr("SOUL CONTRACTS");
        bmf_draw_text(r, a.fonts, BMF_VOGUE_EXTRABOLD, contracts, HALF_W - 200.0f, HALF_H - 86.0f, 20.0f, head, false);
        text(r, a, BMF_VOGUE_EXTRABOLD, "GRADE", 117.5f, 86.0f, 20.0f, head);
        text(r, a, BMF_VOGUE_EXTRABOLD, "TIME", 198.0f, 86.0f, 20.0f, head);
    }

    // Franja de pestanas de mundos (Map_UI.prefab: Icons ap=(-190, +129), World1..Finale en +0/+130/+250/+364)
    const int sel_f = ((int)(st.anim_t * 12.0f)) % 3;
    static const float TAB_X[4] = {-190.0f, -60.0f, 60.0f, 174.0f};
    draw_chk_spr(r, CHK_EQUIP_CHECKLIST_SELECTOR_0001 + sel_f, TAB_X[world - 1], 129.0f);
    draw_chk_spr(r, world > 1 ? CHK_EQUIP_CHECKLIST_WORLD_1_DARK : CHK_EQUIP_CHECKLIST_WORLD_1_LIGHT, TAB_X[0], 129.0f);
    draw_chk_spr(r, CHK_EQUIP_CHECKLIST_WORLD_2_DARK, TAB_X[1], 129.0f, 255, 255, 255, world > 1 ? 255 : 115);
    draw_chk_spr(r, CHK_EQUIP_CHECKLIST_WORLD_3_DARK, TAB_X[2], 129.0f, 255, 255, 255, world > 2 ? 255 : 115);
    if (world == 4)
        draw_chk_spr(r, CHK_EQUIP_CHECKLIST_FINALE_LIGHT, TAB_X[3], 129.0f);
    else
        draw_chk_spr(r, CHK_EQUIP_CHECKLIST_FINALE_LIGHT, TAB_X[3], 129.0f, 137, 127, 118, 145);

    // Banner de columnas SOUL CONTRACTS / GRADE / TIME (World123Top ap=(-5, +79))
    draw_chk_spr(r, CHK_EQUIP_CHECKLIST_WORLD123_TOPPER, -5.0f, 79.0f);

    const SDL_Color ink = {54, 54, 54, 255};
    const float font_sz = 22.0f;
    const float sc = font_sz / (float)BMF_DEFS[BMF_MEMPHIS_MEDIUM].size;

    struct Row
    {
        const char *name;
        bool has_box;
        bool played;
        bool cleared;
        bool expert;
        uint8_t grade;
        uint16_t time_s;
    };
    const uint8_t pm = p ? p->played_mask : 0u;
    const uint8_t em = p ? p->expert_mask : 0u;
    const uint8_t cm = p ? p->contracts_mask : 0u;
    const Row first_isle[7] = {
        {"The Root Pack",     true,  (pm & (1u << CHK_LVL_VEGGIES)) != 0, (cm & (1u << CHK_LVL_VEGGIES)) != 0, (em & (1u << CHK_LVL_VEGGIES)) != 0, p ? p->best_root_pack_grade : uint8_t(0), p ? p->best_time_s[CHK_LVL_VEGGIES] : uint16_t(0)},
        {"Goopy Le Grande",   true,  (pm & (1u << CHK_LVL_SLIME)) != 0,   (cm & (1u << CHK_LVL_SLIME)) != 0,   (em & (1u << CHK_LVL_SLIME)) != 0,   p ? p->best_slime_grade : uint8_t(0),     p ? p->best_time_s[CHK_LVL_SLIME] : uint16_t(0)},
        {"Hilda Berg",        true,  (pm & (1u << CHK_LVL_BLIMP)) != 0,   (cm & (1u << CHK_LVL_BLIMP)) != 0,   (em & (1u << CHK_LVL_BLIMP)) != 0,   p ? p->best_blimp_grade : uint8_t(0),     p ? p->best_time_s[CHK_LVL_BLIMP] : uint16_t(0)},
        {"Cagney Carnation",  true,  (pm & (1u << CHK_LVL_FLOWER)) != 0,  (cm & (1u << CHK_LVL_FLOWER)) != 0,  (em & (1u << CHK_LVL_FLOWER)) != 0,  p ? p->best_flower_grade : uint8_t(0),    p ? p->best_time_s[CHK_LVL_FLOWER] : uint16_t(0)},
        {"Ribby and Croaks",  true,  (pm & (1u << CHK_LVL_FROGS)) != 0,   (cm & (1u << CHK_LVL_FROGS)) != 0,   (em & (1u << CHK_LVL_FROGS)) != 0,   p ? p->best_frogs_grade : uint8_t(0),     p ? p->best_time_s[CHK_LVL_FROGS] : uint16_t(0)},
        {"Forest Follies",    false, (pm & (1u << CHK_LVL_FOREST)) != 0,  p && p->forest_cleared,                false,                               p ? p->best_forest_grade : uint8_t(0),    p ? p->best_time_s[CHK_LVL_FOREST] : uint16_t(0)},
        {"Treetop Trouble",   false, (pm & (1u << CHK_LVL_TREE)) != 0,    p && p->tree_cleared,                  false,                               p ? p->best_tree_grade : uint8_t(0),      p ? p->best_time_s[CHK_LVL_TREE] : uint16_t(0)},
    };

    // Level.world2BossLevels y los dos Run & Gun
    static const char *const NAMES2[7] = {"Baroness Von Bon Bon", "Beppi the Clown", "Djimmi the Great", "Grim Matchstick",
                                          "Wally Warbles", "Funfair Fever", "Funhouse Frazzle"};
    static const uint8_t LEVELS2[7] = {ISLE2_BARONESS, ISLE2_CLOWN, ISLE2_DJIMMI, ISLE2_GRIM, ISLE2_WALLY, ISLE2_CIRCUS, ISLE2_FUNHOUSE};
    // Level.world3BossLevels y los dos Run & Gun, en el orden de Isle3Level
    static const char *const NAMES3[9] = {"Rumor Honeybottoms", "Captain Brineybeard", "Sally Stageplay", "Werner Werman", "Dr. Kahl's Robot",
                                          "Cala Maria", "Phantom Express", "Perilous Piers", "Rugged Ridge"};
    // La pagina FINALE del original trae ademas los nueve minijefes: la partida todavia no guarda cuales cayeron.
    static const char *const NAMES4[ISLE4_LEVELS] = {"King Dice", "The Devil"};
    const auto isle_row = [](const char *name, const auto &q, int level) {
        const bool boss = level < q.bosses;
        return Row{name, boss, (q.played >> level & 1) != 0, ((boss ? q.contracts : q.cleared) >> level & 1) != 0,
                   (q.expert >> level & 1) != 0, q.grade[level], q.best_time_s[level]};
    };
    const int count = world == 4 ? ISLE4_LEVELS : world == 3 ? 9 : 7;
    Row rows[9] = {};
    for (int i = 0; i < count; ++i)
        rows[i] = world == 4 ? isle_row(NAMES4[i], p->isle4, i) : world == 3 ? isle_row(NAMES3[i], p->isle3, i) : world == 2 ? isle_row(NAMES2[i], p->isle2, LEVELS2[i]) : first_isle[i];

    static const float CHK_OX[5] = {4.2f, 2.8f, 2.1f, 3.8f, 3.8f};
    static const float CHK_OY[5] = {3.7f, 3.1f, 2.7f, 3.8f, 3.8f};
    static const float STAR_OX[5] = {-0.4f, -1.3f, -0.03f, -0.8f, -0.3f};
    static const float STAR_OY[5] = {-0.6f, -1.2f, 0.5f, -0.5f, -0.5f};

    const float name_lx = -200.0f;
    const float grade_lx = 117.5f;
    const float time_lx = 198.0f;
    const float dot_end_sx = HALF_W + 78.0f;
    const float dot_step = 11.0f;

    for (int i = 0; i < count; ++i)
    {
        const float ly = 47.0f - (float)i * 35.0f;
        const int look = i % 5; // hay cinco dibujos de casilla y de palomita
        const float sy = HALF_H - ly;
        if (rows[i].has_box)
        {
            draw_chk_spr(r, CHK_EQUIP_CHECKLIST_BOX_0001 + look, -223.0f, ly);
            if (rows[i].expert)
                draw_chk_spr(r, CHK_EQUIP_CHECKLIST_EXPERT_STAR_0001 + (i % 3), -223.0f + STAR_OX[look], ly + STAR_OY[look]);
            else if (rows[i].cleared)
                draw_chk_spr(r, CHK_EQUIP_CHECKLIST_CHECKMARK_0001 + look, -223.0f + CHK_OX[look], ly + CHK_OY[look]);
        }

        const char *title = (rows[i].played || rows[i].cleared || rows[i].grade > 0 || rows[i].time_s > 0) ? tr(rows[i].name) : "?????";
        const float name_sx = HALF_W + name_lx;
        line(r, a, BMF_MEMPHIS_MEDIUM, title, name_sx, sy, font_sz, ink, false);

        const float name_w = bmf_measure_line(BMF_MEMPHIS_MEDIUM, title, title + std::strlen(title), sc);
        const float dot_start_sx = name_sx + name_w + 8.0f;
        const int first_col = (int)std::ceil((dot_start_sx - HALF_W) / dot_step);
        for (float dx_s = HALF_W + (float)first_col * dot_step; dx_s <= dot_end_sx; dx_s += dot_step)
            line(r, a, BMF_MEMPHIS_MEDIUM, ".", dx_s, sy, font_sz, ink, true);

        const char *gtxt = (rows[i].cleared || rows[i].grade > 0) ? chk_grade_str(rows[i].grade) : "?";
        line(r, a, BMF_MEMPHIS_MEDIUM, gtxt, HALF_W + grade_lx, sy, font_sz, ink, true);

        char tbuf[16];
        if (rows[i].time_s > 0)
            std::snprintf(tbuf, sizeof(tbuf), "%u:%02u", rows[i].time_s / 60u, rows[i].time_s % 60u);
        else
            std::snprintf(tbuf, sizeof(tbuf), "?");
        line(r, a, BMF_MEMPHIS_MEDIUM, tbuf, HALF_W + time_lx, sy, font_sz, ink, true);
    }
}
} // namespace

void equip_menu_render(SDL_Renderer *r, const EquipMenuState &st, const EquipMenuAssets &assets_in, bool mugman,
                       const SlotProgress *progress)
{
    if (!st.open || !assets_in.loaded)
        return;
    EquipMenuAssets &assets = const_cast<EquipMenuAssets &>(assets_in);
    if (!assets.card_target)
    {
        assets.card_target = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET,
                                               (int)EQUIP_CARD_W, (int)EQUIP_CARD_H);
        if (assets.card_target)
            SDL_SetTextureBlendMode(assets.card_target, SDL_BLENDMODE_BLEND);
    }

    // Fondo: el mapa queda detras oscurecido mientras la tarjeta esta arriba (CupheadMapCamera.StartBlur)
    const float shown = std::max(0.0f, std::min(1.0f, 1.0f - (-st.pos_y) / 720.0f));
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 0, 0, 0, (Uint8)(150.0f * shown));
    SDL_RenderFillRect(r, nullptr);

    if (!assets.card_target)
        return;
    SDL_Texture *prev = SDL_GetRenderTarget(r);
    if (SDL_SetRenderTarget(r, assets.card_target) != 0)
        return;
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 0);
    SDL_RenderClear(r);
    if (st.rot > 90.0f)
    {
        if (st.back_slot == EQUIP_SLOT_LIST)
            draw_checklist(r, assets, st, progress);
        else
            draw_back(r, assets, st, mugman);
    }
    else
        draw_front(r, assets, st, mugman);
    SDL_SetRenderTarget(r, prev);

    // Container.localEulerAngles.y = rot (las caras traseras ya llevan SetScale(-1)): solo cambia el ancho.
    const float k = std::fabs(std::cos(st.rot * 3.14159265f / 180.0f));
    const float cx = 640.0f + EQUIP_PLAYERS_X;
    const float cy = 360.0f - (EQUIP_PLAYERS_Y + st.pos_y);
    const SDL_FRect dst = {cx - HALF_W * k, cy - HALF_H, EQUIP_CARD_W * k, EQUIP_CARD_H};
    SDL_RenderCopyExF(r, assets.card_target, nullptr, &dst, -st.roll, nullptr, SDL_FLIP_NONE);
}
