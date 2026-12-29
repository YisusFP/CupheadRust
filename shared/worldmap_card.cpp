#include "worldmap.h"
#include "atlas_text.h"
#include "lang.h"
#include "end_atlas.h"
#include <algorithm>
#include <cmath>
#include <cstring>

// Tarjeta "Difficulty Selection" del original (title_card_* + TitleCards_W1).
// Medidas tomadas de la captura del juego original: tarjeta 776x568 centrada.
#ifdef __PSP__
// Hojas a 3/8 (pack_map_ui_native.py): el borde cae en un pixel entero de 480x272 y cada texel ocupa un pixel. Mueve la
// pieza medio pixel como mucho; sin esto el filtro mezcla dos texeles y la letra pequena se ve borrosa.
static SDL_FRect native_rect(const Sprite &s, float cx, float cy)
{
    const float w = s.w * 0.375f, h = s.h * 0.375f, sy = 272.0f / 720.0f;
    return {std::floor(cx * 0.375f - w * 0.5f + 0.5f) / 0.375f, std::floor(cy * sy - h * 0.5f + 0.5f) / sy, (float)s.w, h / sy};
}
#endif

static void card_blit(SDL_Renderer *r, const Sprite &s, float cx, float cy, float scale = 1.0f, Uint8 alpha = 255)
{
    if (!s.tex)
        return;
    SDL_SetTextureAlphaMod(s.tex, alpha);
    SDL_FRect dst = {cx - s.w * scale * 0.5f, cy - s.h * scale * 0.5f, s.w * scale, s.h * scale};
#ifdef __PSP__
    if (scale == 1.0f && s.h < 720) // El sombreado cubre la pantalla entera.
        dst = native_rect(s, cx, cy);
#endif
    SDL_RenderCopyF(r, s.tex, nullptr, &dst);
    SDL_SetTextureAlphaMod(s.tex, 255);
}

static float cap_height(int font_start)
{
    return -(float)END_FRAMES[font_start + ('H' - 32)].oy;
}

// Etiqueta con la fuente del atlas END, que solo trae ASCII. Traducida usa la misma letra en mapa de bits,
// con las mayusculas a la misma altura.
static BitmapFontId label_font(int font_start)
{
    return font_start == FONT_FELIX_START ? BMF_FELIX_REGULAR : BMF_VOGUE_EXTRABOLD;
}

// Las palabras en ingles, ya compuestas a su tamano (pack_map_ui_native.py, en PSP). Sin ellas se escriben con el atlas.
static const Sprite *label_word(const WorldMapAssets &assets, const char *english)
{
    static const char *const WORDS[MAP_CARD_WORDS] = {"Difficulty Selection", "SIMPLE", "REGULAR", "EXPERT", "CONFIRM", "Z"};
    for (int i = 0; i < MAP_CARD_WORDS; ++i)
        if (assets.card_words[i].tex && !std::strcmp(english, WORDS[i]))
            return &assets.card_words[i];
    return nullptr;
}

static float label_width(const char *english, int font_start, float scale)
{
    const char *s = tr(english);
    if (s == english)
        return (float)measure_text(s, font_start) * scale;
    const BitmapFontId id = label_font(font_start);
    return bmf_measure_line(id, s, s + std::strlen(s), bmf_cap_scale(id, cap_height(font_start) * scale));
}

// x, baseline: borde izquierdo y linea base.
static void draw_label(SDL_Renderer *r, const WorldMapAssets &assets, const char *english, int font_start, float x,
                       float baseline, float scale, SDL_Color col)
{
    const char *s = tr(english);
    if (s == english)
    {
        if (const Sprite *word = label_word(assets, english))
        {
            SDL_SetTextureColorMod(word->tex, col.r, col.g, col.b);
            card_blit(r, *word, x + label_width(english, font_start, scale) * 0.5f, baseline - cap_height(font_start) * scale * 0.5f, 1.0f, col.a);
            return;
        }
        draw_text(r, assets.entry_font_pages, s, font_start, x, baseline, scale, col);
        return;
    }
    const BitmapFontId id = label_font(font_start);
    bmf_draw_baseline(r, assets.fonts, id, s, x, baseline, cap_height(font_start) * scale, col);
}

// "CONFIRM (Z)" abajo a la derecha.
static void draw_confirm_hint(SDL_Renderer *r, const WorldMapAssets &assets, Uint8 a)
{
    const SDL_Color white = {245, 245, 245, a};
    const float sc = 0.42f;
    card_blit(r, assets.glyph_circle, 1280.0f - 52.0f, 692.0f, 0.5f, a);
    draw_label(r, assets, "Z", FONT_VOGUE_START, 1280.0f - 52.0f - label_width("Z", FONT_VOGUE_START, 0.36f) * 0.5f,
               692.0f + cap_height(FONT_VOGUE_START) * 0.36f * 0.5f, 0.36f, SDL_Color{20, 20, 22, a});
    draw_label(r, assets, "CONFIRM", FONT_VOGUE_START, 1280.0f - 78.0f - label_width("CONFIRM", FONT_VOGUE_START, sc),
               692.0f + cap_height(FONT_VOGUE_START) * sc * 0.5f, sc, white);
}

// equip_checklist_selector_0001..0003 (9-slice, frameDelay 0.07s)
static void draw_selector_box(SDL_Renderer *r, const WorldMapAssets &assets, float x, float y, float w, float h, Uint8 a)
{
    const int frame = (int)(SDL_GetTicks() / 70) % 3;
    const Sprite &s = assets.card_selector[frame];
    if (!s.tex)
    {
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(r, 224, 78, 46, a);
        const SDL_FRect box = {x, y, w, h};
        SDL_RenderFillRectF(r, &box);
        return;
    }
    SDL_SetTextureAlphaMod(s.tex, a);
    const int bx = 8, by = 7;
    const int sx4[4] = {0, bx, s.w - bx, s.w};
    const int sy4[4] = {0, by, s.h - by, s.h};
    const float dbx = std::min((float)bx, w * 0.45f);
    const float dby = std::min((float)by, h * 0.45f);
    const float dx4[4] = {x, x + dbx, x + w - dbx, x + w};
    const float dy4[4] = {y, y + dby, y + h - dby, y + h};
    for (int j = 0; j < 3; j++)
        for (int i = 0; i < 3; i++)
        {
            const SDL_Rect src = {sx4[i], sy4[j], sx4[i + 1] - sx4[i], sy4[j + 1] - sy4[j]};
            const SDL_FRect dst = {dx4[i], dy4[j], dx4[i + 1] - dx4[i], dy4[j + 1] - dy4[j]};
            SDL_RenderCopyF(r, s.tex, &src, &dst);
        }
    SDL_SetTextureAlphaMod(s.tex, 255);
}

// Pinta un sprite de UI centrado en (cx, cy) con su tamano nativo.
static void card_blit_sized(SDL_Renderer *r, const Sprite &s, float cx, float cy, float w, float h, Uint8 alpha)
{
    if (!s.tex)
        return;
    SDL_SetTextureAlphaMod(s.tex, alpha);
    const SDL_FRect dst = {cx - w * 0.5f, cy - h * 0.5f, w, h};
    SDL_RenderCopyF(r, s.tex, nullptr, &dst);
    SDL_SetTextureAlphaMod(s.tex, 255);
}

// ConfirmStartGUI (Map_UI.prefab, MapConfirmStartUI) para los run and gun: fondo title_card_background_platforming
// (Box 527.5 x 387.2 en (10.2, 3.1)), nombre del nivel (AreaName, Localization Platforming_Level_1_x), las cinco monedas
// (Coins a 0.67: ranura vacia o moneda segun PlayerData.coinManager, UIImageAnimationLoop a 0.07 s) y el boton
// "RUN & GUN" (Localization RunNGun) con el selector naranja.
static void draw_platforming_card(SDL_Renderer *r, const WorldMapAssets &assets, uint8_t entry, float t, uint8_t coins, Uint8 a)
{
    const float bx = 640.0f + 10.2f, by = 360.0f - 3.1f;
#ifdef __PSP__
    card_blit(r, assets.card_bg_platforming, bx, by, 1.0f, a); // 525x386: a un texel por pixel
#else
    card_blit_sized(r, assets.card_bg_platforming, bx, by, 527.5f, 387.2f, a);
#endif
    const SDL_Color white = {255, 255, 255, a};
    const char *name = entry == MAP_ENTRY_TREE     ? "TREETOP\nTROUBLE"
                     : entry == MAP_ENTRY_CIRCUS   ? "FUNFAIR\nFEVER"
                     : entry == MAP_ENTRY_FUNHOUSE ? "FUNHOUSE\nFRAZZLE"
                     : entry == MAP_ENTRY_HARBOUR  ? "PERILOUS\nPIERS"
                     : entry == MAP_ENTRY_MOUNTAIN ? "RUGGED\nRIDGE"
                                                   : "FOREST\nFOLLIES";
    bmf_draw_text(r, assets.fonts, BMF_MEMPHIS_MEDIUM, tr(name), bx - 2.4f, by - 96.0f,
                  tr(name) == name ? 57.7f : bmf_fit(BMF_MEMPHIS_MEDIUM, tr(name), 57.7f, 440.0f), white, true, 0.85f);
    // Coins (ConfirmStartGUI): x -8.1, escala 0.67; alto ajustado a ojo bajo el titulo de dos lineas
    const float sc = 0.67f;
    const float rx = bx - 8.1f, ry = by + 4.0f;
    static const float EMPTY_X[5] = {-123.0f, -58.1f, 4.5f, 70.3f, 132.2f};
    static const float COIN_X[5] = {-120.0f, -57.164177f, 6.716419f, 70.6f, 132.83583f};
    const int ef = (int)(t / 0.07f) % 5, cf = (int)(t / 0.07f) % 16;
    for (int i = 0; i < 5; ++i)
    {
        if (coins & (1u << i))
        {
            const Sprite &c = assets.card_coin[cf];
            card_blit_sized(r, c, rx + COIN_X[i] * sc, ry - (1.46f + (i == 3 ? 0.5f : 0.0f)) * sc, c.w * 104.0f / 70.0f * sc,
                            c.h * 104.0f / 70.0f * sc, a);
        }
        else
        {
            const Sprite &e = assets.card_empty_slot[ef];
            card_blit_sized(r, e, rx + EMPTY_X[i] * sc, ry, e.w * 64.0f / 43.0f * sc, e.h * 64.0f / 43.0f * sc, a);
        }
    }
    // OrangeBox / Text "RUN & GUN" en (0, -93): cursor = tamano del texto + (30, 20)
    const float enter_sz = 31.0f;
    const char *label = tr("RUN & GUN");
    const float ew = bmf_measure_line(BMF_MEMPHIS_MEDIUM, label, label + std::strlen(label), enter_sz / (float)BMF_DEFS[BMF_MEMPHIS_MEDIUM].size);
    const float ey = by + 91.4f;
    const float bw = ew + 30.0f, bh = 56.6f;
    draw_selector_box(r, assets, bx - bw * 0.5f, ey - bh * 0.5f, bw, bh, a);
    bmf_draw_text(r, assets.fonts, BMF_MEMPHIS_MEDIUM, label, bx, ey - 1.0f, enter_sz, white, true);
}

void worldmap_draw_difficulty_card(SDL_Renderer *r, const WorldMapAssets &assets, uint8_t entry,
                                   uint8_t difficulty, bool expert_unlocked, float t, uint8_t coins, bool isle2_started)
{
    const float k = std::min(1.0f, t / 0.2f);
    const Uint8 a = (Uint8)(k * 255.0f);
    const float cx = 640.0f, cy = 360.0f;
    const float top = cy - 284.0f;

    card_blit(r, assets.card_fader, cx, cy, 1.0f, a);

    if (map_entry_is_run_and_gun(entry))
    {
        draw_platforming_card(r, assets, entry, t, coins, a);
        draw_confirm_hint(r, assets, a);
        return;
    }

    if (!map_entry_has_difficulty(entry))
    {
        // BasicStartGUI (Map_UI.prefab): title_card_background_general_area (540x300) + CupheadMemphis-Medium + equip_checklist_selector
        card_blit(r, assets.card_bg_general, cx, cy, 1.0f, a);

        // MapDiceGateSceneLoader.Activate: a la isla 3 pone siempre el nombre de la isla, porque mira si se empezo la 2.
        const char *title = map_entry_is_shop(entry)       ? "PORKRIND'S\nEMPORIUM"
                          : (entry == MAP_ENTRY_DIE_HOUSE_1) ? "INKWELL\nISLE ONE"
                          : (entry == MAP_ENTRY_DIE_HOUSE_2 || entry == MAP_ENTRY_HELL_EXIT) ? "INKWELL\nISLE THREE"
                          : (entry == MAP_ENTRY_DIE_HOUSE_3 || (entry == MAP_ENTRY_DIE_HOUSE && isle2_started)) ? "INKWELL\nISLE TWO"
                          : (entry == MAP_ENTRY_HELL_GATE) ? "INKWELL\nHELL"
                          : (entry == MAP_ENTRY_MAUSOLEUM_2) ? "MAUSOLEUM II"
                          : (entry == MAP_ENTRY_MAUSOLEUM_3) ? "MAUSOLEUM III"
                          : (entry == MAP_ENTRY_MAUSOLEUM) ? "MAUSOLEUM I"
                          : (entry == MAP_ENTRY_SHMUP_TUT) ? "AVIATION\nTUTORIAL"
                          : (entry == MAP_ENTRY_DIE_HOUSE) ? "DIE HOUSE"
                                                           : "THE ELDER\nKETTLE";
        const SDL_Color white_txt = {255, 255, 255, a};
        bmf_draw_text(r, assets.fonts, BMF_MEMPHIS_MEDIUM, tr(title), cx, cy - 39.4f, 44.0f, white_txt, true, 0.85f);

        const float enter_sz = 31.0f;
        const char *enter = tr("ENTER");
        const float ew = bmf_measure_line(BMF_MEMPHIS_MEDIUM, enter, enter + std::strlen(enter), enter_sz / (float)BMF_DEFS[BMF_MEMPHIS_MEDIUM].size);
        const float ey = cy + 61.2f;
        const float bw = std::max(125.5f, ew + 30.0f);
        const float bh = 56.6f;
        draw_selector_box(r, assets, cx - bw * 0.5f, ey - bh * 0.5f, bw, bh, a);
        bmf_draw_text(r, assets.fonts, BMF_MEMPHIS_MEDIUM, enter, cx, ey - 1.0f, enter_sz, white_txt, true);

        draw_confirm_hint(r, assets, a);
        return;
    }

    card_blit(r, assets.card_bg, cx, cy, 1.0f, a);
    const int ti = (entry >= MAP_ENTRY_BARONESS) ? map_entry_title(entry)
                 : (entry == MAP_ENTRY_SLIME)  ? 1
                 : (entry == MAP_ENTRY_FROGS)  ? 2
                 : (entry == MAP_ENTRY_BLIMP)  ? 3
                 : (entry == MAP_ENTRY_FLOWER) ? 4
                                               : 0;
    card_blit(r, assets.card_title[ti], cx, top + 28.0f + assets.card_title[ti].h * 0.5f, 1.0f, a);
    if (!assets.card_title_language) // Los titulos traducidos ya traen su "en".
        card_blit(r, assets.card_in, cx, top + 112.0f, 1.0f, a);
    card_blit(r, assets.card_legal, cx, top + 485.0f, 1.0f, a);

    const SDL_Color cream = {250, 240, 205, a};
    const float s1 = 216.0f / (float)measure_text("Difficulty Selection", FONT_FELIX_START);
    draw_label(r, assets, "Difficulty Selection", FONT_FELIX_START,
               cx - label_width("Difficulty Selection", FONT_FELIX_START, s1) * 0.5f,
               top + 372.0f + cap_height(FONT_FELIX_START) * s1 * 0.5f, s1, cream);

    static const char *NAMES[3] = {"SIMPLE", "REGULAR", "EXPERT"};
    const int from = map_entry_min_difficulty(entry), last = expert_unlocked ? 3 : 2, n = last - from;
    float s2 = 165.0f / (float)measure_text("REGULAR", FONT_VOGUE_START);
    const float pad = 12.0f, tilde_slot = 54.0f;
    const float room = 640.0f - tilde_slot * (float)(n - 1) - pad * 2.0f * (float)n;
    float words = 0.0f;
    for (int i = from; i < last; i++)
        words += label_width(NAMES[i], FONT_VOGUE_START, s2);
    if (words > room && tr(NAMES[0]) != NAMES[0])
        s2 *= room / words;
    float total = tilde_slot * (float)(n - 1);
    for (int i = from; i < last; i++)
        total += label_width(NAMES[i], FONT_VOGUE_START, s2) + pad * 2.0f;
    float x = cx - total * 0.5f;
    const float row_y = top + 413.0f;
    const float cap = cap_height(FONT_VOGUE_START) * s2;
    for (int i = from; i < last; i++)
    {
        const float w = label_width(NAMES[i], FONT_VOGUE_START, s2);
        const bool sel = (i == difficulty);
        if (sel)
            draw_selector_box(r, assets, x, row_y - cap * 0.5f - 8.0f, w + pad * 2.0f, cap + 16.0f, a);
        const SDL_Color col = sel ? SDL_Color{255, 238, 210, a} : SDL_Color{150, 150, 146, a};
        draw_label(r, assets, NAMES[i], FONT_VOGUE_START, x + pad, row_y + cap * 0.5f, s2, col);
        x += w + pad * 2.0f;
        if (i + 1 < last)
        {
            card_blit(r, assets.card_tilde, x + tilde_slot * 0.5f, row_y, 0.8f, a);
            x += tilde_slot;
        }
    }

    draw_confirm_hint(r, assets, a);
}
