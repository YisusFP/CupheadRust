#include "worldmap.h"
#include "atlas_text.h"
#include "render_end.h"
#include <cstdio>

void worldmap_draw_entry_prompt(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets,
                                    bool cleared, uint8_t grade, bool spanish)
{
    const uint8_t entry = map_entry_at(&ms);
    if (entry == 0 || !assets.entry_font_pages[0].tex)
        return;

    const SDL_Rect card = {456, 610, 368, 82};
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 33, 25, 19, 232);
    SDL_RenderFillRect(r, &card);
    SDL_SetRenderDrawColor(r, 223, 194, 143, 255);
    SDL_RenderDrawRect(r, &card);

    const SDL_Color cream = {248, 232, 198, 255};
    const SDL_Color gold = {248, 208, 125, 255};
    draw_text(r, assets.entry_font_pages, entry == MAP_ENTRY_SLIME ? "RUSE OF AN OOZE" : "THE ROOT PACK", FONT_VOGUE_START, 640.0f, 643.0f, 1.0f, cream, true);

    char prompt[72];
    if (grade != 0)
        std::snprintf(prompt, sizeof(prompt), spanish ? "Z / ENTER - JUGAR   NOTA %s" : "Z / ENTER - PLAY   BEST %s",
                      level_grade_name(grade));
    else if (cleared)
        std::snprintf(prompt, sizeof(prompt), "%s",
                      spanish ? "Z / ENTER - JUGAR   SUPERADO" : "Z / ENTER - PLAY   CLEARED");
    else
        std::snprintf(prompt, sizeof(prompt), "%s", spanish ? "Z / ENTER - ENTRAR" : "Z / ENTER - ENTER");
    draw_text(r, assets.entry_font_pages, prompt, FONT_VOGUE_START, 640.0f, 673.0f, 0.69f, gold, true);
}
