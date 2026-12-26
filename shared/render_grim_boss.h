#pragma once
#include "render_isle2.h"
#include "grim_art.h"

// Grim en sus tres formas, con cada SpriteRenderer de scene_level_dragon.unity en su orden. El core dice que clip corre
// en cada Animator (GrimView); aqui solo se busca en el atlas.
namespace matchstick
{
using namespace grim_art;
using isle2::Art;
namespace bg = grim_bg;
constexpr float FRAME = 1.f / 24;

static_assert(int(HeadsBurn) == GRIM_HEADS_BURN, "el atlas empieza con los clips de GrimClip");
static_assert(int(TorchOut) - int(WarnOneIn) == 8, "un clip por cada TorchStep");
static_assert(int(TopShotDown) - int(LowShotUp) + 1 == GRIM_TOP_SHOT_DOWN, "un clip por cada GrimShot");
static_assert(int(JumpLoop) - int(Leader) == 8, "un clip por cada estado de los fuegos");

// Luz de la escena: el relampago oscurece a los actores un cuadro (phase3ColorTransition).
struct Light { float boss = 1, player = 1; Uint8 cloud[3] = {255, 255, 255}; };

// Las hojas de un cuadro: una, o las de sus trozos si el atlas viene cortado.
template<typename F> void each_sheet(const Art &a, const SpriteFrame &f, F use)
{
    if (!a.first)
    {
        if (SDL_Texture *tex = a.pages[f.page].tex) use(tex);
        return;
    }
    for (const SpritePart *p = a.parts + a.first[&f - a.frames];; ++p)
    {
        SDL_Texture *tex = a.pages[p->page].tex;
        if (p->w && tex) use(tex);
        if (!p->more) return;
    }
}

// Mientras vive, un clip se dibuja con otro color o transparencia.
class Tone
{
public:
    Tone(const Art &a, int id, float t, Uint8 red, Uint8 green, Uint8 blue, float alpha = 1)
        : art_(a), frame_(a.frame(id, t, false))
    {
        const Uint8 opacity = Uint8(255.f * std::max(0.f, std::min(1.f, alpha)));
        if (red == 255 && green == 255 && blue == 255 && opacity == 255) return;
        paint(red, green, blue, opacity);
        painted_ = true;
    }
    Tone(const Art &a, int id, float t, float level, float alpha = 1)
        : Tone(a, id, t, Uint8(255 * level), Uint8(255 * level), Uint8(255 * level), alpha) {}
    ~Tone()
    {
        if (painted_) paint(255, 255, 255, 255);
    }
    Tone(const Tone &) = delete;
    Tone &operator=(const Tone &) = delete;

private:
    void paint(Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha) const
    {
        each_sheet(art_, frame_, [=](SDL_Texture *tex)
        {
            SDL_SetTextureColorMod(tex, red, green, blue);
            SDL_SetTextureAlphaMod(tex, alpha);
        });
    }
    const Art &art_;
    const SpriteFrame &frame_;
    bool painted_ = false;
};

struct Boss
{
    const Art &a;       // grim_atlas
    const Art &scenery; // grim_bg_atlas, que ademas guarda `Grow`
    const GrimView &v;
    Light light;
    bool lit; // el destello de golpe esta en su cuadro encendido

    // Background, 999: cruza por detras de la torre, a medio desvanecer.
    void dash() const
    {
        if (v.dash_t < 0) return;
        const Tone faint(a, Dash, v.dash_t, 1.f, .784f);
        a.at(Dash, v.dash_x, v.dash_y, 1, v.dash_t);
    }

    // Map, por debajo de los fuegos: el cuerpo, la lengua y el humo.
    void side_body() const
    {
        switch (v.clip)
        {
        case GRIM_SIDE_BURN: layer(BurnBack, v.clip_t); break;
        case GRIM_HEADS:
            layer(Body, body_time());
            head(LowShotUp, GRIM_LOW_SHOT_UP, HeadLow);
            break;
        case GRIM_GROW:
            if (v.clip_t >= 62 * FRAME) // las cabezas nuevas aparecen en el ultimo cuadro
            {
                layer(Body, 0);
                layer(HeadLow, 35 * FRAME);
            }
            scenery.at(bg::Grow, v.x, v.y, 1, v.clip_t, lit);
            return;
        default:
            if (v.clip < GRIM_SIDE_FLY) return;
        }
        if (v.clip == GRIM_HEADS) mid_head();
        else layer(v.clip, v.clip_t);
        flame();
        tongue();
        if (v.breath >= GRIM_SMOKE_START) breath(SmokeStart, v.breath - GRIM_SMOKE_START, -20, 245.2f, 1);
    }

    // Map, 10 y 155: lo que tapa a los fuegos al salir de la boca.
    void side_front() const
    {
        switch (v.clip)
        {
        case GRIM_SIDE_LAND: layer(LandTop, v.clip_t); break;
        case GRIM_SIDE_MAIN: layer(MainTop, v.clip_t); break;
        case GRIM_SIDE_BURN: layer(BurnTop, v.clip_t); break;
        case GRIM_HEADS: head(TopShotUp, GRIM_TOP_SHOT_UP, HeadTop); break;
        case GRIM_GROW:
            if (v.clip_t >= 62 * FRAME) layer(HeadTop, 35 * FRAME);
            break;
        }
        if (v.breath > GRIM_BREATH_IDLE && v.breath < GRIM_SMOKE_START)
            breath(FireStart, v.breath - GRIM_BREATH_START, -18, 264, .85f);
    }

    // Projectiles, -10000.
    void dragon() const
    {
        if (v.clip < GRIM_SIDE_FLY && v.clip_t >= 0) layer(v.clip, v.clip_t);
    }

    // Effects, 0 y 1: los rayos que le salen de los ojos.
    void eyes() const
    {
        if (v.eyes_t < 0) return;
        a.at(Zinger, v.x + 229, v.y + 316, 1, v.eyes_t);
        a.at(EyeRings, v.x + 229, v.y + 316, 1, v.eyes_t);
    }

private:
    void layer(int clip, float t) const
    {
        const Tone tone(a, clip, t, light.boss);
        a.at(clip, v.x, v.y, 1, t, lit);
    }

    // three_dragon_idle: nueve cuadros de ida y vuelta; el segundo tarda el doble en llegar.
    float body_time() const { return v.heads_t; }

    void head(int attacks, uint8_t first, int idle) const
    {
        const int shot = v.shot - first;
        if (v.shot && (shot == 0 || shot == 1)) layer(attacks + shot, v.shot_t);
        else layer(idle, v.heads_t);
    }

    void mid_head() const
    {
        if (v.torch) layer(WarnOneIn + v.torch - 1, v.torch_t);
        else layer(Heads, v.heads_t);
    }

    // `Torch`: esta en la escena, no en el dragon; `fireSize` la aplasta.
    void flame() const
    {
        if (!v.flame || v.clip != GRIM_HEADS) return;
        int clip = FlameEnd;
        float t = v.flame_t;
        if (v.flame == GRIM_FLAME_ON)
        {
            clip = t < 4 * FRAME ? FlameStart : Flame;
            if (clip == Flame) t -= 4 * FRAME;
        }
        else if (t >= 9 * FRAME) return;
        a.at(clip, 355, 45, 1, t, false, 0, .8f);
    }

    void tongue() const
    {
        const float x = v.x + 552, y = v.y - 196;
        switch (v.tongue)
        {
        case GRIM_TONGUE_OUT: a.at(TongueIn, x, y, 1, v.tongue_t, lit); break;
        case GRIM_TONGUE_HELD: a.at(Tongue, x, y, 1, v.tongue_t, lit); break;
        case GRIM_TONGUE_BACK: a.at(TongueIn, x, y, 1, std::max(0.f, 22 * FRAME - v.tongue_t - 1e-3f), lit); break;
        }
    }

    // Tres clips seguidos (sale, dura, se recoge); al cortarse termina la vuelta con el mismo reloj.
    void breath(int first, int step, float dx, float dy, float width) const
    {
        const int clip = first + (step == 0 ? 0 : step < 3 ? 1 : 2);
        a.at(clip, v.x + dx, v.y + dy, width, v.breath_t, clip < SmokeStart && lit, 0, 1);
    }
};
}
