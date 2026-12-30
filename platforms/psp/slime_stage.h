#pragma once
// Goopy Le Grande en PSP: hojas nativas 3/8 para jefe (slime_nat) y fondo (slime_bg_nat),
// con tablas .tab fuera del EBOOT. Los efectos de la lapida van en piezas (pack_slime_fx.py). Lo incluye gu_world.cpp.
#include "slime_native_sheets.h"

static const SpriteFrame *g_slime_nat_frames = nullptr;
static SplitBgTab g_slime_bg_tab;

const SpriteFrame *slime_native_frames() { return g_slime_nat_frames; }
int slime_bg_nat_count(int fidx) { return g_slime_bg_tab.count_of(fidx); }
const SpriteFrame *slime_bg_nat_parts(int fidx) { return g_slime_bg_tab.parts_of(fidx); }
const Sprite *slime_bg_nat_pages() { return art.isle2_bg; }

struct SlimeStage {
    // DOOMED: el slime grande agoniza 3,5 s antes de que caiga la lapida. En el ultimo tramo se prepara la caida, que
    // pasa por nueve hojas en 0,67 s.
    enum Moment { NOTHING, SMALL, BIG, DOOMED, FALL, TOMB, TOMB_LOW };
    static constexpr float DOOMED_FROM = 2.2f;
    static constexpr int FALL_LATER = 4; // Las ultimas de la caida se piden al soltar la lapida: aun faltan de 20 a 40 cuadros
    StageTable table;
    SheetList soon;
    int next = 0, moment = NOTHING;
    unsigned rest = 0;

    void close() {
        table.close();
        g_slime_bg_tab.close();
        g_slime_nat_frames = nullptr;
        moment = NOTHING;
        soon.count = next = 0;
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

    void clip(int id) {
        for (int i = 0; i < SLIME_ANIMS[id].count; ++i)
            soon.add(art.isle2[g_slime_nat_frames[SLIME_ANIMS[id].start + i].page]);
    }

    // Las hojas del slime chico y del grande ya no vuelven: que se desalojen ellas y no las poses de Cuphead o Mugman,
    // que salen solo de vez en cuando.
    void retire() {
        soon.count = 0;
        clip(BIG_DEATH_LOOP);
        clip(TOMB_FALL);
        for (int id = TOMB_LAND; id <= TOMB_DEATH; ++id)
            clip(id);
        for (int i = 0; i < SLIME_NAT_FX_FIRST; ++i) {
            bool kept = false;
            for (int k = 0; k < soon.count; ++k)
                kept |= soon.list[k] == art.isle2[i].tex;
            if (!kept)
                deprioritize_page(art.isle2[i]);
        }
        for (int i = SLIME_NAT_FX_DUST; i < SLIME_NAT_PAGES; ++i)
            deprioritize_page(art.isle2[i]);
        soon.count = 0;
    }

    static Moment moment_of(const GameState &s) {
        const SlimeState &sl = s.slime;
        if (sl.mode == SLIME_MODE_BIG)
            return sl.anim == BIG_DEATH_LOOP && sl.death_timer >= DOOMED_FROM ? DOOMED : BIG;
        if (sl.mode != SLIME_MODE_TOMB)
            return SMALL;
        if (!sl.tomb_landed || sl.land_puff_t > 0.f)
            return FALL;
        return s.enemy.hp < .06f * s.enemy.max_hp ? TOMB_LOW : TOMB;
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState &s, bool spare) {
        if (!g_slime_nat_frames)
            return;
        const Moment now = moment_of(s);
        if (now != moment) {
            if (moment == FALL) // La caida no se repite: que se desaloje antes que el resto.
                for (int i = 0; i < SLIME_NAT_FX_FALL; ++i)
                    deprioritize_page(art.isle2[SLIME_NAT_FX_FIRST + i]);
            moment = now;
            soon.count = next = 0;
            if (now == SMALL || now == BIG) // Polvo de cada aterrizaje
                for (int i = SLIME_NAT_FX_DUST; i < SLIME_NAT_PAGES; ++i)
                    soon.add(art.isle2[i]);
            if (now == DOOMED) {
                retire();
                clip(BIG_DEATH_LOOP);
                clip(TOMB_FALL);
                for (int i = 0; i < SLIME_NAT_FX_FALL - FALL_LATER; ++i)
                    soon.add(art.isle2[SLIME_NAT_FX_FIRST + i]);
                clip(TOMB_LAND);
            }
            if (now == FALL) {
                for (int i = 0; i < SLIME_NAT_FX_FALL; ++i)
                    soon.add(art.isle2[SLIME_NAT_FX_FIRST + i]);
                clip(TOMB_LAND);
            }
            if (now == TOMB_LOW)
                clip(TOMB_DEATH);
            if (now == FALL || now == TOMB) // Polvo de cada pasada y de cada golpe
                for (int i = SLIME_NAT_FX_FIRST + SLIME_NAT_FX_FALL; i < SLIME_NAT_FX_DUST; ++i)
                    soon.add(art.isle2[i]);
        }
        if (!spare || s.hp <= 0)
            return;
        for (; next < soon.count; ++next) {
            Sprite page{};
            page.tex = soon.list[next];
            if (gu_sheet_ready(page.tex) && queue_page(page, true)) {
                ++next;
                return;
            }
        }
        // Ya preparadas, que no las desaloje quien llegue despues mientras esperan su turno.
        extern void live_touch(Sprite);
        if (++rest % 8 == 0)
            for (int i = 0; i < soon.count; ++i) {
                Sprite page{};
                page.tex = soon.list[i];
                live_touch(page);
            }
    }
};
static SlimeStage slime_stage;
