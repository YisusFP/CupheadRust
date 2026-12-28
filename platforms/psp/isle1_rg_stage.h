#pragma once
// Forest Follies y Treetop Trouble en PSP a escala nativa con zoom (5/16 = 0.3125) con tablas externas
// y streaming por 64 zonas (decorado + enemigos en SheetStore). Solo lo incluye platforms/psp/gu_world.cpp.
#include "../../shared/forest_atlas.h"
#include "../../shared/forest_enemy_atlas.h"
#include "../../shared/tree_atlas.h"
#include "../../shared/tree_enemy_atlas.h"
#include "stage_sheets.h"
#include <cstddef>

static_assert(sizeof(ForestSprite) == 20 && offsetof(ForestSprite, ox) == 12);

namespace {
struct RgDecorTab {
    StageTable table;
    const uint16_t *starts = nullptr;
    const uint16_t *counts = nullptr;
    const ForestSprite *orig = nullptr;
    const ForestSprite *parts = nullptr;
    int n_sprites = 0;

    bool open(const char *path, unsigned bytes, int n) {
        close();
        const unsigned char *d = table.open(path, bytes);
        if (!d) return false;
        starts = reinterpret_cast<const uint16_t *>(d);
        counts = starts + n;
        orig = reinterpret_cast<const ForestSprite *>(d + n * 4);
        parts = orig + n;
        n_sprites = n;
        return true;
    }
    void close() {
        table.close();
        starts = counts = nullptr;
        orig = parts = nullptr;
        n_sprites = 0;
    }
};

struct RgEnemyTab {
    StageTable table;
    const ForestSprite *sprites = nullptr;
    int n_sprites = 0;

    bool open(const char *path, unsigned bytes, int n) {
        close();
        const unsigned char *d = table.open(path, bytes);
        if (!d) return false;
        sprites = reinterpret_cast<const ForestSprite *>(d);
        n_sprites = n;
        return true;
    }
    void close() {
        table.close();
        sprites = nullptr;
        n_sprites = 0;
    }
};

const ForestSprite g_empty_rg_spr = {};
RgDecorTab g_forest_tab, g_tree_tab;
RgEnemyTab g_forest_en_tab, g_tree_en_tab;
} // namespace

const ForestSprite &forest_nat_orig(int i) {
    return (g_forest_tab.orig && i >= 0 && i < g_forest_tab.n_sprites) ? g_forest_tab.orig[i] : g_empty_rg_spr;
}
int forest_nat_count(int i) {
    return (g_forest_tab.counts && i >= 0 && i < g_forest_tab.n_sprites) ? int(g_forest_tab.counts[i]) : 0;
}
const ForestSprite *forest_nat_parts(int i) {
    return (g_forest_tab.parts && g_forest_tab.starts && i >= 0 && i < g_forest_tab.n_sprites)
           ? (g_forest_tab.parts + g_forest_tab.starts[i]) : nullptr;
}
const ForestSprite &forest_en_nat_sprite(int i) {
    return (g_forest_en_tab.sprites && i >= 0 && i < g_forest_en_tab.n_sprites) ? g_forest_en_tab.sprites[i] : g_empty_rg_spr;
}

const ForestSprite &tree_nat_orig(int i) {
    return (g_tree_tab.orig && i >= 0 && i < g_tree_tab.n_sprites) ? g_tree_tab.orig[i] : g_empty_rg_spr;
}
int tree_nat_count(int i) {
    return (g_tree_tab.counts && i >= 0 && i < g_tree_tab.n_sprites) ? int(g_tree_tab.counts[i]) : 0;
}
const ForestSprite *tree_nat_parts(int i) {
    return (g_tree_tab.parts && g_tree_tab.starts && i >= 0 && i < g_tree_tab.n_sprites)
           ? (g_tree_tab.parts + g_tree_tab.starts[i]) : nullptr;
}
const ForestSprite &tree_en_nat_sprite(int i) {
    return (g_tree_en_tab.sprites && i >= 0 && i < g_tree_en_tab.n_sprites) ? g_tree_en_tab.sprites[i] : g_empty_rg_spr;
}

struct ForestStage {
    int moment = -1, key = -1, next = 0;
    unsigned frame = 0;
    SheetList soon;

    void close() {
        g_forest_tab.close();
        g_forest_en_tab.close();
    }
    void load() {
        if (!g_forest_tab.open("assets/forest_nat.tab", FOREST_NAT_TAB_BYTES, FOREST_NAT_SPRITES)) ++cache_errors;
        if (!g_forest_en_tab.open("assets/forest_en_nat.tab", FOREST_EN_NAT_TAB_BYTES, FOREST_EN_NAT_SPRITES)) ++cache_errors;
        open_stage_bank("assets/forest.lz4");
        group(art.forest, "forest_nat");
        group(art.forest_en, "forest_en_nat");
        art.slime_bg[1] = load_sprite(&renderer, "assets/slime_bg_atlas_1.gu");
    }
    static float camera(const GameState *s) {
        ForestView v;
        return s && forest_view(s, &v) ? v.cam_x : -86.f;
    }
    static int zone(float x) {
        const int k = int((x - RG_ZONE_FIRST) / RG_ZONE_SIZE);
        return k < 0 ? 0 : k >= RG_ZONE_COUNT ? RG_ZONE_COUNT - 1 : k;
    }
    static void of_zone(SheetList &s, int k) {
        if (k < 0 || k >= RG_ZONE_COUNT) return;
        const uint64_t bit = 1ull << k;
        for (int i = 0; i < FOREST_NAT_PAGES; ++i)
            if (FOREST_SHEET_ZONES[i] & bit) s.add(art.forest[i]);
        for (int i = 0; i < FOREST_EN_NAT_PAGES; ++i)
            if (FOREST_EN_SHEET_ZONES[i] & bit) s.add(art.forest_en[i]);
    }
    static void warm(SDL_Texture *t) { Sprite s{}; s.tex = t; warm_page(s); }

    void store(float x, bool lost, bool cards, bool wait) {
        const int at = zone(x), now = at | (lost << 8) | (cards << 9);
        if (now == moment) return;
        moment = now;
        SheetList s;
        of_zone(s, at);
        of_zone(s, at + 1);
        if (cards) for (const auto &page : art.rg_ui) s.add(page);
        of_zone(s, at + 2);
        of_zone(s, at - 1);
        for (int k = 3; k < 16; ++k) {
            of_zone(s, at + k);
            if (k == 5) of_zone(s, at - 2);
        }
        for (int k = 0; lost && k < 4; ++k) of_zone(s, k);
        gu_want_sheets(s.list, s.count, at >= 46);
        if (wait) gu_fetch_sheets(true);
    }

    void opening(const GameState *state) {
        if (!g_forest_tab.orig) return;
        moment = key = -1;
        const float x = camera(state);
        store(x, false, true, true);
        SheetList first;
        of_zone(first, zone(x));
        for (int i = first.count; i--;) warm(first.list[i]);
        warm_page(art.slime_bg[1]);
        if (!nativeMug) for (auto page : art.cuphead) warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
        for (int k : {0, 15, 16, 1, 2, 3, 4}) warm_page(art.rg_ui[k]);
    }

    void anticipate(const GameState &state, bool spare) {
        if (!g_forest_tab.orig) return;
        ForestView v;
        if (!forest_view(&state, &v)) return;
        const bool cards = state.intro_state != INTRO_STATE_FIGHT || state.fight_time < 2.f || v.cam_x > 25000.f;
        store(v.cam_x, state.hp <= 0, cards, false);
        gu_fetch_sheets(false);
        if (!spare || state.hp <= 0) return;
        const float ahead = v.cam_x + (state.x < v.cam_x - 260.f ? -700.f : 900.f);
        const int now = zone(ahead);
        if (now != key) {
            key = now; next = 0; soon.count = 0;
            of_zone(soon, now);
        }
        for (; next < soon.count; ++next) {
            Sprite page{}; page.tex = soon.list[next];
            if (!gu_sheet_ready(page.tex)) break;
            if (queue_page(page, true)) { ++next; return; }
        }
        extern void live_touch(Sprite);
        if (++frame % 8 == 0) for (int i = next; i--;) {
            Sprite page{}; page.tex = soon.list[i]; live_touch(page);
        }
        if (!nativeMug && frame % 8 == 4) for (auto page : art.cuphead) live_touch(page);
    }
};

struct TreeStage {
    int moment = -1, key = -1, next = 0;
    unsigned frame = 0;
    bool windows_ready = false;
    SheetList soon;

    void close() {
        g_tree_tab.close();
        g_tree_en_tab.close();
        windows_ready = false;
    }
    void load() {
        if (!g_tree_tab.open("assets/tree_nat.tab", TREE_NAT_TAB_BYTES, TREE_NAT_SPRITES)) ++cache_errors;
        if (!g_tree_en_tab.open("assets/tree_en_nat.tab", TREE_EN_NAT_TAB_BYTES, TREE_EN_NAT_SPRITES)) ++cache_errors;
        open_stage_bank("assets/tree.lz4");
        group(art.tree, "tree_nat");
        group(art.tree_en, "tree_en_nat");
        art.slime_bg[1] = load_sprite(&renderer, "assets/slime_bg_atlas_1.gu");
        windows_ready = false;
#ifdef CUPHEAD_PSP_OPT
        extern void prepare_tree_bounds();
        prepare_tree_bounds();
#endif
    }
    static float progress(float x, float y) {
        return x + (y > 1200.f ? y - 1200.f : 0.f);
    }
    static float camera_prog(const GameState *s) {
        TreeView v;
        return s && tree_view(s, &v) ? progress(v.cam_x, v.cam_y) : -86.f;
    }
    static int zone(float p) {
        const int k = int((p - RG_ZONE_FIRST) / RG_ZONE_SIZE);
        return k < 0 ? 0 : k >= RG_ZONE_COUNT ? RG_ZONE_COUNT - 1 : k;
    }
    static void of_zone(SheetList &s, int k) {
        if (k < 0 || k >= RG_ZONE_COUNT) return;
        const uint64_t bit = 1ull << k;
        for (int i = 0; i < TREE_NAT_PAGES; ++i)
            if (TREE_SHEET_ZONES[i] & bit) s.add(art.tree[i]);
        for (int i = 0; i < TREE_EN_NAT_PAGES; ++i)
            if (TREE_EN_SHEET_ZONES[i] & bit) s.add(art.tree_en[i]);
    }
    static void warm(SDL_Texture *t) { Sprite s{}; s.tex = t; warm_page(s); }

    void store(float p, bool lost, bool cards, bool wait) {
        const int at = zone(p), now = at | (lost << 8) | (cards << 9);
        if (now == moment) return;
        moment = now;
        SheetList s;
        of_zone(s, at);
        of_zone(s, at + 1);
        if (cards) for (const auto &page : art.rg_ui) s.add(page);
        of_zone(s, at + 2);
        of_zone(s, at - 1);
        for (int k = 3; k < 16; ++k) {
            of_zone(s, at + k);
            if (k == 5) of_zone(s, at - 2);
        }
        for (int k = 0; lost && k < 4; ++k) of_zone(s, k);
        gu_want_sheets(s.list, s.count, at >= 46);
        if (wait) gu_fetch_sheets(true);
    }

    void opening(const GameState *state) {
        if (!g_tree_tab.orig) return;
        moment = key = -1;
        const float p = camera_prog(state);
        if (!windows_ready) {
            SheetList masks;
            for (int i = 0; i < TREE_DECOR_COUNT; ++i)
                if (TREE_DECOR[i].mat == 1) masks.add(art.tree[tree_nat_orig(TREE_DECOR[i].spr).page]);
            gu_want_sheets(masks.list, masks.count, false);
            gu_fetch_sheets(true);
            for (int i = masks.count; i--;) warm(masks.list[i]);
            tree_window_load(art.tree);
            windows_ready = true;
        }
        store(p, false, true, true);
        SheetList first;
        of_zone(first, zone(p));
        for (int i = first.count; i--;) warm(first.list[i]);
        warm_page(art.slime_bg[1]);
        if (!nativeMug) for (auto page : art.cuphead) warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
        for (int k : {0, 15, 16, 1, 2, 3, 4}) warm_page(art.rg_ui[k]);
    }

    void anticipate(const GameState &state, bool spare) {
        if (!g_tree_tab.orig) return;
        TreeView v;
        if (!tree_view(&state, &v)) return;
        const float p = progress(v.cam_x, v.cam_y);
        const bool cards = state.intro_state != INTRO_STATE_FIGHT || state.fight_time < 2.f || v.cam_x > 16000.f;
        store(p, state.hp <= 0, cards, false);
        gu_fetch_sheets(false);
        if (!spare || state.hp <= 0) return;
        const float ahead = p + (state.x < v.cam_x - 260.f ? -700.f : 900.f);
        const int now = zone(ahead);
        if (now != key) {
            key = now; next = 0; soon.count = 0;
            of_zone(soon, now);
        }
        for (; next < soon.count; ++next) {
            Sprite page{}; page.tex = soon.list[next];
            if (!gu_sheet_ready(page.tex)) break;
            if (queue_page(page, true)) { ++next; return; }
        }
        extern void live_touch(Sprite);
        if (++frame % 8 == 0) for (int i = next; i--;) {
            Sprite page{}; page.tex = soon.list[i]; live_touch(page);
        }
        if (!nativeMug && frame % 8 == 4) for (auto page : art.cuphead) live_touch(page);
    }
};

static ForestStage forest_stage;
static TreeStage tree_stage;
