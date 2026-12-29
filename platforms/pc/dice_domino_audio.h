// Que suena en cada cuadro de Pip and Dot: sale de comparar su vista con la del cuadro anterior. Momentos de
// `DicePalaceDominoLevel{Domino,BouncyBall,Boomerang}.cs` y de los eventos de sus clips.
// `dice_palace_domino_boomerang_death` no se usa: esta en la escena, pero ningun script la pide.
#pragma once
#include "palace_audio.h"

namespace dice_domino_audio
{
// `primero`: no hay cuadro anterior (`antes` esta en cero).
inline palace_audio::Sounds listen(const DominoView &antes, const DominoView &ahora, bool primero)
{
    using namespace palace_sfx::domino;
    using namespace dice_domino;
    using palace_audio::rang;
    (void)primero;
    palace_audio::Sounds s;
    // La pareja. `OnDeath` pide su bucle en el K.O., pero la pausa de la tarjeta (`AudioListener.pause`) lo calla: mientras
    // dura, el clip se queda en su primer cuadro. `EndDeathLoop` lo corta a los 0,5417 s.
    s.loop(DominoIntroStartLoop, ahora.clip == pair::INTRO_START);
    s.cue(DominoIntro, rang(antes, ahora, cue::Intro));
    s.cue(SwingForward, rang(antes, ahora, cue::SwingForward));
    s.cue(SwingBack, rang(antes, ahora, cue::SwingBack));
    s.cue(DominoProjectileAttack, rang(antes, ahora, cue::BallAttack));
    s.cue(DominoBirdAttack, rang(antes, ahora, cue::BirdAttack));
    s.loop(DominoDeathStartLoop, ahora.clip == pair::DEATH_START && ahora.t > 1.5f / 60.f && ahora.t < .5417f);
    s.cue(DominoDeath, rang(antes, ahora, cue::Death));
    // La bola y el pajaro
    s.cue(DiceProjectileBounce, rang(antes, ahora, cue::Bounce));
    s.cue(DominoBirdDive, rang(antes, ahora, cue::BirdDive));
    s.cue(BirdBirdFlap, rang(antes, ahora, cue::BirdFlap));
    s.cue(DiceBirdDie, rang(antes, ahora, cue::BirdDeath));
    return s;
}
}
