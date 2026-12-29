// Que suena en cada cuadro de Tipsy Troop: sale de comparar su vista con la del cuadro anterior. Fuentes:
// DicePalaceBoozeLevel{Decanter,Martini,Tumbler,Olive}.cs, comprobado con los sonidos de trace_dicepalacebooze_*_av.jsonl.
// `booze_olive_pimento_death` esta en la escena, pero nadie la pide en el original.
#pragma once
#include "palace_audio.h"

namespace dice_booze_audio
{
// `primero`: no hay cuadro anterior (`antes` esta en cero).
inline palace_audio::Sounds listen(const BoozeView &antes, const BoozeView &ahora, bool primero)
{
    using namespace palace_sfx::booze;
    using namespace dice_booze;
    using palace_audio::rang;
    palace_audio::Sounds s;
    // `LevelInit` de cada bebida, al cargar la escena
    const auto wakes = [&](int who) { return primero && ahora.pieces[who].state == drink::INTRO; };
    s.cue(BoozeDecanterIntro, wakes(0));
    s.cue(BoozeMartiniIntro, wakes(1));
    s.cue(BoozeTumblerIntro, wakes(2));
    s.cue(BoozeDecanterAttack, rang(antes, ahora, cue::DecanterAttack));
    s.cue(BoozeDecanterSprayDown, rang(antes, ahora, cue::DecanterSpray));
    s.cue(BoozeMartiniAttack, rang(antes, ahora, cue::MartiniAttack));
    s.cue(MartiniDeathVox, rang(antes, ahora, cue::MartiniDeath));
    s.cue(BoozeTumblerAttack, rang(antes, ahora, cue::TumblerAttack));
    s.cue(BoozeTumblerAttackSpray, rang(antes, ahora, cue::TumblerSpray));
    s.cue(TumblerDeathVox, rang(antes, ahora, cue::TumblerDeath));
    s.cue(BoozeOliveAttack, rang(antes, ahora, cue::OliveAttack));
    // Al ganar, `OnWinEvent` llama a `OnDeath` de todas las aceitunas, tambien de las que no estan en el aire
    s.cue(BoozeOliveDeath, rang(antes, ahora, cue::OliveDeath) || (ahora.dead && !antes.dead));
    return s;
}
}
