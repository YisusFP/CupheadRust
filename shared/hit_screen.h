#pragma once
// HitFlash de los jefes de la isla 1. El sprite usa mat_boss_screen_NN (Cuphead/SpriteBlendDynamic/Screen): negro en
// reposo y damageColor (0.603, 0.957, 1) al recibir el golpe, mezclado en modo pantalla al NN %. Aclara lo oscuro (la
// tinta negra queda gris azulada) y no quema lo claro: nuevo = c + k*color*(1 - c).
#include "atlas_types.h"
#include <SDL.h>

#ifdef __PSP__
void gu_repaint(SDL_Texture *tex, const PaletteTone *tone, float level); // platforms/psp/palette_tone.h
#endif

namespace hit_screen
{
// Todos llevan el mismo damageColor menos la luciernaga de Ranas, la unica con mat_boss_screen_90.
struct Color
{
    float r, g, b;
};
constexpr Color damage_color(int percent)
{
    return percent == 90 ? Color{0.7803922f, 0.9764706f, 1.0f} : Color{0.603f, 0.9574643f, 1.0f};
}

#ifdef __PSP__
// Un tono por cada decena de _Amount: palette_tone.h los distingue por su direccion.
constexpr PaletteTone tone(int percent)
{
    const Color c = damage_color(percent);
    const float k = percent * 0.01f, r = k * c.r, g = k * c.g, b = k * c.b;
    return {{{1 - r, 0, 0, 255 * r}, {0, 1 - g, 0, 255 * g}, {0, 0, 1 - b, 255 * b}}};
}
inline constexpr PaletteTone TONES[10] = {tone(0),  tone(10), tone(20), tone(30), tone(40),
                                          tone(50), tone(60), tone(70), tone(80), tone(90)};
#else
// La silueta blanca del cuadro en un lienzo auxiliar: SDL no puede pintar de un color liso con el alfa de una textura.
inline SDL_Texture *silhouette(SDL_Renderer *r, SDL_Texture *tex, const SDL_Rect &src)
{
    static SDL_Renderer *owner = nullptr;
    static SDL_Texture *layer = nullptr;
    static int lw = 0, lh = 0;
    static bool missing = false;
    if (owner != r)
        owner = r, layer = nullptr, lw = lh = 0, missing = false;
    if (missing)
        return nullptr;
    if (src.w > lw || src.h > lh)
    {
        if (layer)
            SDL_DestroyTexture(layer);
        lw = (SDL_max(lw, src.w) + 255) & ~255;
        lh = (SDL_max(lh, src.h) + 255) & ~255;
        layer = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, lw, lh);
        // lo que hay en pantalla + silueta*(1 - pantalla)
        if (!layer || SDL_SetTextureBlendMode(layer, SDL_ComposeCustomBlendMode(
                SDL_BLENDFACTOR_ONE_MINUS_DST_COLOR, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD,
                SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD)) != 0)
        {
            missing = true;
            return nullptr;
        }
    }
    SDL_Texture *before = SDL_GetRenderTarget(r);
    float sx, sy;
    SDL_Rect view;
    SDL_BlendMode old;
    Uint8 cr, cg, cb, ca;
    SDL_RenderGetScale(r, &sx, &sy);
    SDL_RenderGetViewport(r, &view);
    SDL_GetTextureBlendMode(tex, &old);
    SDL_GetRenderDrawColor(r, &cr, &cg, &cb, &ca);
    // fondo blanco * alfa del cuadro
    const bool ok = SDL_SetTextureBlendMode(tex, SDL_ComposeCustomBlendMode(
                        SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_SRC_ALPHA, SDL_BLENDOPERATION_ADD,
                        SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD)) == 0 &&
                    SDL_SetRenderTarget(r, layer) == 0;
    if (ok)
    {
        const SDL_Rect all = {0, 0, src.w, src.h};
        SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
        SDL_RenderClear(r);
        SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
        SDL_RenderFillRect(r, &all);
        SDL_RenderCopy(r, tex, &src, &all);
        SDL_SetRenderTarget(r, before);
        if (before)
        {
            SDL_RenderSetScale(r, sx, sy);
            SDL_RenderSetViewport(r, &view);
        }
    }
    missing = !ok;
    SDL_SetTextureBlendMode(tex, old);
    SDL_SetRenderDrawColor(r, cr, cg, cb, ca);
    return ok ? layer : nullptr;
}
#endif
} // namespace hit_screen

// Sobre el mismo cuadro recien dibujado; `percent` es el _Amount de su material (mat_boss_screen_NN).
inline void draw_hit_screen(SDL_Renderer *r, SDL_Texture *tex, const SDL_Rect &src, const SDL_FRect &dst, double angle,
                            SDL_RendererFlip flip, const SDL_FPoint *pivot, int percent)
{
#ifdef __PSP__
    // La hoja lleva paleta: basta repintarla y volver a dibujar encima.
    const PaletteTone *old = tex->tone;
    const float level = tex->tone_level;
    gu_repaint(tex, &hit_screen::TONES[percent / 10 % 10], 1.0f);
    SDL_RenderCopyExF(r, tex, &src, &dst, (float)angle, pivot, flip);
    gu_repaint(tex, old, level);
#else
    const float k = percent * 0.01f;
    const hit_screen::Color c = hit_screen::damage_color(percent);
    if (SDL_Texture *white = hit_screen::silhouette(r, tex, src))
    {
        const SDL_Rect all = {0, 0, src.w, src.h};
        SDL_SetTextureColorMod(white, (Uint8)(255 * k * c.r), (Uint8)(255 * k * c.g), (Uint8)(255 * k * c.b));
        SDL_RenderCopyExF(r, white, &all, &dst, angle, pivot, flip);
        return;
    }
    // Sin mezclas a medida (dibujo por software): se suma, como antes, mas suave.
    SDL_BlendMode blend;
    Uint8 alpha;
    SDL_GetTextureBlendMode(tex, &blend);
    SDL_GetTextureAlphaMod(tex, &alpha);
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
    SDL_SetTextureColorMod(tex, (Uint8)(255 * c.r), (Uint8)(255 * c.g), (Uint8)(255 * c.b));
    SDL_SetTextureAlphaMod(tex, (Uint8)(alpha * k));
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, pivot, flip);
    SDL_SetTextureColorMod(tex, 255, 255, 255);
    SDL_SetTextureAlphaMod(tex, alpha);
    SDL_SetTextureBlendMode(tex, blend);
#endif
}
