#include "worldmap.h"
#include "atlas_text.h"
#include "end_atlas.h"
#include <algorithm>

// Tarjeta "Difficulty Selection" del original (title_card_* + TitleCards_W1).
// Medidas tomadas de la captura del juego original: tarjeta 776x568 centrada.
static void card_blit(SDL_Renderer *r, const Sprite &s, float cx, float cy, float scale = 1.0f, Uint8 alpha = 255)
{
    if (!s.tex)
        return;
    SDL_SetTextureAlphaMod(s.tex, alpha);
    const SDL_FRect dst = {cx - s.w * scale * 0.5f, cy - s.h * scale * 0.5f, s.w * scale, s.h * scale};
    SDL_RenderCopyF(r, s.tex, nullptr, &dst);
    SDL_SetTextureAlphaMod(s.tex, 255);
}

static float cap_height(int font_start)
{
    return -(float)END_FRAMES[font_start + ('H' - 32)].oy;
}

void worldmap_draw_difficulty_card(SDL_Renderer *r, const WorldMapAssets &assets, uint8_t entry,
                                   uint8_t difficulty, bool expert_unlocked, float t)
{
    const float k = std::min(1.0f, t / 0.2f);
    const Uint8 a = (Uint8)(k * 255.0f);
    const float cx = 640.0f, cy = 360.0f;
    const float top = cy - 284.0f;

    card_blit(r, assets.card_fader, cx, cy, 1.0f, a);
    card_blit(r, assets.card_bg, cx, cy, 1.0f, a);
    const int ti = (entry == MAP_ENTRY_SLIME) ? 1 : 0;
    if (entry == MAP_ENTRY_FROGS)
    {
        // Sin imagen de titulo exportada todavia: se escribe con la fuente del menu.
        const SDL_Color ink = {40, 28, 20, a};
        const float st = 420.0f / (float)measure_text("CLIP JOINT CALAMITY", FONT_FELIX_START);
        draw_text(r, assets.entry_font_pages, "CLIP JOINT CALAMITY", FONT_FELIX_START, cx,
                  top + 100.0f, st, ink, true);
    }
    else
        card_blit(r, assets.card_title[ti], cx, top + 28.0f + assets.card_title[ti].h * 0.5f, 1.0f, a);
    card_blit(r, assets.card_in, cx, top + 112.0f, 1.0f, a);
    card_blit(r, assets.card_legal, cx, top + 485.0f, 1.0f, a);

    const SDL_Color cream = {250, 240, 205, a};
    const float s1 = 216.0f / (float)measure_text("Difficulty Selection", FONT_FELIX_START);
    draw_text(r, assets.entry_font_pages, "Difficulty Selection", FONT_FELIX_START, cx,
              top + 372.0f + cap_height(FONT_FELIX_START) * s1 * 0.5f, s1, cream, true);

    static const char *NAMES[3] = {"SIMPLE", "REGULAR", "EXPERT"};
    const int n = expert_unlocked ? 3 : 2;
    const float s2 = 165.0f / (float)measure_text("REGULAR", FONT_VOGUE_START);
    const float pad = 12.0f, tilde_slot = 54.0f;
    float total = tilde_slot * (float)(n - 1);
    for (int i = 0; i < n; i++)
        total += (float)measure_text(NAMES[i], FONT_VOGUE_START) * s2 + pad * 2.0f;
    float x = cx - total * 0.5f;
    const float row_y = top + 413.0f;
    const float cap = cap_height(FONT_VOGUE_START) * s2;
    for (int i = 0; i < n; i++)
    {
        const float w = (float)measure_text(NAMES[i], FONT_VOGUE_START) * s2;
        const bool sel = (i == difficulty);
        if (sel)
        {
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(r, 224, 78, 46, a);
            const SDL_FRect box = {x, row_y - cap * 0.5f - 8.0f, w + pad * 2.0f, cap + 16.0f};
            SDL_RenderFillRectF(r, &box);
        }
        const SDL_Color col = sel ? SDL_Color{255, 238, 210, a} : SDL_Color{150, 150, 146, a};
        draw_text(r, assets.entry_font_pages, NAMES[i], FONT_VOGUE_START, x + pad, row_y + cap * 0.5f, s2, col);
        x += w + pad * 2.0f;
        if (i + 1 < n)
        {
            card_blit(r, assets.card_tilde, x + tilde_slot * 0.5f, row_y, 0.8f, a);
            x += tilde_slot;
        }
    }

    // "CONFIRM (Z)" abajo a la derecha
    const SDL_Color white = {245, 245, 245, a};
    const float sc = 0.42f;
    card_blit(r, assets.glyph_circle, 1280.0f - 52.0f, 692.0f, 0.5f, a);
    draw_text(r, assets.entry_font_pages, "Z", FONT_VOGUE_START, 1280.0f - 52.0f,
              692.0f + cap_height(FONT_VOGUE_START) * 0.36f * 0.5f, 0.36f, SDL_Color{20, 20, 22, a}, true);
    draw_text(r, assets.entry_font_pages, "CONFIRM", FONT_VOGUE_START,
              1280.0f - 78.0f - (float)measure_text("CONFIRM", FONT_VOGUE_START) * sc,
              692.0f + cap_height(FONT_VOGUE_START) * sc * 0.5f, sc, white);
}
