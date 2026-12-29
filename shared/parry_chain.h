#pragma once
#include "ffi_core.h"

// PlayerStatsManager.ParriesThisJump: parries en un mismo salto. En avion no cuentan. Verdadero desde el cuarto, que es lo
// que espera el malabarista de la isla 2 (MapNPCJuggler). Se llama una vez por paso, con el jugador vivo.
inline bool parry_chain_step(const GameState &s)
{
    static uint8_t level = 0xFF, seen = 0, chain = 0;
    if (s.level_id != level || s.fight_time < 0.05f || s.parries_count < seen)
    {
        level = s.level_id;
        seen = s.parries_count;
        chain = 0;
    }
    if (game_plane_weapon(&s) >= 0)
        return false;
    if (s.parries_count > seen)
    {
        chain = static_cast<uint8_t>(chain + (s.parries_count - seen));
        seen = s.parries_count;
        return chain >= 4;
    }
    if (s.grounded)
        chain = 0;
    return false;
}
