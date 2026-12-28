#pragma once
// Hilda Berg + Shmup Tutorial en PSP: hojas nativas 3/8 puras (jefa + cielos/fondos partidos blimp_bg_nat),
// tablas .tab y mapa Mugman fuera del EBOOT, y streaming por fase con sheet_store.h. Lo incluye gu_world.cpp.
#include "blimp_native_sheets.h"
#include "blimp_extra_native_sheets.h"

void mug_set_blimp_nat(const void *data, unsigned count);

static const SpriteFrame *g_blimp_f = nullptr;
static const SpriteFrame *g_blimp_extra_f = nullptr;
static SplitBgTab g_blimp_bg_tab;

static constexpr int BL_OFF_MAIN  = 0;
static constexpr int BL_OFF_EXTRA = BLIMP_NAT_PAGES;
static constexpr int BL_NAT_TOTAL = BL_OFF_EXTRA + BLIMP_EXTRA_NAT_PAGES;

const SpriteFrame *blimp_nat_frames() { return g_blimp_f; }
const SpriteFrame *blimp_nat_extra_frames() { return g_blimp_extra_f; }
const Sprite *blimp_nat_pages() { return art.isle2 + BL_OFF_MAIN; }
const Sprite *blimp_nat_extra_pages() { return art.isle2 + BL_OFF_EXTRA; }
int blimp_bg_nat_count(int fidx) { return g_blimp_bg_tab.count_of(fidx - BLIMP_BG_NAT_BASE); }
const SpriteFrame *blimp_bg_nat_parts(int fidx) { return g_blimp_bg_tab.parts_of(fidx - BLIMP_BG_NAT_BASE); }
const Sprite *blimp_bg_nat_pages() { return art.isle2_bg; }

struct BlimpStage {
    StageTable tabs[3];
    int moment = -1;
    bool released = false;

    void close() {
        for (auto &t : tabs) t.close();
        g_blimp_bg_tab.close();
        g_blimp_f = g_blimp_extra_f = nullptr;
        mug_set_blimp_nat(nullptr, 0);
        moment = -1;
        released = false;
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

    bool open_tables_and_sheets(bool with_bg) {
        moment = -1;
        released = false;
        g_blimp_f       = reinterpret_cast<const SpriteFrame *>(tabs[0].open("assets/blimp_nat.tab",       BLIMP_NAT_TAB_BYTES));
        g_blimp_extra_f = reinterpret_cast<const SpriteFrame *>(tabs[1].open("assets/blimp_extra_nat.tab", BLIMP_EXTRA_NAT_TAB_BYTES));
        const void *mug = tabs[2].open("assets/blimp_mug_nat.tab", BLIMP_MUG_NAT_BYTES);
        const bool bg_ok = !with_bg || g_blimp_bg_tab.open("assets/blimp_bg_nat.tab", BLIMP_BG_NAT_TAB_BYTES, BLIMP_BG_NAT_FRAMES);
        if (!g_blimp_f || !g_blimp_extra_f || !bg_ok) {
            close();
            ++cache_errors;
            return false;
        }
        mug_set_blimp_nat(mug, mug ? BLIMP_MUG_NAT_COUNT : 0u);
        open_stage_bank("assets/blimp.lz4");
        if (with_bg)
            load_bg_nat_pages("blimp_bg_nat", BLIMP_BG_NAT_PAGES);
        static_assert(BL_NAT_TOTAL <= int(sizeof(art.isle2) / sizeof(*art.isle2)));
        load_slice(art.isle2 + BL_OFF_MAIN,  "blimp_nat",       BLIMP_NAT_PAGES,       BLIMP_NAT_38_PAGES);
        load_slice(art.isle2 + BL_OFF_EXTRA, "blimp_extra_nat", BLIMP_EXTRA_NAT_PAGES, BLIMP_EXTRA_NAT_38_PAGES);
        return true;
    }

    void load() { open_tables_and_sheets(true); }

    void load_tutorial() {
        if (!open_tables_and_sheets(false)) return;
        SDL_Texture *list[BL_NAT_TOTAL];
        bool seen[BL_NAT_TOTAL]{};
        int n = 0;
        auto add_main_range = [&](int a0, int a1) {
            for (int a = a0; a <= a1 && a < BLIMP_ANIM_COUNT; ++a) {
                const auto &d = BLIMP_ANIMS[a];
                for (int k = 0; k < d.count; ++k) {
                    const int idx = d.start + k;
                    if (idx >= BLIMP_BG_NAT_BASE) continue;
                    const int p = g_blimp_f[idx].page;
                    if (p < BLIMP_NAT_PAGES && !seen[p]) {
                        seen[p] = true;
                        if (art.isle2[p].tex) list[n++] = art.isle2[p].tex;
                    }
                }
            }
        };
        add_main_range(BL_BASE_PL, BBG_SKY - 1);
        add_main_range(BE_3_ENEMYEXPLODE, BE_3_ENEMYEXPLODE);
        for (int i = 0; i < BLIMP_EXTRA_NAT_PAGES; ++i)
            if (art.isle2[BL_OFF_EXTRA + i].tex) list[n++] = art.isle2[BL_OFF_EXTRA + i].tex;
        gu_want_sheets(list, n, false);
        gu_fetch_sheets(true);
        warm_pose(art.isle2 + BL_OFF_MAIN, g_blimp_f[BLIMP_ANIMS[BL_BASE_PL].start]);
    }

    void store(int act, bool results, bool wait) {
        if (!g_blimp_f) return;
        const int key = act * 2 + (results ? 1 : 0);
        if (key == moment) return;
        moment = key;
        SDL_Texture *list[BL_NAT_TOTAL + BLIMP_BG_NAT_PAGES];
        bool seen[BL_NAT_TOTAL]{};
        bool seen_bg[BLIMP_BG_NAT_PAGES]{};
        int n = 0;
        auto add_page = [&](int idx) {
            if (idx >= 0 && idx < BL_NAT_TOTAL && !seen[idx]) {
                seen[idx] = true;
                if (art.isle2[idx].tex) list[n++] = art.isle2[idx].tex;
            }
        };
        auto add_bg = [&](int idx) {
            if (idx >= 0 && idx < BLIMP_BG_NAT_PAGES && !seen_bg[idx]) {
                seen_bg[idx] = true;
                if (art.isle2_bg[idx].tex) list[n++] = art.isle2_bg[idx].tex;
            }
        };
        auto add_main_range = [&](int a0, int a1) {
            for (int a = a0; a <= a1 && a < BLIMP_ANIM_COUNT; ++a) {
                const auto &d = BLIMP_ANIMS[a];
                for (int k = 0; k < d.count; ++k) {
                    const int idx = d.start + k;
                    if (idx < BLIMP_BG_NAT_BASE) add_page(BL_OFF_MAIN + g_blimp_f[idx].page);
                }
            }
        };
        // Piloto y fondos 3/8 siempre primero.
        add_main_range(BL_BASE_PL, BBG_SKY - 1);
        for (int i = 0; i < BLIMP_BG_NAT_PAGES; ++i) add_bg(i);
        if (act == 0) {
            add_main_range(BL_BASE_BL, BL_BASE_BM - 1);
            add_main_range(BL_BASE_BE, BL_BASE_BUA - 1);
            add_main_range(BL_BASE_BDX, BL_BASE_PL - 1);
            for (int i = 0; i < BLIMP_EXTRA_NAT_PAGES; ++i) add_page(BL_OFF_EXTRA + i);
            add_main_range(BL_BASE_BM, BL_BASE_BE - 1);
            add_main_range(BL_BASE_BUA, BL_BASE_BDX - 1);
        } else {
            add_main_range(BL_BASE_BM, BL_BASE_BE - 1);
            add_main_range(BL_BASE_BUA, BL_BASE_BDX - 1);
            for (int i = 0; i < BLIMP_EXTRA_NAT_PAGES; ++i) add_page(BL_OFF_EXTRA + i);
            add_main_range(BL_BASE_BL, BL_BASE_BM - 1);
            add_main_range(BL_BASE_BE, BL_BASE_BUA - 1);
            add_main_range(BL_BASE_BDX, BL_BASE_PL - 1);
        }
        gu_want_sheets(list, n, results);
        if (wait) gu_fetch_sheets(true);
    }

    void opening() {
        if (!g_blimp_f) return;
        moment = -1;
        released = false;
        store(0, false, true);
        for (int i = 0; i < BLIMP_BG_NAT_PAGES && i < 8; ++i) warm_page(art.isle2_bg[i]);
        warm_pose(art.isle2 + BL_OFF_MAIN, g_blimp_f[BLIMP_ANIMS[BL_0_INTROSTART].start]);
        warm_pose(art.isle2 + BL_OFF_MAIN, g_blimp_f[BLIMP_ANIMS[BL_BASE_PL].start]);
        warm_page(art.explo[0]);
        warm_page(art.hud);
        for (auto p : art.ui) warm_page(p);
    }

    void retry() {
        moment = -1;
        released = false;
        warm_page(art.explo[0]);
        warm_page(art.hud);
        for (auto p : art.ui) warm_page(p);
    }

    void anticipate(const GameState &state, bool spare) {
        BlimpView v{};
        if (!g_blimp_f || !blimp_view(&state, &v)) return;
        if (!released && state.intro_state == INTRO_STATE_FIGHT) {
            for (auto page : art.ui) deprioritize_page(page);
            released = true;
        }
        const bool near_moon = state.difficulty != 0 && v.max_hp > 0 && v.hp <= .42f * v.max_hp;
        const int act = (v.moon_started || near_moon) ? 1 : 0;
        store(act, state.hp <= 0 || state.level_won, false);
        gu_fetch_sheets(false);
        if (!spare || state.hp <= 0 || state.level_won) return;
        if (act == 1 && !v.moon_started) {
            static const uint16_t pre_bg[] = {
                BBG_SKY_NIGHT, BBG_STARS_NIGHT_0001, BBG_LIGHT_HILLS_NIGHT, BBG_DARK_HILLS_NIGHT,
                BBG_MIST_NIGHT_0001, BBG_CLOUDS_NIGHT_0001
            };
            for (int id : pre_bg) {
                const int fidx = BLIMP_ANIMS[id].start;
                const int cnt = blimp_bg_nat_count(fidx);
                const SpriteFrame *ps = blimp_bg_nat_parts(fidx);
                for (int k = 0; k < cnt; ++k) {
                    const Sprite &p = art.isle2_bg[ps[k].page];
                    if (gu_sheet_ready(p.tex) && queue_page(p, true)) return;
                }
            }
            for (int id : {int(BM_0_MOONMORPHSTART), int(BM_5_MOONIDLE)}) {
                const auto &d = BLIMP_ANIMS[id];
                if (!d.count) continue;
                const Sprite &p = art.isle2[BL_OFF_MAIN + g_blimp_f[d.start].page];
                if (gu_sheet_ready(p.tex) && queue_page(p, true)) return;
            }
        }
    }
};
static BlimpStage blimp_stage;
