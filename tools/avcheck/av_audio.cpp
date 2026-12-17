// Sonidos del port con nombres de Steam: replica las ramas de Hilda Berg de dispatch_tick_audio (main.cpp)
// por cuadro: BlimpView.sfx/loops (bits 0..26 = BLIMP_SFX), encoger/expandir, motor, super (beam_start,
// tic-tac, explosion), bucle de disparo y GameState.sfx_flags (clips de pack_veggies_audio.py) con la
// campana/voz/sting del K.O. "+x" = PlayOneShot, "+L:x" = PlayLoop, "-x" = Stop (igual que AvCapture).
#include "ffi_core.h"
#include "blimp_sfx_table.h"
#include "av.h"
#include "av_tables_gen.h"

namespace
{
// GameState.sfx_flags -> clip de Unity del banco general (sound_bank.cpp / pack_veggies_audio.py).
struct FlagName
{
    uint32_t bit;
    const char *name;
};
const FlagName STATE_SFX[] = {
    {SFX_JUMP, "player_jump"},
    {SFX_DASH, "player_dash"},
    {SFX_PARRY, "player_parry"},
    {SFX_HIT, "player_hit"},
    {SFX_EX_FIRE, "player_ex_forward_ground"},
    {SFX_EX_HIT, "player_weapon_peashoot_ex_impact"},
    {SFX_PARRY_FULL, "player_parry_power_up_full"},
    {SFX_LAND, "player_land_ground"},
    {SFX_PARRY_POWER, "player_parry_power_up_hit"},
    {SFX_BOSS_EXPLO, "level_knockout_boom"},
    {SFX_PLAYER_DEATH, "player_death"},
};
}

void av_audio_step(AvAudio &a, const GameState &state, uint32_t flags, uint32_t bflags, uint32_t pflags, float dt,
                   std::vector<std::string> &out)
{
    BlimpView bv{};
    uint32_t bloops = 0;
    bool shrunk = false, engine = false, shooting = false;
    uint8_t super_phase = 0;
    if (blimp_view(&state, &bv))
    {
        bloops = bv.loops;
        shrunk = (bv.plane_flags & 1) != 0;
        // PlanePlayerAudioController: PlayLoop en Start y nunca Stop (ni con el K.O. ni al morir).
        engine = true;
        super_phase = bv.super_phase;
        shooting = (bv.ploops & 1) != 0;
    }
    if (!a.started)
    {
        a.started = true;
        a.engine = engine; // ya sonaba antes de Level.Started: Steam no graba su PlayLoop
    }
    const bool tick = super_phase == 2;

    for (const FlagName &f : STATE_SFX)
        if (flags & f.bit)
            out.push_back(std::string("+") + f.name);
    if (flags & SFX_KNOCKOUT)
        out.push_back("+level_announcer_knockout_bell");
    if (flags & SFX_DAMAGE_CRACK)
    {
        const int hb = state.hp + 1;
        const int level = (hb >= 4) ? 1 : (hb == 3) ? 2 : (hb == 2) ? 3 : 4;
        out.push_back("+player_damage_crack_level" + std::to_string(level));
    }
    for (int k = 0; k < 27; ++k)
    {
        const uint32_t bit = 1u << k;
        const std::string name = AV_BLIMP_SFX[k];
        if ((bflags & bit) && !(bloops & bit) && BLIMP_SFX[k].count > 0)
            out.push_back("+" + name);
        if ((bloops & bit) && !(a.loops & bit) && BLIMP_SFX[k].count > 0)
            out.push_back("+L:" + name);
        else if (!(bloops & bit) && (a.loops & bit))
            out.push_back("-" + name);
    }
    a.loops = bloops;
    if (shrunk != a.shrunk)
        out.push_back(std::string("+") + AV_BLIMP_SFX[shrunk ? 28 : 30]);
    a.shrunk = shrunk;
    if (engine && !a.engine)
        out.push_back(std::string("+L:") + AV_BLIMP_PLANE_SFX[BLIMP_PLANE_ENGINE]);
    else if (!engine && a.engine)
        out.push_back(std::string("-") + AV_BLIMP_PLANE_SFX[BLIMP_PLANE_ENGINE]);
    a.engine = engine;
    if (super_phase == 1 && a.super_phase == 0)
        out.push_back(std::string("+") + AV_BLIMP_PLANE_SFX[BLIMP_PLANE_SUPER_START]);
    if (tick && !a.tick)
        out.push_back(std::string("+L:") + AV_BLIMP_PLANE_SFX[BLIMP_PLANE_TICKTOCK]);
    else if (!tick && a.tick)
        out.push_back(std::string("-") + AV_BLIMP_PLANE_SFX[BLIMP_PLANE_TICKTOCK]);
    if (super_phase == 3 && a.super_phase == 2)
        out.push_back(std::string("+") + AV_BLIMP_PLANE_SFX[BLIMP_PLANE_BOMB_EXPLOSION]);
    a.tick = tick;
    a.super_phase = super_phase;

    // Bits de BlimpView.psfx = filas de BLIMP_PLAYER_SFX (core/src/plane/sfx.rs).
    for (int k = 0; k < BLIMP_PLAYER_COUNT; ++k)
        if ((pflags & (1u << k)) && BLIMP_PLAYER_SFX[k].count > 0)
            out.push_back(std::string("+") + AV_BLIMP_PLAYER_SFX[k]);
    // PlaneWeaponPeashot.fireBasic (PlayLoop) / WeaponManager.StopSound (Stop + fire_loop_end).
    if (shooting != a.shooting)
    {
        if (shooting)
            out.push_back(std::string("+L:") + AV_BLIMP_PLANE_SFX[BLIMP_PLANE_FIRE_LOOP]);
        else
        {
            out.push_back(std::string("-") + AV_BLIMP_PLANE_SFX[BLIMP_PLANE_FIRE_LOOP]);
            out.push_back(std::string("+") + AV_BLIMP_PLANE_SFX[BLIMP_PLANE_FIRE_END]);
        }
        a.shooting = shooting;
    }
    // Level.knockoutSFX_cr: voz con la campana o al marcarse level_won; sting 1.4 s despues.
    if (!a.ko && (state.level_won || (flags & SFX_KNOCKOUT)))
    {
        a.ko = true;
        a.ko_timer = 0.0f;
        out.push_back("+level_announcer_knockout");
    }
    if (a.ko && !a.sting)
    {
        a.ko_timer += dt;
        if (a.ko_timer >= 1.4f)
        {
            a.sting = true;
            out.push_back("+level_boss_defeat_sting");
        }
    }
}
