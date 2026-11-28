#include "atlas_text.h"

int measure_text(const char *s, int start_idx)
{
    int w = 0;
    for (const char *p = s; *p; p++)
    {
        unsigned char c = (unsigned char)*p;
        int gi = (c >= 32 && c <= 126) ? (c - 32) : 0;
        int off = (start_idx == FONT_FELIX_START) ? 95 : 0;
        w += END_FONT_ADV[off + gi];
    }
    return w;
}

void draw_text(SDL_Renderer *r, const Sprite *pages, const char *s, int start_idx,
                      float x, float y, float scale, SDL_Color col, bool centered)
{
    if (!pages || !s)
        return;
    float cur_x = centered ? (x - measure_text(s, start_idx) * scale * 0.5f) : x;
    int adv_off = (start_idx == FONT_FELIX_START) ? 95 : 0;
    for (const char *p = s; *p; p++)
    {
        unsigned char c = (unsigned char)*p;
        int gi = (c >= 32 && c <= 126) ? (c - 32) : 0;
        const SpriteFrame &f = END_FRAMES[start_idx + gi];
        SDL_Texture *tex = pages[f.page].tex;
        if (c == '/' && start_idx == FONT_VOGUE_START)
        {
            // The atlas entry for this character is a missing-glyph symbol.
            const SDL_Vertex vertices[] = {
                {{cur_x + 3.0f * scale, y + 4.0f * scale}, col, {}},
                {{cur_x + 5.0f * scale, y + 4.0f * scale}, col, {}},
                {{cur_x + 13.0f * scale, y - 21.0f * scale}, col, {}},
                {{cur_x + 11.0f * scale, y - 21.0f * scale}, col, {}},
            };
            constexpr int indices[] = {0, 1, 2, 0, 2, 3};
            SDL_RenderGeometry(r, nullptr, vertices, 4, indices, 6);
        }
        else if (tex && c != ' ')
        {
            SDL_Rect src = {f.x, f.y, f.w, f.h};
            SDL_FRect dst = {cur_x + f.ox * scale, y + f.oy * scale, f.w * scale, f.h * scale};
            SDL_SetTextureColorMod(tex, col.r, col.g, col.b);
            SDL_SetTextureAlphaMod(tex, col.a);
            SDL_RenderCopyF(r, tex, &src, &dst);
            SDL_SetTextureColorMod(tex, 255, 255, 255);
            SDL_SetTextureAlphaMod(tex, 255);
        }
        cur_x += (float)END_FONT_ADV[adv_off + gi] * scale;
    }
}
