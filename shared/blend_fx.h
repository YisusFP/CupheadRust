#pragma once
// Mezclas de los shaders de Cuphead que SDL no trae, hechas con texturas de paso: el lavado de `HitFlash`
// (`Cuphead/SpriteBlendDynamic/Screen`, con el `_Amount` de cada `mat_boss_screen_NN`) y el overlay
// (`Cuphead/Sprites/OverlayBlend`, `mat_overlay_blend`). Las formulas salen de los shaders reconstruidos desde el DXBC de
// PC en `cuphead-unity-pruebas/Assets/Shader`: en el export normal vienen vacios.
// Solo PC: en PSP cada nivel sigue con `draw_hit_flash`. Si el render no admite mezclas a medida, `ready` da false.
#include <SDL.h>
#include <algorithm>
#ifndef __PSP__
namespace blend_fx
{
constexpr int SIDE = 1280; // el dibujo mas grande de los que destellan mide 987 x 1251

struct Kit
{
    SDL_Renderer *owner = nullptr;
    SDL_Texture *pass[3] = {};
    bool ok = false;
};

inline SDL_BlendMode mode(SDL_BlendFactor src, SDL_BlendFactor dst)
{
    return SDL_ComposeCustomBlendMode(src, dst, SDL_BLENDOPERATION_ADD, SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE,
                                      SDL_BLENDOPERATION_ADD);
}
inline SDL_BlendMode add() { return mode(SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE); }
inline SDL_BlendMode keep_alpha() { return mode(SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_SRC_ALPHA); }
inline SDL_BlendMode cut_alpha() { return mode(SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA); }
inline SDL_BlendMode cut_color() { return mode(SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR); }
inline SDL_BlendMode screen() { return mode(SDL_BLENDFACTOR_ONE_MINUS_DST_COLOR, SDL_BLENDFACTOR_ONE); }

inline Kit &kit(SDL_Renderer *r)
{
    static Kit k;
    if (k.owner == r) return k;
    k = Kit{};
    k.owner = r;
    k.ok = true;
    for (SDL_Texture *&t : k.pass)
    {
        t = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, SIDE, SIDE);
        k.ok = k.ok && t;
    }
    for (SDL_BlendMode m : {add(), keep_alpha(), cut_alpha(), cut_color(), screen()})
        k.ok = k.ok && SDL_SetTextureBlendMode(k.pass[0], m) == 0;
    return k;
}

inline bool ready(SDL_Renderer *r, const SDL_Rect &src) { return src.w + 2 <= SIDE && src.h + 2 <= SIDE && kit(r).ok; }

// Guarda y devuelve el destino y los ajustes de la textura.
struct Scope
{
    SDL_Renderer *r;
    SDL_Texture *tex, *target;
    SDL_BlendMode blend;
    Uint8 red, green, blue, alpha;
    float sx = 1, sy = 1;

    Scope(SDL_Renderer *r_, SDL_Texture *t) : r(r_), tex(t), target(SDL_GetRenderTarget(r_))
    {
        SDL_GetTextureBlendMode(t, &blend);
        SDL_GetTextureColorMod(t, &red, &green, &blue);
        SDL_GetTextureAlphaMod(t, &alpha);
        SDL_RenderGetScale(r, &sx, &sy);
    }
    // De vuelta a donde se estaba dibujando. El fondo de la tarjeta de derrota es una textura con su propia escala, y SDL
    // solo repone la de la ventana.
    void back() const
    {
        SDL_SetRenderTarget(r, target);
        if (target) SDL_RenderSetScale(r, sx, sy);
    }
    ~Scope()
    {
        SDL_SetTextureBlendMode(tex, blend);
        SDL_SetTextureColorMod(tex, red, green, blue);
        SDL_SetTextureAlphaMod(tex, alpha);
    }
    // Un borde de un pixel que no pinta nada (`edge`) evita que el filtro arrastre lo de al lado.
    void fill(SDL_Texture *to, const SDL_Rect &src, SDL_Color c, Uint8 edge) const
    {
        SDL_SetRenderTarget(r, to);
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
        const SDL_Rect all{0, 0, src.w + 2, src.h + 2}, cell{1, 1, src.w, src.h};
        SDL_SetRenderDrawColor(r, edge, edge, edge, 255);
        SDL_RenderFillRect(r, &all);
        SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
        SDL_RenderFillRect(r, &cell);
    }
    void put(SDL_Texture *from, const SDL_Rect *src, const SDL_Rect &size, SDL_BlendMode m) const
    {
        SDL_SetTextureBlendMode(from, m);
        const SDL_Rect dst{1, 1, size.w, size.h};
        SDL_RenderCopy(r, from, src, &dst);
    }
};

// Las hojas de paso llevan un pixel de margen: el mismo sitio en pantalla con `src` corrido.
inline void stamp(SDL_Renderer *r, SDL_Texture *t, const SDL_Rect &src, const SDL_FRect &dst, double angle,
                  const SDL_FPoint *pivot, SDL_RendererFlip flip, SDL_BlendMode m)
{
    SDL_SetTextureBlendMode(t, m);
    const SDL_Rect cell{1, 1, src.w, src.h};
    SDL_RenderCopyExF(r, t, &cell, &dst, angle, pivot, flip);
}

// El sprite entero con el destello encima: `c + amount * tint * (1 - c)`. Aclara la tinta negra y deja los blancos.
inline void hit_wash(SDL_Renderer *r, SDL_Texture *tex, const SDL_Rect &src, const SDL_FRect &dst, double angle,
                     const SDL_FPoint *pivot, SDL_RendererFlip flip, SDL_Color tint, float amount)
{
    const Kit &k = kit(r);
    const Scope s(r, tex);
    const auto part = [amount](Uint8 c) { return Uint8(c * amount + .5f); };
    const SDL_Color wash{part(tint.r), part(tint.g), part(tint.b), 255};
    SDL_SetTextureColorMod(tex, Uint8(s.red * (255 - wash.r) / 255), Uint8(s.green * (255 - wash.g) / 255),
                           Uint8(s.blue * (255 - wash.b) / 255));
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, pivot, flip);
    // la silueta del color del lavado, sumada
    SDL_SetTextureColorMod(tex, 255, 255, 255);
    s.fill(k.pass[0], src, wash, 0);
    s.put(tex, &src, {0, 0, src.w, src.h}, keep_alpha());
    s.back();
    stamp(r, k.pass[0], src, dst, angle, pivot, flip, add());
}

// Lo claro del sprite en `pass[1]`: `a * max(0, 2c - 1)`, a base de sumas e inversos (las unicas mezclas que D3D9, D3D11
// y OpenGL admiten por igual).
inline void lights(const Scope &s, const Kit &k, SDL_Texture *tex, const SDL_Rect &src)
{
    const SDL_Rect cell{0, 0, src.w, src.h}, inner{1, 1, src.w, src.h};
    const SDL_Color white{255, 255, 255, 255};
    SDL_SetTextureColorMod(tex, 255, 255, 255);
    // pass[1] = a (1 - c)
    s.fill(k.pass[1], src, white, 0);
    s.put(tex, &src, cell, cut_color());
    s.put(tex, &src, cell, keep_alpha());
    // pass[2] = min(1, 1 - a + 2a(1 - c)), y su inverso
    s.fill(k.pass[2], src, white, 255);
    s.put(tex, &src, cell, cut_alpha());
    s.put(k.pass[1], &inner, cell, add());
    s.put(k.pass[1], &inner, cell, add());
    s.fill(k.pass[1], src, white, 0);
    s.put(k.pass[2], &inner, cell, cut_color());
}

// El sprite con el destello de `Cuphead/SpriteBlendDynamic/Overlay` (`mat_boss_overlay_100`): por canal,
// `2ct + max(0, 2c - 1)(1 - 2t)`. Con el naranja de la mandibula del pirata lo claro arde y el azul desaparece.
inline void hit_overlay(SDL_Renderer *r, SDL_Texture *tex, const SDL_Rect &src, const SDL_FRect &dst, double angle,
                        const SDL_FPoint *pivot, SDL_RendererFlip flip, SDL_Color tint)
{
    const Kit &k = kit(r);
    const Scope s(r, tex);
    const auto low = [](Uint8 t) { return Uint8(std::min(255, 2 * t)); };
    const auto over = [](Uint8 t) { return Uint8(std::max(0, 2 * t - 255)); };
    const auto rest = [](Uint8 t) { return Uint8(std::max(0, 255 - 2 * t)); };
    const SDL_Rect cell{0, 0, src.w, src.h};
    lights(s, k, tex, src);
    // pass[0] = a * min(1, 2ct)
    s.fill(k.pass[0], src, {0, 0, 0, 255}, 0);
    SDL_SetTextureColorMod(tex, low(tint.r), low(tint.g), low(tint.b));
    s.put(tex, &src, cell, add());
    SDL_SetTextureColorMod(tex, over(tint.r), over(tint.g), over(tint.b));
    s.put(tex, &src, cell, add());
    s.put(tex, &src, cell, keep_alpha());
    s.back();
    SDL_SetTextureBlendMode(tex, cut_alpha());
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, pivot, flip);
    stamp(r, k.pass[0], src, dst, angle, pivot, flip, add());
    SDL_SetTextureColorMod(k.pass[1], rest(tint.r), rest(tint.g), rest(tint.b));
    stamp(r, k.pass[1], src, dst, angle, pivot, flip, add());
    SDL_SetTextureColorMod(k.pass[1], 255, 255, 255);
}

// Overlay contra lo que ya hay dibujado: primero multiplica por `2c` y luego aclara con `2c - 1`, cada uno con su tope y
// segun el alfa. Lo gris se queda igual, lo claro enciende y lo oscuro apaga.
inline void overlay(SDL_Renderer *r, SDL_Texture *tex, const SDL_Rect &src, const SDL_FRect &dst, double angle,
                    const SDL_FPoint *pivot, SDL_RendererFlip flip)
{
    const Kit &k = kit(r);
    const Scope s(r, tex);
    const SDL_Rect cell{0, 0, src.w, src.h};
    lights(s, k, tex, src);
    // pass[0] = min(1, 1 - a + 2ca)
    s.fill(k.pass[0], src, {255, 255, 255, 255}, 255);
    s.put(tex, &src, cell, cut_alpha());
    s.put(tex, &src, cell, SDL_BLENDMODE_ADD);
    s.put(tex, &src, cell, SDL_BLENDMODE_ADD);
    s.back();
    stamp(r, k.pass[0], src, dst, angle, pivot, flip, SDL_BLENDMODE_MOD);
    stamp(r, k.pass[1], src, dst, angle, pivot, flip, screen());
}
}
#endif
