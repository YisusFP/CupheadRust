#pragma once
#include "title_menu.h"

// Niveles de la isla 2. El numero es tambien el bit de su compuerta y de su bandera (MAP2_GATE_* en worldmap/mod.rs).
enum Isle2Level : uint8_t
{
    ISLE2_BARONESS = 0,
    ISLE2_DJIMMI = 1,
    ISLE2_CLOWN = 2,
    ISLE2_GRIM = 3,
    ISLE2_WALLY = 4,
    ISLE2_BOSSES = 5,
    ISLE2_CIRCUS = 5,   // Funfair Fever
    ISLE2_FUNHOUSE = 6, // Funhouse Frazzle
    ISLE2_LEVELS = 7,
    ISLE2_NONE = 0xFF,
};

// Niveles de la isla 3, en el orden de Level.world3BossLevels. Tambien son sus compuertas (MAP3_GATE_*).
enum Isle3Level : uint8_t
{
    ISLE3_BEE = 0,
    ISLE3_PIRATE = 1,
    ISLE3_SALLY = 2,
    ISLE3_MOUSE = 3,
    ISLE3_ROBOT = 4,
    ISLE3_MERMAID = 5,
    ISLE3_TRAIN = 6,
    ISLE3_BOSSES = 7,
    ISLE3_HARBOUR = 7,  // Perilous Piers
    ISLE3_MOUNTAIN = 8, // Rugged Ridge
    ISLE3_LEVELS = 9,
    ISLE3_NONE = 0xFF,
};

// Los dos del infierno, en el orden de Level.world4BossLevels. El primero abre la torre del Diablo (MAP4_GATE_*).
enum Isle4Level : uint8_t
{
    ISLE4_DICE = 0, // King Dice, con todo su palacio
    ISLE4_DEVIL = 1,
    ISLE4_BOSSES = 2,
    ISLE4_LEVELS = 2,
    ISLE4_NONE = 0xFF,
};

// Ultimo mapa con dibujos en esta plataforma. Una partida que llego mas lejos en otra sigue aqui en la isla 3.
#if defined(__PSP__) || defined(__ANDROID__)
constexpr uint8_t LAST_WORLD = 3;
#else
constexpr uint8_t LAST_WORLD = 4;
#endif

template <int LEVELS, int BOSSES> struct IsleProgress
{
    static constexpr int levels = LEVELS, bosses = BOSSES; // primero los jefes y luego los dos Run & Gun
    bool map_valid; // MapData.playerOnePosition de la isla, en centesimas
    int16_t map_x_cm, map_y_cm;
    uint16_t cleared, contracts, expert, played; // bit = nivel
    uint8_t grade[LEVELS];                       // como best_*_grade
    uint16_t best_time_s[LEVELS];
    uint8_t coins[2]; // una por Run & Gun, bit i = LevelCoin i
    bool hidden_coin;
};
using Isle2Progress = IsleProgress<ISLE2_LEVELS, ISLE2_BOSSES>;
using Isle3Progress = IsleProgress<ISLE3_LEVELS, ISLE3_BOSSES>;
using Isle4Progress = IsleProgress<ISLE4_LEVELS, ISLE4_BOSSES>;

struct SlotProgress
{
    bool root_pack_cleared;
    uint8_t best_root_pack_grade; // 0 unknown, 1..13 D- through S (14 = P in Run & Gun)
    bool slime_cleared;
    uint8_t best_slime_grade;
    // MapData.playerOnePosition (en centesimas de unidad de mapa); valid=false -> posicion inicial
    bool map_valid;
    int16_t map_x_cm;
    int16_t map_y_cm;
    // MapEquipUICardBackSelect: PlayerLoadout.primaryWeapon / secondaryWeapon (WEAPON_* de ffi_core.h).
    // Con {} quedan Peashooter y nada, el equipo inicial del original.
    uint8_t shot_a;       // WEAPON_*
    uint8_t shot_b_plus1; // WEAPON_* + 1; 0 = vacio
    // v6: Hilda Berg, Forest Follies y Treetop Trouble superados; monedas de cada run and gun (bit i = LevelCoin i)
    bool blimp_cleared;
    bool forest_cleared;
    bool tree_cleared;
    uint8_t forest_coins;
    uint8_t tree_coins;
    // v7: Economia, inventario, equipamiento y progreso completo de Isla 1
    uint16_t coins;
    uint8_t owned_weapons; // bit i = WEAPON_i (Peashooter siempre incluido via slot_owned_weapons)
    uint8_t owned_charms;  // bit i = charm_idx 0..5 (HP1, Coffee, Smoke, PSugar, HP2, Whetstone)
    uint8_t unlocked_supers; // bit 0 = Super Art I (Energy Beam), bit 1 = II (Invincibility), bit 2 = III (Giant Ghost)
    uint8_t equipped_super;  // SUPER_NONE / SUPER_BEAM
    uint8_t equipped_charm;  // CHARM_*
    bool frogs_cleared;
    uint8_t best_frogs_grade;
    bool flower_cleared;
    uint8_t best_flower_grade;
    uint8_t best_blimp_grade;
    bool mausoleum1_cleared;
    bool shmup_tut_cleared;
    bool plane_bomb_unlocked;
    bool die_house_cleared;
    uint8_t map_flags; // bit0=tut_coin, bit1=mac_coin, bit2=hidden_coin, bit3=canteen, bit4=dice_visited, bit5=king_dice_gone, bit6=tut_done, bit7=kettle_intro
    // v8: Checklist 1:1 (mejores tiempos en segundos, grados Run & Gun, niveles jugados y dificultad Experto)
    uint16_t best_time_s[7]; // Orden World1: Veggies, Slime, Blimp, Flower, Frogs, Forest, Tree (0 = sin registrar)
    uint8_t best_forest_grade;
    uint8_t best_tree_grade;
    uint8_t played_mask; // bit 0..6 = nivel visitado al menos una vez (oculta "?????")
    uint8_t expert_mask; // bit 0..4 = jefe derrotado en Experto (estrella dorada)
    // v9: bit 0..4 (orden CHK_LVL_VEGGIES..CHK_LVL_FROGS) = contrato de alma obtenido (solo Regular/Expert)
    uint8_t contracts_mask;
    // v10: isla en la que esta el jugador (PlayerData.CurrentMap; 0 y 1 = la primera) y progreso de la segunda
    uint8_t map_world;
    Isle2Progress isle2;
    // v11: isla 3 y la casa del dado que lleva a ella (hasVisitedDieHouse y hasKingDiceDisappeared del mapa 2)
    Isle3Progress isle3;
    bool die_house2_visited, king_dice2_gone;
    // v12: NPCs de islas 2 y 3, contador de muertes (Quadratus) y cadena musical Wolfgang/Ludwig
    uint16_t death_count;
    uint16_t npc_flags;
    uint8_t music_chain;
    // v14: el infierno
    Isle4Progress isle4;
};

constexpr uint16_t NPC_FLAG_W2_SHORTCUT = 1u << 0;         // piso un pasadizo secreto, de cualquier isla
constexpr uint16_t NPC_FLAG_W2_GINGER_COIN = 1u << 1;
constexpr uint16_t NPC_FLAG_W2_BARBER_FOUND = 1u << 2;
constexpr uint16_t NPC_FLAG_W2_QUARTET_HEARD = 1u << 3;
constexpr uint16_t NPC_FLAG_W2_QUADRATUS_SPOKEN = 1u << 4; // se acerco a Quadratus: Lucien cambia de tema
constexpr uint16_t NPC_FLAG_W2_PARRY4 = 1u << 5;
constexpr uint16_t NPC_FLAG_W2_JUGGLER_COIN = 1u << 6;
constexpr uint16_t NPC_FLAG_W2_CANTEEN_SPOKEN = 1u << 7;   // sin uso: manda plane_bomb_unlocked
constexpr uint16_t NPC_FLAG_W3_MINIMALIST_UNLOCKED = 1u << 8;
constexpr uint16_t NPC_FLAG_W3_RETROCOLOR_UNLOCKED = 1u << 9;
constexpr uint16_t NPC_FLAG_W3_BW_UNLOCKED = 1u << 10;
constexpr uint16_t NPC_FLAG_W3_PIANO_ON = 1u << 11;

// Bits altos de las compuertas del mapa: lo que la historia movio en el (MAP_STORY_* en worldmap/mod.rs).
constexpr uint16_t MAP_STORY_CHIP = 1u << 14;
constexpr uint16_t MAP_STORY_QUARTET = 1u << 15;

enum ChecklistWorld1Idx : uint8_t
{
    CHK_LVL_VEGGIES = 0,
    CHK_LVL_SLIME = 1,
    CHK_LVL_BLIMP = 2,
    CHK_LVL_FLOWER = 3,
    CHK_LVL_FROGS = 4,
    CHK_LVL_FOREST = 5,
    CHK_LVL_TREE = 6,
};

static const uint8_t MAP_FLAG_TUT_COIN = 1u << 0;
static const uint8_t MAP_FLAG_MAC_COIN = 1u << 1;
static const uint8_t MAP_FLAG_HIDDEN_COIN = 1u << 2;
static const uint8_t MAP_FLAG_CANTEEN_SPOKEN = 1u << 3; // sin uso
static const uint8_t MAP_FLAG_DIE_HOUSE_VISITED = 1u << 4;
static const uint8_t MAP_FLAG_KING_DICE_GONE = 1u << 5;
static const uint8_t MAP_FLAG_TUT_DONE = 1u << 6;
static const uint8_t MAP_FLAG_KETTLE_INTRO = 1u << 7;

inline uint8_t slot_owned_weapons(const SlotProgress &p) { return (uint8_t)(p.owned_weapons | 1u); }
inline uint8_t slot_shot_b(const SlotProgress &p) { return p.shot_b_plus1 == 0 ? 0xFF : (uint8_t)(p.shot_b_plus1 - 1); }
inline void slot_set_shots(SlotProgress &p, uint8_t a, uint8_t b)
{
    p.shot_a = a <= 5 ? a : 0;
    p.shot_b_plus1 = (b <= 5 && b != p.shot_a) ? (uint8_t)(b + 1) : 0;
}
inline uint8_t isle1_contracts_count(const SlotProgress &p)
{
    uint8_t c = 0;
    for (int i = 0; i < 5; ++i)
        c += (p.contracts_mask & (1u << i)) ? 1u : 0u;
    return c;
}
inline uint8_t profile_isle1_contracts_mask(const SlotProgress &p)
{
    return (uint8_t)(((p.contracts_mask & (1u << CHK_LVL_VEGGIES)) ? 1u : 0u)
                     | ((p.contracts_mask & (1u << CHK_LVL_SLIME)) ? 2u : 0u)
                     | ((p.contracts_mask & (1u << CHK_LVL_FROGS)) ? 4u : 0u)
                     | ((p.contracts_mask & (1u << CHK_LVL_BLIMP)) ? 8u : 0u)
                     | ((p.contracts_mask & (1u << CHK_LVL_FLOWER)) ? 16u : 0u));
}
// HouseLevel.Start: ElderKettle_State segun el avance, para house_set_talk (HOUSE_TALK_*).
inline uint8_t profile_kettle_talk(const SlotProgress &p)
{
    int bosses = 0;
    for (unsigned m = profile_isle1_contracts_mask(p); m; m &= m - 1)
        ++bosses;
    return bosses >= 5 ? 4 : bosses > 1 ? 3 : (p.map_flags & MAP_FLAG_TUT_DONE) ? 2 : 1;
}
inline uint8_t profile_isle1_unlocked_gates(const SlotProgress &p)
{
    return (uint8_t)((p.root_pack_cleared ? 1u : 0u) | (p.slime_cleared ? 2u : 0u) | (p.forest_cleared ? 4u : 0u)
                     | (p.tree_cleared ? 8u : 0u) | (p.frogs_cleared ? 16u : 0u) | (p.blimp_cleared ? 32u : 0u)
                     | (p.flower_cleared ? 64u : 0u) | (p.shmup_tut_cleared ? 128u : 0u));
}
inline uint8_t profile_map_world(const SlotProgress &p)
{
    return p.map_world < 2 || p.map_world > 4 ? 1 : p.map_world > LAST_WORLD ? LAST_WORLD : p.map_world;
}
// MapNPCAxeman (CheckLevelsCompleted(world1BossLevels)): vencidos los cinco jefes en cualquier dificultad, Chip se corre.
inline bool profile_chip_moved(const SlotProgress &p)
{
    return p.die_house_cleared || (p.root_pack_cleared && p.slime_cleared && p.frogs_cleared && p.blimp_cleared && p.flower_cleared);
}
// Compuertas abiertas de la isla en la que esta el jugador, con lo que la historia movio en ella (MAP_STORY_*).
inline uint16_t profile_unlocked_gates(const SlotProgress &p)
{
    // MAP3_GATE_THEATRE (SharedMapGate): lo abre Sally o Werner.
    const uint16_t theatre = (p.isle3.cleared & ((1u << ISLE3_SALLY) | (1u << ISLE3_MOUSE))) != 0 ? 1u << ISLE3_LEVELS : 0u;
    const uint16_t chip = profile_chip_moved(p) ? MAP_STORY_CHIP : 0u;
    const uint16_t quartet = (p.npc_flags & NPC_FLAG_W2_BARBER_FOUND) != 0 ? MAP_STORY_QUARTET : 0u;
    return profile_map_world(p) == 4 ? p.isle4.cleared
         : profile_map_world(p) == 3 ? static_cast<uint16_t>(p.isle3.cleared | theatre)
         : profile_map_world(p) == 2 ? static_cast<uint16_t>(p.isle2.cleared | quartet)
                                     : static_cast<uint16_t>(profile_isle1_unlocked_gates(p) | chip);
}
inline uint8_t isle2_contracts_count(const SlotProgress &p)
{
    uint8_t c = 0;
    for (int i = 0; i < ISLE2_BOSSES; ++i)
        c += (p.isle2.contracts & (1u << i)) ? 1u : 0u;
    return c;
}
inline uint8_t isle3_contracts_count(const SlotProgress &p)
{
    uint8_t c = 0;
    for (int i = 0; i < ISLE3_BOSSES; ++i)
        c += (p.isle3.contracts & (1u << i)) ? 1u : 0u;
    return c;
}
// Contratos de la isla en la que esta el jugador. En el infierno no hay: ya se juntaron todos.
inline uint8_t profile_contracts_count(const SlotProgress &p)
{
    return profile_map_world(p) == 4 ? 0 : profile_map_world(p) == 3 ? isle3_contracts_count(p) : profile_map_world(p) == 2 ? isle2_contracts_count(p) : isle1_contracts_count(p);
}
// Niveles con nota A- o superior (Professional) y Run & Gun en rango P (Pacifist).
int profile_a_minus_count(const SlotProgress &p);
int profile_pacifist_count(const SlotProgress &p);
inline bool profile_piano_enabled(const SlotProgress &p)
{
    return (p.npc_flags & NPC_FLAG_W3_MINIMALIST_UNLOCKED) != 0 && (p.npc_flags & NPC_FLAG_W3_PIANO_ON) != 0;
}
// Pista del mapa (assets/audio/bgm_<nombre>.wav).
inline const char *profile_map_track(const SlotProgress &p)
{
    static const char *const TRACKS[4][2] = {{"world1", "world1_piano"}, {"world2", "world2_piano"},
                                             {"world3", "world3_piano"}, {"world4", "world4_piano"}};
    return TRACKS[profile_map_world(p) - 1][profile_piano_enabled(p) ? 1 : 0];
}
// Lo que pide King Dice para pasar a la isla 3, en el orden de su pizarron (DiceGateLevel.chalkboardCrosses). El original
// mira PlayerLevelDataObject.completed: cuenta tambien lo vencido en Simple.
inline uint8_t profile_isle2_dice_mask(const SlotProgress &p)
{
    const unsigned m = p.isle2.cleared;
    return static_cast<uint8_t>((m & 7u) | (m >> ISLE2_WALLY & 1u) << 3 | (m >> ISLE2_GRIM & 1u) << 4);
}
// hasVisitedDieHouse y hasKingDiceDisappeared de la isla actual.
inline bool profile_dice_visited(const SlotProgress &p)
{
    return profile_map_world(p) == 2 ? p.die_house2_visited : (p.map_flags & MAP_FLAG_DIE_HOUSE_VISITED) != 0;
}
inline bool profile_dice_gone(const SlotProgress &p)
{
    return profile_map_world(p) == 2 ? p.king_dice2_gone : (p.map_flags & MAP_FLAG_KING_DICE_GONE) != 0;
}
// MapNPCCoinMoneyman.UpdateCoins: las escondidas en los mapas, si se puede llegar a ellas en esta plataforma.
inline bool profile_all_map_coins(const SlotProgress &p)
{
    return (LAST_WORLD < 4 || p.isle4.hidden_coin) && (p.map_flags & MAP_FLAG_HIDDEN_COIN) != 0 && p.isle2.hidden_coin && p.isle3.hidden_coin;
}
// Moneda escondida del mapa actual.
inline bool profile_map_coin_taken(const SlotProgress &p)
{
    return profile_map_world(p) == 4 ? p.isle4.hidden_coin : profile_map_world(p) == 3 ? p.isle3.hidden_coin : profile_map_world(p) == 2 ? p.isle2.hidden_coin
         : (p.map_flags & MAP_FLAG_HIDDEN_COIN) != 0;
}
void profile_take_map_coin(SlotProgress &p);
// Apunta lo que paso en la casa del dado de la isla actual. Devuelve si cambio algo.
bool record_dice_gate(SlotProgress &p, bool visited, bool gone);
// Guarda donde aparece el jugador al volver al mapa de su isla.
void profile_set_map_position(SlotProgress &p, float x, float y);
bool profile_map_position(const SlotProgress &p, float &x, float &y);
// MapData.sessionStarted: si ya se estuvo en esa isla. Al salir de ella siempre queda guardado el sitio (map_valid).
inline bool profile_isle_started(const SlotProgress &p, uint8_t world)
{
    return world == 4 ? p.isle4.map_valid || p.isle4.played || p.isle4.cleared
         : world == 3 ? p.isle3.map_valid || p.isle3.played || p.isle3.cleared || profile_isle_started(p, 4)
         : world == 2 ? p.isle2.map_valid || p.isle2.played || p.isle2.cleared || profile_isle_started(p, 3)
                      : true;
}
// Cambia de isla. Al avanzar se empieza en la entrada; al regresar, donde se dejo la casa del dado.
void profile_travel(SaveSlot &slot, SlotProgress &p, uint8_t world, bool keep_pos = false);
inline uint8_t profile_isle1_cleared_mask(const SlotProgress &p)
{
    return (uint8_t)((p.root_pack_cleared ? 1u : 0u) | (p.slime_cleared ? 2u : 0u) | (p.frogs_cleared ? 4u : 0u)
                     | (p.blimp_cleared ? 8u : 0u) | (p.flower_cleared ? 16u : 0u));
}
inline bool profile_expert_unlocked(const SlotProgress &p)
{
    return isle1_contracts_count(p) >= 5;
}

// Modo 1 HP / No-Hit de una ranura. Va fuera de SlotProgress porque sobrevive cuando el progreso vuelve a cero.
// Las reglas estan en challenge_mode.h.
struct ChallengeSlot
{
    uint8_t mode;             // ChallengeMode; 0 = partida normal
    uint8_t checkpoint_world; // isla del punto de control; 0 = ninguno, se vuelve al inicio de la partida
    uint16_t attempts;        // veces que una muerte hizo retroceder la partida
    SlotProgress checkpoint;  // el progreso tal como estaba al llegar a esa isla
};

struct ProfileProgress
{
    SlotProgress slots[3];
    ChallengeSlot challenge[3];
};

inline uint8_t profile_unlocked_filters(const MenuState &ms, const ProfileProgress &pp)
{
    uint8_t mask = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (!ms.slots[i].used)
            continue;
        if (pp.slots[i].npc_flags & NPC_FLAG_W3_RETROCOLOR_UNLOCKED)
            mask |= 1u;
        if (pp.slots[i].npc_flags & NPC_FLAG_W3_BW_UNLOCKED)
            mask |= 2u;
    }
    return mask;
}
inline void profile_sync_filters(MenuState &ms, const ProfileProgress &pp)
{
    const uint8_t mask = profile_unlocked_filters(ms, pp);
    menu_set_unlocked_filters(mask);
    if ((ms.filter == 1 && !(mask & 1u)) || (ms.filter == 2 && !(mask & 2u)))
        ms.filter = 0;
}

uint8_t compute_completion_percent(const SlotProgress &progress);
void title_menu_load_profile(MenuState &ms, ProfileProgress &progress);
enum class ProfileRead { Missing, Complete, Invalid, Unreadable };
ProfileRead read_profile_file(MenuState &ms, ProfileProgress &progress, const char *path, bool strict = true);
bool title_menu_save_profile(const MenuState &ms, const ProfileProgress &progress);
bool record_level_played(SlotProgress &progress, uint8_t chk_idx);
bool record_slime_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade, uint16_t clear_time_s = 0, bool expert = false, bool award_contract = true);
bool record_frogs_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade, uint16_t clear_time_s = 0, bool expert = false, bool award_contract = true);
bool record_flower_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade, uint16_t clear_time_s = 0, bool expert = false, bool award_contract = true);
bool record_root_pack_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade, uint16_t clear_time_s = 0, bool expert = false, bool award_contract = true);
bool record_blimp_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade, uint16_t clear_time_s = 0, bool expert = false, bool award_contract = true);
bool record_platforming_win(SaveSlot &slot, SlotProgress &progress, bool tree, uint8_t coins, uint8_t grade = 0, uint16_t clear_time_s = 0);
// `level`: Isle2Level. `coins`: monedas recogidas en este intento (solo Run & Gun).
bool record_isle2_win(SaveSlot &slot, SlotProgress &progress, uint8_t level, uint8_t grade, uint16_t clear_time_s, bool expert, bool award_contract, uint8_t coins = 0);
bool record_isle2_played(SlotProgress &progress, uint8_t level);
// Lo mismo con Isle3Level.
bool record_isle3_win(SaveSlot &slot, SlotProgress &progress, uint8_t level, uint8_t grade, uint16_t clear_time_s, bool expert, bool award_contract, uint8_t coins = 0);
bool record_isle3_played(SlotProgress &progress, uint8_t level);
// Lo mismo con Isle4Level. Sus dos jefes no tienen contrato.
bool record_isle4_win(SaveSlot &slot, SlotProgress &progress, uint8_t level, uint8_t grade, uint16_t clear_time_s, bool expert);
bool record_isle4_played(SlotProgress &progress, uint8_t level);
bool record_mausoleum1_win(SaveSlot &slot, SlotProgress &progress);
// Los de las islas 2 y 3 no llevan campo propio: MapLevelMausoleumEntity tambien mira solo si se tiene su Super.
bool record_later_mausoleum_win(SaveSlot &slot, SlotProgress &progress, uint8_t isle);
inline bool profile_mausoleum_cleared(const SlotProgress &p, uint8_t isle)
{
    return isle == 1 ? p.mausoleum1_cleared : (isle == 2 || isle == 3) && (p.unlocked_supers >> (isle - 1) & 1u) != 0;
}
// Mausoleos ganados: elige lo que dice el caliz (variable global 14 de Dialoguer).
inline uint8_t profile_mausoleums_won(const SlotProgress &p)
{
    return (uint8_t)(profile_mausoleum_cleared(p, 1) + profile_mausoleum_cleared(p, 2) + profile_mausoleum_cleared(p, 3));
}
bool record_shmup_tut_win(SaveSlot &slot, SlotProgress &progress);
bool record_tutorial_coin(SaveSlot &slot, SlotProgress &progress);
