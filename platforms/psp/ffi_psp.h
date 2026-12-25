#pragma once
#include "../../shared/ffi_core.h"

// Los jefes de la Isla 2 que ya tienen hojas y sonido de PSP.
constexpr bool isle2_boss(unsigned level){return level==LEVEL_CLOWN || level==LEVEL_BARONESS || level==LEVEL_DJIMMI || level==LEVEL_GRIM;}

extern "C" {
void psp_core_init(GameState *state, uint32_t seed);
void psp_core_update(GameState *state, const InputState *input, float dt);
}
