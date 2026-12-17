#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_equip_atlas.py (menu de equipamiento: MapEquipUICard de Map_UI.prefab).
// EQUIP_FRAMES: ox, oy = esquina del recorte dentro del rect original del sprite (EQUIP_RECTS).

const int EQUIP_ATLAS_PAGES = 1;

enum EquipSprite {
    EQ_FRONT_CH = 0, // 1 cuadro(s)
    EQ_FRONT_MM = 1, // 1 cuadro(s)
    EQ_FRONT_NOISE = 2, // 1 cuadro(s)
    EQ_FRONT_MM_1P = 3, // 1 cuadro(s)
    EQ_BACK_CH = 4, // 1 cuadro(s)
    EQ_BACK_MM = 5, // 1 cuadro(s)
    EQ_BACK_NOISE_CH = 6, // 1 cuadro(s)
    EQ_BACK_NOISE_MM = 7, // 1 cuadro(s)
    EQ_BACK_6 = 8, // 1 cuadro(s)
    EQ_BACK_SUPER = 9, // 1 cuadro(s)
    EQ_BACK_9 = 10, // 1 cuadro(s)
    EQ_SELECTOR = 11, // 3 cuadro(s)
    EQ_SHEEN = 14, // 5 cuadro(s)
    EQ_EMPTY = 19, // 1 cuadro(s)
    EQ_EMPTY_SLOT = 20, // 8 cuadro(s)
    EQ_LIST = 28, // 4 cuadro(s)
    EQ_EQUIP_E = 32, // 4 cuadro(s)
    EQ_W_PEASHOT = 36, // 3 cuadro(s)
    EQ_W_SPREAD = 39, // 3 cuadro(s)
    EQ_W_HOMING = 42, // 3 cuadro(s)
    EQ_W_BOUNCER = 45, // 3 cuadro(s)
    EQ_W_CHARGE = 48, // 3 cuadro(s)
    EQ_W_BOOMERANG = 51, // 3 cuadro(s)
    EQ_W_PEASHOT_GREY = 54, // 3 cuadro(s)
    EQ_W_SPREAD_GREY = 57, // 3 cuadro(s)
    EQ_W_HOMING_GREY = 60, // 3 cuadro(s)
    EQ_W_BOUNCER_GREY = 63, // 3 cuadro(s)
    EQ_W_CHARGE_GREY = 66, // 3 cuadro(s)
    EQ_W_BOOMERANG_GREY = 69, // 3 cuadro(s)
    EQ_S_BEAM = 72, // 3 cuadro(s)
    EQ_S_INVINCIBLE = 75, // 3 cuadro(s)
    EQ_S_GHOST = 78, // 3 cuadro(s)
    EQ_C_HP1 = 81, // 3 cuadro(s)
    EQ_C_COFFEE = 84, // 3 cuadro(s)
    EQ_C_SMOKE = 87, // 3 cuadro(s)
    EQ_C_PARRY = 90, // 3 cuadro(s)
    EQ_C_HP2 = 93, // 3 cuadro(s)
    EQ_C_WHETSTONE = 96, // 3 cuadro(s)
    EQ_FRAME_COUNT = 99
};

static const SpriteFrame EQUIP_FRAMES[EQ_FRAME_COUNT] = {
    { 0,  600,  669,  596,  664,    0,    1 }, // ch_equip_front
    { 0,  600, 1335,  596,  664,    1,    1 }, // mm_equip_front
    { 0,  600, 2001,  493,   45,   47,  588 }, // generic_equip_front_title_noise
    { 0, 1796,    2,  112,  134,    1,    1 }, // mm_equip_front_(single_player_cover)
    { 0,  600,    2,  596,  665,    0,    1 }, // ch_equip_back
    { 0, 1198,    2,  596,  665,    1,    1 }, // mm_equip_back
    { 0, 1456,  669,  255,   71,  166,   61 }, // ch_equip_back_title_noise
    { 0, 1198,  669,  256,   71,  165,   56 }, // mm_equip_back_title_noise
    { 0,    2,    2,  596,  669,    1,    1 }, // generic_equip_back_6_icons
    { 0,    2,  673,  596,  668,    1,    1 }, // generic_equip_back_super_icons
    { 0,    2, 1343,  596,  668,    0,    1 }, // generic_equip_back_9_icons
    { 0, 1910,    2,  101,  101,    1,    1 }, // equip_menu_selector_0001
    { 0, 1910,  105,  101,  101,    1,    1 }, // equip_menu_selector_0002
    { 0, 1796,  138,  101,  101,    1,    1 }, // equip_menu_selector_0003
    { 0, 1878,  558,   72,   47,    1,   25 }, // equip_icon_sheen_0001
    { 0, 1955,  526,   80,   80,    1,    1 }, // equip_icon_sheen_0002
    { 0, 1198,  742,   72,   67,    0,    6 }, // equip_icon_sheen_0003
    { 0, 1884,  842,   52,   63,    6,    6 }, // equip_icon_sheen_0004
    { 0, 2013,    2,   29,   61,    0,   11 }, // equip_icon_sheen_0005
    { 0, 1899,  208,   81,   81,    1,    1 }, // equip_icon_empty
    { 0, 1604,  946,   65,   62,    4,    6 }, // equip_icon_empty_0001
    { 0, 1671,  949,   65,   62,    5,    6 }, // equip_icon_empty_0002
    { 0, 1532, 1014,   64,   62,    6,    7 }, // equip_icon_empty_0003
    { 0, 1738, 1005,   64,   61,    6,    7 }, // equip_icon_empty_0004
    { 0, 1466, 1016,   64,   62,    6,    6 }, // equip_icon_empty_0005
    { 0, 1884,  916,   64,   62,    6,    6 }, // equip_icon_empty_0006
    { 0, 1604, 1010,   65,   62,    5,    6 }, // equip_icon_empty_0007
    { 0, 1815,  978,   64,   62,    6,    6 }, // equip_icon_empty_0008
    { 0, 1172, 2001,   36,   41,    4,    6 }, // equip_icon_list_0001
    { 0, 1750,  745,   36,   41,    6,    6 }, // equip_icon_list_0002
    { 0, 1095, 2001,   36,   44,    6,    3 }, // equip_icon_list_0003
    { 0, 1133, 2001,   37,   41,    4,    5 }, // equip_icon_list_0004
    { 0, 1671, 1013,   54,   55,    5,    5 }, // equip_E_0001
    { 0, 1881,  980,   50,   49,    6,    6 }, // equip_E_0002
    { 0, 1950,  916,   49,   55,    5,    1 }, // equip_E_0003
    { 0, 1950,  973,   48,   53,    6,    3 }, // equip_E_0004
    { 0, 1878,  608,   80,   74,    1,    8 }, // equip_icon_weapon_peashot_0001
    { 0, 1198,  879,   65,   66,    8,    8 }, // equip_icon_weapon_peashot_0002
    { 0, 1796,  241,   81,   81,    1,    1 }, // equip_icon_weapon_peashot_0003
    { 0, 1796,  483,   81,   73,    1,    9 }, // equip_icon_weapon_spread_0001
    { 0, 1872,  684,   73,   80,    9,    1 }, // equip_icon_weapon_spread_0002
    { 0, 1795,  719,   73,   80,    9,    1 }, // equip_icon_weapon_spread_0003
    { 0, 1272,  742,   68,   68,    7,    5 }, // equip_icon_weapon_homing_0001
    { 0, 1482,  742,   65,   68,    8,    5 }, // equip_icon_weapon_homing_0002
    { 0, 1796,  558,   80,   77,    1,    5 }, // equip_icon_weapon_homing_0003
    { 0, 1336,  876,   65,   66,    8,    8 }, // equip_icon_weapon_bouncer_0001
    { 0, 1265,  880,   65,   66,    8,    8 }, // equip_icon_weapon_bouncer_0002
    { 0, 1198,  947,   65,   66,    8,    8 }, // equip_icon_weapon_bouncer_0003
    { 0, 1549,  742,   65,   66,    8,    8 }, // equip_icon_weapon_charge_0001
    { 0, 1616,  742,   65,   66,    8,    8 }, // equip_icon_weapon_charge_0002
    { 0, 1412,  810,   66,   66,    7,    8 }, // equip_icon_weapon_charge_0003
    { 0, 1683,  745,   65,   66,    8,    8 }, // equip_icon_weapon_boomerang_0001
    { 0, 1750,  801,   65,   66,    8,    8 }, // equip_icon_weapon_boomerang_0002
    { 0, 1817,  842,   65,   66,    8,    8 }, // equip_icon_weapon_boomerang_0003
    { 0, 1549,  810,   65,   66,    8,    8 }, // equip_icon_weapon_peashot_grey_0001
    { 0, 1616,  810,   65,   66,    8,    8 }, // equip_icon_weapon_peashot_grey_0002
    { 0, 1683,  813,   65,   66,    8,    8 }, // equip_icon_weapon_peashot_grey_0003
    { 0, 1982,  208,   64,   67,    8,    6 }, // equip_icon_weapon_spread_grey_0001
    { 0, 1947,  690,   80,   73,    1,    9 }, // equip_icon_weapon_spread_grey_0002
    { 0, 1342,  810,   68,   64,    7,    9 }, // equip_icon_weapon_spread_grey_0003
    { 0, 1399, 1014,   65,   65,    8,    8 }, // equip_icon_weapon_homing_grey_0001
    { 0, 1332, 1080,   65,   65,    8,    8 }, // equip_icon_weapon_homing_grey_0002
    { 0, 1265, 1084,   65,   65,    8,    8 }, // equip_icon_weapon_homing_grey_0003
    { 0, 1879,  291,   81,   81,    1,    1 }, // equip_icon_weapon_bouncer_grey_0001
    { 0, 1946,  841,   74,   73,    7,    1 }, // equip_icon_weapon_bouncer_grey_0002
    { 0, 1796,  407,   81,   74,    1,    8 }, // equip_icon_weapon_bouncer_grey_0003
    { 0, 1198,  811,   68,   66,    7,    8 }, // equip_icon_weapon_charge_grey_0001
    { 0, 1947,  765,   74,   74,    8,    8 }, // equip_icon_weapon_charge_grey_0002
    { 0, 1342,  742,   68,   66,    7,    8 }, // equip_icon_weapon_charge_grey_0003
    { 0, 1796,  324,   81,   81,    1,    1 }, // equip_icon_weapon_boomerang_grey_0001
    { 0, 1962,  291,   81,   81,    1,    1 }, // equip_icon_weapon_boomerang_grey_0002
    { 0, 1750,  869,   65,   66,    8,    8 }, // equip_icon_weapon_boomerang_grey_0003
    { 0, 1480,  812,   65,   66,    8,    8 }, // equip_icon_super_beam_0001
    { 0, 1403,  878,   65,   66,    8,    8 }, // equip_icon_super_beam_0002
    { 0, 1268,  812,   66,   66,    7,    8 }, // equip_icon_super_beam_0003
    { 0, 1332,  944,   65,   66,    7,    8 }, // equip_icon_super_invincible_0001
    { 0, 1265,  948,   65,   66,    8,    8 }, // equip_icon_super_invincible_0002
    { 0, 1198, 1015,   65,   66,    8,    8 }, // equip_icon_super_invincible_0003
    { 0, 1817,  910,   65,   66,    7,    8 }, // equip_icon_super_ghost_0001
    { 0, 1547,  878,   65,   66,    7,    8 }, // equip_icon_super_ghost_0002
    { 0, 1614,  878,   65,   66,    8,    8 }, // equip_icon_super_ghost_0003
    { 0, 1879,  374,   81,   81,    1,    1 }, // equip_icon_charm_hp1_0001
    { 0, 1962,  374,   81,   74,    1,    8 }, // equip_icon_charm_hp1_0002
    { 0, 1962,  450,   81,   74,    1,    8 }, // equip_icon_charm_hp1_0003
    { 0, 1412,  742,   68,   66,    7,    8 }, // equip_icon_charm_coffee_0001
    { 0, 1681,  881,   65,   66,    8,    8 }, // equip_icon_charm_coffee_0002
    { 0, 1796,  637,   74,   80,    8,    1 }, // equip_icon_charm_coffee_0003
    { 0, 1879,  457,   74,   81,    8,    1 }, // equip_icon_charm_smoke-dash_0001
    { 0, 1713,  669,   80,   74,    1,    8 }, // equip_icon_charm_smoke-dash_0002
    { 0, 1960,  608,   74,   80,    8,    1 }, // equip_icon_charm_smoke-dash_0003
    { 0, 1466,  948,   64,   66,    9,    8 }, // equip_icon_charm_parry_slapper_0001
    { 0, 1748,  937,   65,   66,    8,    8 }, // equip_icon_charm_parry_slapper_0002
    { 0, 1470,  880,   65,   66,    8,    8 }, // equip_icon_charm_parry_slapper_0003
    { 0, 1399,  946,   65,   66,    8,    8 }, // equip_icon_charm_hp2_0001
    { 0, 1332, 1012,   65,   66,    8,    8 }, // equip_icon_charm_hp2_0002
    { 0, 1265, 1016,   65,   66,    8,    8 }, // equip_icon_charm_hp2_0003
    { 0, 1198, 1083,   65,   66,    8,    8 }, // equip_icon_charm_parry_attack_0001
    { 0, 1537,  946,   65,   66,    8,    8 }, // equip_icon_charm_parry_attack_0002
    { 0, 1870,  766,   74,   74,    8,    8 }, // equip_icon_charm_parry_attack_0003
};

struct EquipRect { int16_t w, h; };
static const EquipRect EQUIP_RECTS[EQ_FRAME_COUNT] = {
    {  595,  668 }, // ch_equip_front
    {  595,  668 }, // mm_equip_front
    {  595,  668 }, // generic_equip_front_title_noise
    {  111,  133 }, // mm_equip_front_(single_player_cover)
    {  595,  668 }, // ch_equip_back
    {  595,  668 }, // mm_equip_back
    {  595,  162 }, // ch_equip_back_title_noise
    {  595,  162 }, // mm_equip_back_title_noise
    {  595,  668 }, // generic_equip_back_6_icons
    {  595,  668 }, // generic_equip_back_super_icons
    {  595,  668 }, // generic_equip_back_9_icons
    {  100,  100 }, // equip_menu_selector_0001
    {  100,  100 }, // equip_menu_selector_0002
    {  100,  100 }, // equip_menu_selector_0003
    {   79,   79 }, // equip_icon_sheen_0001
    {   79,   79 }, // equip_icon_sheen_0002
    {   79,   79 }, // equip_icon_sheen_0003
    {   79,   79 }, // equip_icon_sheen_0004
    {   79,   79 }, // equip_icon_sheen_0005
    {   80,   80 }, // equip_icon_empty
    {   73,   73 }, // equip_icon_empty_0001
    {   73,   73 }, // equip_icon_empty_0002
    {   73,   73 }, // equip_icon_empty_0003
    {   73,   73 }, // equip_icon_empty_0004
    {   73,   73 }, // equip_icon_empty_0005
    {   73,   73 }, // equip_icon_empty_0006
    {   73,   73 }, // equip_icon_empty_0007
    {   73,   73 }, // equip_icon_empty_0008
    {   45,   50 }, // equip_icon_list_0001
    {   45,   50 }, // equip_icon_list_0002
    {   45,   50 }, // equip_icon_list_0003
    {   45,   50 }, // equip_icon_list_0004
    {   57,   58 }, // equip_E_0001
    {   57,   58 }, // equip_E_0002
    {   57,   58 }, // equip_E_0003
    {   57,   58 }, // equip_E_0004
    {   80,   80 }, // equip_icon_weapon_peashot_0001
    {   80,   80 }, // equip_icon_weapon_peashot_0002
    {   80,   80 }, // equip_icon_weapon_peashot_0003
    {   80,   80 }, // equip_icon_weapon_spread_0001
    {   80,   80 }, // equip_icon_weapon_spread_0002
    {   80,   80 }, // equip_icon_weapon_spread_0003
    {   80,   80 }, // equip_icon_weapon_homing_0001
    {   80,   80 }, // equip_icon_weapon_homing_0002
    {   80,   80 }, // equip_icon_weapon_homing_0003
    {   80,   80 }, // equip_icon_weapon_bouncer_0001
    {   80,   80 }, // equip_icon_weapon_bouncer_0002
    {   80,   80 }, // equip_icon_weapon_bouncer_0003
    {   80,   80 }, // equip_icon_weapon_charge_0001
    {   80,   80 }, // equip_icon_weapon_charge_0002
    {   80,   80 }, // equip_icon_weapon_charge_0003
    {   80,   80 }, // equip_icon_weapon_boomerang_0001
    {   80,   80 }, // equip_icon_weapon_boomerang_0002
    {   80,   80 }, // equip_icon_weapon_boomerang_0003
    {   80,   80 }, // equip_icon_weapon_peashot_grey_0001
    {   80,   80 }, // equip_icon_weapon_peashot_grey_0002
    {   80,   80 }, // equip_icon_weapon_peashot_grey_0003
    {   80,   80 }, // equip_icon_weapon_spread_grey_0001
    {   80,   80 }, // equip_icon_weapon_spread_grey_0002
    {   80,   80 }, // equip_icon_weapon_spread_grey_0003
    {   80,   80 }, // equip_icon_weapon_homing_grey_0001
    {   80,   80 }, // equip_icon_weapon_homing_grey_0002
    {   80,   80 }, // equip_icon_weapon_homing_grey_0003
    {   80,   80 }, // equip_icon_weapon_bouncer_grey_0001
    {   80,   80 }, // equip_icon_weapon_bouncer_grey_0002
    {   80,   80 }, // equip_icon_weapon_bouncer_grey_0003
    {   80,   80 }, // equip_icon_weapon_charge_grey_0001
    {   80,   80 }, // equip_icon_weapon_charge_grey_0002
    {   80,   80 }, // equip_icon_weapon_charge_grey_0003
    {   80,   80 }, // equip_icon_weapon_boomerang_grey_0001
    {   80,   80 }, // equip_icon_weapon_boomerang_grey_0002
    {   80,   80 }, // equip_icon_weapon_boomerang_grey_0003
    {   80,   80 }, // equip_icon_super_beam_0001
    {   80,   80 }, // equip_icon_super_beam_0002
    {   80,   80 }, // equip_icon_super_beam_0003
    {   80,   80 }, // equip_icon_super_invincible_0001
    {   80,   80 }, // equip_icon_super_invincible_0002
    {   80,   80 }, // equip_icon_super_invincible_0003
    {   80,   80 }, // equip_icon_super_ghost_0001
    {   80,   80 }, // equip_icon_super_ghost_0002
    {   80,   80 }, // equip_icon_super_ghost_0003
    {   80,   80 }, // equip_icon_charm_hp1_0001
    {   80,   80 }, // equip_icon_charm_hp1_0002
    {   80,   80 }, // equip_icon_charm_hp1_0003
    {   80,   80 }, // equip_icon_charm_coffee_0001
    {   80,   80 }, // equip_icon_charm_coffee_0002
    {   80,   80 }, // equip_icon_charm_coffee_0003
    {   80,   80 }, // equip_icon_charm_smoke-dash_0001
    {   80,   80 }, // equip_icon_charm_smoke-dash_0002
    {   80,   80 }, // equip_icon_charm_smoke-dash_0003
    {   80,   80 }, // equip_icon_charm_parry_slapper_0001
    {   80,   80 }, // equip_icon_charm_parry_slapper_0002
    {   80,   80 }, // equip_icon_charm_parry_slapper_0003
    {   80,   80 }, // equip_icon_charm_hp2_0001
    {   80,   80 }, // equip_icon_charm_hp2_0002
    {   80,   80 }, // equip_icon_charm_hp2_0003
    {   80,   80 }, // equip_icon_charm_parry_attack_0001
    {   80,   80 }, // equip_icon_charm_parry_attack_0002
    {   80,   80 }, // equip_icon_charm_parry_attack_0003
};
