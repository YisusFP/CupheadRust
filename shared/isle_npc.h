#pragma once
// Requiere haber incluido antes menu_profile.h, worldmap.h y ffi_core.h (en PSP vienen de .isle/ via island.h).
#include "isle1_dialogue.h"
#include "isle23_npc_dialogue.h"
#include <cstdio>

// Personajes de los tres mapas: que dice cada uno y que da al terminar, igual en PC y PSP. Las condiciones salen de los
// MapNPC*.cs y de los nodos de Resources/dialoguer_data_object.asset.

// Resultado al cerrar el dialogo con un NPC.
struct IsleNpcOutcome
{
    bool dirty;
    uint8_t notif;      // MAP_NOTIF_* o 0
    bool sing;          // el cuarteto canta (BarbershopSong)
    bool music_changed; // Ludwig / Wolfgang alternaron entre orquesta y piano
};

// MapNPCQuadratus.Show: con 49, 64, 81... muertes da la pista del secreto de Djimmi.
inline bool quadratus_gives_hint(unsigned deaths)
{
    unsigned root = 7;
    while (root * root < deaths)
        ++root;
    return root * root == deaths;
}

// Prepara locutor y lineas (sin asignaciones dinamicas: compatible con .isle en PSP).
inline bool isle_npc_open(uint8_t id, const SlotProgress &p, const char *&speaker,
                          const char *const *&lines, int &count,
                          char *dyn_buf, size_t dyn_cap, const char *dyn_ptrs[3])
{
    const auto say = [&](const char *who, const auto &text) {
        speaker = who;
        lines = text;
        count = (int)(sizeof(text) / sizeof(text[0]));
        return true;
    };
    switch (id)
    {
    case MAP_NPC_APPLE:
        return (p.map_flags & MAP_FLAG_MAC_COIN) != 0 ? say("MAC", MAC_W1_GOTCOIN) : say("MAC", MAC_W1_NOCOIN);
    case MAP_NPC_MONEYMAN:
        return profile_all_map_coins(p) ? say("QUINT", QUINT_W1_COINS) : say("QUINT", QUINT_W1_STD);
    case MAP_NPC_CANTEEN:
        return p.shmup_tut_cleared ? say("CANTEEN HUGHES", CANTEEN_W1_POST) : say("CANTEEN HUGHES", CANTEEN_W1_PRE);
    case MAP_NPC_AXEMAN:
        return profile_chip_moved(p) ? say("CHIP", CHIP_W1_DONE) : say("CHIP", CHIP_W1_STD);
    case MAP_NPC_FISHGIRL:
        return p.mausoleum1_cleared ? say("ANGEL", ANGEL_W1_POST) : say("ANGEL", ANGEL_W1_PRE);
    case MAP_NPC_CIRCUSGIRL:
        if ((p.npc_flags & (NPC_FLAG_W2_SHORTCUT | NPC_FLAG_W2_GINGER_COIN)) == 0)
            return say("GINGER", GINGERBREAD_W2_PRE);
        say("GINGER", GINGERBREAD_W2_POST);
        if (p.npc_flags & NPC_FLAG_W2_GINGER_COIN)
            count = 2; // la ultima linea es la de la moneda
        return true;
    case MAP_NPC_QUARTET:
        return (p.npc_flags & NPC_FLAG_W2_BARBER_FOUND) == 0   ? say("BARBERSHOP QUARTET", QUARTET_W2_LOST)
             : (p.npc_flags & NPC_FLAG_W2_QUARTET_HEARD) == 0 ? say("BARBERSHOP QUARTET", QUARTET_W2_FOUND)
                                                              : say("BARBERSHOP QUARTET", QUARTET_W2_REPEAT);
    case MAP_NPC_LOSTBARBER:
        return say("BARBERSHOP QUARTET", LOSTBARBER_W2);
    case MAP_NPC_SCHOLAR:
        return (p.npc_flags & NPC_FLAG_W2_QUADRATUS_SPOKEN) != 0 ? say("LUCIEN", SCHOLAR_W2_INTERACTED) : say("LUCIEN", SCHOLAR_W2_INTRO);
    case MAP_NPC_QUADRATUS:
        std::snprintf(dyn_buf, dyn_cap, QUADRATUS_W2_LINE2_FMT, (unsigned)p.death_count);
        dyn_ptrs[0] = QUADRATUS_W2_LINE1;
        dyn_ptrs[1] = dyn_buf;
        dyn_ptrs[2] = QUADRATUS_W2_HINT;
        speaker = "QUADRATUS";
        lines = dyn_ptrs;
        count = quadratus_gives_hint(p.death_count) ? 3 : 2;
        return true;
    case MAP_NPC_JUGGLER:
        return (p.npc_flags & NPC_FLAG_W2_JUGGLER_COIN) != 0 ? say("JUGGLER", JUGGLER_W2_DONE)
             : (p.npc_flags & NPC_FLAG_W2_PARRY4) != 0       ? say("JUGGLER", JUGGLER_W2_HIT)
                                                             : say("JUGGLER", JUGGLER_W2_PRE);
    case MAP_NPC_CANTEEN_2:
        return p.plane_bomb_unlocked ? say("CANTEEN HUGHES", CANTEEN_W2_POST) : say("CANTEEN HUGHES", CANTEEN_W2_PRE);
    case MAP_NPC_PIRATEGIRL:
        return say("PIRATE GIRL", PIRATEGIRL_W3_INIT);
    case MAP_NPC_WOLFGANG:
        return (p.npc_flags & NPC_FLAG_W3_MINIMALIST_UNLOCKED) != 0 ? say("WOLFGANG", WOLFGANG_W3_MINIMALIST)
             : p.music_chain >= 5                                   ? say("WOLFGANG", WOLFGANG_W3_CHAIN5)
             : p.music_chain >= 3                                   ? say("WOLFGANG", WOLFGANG_W3_CHAIN3)
                                                                    : say("WOLFGANG", WOLFGANG_W3_CHAIN1);
    case MAP_NPC_LUDWIG:
        return (p.npc_flags & NPC_FLAG_W3_MINIMALIST_UNLOCKED) != 0 || p.music_chain >= 6 ? say("LUDWIG", LUDWIG_W3_CHAIN6)
             : p.music_chain >= 4                                                         ? say("LUDWIG", LUDWIG_W3_CHAIN4)
                                                                                          : say("LUDWIG", LUDWIG_W3_CHAIN2);
    case MAP_NPC_PROFESSIONAL:
    {
        const int a_count = profile_a_minus_count(p);
        return a_count >= 15 ? say("SILVERWORTH", PROFESSIONAL_W3_UNLOCK)
             : a_count >= 10 ? say("SILVERWORTH", PROFESSIONAL_W3_LT15)
             : a_count >= 5  ? say("SILVERWORTH", PROFESSIONAL_W3_LT10)
                             : say("SILVERWORTH", PROFESSIONAL_W3_LT5);
    }
    case MAP_NPC_PACIFIST:
    {
        // MapNPCTurtle.Start: con un solo nivel en rango P todavia no lo nota.
        const int p_count = profile_pacifist_count(p);
        return p_count >= 6 ? say("TURTLE", PACIFIST_W3_DONE) : p_count > 1 ? say("TURTLE", PACIFIST_W3_SOME) : say("TURTLE", PACIFIST_W3_INIT);
    }
    default:
        return false;
    }
}

// Aplica recompensas y banderas al terminar de leer el dialogo del NPC.
inline IsleNpcOutcome isle_npc_finish(uint8_t id, SlotProgress &p)
{
    IsleNpcOutcome o = {};
    const auto coins = [&](int n, uint8_t notif) {
        p.coins = static_cast<uint16_t>(p.coins + n);
        o.dirty = true;
        o.notif = notif;
    };
    switch (id)
    {
    case MAP_NPC_APPLE:
        if (!(p.map_flags & MAP_FLAG_MAC_COIN))
        {
            p.map_flags |= MAP_FLAG_MAC_COIN;
            coins(3, MAP_NOTIF_THREE_COINS);
        }
        break;
    case MAP_NPC_CIRCUSGIRL:
        if ((p.npc_flags & NPC_FLAG_W2_SHORTCUT) && !(p.npc_flags & NPC_FLAG_W2_GINGER_COIN))
        {
            p.npc_flags |= NPC_FLAG_W2_GINGER_COIN;
            coins(1, MAP_NOTIF_NPC_COIN);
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
            o.sing = true;
        }
        break;
    case MAP_NPC_JUGGLER:
        if ((p.npc_flags & NPC_FLAG_W2_PARRY4) && !(p.npc_flags & NPC_FLAG_W2_JUGGLER_COIN))
        {
            p.npc_flags |= NPC_FLAG_W2_JUGGLER_COIN;
            coins(1, MAP_NOTIF_NPC_COIN);
        }
        break;
    case MAP_NPC_CANTEEN_2:
        // MapNPCCanteen (CanteenWeaponTwo): las mini-bombas las da aqui, no en la isla 1.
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
        // La cadena la abre el, se haya hablado antes con Wolfgang o no.
        else if (p.music_chain < 3) { p.music_chain = 3; o.dirty = true; }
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

// Lo que queda apuntado solo con pasar por ahi: los pasadizos secretos y acercarse a Quadratus. Verdadero si es nuevo.
inline bool isle_npc_walk(const MapState &ms, SlotProgress &p)
{
    const uint16_t before = p.npc_flags;
    if (!(before & NPC_FLAG_W2_SHORTCUT) && map_in_secret_passage(&ms))
        p.npc_flags |= NPC_FLAG_W2_SHORTCUT;
    if (ms.world == 2 && !(before & NPC_FLAG_W2_QUADRATUS_SPOKEN) && map_npc_at(&ms, profile_unlocked_gates(p)) == MAP_NPC_QUADRATUS)
        p.npc_flags |= NPC_FLAG_W2_QUADRATUS_SPOKEN;
    return p.npc_flags != before;
}

// Pista que pondra este dialogo al cerrarse, o nullptr: para tenerla abierta antes de que haga falta.
inline const char *isle_npc_next_track(uint8_t id, SlotProgress p)
{
    const IsleNpcOutcome o = isle_npc_finish(id, p);
    return o.sing ? "barbershop" : o.music_changed ? profile_map_track(p) : nullptr;
}
