// Ver weapon_sfx.h. Volumenes = m_Volume de cada AudioSource en Level_Audio.prefab.
#include "weapon_sfx.h"
#include <cstdio>

namespace
{
struct Set
{
    const char *file; // printf con %02d
    int count;
    float vol;
    uint32_t bit;
    SoundClip clips[16];
};

Set g_sets[] = {
    {"assets/audio/wsfx_bouncer_%02d.wav", 5, 0.32f, WSFX_BOUNCER, {}},
    {"assets/audio/wsfx_boomerang_%02d.wav", 10, 0.38f, WSFX_BOOMERANG, {}},
    {"assets/audio/wsfx_charge_start_%02d.wav", 5, 0.80f, WSFX_CHARGE_START, {}},
    {"assets/audio/wsfx_charge_ready_%02d.wav", 1, 0.80f, WSFX_CHARGE_READY, {}},
    {"assets/audio/wsfx_charge_small_%02d.wav", 5, 0.50f, WSFX_CHARGE_SMALL, {}},
    {"assets/audio/wsfx_charge_full_%02d.wav", 3, 0.70f, WSFX_CHARGE_FULL, {}},
    {"assets/audio/wsfx_charge_impact_%02d.wav", 3, 1.00f, WSFX_CHARGE_IMPACT, {}},
    {"assets/audio/wsfx_homing_start_%02d.wav", 5, 0.70f, WSFX_HOMING_START, {}},
    {"assets/audio/wsfx_homing_impact_%02d.wav", 6, 1.00f, WSFX_HOMING_IMPACT, {}},
    {"assets/audio/wsfx_spread_ex_%02d.wav", 5, 0.50f, WSFX_SPREAD_EX, {}},
    {"assets/audio/wsfx_bouncer_ex_%02d.wav", 3, 0.25f, WSFX_BOUNCER_EX_EXPLODE, {}},
    {"assets/audio/blp_shoot_hit_%02d.wav", 16, 0.18f, WSFX_SHOOT_HIT, {}},     // player_shoot_hit_cuphead
    {"assets/audio/blp_peashot_miss_%02d.wav", 1, 0.60f, WSFX_MISS, {}},        // player_weapon_peashot_miss
    {"assets/audio/sfx_ex_hit_%02d.wav", 3, 0.60f, WSFX_EX_IMPACT, {}},         // player_ex_impact_hit
};
const int SET_COUNT = (int)(sizeof(g_sets) / sizeof(g_sets[0]));
SoundClip g_spread_loop = {};
SoundClip g_homing_loop = {};
uint32_t g_pick = 0;
} // namespace

void weapon_sfx_load()
{
    char path[128];
    for (int s = 0; s < SET_COUNT; ++s)
        for (int i = 0; i < g_sets[s].count; ++i)
        {
            snprintf(path, sizeof(path), g_sets[s].file, i + 1);
            g_sets[s].clips[i] = load_wav(path);
        }
    g_spread_loop = load_wav("assets/audio/wsfx_spread_loop.wav");
    g_homing_loop = load_wav("assets/audio/wsfx_homing_loop.wav");
}

void weapon_sfx_free()
{
    for (int s = 0; s < SET_COUNT; ++s)
        for (int i = 0; i < g_sets[s].count; ++i)
            free_wav(&g_sets[s].clips[i]);
    free_wav(&g_spread_loop);
    free_wav(&g_homing_loop);
}

uint8_t weapon_sfx_active(const GameState &state)
{
    uint8_t w = state.weapon_slot == 1 ? state.weapon_secondary : state.weapon_primary;
    return w == WEAPON_NONE ? WEAPON_PEASHOT : w;
}

void weapon_sfx_play(AudioEngine &audio, uint32_t mask)
{
    for (int s = 0; s < SET_COUNT; ++s)
    {
        if (!(mask & g_sets[s].bit))
            continue;
        // AudioManager elige una toma al azar; rotamos para no repetir la misma dos veces seguidas
        const SoundClip &c = g_sets[s].clips[(g_pick++ * 7u) % (uint32_t)g_sets[s].count];
        if (c.data)
            audio_play_sfx_unlocked(&audio, &c, g_sets[s].vol * WEAPON_SFX_GAIN);
    }
}

const SoundClip *weapon_sfx_loop(const GameState &state, uint32_t mask, const SoundClip *peashot_loop, float *vol)
{
    if (mask & WSFX_LOOP_SPREAD)
    {
        *vol = 0.20f * WEAPON_SFX_GAIN;
        return &g_spread_loop;
    }
    if (mask & WSFX_LOOP_HOMING)
    {
        *vol = 0.75f * WEAPON_SFX_GAIN;
        return &g_homing_loop;
    }
    if (state.is_shooting && weapon_sfx_active(state) == WEAPON_PEASHOT)
    {
        *vol = 0.20f * WEAPON_SFX_GAIN;
        return peashot_loop;
    }
    return nullptr;
}
