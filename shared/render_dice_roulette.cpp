// Pirouletta (LEVEL_DICE_ROULETTE). El orden es el de Unity: capas Background, Default, Enemies, Player, Projectiles,
// Effects y Foreground, y dentro de cada una su sortingOrder. Posiciones, capas y curvas de
// scene_level_dice_palace_roulette, sus prefabs y controladores; que clip toca lo dice el nucleo (`RouletteView`).
#include "dice_roulette_art.h"
#include "render_isle2.h"
#include "render_palace.h"
#include "still_grid.h"

namespace
{
namespace pic = dice_roulette_art;
namespace bg = dice_roulette_bg;
constexpr float LEAD = 3.525f - 1.9f - .9166667f; // lo que la escena lleva viva al empezar el nivel (`MINI_LEAD`)
constexpr float STEP = 1.f / 60.f, CHIP_SCALE = .83f;
constexpr float EPS = 2e-5f; // los cuadros de los clips caen justo en un cuadro de 60 Hz

#ifdef __PSP__
// Lo que casi siempre se ve a `CHIP_SCALE` ya viene asi, y en su altura, en sus hojas (`SMALL` de pack_dice_roulette.py).
constexpr float SHEEN_DOWN = 0, SPARKLES_DOWN = 0;
constexpr float small(float scale) { return scale == CHIP_SCALE ? 1.f : scale / CHIP_SCALE; }
#else
constexpr float SHEEN_DOWN = 2.9f, SPARKLES_DOWN = 5.f;
constexpr float small(float scale) { return scale; }
#endif

// `SpriteRenderer` con el pivote del lienzo original, medio pixel incluido. `turn` en grados, como en Unity.
void put(const isle2::Art &art, const float (&half)[2], const SpriteFrame &f, float x, float y, float scale = 1, float turn = 0,
         bool flash = false)
{
#ifdef __PSP__ // el pivote ya va en un pixel entero (`snap`)
    (void)half;
    const float ox = f.ox * scale, oy = f.oy * scale;
#else
    const float ox = (f.ox + half[0]) * scale, oy = (f.oy + half[1]) * scale;
#endif
    art.copy(f, {to_screen_fx(x) + ox, to_screen_fy(y) + oy, f.w * scale, f.h * scale}, SDL_FLIP_NONE, -turn, flash, {-ox, -oy});
}

// Donde cae ese pivote. En PSP, en un pixel entero de la pantalla (`still_grid.h`): a medio pixel el dibujo se emborrona.
StillPoint snap(const float (&half)[2], float x, float y)
{
#ifdef __PSP__
    return ::still({x + half[0], y - half[1]});
#else
    (void)half;
    return {x, y};
#endif
}

// Lo que solo se ve y el nucleo no lleva: el brillo y los destellos de las fichas (`CheckSheen` y `sparkles_cr`, con su
// propio azar) y el reloj del fondo. Sus Animator no llevan `AnimationHelper`: las manos no paran en la pausa de un parry
// ni en la del K.O.
struct Looks
{
    struct Chip
    {
        int lap = -1;            // vuelta de `Idle_*` que se vio la ultima vez (-1: volteada)
        float idle_t = 0;        // y segundos en ella
        int loops = 0, dark = 1; // `counter` y `maxCounter`
        bool sheen = false;
        float wait = 0, sparkle = -1; // `sparkles_cr` y segundos de `Sparkle` (negativo: apagado)
        bool again = false;           // trigger `onSparkle`
    } chips[4];
    float world = -1, stop = 0, ko = 0, paused = 0; // `world_time`, `hitstop_timer`, tarjeta del K.O. y lo que suman
    uint32_t seed = 0x5bd1e995u;

    uint32_t dice()
    {
        seed ^= seed << 13, seed ^= seed >> 17, seed ^= seed << 5;
        return seed;
    }
    float between(float a, float b) { return a + (b - a) * float(dice() % 10000) / 10000.f; }
    float background() const { return LEAD + world + paused; }

    void sparkle(Chip &c, bool idle, float dt)
    {
        if ((c.wait -= dt) <= 0)
        {
            c.again |= idle;
            c.wait += between(.25f, 1.f);
        }
        constexpr float LEN = 18.f / 24.f; // entre dos vueltas pasa un cuadro por el estado vacio
        if (c.sparkle != -1) c.sparkle += dt;
        if (c.sparkle >= LEN) c.sparkle = c.again ? -STEP : -1;
        else if (c.sparkle == -1 && c.again) c.sparkle = 0;
        else return;
        c.again = false;
    }

    void step(const GameState &s, const RouletteView &v)
    {
        const float dt = s.world_time - world;
        const bool fresh = world < 0 || dt < -.02f || dt > .5f; // nivel nuevo, o el modo foto retrocedio
        if (fresh)
        {
            const uint32_t keep = dice();
            *this = Looks();
            seed = keep | 1;
            for (Chip &c : chips) c.dark = 1 + int(dice() % 3), c.wait = between(.25f, 1.f);
        }
        world = s.world_time;
        const float ko_now = std::min(s.win_timer, WIN_KO_LEN);
        if (!fresh) paused += std::max(0.f, stop - s.hitstop_timer) + std::max(0.f, ko_now - ko);
        stop = s.hitstop_timer, ko = ko_now;

        int n = 0;
        for (int i = 0; i < v.n_pieces && n < 4; ++i)
        {
            const RoulettePiece &p = v.pieces[i];
            if (p.kind != dice_roulette::piece::Chip) continue;
            Chip &c = chips[n++];
            const bool idle = p.state == dice_roulette::chip::IDLE;
            const int lap = idle ? int((p.t + EPS) * 24.f / pic::clips[p.offset ? pic::IdleA : pic::IdleB].count) : -1;
            // evento del segundo 0 de cada vuelta: apagado una, dos o tres vueltas y encendido la siguiente
            if (idle && lap != c.lap)
            {
                c.sheen = c.loops >= c.dark;
                c.loops = c.sheen ? 0 : c.loops + 1;
                if (c.sheen) c.dark = 1 + int(dice() % 3);
            }
            c.lap = lap;
            if (idle) c.idle_t = p.t;
            if (fresh)
                for (float t = 0; t < LEAD; t += STEP) sparkle(c, true, STEP);
            else sparkle(c, idle, std::max(0.f, dt));
        }
    }
} g_looks;

#ifndef __PSP__ // ahi se dibuja un cuadro por paso
// Entre dos cuadros de la simulacion, lo que se mueve se dibuja donde toca a esta altura del cuadro.
void smooth(RouletteView &v, const GameState &s)
{
    RouletteView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !dice_roulette_view(g_prev_game_state, &was))
        return;
    using namespace dice_roulette;
    const float back = v.pieces[0].x - was.pieces[0].x; // la ruleta es siempre la primera
    const float lag = std::abs(back) < 40 ? back * (1 - g_render_alpha) : 0;
    for (int i = 0; i < v.n_pieces; ++i)
    {
        RoulettePiece &p = v.pieces[i];
        if (p.kind == piece::Wheel || p.kind == piece::Launch) p.x -= lag;
        if (p.kind != piece::Marble) continue;
        // una canica baja recta: es la que estaba en esa misma x, un poco mas arriba (las casillas se recorren)
        for (int j = 0; j < was.n_pieces; ++j)
        {
            const RoulettePiece &q = was.pieces[j];
            if (q.kind != piece::Marble || q.x != p.x || q.y < p.y || q.y - p.y >= 40) continue;
            p.y = q.y + (p.y - q.y) * g_render_alpha;
            break;
        }
    }
}
#endif

struct Stage
{
    isle2::Art art;

    void still(int clip, float x, float y) const
    {
        const StillPoint p = snap(bg::half[clip], x, y);
        put(art, bg::half[clip], art.frames[art.clips[clip].start], p.x, p.y);
    }

    static float curve(const uint8_t (&c)[2], float t)
    {
        const bg::Key *k = bg::keys + c[0], *last = k + c[1] - 1;
        while (k < last && k[1].t <= t) ++k;
        if (k == last) return k->v;
        const float d = k[1].t - k->t, u = (t - k->t) / d, u2 = u * u, u3 = u2 * u;
        return (2 * u3 - 3 * u2 + 1) * k->v + (u3 - 2 * u2 + u) * d * k->out + (3 * u2 - 2 * u3) * k[1].v +
               (u3 - u2) * d * k[1].into;
    }

    // Van tan despacio que de pixel en pixel irian a saltos: estos no se ajustan.
    void sway(int clip, bg::SwayId id) const
    {
        const bg::Sway &s = bg::sways[id];
        const float t = std::fmod(art.clock, s.len);
        put(art, bg::half[clip], art.frames[art.clips[clip].start], curve(s.curve[0], t), curve(s.curve[1], t),
            curve(s.curve[3], t), curve(s.curve[2], t));
    }

    void behind() const
    {
        sway(bg::Back, bg::SwayBack);
        sway(bg::Hand5, bg::SwayHand5);
        sway(bg::Hand4, bg::SwayHand4);
        still(bg::Ground, 12.759f, -245.2896f);
        sway(bg::Hand3, bg::SwayHand3);
        sway(bg::Hand2, bg::SwayHand2);
        sway(bg::Hand1, bg::SwayHand1);
        still(bg::Curtains, 3.7585f, 91.7105f);
    }

    // `ParallaxLayer` comparativo: acompana a la camara (que empieza en 0) solo en parte.
    void front() const
    {
        const auto layer = [&](int clip, float x, float y, float part) { still(clip, x + g_cam_x * part, y + g_cam_y * part); };
        layer(bg::Chips, -82.23f, -332.583f, .3f);
        layer(bg::StripB, 485.77f, -265.583f, .5f);
        layer(bg::StripA, -520.23f, -327.583f, .5f);
    }
};

struct Cast
{
    isle2::Art art;
    const RouletteView &v;

    void draw(int clip, float x, float y, float t, float scale = 1, bool flash = false) const
    {
        const StillPoint p = snap(pic::half[clip], x, y);
        put(art, pic::half[clip], art.frame(clip, std::max(0.f, t) + EPS, false), p.x, p.y, scale, 0, flash);
    }

    template <class F> void each(uint8_t kind, F &&f) const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == kind) f(v.pieces[i]);
    }

    // Al voltearse se ven dos fichas: la del color nuevo (`NewColor`) y, encima, la rosa que se desvanece mientras crecen.
    void chip(const RoulettePiece &p, const Looks::Chip &look) const
    {
        using namespace dice_roulette;
        const int side = p.offset ? 0 : pic::IdleB - pic::IdleA;
        float scale = p.state == chip::OPEN ? 1.f : CHIP_SCALE;
        // `OnParryPostPause`: mientras dura la pausa del parry sigue quieta y rosa
        const bool held = p.state == chip::FLIP && p.t <= 0 && g_looks.stop > 0;
        if (p.state == chip::OPEN) draw(pic::OpenA + side, p.x, p.y, p.t);
        else if (p.state == chip::IDLE || held)
        {
            const float t = held ? look.idle_t : p.t;
            draw(pic::IdleA + side, p.x, p.y, t, small(scale));
            if (look.sheen) draw(pic::SheenA + side, p.x, p.y - SHEEN_DOWN * scale, t, small(scale));
        }
        else
        {
            // `*_Transition_Reverse` es el mismo clip al reves: arranca en su final
            const float t = p.state == chip::FLIP ? p.t : std::max(0.f, 8.f / 24.f - p.t - 2 * EPS);
            const float u = std::min(1.f, t * 24.f / 7.f), done = u * u * (3 - 2 * u);
            scale = CHIP_SCALE + (1 - CHIP_SCALE) * done;
            draw(pic::TurnA + side, p.x, p.y, t, scale);
            SDL_Texture *tex = art.pages[art.frame(pic::TurnPink, t + EPS, false).page].tex;
            if (tex) SDL_SetTextureAlphaMod(tex, Uint8(255.f * (1 - done) + .5f));
            draw(pic::TurnPink, p.x, p.y, t, scale);
            if (tex) SDL_SetTextureAlphaMod(tex, 255);
        }
        if (look.sparkle >= 0) draw(pic::Sparkles, p.x, p.y - SPARKLES_DOWN * scale, look.sparkle, small(scale));
    }

    void chips() const
    {
        int n = 0;
        each(dice_roulette::piece::Chip, [&](const RoulettePiece &p) { chip(p, g_looks.chips[n++ & 3]); });
    }

    void wheel() const
    {
        using namespace dice_roulette;
        each(piece::Wheel, [&](const RoulettePiece &p) {
            constexpr int CLIPS[] = {pic::Intro, pic::Travel, pic::AttackStart, pic::AttackLoop, pic::AttackEnd, pic::Death};
            // hasta que suena la introduccion (2 s de escena) sigue el sprite puesto en la escena
            const bool asleep = p.state == boss::INTRO && p.t <= 0;
            draw(asleep ? int(pic::Wait) : CLIPS[p.state % 6], p.x, p.y, p.t, 1, p.lit);
        });
        // el Animator del chorro tarda un cuadro en salir de su estado vacio (medido en Steam)
        each(piece::Launch, [&](const RoulettePiece &p) { if (p.t > STEP - EPS) draw(pic::Launch, p.x, p.y, p.t - STEP); });
        // `Attack_Top`: los dedos, delante del chorro de canicas (no destellan con ella)
        each(piece::Wheel, [&](const RoulettePiece &p) { if (p.state == boss::LOOP) draw(pic::AttackTop, p.x, p.y, p.t); });
    }

    void marbles() const
    {
        using namespace dice_roulette;
        each(piece::Marble, [&](const RoulettePiece &p) {
            draw(p.state == marble::FALLING ? int(pic::Fall) : pic::SplashA + (p.state - marble::SPLASH) % 3, p.x, p.y, p.t);
        });
    }
};
}

void draw_dice_roulette(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    still_camera();
    RouletteView v;
    if (!dice_roulette_view(&s, &v)) return;
    g_looks.step(s, v);
#ifndef __PSP__
    smooth(v, s);
#endif

    Stage stage{{r, assets.isle2_bg, bg::clips, bg::frames, g_looks.background()}};
    Cast cast{{r, assets.isle2, pic::clips, pic::frames, 0}, v};
    cast.art.hit_tint = true;
    cast.art.tint = {154, 244, 255, 160}; // `HitFlash.damageColor`
#ifdef __PSP__ // sus hojas vienen en trozos
    stage.art.parts = bg::parts, stage.art.first = bg::first;
    cast.art.parts = pic::parts, cast.art.first = pic::first;
#endif

    stage.behind();                                 // Background
    draw_player_shadow(r, s, assets.cuphead);       // Default
    cast.chips();
    cast.wheel();                                   // Enemies
    draw_vfx(r, s, assets, true);                   // Player
    draw_player(r, s, assets.cuphead);
    cast.marbles();                                 // Projectiles
    draw_bullets(r, s, assets.cuphead);
    draw_vfx(r, s, assets, false);                  // Effects
    stage.front();                                  // Foreground
}
