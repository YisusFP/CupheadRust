#pragma once
#include "devil_props_tiles.inc"
#include "devil_bg_tiles.inc"
#include "devil_far_tiles.inc"
#include "devil_hd_tiles.inc"
#include "devil_dragon_tiles.inc"
bool hd_banked(const char* path);

static_assert(sizeof(devilProps1) / sizeof(*devilProps1) == sizeof(DEVIL_P1_FRAMES) / sizeof(*DEVIL_P1_FRAMES));
static_assert(sizeof(devilProps3) / sizeof(*devilProps3) == sizeof(DEVIL_P3_FRAMES) / sizeof(*DEVIL_P3_FRAMES));
static_assert(sizeof(devilHd1) / sizeof(*devilHd1) == sizeof(DEVIL_P1_FRAMES) / sizeof(*DEVIL_P1_FRAMES));
static_assert(sizeof(devilHd3) / sizeof(*devilHd3) == sizeof(DEVIL_P3_FRAMES) / sizeof(*DEVIL_P3_FRAMES));
static_assert(sizeof(devilBg1Hq) / sizeof(*devilBg1Hq) == DEVIL_BG_SPR_COUNT);
static_assert(sizeof(devilBg2Hq) / sizeof(*devilBg2Hq) == DEVIL_BG2_SPR_COUNT);
static_assert(sizeof(devilBg1Far) == sizeof(devilBg1Hq) && sizeof(devilBg2Far) == sizeof(devilBg2Hq));
extern bool far_scenery;

struct DevilExtraDetail {
    Sprite propPages[devilPropsPages]{};
    // Hojas HD y, detras, las de pack_devil_dragon.py: ataque del dragon y cambios de fase de la cabeza.
    static constexpr int sharpFirst = devilHdPages, transFirst = sharpFirst + devilDragonPages, hdTotal = transFirst + devilTransPages;
    Sprite hdPages[hdTotal]{};
    // Fondos completos y, detras, sus hojas ligeras (pack_far.py): 2 del trono y 2 del infierno.
    static constexpr int farFirst = devilBgHqPages, bgTotal = devilBgHqPages + devilFarPages;
    Sprite bgPages[bgTotal]{};
    bool propWanted[devilPropsPages]{};
    bool hdWanted[hdTotal]{};
    bool bgWanted[bgTotal]{};
    int hdCursor = 0, propCursor = 0, bgCursor = 0, rr = 0;
    bool propsActive = false;
    bool hdActive = false;
    bool dragonActive = false, transActive = false;
    bool bgActive = false;
    bool farActive = false;
    bool lastUnderground = false, lastHoleOpen = false;
    unsigned propHits = 0, propMiss = 0, hdHits = 0, hdMiss = 0, bgHits = 0, bgMiss = 0;

    void clearWanted() {
        for (auto &f : propWanted) f = false;
        for (auto &f : hdWanted) f = false;
        for (auto &f : bgWanted) f = false;
        hdCursor = propCursor = bgCursor = rr = 0;
        lastUnderground = lastHoleOpen = false;
    }

    static void initBank(Sprite *out, SDL_Texture *tex, int n, const char *fmt, bool &active) {
        active = false;
        for (int i = 0; i < n; ++i) {
            auto &t = tex[i];
            t = {};
            snprintf(t.path, sizeof(t.path), fmt, i);
            if ((i == 0 || i == n - 1) && !hd_banked(t.path)) {
                SceIoStat st{};
                if (sceIoGetstat(t.path, &st) < 0 || st.st_size != 263184) return;
            }
            t.w = t.h = t.tw = t.th = 512;
            t.slot = -1;
            t.u_scale = t.v_scale = 1.f;
            t.crop = {0, 0, 512, 512};
            t.color = {255, 255, 255, 255};
            t.mode = SDL_BLENDMODE_BLEND;
            out[i] = {&t, 512, 512};
        }
        active = true;
    }

    void open() {
        *this = DevilExtraDetail{};
        static SDL_Texture pTex[devilPropsPages];
        static SDL_Texture hTex[devilHdPages], dTex[devilDragonPages], rTex[devilTransPages];
        static SDL_Texture bTex[devilBgHqPages], fTex[devilFarPages];
        initBank(propPages, pTex, devilPropsPages, "assets/devil_props_v1_%d.gu", propsActive);
        initBank(hdPages, hTex, devilHdPages, "assets/devil_hd_v1_%d.gu", hdActive);
        initBank(hdPages + sharpFirst, dTex, devilDragonPages, "assets/dragon_v1_%d.gu", dragonActive);
        initBank(hdPages + transFirst, rTex, devilTransPages, "assets/trans_v1_%d.gu", transActive);
        initBank(bgPages, bTex, devilBgHqPages, "assets/devil_bghq_v1_%d.gu", bgActive);
        initBank(bgPages + farFirst, fTex, devilFarPages, "assets/devil_far_v1_%d.gu", farActive);
    }

    bool far() const { return farActive && bgActive && far_scenery; }

    void warmThroneBg() {
        if (!bgActive) return;
        if (far()) {
            for (int i = 0; i < 2; ++i) warm_page(bgPages[farFirst + i]);
            return;
        }
        for (int i = 0; i < 3 && i < devilBgHqPages; ++i) warm_page(bgPages[i]);
    }

    void predictProp(bool p1, int id, DevilStream &stream) {
        if (!propsActive || unsigned(id) >= unsigned(p1 ? int(DEVIL_P1_ANIM_COUNT) : int(DEVIL_P3_ANIM_COUNT))) return;
        const auto &anim = p1 ? DEVIL_P1_ANIMS[id] : DEVIL_P3_ANIMS[id];
        const auto tiles = (p1 ? devilProps1 : devilProps3) + anim.start;
        for (int i = 0; i < anim.count; ++i) {
            if (tiles[i].page) {
                stream.add(propPages[tiles[i].page - 1]);
                if (i == 0 && anim.count > 4) continue; // queue first distinct page(s)
                break;
            }
        }
    }

    void requestBg(bool underground, bool holeOpen) {
        if (!bgActive) return;
        if (!underground) {
            if (!lastUnderground) {
                for (int i = far() ? farFirst : 0, end = i + (far() ? 2 : 3); i < end; ++i)
                    if (bgPages[i].tex->slot < 0) bgWanted[i] = true;
            }
            if (holeOpen && !lastHoleOpen) {
                for (int i = 3; i < 5 && i < devilBgHqPages; ++i)
                    if (bgPages[i].tex->slot < 0) bgWanted[i] = true;
            }
        } else if (!lastUnderground) {
            // Hell BG layers (pages 6..15, 0-based 5..14)
            for (int i = far() ? farFirst + 2 : 5, end = far() ? bgTotal : devilBgHqPages; i < end; ++i)
                if (bgPages[i].tex->slot < 0) bgWanted[i] = true;
        }
        lastUnderground = underground;
        lastHoleOpen = holeOpen;
    }

    // Tabla propia de un clip, con paginas contadas desde sharpFirst.
    const AttackTile *sharpTiles(bool p1, int id) const {
        if (p1) return id == DEVIL_P1_DRAGON_ATK && dragonActive ? devilDragon : nullptr;
        if (!transActive) return nullptr;
        if (id == DEVIL_P3_HEAD_TRANS_A) return devilTrans;
        return id == DEVIL_P3_HEAD_TRANS_B ? devilTrans + DEVIL_P3_ANIMS[DEVIL_P3_HEAD_TRANS_A].count : nullptr;
    }

    void predictHd(bool p1, int id, DevilStream &stream) {
        if (!hdActive || unsigned(id) >= unsigned(p1 ? int(DEVIL_P1_ANIM_COUNT) : int(DEVIL_P3_ANIM_COUNT))) return;
        const auto &anim = p1 ? DEVIL_P1_ANIMS[id] : DEVIL_P3_ANIMS[id];
        const auto *sharp = sharpTiles(p1, id);
        const auto *tiles = sharp ? sharp : (p1 ? devilHd1 : devilHd3) + anim.start;
        int added = 0;
        unsigned short prev = 0;
        for (int i = 0; i < anim.count && added < 2; ++i) {
            if (tiles[i].page && tiles[i].page != prev) {
                stream.add(hdPages[tiles[i].page - 1 + (sharp ? sharpFirst : 0)]);
                prev = tiles[i].page;
                ++added;
            }
        }
    }

    static bool pumpOne(Sprite *pages, bool *wanted, int n, int &cursor) {
        for (int step = 0; step < n; ++step) {
            int i = (cursor + step) % n;
            if (wanted[i]) {
                wanted[i] = false;
                cursor = (i + 1) % n;
                if (pages[i].tex->slot < 0 && queue_page(pages[i], true)) return true;
            }
        }
        return false;
    }

    bool pump(bool allowBg = true) {
        for (int turn = 0; turn < 3; ++turn) {
            const int pick = (rr + turn) % 3;
            bool ok = false;
            if (pick == 0) ok = pumpOne(propPages, propWanted, devilPropsPages, propCursor);
            else if (pick == 1) ok = pumpOne(hdPages, hdWanted, hdTotal, hdCursor);
            else if (allowBg) ok = pumpOne(bgPages, bgWanted, bgTotal, bgCursor);
            if (ok) {
                rr = (pick + 1) % 3;
                return true;
            }
        }
        return false;
    }

    const Sprite *hd(bool p1, int id, int local, DevilSpriteFrame &f) {
        if (!hdActive) return nullptr;
        const auto &anim = p1 ? DEVIL_P1_ANIMS[id] : DEVIL_P3_ANIMS[id];
        if (unsigned(local) >= unsigned(anim.count)) return nullptr;
        const auto *sharp = sharpTiles(p1, id);
        const int first = sharp ? sharpFirst : 0;
        const auto *tiles = sharp ? sharp : (p1 ? devilHd1 : devilHd3) + anim.start;
        const auto &t = tiles[local];
        int queued = 0;
        unsigned short prev = t.page;
        for (int j = local + 1; j < anim.count && j <= local + 14 && queued < (sharp ? 4 : 2); ++j) {
            if (tiles[j].page && tiles[j].page != prev) {
                hdWanted[tiles[j].page - 1 + first] = true;
                prev = tiles[j].page;
                ++queued;
            }
        }
        if (!t.page) return nullptr;
        const Sprite &s = hdPages[t.page - 1 + first];
        if (s.tex->slot < 0) {
            hdWanted[t.page - 1 + first] = true;
            ++hdMiss;
            poses.late = true;
            return nullptr;
        }
        ++hdHits;
        f.page = 0;
        f.x = t.x; f.y = t.y; f.w = t.w; f.h = t.h;
        return &s;
    }

    const Sprite *prop(bool p1, int id, int local, DevilSpriteFrame &f) {
        if (!propsActive) return nullptr;
        const auto &anim = p1 ? DEVIL_P1_ANIMS[id] : DEVIL_P3_ANIMS[id];
        if (unsigned(local) >= unsigned(anim.count)) return nullptr;
        const auto tiles = (p1 ? devilProps1 : devilProps3) + anim.start;
        const auto &t = tiles[local];
        int queued = 0;
        unsigned short prev = t.page;
        for (int j = local + 1; j < anim.count && j <= local + 14 && queued < 2; ++j) {
            if (tiles[j].page && tiles[j].page != prev) {
                propWanted[tiles[j].page - 1] = true;
                prev = tiles[j].page;
                ++queued;
            }
        }
        if (!t.page) return nullptr;
        const Sprite &s = propPages[t.page - 1];
        if (s.tex->slot < 0) {
            propWanted[t.page - 1] = true;
            ++propMiss;
            poses.late = true;
            return nullptr;
        }
        ++propHits;
        f.page = 0;
        f.x = t.x; f.y = t.y; f.w = t.w; f.h = t.h;
        return &s;
    }

    SDL_Texture *bg(bool bg2, int id, SDL_Rect &src) {
        if (!bgActive) return nullptr;
        const int maxN = bg2 ? int(DEVIL_BG2_SPR_COUNT) : int(DEVIL_BG_SPR_COUNT);
        if (unsigned(id) >= unsigned(maxN)) return nullptr;
        const auto &light = (bg2 ? devilBg2Far : devilBg1Far)[id];
        const bool useLight = far() && light.page;
        if (bg2 && far() && !useLight) return nullptr; // La cueva pasa en dos segundos: hojas normales, ya en RAM.
        const auto &t = useLight ? light : (bg2 ? devilBg2Hq : devilBg1Hq)[id];
        if (!t.page) return nullptr;
        const int page = t.page - 1 + (useLight ? farFirst : 0);
        const Sprite &s = bgPages[page];
        if (s.tex->slot < 0) {
            bgWanted[page] = true;
            ++bgMiss;
            return nullptr;
        }
        ++bgHits;
        src = {t.x, t.y, t.w, t.h};
        return s.tex;
    }
};
