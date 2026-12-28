#pragma once
// Requiere haber incluido antes menu_profile.h, worldmap.h y ffi_core.h (en PSP vienen de .isle/ via island.h).
#include "isle23_npc_dialogue.h"
#include <cstdio>

// Resultado al cerrar el dialogo con un NPC de las islas 2 o 3.
struct IsleNpcOutcome
{
    bool dirty;
    uint8_t notif;          // MAP_NOTIF_* o 0
    bool play_barbershop;   // reproducir bgm_barbershop.wav tras reunir al cuarteto
    bool music_changed;     // Ludwig / Wolfgang alternaron entre orquesta y piano
};

// Prepara locutor y lineas (sin asignaciones dinamicas: compatible con .isle en PSP).
inline bool isle_npc_open(uint8_t id, const SlotProgress &p, const char *&speaker,
                          const char *const *&lines, int &count,
                          char *dyn_buf, size_t dyn_cap, const char *dyn_ptrs[2])
{
    switch (id)
    {
    case MAP_NPC_CIRCUSGIRL:
    {
        const bool found = (p.npc_flags & NPC_FLAG_W2_SHORTCUT) != 0;
        speaker = "GINGER";
        lines = found ? GINGERBREAD_W2_POST : GINGERBREAD_W2_PRE;
        count = found ? 3 : 4;
        return true;
    }
    case MAP_NPC_QUARTET:
        speaker = "BARBERSHOP QUARTET";
        if (!(p.npc_flags & NPC_FLAG_W2_BARBER_FOUND))
        {
            lines = QUARTET_W2_LOST;
            count = 3;
        }
        else if (!(p.npc_flags & NPC_FLAG_W2_QUARTET_HEARD))
        {
            lines = QUARTET_W2_FOUND;
            count = 4;
        }
        else
        {
            lines = QUARTET_W2_REPEAT;
            count = 2;
        }
        return true;
    case MAP_NPC_LOSTBARBER:
        speaker = "BARBERSHOP QUARTET";
        lines = LOSTBARBER_W2;
        count = 4;
        return true;
    case MAP_NPC_SCHOLAR:
    {
        const bool talked = (p.npc_flags & NPC_FLAG_W2_QUADRATUS_SPOKEN) != 0;
        speaker = "LUCIEN";
        lines = talked ? SCHOLAR_W2_INTERACTED : SCHOLAR_W2_INTRO;
        count = talked ? 2 : 3;
        return true;
    }
    case MAP_NPC_QUADRATUS:
        speaker = "QUADRATUS";
        std::snprintf(dyn_buf, dyn_cap, QUADRATUS_W2_LINE2_FMT, (unsigned)p.death_count);
        dyn_ptrs[0] = QUADRATUS_W2_LINE1;
        dyn_ptrs[1] = dyn_buf;
        lines = dyn_ptrs;
        count = 2;
        return true;
    case MAP_NPC_JUGGLER:
        speaker = "JUGGLER";
        if (p.npc_flags & NPC_FLAG_W2_JUGGLER_COIN)
        {
            lines = JUGGLER_W2_DONE;
            count = 2;
        }
        else if (p.npc_flags & NPC_FLAG_W2_PARRY4)
        {
            lines = JUGGLER_W2_HIT;
            count = 4;
        }
        else
        {
            lines = JUGGLER_W2_PRE;
            count = 5;
        }
        return true;
    case MAP_NPC_CANTEEN_2:
    {
        const bool spoken = (p.npc_flags & NPC_FLAG_W2_CANTEEN_SPOKEN) != 0;
        speaker = "CANTEEN HUGHES";
        lines = spoken ? CANTEEN_W2_POST : CANTEEN_W2_PRE;
        count = spoken ? 4 : 5;
        return true;
    }
    case MAP_NPC_PIRATEGIRL:
        speaker = "PIRATE GIRL";
        lines = PIRATEGIRL_W3_INIT;
        count = 4;
        return true;
    case MAP_NPC_WOLFGANG:
        speaker = "WOLFGANG";
        if (p.npc_flags & NPC_FLAG_W3_MINIMALIST_UNLOCKED)
        {
            lines = WOLFGANG_W3_MINIMALIST;
            count = 2;
        }
        else if (p.music_chain >= 5)
        {
            lines = WOLFGANG_W3_CHAIN5;
            count = 2;
        }
        else if (p.music_chain >= 3)
        {
            lines = WOLFGANG_W3_CHAIN3;
            count = 3;
        }
        else
        {
            lines = WOLFGANG_W3_CHAIN1;
            count = 4;
        }
        return true;
    case MAP_NPC_LUDWIG:
        speaker = "LUDWIG";
        if ((p.npc_flags & NPC_FLAG_W3_MINIMALIST_UNLOCKED) || p.music_chain >= 6)
        {
            lines = LUDWIG_W3_CHAIN6;
            count = 3;
        }
        else if (p.music_chain >= 4)
        {
            lines = LUDWIG_W3_CHAIN4;
            count = 3;
        }
        else
        {
            lines = LUDWIG_W3_CHAIN2;
            count = 5;
        }
        return true;
    case MAP_NPC_PROFESSIONAL:
    {
        const int a_count = profile_a_minus_count(p);
        speaker = "SILVERWORTH";
        if (a_count >= 15)
        {
            lines = PROFESSIONAL_W3_UNLOCK;
            count = 2;
        }
        else if (a_count >= 10)
        {
            lines = PROFESSIONAL_W3_LT15;
            count = 4;
        }
        else if (a_count >= 5)
        {
            lines = PROFESSIONAL_W3_LT10;
            count = 4;
        }
        else
        {
            lines = PROFESSIONAL_W3_LT5;
            count = 5;
        }
        return true;
    }
    case MAP_NPC_PACIFIST:
    {
        const int p_count = profile_pacifist_count(p);
        speaker = "TURTLE";
        if (p_count >= 6)
        {
            lines = PACIFIST_W3_DONE;
            count = 3;
        }
        else if (p_count > 0)
        {
            lines = PACIFIST_W3_SOME;
            count = 3;
        }
        else
        {
            lines = PACIFIST_W3_INIT;
            count = 5;
        }
        return true;
    }
    default:
        return false;
    }
}

// Aplica recompensas y banderas al terminar de leer el dialogo del NPC.
inline IsleNpcOutcome isle_npc_finish(uint8_t id, SlotProgress &p)
{
    IsleNpcOutcome o = {};
    switch (id)
    {
    case MAP_NPC_CIRCUSGIRL:
        if ((p.npc_flags & NPC_FLAG_W2_SHORTCUT) && !(p.npc_flags & NPC_FLAG_W2_GINGER_COIN))
        {
            p.npc_flags |= NPC_FLAG_W2_GINGER_COIN;
            p.coins = static_cast<uint16_t>(p.coins + 1);
            o.dirty = true;
            o.notif = MAP_NOTIF_NPC_COIN;
        }
        break;
    case MAP_NPC_LOSTBARBER:
        if (!(p.npc_flags & NPC_FLAG_W2_BARBER_FOUND))
        {
            p.npc_flags |= NPC_FLAG_W2_BARBER_FOUND;
            o.dirty = true;
        }
        break;
    case MAP_NPC_QUARTET:
        if (p.npc_flags & NPC_FLAG_W2_BARBER_FOUND)
        {
            if (!(p.npc_flags & NPC_FLAG_W2_QUARTET_HEARD))
            {
                p.npc_flags |= NPC_FLAG_W2_QUARTET_HEARD;
                o.dirty = true;
            }
            o.play_barbershop = true;
        }
        break;
    case MAP_NPC_QUADRATUS:
        if (!(p.npc_flags & NPC_FLAG_W2_QUADRATUS_SPOKEN))
        {
            p.npc_flags |= NPC_FLAG_W2_QUADRATUS_SPOKEN;
            o.dirty = true;
        }
        break;
    case MAP_NPC_JUGGLER:
        if ((p.npc_flags & NPC_FLAG_W2_PARRY4) && !(p.npc_flags & NPC_FLAG_W2_JUGGLER_COIN))
        {
            p.npc_flags |= NPC_FLAG_W2_JUGGLER_COIN;
            p.coins = static_cast<uint16_t>(p.coins + 1);
            o.dirty = true;
            o.notif = MAP_NOTIF_NPC_COIN;
        }
        break;
    case MAP_NPC_CANTEEN_2:
        if (!(p.npc_flags & NPC_FLAG_W2_CANTEEN_SPOKEN))
        {
            p.npc_flags |= NPC_FLAG_W2_CANTEEN_SPOKEN;
            o.dirty = true;
        }
        if (!p.plane_bomb_unlocked)
        {
            p.plane_bomb_unlocked = true;
            o.dirty = true;
            o.notif = MAP_NOTIF_CANTEEN;
        }
        break;
    case MAP_NPC_WOLFGANG:
        if (p.npc_flags & NPC_FLAG_W3_MINIMALIST_UNLOCKED)
        {
            if (p.npc_flags & NPC_FLAG_W3_PIANO_ON)
            {
                p.npc_flags &= static_cast<uint16_t>(~NPC_FLAG_W3_PIANO_ON);
                o.dirty = true;
                o.music_changed = true;
            }
        }
        else if (p.music_chain == 0) { p.music_chain = 2; o.dirty = true; }
        else if (p.music_chain == 3) { p.music_chain = 4; o.dirty = true; }
        else if (p.music_chain == 5) { p.music_chain = 6; o.dirty = true; }
        break;
    case MAP_NPC_LUDWIG:
        if (p.npc_flags & NPC_FLAG_W3_MINIMALIST_UNLOCKED)
        {
            if (!(p.npc_flags & NPC_FLAG_W3_PIANO_ON))
            {
                p.npc_flags |= NPC_FLAG_W3_PIANO_ON;
                o.dirty = true;
                o.music_changed = true;
            }
        }
        else if (p.music_chain == 2) { p.music_chain = 3; o.dirty = true; }
        else if (p.music_chain == 4) { p.music_chain = 5; o.dirty = true; }
        else if (p.music_chain >= 6)
        {
            p.music_chain = 7;
            p.npc_flags |= NPC_FLAG_W3_MINIMALIST_UNLOCKED | NPC_FLAG_W3_PIANO_ON;
            o.dirty = true;
            o.notif = MAP_NOTIF_PIANO;
            o.music_changed = true;
        }
        break;
    case MAP_NPC_PROFESSIONAL:
        if (profile_a_minus_count(p) >= 15 && !(p.npc_flags & NPC_FLAG_W3_RETROCOLOR_UNLOCKED))
        {
            p.npc_flags |= NPC_FLAG_W3_RETROCOLOR_UNLOCKED;
            o.dirty = true;
            o.notif = MAP_NOTIF_FILTER_TWOSTRIP;
        }
        break;
    case MAP_NPC_PACIFIST:
        if (profile_pacifist_count(p) >= 6 && !(p.npc_flags & NPC_FLAG_W3_BW_UNLOCKED))
        {
            p.npc_flags |= NPC_FLAG_W3_BW_UNLOCKED;
            o.dirty = true;
            o.notif = MAP_NOTIF_FILTER_BW;
        }
        break;
    default:
        break;
    }
    return o;
}
