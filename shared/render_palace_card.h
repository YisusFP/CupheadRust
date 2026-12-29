// Tarjetas de derrota del palacio del Rey Dado: cada una en su render_dice_<nombre>_card.h. Las diez van sin marcas en la
// linea de progreso: ninguna `Timeline` del palacio trae eventos.
#pragma once
#include "render_dice_rey_card.h"
#include "render_dice_booze_card.h"
#include "render_dice_chips_card.h"
#include "render_dice_cigar_card.h"
#include "render_dice_domino_card.h"
#include "render_dice_eightball_card.h"
#include "render_dice_horse_card.h"
#include "render_dice_memory_card.h"
#include "render_dice_rabbit_card.h"
#include "render_dice_roulette_card.h"

inline int palace_death_card(SDL_Renderer *r, const Assets &assets, const GameState &state, float cx, float cy, float scale,
                             double angle, const char **q1, const char **q2)
{
    switch (state.level_id)
    {
    case LEVEL_KING_DICE: dice_rey_card(r, assets, state, cx, cy, scale, angle, q1, q2); break;
    case LEVEL_DICE_BOOZE: dice_booze_card(r, assets, state, cx, cy, scale, angle, q1, q2); break;
    case LEVEL_DICE_CHIPS: dice_chips_card(r, assets, state, cx, cy, scale, angle, q1, q2); break;
    case LEVEL_DICE_CIGAR: dice_cigar_card(r, assets, state, cx, cy, scale, angle, q1, q2); break;
    case LEVEL_DICE_DOMINO: dice_domino_card(r, assets, state, cx, cy, scale, angle, q1, q2); break;
    case LEVEL_DICE_EIGHT_BALL: dice_eightball_card(r, assets, state, cx, cy, scale, angle, q1, q2); break;
    case LEVEL_DICE_HORSE: dice_horse_card(r, assets, state, cx, cy, scale, angle, q1, q2); break;
    case LEVEL_DICE_MEMORY: dice_memory_card(r, assets, state, cx, cy, scale, angle, q1, q2); break;
    case LEVEL_DICE_RABBIT: dice_rabbit_card(r, assets, state, cx, cy, scale, angle, q1, q2); break;
    case LEVEL_DICE_ROULETTE: dice_roulette_card(r, assets, state, cx, cy, scale, angle, q1, q2); break;
    default: break;
    }
    return 0;
}
