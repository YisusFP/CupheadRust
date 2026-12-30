#pragma once
// Ribby & Croaks en PSP: hojas nativas 3/8 puras agrupadas por fase (Intro/Idle, Fase 1, Fase 2 y Tragamonedas),
// tablas .tab fuera del EBOOT y streaming + anticipacion completa con sheet_store.h. Lo incluye gu_world.cpp.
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
    struct List {
        SDL_Texture *list[FR_NAT_TOTAL + FROGS_BG_NAT_PAGES + 2];
        int count = 0;
        void add(SDL_Texture *t) {
            if (!t) return;
            for (int i = 0; i < count; ++i) if (list[i] == t) return;
            if (count < int(sizeof(list) / sizeof(*list))) list[count++] = t;
        }
        void bg() { for (int i = 0; i < FROGS_BG_NAT_PAGES; ++i) add(art.isle2_bg[i].tex); }
        void main_anim(int a) {
            if (!g_frogs_f || a < 0 || a >= FROGS_ANIM_COUNT) return;
            const auto &d = FROGS_ANIMS[a];
            for (int k = 0; k < d.count; ++k) {
                const int p = g_frogs_f[d.start + k].page;
                if (p < FROGS_NAT_PAGES) add(art.isle2[FR_OFF_MAIN + p].tex);
            }
        }
        void main_range(int a0, int a1) { for (int a = a0; a <= a1; ++a) main_anim(a); }
        void morph_anim(int a) {
            if (!g_frogs_morph_f || a < 0 || a >= FROGS_MORPH_ANIM_COUNT) return;
            const auto &d = FROGS_MORPH_ANIMS[a];
            for (int k = 0; k < d.count; ++k) {
                const int p = g_frogs_morph_f[d.start + k].page;
                if (p < FROGS_MORPH_NAT_PAGES) add(art.isle2[FR_OFF_MORPH + p].tex);
            }
        }
        void morph_range(int a0, int a1) { for (int a = a0; a <= a1; ++a) morph_anim(a); }
        void idle_intro() { main_range(FS_INTRO_INIT, FS_IDLE); main_range(FT_INTRO_START, FT_IDLE); main_anim(FS_DEATH); main_anim(FT_DEATH); }
        void fireflies() { main_range(FIREFLY_IDLE, FIREFLY_DEATH); }
        void fists() { main_range(FS_RAGE_START, FS_RAGE_ATTACK_END); main_range(FX_FIREBALL, FX_SPARK_C); }
        void phase1() { fists(); main_range(FT_SPIT_START_BUILDUP, FT_SPIT_DELAY_END); fireflies(); }
        void phase2() { main_range(FS_CLAP_START, FS_ROLLING_END); main_range(FX_CLAP_EFFECT, FX_CLAP_BULLET); main_range(FT_FAN_START, FT_FAN_END); main_range(FT_WIND_START, FT_WIND_END); main_range(FT_MORPH_START, FT_MORPH_END); }
        void morph_body() { add(art.frogs_slot.tex); add(art.frogs_slot_flash.tex); morph_range(FM_OPEN, SLOT_COIN); morph_range(FM_ATTACK_TOP, FM_DUST_BACK); }
        void morph_all() { morph_body(); morph_range(SLOT_BISON_IDLE, SLOT_BISON_TOP); }
    };

    StageTable tabs[2];
    int moment = -1, key = -1, next = 0;
    unsigned frame = 0;
    bool released = false;
    List soon;

    void close() {
        for (auto &t : tabs) t.close();
        g_frogs_bg_tab.close();
        g_frogs_f = g_frogs_morph_f = nullptr;
        moment = key = -1;
        next = 0;
        soon.count = 0;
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
        moment = key = -1;
        next = 0;
        soon.count = 0;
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

    // 3 actos: 0=Fase 1 (boxeo+luciernagas), 1=Fase 2 (rodar+ventilador+aplauso+morph), 2=Fase 3 (tragamonedas).
    // `left`: lo que queda de la fase 1 en pantalla durante la 2 (bit 0 luciernagas, bit 1 punos); sus hojas van antes
    // que la maquina.
    void store(int act, int left, bool results, bool wait) {
        const int now = act * 8 + left * 2 + (results ? 1 : 0);
        if (now == moment) return;
        moment = now;
        List s;
        s.bg();
        if (act == 0) {
            s.idle_intro();
            s.phase1();
            s.phase2();
            s.morph_all();
        } else if (act == 1) {
            s.idle_intro();
            s.phase2();
            if (left & 1) s.fireflies();
            if (left & 2) s.fists();
            s.morph_all();
            s.phase1();
        } else {
            s.morph_all();
            s.idle_intro();
            s.phase2();
        }
        gu_want_sheets(s.list, s.count, results);
        if (wait) gu_fetch_sheets(true);
    }

    void opening() {
        if (!g_frogs_f) return;
        moment = key = -1;
        next = 0;
        soon.count = 0;
        released = false;
        store(0, 0, false, true);
        warm_scene("weapons", 3);
        for (int i = 0; i < FROGS_BG_NAT_PAGES; ++i) warm_page(art.isle2_bg[i]);
        for (int page : {1, 2}) warm_page(art.cuphead[page]);
        warm_pose(art.isle2 + FR_OFF_MAIN, g_frogs_f[FROGS_ANIMS[FS_INTRO_START].start]);
        warm_pose(art.isle2 + FR_OFF_MAIN, g_frogs_f[FROGS_ANIMS[FT_INTRO_FULL].start]);
        warm_pose(art.isle2 + FR_OFF_MAIN, g_frogs_f[FROGS_ANIMS[FS_INTRO_INIT].start]);
        warm_pose(art.isle2 + FR_OFF_MAIN, g_frogs_f[FROGS_ANIMS[FT_INTRO_START].start]);
    }

    void retry() {
        moment = key = -1;
        next = 0;
        soon.count = 0;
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

    void plan(const FrogsView &v, bool simple, bool near_morph) {
        if (v.morph_active || v.state == 2) {
            soon.morph_body();
            // Demonio activo primero (0=bison, 1=tiger, 2=snake), luego el resto de rodillos.
            if (v.morph_demon == 1) { soon.morph_anim(SLOT_TIGER_IDLE); soon.morph_range(SLOT_TIGER_BULLET, SLOT_TIGER_TOP); }
            else if (v.morph_demon == 2) { soon.morph_anim(SLOT_SNAKE_IDLE); }
            else { soon.morph_range(SLOT_BISON_IDLE, SLOT_BISON_LARGE_LOOP); soon.morph_anim(SLOT_BISON_TOP); }
            soon.morph_range(SLOT_BISON_IDLE, SLOT_BISON_TOP);
            return;
        }
        if (v.state == 0) {
            soon.idle_intro();
            soon.phase1();
            soon.main_range(FS_ROLL_START, FS_ROLLING_END);
            soon.main_range(FT_FAN_START, FT_FAN_END);
            return;
        }
        // Fase 2 (Roll / Fan / Clap) y aproximacion a Morph.
        soon.phase2();
        if (!simple && near_morph) soon.morph_body();
    }

    void anticipate(const GameState &state, bool spare) {
        FrogsView v{};
        if (!g_frogs_f || !frogs_view(&state, &v)) return;
        if (!released && state.intro_state == INTRO_STATE_FIGHT) {
            for (auto page : art.ui) deprioritize_page(page);
            released = true;
        }
        const bool simple = state.difficulty == 0;
        const bool near_morph = !simple && state.enemy.max_hp > 0 && state.enemy.hp <= state.enemy.max_hp * .48f;
        // Con poca vida siguen los punos y las luciernagas hasta el ultimo ataque: sus hojas no se sueltan antes del cambio
        // de fase (si no, cada puno se leia de la tarjeta). La fase 2 ya va detras de ellas en el acto 0.
        // El estado 2 empieza con el ventilador todavia soplando: hasta que sale la maquina manda la lista de la fase 2.
        const int act = v.morph_active ? 2 : v.state ? 1 : 0;
        int left = 0;
        if (act == 1) {
            for (const auto &f : v.fireflies) if (f.alive) left |= 1;
            for (const auto &f : v.fireballs) if (f.alive) left |= 2;
            for (const auto &f : v.fx) if (f.alive && f.kind < 3) left |= 2;
            if (v.short_anim >= FS_RAGE_START && v.short_anim <= FS_RAGE_ATTACK_END) left |= 2;
        }
        store(act, left, state.hp <= 0 || v.morph_dead || v.frogs_dead || state.level_won, false);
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
        const int now = act * 64 + (v.morph_active ? (v.morph_anim * 4 + (v.morph_demon & 3)) : (v.short_anim * 2 + (near_morph ? 1 : 0)));
        if (now != key) {
            key = now;
            next = 0;
            soon.count = 0;
            plan(v, simple, near_morph);
        }
        for (; next < soon.count; ++next) {
            Sprite page{};
            page.tex = soon.list[next];
            if (gu_sheet_ready(page.tex) && queue_page(page, true)) { ++next; return; }
        }
    }
};
static FrogsStage frogs_stage;
