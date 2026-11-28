#include "worldmap.h"
#include "atlas_text.h"
#include "render_end.h"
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
    const float bw = 71.7f * scale, bh = 51.0f * scale;
    const SDL_FRect back = {cx - bw * 0.5f, cy - bh * 0.5f, bw, bh};
    SDL_RenderCopyF(r, assets.bubble[frame].tex, nullptr, &back);
    if (assets.bubble_stem.tex)
    {
        const float s = 28.0f * scale;
        const SDL_FRect stem = {cx - s * 0.5f, cy + bh * 0.5f - 6.0f * scale, s, s};
        SDL_RenderCopyF(r, assets.bubble_stem.tex, nullptr, &stem);
    }
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 30, 30, 33, 255);
    const SDL_FRect key = {cx - 20.0f * scale, cy - 14.0f * scale, 40.0f * scale, 28.0f * scale};
    SDL_RenderFillRectF(r, &key);
    if (assets.entry_font_pages[0].tex && scale > 0.6f)
    {
        const SDL_Color white = {240, 240, 240, 255};
        draw_text(r, assets.entry_font_pages, "Z", FONT_VOGUE_START, cx, cy + 8.0f * scale, 0.55f * scale, white, true);
    }
}
