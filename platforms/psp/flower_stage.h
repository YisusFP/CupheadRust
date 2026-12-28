#pragma once
// Cagney Carnation en PSP: hojas nativas 3/8 (+2 hojas 1/4 para fondos anchos) y tablas .tab fuera del EBOOT.
// Lo incluye gu_world.cpp.
#include "flower_native_sheets.h"
#include "flower_puff_native_sheets.h"
#include "stage_sheets.h"

static const SpriteFrame *g_flower_f = nullptr;
static const SpriteFrame *g_flower_puff_f = nullptr;

static constexpr int FL_OFF_MAIN = 0;
static constexpr int FL_OFF_PUFF = FLOWER_NAT_PAGES;
static constexpr int FL_NAT_TOTAL = FL_OFF_PUFF + FLOWER_PUFF_NAT_PAGES;

const SpriteFrame *flower_nat_frames() { return g_flower_f; }
const SpriteFrame *flower_nat_puff_frames() { return g_flower_puff_f; }
const Sprite *flower_nat_pages() { return art.isle2 + FL_OFF_MAIN; }
const Sprite *flower_nat_puff_pages() { return art.isle2 + FL_OFF_PUFF; }

struct FlowerStage {
    StageTable tabs[2];

    void close() {
        for (auto &t : tabs) t.close();
        g_flower_f = g_flower_puff_f = nullptr;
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

    void load() {
        g_flower_f      = reinterpret_cast<const SpriteFrame *>(tabs[0].open("assets/flower_nat.tab",      FLOWER_NAT_TAB_BYTES));
        g_flower_puff_f = reinterpret_cast<const SpriteFrame *>(tabs[1].open("assets/flower_puff_nat.tab", FLOWER_PUFF_NAT_TAB_BYTES));
        if (!g_flower_f || !g_flower_puff_f) {
            close();
            ++cache_errors;
            return;
        }
        open_stage_bank("assets/flower.lz4");
        static_assert(FL_NAT_TOTAL <= int(sizeof(art.isle2) / sizeof(*art.isle2)));
        load_slice(art.isle2 + FL_OFF_MAIN, "flower_nat",      FLOWER_NAT_PAGES,      FLOWER_NAT_38_PAGES);
        load_slice(art.isle2 + FL_OFF_PUFF, "flower_puff_nat", FLOWER_PUFF_NAT_PAGES, FLOWER_PUFF_NAT_38_PAGES);
    }

    void opening() {
        if (!g_flower_f) return;
        // Todo Cagney cabe en los 5.12 MB de SheetStore con 8 franjas; se trae detras de la carga.
        SDL_Texture *list[FL_NAT_TOTAL];
        int n = 0;
        for (int i = FLOWER_NAT_38_PAGES; i < FLOWER_NAT_PAGES; ++i)
            if (art.isle2[FL_OFF_MAIN + i].tex) list[n++] = art.isle2[FL_OFF_MAIN + i].tex;
        for (int i = 0; i < FLOWER_NAT_38_PAGES; ++i)
            if (art.isle2[FL_OFF_MAIN + i].tex) list[n++] = art.isle2[FL_OFF_MAIN + i].tex;
        if (art.isle2[FL_OFF_PUFF].tex) list[n++] = art.isle2[FL_OFF_PUFF].tex;
        gu_want_sheets(list, n, false);
        gu_fetch_sheets(true);
        for (int i = FLOWER_NAT_38_PAGES; i < FLOWER_NAT_PAGES; ++i)
            warm_page(art.isle2[FL_OFF_MAIN + i]);
        for (int i = 0; i < FLOWER_NAT_PAGES && i < 12; ++i)
            warm_page(art.isle2[FL_OFF_MAIN + i]);
        warm_page(art.isle2[FL_OFF_PUFF]);
        warm_pose(art.isle2 + FL_OFF_MAIN, g_flower_f[FLOWER_ANIMS[FL_MAN_0_INTROSTART].start]);
        warm_pose(art.isle2 + FL_OFF_MAIN, g_flower_f[FLOWER_ANIMS[FL_BG_0].start]);
        warm_pose(art.isle2 + FL_OFF_MAIN, g_flower_f[FLOWER_ANIMS[FL_BG_6].start]);
    }

    void anticipate(const GameState &state) {
        if (!g_flower_f) return;
        if (state.hp <= 0 || state.level_won) {
            SDL_Texture *list[FL_NAT_TOTAL];
            int n = 0;
            for (int i = 0; i < FL_NAT_TOTAL; ++i)
                if (art.isle2[i].tex) list[n++] = art.isle2[i].tex;
            gu_want_sheets(list, n, true);
        }
        gu_fetch_sheets(false);
    }
};
static FlowerStage flower_stage;
