#include "bitmap_font.h"
#include <cstring>
#include <string>

namespace
{
static uint32_t next_utf8(const char *&p, const char *end)
{
    if (p >= end)
        return 0;
    unsigned char c0 = (unsigned char)*p++;
    if (c0 < 0x80)
        return c0;
    if ((c0 & 0xE0) == 0xC0 && p < end)
    {
        unsigned char c1 = (unsigned char)*p++;
        return ((uint32_t)(c0 & 0x1F) << 6) | (uint32_t)(c1 & 0x3F);
    }
    if ((c0 & 0xF0) == 0xE0 && p + 1 < end)
    {
        unsigned char c1 = (unsigned char)*p++;
        unsigned char c2 = (unsigned char)*p++;
        return ((uint32_t)(c0 & 0x0F) << 12) | ((uint32_t)(c1 & 0x3F) << 6) | (uint32_t)(c2 & 0x3F);
    }
    return '?';
}

static const BitmapGlyph *find_glyph(BitmapFontId id, uint32_t cp)
{
    const BitmapFontDef &def = BMF_DEFS[id];
    int lo = 0;
    int hi = def.glyph_count - 1;
    while (lo <= hi)
    {
        int mid = (lo + hi) / 2;
        uint32_t mcp = def.glyphs[mid].codepoint;
        if (mcp == cp)
            return &def.glyphs[mid];
        if (mcp < cp)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return nullptr;
}

static int hex_val(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return 0;
}

static bool parse_color_tag(const char *&p, const char *end, SDL_Color &out_col, SDL_Color base_col)
{
    if (p >= end || *p != '<')
        return false;
    if (end - p >= 15 && std::strncmp(p, "<color=#", 8) == 0 && p[14] == '>')
    {
        Uint8 r = (Uint8)(hex_val(p[8]) * 16 + hex_val(p[9]));
        Uint8 g = (Uint8)(hex_val(p[10]) * 16 + hex_val(p[11]));
        Uint8 b = (Uint8)(hex_val(p[12]) * 16 + hex_val(p[13]));
        out_col = SDL_Color{r, g, b, base_col.a};
        p += 15;
        return true;
    }
    if (end - p >= 8 && std::strncmp(p, "</color>", 8) == 0)
    {
        out_col = base_col;
        p += 8;
        return true;
    }
    return false;
}
} // namespace

BmfGlyphHook g_bmf_glyph_hook = nullptr;

bool bmf_load(SDL_Renderer *r, BitmapFontBank &bank, BitmapFontId id)
{
    if (id < 0 || id >= BMF_COUNT)
        return false;
    if (bank.tex[id].tex)
        return true;
    bank.tex[id] = load_sprite(r, BMF_DEFS[id].png_path, SDL_BLENDMODE_BLEND);
    return bank.tex[id].tex != nullptr;
}

void bmf_free_all(BitmapFontBank &bank)
{
    for (int i = 0; i < BMF_COUNT; i++)
        free_sprite(bank.tex[i]);
}

float bmf_measure_line(BitmapFontId id, const char *line_start, const char *line_end, float scale)
{
    if (id < 0 || id >= BMF_COUNT || !line_start)
        return 0.0f;
    float w = 0.0f;
    const char *p = line_start;
    SDL_Color dummy{0, 0, 0, 255};
    while (p < line_end)
    {
        if (*p == '<' && parse_color_tag(p, line_end, dummy, dummy))
            continue;
        uint32_t cp = next_utf8(p, line_end);
        if (cp == 0)
            break;
        const BitmapGlyph *g = find_glyph(id, cp);
        if (!g)
            g = find_glyph(id, ' ');
        if (g)
            w += g->adv * scale;
    }
    return w;
}

float bmf_fit(BitmapFontId id, const char *text, float target_size, float max_width)
{
    if (id < 0 || id >= BMF_COUNT || !text)
        return target_size;
    const float scale = target_size / (float)BMF_DEFS[id].size;
    float widest = 0.0f;
    for (const char *line = text;;)
    {
        const char *end = std::strchr(line, '\n');
        const char *stop = end ? end : line + std::strlen(line);
        const float w = bmf_measure_line(id, line, stop, scale);
        widest = w > widest ? w : widest;
        if (!end)
            break;
        line = end + 1;
    }
    return widest > max_width ? target_size * max_width / widest : target_size;
}

int bmf_wrapped_lines(BitmapFontId id, const char *text, float target_size, float max_width)
{
    if (id < 0 || id >= BMF_COUNT || !text)
        return 0;
    const float scale = target_size / (float)BMF_DEFS[id].size;
    int lines = 1;
    for (const char *line = text, *p = text; *p;)
    {
        while (*p == ' ')
            ++p;
        if (*p == '\n')
        {
            line = ++p;
            ++lines;
            continue;
        }
        const char *word = p;
        while (*p && *p != ' ' && *p != '\n')
            ++p;
        if (word != line && bmf_measure_line(id, line, p, scale) > max_width)
        {
            line = word;
            ++lines;
        }
    }
    return lines;
}

float bmf_balanced_width(BitmapFontId id, const char *text, float target_size, float max_width)
{
    const int lines = bmf_wrapped_lines(id, text, target_size, max_width);
    float lo = max_width * 0.4f, hi = max_width;
    for (int i = 0; i < 6; ++i)
    {
        const float mid = (lo + hi) * 0.5f;
        if (bmf_wrapped_lines(id, text, target_size, mid) > lines)
            lo = mid;
        else
            hi = mid;
    }
    return hi;
}

void bmf_draw_text(SDL_Renderer *r, const BitmapFontBank &bank, BitmapFontId id,
                   const char *text, float x, float y, float target_size,
                   SDL_Color col, bool centered, float line_spacing)
{
    if (id < 0 || id >= BMF_COUNT || !text || !bank.tex[id].tex)
        return;

    const BitmapFontDef &def = BMF_DEFS[id];
    const float scale = target_size / (float)def.size;
    const float line_h = (float)def.line_height * scale * line_spacing;
    SDL_Texture *tex = bank.tex[id].tex;

    // Count lines so vertical centering around y feels natural
    int n_lines = 1;
    for (const char *q = text; *q; q++)
    {
        if (*q == '\n')
            n_lines++;
    }

    float baseline_y = y - ((float)(n_lines - 1) * 0.5f * line_h) + (float)def.ascent * scale * 0.35f;
    SDL_Color cur_col = col;
    const char *line_start = text;

    for (int li = 0; li < n_lines; li++)
    {
        const char *line_end = std::strchr(line_start, '\n');
        if (!line_end)
            line_end = line_start + std::strlen(line_start);

        float lw = bmf_measure_line(id, line_start, line_end, scale);
        float cur_x = centered ? (x - lw * 0.5f) : x;
        const char *p = line_start;

        while (p < line_end)
        {
            if (*p == '<' && parse_color_tag(p, line_end, cur_col, col))
                continue;
            uint32_t cp = next_utf8(p, line_end);
            if (cp == 0)
                break;
            const BitmapGlyph *g = find_glyph(id, cp);
            if (!g)
                g = find_glyph(id, ' ');
            if (!g)
                continue;
            if (g->w > 0 && g->h > 0 && cp != ' ' &&
                !(g_bmf_glyph_hook && g_bmf_glyph_hook(r, id, target_size, (int)(g - def.glyphs), cur_x, baseline_y, cur_col)))
            {
                SDL_Rect src = {(int)g->x, (int)g->y, (int)g->w, (int)g->h};
                SDL_FRect dst = {
                    cur_x + (float)g->ox * scale,
                    baseline_y - (float)def.ascent * scale + (float)g->oy * scale,
                    (float)g->w * scale,
                    (float)g->h * scale,
                };
                SDL_SetTextureColorMod(tex, cur_col.r, cur_col.g, cur_col.b);
                SDL_SetTextureAlphaMod(tex, cur_col.a);
                // CupheadFelix guarda en U+00A1 una admiracion sin invertir (Steam usa otro signo para abrirla).
                if (id == BMF_FELIX_REGULAR && cp == 0xA1)
                    SDL_RenderCopyExF(r, tex, &src, &dst, 180.0, nullptr, SDL_FLIP_NONE);
                else
                    SDL_RenderCopyF(r, tex, &src, &dst);
            }
            cur_x += g->adv * scale;
        }

        baseline_y += line_h;
        line_start = (*line_end == '\n') ? (line_end + 1) : line_end;
    }

    SDL_SetTextureColorMod(tex, 255, 255, 255);
    SDL_SetTextureAlphaMod(tex, 255);
}

void bmf_draw_text_wrapped(SDL_Renderer *r, const BitmapFontBank &bank, BitmapFontId id,
                           const char *text, float x, float y, float target_size, float max_width,
                           SDL_Color col, bool centered, float line_spacing)
{
    if (id < 0 || id >= BMF_COUNT || !text)
        return;
    const float scale = target_size / (float)BMF_DEFS[id].size;
    std::string out;
    std::string line;
    const char *p = text;
    while (*p)
    {
        if (*p == '\n')
        {
            out += line;
            out += '\n';
            line.clear();
            ++p;
            continue;
        }
        while (*p == ' ')
            ++p;
        if (!*p || *p == '\n')
            continue;
        const char *ws = p;
        while (*p && *p != ' ' && *p != '\n')
            ++p;
        std::string cand = line.empty() ? std::string(ws, (size_t)(p - ws))
                                        : (line + ' ' + std::string(ws, (size_t)(p - ws)));
        if (!line.empty() && bmf_measure_line(id, cand.c_str(), cand.c_str() + cand.size(), scale) > max_width)
        {
            out += line;
            out += '\n';
            line.assign(ws, (size_t)(p - ws));
        }
        else
        {
            line = cand;
        }
    }
    if (!line.empty())
        out += line;
    bmf_draw_text(r, bank, id, out.c_str(), x, y, target_size, col, centered, line_spacing);
}

void bmf_draw_text_right(SDL_Renderer *r, const BitmapFontBank &bank, BitmapFontId id,
                         const char *text, float right_x, float y, float target_size,
                         SDL_Color col)
{
    if (id < 0 || id >= BMF_COUNT || !text)
        return;
    const float scale = target_size / (float)BMF_DEFS[id].size;
    const float w = bmf_measure_line(id, text, text + std::strlen(text), scale);
    bmf_draw_text(r, bank, id, text, right_x - w, y, target_size, col, false);
}

float bmf_cap_scale(BitmapFontId id, float cap)
{
    const BitmapGlyph *g = find_glyph(id, 'H');
    return g && g->h ? cap / (float)g->h : 1.0f;
}

void bmf_draw_baseline(SDL_Renderer *r, const BitmapFontBank &bank, BitmapFontId id, const char *text,
                       float x, float baseline, float cap, SDL_Color col)
{
    const float k = bmf_cap_scale(id, cap);
    bmf_draw_text(r, bank, id, text, x, baseline - (float)BMF_DEFS[id].ascent * k * 0.35f, (float)BMF_DEFS[id].size * k, col, false);
}
