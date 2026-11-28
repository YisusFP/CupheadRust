#pragma once
#include "title_menu.h"

struct SlotProgress
{
    bool root_pack_cleared;
    uint8_t best_root_pack_grade; // 0 unknown, 1..12 D- through A+
    bool slime_cleared;
    uint8_t best_slime_grade;
    // MapData.playerOnePosition (en centesimas de unidad de mapa); valid=false -> posicion inicial
    bool map_valid;
    int16_t map_x_cm;
    int16_t map_y_cm;
};

struct ProfileProgress
{
    SlotProgress slots[3];
};

void title_menu_load_profile(MenuState &ms, ProfileProgress &progress);
bool title_menu_save_profile(const MenuState &ms, const ProfileProgress &progress);
bool record_slime_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade);
bool record_frogs_win(SaveSlot &slot);
bool record_root_pack_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade);
