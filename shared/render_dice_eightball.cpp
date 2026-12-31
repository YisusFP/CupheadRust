// Mangosteen (LEVEL_DICE_EIGHT_BALL): escenario, jefe y orden de dibujo, el de Unity: capas Background, Default, Enemies,
// Player, Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder. Sitios y clips:
// scene_level_dice_palace_eight_ball, sus prefabs y controladores (tools/pack_dice_eightball_atlas.py).
#include "dice_eightball_art.h"
#include "render_isle2.h"
#include "render_palace.h"
#include "still_grid.h"

namespace
{
namespace art = dice_eightball_art;
namespace bg = dice_eightball_bg;
using namespace dice_eightball;

static_assert(art::Death - art::IntroStart == boss::DEATH && art::BSmashStart - art::ASmashStart == ball::FLIP_JUMP_BOIL + 1 &&
                  art::CSmashStart - art::BSmashStart == art::BSmashStart - art::ASmashStart,
              "los clips van en el orden de la vista");
#ifndef __PSP__ // alli el destello repinta la paleta del propio jefe
static_assert(art::LitDeath - art::LitIntroStart == boss::DEATH, "las siluetas van en el orden de la vista");
#endif

// Lo que ya lleva la escena cuando empieza la introduccion: en Steam, 3,529 s al empezar la pelea (la tira de colores de las dos
// trazas), que aqui llega a los 170 cuadros.
constexpr float SCENE_LEAD = 3.529f - 170 / 60.f;
constexpr SDL_FPoint AT = {-13, 153};     // `8Ball`
constexpr float FLOOR_Y = AT.y - 332;     // sus hijos `Top` y `Bottom`
#ifdef __PSP__
constexpr float BACK_SCALE = 1.04f; // `Back` ya viene asi de grande en sus hojas (`BACK` de pack_dice_eightball.py)
#else
constexpr float BACK_SCALE = 1;
#endif

// Reloj de la escena: el fondo se mece desde que carga, se para con la tarjeta del K.O. y luego sigue.
float scene_clock(const GameState &s) { return SCENE_LEAD + s.world_time; }

// Sombras, polvo, la carga y el destello son objetos sueltos: en Steam siguen su animacion donde estaban cuando cae el jefe. El
// nucleo ya no los lleva (el polvo se va con su bola y la carga se apaga), asi que se guardan los del ultimo cuadro con vida.
struct Leftovers
{
    EightBallPiece pieces[DICE_EIGHT_BALL_PIECES];
    int n = 0;
    float clock = -1;

    static bool loose(const EightBallPiece &p) { return p.kind != piece::Ball && p.kind != piece::Shot; }

    void apply(EightBallView &v, float now)
    {
        if (!v.dead)
        {
            n = 0, clock = now;
            for (int i = 0; i < v.n_pieces; ++i)
                if (loose(v.pieces[i])) pieces[n++] = v.pieces[i];
            return;
        }
        if (std::abs(now - v.t - clock) > .1f) return; // son de otra pelea
        int kept = 0;
        for (int i = 0; i < v.n_pieces; ++i)
            if (!loose(v.pieces[i])) v.pieces[kept++] = v.pieces[i];
        for (int i = 0; i < n && kept < int(DICE_EIGHT_BALL_PIECES); ++i)
        {
            EightBallPiece p = pieces[i];
            p.t += v.t;
            // los efectos se destruyen al acabar; el polvo se queda en su ultimo cuadro
            if (p.kind == piece::Charge && p.t >= 14 / 24.f) continue;
            if (p.kind == piece::Flash && p.t >= 8 / 24.f) continue;
            v.pieces[kept++] = p;
        }
        v.n_pieces = uint8_t(kept);
    }
} g_left;

#ifndef __PSP__ // ahi se dibuja un cuadro por paso
// Entre dos cuadros de la simulacion, lo que se mueve va donde toca a esta altura del cuadro. Devuelve el reloj de la escena.
float smooth(EightBallView &v, const GameState &s)
{
    const float now = scene_clock(s);
    EightBallView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !dice_eightball_view(g_prev_game_state, &was))
        return now;
    const float before = scene_clock(*g_prev_game_state);
    if (now <= before || now - before > .05f) return now; // un reintento
    for (int i = 0; i < v.n_pieces; ++i)
    {
        // las piezas no guardan su sitio en la lista: es la misma si es del mismo tipo y estaba a un paso
        EightBallPiece &p = v.pieces[i];
        const EightBallPiece *old = nullptr;
        float best = 60;
        for (int j = 0; j < was.n_pieces; ++j)
        {
            const EightBallPiece &q = was.pieces[j];
            const float gap = std::hypot(p.x - q.x, p.y - q.y);
            if (q.kind == p.kind && q.color == p.color && gap < best) best = gap, old = &q;
        }
        if (!old) continue;
        p.x = render_lerp_pos(old->x, p.x, g_render_alpha);
        p.y = render_lerp_pos(old->y, p.y, g_render_alpha);
    }
    return before + (now - before) * g_render_alpha;
}
#endif

// Un dibujo con su pivote en un pixel entero de la pantalla (`still_grid.h`): en PSP, a medio pixel se emborrona.
void put(const isle2::Art &a, int clip, float x, float y, float sx = 1, float t = 0, float angle = 0)
{
    const StillPoint p = still({x, y});
    a.at(clip, p.x, p.y, sx, t, false, angle);
}

struct Stage
{
    isle2::Art a;
    float clock;

    // Curva de Unity: Hermite entre claves y quieta fuera de ellas.
    static float follow(const bg::Track &track, float t, float rest)
    {
        if (!track.count) return rest;
        const bg::Key *k = bg::keys + track.first, *end = k + track.count - 1;
        if (t <= k->t) return k->v;
        while (k < end && t >= k[1].t) ++k;
        if (k == end) return k->v;
        const float d = k[1].t - k->t, u = (t - k->t) / d, u2 = u * u, u3 = u2 * u;
        return (2 * u3 - 3 * u2 + 1) * k->v + (u3 - 2 * u2 + u) * d * k->out + (3 * u2 - 2 * u3) * k[1].v + (u3 - u2) * d * k[1].in;
    }

    // Lo que se mece: `x`, `y` y `scale` son los de la escena para lo que su clip no mueve. Va tan despacio que de pixel en
    // pixel iria a saltos: no se ajusta.
    void sway(int clip, float x = 0, float y = 0, float scale = 1) const
    {
        const float t = std::fmod(clock, bg::lengths[clip]);
        const bg::Track *track = bg::tracks[clip];
        constexpr SDL_FPoint PARENT = {-9.0561f, -33.8391f}; // `Level/Background`
        a.at(clip, PARENT.x + follow(track[0], t, x), PARENT.y + follow(track[1], t, y), scale * follow(track[2], t, 1), 0, false,
             -follow(track[4], t, 0), scale * follow(track[3], t, 1));
    }

    void behind() const
    {
        sway(bg::Back, 9.5089f, 35.531f, 1.05f / BACK_SCALE); // en un padre que lo agranda (`scaler_bg_background`)
        sway(bg::Red);
        sway(bg::Cue, 9, -173);
        for (int clip : {bg::Rack, bg::Blue, bg::Green, bg::Purple, bg::Stripe, bg::Orange}) sway(clip);
    }

    // La mesa y la bola amarilla van en la capa del jefe, detras de el.
    void table() const
    {
        put(a, bg::Table, 11.235f, -292.8391f);
        sway(bg::Yolk);
    }

    // `ParallaxLayer` comparativo: acompana a la camara una parte de lo que se mueve.
    void layer(int clip, float x, float y, float share) const { put(a, clip, x + g_cam_x * share, y + g_cam_y * share); }

    void front() const
    {
        layer(bg::FrontCue, -249.837f, -348.797f, -.1f);
        layer(bg::FrontRed, 422.082f, -311.797f, .1f);
        layer(bg::FrontStripe, 558.058f, -289.797f, .1f);
    }
};

struct Cast
{
    isle2::Art a;
    const EightBallView &v;
    float clock;
    bool lit; // `HitFlash`

    // `8Ball/Mask` recorta con stencil a `8Ball/Background`: por la boca se ve pasar la tira de colores.
    void portal() const
    {
        int n = 0; // sin disparar se queda en la primera caja, que el jefe tapa
        const int frame = int(std::max(0.f, v.t) * a.clips[v.clip].fps);
        if (v.clip == boss::ATTACK_START) n = std::min(frame, 6);
        else if (v.clip == boss::ATTACK) n = 7 + frame % 3;
        else if (v.clip == boss::ATTACK_END) n = 10 + std::min(frame, 5);
        const art::Hole &h = art::holes[n];
        // `ScrollingSprite`: 500 px/s a la izquierda; mide 500 menos un `offset` de 100
        constexpr float STEP = 400;
        const float x = AT.x - std::fmod(clock * 500, STEP);
#ifdef __PSP__ // sin stencil ni recorte del GE: de cada copia solo se dibuja lo que cae en la caja
        if (n == 0 && !v.dead) return; // la tapa el jefe
        const float left = AT.x + h.x, top = AT.y - h.y;
        peep(x - STEP, 0, left, top, h);
        peep(x + STEP, 0, left, top, h);
        peep(x, v.dead ? 0 : clock, left, top, h);
#else
        const int left = int(std::lround(to_screen_fx(AT.x + h.x))), top = int(std::lround(to_screen_fy(AT.y - h.y)));
        const SDL_Rect hole = {left, top, h.w, h.h};
        SDL_RenderSetClipRect(a.r, &hole);
        a.at(art::Portal, x - STEP, AT.y, 1, 0); // sus dos copias no se animan
        a.at(art::Portal, x + STEP, AT.y, 1, 0);
        a.at(art::Portal, x, AT.y, 1, v.dead ? 0 : clock);
        SDL_RenderSetClipRect(a.r, nullptr);
#endif
    }

#ifdef __PSP__
    // La tira de colores con el centro en `x`, por la caja `h` que empieza en (`left`, `top`). Se corta en unidades enteras de
    // su hoja, para que sus texeles sigan cayendo en los de la pantalla: la orilla de la caja la tapa el jefe.
    void peep(float x, float t, float left, float top, const art::Hole &h) const
    {
        const StillPoint at = still({x, AT.y});
        const SpriteFrame &f = a.frame(art::Portal, t, true);
        for (const SpritePart *p = a.parts + a.first[&f - a.frames];; ++p)
        {
            const float px = at.x + f.ox + p->dx, py = at.y - f.oy - p->dy; // su esquina, en la escena
            const int l = std::max(0, int(std::ceil(left - px))), u = std::max(0, int(std::ceil(py - top)));
            const int w = std::min(int(p->w), int(left + h.w - px)) - l, tall = std::min(int(p->h), int(py - top + h.h)) - u;
            if (w > 0 && tall > 0)
                a.piece(a.pages[p->page].tex, {p->x + l, p->y + u, w, tall},
                        {to_screen_fx(px + l), to_screen_fy(py - u), float(w), float(tall)}, SDL_FLIP_NONE, 0, false, {0, 0});
            if (!p->more) return;
        }
    }

    // El mismo destello en una sola pasada: la hoja lleva paleta y basta repintarla (`hit_screen.h`).
    void tone(int clip, const PaletteTone *look) const
    {
        const SpriteFrame &f = a.frame(clip, v.t, false);
        for (const SpritePart *p = a.parts + a.first[&f - a.frames];; ++p)
        {
            if (SDL_Texture *tex = a.pages[p->page].tex) gu_repaint(tex, look, 1);
            if (!p->more) return;
        }
    }
#else

    // Shader `SpriteBlendDynamic/Screen` al 40 % con `damageColor` (0,603, 0,957, 1). Sumarle su propio dibujo, como a otros
    // jefes, no aclararia el negro: se pinta su silueta (`Lit`, a la mitad).
    void flash(int clip) const
    {
        SDL_Texture *tex = a.pages[a.frame(clip, v.t, false).page].tex;
        if (!tex) return;
        static const SDL_BlendMode screen = SDL_ComposeCustomBlendMode(
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR, SDL_BLENDOPERATION_ADD,
            SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD);
        // sin mezclas a medida (render por software) se suma
        if (SDL_SetTextureBlendMode(tex, screen) != 0) SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
        SDL_SetTextureColorMod(tex, 62, 98, 102);
        a.at(clip, AT.x, AT.y, 2, v.t);
        SDL_SetTextureColorMod(tex, 255, 255, 255);
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    }
#endif

    void eight_ball() const
    {
        portal();
        if (v.dead) put(a, art::SplashBack, AT.x, FLOOR_Y, 1, v.t);
        const int clip = art::IntroStart + v.clip;
#ifdef __PSP__
        if (lit) tone(clip, &hit_screen::TONES[4]);
        put(a, clip, AT.x, AT.y, 1, v.t);
        if (lit) tone(clip, nullptr);
#else
        a.at(clip, AT.x, AT.y, 1, v.t);
        if (lit) flash(art::LitIntroStart + v.clip);
#endif
        if (v.dead) put(a, art::SplashFront, AT.x, FLOOR_Y, 1, v.t);
    }

    template <class Draw> void each(int kind, Draw draw) const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == kind) draw(v.pieces[i]);
    }

    // Por `sortingOrder`: sombra -20, polvo de atras -10, bolas A 0, B 1 y C 2, polvo de delante 10.
    void balls() const
    {
        each(piece::Shadow, [&](const EightBallPiece &p) { put(a, art::Shadow, p.x, p.y, 1, p.t); });
        each(piece::Dust, [&](const EightBallPiece &p) { put(a, art::DustBack, p.x, p.y - 9.4f, 1, p.t); });
        for (int color = 0; color < 3; ++color)
            each(piece::Ball, [&](const EightBallPiece &p) {
                if (p.color == color)
                    put(a, art::ASmashStart + color * (art::BSmashStart - art::ASmashStart) + p.state, p.x, p.y, 1, p.t);
            });
        each(piece::Dust, [&](const EightBallPiece &p) { put(a, art::DustFront, p.x, p.y - 50.7f, 1, p.t); });
    }

    void shots() const
    {
        each(piece::Charge, [&](const EightBallPiece &p) { put(a, art::ChargeBack, p.x, p.y, 1, p.t); });
        each(piece::Shot, [&](const EightBallPiece &p) { a.at(art::Shot, p.x, p.y, 1, p.t, false, -p.rot); });
        each(piece::Charge, [&](const EightBallPiece &p) { put(a, art::Charge, p.x, p.y, 1, p.t); });
    }

    void burst() const
    {
        each(piece::Flash, [&](const EightBallPiece &p) { put(a, art::Flash, p.x, p.y, p.flip_x ? -1.f : 1.f, p.t); });
    }
};
}

void draw_dice_eightball(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    EightBallView v;
    if (!dice_eightball_view(&s, &v)) return;
    g_left.apply(v, scene_clock(s));
#ifdef __PSP__
    const float clock = scene_clock(s);
#else
    const float clock = smooth(v, s);
#endif

    isle2::begin(r, s);
    still_camera();
    Stage stage{{r, assets.isle2_bg, bg::clips, bg::frames, clock}, clock};
    Cast cast{{r, assets.isle2, art::clips, art::frames, clock}, v, clock, v.hit_flash > .083f};
#ifdef __PSP__ // sus hojas vienen en trozos
    stage.a.parts = bg::parts, stage.a.first = bg::first;
    cast.a.parts = art::parts, cast.a.first = art::first;
#endif

    // Background
    stage.behind();
    // Default
    stage.table();
    draw_player_shadow(r, s, assets.cuphead);
    cast.eight_ball();
    // Enemies
    cast.balls();
    // Player
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);
    // Projectiles
    cast.shots();
    draw_bullets(r, s, assets.cuphead);
    // Effects
    draw_vfx(r, s, assets, false);
    cast.burst();
    // Foreground
    stage.front();
}
