#pragma once
// Cagney Carnation en PSP: hojas nativas 3/8 puras (jefe + flower_bg_nat partido sin costuras)
// y tablas .tab fuera del EBOOT. Lo incluye gu_world.cpp.
#include "flower_native_sheets.h"
#include "flower_puff_native_sheets.h"

static const SpriteFrame *g_flower_f = nullptr;
static const SpriteFrame *g_flower_puff_f = nullptr;
static SplitBgTab g_flower_bg_tab;

static constexpr int FL_OFF_MAIN = 0;
static constexpr int FL_OFF_PUFF = FLOWER_NAT_PAGES;
static constexpr int FL_NAT_TOTAL = FL_OFF_PUFF + FLOWER_PUFF_NAT_PAGES;

const SpriteFrame *flower_nat_frames() { return g_flower_f; }
const SpriteFrame *flower_nat_puff_frames() { return g_flower_puff_f; }
const Sprite *flower_nat_pages() { return art.isle2 + FL_OFF_MAIN; }
const Sprite *flower_nat_puff_pages() { return art.isle2 + FL_OFF_PUFF; }
int flower_bg_nat_count(int fidx) { return g_flower_bg_tab.count_of(fidx - FLOWER_BG_NAT_BASE); }
const SpriteFrame *flower_bg_nat_parts(int fidx) { return g_flower_bg_tab.parts_of(fidx - FLOWER_BG_NAT_BASE); }
const Sprite *flower_bg_nat_pages() { return art.isle2_bg; }

struct FlowerStage {
    StageTable tabs[2];
    bool resWanted = false;

    void close() {
        for (auto &t : tabs) t.close();
        g_flower_bg_tab.close();
        g_flower_f = g_flower_puff_f = nullptr;
        resWanted = false;
    }

    static void load_slice(Sprite *dst, const char *name, int n, int n38) {
        for (int i = 0; i < n; ++i) {
            char path[64];
            snprintf(path, sizeof path, "assets/%s_atlas_%d.gu", name, i);
            dst[i] = load_sprite(&renderer, path);
            if (dst[i].tex) {
                const float sc = (i < n38) ? 0.375f : 0.25f;
                dst[i].tex->u_scale = dst[i].tex->v_scale = sc;
            }
        }
    }

    void want_all(bool results, bool wait) {
        SDL_Texture *list[FL_NAT_TOTAL + FLOWER_BG_NAT_PAGES];
        int n = 0;
        for (int i = 0; i < FLOWER_BG_NAT_PAGES; ++i)
            if (art.isle2_bg[i].tex) list[n++] = art.isle2_bg[i].tex;
        for (int i = 0; i < FL_NAT_TOTAL; ++i)
            if (art.isle2[i].tex) list[n++] = art.isle2[i].tex;
        gu_want_sheets(list, n, results);
        if (wait) gu_fetch_sheets(true);
    }

    void load() {
        resWanted = false;
        g_flower_f      = reinterpret_cast<const SpriteFrame *>(tabs[0].open("assets/flower_nat.tab",      FLOWER_NAT_TAB_BYTES));
        g_flower_puff_f = reinterpret_cast<const SpriteFrame *>(tabs[1].open("assets/flower_puff_nat.tab", FLOWER_PUFF_NAT_TAB_BYTES));
        const bool bg_ok = g_flower_bg_tab.open("assets/flower_bg_nat.tab", FLOWER_BG_NAT_TAB_BYTES, FLOWER_BG_NAT_FRAMES);
        if (!g_flower_f || !g_flower_puff_f || !bg_ok) {
            close();
            ++cache_errors;
            return;
        }
        open_stage_bank("assets/flower.lz4");
        load_bg_nat_pages("flower_bg_nat", FLOWER_BG_NAT_PAGES);
        static_assert(FL_NAT_TOTAL <= int(sizeof(art.isle2) / sizeof(*art.isle2)));
        load_slice(art.isle2 + FL_OFF_MAIN, "flower_nat",      FLOWER_NAT_PAGES,      FLOWER_NAT_38_PAGES);
        load_slice(art.isle2 + FL_OFF_PUFF, "flower_puff_nat", FLOWER_PUFF_NAT_PAGES, FLOWER_PUFF_NAT_38_PAGES);
    }

    void opening() {
        if (!g_flower_f) return;
        resWanted = false;
        want_all(false, true);
        for (int i = 0; i < FLOWER_BG_NAT_PAGES; ++i) warm_page(art.isle2_bg[i]);
        for (int i = 0; i < FLOWER_NAT_PAGES && i < 10; ++i) warm_page(art.isle2[FL_OFF_MAIN + i]);
        warm_page(art.isle2[FL_OFF_PUFF]);
        warm_pose(art.isle2 + FL_OFF_MAIN, g_flower_f[FLOWER_ANIMS[FL_MAN_0_INTROSTART].start]);
    }

    void anticipate(const GameState &state) {
        if (!g_flower_f) return;
        if (!resWanted && (state.hp <= 0 || state.level_won)) {
            resWanted = true;
            want_all(true, false);
        }
        gu_fetch_sheets(false);
    }
};
static FlowerStage flower_stage;
