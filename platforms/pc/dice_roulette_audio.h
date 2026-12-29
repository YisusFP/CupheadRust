// Que suena en cada cuadro de Pirouletta: sale de comparar su vista con la del cuadro anterior. Los avisos los cuenta el nucleo
// donde estan los `AudioManager` de DicePalaceRouletteLevelRoulette.cs y DicePalaceRouletteLevelMarble.cs.
#pragma once
#include "palace_audio.h"

namespace dice_roulette_audio
{
// `primero`: no hay cuadro anterior (`antes` esta en cero).
inline palace_audio::Sounds listen(const RouletteView &antes, const RouletteView &ahora, bool)
{
    using namespace palace_sfx::roulette;
    using namespace dice_roulette;
    const auto rang = [&](int which) { return palace_audio::rang(antes, ahora, which); };
    palace_audio::Sounds s;
    s.cue(RouletteIntro, rang(cue::Intro));
    s.cue(RouletteTravel, rang(cue::Travel));
    s.cue(RouletteAttackStart, rang(cue::AttackStart));
    s.cue(RouletteBallsStart, rang(cue::BallsStart));
    s.cue(RouletteBallsEnd, rang(cue::BallsEnd));
    s.cue(RouletteAttackEnd, rang(cue::AttackEnd));
    s.cue(RouletteBallsSplat, rang(cue::Splat));
    s.cue(RouletteDeath, rang(cue::Death));
    // Los dos bucles van de `BallsStart` a su aviso de fin. Si ella cae a mitad de las canicas nadie los corta: `StartDeath`
    // para las corrutinas, no los sonidos. Si cae el jugador, el mezclador los calla (`Snapshots.Death`).
    const auto until = [&](int end) { return !ahora.player_down && ahora.cues[cue::BallsStart] != ahora.cues[end]; };
    s.loop(RouletteAttackLoop, until(cue::AttackEnd));
    s.loop(RouletteBallsShootLoop, until(cue::BallsEnd));
    return s;
}
}
