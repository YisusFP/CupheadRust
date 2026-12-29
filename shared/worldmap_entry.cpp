#include "worldmap.h"
#include "atlas_text.h"
#include "render_end.h"
#include "end_atlas.h"
#include <algorithm>
#include <cmath>

// MapUIInteractionDialogue: burbuja negra con el boton de aceptar sobre el jugador.
// Medidas del prefab Map_UI_Interaction_Dialogue: fondo 71.7x51, tecla 40x28 (color 1E1E21);
// aparece con easeOutSine en 0.3 s (AbstractUIInteractionDialogue.OpenTween).
void worldmap_draw_entry_prompt(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, uint16_t gates)
{
    static float open_t = 0.0f;
    static Uint32 last_ticks = 0;
    const Uint32 now = SDL_GetTicks();
    float dt = last_ticks ? (float)(now - last_ticks) / 1000.0f : 0.0f;
    last_ticks = now;
    if (dt > 0.1f)
        dt = 0.1f;
    if (ms.world_time < 0.05f)
        open_t = 0.0f;

    const bool in_range = worldmap_entry_at(ms) != 0 || map_npc_at(&ms, gates) != 0;
    open_t += (in_range ? dt : -dt) / 0.3f;
    open_t = open_t < 0.0f ? 0.0f : (open_t > 1.0f ? 1.0f : open_t);
    if (open_t <= 0.0f || !assets.glyph_box.tex)
        return;

    const float scale = std::sin(open_t * 1.5707963f);
    const float zoom = worldmap_zoom(ms); // la burbuja sigue al jugador, pero no se achica con el mapa
    const float sx = (ms.x - ms.cam_x) * MAP_PX_PER_UNIT * zoom + 640.0f;
    const float sy = 360.0f - (ms.y - ms.cam_y) * MAP_PX_PER_UNIT * zoom;
    const float cx = sx;
    const float cy = sy - 105.0f * zoom;

    // Map_UI_Interaction_Dialogue.prefab (PC):
    // Back usa world_map_PC_glyph_box (42x51, caja visible 42x41) + world_map_PC_glyph_tail (42x51).
    const float bw = 42.0f * scale, bh = 51.0f * scale;
    const float box_h = 41.0f * scale;
    const float left = cx - bw * 0.5f, topy = cy - bh * 0.5f;

    {
        const SDL_Rect src = {0, 0, assets.glyph_box.w, 41};
        const SDL_FRect dst = {left, topy, bw, box_h};
        SDL_RenderCopyF(r, assets.glyph_box.tex, &src, &dst);
    }
    if (assets.glyph_tail.tex)
    {
        const float tw = (float)assets.glyph_tail.w * scale;
        const float th = (float)assets.glyph_tail.h * scale;
        const SDL_FRect tail = {cx - tw * 0.5f, topy, tw, th};
        SDL_RenderCopyF(r, assets.glyph_tail.tex, nullptr, &tail);
    }
    // Glifo de la tecla de aceptar: circulo blanco con la letra en CupheadVogue-ExtraBold 22pt.
    if (assets.glyph_circle.tex && scale > 0.3f)
    {
        const float gcx = cx + 0.4f * scale;
        const float gcy = topy + 20.5f * scale;
        const float d = 28.0f * scale;
        const SDL_FRect g = {gcx - d * 0.5f, gcy - d * 0.5f, d, d};
        SDL_RenderCopyF(r, assets.glyph_circle.tex, nullptr, &g);
        if (scale > 0.6f)
        {
            const SDL_Color dark = {30, 30, 33, 255};
            bmf_draw_text(r, assets.fonts, BMF_VOGUE_EXTRABOLD, "Z", gcx, gcy, 22.0f * scale, dark, true);
        }
    }
}
