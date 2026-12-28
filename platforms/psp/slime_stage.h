#pragma once
// Goopy Le Grande en PSP: hojas nativas 3/8 (pack_isle1_native.py, 1 texel = 1 pixel en 480x272)
// con tabla SpriteFrame cargada solo durante el combate (slime_nat.tab). Lo incluye gu_world.cpp.
#include "slime_native_sheets.h"
#include "stage_sheets.h"

static const SpriteFrame *g_slime_nat_frames = nullptr;
const SpriteFrame *slime_native_frames() { return g_slime_nat_frames; }

struct SlimeStage {
    StageTable table;

    void close() {
        table.close();
        g_slime_nat_frames = nullptr;
    }

    void load() {
        g_slime_nat_frames = reinterpret_cast<const SpriteFrame *>(
            table.open("assets/slime_nat.tab", SLIME_NAT_TAB_BYTES));
        if (!g_slime_nat_frames) {
            io_report("tabla", "assets/slime_nat.tab", 0);
            ++cache_errors;
            return;
        }
        open_stage_bank("assets/slime.lz4");
        group(art.slime_bg, "slime_bg", 3);
        static_assert(SLIME_NAT_PAGES <= int(sizeof(art.isle2) / sizeof(*art.isle2)));
        group(art.isle2, "slime_nat", 0, SLIME_NAT_PAGES);
        for (int i = 0; i < SLIME_NAT_PAGES; ++i)
            if (art.isle2[i].tex)
                art.isle2[i].tex->u_scale = art.isle2[i].tex->v_scale = 0.375f;
    }

    void opening() {
        if (!g_slime_nat_frames)
            return;
        warm_pose(art.isle2, g_slime_nat_frames[SLIME_ANIMS[SLIME_INTRO].start]);
    }
};
static SlimeStage slime_stage;
