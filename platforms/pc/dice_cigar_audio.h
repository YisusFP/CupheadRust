// Que suena en cada cuadro de Mr. Wheezy: sale de comparar su vista con la del cuadro anterior.
// Los avisos los cuenta el nucleo (`dice_cigar::cue`); las claves, de DicePalaceCigarLevelCigar.cs. Comprobado con los `sfx` de
// las trazas trace_dicepalacecigar_*_av.jsonl, que empiezan en `WALLOP!`: lo de la entrada sale solo del C#.
#pragma once
#include "palace_audio.h"

namespace dice_cigar_audio
{
// `primero`: no hay cuadro anterior (`antes` esta en cero).
inline palace_audio::Sounds listen(const CigarView &antes, const CigarView &ahora, bool primero)
{
    using namespace palace_sfx::cigar;
    using namespace dice_cigar;
    using palace_audio::rang;
    palace_audio::Sounds s;
    (void)primero;
    const auto suena = [&](int key, int aviso) { s.cue(key, rang(antes, ahora, aviso)); };

    // Entrada: el mechero hasta `StopIntroLoop`. En la escena va a volumen 0: tampoco se oye en el original
    s.loop(CigarIntroStartLoop, !ahora.dead && !ahora.cues[cue::IntroLoopEnd]);
    suena(CigarVoxIntro, cue::VoiceIntro);
    suena(CigarAttack, cue::Attack);
    suena(CigarTeleport, cue::Teleport);
    suena(CigarVoxPreTeleport, cue::VoiceTeleport);
    // De `SwitchSides` a `finish_teleport_cr`. Si cae a la mitad nadie lo para: `OnDeath` corta la corrutina
    s.loop(CigarTeleportWarningLoop, ahora.cues[cue::WarningLoop] != ahora.cues[cue::Appear]);
    suena(CigarTeleportEnd, cue::Appear);
    suena(CigarVoxWarning, cue::Appear);
    suena(CigarDeath, cue::Death);
    suena(CigarVoxDeath, cue::Death);
    suena(CigarDeathEnd, cue::DeathEnd);
    return s;
}
}
