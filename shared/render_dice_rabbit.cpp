// Hopus Pocus (LEVEL_DICE_RABBIT). Escenario, actores y orden de dibujo, el mismo de Unity: capas Background, Default,
// Enemies, Player, Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder. Sitios y capas de
// `scene_level_dice_palace_rabbit` y sus prefabs; tiempos de sus controladores y de `DicePalaceRabbitLevel*.cs`.
#include "render_palace.h"
#include "render_isle2.h"
#include "dice_rabbit_art.h"
#include "still_grid.h"

namespace
{
using namespace dice_rabbit;

// Segundos que ya lleva la escena cuando empieza la introduccion del port (`MINI_LEAD` en dice_palace/mod.rs).
constexpr float LEAD = 3.525f - 1.9f - .9166667f;
constexpr float TAU = 6.2831853f;
// Lo que el Animator de cada uno va por delante o por detras del reloj del nucleo, en cuadros de 1/60: con esto coinciden mas
// sprites con las trazas dicepalacerabbit_20261221_235938 y 20261222_000657 (el polvo nace con su primer paso ya dado).
constexpr float RABBIT_PHASE = -.25f, ORB_PHASE = .1f, CARD_PHASE = .6f, DUST_PHASE = 1.1f;

// `ParallaxLayer` (Comparative): se corre con la camara, sacudidas incluidas, en esta proporcion. El dibujo va centrado.
struct Layer
{
    int clip;
    float x, y, shift;
};
constexpr Layer BEHIND[] = {
    {dice_rabbit_bg::Back, .56f, 58.75f, 0},           {dice_rabbit_bg::Fog, 163.56f, -100.25f, -.14f},
    {dice_rabbit_bg::Rose, 191.56f, -261.f, -.15f},    {dice_rabbit_bg::Cards, -65.44f, -105.25f, -.18f},
    {dice_rabbit_bg::Roses, 2.56f, -91.25f, -.2f},     {dice_rabbit_bg::Ground, 15.f, -246.f, -.3f},
    {dice_rabbit_bg::Banners, 29.96f, 200.f, -.25f},
};
constexpr Layer YELLOW = {dice_rabbit_bg::Yellow, 108.56f, 93.75f, -.27f}, BLUE = {dice_rabbit_bg::Blue, -73.44f, -16.f, .28f};
constexpr Layer SKULL = {dice_rabbit_bg::Skull, 15.21f, -246.f, -.3f}, FLOWERS = {dice_rabbit_bg::Flowers, 501.21f, -317.82f, -.35f};

// `SlimeLevelLightRay`: espera `hold`, cambia en `fade` y vuelta a empezar al reves.
float spotlight(float clock, float hold, float fade, bool on)
{
    const float half = hold + fade, t = std::fmod(clock, 2 * half), u = std::fmod(t, half);
    const float gone = u < hold ? 0 : (u - hold) / fade;
    return on == (t < half) ? 1 - gone : gone;
}

// `DicePalaceRabbitLevelForegroundFog`: baja hasta la mitad en 2,5 s, ahi se queda otros 2,5, y vuelve a subir igual.
float mist(float clock)
{
    const float t = std::fmod(clock, 10.f);
    return t < 5 ? std::max(.5f, 1 - t / 5) : std::min(1.f, .5f + (t - 5) / 5);
}

struct Stage
{
    isle2::Art art;
    float clock; // segundos desde que cargo la escena

    void layer(const Layer &l, float alpha = 1) const
    {
        SDL_Texture *tex = art.pages[art.frame(l.clip, 0, true).page].tex;
        if (!tex || alpha <= 0) return;
        const float x = l.x + g_cam_x * l.shift, y = l.y + g_cam_y * l.shift;
#ifdef __PSP__ // sus hojas ya cuentan desde el centro; lo que se apaga va en una sola. La niebla del frente nunca se para.
        const StillPoint p = l.clip == dice_rabbit_bg::Mist ? StillPoint{x, y} : still({x, y});
        SDL_SetTextureAlphaMod(tex, Uint8(255 * alpha + .5f));
        art.at(l.clip, p.x, p.y, 1, 0);
#else
        SDL_SetTextureAlphaMod(tex, Uint8(255 * alpha + .5f));
        if (l.clip == dice_rabbit_bg::Skull) art.at(l.clip, x, y, 1, 0); // el unico con el pivote fuera del centro
        else art.center(l.clip, x, y);
#endif
        SDL_SetTextureAlphaMod(tex, 255);
    }

    void behind() const
    {
        for (const Layer &l : BEHIND) layer(l);
        layer(YELLOW, spotlight(clock, .3f, .6f, false));
        layer(BLUE, spotlight(clock, .2f, .4f, true));
    }

    void front() const
    {
        layer(SKULL);
        layer(FLOWERS);
        const float turn = std::fmod(2 * clock, TAU); // alrededor de `Fog_Pivot`; sin parallax
        layer({dice_rabbit_bg::Mist, -430.79f - 5 * std::sin(turn), -224.82f + 5 * std::cos(turn), 0}, mist(clock));
    }
};

// Entre dos cuadros de la simulacion: cada pieza se mezcla con la misma del cuadro anterior. Reloj, camara, jugador y balas ya
// vienen mezclados en `s` (render_interpolate_gamestate).
void smooth(RabbitView &v, const GameState &s)
{
    const GameState *prev = g_prev_game_state;
    RabbitView was;
    if (!prev || prev->level_id != s.level_id || prev->world_time > s.world_time || !dice_rabbit_view(prev, &was)) return;
    const float k = g_render_alpha;
    int seen[piece::Dust + 1] = {};
    for (int i = 0; i < v.n_pieces; ++i)
    {
        RabbitPiece &p = v.pieces[i];
        int nth = seen[p.kind]++;
        for (int j = 0; j < was.n_pieces; ++j)
        {
            const RabbitPiece &q = was.pieces[j];
            if (q.kind != p.kind) continue;
            // las cartas se reconocen por su columna (una parreada deja hueco) y las calaveras, por su turno
            if (p.kind == piece::Card ? std::abs(q.x - p.x) > 20 : nth-- > 0) continue;
            if (q.t <= p.t && q.state == p.state && q.alt == p.alt) p.t = q.t + (p.t - q.t) * k;
            if (q.alpha <= p.alpha) p.alpha = q.alpha + (p.alpha - q.alpha) * k;
            p.x = render_lerp_pos(q.x, p.x, k, 60), p.y = render_lerp_pos(q.y, p.y, k, 60);
            break;
        }
    }
}

struct Cast
{
    isle2::Art art;
    const GameState &s;
    const RabbitView &v;
    float clock;

    // `phase`, en cuadros de 1/60 (ver arriba).
    void draw(int clip, float x, float y, float t, float phase = 0, bool flash = false, float angle = 0, float sx = 1) const
    {
        art.at(clip, x, y, sx, std::max(0.f, t + phase / 60), flash, angle);
    }

    void faded(int clip, const RabbitPiece &p, float t, float phase) const
    {
        SDL_Texture *tex = art.pages[art.frame(clip, t + phase / 60, true).page].tex;
        if (!tex) return;
        SDL_SetTextureAlphaMod(tex, Uint8(255 * std::min(1.f, p.alpha) + .5f));
        draw(clip, p.x, p.y, t, phase, false, -p.angle);
        SDL_SetTextureAlphaMod(tex, 255);
    }

    template <class F> void each(uint8_t kind, F f) const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == kind) f(v.pieces[i]);
    }

    // Capa Default: la tapa (su dibujo cae en medio pixel) y la mano que asoma por detras de la chistera.
    void platform() const
    {
        each(piece::Platform, [&](const RabbitPiece &p) { draw(dice_rabbit_art::Platform, p.x, p.y - .5f, clock); });
    }
    void hand() const
    {
        each(piece::Rabbit, [&](const RabbitPiece &p) {
            const StillPoint at = still({p.x, p.y});
            if (p.state == boss::INTRO_CONTINUE) draw(dice_rabbit_art::HandContinue, at.x, at.y, p.t, RABBIT_PHASE);
            if (p.state == boss::IDLE_START) draw(dice_rabbit_art::HandIdle, at.x, at.y, p.t, RABBIT_PHASE);
        });
    }

    // `HitFlash`: con cada golpe y, ya caido, con cada explosion (LevelBossDeathExploder.go_cr).
    bool lit() const
    {
        if (!v.dead) return v.hit_flash > .083f;
        for (const Vfx &fx : s.vfx)
            if (fx.active && fx.kind == VFX_BOSS_EXPLO && fx.anim_time < .0416f) return true;
        return false;
    }

    // Capa Enemies. Los clips van en el orden de `boss`; la chistera suelta solo se ve en la presentacion.
    void rabbit() const
    {
        static_assert(int(dice_rabbit_art::Death) == int(boss::DEATH), "los clips del conejo van en el orden del nucleo");
        each(piece::Rabbit, [&](const RabbitPiece &p) {
            const bool hat = p.state <= boss::INTRO_CONTINUE;
            const StillPoint at = still({p.x, p.y});
            if (hat) draw(dice_rabbit_art::HatBack, at.x, at.y, clock);
            draw(p.state, at.x, at.y, p.t, RABBIT_PHASE, lit());
            if (hat) draw(dice_rabbit_art::HatFront, at.x, at.y, clock);
        });
    }

    // Capa Projectiles.
    void orbs() const
    {
        each(piece::Orb, [&](const RabbitPiece &p) {
            faded(p.state ? dice_rabbit_art::OrbGold : dice_rabbit_art::OrbBlue, p, p.t, ORB_PHASE);
        });
    }
    void cards() const
    {
        each(piece::Card, [&](const RabbitPiece &p) {
            const int clip = dice_rabbit_art::Spade + 2 * p.state + p.alt;
            const SpriteAnimDef &a = art.clips[clip];
            faded(clip, p, p.t + (p.half ? a.count / a.fps / 2 : 0), CARD_PHASE); // `CycleOffset`
        });
    }

    // Capa Effects: `Effect.randomMirrorX`, con un azar propio que no cambia mientras dura.
    void dust() const
    {
        each(piece::Dust, [&](const RabbitPiece &p) {
            const uint32_t h = (uint32_t(v.cues[cue::RingBurst]) * 0x9e3779b9u) ^ (uint32_t(int(p.x * 8)) * 0x85ebca6bu);
            draw(dice_rabbit_art::Dust, p.x, p.y, p.t, DUST_PHASE, false, 0, (h ^ h >> 15) & 1 ? -1.f : 1.f);
        });
    }
};
}

void draw_dice_rabbit(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    still_camera();
    RabbitView v;
    if (!dice_rabbit_view(&s, &v)) return;
    smooth(v, s);
    const float clock = LEAD + s.world_time;

    isle2::Art art{r, assets.isle2, dice_rabbit_art::clips, dice_rabbit_art::frames, clock};
    art.hit_tint = true;
    isle2::Art scenery{r, assets.isle2_bg, dice_rabbit_bg::clips, dice_rabbit_bg::frames, clock};
#ifdef __PSP__ // sus hojas vienen en trozos
    art.parts = dice_rabbit_art::parts, art.first = dice_rabbit_art::first;
    scenery.parts = dice_rabbit_bg::parts, scenery.first = dice_rabbit_bg::first;
#endif
    const Stage stage{scenery, clock};
    const Cast cast{art, s, v, clock};

    // Background
    stage.behind();
    // Default
    cast.platform();
    draw_player_shadow(r, s, assets.cuphead);
    cast.hand();
    // Enemies
    cast.rabbit();
    // Player
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);
    // Projectiles
    cast.orbs();
    cast.cards();
    draw_bullets(r, s, assets.cuphead);
    // Effects
    cast.dust();
    draw_vfx(r, s, assets, false);
    // Foreground
    stage.front();
}
