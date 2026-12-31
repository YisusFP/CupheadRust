#pragma once
#include "../../shared/ffi_core.h"

// Los niveles de las Islas 2 y 3 que ya tienen hojas y sonido de PSP.
constexpr bool isle2_boss(unsigned level){return level==LEVEL_CLOWN || level==LEVEL_BARONESS || level==LEVEL_DJIMMI || level==LEVEL_WALLY || level==LEVEL_GRIM || level==LEVEL_BEE || level==LEVEL_PIRATE || level==LEVEL_MOUSE || level==LEVEL_MERMAID || level==LEVEL_ROBOT || level==LEVEL_SALLY || level==LEVEL_TRAIN || level==LEVEL_CIRCUS || level==LEVEL_FUNHOUSE || level==LEVEL_MOUNTAIN || level==LEVEL_HARBOUR || level==LEVEL_KING_DICE || level==LEVEL_DICE_BOOZE || level==LEVEL_DICE_CHIPS || level==LEVEL_DICE_CIGAR || level==LEVEL_DICE_DOMINO || level==LEVEL_DICE_RABBIT || level==LEVEL_DICE_HORSE || level==LEVEL_DICE_MEMORY || level==LEVEL_DICE_ROULETTE || level==LEVEL_DICE_EIGHT_BALL;}
// Los run and gun: letreros, monedas y salida propios.
constexpr bool run_and_gun(unsigned level){return level==LEVEL_FOREST || level==LEVEL_TREE || level==LEVEL_CIRCUS || level==LEVEL_FUNHOUSE || level==LEVEL_MOUNTAIN || level==LEVEL_HARBOUR;}
// Los que se pelean en avion: el avion y sus sonidos van en las hojas y el banco del jefe, tambien los de Mugman.
constexpr bool plane_boss(unsigned level){return level==LEVEL_DJIMMI || level==LEVEL_WALLY || level==LEVEL_MERMAID || level==LEVEL_ROBOT || level==LEVEL_DICE_HORSE || level==LEVEL_DICE_MEMORY;}

extern "C" {
void psp_core_init(GameState *state, uint32_t seed);
void psp_core_update(GameState *state, const InputState *input, float dt);
}
