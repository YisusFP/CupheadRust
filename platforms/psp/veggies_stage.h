#pragma once
// The Root Pack en PSP: hojas nativas 3/8 (pack_isle1_native.py) y tablas .tab fuera del EBOOT.
// Lo incluye gu_world.cpp.
#include "potato_native_sheets.h"
#include "onion_native_sheets.h"
#include "carrot_native_sheets.h"
#include "radish_native_sheets.h"
#include "dirt_native_sheets.h"
#include "stage_sheets.h"

static const SpriteFrame *g_veg_potato_f = nullptr;
static const SpriteFrame *g_veg_onion_f = nullptr;
static const SpriteFrame *g_veg_carrot_f = nullptr;
static const SpriteFrame *g_veg_radish_f = nullptr;
static const SpriteFrame *g_veg_dirt_f = nullptr;

static constexpr int VEG_OFF_POTATO = 0;
static constexpr int VEG_OFF_ONION  = VEG_OFF_POTATO + POTATO_NAT_PAGES;
static constexpr int VEG_OFF_CARROT = VEG_OFF_ONION  + ONION_NAT_PAGES;
static constexpr int VEG_OFF_RADISH = VEG_OFF_CARROT + CARROT_NAT_PAGES;
static constexpr int VEG_OFF_DIRT   = VEG_OFF_RADISH + RADISH_NAT_PAGES;
static constexpr int VEG_NAT_TOTAL  = VEG_OFF_DIRT   + DIRT_NAT_PAGES;

const SpriteFrame *veggies_nat_potato_frames() { return g_veg_potato_f; }
const SpriteFrame *veggies_nat_onion_frames()  { return g_veg_onion_f; }
const SpriteFrame *veggies_nat_carrot_frames() { return g_veg_carrot_f; }
const SpriteFrame *veggies_nat_radish_frames() { return g_veg_radish_f; }
const SpriteFrame *veggies_nat_dirt_frames()   { return g_veg_dirt_f; }

const Sprite *veggies_nat_potato_pages() { return art.isle2 + VEG_OFF_POTATO; }
const Sprite *veggies_nat_onion_pages()  { return art.isle2 + VEG_OFF_ONION; }
const Sprite *veggies_nat_carrot_pages() { return art.isle2 + VEG_OFF_CARROT; }
const Sprite *veggies_nat_radish_pages() { return art.isle2 + VEG_OFF_RADISH; }
const Sprite *veggies_nat_dirt_pages()   { return art.isle2 + VEG_OFF_DIRT; }

struct VeggiesStage {
    StageTable tabs[5];
    int plannedPhase = -1;
    unsigned planPage = 0;

    void reset_plan() { plannedPhase = -1; planPage = 0; }

    void close() {
        for (auto &t : tabs) t.close();
        g_veg_potato_f = g_veg_onion_f = g_veg_carrot_f = g_veg_radish_f = g_veg_dirt_f = nullptr;
        reset_plan();
    }

    static void load_slice(Sprite *dst, const char *name, int n, int warm = 0) {
        for (int i = 0; i < n; ++i) {
            char path[64];
            snprintf(path, sizeof path, "assets/%s_atlas_%d.gu", name, i);
            dst[i] = load_sprite(&renderer, path);
            if (dst[i].tex)
                dst[i].tex->u_scale = dst[i].tex->v_scale = 0.375f;
            if (i < warm)
                warm_page(dst[i]);
        }
    }

    void load() {
        reset_plan();
        g_veg_potato_f = reinterpret_cast<const SpriteFrame *>(tabs[0].open("assets/potato_nat.tab", POTATO_NAT_TAB_BYTES));
        g_veg_onion_f  = reinterpret_cast<const SpriteFrame *>(tabs[1].open("assets/onion_nat.tab",  ONION_NAT_TAB_BYTES));
        g_veg_carrot_f = reinterpret_cast<const SpriteFrame *>(tabs[2].open("assets/carrot_nat.tab", CARROT_NAT_TAB_BYTES));
        g_veg_radish_f = reinterpret_cast<const SpriteFrame *>(tabs[3].open("assets/radish_nat.tab", RADISH_NAT_TAB_BYTES));
        g_veg_dirt_f   = reinterpret_cast<const SpriteFrame *>(tabs[4].open("assets/dirt_nat.tab",   DIRT_NAT_TAB_BYTES));
        if (!g_veg_potato_f || !g_veg_onion_f || !g_veg_carrot_f || !g_veg_radish_f || !g_veg_dirt_f) {
            close();
            ++cache_errors;
            return;
        }
        open_stage_bank("assets/veggies.lz4");
        art.veggies_bg = load_sprite(&renderer, "assets/veggies_bg_atlas.gu");
        warm_page(art.veggies_bg);
        static_assert(VEG_NAT_TOTAL <= int(sizeof(art.isle2) / sizeof(*art.isle2)));
        load_slice(art.isle2 + VEG_OFF_POTATO, "potato_nat", POTATO_NAT_PAGES, 6);
        load_slice(art.isle2 + VEG_OFF_DIRT,   "dirt_nat",   DIRT_NAT_PAGES,   2);
        load_slice(art.isle2 + VEG_OFF_ONION,  "onion_nat",  ONION_NAT_PAGES);
        load_slice(art.isle2 + VEG_OFF_CARROT, "carrot_nat", CARROT_NAT_PAGES);
        load_slice(art.isle2 + VEG_OFF_RADISH, "radish_nat", RADISH_NAT_PAGES);
        warm_scene("weapons", 4);
    }

    void opening() {
        if (!g_veg_potato_f) return;
        warm_pose(art.isle2 + VEG_OFF_POTATO, g_veg_potato_f[POTATO_ANIMS[POTATO_INTRO].start]);
    }

    void retry() {
        reset_plan();
        for (int i = 0; i < CARROT_NAT_PAGES; ++i) deprioritize_page(art.isle2[VEG_OFF_CARROT + i]);
        for (int i = 0; i < ONION_NAT_PAGES;  ++i) deprioritize_page(art.isle2[VEG_OFF_ONION + i]);
        warm_page(art.veggies_bg);
        for (int i = 0; i < POTATO_NAT_PAGES && i < 6; ++i) warm_page(art.isle2[VEG_OFF_POTATO + i]);
        for (int i = 0; i < DIRT_NAT_PAGES; ++i) warm_page(art.isle2[VEG_OFF_DIRT + i]);
        for (auto page : art.ui) warm_page(page);
        for (auto page : art.cuphead) warm_page(page);
        warm_page(art.hud);
    }

    void anticipate(const GameState &s) {
        const int phase = s.enemy.phase;
        if (plannedPhase != phase) { plannedPhase = phase; planPage = 0; }
        if (s.intro_state != INTRO_STATE_FIGHT || phase >= 2) return;
        if (s.enemy.anim_id != 5 && s.enemy.anim_id != 7 &&
            (s.enemy.max_hp <= 0 || s.enemy.hp > s.enemy.max_hp * .40f)) return;
        const bool onion = phase == 0 && s.difficulty != 0;
        const Sprite *next = onion ? (art.isle2 + VEG_OFF_ONION) : (art.isle2 + VEG_OFF_CARROT);
        const unsigned total = onion ? unsigned(ONION_NAT_PAGES) : unsigned(CARROT_NAT_PAGES);
        while (planPage < total) {
            const Sprite &page = next[planPage++];
            if (page.tex && page.tex->slot < 0 && queue_page(page, true)) return;
        }
    }
};
static VeggiesStage veggies_stage;
