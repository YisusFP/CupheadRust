#pragma once
// Ribby & Croaks en PSP: hojas nativas 3/8 puras (ranas + tragamonedas + salon frogs_bg_nat),
// tablas .tab fuera del EBOOT y streaming por fase con sheet_store.h. Lo incluye gu_world.cpp.
#include "frogs_native_sheets.h"
#include "frogs_morph_native_sheets.h"

static const SpriteFrame *g_frogs_f = nullptr;
static const SpriteFrame *g_frogs_morph_f = nullptr;
static SplitBgTab g_frogs_bg_tab;

static constexpr int FR_OFF_MAIN  = 0;
static constexpr int FR_OFF_MORPH = FROGS_NAT_PAGES;
static constexpr int FR_NAT_TOTAL = FR_OFF_MORPH + FROGS_MORPH_NAT_PAGES;

const SpriteFrame *frogs_nat_frames() { return g_frogs_f; }
const SpriteFrame *frogs_nat_morph_frames() { return g_frogs_morph_f; }
const Sprite *frogs_nat_pages() { return art.isle2 + FR_OFF_MAIN; }
const Sprite *frogs_nat_morph_pages() { return art.isle2 + FR_OFF_MORPH; }
int frogs_bg_nat_count(int fidx) { return g_frogs_bg_tab.count_of(fidx); }
const SpriteFrame *frogs_bg_nat_parts(int fidx) { return g_frogs_bg_tab.parts_of(fidx); }
const Sprite *frogs_bg_nat_pages() { return art.isle2_bg; }

struct FrogsStage {
    StageTable tabs[2];
    int moment = -1;
    bool released = false;

    void close() {
        for (auto &t : tabs) t.close();
        g_frogs_bg_tab.close();
        g_frogs_f = g_frogs_morph_f = nullptr;
        moment = -1;
        released = false;
    }

    static void load_slice(Sprite *dst, const char *name, int n) {
        for (int i = 0; i < n; ++i) {
            char path[64];
            snprintf(path, sizeof path, "assets/%s_atlas_%d.gu", name, i);
            dst[i] = load_sprite(&renderer, path);
            if (dst[i].tex)
                dst[i].tex->u_scale = dst[i].tex->v_scale = 0.375f;
        }
    }

    void load() {
        moment = -1;
        released = false;
        g_frogs_f       = reinterpret_cast<const SpriteFrame *>(tabs[0].open("assets/frogs_nat.tab",       FROGS_NAT_TAB_BYTES));
        g_frogs_morph_f = reinterpret_cast<const SpriteFrame *>(tabs[1].open("assets/frogs_morph_nat.tab", FROGS_MORPH_NAT_TAB_BYTES));
        const bool bg_ok = g_frogs_bg_tab.open("assets/frogs_bg_nat.tab", FROGS_BG_NAT_TAB_BYTES, FROGS_BG_NAT_FRAMES);
        if (!g_frogs_f || !g_frogs_morph_f || !bg_ok) {
            close();
            ++cache_errors;
            return;
        }
        open_stage_bank("assets/frogs.lz4");
        load_bg_nat_pages("frogs_bg_nat", FROGS_BG_NAT_PAGES);
        art.frogs_slot = load_sprite(&renderer, "assets/frogs_slot.gu");
        art.frogs_slot_flash = load_sprite(&renderer, "assets/frogs_slot_flash.gu");
        static_assert(FR_NAT_TOTAL <= int(sizeof(art.isle2) / sizeof(*art.isle2)));
        load_slice(art.isle2 + FR_OFF_MAIN,  "frogs_nat",       FROGS_NAT_PAGES);
        load_slice(art.isle2 + FR_OFF_MORPH, "frogs_morph_nat", FROGS_MORPH_NAT_PAGES);
    }

    void store(int act, bool results, bool wait) {
        const int key = act * 2 + (results ? 1 : 0);
        if (key == moment) return;
        moment = key;
        SDL_Texture *list[FR_NAT_TOTAL + FROGS_BG_NAT_PAGES + 2];
        int n = 0;
        auto add = [&](const Sprite &s) { if (s.tex) list[n++] = s.tex; };
        for (int i = 0; i < FROGS_BG_NAT_PAGES; ++i) add(art.isle2_bg[i]);
        if (act == 0) {
            for (int i = 0; i < FROGS_NAT_PAGES; ++i) add(art.isle2[FR_OFF_MAIN + i]);
            add(art.frogs_slot);
            add(art.frogs_slot_flash);
            for (int i = 0; i < FROGS_MORPH_NAT_PAGES; ++i) add(art.isle2[FR_OFF_MORPH + i]);
        } else {
            add(art.frogs_slot);
            add(art.frogs_slot_flash);
            for (int i = 0; i < FROGS_MORPH_NAT_PAGES; ++i) add(art.isle2[FR_OFF_MORPH + i]);
            for (int i = 0; i < FROGS_NAT_PAGES; ++i) add(art.isle2[FR_OFF_MAIN + i]);
        }
        gu_want_sheets(list, n, results);
        if (wait) gu_fetch_sheets(true);
    }

    void opening() {
        if (!g_frogs_f) return;
        moment = -1;
        released = false;
        store(0, false, true);
        warm_scene("weapons", 3);
        for (int i = 0; i < FROGS_BG_NAT_PAGES; ++i) warm_page(art.isle2_bg[i]);
        for (int page : {1, 2}) warm_page(art.cuphead[page]);
        warm_pose(art.isle2 + FR_OFF_MAIN, g_frogs_f[FROGS_ANIMS[FS_INTRO_START].start]);
        warm_pose(art.isle2 + FR_OFF_MAIN, g_frogs_f[FROGS_ANIMS[FT_INTRO_FULL].start]);
        warm_pose(art.isle2 + FR_OFF_MAIN, g_frogs_f[FROGS_ANIMS[FS_INTRO_INIT].start]);
        warm_pose(art.isle2 + FR_OFF_MAIN, g_frogs_f[FROGS_ANIMS[FT_INTRO_START].start]);
    }

    void retry() {
        moment = -1;
        released = false;
        for (int i = 0; i < FROGS_MORPH_NAT_PAGES; ++i) deprioritize_page(art.isle2[FR_OFF_MORPH + i]);
        deprioritize_page(art.frogs_slot);
        deprioritize_page(art.frogs_slot_flash);
        for (int i = 0; i < FROGS_BG_NAT_PAGES; ++i) warm_page(art.isle2_bg[i]);
        for (auto p : art.cuphead) warm_page(p);
        warm_page(art.explo[0]);
        warm_page(art.hud);
        for (auto p : art.ui) warm_page(p);
    }

    void anticipate(const GameState &state, bool spare) {
        FrogsView v{};
        if (!g_frogs_f || !frogs_view(&state, &v)) return;
        if (!released && state.intro_state == INTRO_STATE_FIGHT) {
            for (auto page : art.ui) deprioritize_page(page);
            released = true;
        }
        const bool simple = state.difficulty == 0;
        const bool near = !simple && state.enemy.max_hp > 0 && state.enemy.hp <= state.enemy.max_hp * .48f;
        const int act = (v.morph_active || v.state == 2 || near) ? 1 : 0;
        store(act, state.hp <= 0 || v.morph_dead || v.frogs_dead || state.level_won, false);
        gu_fetch_sheets(false);
        if (!spare || state.hp <= 0 || state.level_won) return;
        if (act == 1 && !v.morph_active && g_frogs_morph_f) {
            if (gu_sheet_ready(art.frogs_slot.tex) && queue_page(art.frogs_slot, true)) return;
            if (gu_sheet_ready(art.frogs_slot_flash.tex) && queue_page(art.frogs_slot_flash, true)) return;
            const auto &open_a = FROGS_MORPH_ANIMS[FM_OPEN];
            for (int k = 0; k < open_a.count && k < 5; ++k) {
                const Sprite &p = art.isle2[FR_OFF_MORPH + g_frogs_morph_f[open_a.start + k].page];
                if (gu_sheet_ready(p.tex) && queue_page(p, true)) return;
            }
        }
    }
};
static FrogsStage frogs_stage;
