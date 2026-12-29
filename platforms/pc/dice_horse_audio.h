// Que suena en cada cuadro de Phear Lap: sale de comparar su vista con la del cuadro anterior.
// Los del avion (`View::plane`) ya suenan: salen de audio_dispatch.cpp, como con Hilda.
#pragma once
#include "palace_audio.h"

namespace dice_horse_audio
{
// `primero`: no hay cuadro anterior (`antes` esta en cero).
inline palace_audio::Sounds listen(const HorseView &antes, const HorseView &ahora, bool primero)
{
    using namespace palace_sfx::horse;
    using namespace dice_horse;
    using palace_audio::rang;
    palace_audio::Sounds s;
    if (primero) return s; // los avisos solo suben: aun no ha sonado ninguno
    s.cue(FlyingHorseIntro, rang(antes, ahora, cue::Intro));
    s.cue(HorseVox, rang(antes, ahora, cue::Vox)); // evento `AttackVox`
    s.cue(DiceHorseTrot, rang(antes, ahora, cue::Trot)); // evento `TrotSFX`
    s.cue(FlyingHorseAttack, rang(antes, ahora, cue::Attack));
    // En Steam cada una de las ocho herraduras lo toca, todas en el mismo cuadro; aqui suena una toma por estallido.
    s.cue(ProjectileExplo, rang(antes, ahora, cue::Burst));
    s.cue(DiceHorseDeath, rang(antes, ahora, cue::Death));
    // PlayLoop: hasta salir del nivel. Se oye tambien durante `KNOCKOUT!`: `AudioListener.pause` no calla a los sonidos del
    // AudioManager (`Source.Init` les pone `ignoreListenerPause`).
    s.loop(FlyingHorseDeathLoop, ahora.dead);
    return s;
}
}
