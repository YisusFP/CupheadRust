// Que suena en cada cuadro de Mangosteen: sale de comparar su vista con la del cuadro anterior. Comprobado con los sonidos de
// las trazas trace_dicepalaceeightball_20261222_{000843,001607}_av.jsonl.
#pragma once
#include "palace_audio.h"

namespace dice_eightball_audio
{
// `primero`: no hay cuadro anterior (`antes` esta en cero).
inline palace_audio::Sounds listen(const EightBallView &antes, const EightBallView &ahora, bool primero)
{
    using namespace palace_sfx::eightball;
    using namespace dice_eightball;
    using palace_audio::rang;
    palace_audio::Sounds s;
    // Evento `IntroSFX`, en el primer cuadro de `Intro`. `cue::Awake` (`dice_palace_eight_ball_intro`) no suena: el
    // AudioManager de la escena no tiene esa clave.
    s.cue(EightBallEightIntro, ahora.clip == boss::INTRO && (primero || antes.clip != boss::INTRO));
    s.cue(EightBallAttackStart, rang(antes, ahora, cue::AttackStart));
    s.cue(EightBallEightAttackFire, rang(antes, ahora, cue::Fire));
    s.cue(EightBallAttackEnd, rang(antes, ahora, cue::AttackEnd));
    s.loop(EightBallAttackDeathLoop, ahora.dead); // `PlayLoop`: hasta que se va la escena
    return s;
}
}
