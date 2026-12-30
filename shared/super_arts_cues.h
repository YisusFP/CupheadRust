#pragma once
// Sonido y tono de la musica de los Super Arts II y III, igual en PC y PSP. AbstractPlayerSuper.cs: ChangeBGMPitch(1.3,
// 1.5 s) al empezar y (1, 2 s) en EndSuper; PlayerSuperInvincible.cs no lo baja ahi (EndSuper(false)): va a 1.8 cuando
// empieza a parpadear y a 1 al acabar.
#include "ffi_core.h"

enum SuperArtsCue
{
    SUPER_CUE_CUP = 1,     // player_super_invincibility
    SUPER_CUE_GHOST = 2,   // player_super_ghost
    SUPER_CUE_RELEASE = 4, // player_super_ghost_voice y player_super_beam (super_cr)
};

struct SuperArtsCues
{
    uint8_t intro = 0;
    float fx_t = 0.0f;
    bool raised = false; // la musica no va a su tono
    // A donde va el tono en este paso y en cuantos segundos; 0: no cambia.
    float pitch = 1.0f, seconds = 0.0f;

    // Una vez por paso de simulacion. Devuelve los sonidos que empiezan.
    int step(const GameState &state)
    {
        constexpr float BLINK = 3.3f, GOLD_END = 4.63f; // invincibility_fx_cr
        SuperArtsView v;
        game_super_arts_view(&state, &v);
        int out = 0;
        seconds = 0.0f;
        if (v.intro && !intro)
        {
            out = v.intro == SUPER_INVINCIBLE ? SUPER_CUE_CUP : SUPER_CUE_GHOST;
            ramp(1.3f, 1.5f);
        }
        else if (intro == SUPER_GHOST && !v.intro && state.hp > 0)
        {
            out = SUPER_CUE_RELEASE;
            ramp(1.0f, 2.0f);
        }
        else if (raised && v.fx_t >= BLINK && fx_t < BLINK)
            ramp(1.8f, 1.5f);
        else if (raised && !v.intro && (state.hp <= 0 || v.fx_t <= 0.0f || v.fx_t >= GOLD_END))
            ramp(1.0f, 1.5f); // tambien Interrupt
        intro = v.intro;
        fx_t = v.fx_t;
        return out;
    }

private:
    void ramp(float to, float over)
    {
        pitch = to;
        seconds = over;
        raised = to != 1.0f;
    }
};
