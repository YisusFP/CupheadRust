// Que suena en cada cuadro de Mr. Chimes: sale de comparar su vista con la del cuadro anterior.
// Claves y tiempos: DicePalaceFlyingMemoryLevelStuffedToy.cs y los eventos de sus .anim, comprobados con los sonidos de
// trace_dicepalaceflyingmemory_20261222_*_av.jsonl. Los del avion (`View::plane`) salen de audio_dispatch.cpp.
#pragma once
#include "palace_audio.h"

namespace dice_memory_audio
{
// El ultimo dato es si no hay cuadro anterior; entonces `antes` esta en cero.
inline palace_audio::Sounds listen(const MemoryView &antes, const MemoryView &ahora, bool)
{
    using namespace palace_sfx::memory;
    using namespace dice_memory;
    using palace_audio::rang;
    constexpr float GRUNT = .125f; // `SFXVOXAngryAnim`, en el clip `Intro`
    palace_audio::Sounds s;
    s.cue(MemoryMonkeyIntro, rang(antes, ahora, cue::Intro));
    s.cue(MemoryMonkeyOpenToClose, rang(antes, ahora, cue::Clatter));
    s.cue(MemoryMonkeyOpenAttack, rang(antes, ahora, cue::Attack));
    s.cue(MemoryMonkeyAttackEnd, rang(antes, ahora, cue::AttackEnd));
    s.cue(VoxAnticipation, rang(antes, ahora, cue::Anticipation));
    // al despertar, el nucleo avisa cuando empieza el clip
    const bool waking = ahora.clip == boss::INTRO, was_waking = antes.clip == boss::INTRO;
    s.cue(VoxAngry, waking ? ahora.t >= GRUNT && was_waking && antes.t < GRUNT : rang(antes, ahora, cue::Angry));
    // `KNOCKOUT!` calla todo (`AudioListener.pause`): el reloj de `Death` no arranca hasta que se quita. La grua no se para
    // al morir: sigue sonando debajo
    const bool hushed = ahora.dead && ahora.t <= 0;
    s.loop(MemoryMonkeyCraneMovement, ahora.crane && !hushed);
    s.loop(MemoryMonkeyShake, ahora.shaking);
    s.loop(MemoryMonkeyDeath, ahora.dead && !hushed);
    return s;
}
}
