#pragma once
// Goopy Le Grande en PSP: hojas nativas 3/8 para jefe (slime_nat) y fondo (slime_bg_nat),
// con tablas .tab fuera del EBOOT. Lo incluye gu_world.cpp.
#include "slime_native_sheets.h"

static const SpriteFrame *g_slime_nat_frames = nullptr;
static SplitBgTab g_slime_bg_tab;

const SpriteFrame *slime_native_frames() { return g_slime_nat_frames; }
int slime_bg_nat_count(int fidx) { return g_slime_bg_tab.count_of(fidx); }
const SpriteFrame *slime_bg_nat_parts(int fidx) { return g_slime_bg_tab.parts_of(fidx); }
const Sprite *slime_bg_nat_pages() { return art.isle2_bg; }

struct SlimeStage {
    StageTable table;

    void close() {
        table.close();
        g_slime_bg_tab.close();
        g_slime_nat_frames = nullptr;
    }

    void load() {
        g_slime_nat_frames = reinterpret_cast<const SpriteFrame *>(
            table.open("assets/slime_nat.tab", SLIME_NAT_TAB_BYTES));
        const bool bg_ok = g_slime_bg_tab.open("assets/slime_bg_nat.tab", SLIME_BG_NAT_TAB_BYTES, SLIME_BG_NAT_FRAMES);
        if (!g_slime_nat_frames || !bg_ok) {
            close();
            ++cache_errors;
            return;
        }
        open_stage_bank("assets/slime.lz4");
        load_bg_nat_pages("slime_bg_nat", SLIME_BG_NAT_PAGES, SLIME_BG_NAT_PAGES);
        static_assert(SLIME_NAT_PAGES <= int(sizeof(art.isle2) / sizeof(*art.isle2)));
        group(art.isle2, "slime_nat", 0, SLIME_NAT_PAGES);
        for (int i = 0; i < SLIME_NAT_PAGES; ++i)
            if (art.isle2[i].tex)
                art.isle2[i].tex->u_scale = art.isle2[i].tex->v_scale = 0.375f;
    }

    void opening() {
        if (!g_slime_nat_frames)
            return;
        for (int i = 0; i < SLIME_BG_NAT_PAGES; ++i)
            warm_page(art.isle2_bg[i]);
        warm_pose(art.isle2, g_slime_nat_frames[SLIME_ANIMS[SLIME_INTRO].start]);
    }
};
static SlimeStage slime_stage;
