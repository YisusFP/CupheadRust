#pragma once
#include "ffi_core.h"
#include "menu_profile.h"

// Modo 1 HP / No-Hit. Se elige al crear la partida y no cambia despues. Aqui solo estan las reglas: no dibuja,
// no lee la tarjeta y no guarda. La plataforma pregunta y aplica.
enum ChallengeMode : uint8_t
{
    CHALLENGE_OFF = 0,
    CHALLENGE_BOSS = 1, // una vida por pelea; se reintenta sin limite
    CHALLENGE_ISLE = 2, // al morir se repite la isla desde que se llego a ella
    CHALLENGE_RUN = 3,  // al morir contra un jefe, la partida empieza de cero
    CHALLENGE_MODES = 4,
};

enum class ChallengeFight : uint8_t
{
    Exempt,   // casa del dado, mausoleo, tutorial de avion y niveles propios
    Boss,
    RunAndGun,
};

enum class ChallengeDeath : uint8_t
{
    Retry,        // nada se pierde
    BackToIsle,   // punto de control de la isla
    BackToStart,  // partida desde cero
};

ChallengeFight challenge_fight(uint8_t level_id);
// Si a este nivel se entra con una sola vida.
bool challenge_one_hp(uint8_t mode, uint8_t level_id);
// Lo que cuesta morir aqui.
ChallengeDeath challenge_death(const ChallengeSlot &c, uint8_t level_id);

// Partida nueva en la ranura. Tambien sirve para borrarla (CHALLENGE_OFF).
void challenge_begin(ChallengeSlot &c, uint8_t mode);
// Al llegar a una isla, ya con la posicion de entrada puesta. Solo la primera vez que se llega a cada una.
bool challenge_reach_isle(ChallengeSlot &c, const SlotProgress &p);
// Aplica challenge_death a la partida. Despues hay que recolocar el mapa y guardar.
ChallengeDeath challenge_apply_death(ChallengeSlot &c, SaveSlot &slot, SlotProgress &p, uint8_t level_id);

const char *challenge_name(uint8_t mode, bool spanish);
// Aviso para la tarjeta de derrota; nullptr si la muerte no quita nada.
const char *challenge_death_notice(ChallengeDeath result, uint8_t world, bool spanish);
