#pragma once
#include "title_menu.h"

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
    uint8_t unlocked_supers; // bit 0 = Super Art I (Energy Beam)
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
};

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
static const uint8_t MAP_FLAG_CANTEEN_SPOKEN = 1u << 3;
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
inline uint8_t profile_isle1_cleared_mask(const SlotProgress &p)
{
    return (uint8_t)((p.root_pack_cleared ? 1u : 0u) | (p.slime_cleared ? 2u : 0u) | (p.frogs_cleared ? 4u : 0u)
                     | (p.blimp_cleared ? 8u : 0u) | (p.flower_cleared ? 16u : 0u));
}
inline bool profile_expert_unlocked(const SlotProgress &p)
{
    return isle1_contracts_count(p) >= 5;
}

struct ProfileProgress
{
    SlotProgress slots[3];
};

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
bool record_mausoleum1_win(SaveSlot &slot, SlotProgress &progress);
bool record_shmup_tut_win(SaveSlot &slot, SlotProgress &progress);
bool record_tutorial_coin(SaveSlot &slot, SlotProgress &progress);
