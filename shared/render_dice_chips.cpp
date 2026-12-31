// Chips Bettigan (LEVEL_DICE_CHIPS) en PC: escenario, jefe y orden de dibujo, el de Unity: capas Background, Default, Enemies,
// Player, Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder. Sitios y clips: scene_level_dice_palace_chips
// y sus controladores (tools/pack_dice_chips_atlas.py).
#include "dice_chips_art.h"
#include "render_isle2.h"
#include "render_palace.h"

namespace
{
namespace art = dice_chips_art;
namespace bg = dice_chips_bg;
using namespace dice_chips;

// `CupheadLevelCamera.rotate_camera`: la camara se inclina sin(t / 2) grados. De los niveles del palacio solo la usa este.
#ifdef __PSP__
// Alli no sobra memoria para un lienzo: gira cada vertice.
class Tilt
{
    SDL_Renderer *r;

public:
    Tilt(SDL_Renderer *renderer, float deg) : r(renderer)
    {
        SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
        SDL_RenderClear(r);
        gu_tilt(r, deg);
    }
    ~Tilt() { gu_tilt(r, 0); }
    Tilt(const Tilt &) = delete;
    Tilt &operator=(const Tilt &) = delete;
};
#else
// Se dibuja en un lienzo un 5 % mayor que la pantalla y se gira al copiarlo, para que no asomen las esquinas. Dentro va todo a
// tamano real: la escala del lienzo deshace el zoom de la camara. Asi lo que llena "la pantalla" entera (el oscurecimiento de
// la super, 1280 x 720) tambien tapa el margen.
class Tilt
{
    static constexpr float SPARE = 1.05f;
    static constexpr int W = 1344, H = 756;
    SDL_Renderer *r;
    SDL_Texture *before, *layer;
    float sx = 1, sy = 1, degrees;

    static SDL_Texture *canvas(SDL_Renderer *r)
    {
        static SDL_Renderer *owner = nullptr;
        static SDL_Texture *tex = nullptr;
        if (owner != r)
        {
            tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, W, H);
            if (tex) SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_NONE);
            owner = r;
        }
        return tex;
    }

public:
    Tilt(SDL_Renderer *renderer, float deg)
        : r(renderer), before(SDL_GetRenderTarget(renderer)), layer(canvas(renderer)), degrees(deg)
    {
        SDL_RenderGetScale(r, &sx, &sy);
        if (layer && SDL_SetRenderTarget(r, layer) != 0) layer = nullptr; // sin lienzo: derecho, pero se ve
        if (layer)
        {
            SDL_RenderSetScale(r, SPARE, SPARE);
            g_cam_zoom = 1 / SPARE;
        }
        SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
        SDL_RenderClear(r);
    }
    ~Tilt()
    {
        if (!layer) return;
        g_cam_zoom = 1;
        SDL_SetRenderTarget(r, before);
        if (before) SDL_RenderSetScale(r, sx, sy); // el fondo borroso de la tarjeta de derrota trae su escala
        const SDL_FRect dst = {(1280 - W) / 2.f, (720 - H) / 2.f, float(W), float(H)};
        // la camara gira contra el reloj: lo que se ve, con el reloj, que es el giro positivo de SDL
        SDL_RenderCopyExF(r, layer, nullptr, &dst, degrees, nullptr, SDL_FLIP_NONE);
    }
    Tilt(const Tilt &) = delete;
    Tilt &operator=(const Tilt &) = delete;
};
#endif

// Entre dos cuadros de la simulacion, lo que se mueve va donde toca a esta altura del cuadro.
void smooth(ChipsView &v, const GameState &s)
{
    ChipsView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !dice_chips_view(g_prev_game_state, &was))
        return;
    if (v.scene_t <= was.scene_t || v.scene_t - was.scene_t > .05f) return; // un reintento
    const auto mix = [](float &value, float old) { value = render_lerp_pos(old, value, g_render_alpha, 60); };
    mix(v.scene_t, was.scene_t);
    if (v.flipped != was.flipped) return; // `FlipSprite` recoloca la pila de golpe
    if (v.clip == was.clip) mix(v.t, was.t);
    if (v.head_clip == was.head_clip) mix(v.head_t, was.head_t);
    if (v.hat_clip == was.hat_clip) mix(v.hat_t, was.hat_t);
    mix(v.body_x, was.body_x), mix(v.body_y, was.body_y);
    if (was.dead) mix(v.hat_x, was.hat_x), mix(v.hat_y, was.hat_y);
    for (size_t i = 0; i < DICE_CHIPS_STACK; ++i)
    {
        ChipPiece &chip = v.chips[i];
        const ChipPiece &old = was.chips[i];
        mix(chip.x, old.x), mix(chip.y, old.y), mix(chip.turn, old.turn);
    }
}

// Las curvas de opacidad del humo: entre dos claves de pendiente 0.
float ease(float t, float from, float to)
{
    const float u = std::max(0.f, std::min(1.f, (t - from) / (to - from)));
    return u * u * (3 - 2 * u);
}

struct Stage
{
    isle2::Art a;
    float t;

    void still(int clip, float x, float y, float angle = 0) const { a.at(clip, x, y, 1, 0, false, angle); }

    // Shader `Sprites/Blend Modes/Screen`: la hoja trae el color ya multiplicado por su alfa y aqui solo falta la opacidad.
    void screen(int clip, float x, float y, float time, float alpha) const
    {
        const Uint8 level = Uint8(255 * alpha + .5f);
#ifdef __PSP__ // sus hojas solo llevan humo, y un cuadro puede venir repartido en dos
        if (!level) return;
        const auto tone = [&](Uint8 v) {
            for (int i = bg::half_pages; i < bg::pages; ++i)
                if (SDL_Texture *page = a.pages[i].tex) SDL_SetTextureBlendMode(page, SDL_BLENDMODE_SCREEN), SDL_SetTextureColorMod(page, v, v, v);
        };
        isle2::Art smoke = a;
        smoke.lap = 0; // donde dos trozos se pisan, Screen aclara dos veces
        tone(level);
        smoke.at(clip, x, y, 1, time);
        tone(255);
#else
        SDL_Texture *tex = a.pages[a.frame(clip, time, true).page].tex;
        if (!tex || !level) return;
        static const SDL_BlendMode mode = SDL_ComposeCustomBlendMode(
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR, SDL_BLENDOPERATION_ADD,
            SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD);
        // sin mezclas a medida (render por software) se suma
        if (SDL_SetTextureBlendMode(tex, mode) != 0) SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
        SDL_SetTextureColorMod(tex, level, level, level);
        a.at(clip, x, y, 1, time);
        SDL_SetTextureColorMod(tex, 255, 255, 255);
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
#endif
    }

    // Dos capas del mismo humo, desfasadas: mientras una vuelve a empezar solo se ve la otra.
    float puff() const // anim_level_dice_palace_cigar_smoke: opacidad de `SmokeTop`
    {
        const float at = std::fmod(t, 71 / 12.f);
        return ease(at, 0, 3) - ease(at, 3, 70 / 12.f);
    }

    void behind() const
    {
        // `rotate_background_cr`: solo el fondo del todo
        still(bg::Far, -18.06f, 56.363f, -std::sin(t / 1.5f));
        still(bg::Main, -2.5277f, -5.6372f);
        const float at = std::fmod(t, 14.f), cigar = ease(at, 0, 17 / 12.f) - ease(at, 7, 100 / 12.f);
        screen(bg::Cigar, 153, 324.2f, t, cigar);
        screen(bg::Cigar2, 153, 324.2f, t, 1 - cigar);
        screen(bg::Smoke, -15, 0, t, puff());
    }

    void front() const
    {
        still(bg::Arm, 485, -172);
        still(bg::Pile, -279.53f, -339.64f);
        still(bg::Hands, -538, -319);
        screen(bg::Smoke2, -15, 0, t, 1 - puff()); // delante de todo: capa Foreground
    }
};

struct Cast
{
    isle2::Art a;
    const ChipsView &v;
    bool flash; // `HitFlash` de `Chip_1`: la cabeza y la pila entera

    float side() const { return v.flipped ? -1.f : 1.f; }

    // `MainLayer`, en la capa Default: la pila cerrada. Al cerrarse sale en el ultimo cuadro, ya volteada.
    void body() const
    {
        int clip = art::Idle;
        if (v.clip == pile::IDLE_2) clip = art::Bounce;
        else if (v.clip == pile::CLOSE) clip = art::CloseBody;
        else if (v.clip != pile::IDLE) return;
        a.at(clip, v.body_x, v.body_y, side(), v.t, flash);
    }

    void chips() const
    {
        if (v.clip == pile::INTRO) a.at(art::Intro, 464, 221, 1, v.t); // `Chips_Stack`: la mano los apila
        if (v.clip != pile::OPEN && v.clip != pile::CLOSE) return;
        const int first = v.clip == pile::OPEN ? art::Open1 : art::Close1;
        for (int i = int(DICE_CHIPS_STACK) - 1; i > 0; --i)
            a.at(first + i, v.chips[i].x, v.chips[i].y, 1, v.t, false, -v.chips[i].turn);

        const ChipPiece &top = v.chips[0];
        if (!v.dead)
        {
            a.at(first, top.x, top.y, 1, v.t, flash, -top.turn);
            return;
        }
        // `Death` copia en la cabeza el volteo de la pila; el sombrero cuelga de ella
        const int face = v.head_clip == head::LAID ? art::Laid : v.head_clip == head::CRASH ? art::Crash : art::Fall;
        a.at(face, top.x, top.y, side(), v.head_t, flash, -top.turn);
        const int brim = v.hat_clip == hat::FLOAT_END ? art::HatLand : v.hat_clip == hat::FLOAT ? art::HatFloat : art::HatStart;
        a.at(brim, v.hat_x, v.hat_y, side(), v.hat_t);
    }
};
}

void draw_dice_chips(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    ChipsView v;
    if (!dice_chips_view(&s, &v)) return;
    smooth(v, s);

    const Tilt tilt(r, std::sin(v.scene_t / 2));
    g_cam_x = s.cam_x + s.shake_x;
    g_cam_y = s.shake_y;
    isle2::Art actors{r, assets.isle2, art::clips, art::frames, v.scene_t};
    actors.hit_tint = true;
    actors.tint = {154, 244, 255, 160}; // `HitFlash.damageColor` de este nivel
    isle2::Art scenery{r, assets.isle2_bg, bg::clips, bg::frames, v.scene_t};
#ifdef __PSP__ // sus hojas vienen en trozos
    actors.parts = art::parts, actors.first = art::first, actors.lap = 1;
    scenery.parts = bg::parts, scenery.first = bg::first, scenery.lap = 1;
#endif
    const Stage stage{scenery, v.scene_t};
    const Cast cast{actors, v, v.hit_flash > .083f};

    // Background
    stage.behind();
    // Default
    draw_player_shadow(r, s, assets.cuphead);
    cast.body();
    // Enemies
    cast.chips();
    // Player
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);
    // Projectiles
    draw_bullets(r, s, assets.cuphead);
    // Effects
    draw_vfx(r, s, assets, false);
    // Foreground
    stage.front();
}
