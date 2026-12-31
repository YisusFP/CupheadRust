#pragma once
// Hilda Berg + Shmup Tutorial en PSP: hojas nativas 3/8 puras agrupadas por fase (BLIMP_ANIM_GROUP),
// tablas .tab y mapa Mugman fuera del EBOOT, y streaming + anticipacion completa con sheet_store.h.
// Solo lo incluye gu_world.cpp.
#include "blimp_native_sheets.h"
#include "blimp_extra_native_sheets.h"
#include "plane_bomb_native_sheets.h"

void mug_set_blimp_nat(const void *data, unsigned count);

static const SpriteFrame *g_blimp_f = nullptr;
static const SpriteFrame *g_blimp_extra_f = nullptr;
static const SpriteFrame *g_blimp_bomb_f = nullptr;
static SplitBgTab g_blimp_bg_tab;

static constexpr int BL_OFF_MAIN  = 0;
static constexpr int BL_OFF_EXTRA = BLIMP_NAT_PAGES;
static constexpr int BL_OFF_BOMB  = BL_OFF_EXTRA + BLIMP_EXTRA_NAT_PAGES;
static constexpr int BL_NAT_TOTAL = BL_OFF_BOMB + PLANE_BOMB_NAT_PAGES;

const SpriteFrame *blimp_nat_frames() { return g_blimp_f; }
const SpriteFrame *blimp_nat_extra_frames() { return g_blimp_extra_f; }
const SpriteFrame *blimp_nat_bomb_frames() { return g_blimp_bomb_f; }
const Sprite *blimp_nat_pages() { return art.isle2 + BL_OFF_MAIN; }
const Sprite *blimp_nat_extra_pages() { return art.isle2 + BL_OFF_EXTRA; }
const Sprite *blimp_nat_bomb_pages() { return art.isle2 + BL_OFF_BOMB; }
int blimp_bg_nat_count(int fidx) { return g_blimp_bg_tab.count_of(fidx - BLIMP_BG_NAT_BASE); }
const SpriteFrame *blimp_bg_nat_parts(int fidx) { return g_blimp_bg_tab.parts_of(fidx - BLIMP_BG_NAT_BASE); }
const Sprite *blimp_bg_nat_pages() { return art.isle2_bg; }

struct BlimpStage {
    struct List {
        SDL_Texture *list[BL_NAT_TOTAL + BLIMP_BG_NAT_PAGES];
        int count = 0;
        void add(SDL_Texture *t) {
            if (!t) return;
            for (int i = 0; i < count; ++i) if (list[i] == t) return;
            if (count < int(sizeof(list) / sizeof(*list))) list[count++] = t;
        }
        void main_anim(int a) {
            if (!g_blimp_f || a < 0 || a >= BLIMP_ANIM_COUNT) return;
            const auto &d = BLIMP_ANIMS[a];
            for (int k = 0; k < d.count; ++k) {
                const int idx = d.start + k;
                if (idx < BLIMP_BG_NAT_BASE) {
                    const int p = g_blimp_f[idx].page;
                    if (p < BLIMP_NAT_PAGES) add(art.isle2[BL_OFF_MAIN + p].tex);
                } else {
                    const int cnt = blimp_bg_nat_count(idx);
                    const SpriteFrame *ps = blimp_bg_nat_parts(idx);
                    for (int j = 0; j < cnt; ++j)
                        if (ps[j].page < BLIMP_BG_NAT_PAGES) add(art.isle2_bg[ps[j].page].tex);
                }
            }
        }
        void main_group(uint8_t grp, bool bg_only = false, bool fg_only = false) {
            for (int a = 0; a < BLIMP_ANIM_COUNT; ++a) {
                if (BLIMP_ANIM_GROUP[a] != grp) continue;
                const bool is_bg = (a >= BBG_SKY);
                if (bg_only && !is_bg) continue;
                if (fg_only && is_bg) continue;
                main_anim(a);
            }
        }
        void extra_range(int a0, int a1) {
            if (!g_blimp_extra_f) return;
            for (int a = a0; a <= a1 && a < BLIMP_EXTRA_ANIM_COUNT; ++a) {
                const auto &d = BLIMP_EXTRA_ANIMS[a];
                for (int k = 0; k < d.count; ++k) {
                    const int p = g_blimp_extra_f[d.start + k].page;
                    if (p < BLIMP_EXTRA_NAT_PAGES) add(art.isle2[BL_OFF_EXTRA + p].tex);
                }
            }
        }
        // Todo lo de una constelacion: 0 = Tauro, 1 = Sagitario, 2 = Geminis (BlimpView::constellation).
        void sign(int c) {
            main_group(c == 1 ? 4 : c == 2 ? 3 : 2, false, true);
            if (c == 1) extra_range(48, 77);
            else if (c == 2) extra_range(20, 47);
        }
    };

    StageTable tabs[4];
    int moment = -1, key = -1, next = 0;
    unsigned frame = 0;
    bool released = false;
    List soon;

    void close() {
        for (auto &t : tabs) t.close();
        g_blimp_bg_tab.close();
        g_blimp_f = g_blimp_extra_f = g_blimp_bomb_f = nullptr;
        mug_set_blimp_nat(nullptr, 0);
        moment = key = -1;
        next = 0;
        soon.count = 0;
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
        moment = key = -1;
        next = 0;
        soon.count = 0;
        released = false;
        g_blimp_f       = reinterpret_cast<const SpriteFrame *>(tabs[0].open("assets/blimp_nat.tab",       BLIMP_NAT_TAB_BYTES));
        g_blimp_extra_f = reinterpret_cast<const SpriteFrame *>(tabs[1].open("assets/blimp_extra_nat.tab", BLIMP_EXTRA_NAT_TAB_BYTES));
        const void *mug = tabs[2].open("assets/blimp_mug_nat.tab", BLIMP_MUG_NAT_BYTES);
        g_blimp_bomb_f  = with_bg ? reinterpret_cast<const SpriteFrame *>(tabs[3].open("assets/plane_bomb_nat.tab", PLANE_BOMB_NAT_TAB_BYTES)) : nullptr;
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
        if (with_bg && g_blimp_bomb_f) {
            art.isle2[BL_OFF_BOMB] = load_sprite(&renderer, "assets/plane_bomb_nat_atlas_0.gu");
            if (art.isle2[BL_OFF_BOMB].tex)
                art.isle2[BL_OFF_BOMB].tex->u_scale = art.isle2[BL_OFF_BOMB].tex->v_scale = PLANE_BOMB_NAT_SCALE;
        }
        return true;
    }

    void load() { open_tables_and_sheets(true); }

    void load_tutorial() {
        if (!open_tables_and_sheets(false)) return;
        List s;
        s.main_group(0, false, true);
        s.extra_range(0, 19);
        s.extra_range(89, BLIMP_EXTRA_ANIM_COUNT - 1);
        gu_want_sheets(s.list, s.count, false);
        gu_fetch_sheets(true);
        warm_pose(art.isle2 + BL_OFF_MAIN, g_blimp_f[BLIMP_ANIMS[BL_BASE_PL].start]);
    }

    // Grupos de BLIMP_ANIM_GROUP: 0=comun/avion/dia_bg, 1=Lady, 2=Taurus, 3=Gemini, 4=Sagittarius, 5=Moon/UFOs/noche_bg.
    void store(const BlimpView &v, bool simple, bool lost, bool results, bool wait) {
        if (!g_blimp_f) return;
        const bool near_moon = !simple && v.max_hp > 0 && v.hp <= .44f * v.max_hp;
        const int act = v.moon_started ? 3 : near_moon ? 2 : (v.constellation > 0 ? 1 : 0);
        // Con la constelacion en pantalla sus hojas van antes que las de Lady: si no caben todas, espera Lady.
        const int look = v.lady_anim < BLIMP_ANIM_COUNT ? BLIMP_ANIM_GROUP[v.lady_anim] : 0;
        const bool up = act < 3 && look >= 2 && look <= 4;
        const int now = ((act * 4 + (v.constellation & 3)) * 2 + (up ? 1 : 0)) * 4 + (lost ? 2 : 0) + (results ? 1 : 0);
        if (now == moment) return;
        moment = now;
        List s;
        // 1. Comun + avion + EX/Super (grupo 0 fg: ~10 hojas + extra comun + 1 hoja de mini-bombas/iman).
        s.main_group(0, false, true);
        s.extra_range(0, 19);
        s.extra_range(89, BLIMP_EXTRA_ANIM_COUNT - 1);
        if (g_blimp_bomb_f) s.add(art.isle2[BL_OFF_BOMB].tex);
        if (act >= 3) {
            // Fase Luna: fondo nocturno + Luna/UFOs/Estrellas + capa inferior Luna.
            s.main_group(5, true, false);
            s.main_group(5, false, true);
            s.extra_range(78, 88);
            s.main_group(0, true, false);
            if (lost) s.main_group(1, false, true);
        } else if (act == 2) {
            // Transicion a Luna: dia + Lady + la constelacion en curso, que se dibuja hasta que acaba su ataque (Tauro
            // tambien: antes no se pedia) y detras la noche y la Luna, que entran en cuanto cambia la constelacion.
            s.main_group(0, true, false);
            if (up) s.sign(v.constellation);
            s.main_group(1, false, true);
            if (!up) s.main_group(5, true, false);
            s.sign(v.constellation);
            s.main_group(5, true, false);
            s.main_group(5, false, true);
            s.extra_range(78, 88);
        } else {
            // Dia (Intro, Lady, Taurus, Gemini, Sagittarius).
            s.main_group(0, true, false);
            if (up) s.sign(v.constellation);
            s.main_group(1, false, true);
            const int c = act == 0 ? 0 : v.constellation;
            s.sign(c);
            s.sign(c == 1 ? 2 : c == 2 ? 1 : 2);
            s.sign(c == 0 ? 1 : 0);
            if (!simple) { s.main_group(5, true, false); s.main_group(5, false, true); s.extra_range(78, 88); }
        }
        gu_want_sheets(s.list, s.count, results);
        if (wait) gu_fetch_sheets(true);
    }

    static void warm(SDL_Texture *t) { Sprite s{}; s.tex = t; warm_page(s); }

    void opening() {
        if (!g_blimp_f) return;
        moment = key = -1;
        next = 0;
        soon.count = 0;
        released = false;
        BlimpView v{};
        store(v, false, false, false, true);
        List first;
        first.main_group(0, true, false);
        first.main_anim(BL_0_INTROSTART);
        first.main_anim(BL_18_INTROCONTINUE);
        first.main_anim(BL_BASE_PL);
        for (int i = 0; i < first.count && i < 12; ++i) warm(first.list[i]);
        if (g_blimp_bomb_f) warm_page(art.isle2[BL_OFF_BOMB]);
        warm_page(art.explo[0]);
        warm_page(art.hud);
        for (auto p : art.ui) warm_page(p);
    }

    void retry() {
        moment = key = -1;
        next = 0;
        soon.count = 0;
        released = false;
        if (g_blimp_bomb_f) warm_page(art.isle2[BL_OFF_BOMB]);
        warm_page(art.explo[0]);
        warm_page(art.hud);
        for (auto p : art.ui) warm_page(p);
    }

    void plan(const BlimpView &v, bool simple, bool charged) {
        if (charged) { soon.extra_range(12, 14); soon.extra_range(99, BLIMP_EXTRA_ANIM_COUNT - 1); }
        if (v.moon_started) {
            // Fase Luna: cuerpo, ataques, humo, capa inferior, OVNIs y estrellas.
            soon.main_anim(BL_BASE_BM + v.moon_anim);
            if (v.moon_anim <= 5) {
                for (int a = BM_0_MOONMORPHSTART; a <= BM_5_MOONIDLE; ++a) soon.main_anim(a);
            } else {
                for (int a = BM_5_MOONIDLE; a <= BM_L1_1_MOONSMOKE; ++a) soon.main_anim(a);
                soon.extra_range(78, 88);
                for (int a = BUA_1_WARNING; a <= BSC_0_ANIMLEVELFLYINGBLIMPSTARC; ++a) soon.main_anim(a);
            }
            return;
        }
        const bool near_moon = !simple && v.max_hp > 0 && v.hp <= .44f * v.max_hp;
        if (near_moon) {
            soon.main_group(5, true, false);
            for (int a = BM_0_MOONMORPHSTART; a <= BM_5_MOONIDLE; ++a) soon.main_anim(a);
            soon.extra_range(78, 88);
        }
        if (v.lady_anim == BL_14_TAURUSIDLE || v.lady_anim == BL_15_TAURUSATTACK) {
            soon.main_group(2, false, true);
            soon.main_anim(BL_17_IDLE);
        } else if (v.lady_anim == BL_16_GEMINI || v.lady_anim == BL_25_GEMINIATTACK || v.lady_anim == BL_26_GEMINICONTINUE) {
            soon.main_group(3, false, true);
            soon.extra_range(20, 47);
            soon.main_anim(BL_17_IDLE);
        } else if (v.lady_anim >= BL_21_SAGITTARIUSIDLE && v.lady_anim <= BL_24_SAGITTARIUSATTACKLOOP) {
            soon.main_group(4, false, true);
            soon.extra_range(48, 77);
            soon.main_anim(BL_17_IDLE);
        } else {
            // Lady (intro, dash, tornado, shoot, summon) + proxima constelacion.
            for (int a = BL_1_DASHSTART; a <= BL_12_SHOOTEND; ++a) soon.main_anim(a);
            soon.main_anim(BL_17_IDLE);
            soon.main_anim(BL_20_APPEAR);
            soon.main_anim(BT_0_TORNADOSTART);
            soon.main_anim(BT_1_TORNADOLOOP);
            if (v.constellation == 0) soon.main_group(2, false, true);
            else if (v.constellation == 1) { soon.main_group(4, false, true); soon.extra_range(48, 77); }
            else { soon.main_group(3, false, true); soon.extra_range(20, 47); }
        }
    }

    void anticipate(const GameState &state, bool spare) {
        BlimpView v{};
        if (!g_blimp_f || !blimp_view(&state, &v)) return;
        if (!released && state.intro_state == INTRO_STATE_FIGHT) {
            for (auto page : art.ui) deprioritize_page(page);
            released = true;
        }
        const bool simple = state.difficulty == 0;
        store(v, simple, state.hp <= 0, state.hp <= 0 || state.level_won, false);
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
        const bool charged = state.super_meter >= 40 || v.super_phase != 0;
        const bool near_moon = !simple && v.max_hp > 0 && v.hp <= .44f * v.max_hp;
        const int now = (v.moon_started ? (64 + v.moon_anim) : (v.lady_anim + v.constellation * 32)) * 4 + (near_moon ? 2 : 0) + (charged ? 1 : 0);
        if (now != key) {
            key = now;
            next = 0;
            soon.count = 0;
            plan(v, simple, charged);
        }
        for (; next < soon.count; ++next) {
            Sprite page{};
            page.tex = soon.list[next];
            if (gu_sheet_ready(page.tex) && queue_page(page, true)) { ++next; return; }
        }
    }
};
static BlimpStage blimp_stage;
