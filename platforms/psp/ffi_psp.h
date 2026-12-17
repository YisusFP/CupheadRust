#pragma once
#include "../../shared/ffi_core.h"

extern "C" {
void psp_core_init(GameState *state, uint32_t seed);
void psp_core_update(GameState *state, const InputState *input, float dt);
}
