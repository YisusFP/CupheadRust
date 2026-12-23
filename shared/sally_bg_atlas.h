#pragma once
#include "atlas_types.h"
// tools/pack_sally_atlas.py
namespace sally_bg {
constexpr int pages = 13;
enum Clip { Frame0, Frame1, Frame2, Frame3, Frame4, Frame5, Frame6, Frame7, Frame8, Frame9, Frame10, Curtain0, Curtain1, Church0, Church1, Church2, Church3, Church4, Church5, Church6, Church7, Church8, Church9, Church10, Church11, Church12, Church13, Church14, Church15, Church16, House0, House1, House2, House3, House4, House5, Nunnery0, Nunnery1, Nunnery2, Nunnery3, Nunnery4, Nunnery5, Nunnery6, Nunnery7, Nunnery8, Purgatory0, Purgatory1, Purgatory2, Purgatory3, Purgatory4, Purgatory5, Purgatory6, Purgatory7, Purgatory8, Purgatory9, Purgatory10, Purgatory11, Purgatory12, Purgatory13, Purgatory14, Purgatory15, Purgatory16, Purgatory17, Purgatory18, Purgatory19, Purgatory20, Purgatory21, Purgatory22, Purgatory23, Purgatory24, Purgatory25, Purgatory26, Purgatory27, Purgatory28, Purgatory29, Purgatory30, Finale0, Finale1, Finale2, Finale3, Finale4, Finale5, Finale6, Finale7, Finale8, Finale9, Finale10, Finale11, Finale12, Finale13, Finale14, Finale15, CupidLeft, CupidRight, Chandelier, Car, Cloud1, CloudShade1, Cloud2, CloudShade2, Cloud3, CloudShade3, Crowd0, Crowd1, Crowd2, Crowd3, Crowd4 };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // Frame0
    {1, 1, 12.00000f, true}, // Frame1
    {2, 1, 12.00000f, true}, // Frame2
    {3, 1, 12.00000f, true}, // Frame3
    {4, 1, 12.00000f, true}, // Frame4
    {5, 1, 12.00000f, true}, // Frame5
    {6, 1, 12.00000f, true}, // Frame6
    {7, 1, 12.00000f, true}, // Frame7
    {8, 1, 12.00000f, true}, // Frame8
    {9, 1, 12.00000f, true}, // Frame9
    {10, 1, 12.00000f, true}, // Frame10
    {11, 1, 12.00000f, true}, // Curtain0
    {12, 1, 12.00000f, true}, // Curtain1
    {13, 1, 12.00000f, true}, // Church0
    {14, 1, 12.00000f, true}, // Church1
    {15, 1, 12.00000f, true}, // Church2
    {16, 1, 12.00000f, true}, // Church3
    {17, 1, 12.00000f, true}, // Church4
    {18, 1, 12.00000f, true}, // Church5
    {19, 1, 12.00000f, true}, // Church6
    {20, 1, 12.00000f, true}, // Church7
    {21, 1, 12.00000f, true}, // Church8
    {22, 1, 12.00000f, true}, // Church9
    {23, 1, 12.00000f, true}, // Church10
    {24, 1, 12.00000f, true}, // Church11
    {25, 1, 12.00000f, true}, // Church12
    {26, 1, 12.00000f, true}, // Church13
    {27, 1, 12.00000f, true}, // Church14
    {28, 1, 12.00000f, true}, // Church15
    {29, 1, 12.00000f, true}, // Church16
    {30, 1, 12.00000f, true}, // House0
    {31, 1, 12.00000f, true}, // House1
    {32, 1, 12.00000f, true}, // House2
    {33, 1, 12.00000f, true}, // House3
    {34, 1, 12.00000f, true}, // House4
    {35, 1, 12.00000f, true}, // House5
    {36, 1, 12.00000f, true}, // Nunnery0
    {37, 1, 12.00000f, true}, // Nunnery1
    {38, 1, 12.00000f, true}, // Nunnery2
    {39, 1, 12.00000f, true}, // Nunnery3
    {40, 1, 12.00000f, true}, // Nunnery4
    {41, 1, 12.00000f, true}, // Nunnery5
    {42, 1, 12.00000f, true}, // Nunnery6
    {43, 1, 12.00000f, true}, // Nunnery7
    {44, 1, 12.00000f, true}, // Nunnery8
    {45, 1, 12.00000f, true}, // Purgatory0
    {46, 1, 12.00000f, true}, // Purgatory1
    {47, 1, 12.00000f, true}, // Purgatory2
    {48, 1, 12.00000f, true}, // Purgatory3
    {49, 1, 12.00000f, true}, // Purgatory4
    {50, 1, 12.00000f, true}, // Purgatory5
    {51, 1, 12.00000f, true}, // Purgatory6
    {52, 1, 12.00000f, true}, // Purgatory7
    {53, 1, 12.00000f, true}, // Purgatory8
    {54, 1, 12.00000f, true}, // Purgatory9
    {55, 1, 12.00000f, true}, // Purgatory10
    {56, 1, 12.00000f, true}, // Purgatory11
    {57, 1, 12.00000f, true}, // Purgatory12
    {58, 1, 12.00000f, true}, // Purgatory13
    {59, 1, 12.00000f, true}, // Purgatory14
    {60, 1, 12.00000f, true}, // Purgatory15
    {61, 1, 12.00000f, true}, // Purgatory16
    {62, 1, 12.00000f, true}, // Purgatory17
    {63, 1, 12.00000f, true}, // Purgatory18
    {64, 1, 12.00000f, true}, // Purgatory19
    {65, 1, 12.00000f, true}, // Purgatory20
    {66, 1, 12.00000f, true}, // Purgatory21
    {67, 1, 12.00000f, true}, // Purgatory22
    {68, 1, 12.00000f, true}, // Purgatory23
    {69, 1, 12.00000f, true}, // Purgatory24
    {70, 1, 12.00000f, true}, // Purgatory25
    {71, 1, 12.00000f, true}, // Purgatory26
    {72, 1, 12.00000f, true}, // Purgatory27
    {73, 1, 12.00000f, true}, // Purgatory28
    {74, 1, 12.00000f, true}, // Purgatory29
    {75, 1, 12.00000f, true}, // Purgatory30
    {76, 1, 12.00000f, true}, // Finale0
    {77, 1, 12.00000f, true}, // Finale1
    {78, 1, 12.00000f, true}, // Finale2
    {79, 1, 12.00000f, true}, // Finale3
    {80, 1, 12.00000f, true}, // Finale4
    {81, 1, 12.00000f, true}, // Finale5
    {82, 1, 12.00000f, true}, // Finale6
    {83, 1, 12.00000f, true}, // Finale7
    {84, 1, 12.00000f, true}, // Finale8
    {85, 1, 12.00000f, true}, // Finale9
    {86, 1, 12.00000f, true}, // Finale10
    {87, 1, 12.00000f, true}, // Finale11
    {88, 1, 12.00000f, true}, // Finale12
    {89, 1, 12.00000f, true}, // Finale13
    {90, 1, 12.00000f, true}, // Finale14
    {91, 1, 12.00000f, true}, // Finale15
    {92, 1, 12.00000f, true}, // CupidLeft
    {93, 1, 12.00000f, true}, // CupidRight
    {94, 1, 12.00000f, true}, // Chandelier
    {95, 1, 12.00000f, true}, // Car
    {96, 1, 12.00000f, true}, // Cloud1
    {97, 1, 12.00000f, true}, // CloudShade1
    {98, 1, 12.00000f, true}, // Cloud2
    {99, 1, 12.00000f, true}, // CloudShade2
    {100, 1, 12.00000f, true}, // Cloud3
    {101, 1, 12.00000f, true}, // CloudShade3
    {102, 5, 12.00000f, true}, // Crowd0
    {107, 5, 12.00000f, true}, // Crowd1
    {112, 5, 12.00000f, true}, // Crowd2
    {117, 5, 12.00000f, true}, // Crowd3
    {122, 6, 12.00000f, true}, // Crowd4
};
static constexpr SpriteFrame frames[] = {
    { 0, 2, 1518, 1563, 172, -780, 70 }, // sally_bg_fg_far_floor
    { 0, 2, 1692, 1563, 149, -781, 127 }, // sally_bg_fg_mid_floor
    { 0, 2, 671, 1563, 376, -780, 123 }, // sally_bg_fg_near_floor
    { 0, 2, 2, 1563, 667, -780, -345 }, // sally_bg_stage-side_curtains
    { 0, 2, 1843, 529, 200, -264, 128 }, // sally_bg_stage_spotlight_all_acts
    { 1, 2, 2, 1511, 407, -780, 96 }, // sally_bg_stage_lights_overlay
    { 0, 2, 1284, 1563, 232, -780, 267 }, // sally_bg_stage_lights_shine
    { 0, 533, 1843, 173, 133, 489, 284 }, // sally_bg_stage_lights_shine_flicker_02
    { 0, 708, 1843, 114, 97, -291, 325 }, // sally_bg_stage_lights_shine_flicker_01
    { 0, 2, 1049, 1563, 233, -780, 269 }, // sally_bg_stage_lights_topper
    { 1, 2, 411, 1195, 222, -677, -368 }, // sally_bg_stage_fg_ropes
    { 2, 2, 2, 1527, 599, -768, -311 }, // sally_bg_stage_asbestos_shadow
    { 2, 2, 603, 1487, 640, -754, -357 }, // sally_bg_stage_asbestos_curtain
    { 4, 2, 2, 1072, 437, -536, -217 }, // sally_bg_church_sky
    { 3, 2, 797, 1160, 491, -579, -244 }, // sally_bg_church_backdrop
    { 3, 2, 1902, 179, 144, -90, -71 }, // sally_bg_church_pulpit
    { 3, 1146, 1673, 49, 233, -25, 6 }, // sally_bg_church_lanterns_03
    { 3, 1094, 1673, 50, 238, -25, 1 }, // sally_bg_church_lanterns_01
    { 3, 457, 1902, 104, 100, -52, -51 }, // sally_bg_church_lantern_glow_01
    { 3, 563, 1902, 102, 99, -51, -49 }, // sally_bg_church_lantern_glow_03
    { 3, 2, 2, 1564, 611, -782, -305 }, // sally_bg_church_side_curtains
    { 3, 2, 615, 1403, 180, -701, -89 }, // sally_bg_church_pews
    { 3, 944, 1673, 51, 293, -26, 1 }, // sally_bg_church_lanterns_05
    { 3, 997, 1673, 43, 276, -23, 5 }, // sally_bg_church_lanterns_02
    { 3, 1042, 1673, 50, 247, -25, 1 }, // sally_bg_church_lanterns_04
    { 3, 183, 1902, 149, 144, -74, -71 }, // sally_bg_church_lantern_glow_05
    { 3, 334, 1902, 121, 117, -61, -58 }, // sally_bg_church_lantern_glow_02
    { 3, 1094, 1913, 134, 131, -67, -65 }, // sally_bg_church_lantern_glow_04
    { 3, 2, 1290, 1156, 381, -577, -188 }, // sally_bg_church_banner
    { 3, 2, 1673, 940, 227, -469, -112 }, // sally_bg_church_roof
    { 5, 2, 2, 1497, 481, -747, -239 }, // sally_bg_house_sky_trees
    { 5, 1120, 740, 856, 206, -437, -232 }, // sally_bg_house_windows
    { 6, 2, 2, 1061, 563, -544, -323 }, // sally_bg_house_building
    { 5, 2, 485, 1466, 253, -732, -125 }, // sally_bg_church_car_fence_bushes
    { 5, 2, 740, 1116, 778, -557, -388 }, // sally_bg_house_light_rays
    { 5, 2, 1520, 1080, 122, -539, -60 }, // sally_bg_house_fg_leaves
    { 7, 2, 927, 1497, 437, -747, -217 }, // sally_bg_nunnery_sky
    { 7, 2, 1366, 1328, 435, -663, -217 }, // sally_bg_nunnery_tree_statue
    { 8, 1005, 868, 852, 215, -431, -239 }, // sally_bg_nunnery_building_windows
    { 8, 1005, 868, 852, 215, -431, -239 }, // sally_bg_nunnery_building_windows
    { 8, 2, 868, 1001, 553, -515, -320 }, // sally_bg_nunnery_building
    { 7, 1561, 2, 200, 373, -97, -185 }, // sally_bg_nunnery_angel_statue
    { 7, 2, 1803, 1323, 186, -661, -92 }, // sally_bg_nunnery_bushes
    { 7, 2, 2, 1557, 923, -778, -461 }, // sally_bg_nunnery_light_rays_02
    { 8, 2, 2, 1470, 864, -733, -431 }, // sally_bg_nunnery_light_rays_01
    { 9, 2, 1449, 713, 555, -355, -276 }, // sally_bg_purgatory_back_sky
    { 9, 1376, 266, 81, 203, -40, 1 }, // sally_bg_purgatory_back_left_fire_shadow
    { 9, 1979, 2, 62, 121, -31, -62 }, // sally_bg_purgatory_back_moon_shadow
    { 9, 1588, 263, 59, 188, -29, -97 }, // sally_bg_purgatory_back_moon
    { 9, 2, 872, 1334, 575, -666, -286 }, // sally_bg_purgatory_back_clouds
    { 9, 1052, 1449, 340, 419, -169, -208 }, // sally_bg_purgatory_cloud_03_shadow
    { 9, 1491, 2, 115, 259, -58, 1 }, // sally_bg_purgatory_right_fire_shadows_for_fire_03
    { 9, 1657, 2, 319, 404, -158, -201 }, // sally_bg_purgatory_cloud_01_shadow
    { 9, 2, 390, 1336, 480, -667, -239 }, // sally_bg_purgatory_mid_clouds
    { 9, 2, 390, 1336, 480, -667, -239 }, // sally_bg_purgatory_mid_clouds
    { 9, 1338, 872, 317, 410, -157, -204 }, // sally_bg_purgatory_cloud_01
    { 9, 1657, 2, 319, 404, -158, -201 }, // sally_bg_purgatory_cloud_01_shadow
    { 9, 1657, 408, 320, 388, -159, -193 }, // sally_bg_purgatory_cloud_02_shadow
    { 9, 1657, 798, 318, 383, -158, -191 }, // sally_bg_purgatory_cloud_02
    { 9, 1657, 798, 318, 383, -158, -191 }, // sally_bg_purgatory_cloud_02
    { 9, 2, 390, 1336, 480, -667, -239 }, // sally_bg_purgatory_mid_clouds
    { 9, 1491, 263, 95, 204, -47, 1 }, // sally_bg_purgatory_mid_fire_shadow
    { 9, 717, 1449, 333, 424, -165, -211 }, // sally_bg_purgatory_cloud_03
    { 9, 2, 2, 1372, 386, -685, -192 }, // sally_bg_purgatory_fg_clouds
    { 9, 2, 2, 1372, 386, -685, -192 }, // sally_bg_purgatory_fg_clouds
    { 9, 1539, 469, 86, 201, -44, 1 }, // sally_bg_purgatory_fire_04
    { 9, 1491, 2, 115, 259, -58, 1 }, // sally_bg_purgatory_right_fire_shadows_for_fire_03
    { 9, 1376, 2, 113, 262, -57, 1 }, // sally_bg_purgatory_fire_03
    { 9, 1340, 471, 86, 201, -43, 1 }, // sally_bg_purgatory_fire_02
    { 9, 1491, 263, 95, 204, -47, 1 }, // sally_bg_purgatory_mid_fire_shadow
    { 9, 1657, 798, 318, 383, -158, -191 }, // sally_bg_purgatory_cloud_02
    { 9, 1459, 469, 78, 202, -39, 7 }, // sally_bg_purgatory_fire_01
    { 10, 2, 2, 867, 637, -435, -318 }, // sally_bg_purgatory_stationary_light
    { 9, 1657, 798, 318, 383, -158, -191 }, // sally_bg_purgatory_cloud_02
    { 9, 1052, 1449, 340, 419, -169, -208 }, // sally_bg_purgatory_cloud_03_shadow
    { 9, 1052, 1449, 340, 419, -169, -208 }, // sally_bg_purgatory_cloud_03_shadow
    { 11, 2, 2, 1187, 579, -592, -288 }, // sally_bg_finale_sky
    { 11, 1191, 386, 337, 212, -167, -105 }, // sally_bg_finale_right_bush
    { 11, 939, 973, 189, 65, -93, -31 }, // sally_bg_finale_fallen_cloud
    { 11, 939, 1040, 187, 73, -92, -35 }, // sally_bg_finale_fallen_lantern
    { 11, 1477, 956, 245, 212, -121, -105 }, // sally_bg_finale_angled_bush
    { 11, 1674, 2, 259, 400, -128, -199 }, // sally_bg_finale_angel_statue
    { 11, 1191, 2, 481, 382, -239, -190 }, // sally_bg_finale_right_clouds
    { 11, 2, 1265, 321, 611, -159, -304 }, // sally_bg_finale_left_curtain
    { 11, 1488, 684, 317, 270, -157, 1 }, // sally_bg_finale_cloud_02_shadow
    { 11, 1530, 404, 332, 278, -165, 1 }, // sally_bg_finale_cloud_01_shadow
    { 11, 1159, 876, 316, 276, -157, 1 }, // sally_bg_finale_cloud_02
    { 11, 1159, 600, 327, 274, -162, 1 }, // sally_bg_finale_cloud_01
    { 11, 2, 583, 1155, 388, -577, -193 }, // sally_bg_finale_banner
    { 11, 1935, 2, 93, 207, -47, 2 }, // sally_bg_finale_fire
    { 11, 2, 1878, 332, 154, -165, -76 }, // sally_bg_finale_fence
    { 11, 2, 973, 935, 290, -467, -143 }, // sally_bg_finale_roof
    { 12, 324, 213, 197, 374, -85, 5 }, // sally_bg_stage_church_cupids_left
    { 12, 523, 511, 196, 373, -111, 1 }, // sally_bg_stage_church_cupids_right
    { 12, 1225, 2, 392, 138, -195, -69 }, // sally_bg_church_chandelier
    { 12, 2, 2, 567, 209, -208, -104 }, // sally_bg_church_car
    { 12, 571, 2, 316, 507, -157, -252 }, // sally_bg_church_cloud_1
    { 12, 2, 213, 320, 483, -159, -241 }, // sally_bg_church_cloud_1_shadow
    { 12, 889, 406, 319, 385, -158, -191 }, // sally_bg_church_cloud_2
    { 12, 1225, 142, 317, 387, -157, -192 }, // sally_bg_church_cloud_2_shadow
    { 12, 889, 2, 334, 402, -166, -200 }, // sally_bg_church_cloud_3
    { 12, 1619, 2, 337, 391, -167, -194 }, // sally_bg_church_cloud_3_shadow
    { 12, 353, 765, 153, 186, -78, -89 }, // sally_ph1-2-3_crowd_cane_a_0001
    { 12, 2, 1036, 148, 184, -71, -92 }, // sally_ph1-2-3_crowd_cane_a_0002
    { 12, 721, 511, 150, 198, -67, -107 }, // sally_ph1-2-3_crowd_cane_a_0003
    { 12, 103, 698, 143, 191, -59, -117 }, // sally_ph1-2-3_crowd_cane_a_0004
    { 12, 721, 711, 137, 195, -57, -121 }, // sally_ph1-2-3_crowd_cane_a_0005
    { 12, 1648, 395, 176, 175, -81, -69 }, // sally_ph1-2-3_crowd_clap_one_a_0001
    { 12, 2, 892, 189, 142, -92, -34 }, // sally_ph1-2-3_crowd_clap_one_a_0002
    { 12, 1826, 555, 141, 170, -81, -65 }, // sally_ph1-2-3_crowd_clap_one_a_0003
    { 12, 627, 886, 91, 180, -41, -82 }, // sally_ph1-2-3_crowd_clap_one_a_0004
    { 12, 193, 958, 97, 185, -58, -80 }, // sally_ph1-2-3_crowd_clap_one_a_0005
    { 12, 2, 698, 99, 192, -73, -77 }, // sally_ph1-2-3_crowd_clap_two_a_0001
    { 12, 248, 765, 103, 191, -71, -75 }, // sally_ph1-2-3_crowd_clap_two_a_0002
    { 12, 1210, 531, 127, 181, -70, -70 }, // sally_ph1-2-3_crowd_clap_two_a_0003
    { 12, 1648, 572, 136, 166, -71, -62 }, // sally_ph1-2-3_crowd_clap_two_a_0004
    { 12, 508, 886, 117, 186, -70, -79 }, // sally_ph1-2-3_crowd_clap_two_a_0005
    { 12, 1786, 727, 151, 164, -77, -76 }, // sally_ph1-2-3_crowd_clap_three_b_0001
    { 12, 1442, 531, 96, 177, -42, -81 }, // sally_ph1-2-3_crowd_clap_three_b_0002
    { 12, 1544, 395, 102, 184, -45, -82 }, // sally_ph1-2-3_crowd_clap_three_b_0003
    { 12, 1339, 531, 101, 177, -48, -78 }, // sally_ph1-2-3_crowd_clap_three_b_0004
    { 12, 324, 589, 192, 174, -96, -81 }, // sally_ph1-2-3_crowd_clap_three_b_0005
    { 12, 450, 953, 52, 173, -26, -72 }, // sally_ph1-2-3_crowd_fist_a_0001
    { 12, 1544, 142, 56, 203, -29, -100 }, // sally_ph1-2-3_crowd_fist_a_0002
    { 12, 1958, 193, 78, 187, -38, -101 }, // sally_ph1-2-3_crowd_fist_a_0003
    { 12, 1958, 2, 88, 189, -43, -100 }, // sally_ph1-2-3_crowd_fist_a_0004
    { 12, 353, 953, 95, 186, -48, -94 }, // sally_ph1-2-3_crowd_fist_a_0005
    { 12, 1958, 382, 82, 171, -43, -81 }, // sally_ph1-2-3_crowd_fist_a_0006
};
enum Group { Frame, Curtain, Church, House, Nunnery, Purgatory, Finale, Props, GROUPS };
static constexpr int group_first[] = {0, 2, 3, 5, 7, 9, 11, 12};
static constexpr int group_count[] = {2, 1, 2, 2, 2, 2, 1, 1};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7};
static constexpr float clip_scale[] = {1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 0.97479f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 0.94118f, 0.94231f, 0.97170f, 0.97115f, 1.00000f, 1.00000f, 0.94340f, 0.93750f, 0.94231f, 1.00000f, 0.97561f, 0.97794f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 0.96429f, 0.95312f, 0.95161f, 1.00000f, 1.00000f, 0.97436f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 0.96907f, 1.00000f, 1.00000f, 1.00000f, 0.97701f, 0.97436f, 0.97391f, 0.96591f, 0.96907f, 1.00000f, 0.96250f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 0.96842f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 1.00000f, 0.98039f, 0.97973f, 0.97541f, 0.97196f, 0.96488f};
struct Layer { uint16_t clip; float x, y; int8_t layer; uint8_t order; };
static constexpr Layer frame_layers[] = {
    {Frame0, 8.1f, 53.0f, -1, 0}, // sally_bg_fg_far_floor
    {Frame1, 43.6f, 54.4f, -1, 5}, // sally_bg_fg_mid_floor
    {Frame2, 8.1f, 53.0f, -1, 10}, // sally_bg_fg_near_floor
    {Frame3, 12.1f, 66.0f, 0, 5}, // sally_bg_stage-side_curtains
    {Frame4, 4.1f, 350.0f, 0, 10}, // sally_bg_stage_spotlight_all_acts
    {Frame5, 8.1f, 92.0f, 6, 10}, // sally_bg_stage_lights_overlay
    {Frame6, 8.1f, 55.0f, 6, 15}, // sally_bg_stage_lights_shine
    {Frame7, 8.1f, 54.0f, 6, 20}, // sally_bg_stage_lights_shine_flicker_02
    {Frame8, 8.1f, 54.0f, 6, 25}, // sally_bg_stage_lights_shine_flicker_01
    {Frame9, 8.1f, 55.0f, 6, 30}, // sally_bg_stage_lights_topper
    {Frame10, -4.9f, 61.0f, 6, 40}, // sally_bg_stage_fg_ropes
};
static constexpr Layer curtain_layers[] = {
    {Curtain0, 8.1f, 71.0f, 0, 0}, // sally_bg_stage_asbestos_shadow
    {Curtain1, 8.1f, 71.0f, 0, 1}, // sally_bg_stage_asbestos_curtain
};
static constexpr Layer church_layers[] = {
    {Church0, -56.3f, 183.0f, -1, 0}, // sally_bg_church_sky
    {Church1, -6.3f, 165.0f, -1, 35}, // sally_bg_church_backdrop
    {Church2, -7.3f, -17.0f, -1, 50}, // sally_bg_church_pulpit
    {Church3, -402.3f, 391.0f, -1, 51}, // sally_bg_church_lanterns_03
    {Church4, 154.7f, 399.0f, -1, 51}, // sally_bg_church_lanterns_01
    {Church5, 157.7f, 196.0f, -1, 52}, // sally_bg_church_lantern_glow_01
    {Church6, -400.3f, 179.0f, -1, 52}, // sally_bg_church_lantern_glow_03
    {Church7, -14.3f, 222.0f, -1, 55}, // sally_bg_church_side_curtains
    {Church8, -12.3f, -103.0f, -1, 65}, // sally_bg_church_pews
    {Church9, 337.7f, 376.4f, -1, 70}, // sally_bg_church_lanterns_05
    {Church10, -350.3f, 387.0f, -1, 70}, // sally_bg_church_lanterns_02
    {Church11, 216.7f, 369.0f, -1, 70}, // sally_bg_church_lanterns_04
    {Church12, 335.7f, 118.4f, -1, 75}, // sally_bg_church_lantern_glow_05
    {Church13, -351.3f, 134.0f, -1, 75}, // sally_bg_church_lantern_glow_02
    {Church14, 213.7f, 161.0f, -1, 75}, // sally_bg_church_lantern_glow_04
    {Church15, 23.7f, 250.0f, -1, 85}, // sally_bg_church_banner
    {Church16, 3.7f, 338.0f, -1, 90}, // sally_bg_church_roof
};
static constexpr Layer house_layers[] = {
    {House0, 18.1f, 146.0f, -1, 0}, // sally_bg_house_sky_trees
    {House1, 18.1f, 73.0f, -1, 5}, // sally_bg_house_windows
    {House2, 18.1f, 73.0f, -1, 10}, // sally_bg_house_building
    {House3, -12.9f, -74.0f, -1, 15}, // sally_bg_church_car_fence_bushes
    {House4, 18.1f, 168.0f, -1, 20}, // sally_bg_house_light_rays
    {House5, 18.1f, 369.0f, -1, 25}, // sally_bg_house_fg_leaves
};
static constexpr Layer nunnery_layers[] = {
    {Nunnery0, 17.1f, 113.0f, -1, 0}, // sally_bg_nunnery_sky
    {Nunnery1, 80.0f, 64.0f, -1, 5}, // sally_bg_nunnery_tree_statue
    {Nunnery2, 17.1f, 68.0f, -1, 6}, // sally_bg_nunnery_building_windows
    {Nunnery3, 17.1f, 68.0f, -1, 9}, // sally_bg_nunnery_building_windows
    {Nunnery4, 17.1f, 68.0f, -1, 9}, // sally_bg_nunnery_building
    {Nunnery5, 548.0f, 30.0f, -1, 15}, // sally_bg_nunnery_angel_statue
    {Nunnery6, 17.1f, -84.0f, -1, 30}, // sally_bg_nunnery_bushes
    {Nunnery7, 17.1f, 304.0f, -1, 35}, // sally_bg_nunnery_light_rays_02
    {Nunnery8, 17.1f, 119.0f, -1, 40}, // sally_bg_nunnery_light_rays_01
};
static constexpr Layer purgatory_layers[] = {
    {Purgatory0, -49.1f, 189.8f, -1, 0}, // sally_bg_purgatory_back_sky
    {Purgatory1, -142.1f, 328.8f, -1, 5}, // sally_bg_purgatory_back_left_fire_shadow
    {Purgatory2, 83.9f, 243.8f, -1, 10}, // sally_bg_purgatory_back_moon_shadow
    {Purgatory3, 75.9f, 283.8f, -1, 15}, // sally_bg_purgatory_back_moon
    {Purgatory4, 18.1f, 143.8f, -1, 20}, // sally_bg_purgatory_back_clouds
    {Purgatory5, -369.0f, 371.4f, -1, 30}, // sally_bg_purgatory_cloud_03_shadow
    {Purgatory6, 417.8f, 465.8f, -1, 30}, // sally_bg_purgatory_right_fire_shadows_for_fire_03
    {Purgatory7, 282.9f, 364.8f, -1, 40}, // sally_bg_purgatory_cloud_01_shadow
    {Purgatory8, 52.9f, 104.8f, -1, 45}, // sally_bg_purgatory_mid_clouds
    {Purgatory9, 52.9f, 104.8f, -1, 63}, // sally_bg_purgatory_mid_clouds
    {Purgatory10, 269.9f, 355.8f, -1, 75}, // sally_bg_purgatory_cloud_01
    {Purgatory11, 269.9f, 352.9f, -1, 75}, // sally_bg_purgatory_cloud_01_shadow
    {Purgatory12, -248.1f, 371.8f, -1, 85}, // sally_bg_purgatory_cloud_02_shadow
    {Purgatory13, -227.1f, 373.8f, -1, 90}, // sally_bg_purgatory_cloud_02
    {Purgatory14, -227.1f, 373.8f, -1, 90}, // sally_bg_purgatory_cloud_02
    {Purgatory15, 52.9f, 104.8f, -1, 90}, // sally_bg_purgatory_mid_clouds
    {Purgatory16, 510.2f, 259.3f, -1, 100}, // sally_bg_purgatory_mid_fire_shadow
    {Purgatory17, -346.7f, 377.8f, -1, 105}, // sally_bg_purgatory_cloud_03
    {Purgatory18, 18.1f, 10.8f, -1, 110}, // sally_bg_purgatory_fg_clouds
    {Purgatory19, 18.1f, 10.8f, -1, 110}, // sally_bg_purgatory_fg_clouds
    {Purgatory20, 277.9f, 371.8f, -1, 120}, // sally_bg_purgatory_fire_04
    {Purgatory21, 410.3f, 465.8f, -1, 125}, // sally_bg_purgatory_right_fire_shadows_for_fire_03
    {Purgatory22, 400.9f, 452.8f, -1, 130}, // sally_bg_purgatory_fire_03
    {Purgatory23, 491.4f, 252.8f, -1, 135}, // sally_bg_purgatory_fire_02
    {Purgatory24, 503.6f, 247.3f, -1, 136}, // sally_bg_purgatory_mid_fire_shadow
    {Purgatory25, -227.1f, 373.8f, -1, 139}, // sally_bg_purgatory_cloud_02
    {Purgatory26, -134.1f, 407.8f, -1, 140}, // sally_bg_purgatory_fire_01
    {Purgatory27, -21.1f, 73.8f, -1, 145}, // sally_bg_purgatory_stationary_light
    {Purgatory28, -227.1f, 373.8f, -1, 199}, // sally_bg_purgatory_cloud_02
    {Purgatory29, -346.7f, 377.8f, -1, 200}, // sally_bg_purgatory_cloud_03_shadow
    {Purgatory30, -369.0f, 371.4f, 0, 1}, // sally_bg_purgatory_cloud_03_shadow
};
static constexpr Layer finale_layers[] = {
    {Finale0, 83.0f, 181.0f, -1, 1}, // sally_bg_finale_sky
    {Finale1, 438.1f, -11.8f, -1, 5}, // sally_bg_finale_right_bush
    {Finale2, -287.0f, -103.0f, -1, 10}, // sally_bg_finale_fallen_cloud
    {Finale3, 241.7f, -90.8f, -1, 15}, // sally_bg_finale_fallen_lantern
    {Finale4, -372.0f, -62.0f, -1, 20}, // sally_bg_finale_angled_bush
    {Finale5, 518.0f, 50.0f, -1, 25}, // sally_bg_finale_angel_statue
    {Finale6, 552.0f, 11.0f, -1, 30}, // sally_bg_finale_right_clouds
    {Finale7, -560.0f, 138.0f, -1, 35}, // sally_bg_finale_left_curtain
    {Finale8, -225.0f, 467.0f, -1, 40}, // sally_bg_finale_cloud_02_shadow
    {Finale9, -320.0f, 425.0f, -1, 45}, // sally_bg_finale_cloud_01_shadow
    {Finale10, -235.0f, 481.0f, -1, 60}, // sally_bg_finale_cloud_02
    {Finale11, -331.0f, 430.0f, -1, 65}, // sally_bg_finale_cloud_01
    {Finale12, 27.0f, 264.0f, -1, 70}, // sally_bg_finale_banner
    {Finale13, -232.0f, 420.0f, -1, 75}, // sally_bg_finale_fire
    {Finale14, -622.0f, -99.0f, -1, 80}, // sally_bg_finale_fence
    {Finale15, 18.1f, 331.0f, -1, 85}, // sally_bg_finale_roof
};
static constexpr Layer crowd_layers[] = {
    {Crowd0, -242.0f, -491.0f, 6, 0},
    {Crowd1, 311.0f, -460.0f, 6, 1},
    {Crowd2, -512.0f, -473.0f, 6, 2},
    {Crowd3, 70.0f, -479.0f, 6, 3},
    {Crowd4, 551.0f, -477.0f, 6, 4},
};
}
