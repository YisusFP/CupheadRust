#pragma once
// Auto-generado por platforms/psp/pack_isle1_rooms_native.py (5 salas Isla 1 a 3/8 puro).
constexpr int TUTORIAL_NAT_PAGES = 2;
constexpr int TUTORIAL_NAT_FRAMES = 77;
constexpr unsigned TUTORIAL_NAT_TAB_BYTES = 1386u;
constexpr int TUTORIAL_NAT_PARTS = 77;
constexpr int SHOP_NAT_PAGES = 16;
constexpr int SHOP_NAT_FRAMES = 231;
constexpr unsigned SHOP_NAT_TAB_BYTES = 4200u;
constexpr int SHOP_NAT_PARTS = 234;
constexpr int MAUSOLEUM_NAT_PAGES = 17;
constexpr int MAUSOLEUM_NAT_FRAMES = 344;
constexpr unsigned MAUSOLEUM_NAT_TAB_BYTES = 6220u;
constexpr int MAUSOLEUM_NAT_PARTS = 346;
constexpr int DICE_GATE_NAT_PAGES = 7;
constexpr int DICE_GATE_NAT_FRAMES = 82;
constexpr unsigned DICE_GATE_NAT_TAB_BYTES = 1532u;
constexpr int DICE_GATE_NAT_PARTS = 86;
constexpr int SHMUP_TUT_NAT_PAGES = 3;
constexpr int SHMUP_TUT_NAT_FRAMES = 220;
constexpr unsigned SHMUP_TUT_NAT_TAB_BYTES = 3960u;
constexpr int SHMUP_TUT_NAT_PARTS = 220;
struct SpriteFrame;
void room_tab_close_all();
void room_tab_preload(int room);
int room_tab_count(int room, int fidx);
const SpriteFrame *room_tab_parts(int room, int fidx);
