#pragma once
// Tablas de fondos nativos 3/8 (pack_isle1_bg_native.py) para los 5 jefes de Isla 1.
// Solo lo incluye gu_world.cpp.
#include "isle1_bg_native_sheets.h"
#include "stage_sheets.h"

struct SplitBgTab {
    StageTable mem;
    const uint16_t *starts = nullptr;
    const uint16_t *counts = nullptr;
    const SpriteFrame *parts = nullptr;
    int n_frames = 0;

    void close() {
        mem.close();
        starts = counts = nullptr;
        parts = nullptr;
        n_frames = 0;
    }

    bool open(const char *path, unsigned bytes, int frames) {
        close();
        const auto *d = mem.open(path, bytes);
        if (!d) return false;
        starts = reinterpret_cast<const uint16_t *>(d);
        counts = starts + frames;
        parts  = reinterpret_cast<const SpriteFrame *>(d + frames * 4);
        n_frames = frames;
        return true;
    }

    int count_of(int i) const { return (i >= 0 && i < n_frames && counts) ? int(counts[i]) : 0; }
    const SpriteFrame *parts_of(int i) const {
        return (i >= 0 && i < n_frames && starts && parts) ? (parts + starts[i]) : nullptr;
    }
};

struct VeggiesBgPart {
    uint8_t page, pad0, pad1, pad2;
    int16_t x, y, w, h;
    float ox, oy, dw, dh;
};
static_assert(sizeof(VeggiesBgPart) == 28);

static inline void load_bg_nat_pages(const char *prefix, int count, int warm = 0) {
    static_assert(SLIME_BG_NAT_PAGES <= int(sizeof(art.isle2_bg) / sizeof(*art.isle2_bg)));
    static_assert(VEGGIES_BG_NAT_PAGES <= int(sizeof(art.isle2_bg) / sizeof(*art.isle2_bg)));
    static_assert(FROGS_BG_NAT_PAGES <= int(sizeof(art.isle2_bg) / sizeof(*art.isle2_bg)));
    static_assert(FLOWER_BG_NAT_PAGES <= int(sizeof(art.isle2_bg) / sizeof(*art.isle2_bg)));
    static_assert(BLIMP_BG_NAT_PAGES <= int(sizeof(art.isle2_bg) / sizeof(*art.isle2_bg)));
    for (int i = 0; i < count; ++i) {
        char path[64];
        snprintf(path, sizeof path, "assets/%s_atlas_%d.gu", prefix, i);
        art.isle2_bg[i] = load_sprite(&renderer, path);
        if (art.isle2_bg[i].tex)
            art.isle2_bg[i].tex->u_scale = art.isle2_bg[i].tex->v_scale = 0.375f;
        if (i < warm)
            warm_page(art.isle2_bg[i]);
    }
}
