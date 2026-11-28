#pragma once
#include "title_menu.h"

struct SlotProgress
{
    bool root_pack_cleared;
    uint8_t best_root_pack_grade; // 0 unknown, 1..12 D- through A+
};

struct ProfileProgress
{
    SlotProgress slots[3];
};

void title_menu_load_profile(MenuState &ms, ProfileProgress &progress);
bool title_menu_save_profile(const MenuState &ms, const ProfileProgress &progress);
bool record_root_pack_win(SaveSlot &slot, SlotProgress &progress, uint8_t grade);
