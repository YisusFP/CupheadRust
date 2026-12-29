#include "render_palace.h"

namespace
{
using Draw = void (*)(SDL_Renderer *, const GameState &, const Assets &);

// En el orden de LEVEL_KING_DICE a LEVEL_DICE_ROULETTE.
constexpr Draw LEVELS[] = {
    draw_dice_rey,       draw_dice_booze, draw_dice_chips,  draw_dice_cigar,  draw_dice_domino,
    draw_dice_eightball, draw_dice_horse, draw_dice_memory, draw_dice_rabbit, draw_dice_roulette,
};
static_assert(sizeof(LEVELS) / sizeof(*LEVELS) == LEVEL_DICE_ROULETTE - LEVEL_KING_DICE + 1, "un dibujo por nivel");
}

void draw_palace_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    if (level_is_palace(state.level_id)) LEVELS[state.level_id - LEVEL_KING_DICE](r, state, assets);
}
