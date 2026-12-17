#include "assets.h"
#include <pspkernel.h>
#include <pspgu.h>
#include <pspge.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <malloc.h>

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_SIMD
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#include "stb_image.h"

static int next_pow2(int v) {
    int p = 16;
    while (p < v) p <<= 1;
    return p;
}

static inline uint16_t pack_4444(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    return (uint16_t)(((a >> 4) << 12) | ((b >> 4) << 8) | ((g >> 4) << 4) | (r >> 4));
}

static inline uint16_t pack_5650(uint8_t r, uint8_t g, uint8_t b) {
    return (uint16_t)(((b >> 3) << 11) | ((g >> 2) << 5) | (r >> 3));
}

struct PhaseArena {
    SceUID block_id;
    uint8_t *base;
    size_t cap;
    size_t used;
};

static PhaseArena g_phase_arena = {-1, nullptr, 0, 0};

static bool ensure_phase_arena(size_t bytes) {
    if (g_phase_arena.base && g_phase_arena.cap >= bytes) return true;
    if (g_phase_arena.block_id >= 0) {
        sceKernelFreePartitionMemory(g_phase_arena.block_id);
        g_phase_arena = {-1, nullptr, 0, 0};
    }
    SceUID bid = sceKernelAllocPartitionMemory(2, "cuphead_phase", PSP_SMEM_Low, (SceSize)bytes, nullptr);
    if (bid >= 0) {
        g_phase_arena.block_id = bid;
        g_phase_arena.base = (uint8_t *)sceKernelGetBlockHeadAddr(bid);
        g_phase_arena.cap = bytes;
        g_phase_arena.used = 0;
        return true;
    }
    return false;
}

enum TexAllocMode {
    ALLOC_HEAP = 0,
    ALLOC_PHASE_ARENA = 1,
    ALLOC_VRAM = 2,
};

static size_t g_vram_off = 512u * 272u * 2u * 3u;

static uint16_t *alloc_tex_buf(int tw, int th, int psm, size_t bytes, TexAllocMode mode) {
    (void)tw;
    (void)th;
    (void)psm;
    if (mode == ALLOC_PHASE_ARENA && ensure_phase_arena(10486400u)) {
        size_t aligned = (g_phase_arena.used + 15u) & ~15u;
        if (aligned + bytes <= g_phase_arena.cap) {
            uint16_t *ptr = (uint16_t *)(g_phase_arena.base + aligned);
            g_phase_arena.used = aligned + bytes;
            return ptr;
        }
    } else if (mode == ALLOC_VRAM) {
        size_t aligned = (g_vram_off + 15u) & ~15u;
        if (aligned + bytes <= 2u * 1024u * 1024u) {
            g_vram_off = aligned + bytes;
            return (uint16_t *)((uintptr_t)sceGeEdramGetAddr() + aligned);
        }
    }
    return (uint16_t *)memalign(16, bytes);
}

static bool is_managed_tex_ptr(const void *p) {
    if (!p) return false;
    const uint8_t *bp = (const uint8_t *)p;
    if (g_phase_arena.base && bp >= g_phase_arena.base && bp < (g_phase_arena.base + g_phase_arena.cap)) {
        return true;
    }
    const uint8_t *edram = (const uint8_t *)sceGeEdramGetAddr();
    return bp >= edram && bp < (edram + 2u * 1024u * 1024u);
}

static void free_texture(Texture2D &t) {
    for (int i = 0; i < 4; ++i) {
        if (t.slices[i].pixels) {
            if (!is_managed_tex_ptr(t.slices[i].pixels)) {
                free(t.slices[i].pixels);
            }
            t.slices[i].pixels = nullptr;
        }
        t.slices[i].w = t.slices[i].h = 0;
        t.slices[i].tw = t.slices[i].th = 0;
    }
    t.w = t.h = t.slice_count = 0;
}

static bool load_texture(Texture2D &out, const char *path, bool opaque_565, TexAllocMode mode = ALLOC_HEAP) {
    free_texture(out);

    int w = 0, h = 0, ch = 0;
    if (!stbi_info(path, &w, &h, &ch) || w <= 0 || h <= 0) {
        std::printf("assets: failed stbi_info %s (%s)\n", path, stbi_failure_reason());
        return false;
    }

    out.w = w;
    out.h = h;
    out.psm = opaque_565 ? GU_PSM_5650 : GU_PSM_4444;
    int nx = (w > 512) ? 2 : 1;
    int ny = (h > 256 && h <= 300) ? 2 : 1;
    out.slice_count = nx * ny;

    int idx = 0;
    int y_off = 0;
    for (int sy_i = 0; sy_i < ny; ++sy_i) {
        int sh = (ny == 2 && sy_i == 0) ? 256 : (h - y_off);
        int th = next_pow2(sh);
        int x_off = 0;
        for (int sx_i = 0; sx_i < nx; ++sx_i) {
            int sw = (nx == 2 && sx_i == 0) ? 512 : (w - x_off);
            int tw = next_pow2(sw);
            if (tw > 512 || th > 512) {
                std::printf("assets: slice %s (%dx%d) exceeds 512 POT\n", path, tw, th);
                free_texture(out);
                return false;
            }
            uint16_t *dst = alloc_tex_buf(tw, th, out.psm, (size_t)tw * th * sizeof(uint16_t), mode);
            if (!dst) {
                free_texture(out);
                return false;
            }
            std::memset(dst, 0, (size_t)tw * th * sizeof(uint16_t));
            out.slices[idx].pixels = dst;
            out.slices[idx].w = sw;
            out.slices[idx].h = sh;
            out.slices[idx].tw = tw;
            out.slices[idx].th = th;
            ++idx;
            x_off += sw;
        }
        y_off += sh;
    }

    int dw = 0, dh = 0, dch = 0;
    unsigned char *rgba = stbi_load(path, &dw, &dh, &dch, 4);
    if (!rgba) {
        std::printf("assets: failed to load %s (%s)\n", path, stbi_failure_reason());
        free_texture(out);
        return false;
    }

    idx = 0;
    y_off = 0;
    for (int sy_i = 0; sy_i < ny; ++sy_i) {
        int sh = (ny == 2 && sy_i == 0) ? 256 : (h - y_off);
        int x_off = 0;
        for (int sx_i = 0; sx_i < nx; ++sx_i) {
            TextureSlice &sl = out.slices[idx++];
            for (int y = 0; y < sl.h; ++y) {
                const uint8_t *src_row = rgba + ((size_t)(y_off + y) * w + x_off) * 4;
                uint16_t *dst_row = sl.pixels + (size_t)y * sl.tw;
                for (int x = 0; x < sl.w; ++x) {
                    uint8_t r = src_row[x * 4 + 0];
                    uint8_t g = src_row[x * 4 + 1];
                    uint8_t b = src_row[x * 4 + 2];
                    uint8_t a = src_row[x * 4 + 3];
                    dst_row[x] = opaque_565 ? pack_5650(r, g, b) : pack_4444(r, g, b, a);
                }
                if (sl.w < sl.tw && sl.w > 0) {
                    dst_row[sl.w] = dst_row[sl.w - 1];
                }
            }
            sceKernelDcacheWritebackRange(sl.pixels, (unsigned int)(sl.tw * sl.th * sizeof(uint16_t)));
            x_off += sl.w;
        }
        y_off += sh;
    }

    stbi_image_free(rgba);
    return true;
}

static bool load_atlas_series(Texture2D *dst, int count, const char *fmt, bool use_phase_arena = false) {
    char path[128];
    TexAllocMode mode = use_phase_arena ? ALLOC_PHASE_ARENA : ALLOC_HEAP;
    for (int i = 0; i < count; ++i) {
        std::snprintf(path, sizeof(path), fmt, i);
        if (!load_texture(dst[i], path, false, mode)) {
            return false;
        }
    }
    return true;
}

static void unload_atlas_series(Texture2D *dst, int count) {
    for (int i = 0; i < count; ++i) {
        free_texture(dst[i]);
    }
}

bool load_resident_assets(Assets &a) {
    std::memset(&a, 0, sizeof(a));
    a.cuphead_count = CUPHEAD_ATLAS_PAGES;
    if (a.cuphead_count > 16) a.cuphead_count = 16;

    if (!load_atlas_series(a.cuphead, a.cuphead_count, "assets/cuphead_atlas_%d.png")) return false;
    if (!load_texture(a.hud, "assets/hud_atlas.png", false)) return false;

    if (!load_texture(a.sky, "assets/veggies_sky.png", true,  ALLOC_VRAM)) return false;
    if (!load_texture(a.far, "assets/veggies_far.png", false, ALLOC_VRAM)) return false;
    if (!load_texture(a.bg,  "assets/veggies_bg.png",  false, ALLOC_VRAM)) return false;
    if (!load_texture(a.mid, "assets/veggies_mid.png", false, ALLOC_VRAM)) return false;
    if (!load_texture(a.fg,  "assets/veggies_fg.png",  false, ALLOC_HEAP)) return false;

    if (!load_atlas_series(a.explo,  EXPLO_ATLAS_PAGES,  "assets/explo_atlas_%d.png"))  return false;
    if (!load_atlas_series(a.dirt,   DIRT_ATLAS_PAGES,   "assets/dirt_atlas_%d.png"))   return false;
    return true;
}

void preload_phase(Assets &a, int phase) {
    if (phase == 0 && a.potato_state == ASSET_UNLOADED) {
        a.potato_state = ASSET_LOADING;
        bool ok = load_atlas_series(a.potato, POTATO_ATLAS_PAGES, "assets/potato_atlas_%d.png", true);
        if (!ok) {
            unload_atlas_series(a.potato, POTATO_ATLAS_PAGES);
            a.potato_state = ASSET_UNLOADED;
            return;
        }
        __sync_synchronize();
        a.potato_state = ASSET_READY;
    } else if (phase == 1 && a.onion_state == ASSET_UNLOADED) {
        a.onion_state = ASSET_LOADING;
        bool ok = load_atlas_series(a.onion, ONION_ATLAS_PAGES, "assets/onion_atlas_%d.png", true);
        if (!ok) {
            unload_atlas_series(a.onion, ONION_ATLAS_PAGES);
            a.onion_state = ASSET_UNLOADED;
            return;
        }
        __sync_synchronize();
        a.onion_state = ASSET_READY;
    } else if (phase == 2 && a.carrot_state == ASSET_UNLOADED) {
        a.carrot_state = ASSET_LOADING;
        bool ok = load_atlas_series(a.carrot, CARROT_ATLAS_PAGES, "assets/carrot_atlas_%d.png", true)
               && load_atlas_series(a.radish, RADISH_ATLAS_PAGES, "assets/radish_atlas_%d.png", true);
        if (!ok) {
            unload_atlas_series(a.carrot, CARROT_ATLAS_PAGES);
            unload_atlas_series(a.radish, RADISH_ATLAS_PAGES);
            a.carrot_state = ASSET_UNLOADED;
            return;
        }
        __sync_synchronize();
        a.carrot_state = ASSET_READY;
    }
}

namespace {
struct BgJob {
    Assets *assets;
    int phase;
    SceUID thid;
    volatile bool done;
};
BgJob g_bg = {nullptr, 0, -1, false};

int bg_preload_entry(SceSize, void *) {
    preload_phase(*g_bg.assets, g_bg.phase);
    __sync_synchronize();
    g_bg.done = true;
    return 0;
}
} // namespace

void poll_bg_preload(Assets &a) {
    (void)a;
    if (g_bg.thid >= 0 && g_bg.done) {
        sceKernelWaitThreadEnd(g_bg.thid, nullptr);
        sceKernelDeleteThread(g_bg.thid);
        g_bg.thid = -1;
        g_bg.done = false;
    }
}

void start_bg_preload_phase(Assets &a, int phase) {
    poll_bg_preload(a);
    if (g_bg.thid >= 0) return;

    if (phase == 1 && a.onion_state != ASSET_UNLOADED) return;
    if (phase == 2 && a.carrot_state != ASSET_UNLOADED) return;
    if (phase == 0 && a.potato_state != ASSET_UNLOADED) return;

    g_bg.assets = &a;
    g_bg.phase = phase;
    g_bg.done = false;
    g_bg.thid = sceKernelCreateThread("asset_bg", bg_preload_entry, 0x28, 0x10000, 0, nullptr);
    if (g_bg.thid >= 0) {
        sceKernelStartThread(g_bg.thid, 0, nullptr);
    } else {
        preload_phase(a, phase);
    }
}

void unload_phase_assets(Assets &a, int phase) {
    poll_bg_preload(a);
    if (g_bg.thid >= 0 && g_bg.phase == phase) {
        sceKernelWaitThreadEnd(g_bg.thid, nullptr);
        sceKernelDeleteThread(g_bg.thid);
        g_bg.thid = -1;
    }
    if (phase == 0 && a.potato_state == ASSET_READY) {
        unload_atlas_series(a.potato, POTATO_ATLAS_PAGES);
        a.potato_state = ASSET_UNLOADED;
    } else if (phase == 1 && a.onion_state == ASSET_READY) {
        unload_atlas_series(a.onion, ONION_ATLAS_PAGES);
        a.onion_state = ASSET_UNLOADED;
    } else if (phase == 2 && a.carrot_state == ASSET_READY) {
        unload_atlas_series(a.carrot, CARROT_ATLAS_PAGES);
        unload_atlas_series(a.radish, RADISH_ATLAS_PAGES);
        a.carrot_state = ASSET_UNLOADED;
    }
    if (a.potato_state == ASSET_UNLOADED && a.onion_state == ASSET_UNLOADED && a.carrot_state == ASSET_UNLOADED) {
        g_phase_arena.used = 0;
    }
}

void free_assets(Assets &a) {
    if (g_bg.thid >= 0) {
        sceKernelWaitThreadEnd(g_bg.thid, nullptr);
        sceKernelDeleteThread(g_bg.thid);
        g_bg.thid = -1;
    }
    unload_atlas_series(a.cuphead, a.cuphead_count);
    free_texture(a.hud);
    free_texture(a.sky);
    free_texture(a.far);
    free_texture(a.bg);
    free_texture(a.mid);
    free_texture(a.fg);
    unload_atlas_series(a.explo, EXPLO_ATLAS_PAGES);
    unload_atlas_series(a.dirt, DIRT_ATLAS_PAGES);
    unload_atlas_series(a.radish, RADISH_ATLAS_PAGES);
    unload_atlas_series(a.potato, POTATO_ATLAS_PAGES);
    unload_atlas_series(a.onion, ONION_ATLAS_PAGES);
    unload_atlas_series(a.carrot, CARROT_ATLAS_PAGES);
    if (g_phase_arena.block_id >= 0) {
        sceKernelFreePartitionMemory(g_phase_arena.block_id);
        g_phase_arena = {-1, nullptr, 0, 0};
    }
}
