// Que suena en cada cuadro de Chips Bettigan: sale de comparar su vista con la del cuadro anterior. Los avisos los cuenta el
// nucleo donde estan los eventos de los .anim y los `AudioManager` de DicePalaceChipsLevelChips.cs.
#pragma once
#include "palace_audio.h"

namespace dice_chips_audio
{
// `primero`: no hay cuadro anterior (`antes` esta en cero).
inline palace_audio::Sounds listen(const ChipsView &antes, const ChipsView &ahora, bool)
{
    using namespace palace_sfx::chips;
    using namespace dice_chips;
    const auto rang = [&](int which) { return palace_audio::rang(antes, ahora, which); };
    palace_audio::Sounds s;
    s.cue(ChipsIntro, rang(cue::Intro));
    s.cue(VoxIntro, rang(cue::Intro));
    s.cue(ChipsBounce, rang(cue::Bounce));
    s.cue(ChipsExpand, rang(cue::Expand));
    s.cue(ChipsShoot, rang(cue::Shoot));
    s.cue(ChipsRetract, rang(cue::Retract));
    s.cue(VoxIdle, rang(cue::Expand) || rang(cue::Retract));
    s.cue(VoxDie, rang(cue::Death));
    s.loop(ChipsSpinLoop, ahora.spinning);
    s.loop(ChipsDeath, ahora.dead); // en la escena su AudioSource esta a volumen 0: en Steam tampoco se oye
    return s;
}
}
