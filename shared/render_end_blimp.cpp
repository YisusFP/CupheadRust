// Tarjeta de derrota de Hilda Berg (LevelGameOverGUI): FlyingBlimpLevel.BossPortrait / BossQuote segun el
// estado de la pelea (_bossPortraitMain / Magical / Moon de scene_level_flying_blimp y las claves
// QuoteFlyingBlimp* de Resources/LocalizationAsset.asset, en ingles). Antes salia la papa de Veggies.
#include "render_end.h"
#include "blimp_extra_atlas.h"
#ifdef __PSP__
extern const SpriteFrame *blimp_nat_extra_frames();
extern const Sprite *blimp_nat_extra_pages();
#endif

namespace
{
struct BlimpQuote
{
    const char *l1;
    const char *l2;
};

const BlimpQuote QUOTES[3] = {
    {"\"Fitting, isn't it?", "I'm a blimp -- you're a wimp.\""},     // QuoteFlyingBlimpMain
    {"\"You won't get too far...", "it's been foretold in the stars.\""}, // QuoteFlyingBlimpMagical
    {"\"You lost too soon", "and I was only half moon!\""},          // QuoteFlyingBlimpMoon
};
const int MUGS[3] = {BX_MUG_MAIN, BX_MUG_MAGICAL, BX_MUG_MOON};
}

bool blimp_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy, float scale,
                      double angle, const char **q1, const char **q2)
{
    if (state.level_id != LEVEL_BLIMP)
        return false;
    BlimpView v;
    if (!blimp_view(&state, &v))
        return false;
    const int k = v.portrait < 3 ? v.portrait : 0;
    *q1 = QUOTES[k].l1;
    *q2 = QUOTES[k].l2;
    const SpriteAnimDef &d = BLIMP_EXTRA_ANIMS[MUGS[k]];
    if (d.count == 0)
        return true;
#ifdef __PSP__
    const SpriteFrame *ef = blimp_nat_extra_frames();
    const Sprite *ep = blimp_nat_extra_pages();
    if (!ef || !ep)
        return true;
    const SpriteFrame &f = ef[d.start];
    SDL_Texture *tex = ep[f.page].tex;
#else
    const SpriteFrame &f = BLIMP_EXTRA_FRAMES[d.start];
    SDL_Texture *tex = assets.blimp_extra[f.page].tex;
#endif
    if (!tex)
        return true;
    // El retrato gira alrededor de su pivote (centro del sprite de 300 x 300), como la imagen de Unity.
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = {cx + f.ox * scale, cy + f.oy * scale, f.w * scale, f.h * scale};
    const SDL_FPoint pivot = {-f.ox * scale, -f.oy * scale};
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, SDL_FLIP_NONE);
    return true;
}
