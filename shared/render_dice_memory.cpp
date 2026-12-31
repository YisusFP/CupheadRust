// Mr. Chimes (avion): el mono de la grua, el tablero de cartas, sus notas y la vitrina de juguetes.
// Sitios, capas y orden: scene_level_dice_palace_flying_memory y sus prefabs; giros y fundidos, los de
// DicePalaceFlyingMemoryLevelCard.cs.
#include "render_palace.h"
#include "render_plane.h"
#include "dice_memory_art.h"
#include "still_grid.h"

namespace
{
namespace art = dice_memory_art;
namespace bg = dice_memory_bg;
namespace toy = dice_memory::boss;

static_assert(int(art::IntroLoop) == toy::INTRO_LOOP && int(art::Closed) == toy::CLOSED &&
                  int(art::BraceB) == toy::BRACE_B && int(art::Death) == toy::DEATH &&
                  art::ClawDeath - art::ClawIntroLoop == int(toy::DEATH),
              "clips en el orden de dice_memory::boss");

// Las cartas son `ParrySwitch` con el `parrySpark` vacio: su parry solo lleva el remolino, sin destello.
constexpr plane_art::Clips PLANE = {art::PuffA, art::ShrinkFx, art::GrowFx, art::HitDust, art::HitSpark, -1,
                                    art::Bomb, art::BombBlast, art::BombDust, art::Magnet, art::MagnetZap, art::MagnetPop,
                                    art::MagnetTrailA, art::ExSpark, art::SmallDeathA};

constexpr SDL_Color FLASH = {154, 244, 255, 160}; // `HitFlash.damageColor` del mono
constexpr float CLAW_FRONT = 28.f / 24.f;         // `ChangeLayer(1)`, en el clip `Intro`

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro.
float smooth(MemoryView &v, const GameState &s)
{
    const float now = s.world_time;
#ifdef __PSP__ // alli se dibuja siempre el ultimo cuadro
    (void)v;
    return now;
#else
    MemoryView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !dice_memory_view(g_prev_game_state, &was))
        return now;
    const float before = g_prev_game_state->world_time;
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha;
    const auto mix = [k](float &value, float old) {
        if (std::abs(value - old) < 60) value = render_lerp_pos(old, value, k);
    };
    mix(v.cam_x, was.cam_x), mix(v.x, was.x), mix(v.y, was.y);
    for (size_t i = 0; i < DICE_MEMORY_CARDS; ++i)
    {
        mix(v.cards[i].y, was.cards[i].y);
        if (v.cards[i].t > was.cards[i].t) mix(v.cards[i].t, was.cards[i].t);
    }
    for (size_t i = 0; i < DICE_MEMORY_NOTES; ++i)
    {
        MemoryNote &n = v.notes[i];
        const MemoryNote &old = was.notes[i];
        if (n.on && old.on && n.age > old.age) mix(n.x, old.x), mix(n.y, old.y);
    }
    mix(v.plane.x, was.plane.x), mix(v.plane.y, was.plane.y);
    for (size_t i = 0; i < PLANE_MAX_SHOTS; ++i)
    {
        PlaneShot &p = v.plane.shots[i];
        const PlaneShot &q = was.plane.shots[i];
        if (p.kind == q.kind && p.t >= q.t) mix(p.x, q.x), mix(p.y, q.y);
    }
    return before + (now - before) * k;
#endif
}

// `ParallaxLayer` comparativo: la capa se mueve `follow` veces lo que la camara, sacudidas incluidas.
struct Layer
{
    int clip;
    float x, y, follow;
};
constexpr Layer FAR_WALL = {bg::Far, -5, 85.037f, .1f};
constexpr Layer GLASS = {bg::Glass, -5, 57.3f, 0};
constexpr Layer BOX = {bg::Box, -5, 43.797f, 0};
constexpr Layer CARD_FRAME = {bg::CardFrame, -5, -5.79f, 0};
constexpr Layer BACK_PLUSH = {bg::BackPlush, -5, -253, -.4f};
constexpr Layer MID_PLUSH = {bg::MidPlush, -5, -222.82f, -.5f};
constexpr Layer FRONT_PLUSH = {bg::FrontPlush, -5, -259.39f, -.6f};

// Un dibujo por su centro. En PSP, por su pivote y en un pixel entero: asi cada texel de sus hojas cae en el suyo.
void put(const isle2::Art &a, int clip, float x, float y)
{
#ifdef __PSP__
    const StillPoint p = still({x, y});
    a.at(clip, p.x, p.y, 1, 0);
#else
    a.center(clip, x, y);
#endif
}

void layer(const isle2::Art &a, const Layer &l) { put(a, l.clip, l.x + g_cam_x * l.follow, l.y + g_cam_y * l.follow); }

// `fade_pink_cr`: los puntos rosas de las cartas sin voltear salen y se van juntos.
class PinkDots
{
public:
    float update(const MemoryView &v, float now)
    {
        bool lit = false;
        for (const MemoryCard &c : v.cards) lit |= c.pink;
        if (now < clock_ - .05f || now > clock_ + .25f) since_ = now - FADE; // otra pelea, o un salto del reloj
        else if (lit != lit_) since_ = now;
        lit_ = lit, clock_ = now;
        const float k = std::min(1.f, std::max(0.f, (now - since_) / FADE));
        return lit ? k : 1 - k;
    }

private:
    static constexpr float FADE = .7f;
    bool lit_ = false;
    float since_ = -1, clock_ = -1;
};

// `rotate_cr`: una vuelta sobre su eje vertical en 0,6 s, con `easeOutBack`. Devuelve el ancho con el que se ve (negativo,
// de espaldas).
float turned(float t)
{
    constexpr float LAP = .6f, BACK = 1.70158f;
    if (t >= LAP) return 1;
    const float k = std::max(0.f, t) / LAP - 1;
    return std::cos((k * k * ((BACK + 1) * k + BACK) + 1) * 6.2831853f);
}

// Las varillas que cuelgan de una fila a otra: van con el tablero, y la escena las trae boca abajo (escala -1).
void bars(const isle2::Art &a, const MemoryView &v)
{
#ifdef __PSP__ // sus hojas ya las traen asi
    put(a, bg::Bars, 18, v.cards[0].y - 360);
#else
    const SpriteFrame &f = a.frame(bg::Bars, 0, false);
    a.copy(f, {to_screen_fx(18) - f.w / 2.f, to_screen_fy(v.cards[0].y - 360) - f.h / 2.f, float(f.w), float(f.h)},
           SDL_FLIP_VERTICAL);
#endif
}

// Una pieza de carta girada: `wide` es lo que devuelve `turned`.
void piece(const isle2::Art &a, int clip, float x, float y, float wide, float t = 0)
{
#ifdef __PSP__
    const StillPoint p = still({x, y});
    a.at(clip, p.x, p.y, wide < 0 ? std::min(-.01f, wide) : std::max(.01f, wide), t, false, 0, 1);
#else
    const SpriteFrame &f = a.frame(clip, t, false);
    a.center(clip, x, y, std::max(.01f, f.w * std::abs(wide)), f.h, wide < 0, false, 0, t);
#endif
}

void cards(const isle2::Art &a, const MemoryView &v, float dots)
{
    for (const MemoryCard &c : v.cards)
    {
        const float wide = turned(c.t);
        if (c.up)
        {
            piece(a, art::CardFace, c.x, c.y, wide, (c.face + .5f) / art::clips[art::CardFace].fps);
            continue;
        }
        piece(a, art::CardBack, c.x, c.y, wide);
        SDL_Texture *tex = a.pages[a.frame(art::PinkDot, 0, false).page].tex;
        SDL_SetTextureAlphaMod(tex, Uint8(255 * dots));
        piece(a, art::PinkDot, c.x + .1f * wide, c.y + 2.8f, wide);
        SDL_SetTextureAlphaMod(tex, 255);
    }
}

void monkey(const isle2::Art &a, const MemoryView &v, bool lit)
{
    const bool behind = v.clip == toy::INTRO && v.t < CLAW_FRONT;
    const StillPoint p = still({v.x, v.y});
    if (behind) a.at(art::ClawIntroLoop + v.clip, p.x, p.y, 1, v.t, lit);
    a.at(v.clip, p.x, p.y, 1, v.t, lit);
    if (!behind) a.at(art::ClawIntroLoop + v.clip, p.x, p.y, 1, v.t, lit);
}

void notes(const isle2::Art &a, const MemoryView &v)
{
    constexpr int WANE = 25, BURST = 70; // memory/notes.rs
    for (const MemoryNote &n : v.notes)
    {
        if (!n.on) continue;
        const StillPoint p = still({n.x, n.y});
        if (n.age < WANE) a.at(art::NoteLoop, p.x, p.y, 1, (n.age + .9f) / 60); // el Animator ya corrio en su primer cuadro
        else if (n.age < BURST) a.at(art::NoteDeath, p.x, p.y, 1, (n.age - WANE) / 60.f);
        else a.at(art::NoteBurst, p.x, p.y, 1, (n.age - BURST) / 60.f);
    }
}
}

static MemoryView g_drawn;
MemoryView &dice_memory_drawn() { return g_drawn; } // platforms/psp/dice_memory_stage.h

// Aqui solo se decide el orden, el mismo de Unity: capas Background, Default, Enemies, Player, Projectiles, Effects y
// Foreground, y dentro de cada una su sortingOrder.
void draw_dice_memory(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    MemoryView &v = g_drawn;
    if (!dice_memory_view(&state, &v)) return;
    const float now = smooth(v, state);
    g_cam_x = v.cam_x + state.shake_x, g_cam_y = state.shake_y, g_cam_zoom = 1;
    still_camera();
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);

    isle2::Art backdrop{r, assets.isle2_bg, bg::clips, bg::frames, now};
    isle2::Art actors{r, assets.isle2, art::clips, art::frames, now};
    actors.hit_tint = true, actors.tint = FLASH;
#ifdef __PSP__ // sus hojas vienen en trozos
    backdrop.parts = bg::parts, backdrop.first = bg::first;
    actors.parts = art::parts, actors.first = art::first;
#endif

    static plane_art::Trail trail(PLANE);
    static PinkDots dots;
    trail.update(actors, state, v.plane, now);
    plane_art::Plane plane{actors, assets, state, v.plane, PLANE, trail};
#ifdef __PSP__
    using namespace dice_memory_plane;
    const auto atlas = [&](const auto &table, const SpriteFrame *cells) {
        return BlimpAtlas{assets.isle2, table, cells, int(sizeof table / sizeof *table)};
    };
    plane.main = atlas(main_clips, gu_mugman() ? mug_frames : main_frames);
    plane.extra = atlas(extra_clips, extra_frames);
    plane.parry = atlas(parry_clips, parry_frames);
#endif

    // Background
    layer(backdrop, FAR_WALL);
    layer(backdrop, GLASS);
    layer(backdrop, BOX);
    bars(backdrop, v);
    layer(backdrop, CARD_FRAME);
    layer(backdrop, BACK_PLUSH);

    // Default: cartas -10, puntos -9, balas del avion encogido 0 y peluches 20
    cards(actors, v, dots.update(v, now));
    plane.small_shots();
    layer(backdrop, MID_PLUSH);

    // Enemies
    monkey(actors, v, state.enemy.hit_flash > .083f && !v.dead);

    // Player
    plane.body();

    // Projectiles
    notes(actors, v);
    plane.shots();

    // Effects
    plane.effects();

    // Foreground
    layer(backdrop, FRONT_PLUSH);
}
