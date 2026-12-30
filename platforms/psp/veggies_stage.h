#pragma once
// The Root Pack en PSP: hojas nativas 3/8 para jefes y fondo (veggies_bg_nat), tablas .tab fuera del EBOOT
// y SheetStore (5.12 MB -> 100% en RAM con 8 franjas). Lo incluye gu_world.cpp.
#include "potato_native_sheets.h"
#include "onion_native_sheets.h"
#include "carrot_native_sheets.h"
#include "radish_native_sheets.h"
#include "dirt_native_sheets.h"

static const SpriteFrame *g_veg_potato_f = nullptr;
static const SpriteFrame *g_veg_onion_f = nullptr;
static const SpriteFrame *g_veg_carrot_f = nullptr;
static const SpriteFrame *g_veg_radish_f = nullptr;
static const SpriteFrame *g_veg_dirt_f = nullptr;
static const uint16_t *g_veg_bg_starts = nullptr;
static const uint16_t *g_veg_bg_counts = nullptr;
static const VeggiesBgPart *g_veg_bg_parts = nullptr;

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
    StageTable tabs[6];
    SheetList soon;
    int planned = -1, next = 0;
    unsigned frame = 0;
    bool resWanted = false;

    void reset_plan() { planned = -1; soon.count = next = 0; }

    void clips(const SpriteFrame *frames, const SpriteAnimDef *anims, int off, std::initializer_list<int> ids) {
        for (int id : ids)
            for (int k = 0; k < anims[id].count; ++k) soon.add(art.isle2[off + frames[anims[id].start + k].page]);
    }
    // Lo que se ve al salir la siguiente verdura, en ese orden: sus hojas ya no caben todas a la vez con las de la que se va.
    void arrival(bool onion) {
        for (int i = 0; i < DIRT_NAT_PAGES; ++i) soon.add(art.isle2[VEG_OFF_DIRT + i]);
        if (onion) clips(g_veg_onion_f, ONION_ANIMS, VEG_OFF_ONION, {ONION_INTRO, ONION_ARMS_INTRO, ONION_IDLE, ONION_ARMS_IDLE});
        else clips(g_veg_carrot_f, CARROT_ANIMS, VEG_OFF_CARROT,
                   {CARROT_DIRT_SHAKE, CARROT_DIRT_BACK, CARROT_DIRT_FRONT, CARROT_INTRO, CARROT_IDLE});
    }
    // Y ya en pelea, sus ataques.
    void fight(bool onion) {
        if (onion) clips(g_veg_onion_f, ONION_ANIMS, VEG_OFF_ONION,
                         {ONION_SAD_START, ONION_STREAM_IN, ONION_CRY, ONION_STREAM, ONION_TEAR, ONION_PINK, ONION_TEAR_DIE});
        else clips(g_veg_carrot_f, CARROT_ANIMS, VEG_OFF_CARROT,
                   {CARROT_ATTACK_START, CARROT_SPARK, CARROT_RING, CARROT_BOMB, CARROT_SHOOT, CARROT_ATTACK_END, CARROT_BG});
    }

    void close() {
        for (auto &t : tabs) t.close();
        g_veg_potato_f = g_veg_onion_f = g_veg_carrot_f = g_veg_radish_f = g_veg_dirt_f = nullptr;
        g_veg_bg_starts = g_veg_bg_counts = nullptr;
        g_veg_bg_parts = nullptr;
        resWanted = false;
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

    void want_all(bool results, bool wait) {
        SDL_Texture *list[VEGGIES_BG_NAT_PAGES];
        int n = 0;
        for (int i = 0; i < VEGGIES_BG_NAT_PAGES; ++i)
            if (art.isle2_bg[i].tex) list[n++] = art.isle2_bg[i].tex;
        gu_want_sheets(list, n, results);
        if (wait) gu_fetch_sheets(true);
    }

    void load() {
        reset_plan();
        resWanted = false;
        g_veg_potato_f = reinterpret_cast<const SpriteFrame *>(tabs[0].open("assets/potato_nat.tab", POTATO_NAT_TAB_BYTES));
        g_veg_onion_f  = reinterpret_cast<const SpriteFrame *>(tabs[1].open("assets/onion_nat.tab",  ONION_NAT_TAB_BYTES));
        g_veg_carrot_f = reinterpret_cast<const SpriteFrame *>(tabs[2].open("assets/carrot_nat.tab", CARROT_NAT_TAB_BYTES));
        g_veg_radish_f = reinterpret_cast<const SpriteFrame *>(tabs[3].open("assets/radish_nat.tab", RADISH_NAT_TAB_BYTES));
        g_veg_dirt_f   = reinterpret_cast<const SpriteFrame *>(tabs[4].open("assets/dirt_nat.tab",   DIRT_NAT_TAB_BYTES));
        const auto *bg = tabs[5].open("assets/veggies_bg_nat.tab", VEGGIES_BG_NAT_TAB_BYTES);
        if (!g_veg_potato_f || !g_veg_onion_f || !g_veg_carrot_f || !g_veg_radish_f || !g_veg_dirt_f || !bg) {
            close();
            ++cache_errors;
            return;
        }
        g_veg_bg_starts = reinterpret_cast<const uint16_t *>(bg);
        g_veg_bg_counts = g_veg_bg_starts + BG_SPR_COUNT;
        g_veg_bg_parts  = reinterpret_cast<const VeggiesBgPart *>(bg + BG_SPR_COUNT * 4);
        open_stage_bank("assets/veggies.lz4");
        load_bg_nat_pages("veggies_bg_nat", VEGGIES_BG_NAT_PAGES);
        static_assert(VEG_NAT_TOTAL <= int(sizeof(art.isle2) / sizeof(*art.isle2)));
        load_slice(art.isle2 + VEG_OFF_POTATO, "potato_nat", POTATO_NAT_PAGES);
        load_slice(art.isle2 + VEG_OFF_DIRT,   "dirt_nat",   DIRT_NAT_PAGES);
        load_slice(art.isle2 + VEG_OFF_ONION,  "onion_nat",  ONION_NAT_PAGES);
        load_slice(art.isle2 + VEG_OFF_CARROT, "carrot_nat", CARROT_NAT_PAGES);
        load_slice(art.isle2 + VEG_OFF_RADISH, "radish_nat", RADISH_NAT_PAGES);
        warm_scene("weapons", 4);
    }

    void opening() {
        if (!g_veg_potato_f) return;
        resWanted = false;
        want_all(false, true);
        for (int i = 0; i < VEGGIES_BG_NAT_PAGES; ++i) warm_page(art.isle2_bg[i]);
        for (int i = 0; i < POTATO_NAT_PAGES && i < 6; ++i) warm_page(art.isle2[VEG_OFF_POTATO + i]);
        for (int i = 0; i < DIRT_NAT_PAGES && i < 2; ++i) warm_page(art.isle2[VEG_OFF_DIRT + i]);
        warm_pose(art.isle2 + VEG_OFF_POTATO, g_veg_potato_f[POTATO_ANIMS[POTATO_INTRO].start]);
    }

    void retry() {
        reset_plan();
        resWanted = false;
        for (int i = 0; i < CARROT_NAT_PAGES; ++i) deprioritize_page(art.isle2[VEG_OFF_CARROT + i]);
        for (int i = 0; i < ONION_NAT_PAGES;  ++i) deprioritize_page(art.isle2[VEG_OFF_ONION + i]);
        for (int i = 0; i < VEGGIES_BG_NAT_PAGES; ++i) warm_page(art.isle2_bg[i]);
        for (int i = 0; i < POTATO_NAT_PAGES && i < 6; ++i) warm_page(art.isle2[VEG_OFF_POTATO + i]);
        for (int i = 0; i < DIRT_NAT_PAGES; ++i) warm_page(art.isle2[VEG_OFF_DIRT + i]);
        for (auto page : art.ui) warm_page(page);
        for (auto page : art.cuphead) warm_page(page);
        warm_page(art.hud);
    }

    void anticipate(const GameState &s, bool spare) {
        if (!g_veg_potato_f) return;
        if (!resWanted && (s.hp <= 0 || s.level_won)) {
            resWanted = true;
            want_all(true, false);
        }
        gu_fetch_sheets(false);
        // La espera hasta que sale la siguiente dura segundos: sin renovarlas, las de la Papa las echarian.
        extern void live_touch(Sprite);
        if (++frame % 8 == 0 && (planned & 1)) {
            for (int i = soon.count; i--;) {
                Sprite page{};
                page.tex = soon.list[i];
                live_touch(page);
            }
        }
        if (!spare || s.hp <= 0 || s.level_won) return;
        if (s.intro_state != INTRO_STATE_FIGHT) return;
        const int phase = s.enemy.phase;
        const bool leaving = phase < 2 && (s.enemy.anim_id == 5 || s.enemy.anim_id == 7 ||
                                           (s.enemy.max_hp > 0 && s.enemy.hp <= s.enemy.max_hp * .40f));
        const int key = phase * 2 + (leaving ? 1 : 0);
        if (planned != key) {
            planned = key;
            next = soon.count = 0;
            const bool onion = s.difficulty != 0 && phase == (leaving ? 0 : 1);
            if (leaving) arrival(onion);
            else if (phase) fight(onion);
        }
        while (next < soon.count) {
            Sprite page{};
            page.tex = soon.list[next++];
            if (page.tex->slot < 0 && queue_page(page, true)) return;
        }
    }
};
static VeggiesStage veggies_stage;
