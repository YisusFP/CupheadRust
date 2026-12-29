// Que suena en cada cuadro del tablero del Rey Dado y su pelea final: sale de comparar su vista con la del cuadro anterior.
// Fuentes: DicePalaceMainLevelKingDice.cs, DicePalaceMainLevelGameManager.cs y los eventos de sus .anim, comprobados con los
// sonidos de las trazas trace_dicepalacemain_*_av.jsonl.
// La musica (MUS_TheKingsCourt y MUS_KingDice) y la voz de READY? WALLOP! ya las ponen palace.cpp y audio_dispatch.cpp.
#pragma once
#include "palace_audio.h"
#include <algorithm>

namespace dice_rey_audio
{
// `kd_laugh_cr`: cada tanda de cartas arranca una corrutina que grita, espera a que se calle la voz y de 1 a 3,5 s mas, y
// repite mientras haya ataque. Nadie para a las anteriores: puede haber dos a la vez (001942 f5498 y f5540).
struct Laughs
{
    static constexpr int MOST = 4;
    enum Step : uint8_t { FREE, TALKS, WAITS };
    Step step[MOST] = {};
    float until[MOST] = {}; // segundo de la pelea en que vuelve a mirar
    float silent = 0;       // cuando se calla la ultima voz
    uint32_t dice = 0x9e3779b9u; // azar propio: el del nucleo no se toca
    int take = 0;

    bool talk(int i, float now)
    {
        constexpr float LENGTH[3] = {1.937f, 2.543f, 1.652f}; // `king_dice_attack_vox` 1 a 3, en el orden en que rotan
        take = (take + 1) % 3;
        silent = std::max(silent, now + LENGTH[take]);
        step[i] = TALKS;
        return true;
    }

    // Un cuadro. `true` = grita ahora.
    bool tick(float now, bool attacking, bool starts)
    {
        bool plays = false;
        for (int i = 0; i < MOST; ++i)
        {
            if (step[i] == TALKS && now >= silent)
            {
                dice ^= dice << 13, dice ^= dice >> 17, dice ^= dice << 5;
                until[i] = now + 1.f + 2.5f * float(dice % 1024u) / 1023.f;
                step[i] = WAITS;
            }
            else if (step[i] == WAITS && now >= until[i])
            {
                if (attacking) plays = talk(i, now);
                else step[i] = FREE;
            }
        }
        for (int i = 0; starts && i < MOST; ++i)
            if (step[i] == FREE)
            {
                plays = talk(i, now);
                break;
            }
        return plays;
    }

    void stop() { std::fill(step, step + MOST, FREE); }
};

struct Heard
{
    Laughs laughs;
    bool arms = false, march = false;    // `PlayLoop` de los brazos y del paso de las cartas
    bool returns = false, rolls = false; // la ficha vuelve a la salida, y se movio en el cuadro anterior
};

// `primero`: no hay cuadro anterior (`antes` esta en cero).
inline palace_audio::Sounds listen(const CourtView &antes, const CourtView &ahora, bool primero)
{
    using namespace palace_sfx::rey;
    using namespace dice_rey;
    using palace_audio::rang;
    static Heard heard;
    if (primero) heard = {};
    palace_audio::Sounds s;
    // El Rey Dado entro en `clip` o paso por su segundo `t`
    const auto passes = [&](int clip, float t) {
        return ahora.king == clip && ahora.king_t >= t && (antes.king != clip || antes.king_t < t);
    };
    // Al cargar la escena. El saludo (`PLAYED_INTRO_SFX`) solo en un palacio recien empezado: de un minijefe se vuelve con la
    // ficha ya fuera de la salida.
    s.cue(KingDiceIntro, primero && ahora.king == king::INTRO);
    s.cue(VoxIntro, primero && ahora.king == king::INTRO && ahora.moved == 0);
    // Tablero
    s.cue(KingDiceReveal, passes(king::REVEAL, .8333333f)); // `RevealSFX`
    s.cue(KingDiceEatScreen, passes(king::EAT, .5f / 60.f)); // `WaitForAnimationToStart`: un cuadro despues
    // La ficha suena al llegar a la casilla. El aviso `Counter` del nucleo va 7 cuadros despues, al acabar la espera de 0,1 s:
    // se usa que la ficha se pare, y de vuelta a la salida, que ya no se mueva.
    const bool rolls = ahora.marker_x != antes.marker_x || ahora.marker_y != antes.marker_y;
    if (rang(antes, ahora, cue::StartOver)) heard.returns = true;
    s.cue(CounterMove, !primero && ((antes.marker_moves && !ahora.marker_moves) || (heard.returns && heard.rolls && !rolls)));
    if (ahora.moved == 0) heard.returns = false;
    heard.rolls = rolls;
    s.cue(PopUp, rang(antes, ahora, cue::Heart));
    s.cue(VoxCurious, rang(antes, ahora, cue::Curious));
    s.cue(VoxLaugh, rang(antes, ahora, cue::Laugh));
    s.cue(VoxStartover, rang(antes, ahora, cue::StartOver));
    s.cut(VoxCurious, rang(antes, ahora, cue::Laugh) || rang(antes, ahora, cue::StartOver));
    // Pelea final. Las cartas (y su marcha) salen un cuadro despues de que acaba `Attack_Left` o `Attack_Right`
    s.cue(KingDiceTrans, ahora.battle && !antes.battle);
    const bool deals = ahora.king == king::ATTACK_LOOP && ahora.attacking && (ahora.king_t >= 1.f / 60.f || heard.march);
    if (!ahora.dead)
    {
        s.cue(KingDiceAttackVox, heard.laughs.tick(ahora.battle_t, ahora.attacking, deals && !heard.march));
        heard.arms = ahora.king == king::ATTACK || ahora.king == king::ATTACK_LOOP; // `AttackSFX` y `AttackSFXStop`
        heard.march = deals;
    }
    else heard.laughs.stop();
    // El K.O. para las corrutinas pero no los sonidos en bucle: los que iban siguen (001942 f6105)
    s.loop(KingDiceAttack, heard.arms);
    s.loop(KingDiceMarchLoop, heard.march);
    s.loop(KingDiceDeath, ahora.dead);
    s.cue(VoxDeath, rang(antes, ahora, cue::Death));
    return s;
}
}
