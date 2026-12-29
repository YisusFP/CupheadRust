#pragma once
#include "atlas_types.h"
// Generado por tools/pack_mausoleum2.py desde atlas_mausoleumlevel y LocalizationAsset.asset. No editar a mano.

const int MAUS2_PAGES = 3; // assets/mausoleum2_atlas_N.png

enum Maus2SpriteId
{
    MAUS2_BG = 0,
    MAUS2_FG = 1,
    MAUS2_URN = 2,
    MAUS2_URN_BACK = 3,
    MAUS2_URN_LID = 4,
    MAUS2_URN_NO_GLOW = 5,
    MAUS2_URN_BACK_NO_GLOW = 6,
    MAUS2_URN_LID_NO_GLOW = 7,
    MAUS2_URN_SHAKE = 8, // 22 cuadros
    MAUS2_URN_SMALL = 30, // 12 cuadros
    MAUS2_URN_BIG = 42, // 23 cuadros
    MAUS2_CIRCLE = 65, // 24 cuadros
    MAUS2_MUGSHOT = 89,
};

static const SpriteFrame MAUS2_FRAMES[90] = {
    {0, 2, 940, 1745, 899, -864, -451}, // mausoleum_bg_w2
    {0, 2, 2, 1685, 936, -840, -484}, // mausoleum_fg_w2
    {2, 2, 2, 245, 251, -120, -120}, // mausoleum_mg_w2_urn
    {2, 1533, 255, 157, 127, -75, -127}, // mausoleum_mg_w2_urn_back
    {2, 1382, 255, 149, 137, -71, -137}, // mausoleum_mg_w2_urn_lid
    {2, 700, 2, 145, 158, -69, -73}, // mausoleum_mg_w2_urn_no_glow
    {2, 1746, 255, 68, 25, -30, -76}, // mausoleum_mg_w2_urn_back_no_glow
    {2, 1692, 255, 52, 54, -25, -39}, // mausoleum_mg_w2_urn_lid_no_glow
    {1, 1482, 2, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0001
    {1, 1729, 2, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0002
    {1, 2, 274, 244, 268, -124, -137}, // mausoleum_mg_w2_urn_shake0003
    {1, 248, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0004
    {1, 1235, 1084, 244, 267, -108, -136}, // mausoleum_mg_w2_urn_shake0005
    {1, 2, 2, 245, 270, -120, -139}, // mausoleum_mg_w2_urn_shake0006
    {1, 496, 2, 244, 269, -116, -138}, // mausoleum_mg_w2_urn_shake0007
    {1, 1481, 1084, 245, 267, -120, -136}, // mausoleum_mg_w2_urn_shake0008
    {1, 742, 2, 245, 269, -120, -138}, // mausoleum_mg_w2_urn_shake0009
    {1, 495, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0010
    {1, 742, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0011
    {1, 989, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0012
    {1, 1236, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0013
    {1, 1483, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0014
    {1, 1730, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0015
    {1, 2, 544, 244, 268, -124, -137}, // mausoleum_mg_w2_urn_shake0016
    {1, 248, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0017
    {1, 1474, 1623, 244, 266, -108, -135}, // mausoleum_mg_w2_urn_shake0018
    {1, 989, 2, 244, 269, -116, -138}, // mausoleum_mg_w2_urn_shake0019
    {1, 1728, 1084, 245, 267, -120, -136}, // mausoleum_mg_w2_urn_shake0020
    {1, 1235, 2, 245, 269, -120, -138}, // mausoleum_mg_w2_urn_shake0021
    {1, 495, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0022
    {1, 742, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0001
    {1, 2, 1354, 245, 267, -121, -136}, // mausoleum_mg_w2_urn_vibrateSMALL0002
    {1, 249, 1354, 245, 267, -121, -136}, // mausoleum_mg_w2_urn_vibrateSMALL0003
    {1, 989, 544, 245, 268, -118, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0004
    {1, 1236, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0005
    {0, 1749, 940, 245, 271, -119, -140}, // mausoleum_mg_w2_urn_vibrateSMALL0006
    {1, 1720, 1623, 245, 266, -119, -135}, // mausoleum_mg_w2_urn_vibrateSMALL0007
    {1, 1483, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0008
    {1, 1730, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0009
    {1, 249, 2, 245, 270, -119, -139}, // mausoleum_mg_w2_urn_vibrateSMALL0010
    {1, 2, 814, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0011
    {1, 249, 814, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0012
    {1, 496, 814, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateBIG0001
    {1, 496, 1354, 243, 267, -118, -137}, // mausoleum_mg_w2_urn_vibrateBIG0002
    {1, 743, 814, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateBIG0003
    {1, 990, 814, 245, 268, -120, -140}, // mausoleum_mg_w2_urn_vibrateBIG0004
    {1, 741, 1354, 243, 267, -118, -137}, // mausoleum_mg_w2_urn_vibrateBIG0005
    {1, 986, 1354, 243, 267, -118, -140}, // mausoleum_mg_w2_urn_vibrateBIG0006
    {1, 1237, 814, 245, 268, -120, -143}, // mausoleum_mg_w2_urn_vibrateBIG0007
    {1, 1231, 1354, 243, 267, -118, -137}, // mausoleum_mg_w2_urn_vibrateBIG0008
    {1, 1476, 1354, 243, 267, -118, -143}, // mausoleum_mg_w2_urn_vibrateBIG0009
    {1, 1721, 1354, 243, 267, -118, -137}, // mausoleum_mg_w2_urn_vibrateBIG0010
    {1, 2, 1623, 243, 267, -118, -143}, // mausoleum_mg_w2_urn_vibrateBIG0011
    {1, 1484, 814, 245, 268, -120, -146}, // mausoleum_mg_w2_urn_vibrateBIG0012
    {1, 1731, 814, 243, 268, -118, -143}, // mausoleum_mg_w2_urn_vibrateBIG0013
    {1, 2, 1084, 245, 268, -120, -146}, // mausoleum_mg_w2_urn_vibrateBIG0014
    {1, 247, 1623, 243, 267, -118, -142}, // mausoleum_mg_w2_urn_vibrateBIG0015
    {1, 249, 1084, 245, 268, -120, -142}, // mausoleum_mg_w2_urn_vibrateBIG0016
    {1, 492, 1623, 244, 267, -119, -142}, // mausoleum_mg_w2_urn_vibrateBIG0017
    {1, 496, 1084, 243, 268, -118, -139}, // mausoleum_mg_w2_urn_vibrateBIG0018
    {1, 738, 1623, 243, 267, -118, -142}, // mausoleum_mg_w2_urn_vibrateBIG0019
    {1, 983, 1623, 243, 267, -118, -138}, // mausoleum_mg_w2_urn_vibrateBIG0020
    {1, 1228, 1623, 244, 267, -119, -142}, // mausoleum_mg_w2_urn_vibrateBIG0021
    {1, 741, 1084, 245, 268, -120, -138}, // mausoleum_mg_w2_urn_vibrateBIG0022
    {1, 988, 1084, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateBIG0023
    {2, 1302, 2, 114, 156, -55, -78}, // mausoleum_ghost_b_0001
    {2, 350, 255, 111, 154, -55, -76}, // mausoleum_ghost_b_0002
    {2, 847, 2, 113, 158, -58, -79}, // mausoleum_ghost_b_0003
    {2, 463, 255, 112, 154, -55, -78}, // mausoleum_ghost_b_0004
    {2, 577, 255, 115, 153, -55, -76}, // mausoleum_ghost_b_0005
    {2, 962, 2, 112, 158, -55, -80}, // mausoleum_ghost_b_0006
    {2, 472, 2, 115, 159, -55, -79}, // mausoleum_ghost_b_0007
    {2, 1418, 2, 113, 156, -55, -78}, // mausoleum_ghost_b_0008
    {2, 1038, 255, 113, 152, -55, -76}, // mausoleum_ghost_b_0009
    {2, 694, 255, 113, 153, -55, -75}, // mausoleum_ghost_b_0010
    {2, 1267, 255, 113, 151, -56, -74}, // mausoleum_ghost_b_0011
    {2, 1878, 2, 113, 155, -55, -77}, // mausoleum_ghost_b_0012
    {2, 1533, 2, 111, 156, -55, -77}, // mausoleum_ghost_b_0013
    {2, 1646, 2, 113, 156, -56, -78}, // mausoleum_ghost_b_0014
    {2, 2, 255, 115, 155, -56, -77}, // mausoleum_ghost_b_0015
    {2, 1761, 2, 115, 156, -57, -79}, // mausoleum_ghost_b_0016
    {2, 119, 255, 114, 155, -58, -77}, // mausoleum_ghost_b_0017
    {2, 589, 2, 109, 159, -55, -79}, // mausoleum_ghost_b_0018
    {2, 1076, 2, 111, 157, -55, -78}, // mausoleum_ghost_b_0019
    {2, 1189, 2, 111, 157, -56, -78}, // mausoleum_ghost_b_0020
    {2, 235, 255, 113, 155, -56, -76}, // mausoleum_ghost_b_0021
    {2, 1153, 255, 112, 152, -55, -75}, // mausoleum_ghost_b_0022
    {2, 809, 255, 112, 153, -56, -76}, // mausoleum_ghost_b_0023
    {2, 923, 255, 113, 153, -56, -75}, // mausoleum_ghost_b_0024
    {2, 249, 2, 221, 219, -112, -111}, // death_card_mugshot_mausoleum_ghosts2
};

// assets/mausoleum_extra.png

enum MausExtraId
{
    MAUSX_HAT_A = 0, // 8 cuadros
    MAUSX_HAT_B = 8, // 16 cuadros
    MAUSX_SPARKLE = 24, // 17 cuadros
};

static const SpriteFrame MAUSX_FRAMES[41] = {
    {0, 354, 224, 56, 57, -28, -27}, // mausoleum_ghost_e_hat_one_0001
    {0, 642, 224, 56, 54, -29, -26}, // mausoleum_ghost_e_hat_one_0002
    {0, 700, 224, 56, 54, -28, -26}, // mausoleum_ghost_e_hat_one_0003
    {0, 758, 224, 55, 54, -28, -25}, // mausoleum_ghost_e_hat_one_0004
    {0, 1392, 224, 56, 53, -29, -26}, // mausoleum_ghost_e_hat_one_0005
    {0, 815, 224, 56, 54, -28, -26}, // mausoleum_ghost_e_hat_one_0006
    {0, 873, 224, 56, 54, -29, -26}, // mausoleum_ghost_e_hat_one_0007
    {0, 931, 224, 55, 54, -27, -26}, // mausoleum_ghost_e_hat_one_0008
    {0, 1450, 224, 55, 53, -28, -26}, // mausoleum_ghost_e_hat_two_0001
    {0, 1679, 224, 56, 52, -27, -26}, // mausoleum_ghost_e_hat_two_0002
    {0, 988, 224, 57, 54, -27, -26}, // mausoleum_ghost_e_hat_two_0003
    {0, 470, 224, 55, 55, -25, -27}, // mausoleum_ghost_e_hat_two_0004
    {0, 412, 224, 56, 57, -25, -28}, // mausoleum_ghost_e_hat_two_0005
    {0, 1047, 224, 56, 54, -27, -28}, // mausoleum_ghost_e_hat_two_0006
    {0, 1507, 224, 55, 53, -25, -27}, // mausoleum_ghost_e_hat_two_0007
    {0, 1105, 224, 56, 54, -26, -29}, // mausoleum_ghost_e_hat_two_0008
    {0, 1163, 224, 57, 54, -29, -29}, // mausoleum_ghost_e_hat_two_0009
    {0, 1564, 224, 57, 53, -30, -29}, // mausoleum_ghost_e_hat_two_0010
    {0, 1623, 224, 54, 53, -28, -30}, // mausoleum_ghost_e_hat_two_0011
    {0, 527, 224, 56, 55, -30, -30}, // mausoleum_ghost_e_hat_two_0012
    {0, 585, 224, 55, 55, -30, -29}, // mausoleum_ghost_e_hat_two_0013
    {0, 1222, 224, 55, 54, -29, -27}, // mausoleum_ghost_e_hat_two_0014
    {0, 1279, 224, 54, 54, -28, -26}, // mausoleum_ghost_e_hat_two_0015
    {0, 1335, 224, 55, 54, -28, -25}, // mausoleum_ghost_e_hat_two_0016
    {0, 298, 224, 54, 104, -9, -84}, // lv2-1_magician_sparkle_fx_0001
    {0, 1925, 2, 62, 109, -13, -84}, // lv2-1_magician_sparkle_fx_0002
    {0, 1644, 2, 124, 161, -75, -83}, // lv2-1_magician_sparkle_fx_0003
    {0, 1517, 2, 125, 171, -74, -87}, // lv2-1_magician_sparkle_fx_0004
    {0, 1367, 2, 148, 174, -78, -90}, // lv2-1_magician_sparkle_fx_0005
    {0, 1210, 2, 155, 178, -81, -89}, // lv2-1_magician_sparkle_fx_0006
    {0, 861, 2, 169, 185, -94, -90}, // lv2-1_magician_sparkle_fx_0007
    {0, 1032, 2, 176, 185, -101, -90}, // lv2-1_magician_sparkle_fx_0008
    {0, 677, 2, 182, 194, -102, -93}, // lv2-1_magician_sparkle_fx_0009
    {0, 511, 2, 164, 210, -90, -102}, // lv2-1_magician_sparkle_fx_0010
    {0, 130, 2, 130, 218, -54, -99}, // lv2-1_magician_sparkle_fx_0011
    {0, 377, 2, 132, 214, -59, -91}, // lv2-1_magician_sparkle_fx_0012
    {0, 262, 2, 113, 218, -44, -90}, // lv2-1_magician_sparkle_fx_0013
    {0, 2, 2, 126, 220, -45, -87}, // lv2-1_magician_sparkle_fx_0014
    {0, 2, 224, 145, 105, -57, -72}, // lv2-1_magician_sparkle_fx_0015
    {0, 149, 224, 147, 105, -60, -70}, // lv2-1_magician_sparkle_fx_0016
    {0, 1770, 2, 153, 111, -63, -74}, // lv2-1_magician_sparkle_fx_0017
};

// assets/mausoleum_rays.png: 120 cuadros a 1/5, 13 por fila. `X`, `Y`: su esquina desde el pivote.
const int MAUS_RAYS = 120, MAUS_RAY_COLUMNS = 13, MAUS_RAY_W = 148, MAUS_RAY_H = 153, MAUS_RAY_STEP_X = 150,
          MAUS_RAY_STEP_Y = 155, MAUS_RAY_X = -419, MAUS_RAY_Y = -326, MAUS_RAY_SCALE = 5;

static const char *const CHALICE_R2[4] = {
    "I knew if I rooted around here I could find something special for you!",
    "But I didn't know I'd get trapped again!",
    "Thanks for saving me a second time.",
    "Take this magical super art and I'll see if I can find you another!",
};

static const char *const CHALICE_R3[4] = {
    "Thank goodness you came by!",
    "Those lousy ghosts had me but good that time!",
    "Here's the last magical super art I was able to find for you!",
    "Well, time for me to take a powder. Good luck!",
};
