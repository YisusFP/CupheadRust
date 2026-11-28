#include "worldmap.h"
#include "atlas_text.h"
#include "render_end.h"
#include "end_atlas.h"
#include <algorithm>
#include <cmath>

// MapUIInteractionDialogue: burbuja negra con el boton de aceptar sobre el jugador.
// Medidas del prefab Map_UI_Interaction_Dialogue: fondo 71.7x51, tecla 40x28 (color 1E1E21);
// aparece con easeOutSine en 0.3 s (AbstractUIInteractionDialogue.OpenTween).
void worldmap_draw_entry_prompt(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets)
{
    static float open_t = 0.0f;
    static Uint32 last_ticks = 0;
    const Uint32 now = SDL_GetTicks();
    float dt = last_ticks ? (float)(now - last_ticks) / 1000.0f : 0.0f;
    last_ticks = now;
    if (dt > 0.1f)
        dt = 0.1f;

    const bool in_range = map_entry_at(&ms) != 0;
    open_t += (in_range ? dt : -dt) / 0.3f;
    open_t = open_t < 0.0f ? 0.0f : (open_t > 1.0f ? 1.0f : open_t);
    if (open_t <= 0.0f || !assets.bubble[0].tex)
        return;

    const float scale = std::sin(open_t * 1.5707963f);
    const float sx = (ms.x - ms.cam_x) * MAP_PX_PER_UNIT + 640.0f;
    const float sy = 360.0f - (ms.y - ms.cam_y) * MAP_PX_PER_UNIT;
    const float cx = sx;
    const float cy = sy - 105.0f;

    const int frame = (int)(ms.world_time * 8.0f) & 3; // el fondo oscila entre 4 formas
    const float bw = 60.0f * scale, bh = 51.0f * scale; // AbstractUIInteractionDialogue.Init: glyph 40 + 10 + 10 de ancho, 40 + 11 de alto
    const float left = cx - bw * 0.5f, topy = cy - bh * 0.5f;

    // Fondo 9-slice (sprite 80x80 con esquinas redondeadas).
    {
        const float sb = 26.0f;
        const float db = std::min(22.0f * scale, bh * 0.5f - 0.5f);
        const float sx3[4] = {0.0f, sb, 80.0f - sb, 80.0f};
        const float dx3[4] = {left, left + db, left + bw - db, left + bw};
        const float dy3[4] = {topy, topy + db, topy + bh - db, topy + bh};
        for (int j = 0; j < 3; j++)
            for (int i = 0; i < 3; i++)
            {
                const SDL_Rect src = {(int)sx3[i], (int)sx3[j], (int)(sx3[i + 1] - sx3[i]), (int)(sx3[j + 1] - sx3[j])};
                const SDL_FRect dst = {dx3[i], dy3[j], dx3[i + 1] - dx3[i], dy3[j + 1] - dy3[j]};
                SDL_RenderCopyF(r, assets.bubble[frame].tex, &src, &dst);
            }
    }
    if (assets.bubble_stem.tex)
    {
        const float s = 20.0f * scale;
        const SDL_FRect stem = {cx - s * 0.5f, topy + bh - 7.0f * scale, s, s};
        SDL_RenderCopyF(r, assets.bubble_stem.tex, nullptr, &stem);
    }
    // Glifo de la tecla de aceptar: circulo blanco con la letra.
    if (assets.glyph_circle.tex && scale > 0.3f)
    {
        const float d = 28.0f * scale;
        const SDL_FRect g = {cx + 0.8f * scale - d * 0.5f, cy + 1.0f * scale - d * 0.5f, d, d}; // BGChar 28x28 en (0.8,-1)
        SDL_RenderCopyF(r, assets.glyph_circle.tex, nullptr, &g);
        if (assets.entry_font_pages[0].tex && scale > 0.6f)
        {
            const float cap = -(float)END_FRAMES[FONT_VOGUE_START + ('Z' - 32)].oy;
            const SDL_Color dark = {20, 20, 22, 255};
            const float zs = 15.0f / cap; // fuente Vogue Bold de 22 pt: mayuscula de ~15 px
            draw_text(r, assets.entry_font_pages, "Z", FONT_VOGUE_START, cx + 2.4f * scale,
                      cy + 1.0f * scale + cap * zs * scale * 0.5f, zs * scale, dark, true);
        }
    }
}
