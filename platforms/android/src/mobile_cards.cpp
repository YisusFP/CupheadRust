#include "assets.h"
#include <stb_image.h>
#include <algorithm>
#include <vector>
#include <cstdio>
#include <cstring>

// Level overlay animations share one GPU texture. Preserve all RGBA bytes,
// including transparent pixels and the filter border around each frame.
namespace {
using Word = uint32_t;
constexpr Word repeat = 0x80000000u;
constexpr int uiCount = sizeof(UI_FRAMES) / sizeof(UI_FRAMES[0]);
using Packed = std::vector<Word>;
Packed frames[uiCount + RG_UI_FRAME_COUNT];
SDL_Texture *texture = nullptr;
int current = -1;
std::vector<Word> scratch;

void pack(Packed &out, const Word *p, int size)
{
    int start = 0;
    for (int i = 0; i < size;)
    {
        int next = i + 1;
        while (next < size && p[next] == p[i]) ++next;
        if (next - i >= 4)
        {
            if (i > start)
            {
                out.push_back(i - start);
                out.insert(out.end(), p + start, p + i);
            }
            out.push_back(repeat | Word(next - i));
            out.push_back(p[i]);
            start = next;
        }
        i = next;
    }
    if (start < size)
    {
        out.push_back(size - start);
        out.insert(out.end(), p + start, p + size);
    }
    out.shrink_to_fit();
}

void unpack(const Packed &src, Word *dst)
{
    const Word *p = src.data(), *end = p + src.size();
    while (p < end)
    {
        const Word tag = *p++, n = tag & ~repeat;
        if (tag & repeat) std::fill_n(dst, n, *p++);
        else
        {
            std::memcpy(dst, p, n * sizeof(Word));
            p += n;
        }
        dst += n;
    }
}

bool read_cards(bool rg, bool irisOnly, int &width, int &height)
{
    const auto *table = rg ? RG_UI_FRAMES : UI_FRAMES;
    const int count = rg ? RG_UI_FRAME_COUNT : uiCount;
    const int first = irisOnly ? UI_ANIMS[UI_ANIM_IRIS].start : 0;
    for (int page = 0; page < (rg ? RG_UI_ATLAS_PAGES : UI_ATLAS_PAGES); ++page)
    {
        unsigned char *pixels = nullptr;
        int w = 0, h = 0;
        for (int i = first; i < count; ++i)
        {
            const auto &f = table[i];
            if (f.page != page) continue;
            if (!pixels)
            {
                char path[64];
                std::snprintf(path, sizeof(path), rg ? "assets/rg_ui_atlas_%d.png" : "assets/ui_atlas_%d.png", page);
                pixels = stbi_load(path, &w, &h, nullptr, 4);
                if (!pixels) return false;
            }
            if (f.x < 1 || f.y < 1 || f.x + f.w >= w || f.y + f.h >= h)
            {
                stbi_image_free(pixels);
                return false;
            }
            const int pitch = f.w + 2, rows = f.h + 2;
            width = std::max(width, pitch);
            height = std::max(height, rows);
            scratch.resize(pitch * rows);
            for (int y = 0; y < rows; ++y)
                std::memcpy(scratch.data() + y * pitch, pixels + 4 * ((f.y - 1 + y) * w + f.x - 1), pitch * 4);
            pack(frames[(rg ? uiCount : 0) + i], scratch.data(), pitch * rows);
        }
        stbi_image_free(pixels);
        if (pixels && g_load_progress_cb) g_load_progress_cb();
    }
    return true;
}
}

void android_cards_free()
{
    if (texture) SDL_DestroyTexture(texture);
    texture = nullptr;
    current = -1;
    for (auto &frame : frames) Packed().swap(frame);
    Packed().swap(scratch);
}

bool android_cards_load(SDL_Renderer *r, bool rg)
{
    android_cards_free();
    int w = 0, h = 0;
    if (read_cards(false, rg, w, h) && (!rg || read_cards(true, false, w, h)))
    {
        scratch.resize(w * h);
        texture = SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, w, h);
        if (texture && SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND) == 0) return true;
    }
    android_cards_free();
    return false;
}

void android_card_draw(SDL_Renderer *r, int index, const SpriteFrame &f, const SDL_FRect &dst)
{
    if (!texture || frames[index].empty()) return;
    if (current != index)
    {
        unpack(frames[index], scratch.data());
        SDL_Rect upload = {0, 0, f.w + 2, f.h + 2};
        if (SDL_UpdateTexture(texture, &upload, scratch.data(), upload.w * 4) != 0) return;
        current = index;
    }
    SDL_Rect src = {1, 1, f.w, f.h};
    SDL_RenderCopyF(r, texture, &src, &dst);
}
