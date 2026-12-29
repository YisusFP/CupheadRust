#pragma once
#include "atlas_types.h"
// Generado por tools/pack_mausoleum2.py. No editar a mano.

const int MAUS3_PAGES = 3; // assets/mausoleum3_atlas_N.png

enum Maus3SpriteId
{
    MAUS3_BG = 0,
    MAUS3_FG = 1,
    MAUS3_URN = 2,
    MAUS3_URN_BACK = 3,
    MAUS3_URN_LID = 4,
    MAUS3_URN_NO_GLOW = 5,
    MAUS3_URN_BACK_NO_GLOW = 6,
    MAUS3_URN_LID_NO_GLOW = 7,
    MAUS3_URN_SHAKE = 8, // 22 cuadros
    MAUS3_URN_SMALL = 30, // 12 cuadros
    MAUS3_URN_BIG = 42, // 23 cuadros
    MAUS3_CIRCLE = 65, // 24 cuadros
    MAUS3_MUGSHOT = 89,
    MAUS3_TORCH_BACK = 90,
    MAUS3_TORCH_FRONT = 91,
    MAUS3_BIG = 92, // 25 cuadros
};

static const SpriteFrame MAUS3_FRAMES[117] = {
    {0, 2, 1007, 1724, 899, -864, -451}, // mausoleum_bg_w3
    {0, 2, 2, 1762, 1003, -881, -484}, // mausoleum_fg_w3
    {2, 1690, 782, 246, 250, -122, -119}, // mausoleum_mg_w3_urn
    {2, 1737, 1447, 185, 123, -87, -124}, // mausoleum_mg_w3_urn_back
    {2, 833, 1447, 184, 150, -88, -147}, // mausoleum_mg_w3_urn_lid
    {2, 582, 1289, 147, 154, -72, -68}, // mausoleum_mg_w3_urn_no_glow
    {2, 2, 1601, 96, 20, -42, -73}, // mausoleum_mg_w3_urn_back_no_glow
    {2, 1924, 1447, 92, 47, -46, -30}, // mausoleum_mg_w3_urn_lid_no_glow
    {1, 992, 2, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0001
    {1, 1240, 2, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0002
    {1, 1488, 2, 245, 278, -126, -147}, // mausoleum_mg_w3_urn_shake0003
    {1, 1735, 2, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0004
    {1, 1242, 1124, 246, 277, -111, -146}, // mausoleum_mg_w3_urn_shake0005
    {1, 2, 2, 246, 280, -122, -149}, // mausoleum_mg_w3_urn_shake0006
    {1, 498, 2, 245, 279, -118, -148}, // mausoleum_mg_w3_urn_shake0007
    {1, 1490, 1124, 246, 277, -122, -146}, // mausoleum_mg_w3_urn_shake0008
    {1, 2, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0009
    {1, 250, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0010
    {1, 498, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0011
    {1, 746, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0012
    {1, 994, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0013
    {1, 1242, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0014
    {1, 1490, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0015
    {1, 1738, 284, 245, 278, -126, -147}, // mausoleum_mg_w3_urn_shake0016
    {1, 2, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0017
    {1, 1738, 1124, 246, 277, -111, -146}, // mausoleum_mg_w3_urn_shake0018
    {1, 745, 2, 245, 279, -118, -148}, // mausoleum_mg_w3_urn_shake0019
    {1, 2, 1404, 246, 277, -122, -146}, // mausoleum_mg_w3_urn_shake0020
    {1, 250, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0021
    {1, 498, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0022
    {1, 746, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0001
    {1, 250, 1404, 246, 277, -123, -146}, // mausoleum_mg_w3_urn_vibrateSMALL0002
    {1, 498, 1404, 246, 277, -123, -146}, // mausoleum_mg_w3_urn_vibrateSMALL0003
    {1, 994, 564, 246, 278, -120, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0004
    {1, 1242, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0005
    {0, 1728, 1007, 246, 281, -121, -150}, // mausoleum_mg_w3_urn_vibrateSMALL0006
    {1, 994, 1404, 246, 276, -121, -145}, // mausoleum_mg_w3_urn_vibrateSMALL0007
    {1, 1490, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0008
    {1, 1738, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0009
    {1, 250, 2, 246, 280, -121, -149}, // mausoleum_mg_w3_urn_vibrateSMALL0010
    {1, 2, 844, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0011
    {1, 250, 844, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0012
    {1, 498, 844, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0001
    {1, 1242, 1404, 246, 276, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0002
    {1, 746, 844, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0003
    {1, 994, 844, 246, 278, -122, -150}, // mausoleum_mg_w3_urn_vibrateBIG0004
    {1, 1490, 1404, 246, 276, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0005
    {1, 746, 1404, 246, 277, -122, -150}, // mausoleum_mg_w3_urn_vibrateBIG0006
    {1, 1242, 844, 246, 278, -122, -153}, // mausoleum_mg_w3_urn_vibrateBIG0007
    {1, 1738, 1404, 246, 276, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0008
    {1, 2, 1683, 246, 276, -122, -153}, // mausoleum_mg_w3_urn_vibrateBIG0009
    {1, 250, 1683, 246, 276, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0010
    {1, 498, 1683, 246, 276, -122, -153}, // mausoleum_mg_w3_urn_vibrateBIG0011
    {1, 1490, 844, 246, 278, -122, -156}, // mausoleum_mg_w3_urn_vibrateBIG0012
    {1, 1738, 844, 246, 278, -122, -153}, // mausoleum_mg_w3_urn_vibrateBIG0013
    {1, 2, 1124, 246, 278, -122, -156}, // mausoleum_mg_w3_urn_vibrateBIG0014
    {1, 746, 1683, 246, 276, -122, -152}, // mausoleum_mg_w3_urn_vibrateBIG0015
    {1, 250, 1124, 246, 278, -122, -152}, // mausoleum_mg_w3_urn_vibrateBIG0016
    {1, 994, 1683, 246, 276, -122, -152}, // mausoleum_mg_w3_urn_vibrateBIG0017
    {1, 498, 1124, 246, 278, -122, -149}, // mausoleum_mg_w3_urn_vibrateBIG0018
    {1, 1242, 1683, 246, 276, -122, -152}, // mausoleum_mg_w3_urn_vibrateBIG0019
    {1, 1490, 1683, 246, 276, -122, -148}, // mausoleum_mg_w3_urn_vibrateBIG0020
    {1, 1738, 1683, 246, 276, -122, -152}, // mausoleum_mg_w3_urn_vibrateBIG0021
    {1, 746, 1124, 246, 278, -122, -148}, // mausoleum_mg_w3_urn_vibrateBIG0022
    {1, 994, 1124, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0023
    {2, 1577, 1037, 114, 156, -55, -78}, // mausoleum_ghost_b_0001
    {2, 731, 1289, 111, 154, -55, -76}, // mausoleum_ghost_b_0002
    {2, 1122, 1037, 113, 158, -58, -79}, // mausoleum_ghost_b_0003
    {2, 844, 1289, 112, 154, -55, -78}, // mausoleum_ghost_b_0004
    {2, 958, 1289, 115, 153, -55, -76}, // mausoleum_ghost_b_0005
    {2, 1237, 1037, 112, 158, -55, -80}, // mausoleum_ghost_b_0006
    {2, 894, 1037, 115, 159, -55, -79}, // mausoleum_ghost_b_0007
    {2, 1693, 1037, 113, 156, -55, -78}, // mausoleum_ghost_b_0008
    {2, 1419, 1289, 113, 152, -55, -76}, // mausoleum_ghost_b_0009
    {2, 1075, 1289, 113, 153, -55, -75}, // mausoleum_ghost_b_0010
    {2, 718, 1447, 113, 151, -56, -74}, // mausoleum_ghost_b_0011
    {2, 119, 1289, 113, 155, -55, -77}, // mausoleum_ghost_b_0012
    {2, 1808, 1037, 111, 156, -55, -77}, // mausoleum_ghost_b_0013
    {2, 1921, 1037, 113, 156, -56, -78}, // mausoleum_ghost_b_0014
    {2, 234, 1289, 115, 155, -56, -77}, // mausoleum_ghost_b_0015
    {2, 2, 1289, 115, 156, -57, -79}, // mausoleum_ghost_b_0016
    {2, 351, 1289, 114, 155, -58, -77}, // mausoleum_ghost_b_0017
    {2, 1011, 1037, 109, 159, -55, -79}, // mausoleum_ghost_b_0018
    {2, 1351, 1037, 111, 157, -55, -78}, // mausoleum_ghost_b_0019
    {2, 1464, 1037, 111, 157, -56, -78}, // mausoleum_ghost_b_0020
    {2, 467, 1289, 113, 155, -56, -76}, // mausoleum_ghost_b_0021
    {2, 1534, 1289, 112, 152, -55, -75}, // mausoleum_ghost_b_0022
    {2, 1190, 1289, 112, 153, -56, -76}, // mausoleum_ghost_b_0023
    {2, 1304, 1289, 113, 153, -56, -75}, // mausoleum_ghost_b_0024
    {2, 671, 1037, 221, 219, -112, -111}, // death_card_mugshot_mausoleum_ghosts3
    {2, 1019, 1447, 716, 150, -362, -241}, // mausoleum_mg_w3_torch_sconces_back
    {2, 2, 1447, 714, 152, -362, -241}, // mausoleum_mg_w3_torch_sconces_front
    {2, 2, 2, 334, 261, -158, -140}, // mausoleum_ghost_a_0001
    {2, 2, 525, 328, 255, -155, -139}, // mausoleum_ghost_a_0002
    {2, 996, 2, 318, 259, -148, -140}, // mausoleum_ghost_a_0003
    {2, 982, 265, 327, 256, -154, -139}, // mausoleum_ghost_a_0004
    {2, 1316, 2, 320, 259, -152, -143}, // mausoleum_ghost_a_0005
    {2, 1638, 2, 321, 259, -153, -143}, // mausoleum_ghost_a_0006
    {2, 329, 265, 323, 257, -156, -140}, // mausoleum_ghost_a_0007
    {2, 670, 2, 324, 260, -159, -141}, // mausoleum_ghost_a_0008
    {2, 332, 525, 326, 255, -161, -139}, // mausoleum_ghost_a_0009
    {2, 654, 265, 326, 257, -163, -140}, // mausoleum_ghost_a_0010
    {2, 2, 265, 325, 258, -166, -141}, // mausoleum_ghost_a_0011
    {2, 1311, 265, 327, 256, -168, -140}, // mausoleum_ghost_a_0012
    {2, 660, 525, 324, 255, -168, -138}, // mausoleum_ghost_a_0013
    {2, 2, 782, 324, 253, -167, -137}, // mausoleum_ghost_a_0014
    {2, 338, 2, 330, 261, -168, -135}, // mausoleum_ghost_a_0015
    {2, 2, 1037, 330, 250, -165, -133}, // mausoleum_ghost_a_0016
    {2, 1358, 782, 330, 251, -167, -133}, // mausoleum_ghost_a_0017
    {2, 674, 782, 340, 252, -175, -135}, // mausoleum_ghost_a_0018
    {2, 1640, 265, 338, 256, -176, -137}, // mausoleum_ghost_a_0019
    {2, 986, 525, 348, 255, -183, -137}, // mausoleum_ghost_a_0020
    {2, 328, 782, 344, 253, -174, -135}, // mausoleum_ghost_a_0021
    {2, 1336, 525, 344, 254, -170, -135}, // mausoleum_ghost_a_0022
    {2, 334, 1037, 335, 250, -162, -131}, // mausoleum_ghost_a_0023
    {2, 1016, 782, 340, 252, -160, -135}, // mausoleum_ghost_a_0024
    {2, 1682, 525, 333, 254, -161, -135}, // mausoleum_ghost_a_0025
};
