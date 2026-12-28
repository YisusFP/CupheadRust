#pragma once
// Cagney Carnation en PSP: hojas nativas 3/8 puras agrupadas por fase (FLOWER_ANIM_GROUP),
// tablas .tab fuera del EBOOT y streaming + anticipacion completa con sheet_store.h. Lo incluye gu_world.cpp.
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
    struct List {
        SDL_Texture *list[FL_NAT_TOTAL + FLOWER_BG_NAT_PAGES];
        int count = 0;
        void add(SDL_Texture *t) {
            if (!t) return;
            for (int i = 0; i < count; ++i) if (list[i] == t) return;
            if (count < int(sizeof(list) / sizeof(*list))) list[count++] = t;
        }
        void bg() {
            for (int i = 0; i < FLOWER_BG_NAT_PAGES; ++i) add(art.isle2_bg[i].tex);
            for (int i = 0; i < FLOWER_PUFF_NAT_PAGES; ++i) add(art.isle2[FL_OFF_PUFF + i].tex);
        }
        void anim(int a) {
            if (!g_flower_f || a < 0 || a >= FL_BG_0) return;
            const auto &d = FLOWER_ANIMS[a];
            for (int k = 0; k < d.count; ++k) {
                const int idx = d.start + k;
                if (idx >= FLOWER_BG_NAT_BASE) continue;
                const int p = g_flower_f[idx].page;
                if (p < FLOWER_NAT_PAGES) add(art.isle2[FL_OFF_MAIN + p].tex);
            }
        }
        void range(int a0, int a1) { for (int a = a0; a <= a1; ++a) anim(a); }
        void group(uint8_t grp) {
            for (int a = 0; a < FL_BG_0; ++a)
                if (FLOWER_ANIM_GROUP[a] == grp) anim(a);
        }
    };

    StageTable tabs[2];
    int moment = -1, key = -1, next = 0;
    unsigned frame = 0;
    List soon;

    void close() {
        for (auto &t : tabs) t.close();
        g_flower_bg_tab.close();
        g_flower_f = g_flower_puff_f = nullptr;
        moment = key = -1;
        next = 0;
        soon.count = 0;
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

    void store(int act, bool results, bool wait) {
        const int now = act * 2 + (results ? 1 : 0);
        if (now == moment) return;
        moment = now;
        List s;
        s.bg();
        s.group(0); // plataformas, idle, blink, intro, explosiones
        if (act == 0) {
            s.group(1); // fase 1
            s.group(2); // fase 2 (cabe completo en Casual y Dev tras Oleada 1)
        } else {
            s.group(2); // fase 2 prioritaria
            s.group(1);
        }
        gu_want_sheets(s.list, s.count, results);
        if (wait) gu_fetch_sheets(true);
    }

    void load() {
        moment = key = -1;
        next = 0;
        soon.count = 0;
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
        moment = key = -1;
        next = 0;
        soon.count = 0;
        store(0, false, true);
        for (int i = 0; i < FLOWER_BG_NAT_PAGES; ++i) warm_page(art.isle2_bg[i]);
        List first;
        first.group(0);
        for (int i = 0; i < first.count && i < 10; ++i) { Sprite s{}; s.tex = first.list[i]; warm_page(s); }
        warm_page(art.isle2[FL_OFF_PUFF]);
        warm_pose(art.isle2 + FL_OFF_MAIN, g_flower_f[FLOWER_ANIMS[FL_MAN_0_INTROSTART].start]);
    }

    void plan(const FlowerView &v, bool near_p2) {
        if (v.phase2) {
            soon.range(FL_MAN_24_PHASETWOIDLE, FL_MAN_28_POLLENATTACKREPEAT);
            soon.range(FL_MAN_L1_1_MAINVINEINTRO, FL_MAN_L1_2_MAINVINELOOP);
            soon.range(FL_POLLEN_0_IDLE, FL_POLLEN_1_PINKIDLE);
            soon.range(FL_VINE_0_FRONTSTART, FL_VINE_L1_5_BACKSTART);
            soon.range(FL_X_HAND_F_START, FL_X_HAND_B_RETRACT);
            return;
        }
        if (near_p2) {
            soon.anim(FL_MAN_23_TRANSITIONINTOPHASE2);
            soon.range(FL_MAN_L1_1_MAINVINEINTRO, FL_MAN_L1_2_MAINVINELOOP);
            soon.anim(FL_MAN_24_PHASETWOIDLE);
            soon.range(FL_X_HAND_F_START, FL_X_HAND_B_RETRACT);
        }
        // Ataque actual + resto de fase 1 (lunge, pot hands, gatling, semillas y plantas).
        if (v.man_state >= FL_MAN_3_TOPLASERATTACKSTART && v.man_state <= FL_MAN_12_BOTTOMLASERATTACKEND) {
            soon.range(FL_MAN_3_TOPLASERATTACKSTART, FL_MAN_12_BOTTOMLASERATTACKEND);
        } else if (v.man_state >= FL_MAN_13_POTHANDSSTART && v.man_state <= FL_MAN_18_POTHANDSEND) {
            soon.range(FL_MAN_13_POTHANDSSTART, FL_MAN_18_POTHANDSEND);
            soon.range(FL_BOOM_0_IDLE, FL_BUL_2_FLOWERBULLETPOOF);
            soon.anim(FL_X_POD_FX);
        } else if (v.man_state >= FL_MAN_19_GATTLINGGUNSTART && v.man_state <= FL_MAN_21_GATTLINGGUNEND) {
            soon.range(FL_MAN_19_GATTLINGGUNSTART, FL_MAN_21_GATTLINGGUNEND);
            soon.anim(FL_X_GAT_FX);
            soon.range(FL_SEED_0_SEEDFALLING, FL_VENUS_10_PATHBCHOMP3);
            soon.range(FL_CHOMP_0_SPROUTSTART, FL_MBUL_1_DEATH);
        } else {
            soon.group(1);
        }
    }

    void anticipate(const GameState &state, bool spare) {
        FlowerView v{};
        if (!g_flower_f || !flower_view(&state, &v)) return;
        const bool simple = state.difficulty == 0;
        const bool near_p2 = !simple && state.enemy.max_hp > 0 && state.enemy.hp <= state.enemy.max_hp * .45f;
        const int act = (v.phase2 || near_p2) ? 1 : 0;
        store(act, state.hp <= 0 || v.dead || state.level_won, false);
        gu_fetch_sheets(false);
        if (state.hp <= 0 || state.level_won) return;
        extern void live_touch(Sprite);
        if (++frame % 8 == 0) {
            for (int i = soon.count; i--;) {
                Sprite page{};
                page.tex = soon.list[i];
                live_touch(page);
            }
        }
        if (!spare) return;
        const int now = (v.phase2 ? 64 : 0) + v.man_state * 2 + (near_p2 ? 1 : 0);
        if (now != key) {
            key = now;
            next = 0;
            soon.count = 0;
            plan(v, near_p2);
        }
        for (; next < soon.count; ++next) {
            Sprite page{};
            page.tex = soon.list[next];
            if (gu_sheet_ready(page.tex) && queue_page(page, true)) { ++next; return; }
        }
    }
};
static FlowerStage flower_stage;
