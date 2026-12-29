// Que suena en cada cuadro de Hopus Pocus: sale de comparar su vista con la del cuadro anterior.
// Los avisos son los eventos de sus .anim y los `AudioManager.Play` de DicePalaceRabbitLevel{Rabbit,Magic}.cs, comprobados con
// los sonidos de las trazas trace_dicepalacerabbit_*_av.jsonl.
#pragma once
#include "palace_audio.h"

namespace dice_rabbit_audio
{
// `primero`: no hay cuadro anterior (`antes` esta en cero).
inline palace_audio::Sounds listen(const RabbitView &antes, const RabbitView &ahora, bool primero)
{
    using namespace palace_sfx::rabbit;
    using namespace dice_rabbit;
    using palace_audio::rang;
    palace_audio::Sounds s;
    const RabbitPiece &fue = antes.pieces[0], &es = ahora.pieces[0]; // el conejo siempre va el primero

    s.cue(IntroContinue, rang(antes, ahora, cue::IntroContinue));
    s.cue(IdleRock, rang(antes, ahora, cue::IdleRock));
    s.cue(RabbitIdleVox, rang(antes, ahora, cue::IdleVox));
    s.cue(RabbitAttackStart, rang(antes, ahora, cue::AttackStart));
    s.loop(RabbitAttackLoop, es.state == boss::ATTACK);
    s.cue(RabbitAttackEnd, rang(antes, ahora, cue::AttackEnd));
    // Cada carta llama a `Play` por su cuenta: en Steam estos dos suenan nueve veces a la vez, y aqui una.
    s.cue(ProjectileMagicStart, rang(antes, ahora, cue::CardsAppear));
    s.cue(ProjectileLaser, rang(antes, ahora, cue::CardsLaunch));
    s.cue(ProjectileExplo, rang(antes, ahora, cue::RingBurst));

    // `SFX_StickTwirl`: el baston da vueltas mientras descansa.
    s.cue(StickTwirl, rang(antes, ahora, cue::StickTwirl));
    s.cut(StickTwirl, rang(antes, ahora, cue::AttackStart) || rang(antes, ahora, cue::Death));

    // El clip de la muerte se repite (74 cuadros a 24 por segundo; `t` no vuelve a cero) y en cada vuelta grita otra vez: en
    // las trazas 20261222_000017 y 000729, f45.
    constexpr float LAP = 74.f / 24.f;
    const bool again = !primero && es.state == boss::DEATH && fue.state == boss::DEATH && int(es.t / LAP) > int(fue.t / LAP);
    s.cue(RabbitDeath, rang(antes, ahora, cue::Death) || again);
    return s;
}
}
