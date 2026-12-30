#pragma once
#include "atlas_types.h"
// GENERADO por tools/pack_mausoleum_atlas.py desde atlas_mausoleumlevel y LocalizationAsset.asset. No editar a mano.

// Hojas de PC: assets/mausoleum_atlas_N.qoi, por grupos seguidos. Las de la PSP, en platforms/psp/mausoleum_native_sheets.h.
const int MAUS_PAGES = 19, MAUS_GROUPS = 5;
enum MausGroup { MAUS_GROUP_FIGHT, MAUS_GROUP_ISLE1, MAUS_GROUP_ISLE2, MAUS_GROUP_ISLE3, MAUS_GROUP_FINALE };
static const int MAUS_GROUP_FIRST[MAUS_GROUPS] = {0, 1, 3, 6, 9};
static const int MAUS_GROUP_COUNT[MAUS_GROUPS] = {1, 2, 3, 3, 10};

enum MausSpriteId
{
    MAUS_HELP = 0, // 6 cuadros
    MAUS_GHOST_C = 6, // 20 cuadros
    MAUS_GHOST_D = 26, // 24 cuadros
    MAUS_GHOST_E = 50, // 22 cuadros
    MAUS_HAT_A = 72, // 8 cuadros
    MAUS_HAT_B = 80, // 16 cuadros
    MAUS_URN_SPARKLES = 368, // 17 cuadros
    MAUS_SPARK = 385, // 14 cuadros
    MAUS_APPEAR = 399, // 10 cuadros
    MAUS_IDLE = 409, // 24 cuadros
    MAUS_TALK = 433, // 40 cuadros
    MAUS_MAGIC = 473, // 52 cuadros
    MAUS_SPARKLE = 525, // 17 cuadros
};

// Lo de cada isla (1 a 3): MAUS_ISLE[isla - 1] + pieza. El fantasma circular y el retrato, desde la 2; antorchas y grande, en la 3.
static const int MAUS_ISLE[3] = {96, 161, 251};
enum MausIslePiece
{
    MAUS_BG = 0,
    MAUS_FG = 1,
    MAUS_URN = 2,
    MAUS_URN_BACK = 3,
    MAUS_URN_LID = 4,
    MAUS_URN_NO_GLOW = 5,
    MAUS_URN_BACK_NO_GLOW = 6,
    MAUS_URN_LID_NO_GLOW = 7,
    MAUS_URN_SHAKE = 8, // 22 cuadros
    MAUS_URN_SMALL = 30, // 12 cuadros
    MAUS_URN_BIG = 42, // 23 cuadros
    MAUS_CIRCLE = 65, // 24 cuadros
    MAUS_MUGSHOT = 89,
    MAUS_TORCH_BACK = 90,
    MAUS_TORCH_FRONT = 91,
    MAUS_BIG = 92, // 25 cuadros
};

const int MAUS_FRAME_COUNT = 542;
static const SpriteFrame MAUS_FRAMES[MAUS_FRAME_COUNT] = {
    {0, 1802, 921, 131, 32, -66, 27}, // chalice_help_0001
    {0, 351, 921, 124, 67, -63, -9}, // chalice_help_0002
    {0, 1704, 788, 101, 114, -51, -62}, // chalice_help_0003
    {0, 2, 921, 111, 100, -56, -50}, // chalice_help_0004
    {0, 115, 921, 114, 96, -59, -44}, // chalice_help_0005
    {0, 231, 921, 118, 92, -60, -38}, // chalice_help_0006
    {0, 557, 2, 167, 177, -76, -88}, // mausoleum_ghost_c_0001
    {0, 188, 2, 175, 178, -83, -89}, // mausoleum_ghost_c_0002
    {0, 365, 2, 190, 178, -97, -90}, // mausoleum_ghost_c_0003
    {0, 903, 2, 192, 174, -100, -92}, // mausoleum_ghost_c_0004
    {0, 1797, 2, 194, 162, -102, -91}, // mausoleum_ghost_c_0005
    {0, 570, 183, 192, 156, -100, -93}, // mausoleum_ghost_c_0006
    {0, 1159, 183, 187, 152, -96, -93}, // mausoleum_ghost_c_0007
    {0, 764, 183, 193, 156, -95, -92}, // mausoleum_ghost_c_0008
    {0, 2, 183, 189, 161, -92, -91}, // mausoleum_ghost_c_0009
    {0, 1268, 2, 187, 170, -88, -89}, // mausoleum_ghost_c_0010
    {0, 2, 2, 184, 179, -85, -84}, // mausoleum_ghost_c_0011
    {0, 726, 2, 175, 177, -77, -85}, // mausoleum_ghost_c_0012
    {0, 1097, 2, 169, 174, -71, -88}, // mausoleum_ghost_c_0013
    {0, 1457, 2, 166, 166, -67, -88}, // mausoleum_ghost_c_0014
    {0, 193, 183, 166, 158, -66, -88}, // mausoleum_ghost_c_0015
    {0, 1541, 183, 164, 151, -67, -90}, // mausoleum_ghost_c_0016
    {0, 1707, 183, 171, 151, -68, -92}, // mausoleum_ghost_c_0017
    {0, 1880, 183, 165, 148, -67, -90}, // mausoleum_ghost_c_0018
    {0, 1348, 183, 191, 152, -93, -90}, // mausoleum_ghost_c_0019
    {0, 1625, 2, 170, 164, -72, -90}, // mausoleum_ghost_c_0020
    {0, 1130, 498, 207, 141, -97, -67}, // mausoleum_ghost_d_0001
    {0, 1339, 498, 222, 141, -110, -67}, // mausoleum_ghost_d_0002
    {0, 1563, 498, 224, 141, -111, -65}, // mausoleum_ghost_d_0003
    {0, 674, 498, 228, 143, -115, -65}, // mausoleum_ghost_d_0004
    {0, 428, 645, 218, 139, -105, -64}, // mausoleum_ghost_d_0005
    {0, 1298, 645, 215, 137, -101, -61}, // mausoleum_ghost_d_0006
    {0, 1515, 645, 211, 137, -96, -64}, // mausoleum_ghost_d_0007
    {0, 792, 645, 219, 138, -105, -64}, // mausoleum_ghost_d_0008
    {0, 904, 498, 224, 142, -108, -67}, // mausoleum_ghost_d_0009
    {0, 226, 498, 228, 144, -112, -69}, // mausoleum_ghost_d_0010
    {0, 1436, 346, 217, 145, -103, -71}, // mausoleum_ghost_d_0011
    {0, 1228, 346, 206, 146, -100, -74}, // mausoleum_ghost_d_0012
    {0, 820, 346, 193, 147, -92, -74}, // mausoleum_ghost_d_0013
    {0, 406, 346, 202, 148, -100, -75}, // mausoleum_ghost_d_0014
    {0, 361, 183, 207, 158, -104, -77}, // mausoleum_ghost_d_0015
    {0, 1015, 346, 211, 147, -110, -75}, // mausoleum_ghost_d_0016
    {0, 200, 346, 204, 149, -103, -76}, // mausoleum_ghost_d_0017
    {0, 959, 183, 198, 153, -98, -79}, // mausoleum_ghost_d_0018
    {0, 2, 346, 196, 150, -95, -76}, // mausoleum_ghost_d_0019
    {0, 610, 346, 208, 148, -104, -74}, // mausoleum_ghost_d_0020
    {0, 1655, 346, 214, 145, -109, -71}, // mausoleum_ghost_d_0021
    {0, 2, 498, 222, 145, -116, -73}, // mausoleum_ghost_d_0022
    {0, 456, 498, 216, 144, -106, -71}, // mausoleum_ghost_d_0023
    {0, 1789, 498, 210, 141, -100, -68}, // mausoleum_ghost_d_0024
    {0, 1013, 645, 141, 138, -71, -66}, // mausoleum_ghost_e_0001
    {0, 2, 788, 146, 131, -72, -57}, // mausoleum_ghost_e_0002
    {0, 1122, 788, 148, 119, -73, -44}, // mausoleum_ghost_e_0003
    {0, 1556, 788, 146, 115, -72, -41}, // mausoleum_ghost_e_0004
    {0, 1272, 788, 150, 118, -74, -46}, // mausoleum_ghost_e_0005
    {0, 550, 788, 144, 129, -73, -60}, // mausoleum_ghost_e_0006
    {0, 842, 788, 147, 127, -73, -61}, // mausoleum_ghost_e_0007
    {0, 696, 788, 144, 129, -72, -65}, // mausoleum_ghost_e_0008
    {0, 412, 788, 136, 130, -64, -65}, // mausoleum_ghost_e_0009
    {0, 150, 788, 129, 131, -57, -65}, // mausoleum_ghost_e_0010
    {0, 1728, 645, 129, 133, -58, -63}, // mausoleum_ghost_e_0011
    {0, 281, 788, 129, 131, -57, -56}, // mausoleum_ghost_e_0012
    {0, 991, 788, 129, 126, -57, -50}, // mausoleum_ghost_e_0013
    {0, 1424, 788, 130, 116, -58, -40}, // mausoleum_ghost_e_0014
    {0, 1807, 788, 128, 111, -58, -34}, // mausoleum_ghost_e_0015
    {0, 1859, 645, 134, 133, -65, -57}, // mausoleum_ghost_e_0016
    {0, 146, 645, 137, 140, -69, -69}, // mausoleum_ghost_e_0017
    {0, 285, 645, 141, 140, -71, -71}, // mausoleum_ghost_e_0018
    {0, 1871, 346, 142, 143, -74, -74}, // mausoleum_ghost_e_0019
    {0, 2, 645, 142, 141, -74, -74}, // mausoleum_ghost_e_0020
    {0, 648, 645, 142, 139, -72, -76}, // mausoleum_ghost_e_0021
    {0, 1156, 645, 140, 138, -70, -71}, // mausoleum_ghost_e_0022
    {0, 1937, 788, 56, 57, -28, -26}, // mausoleum_ghost_e_hat_one_0001
    {0, 707, 921, 56, 54, -29, -25}, // mausoleum_ghost_e_hat_one_0002
    {0, 765, 921, 56, 54, -28, -25}, // mausoleum_ghost_e_hat_one_0003
    {0, 823, 921, 55, 54, -28, -24}, // mausoleum_ghost_e_hat_one_0004
    {0, 1457, 921, 56, 53, -29, -25}, // mausoleum_ghost_e_hat_one_0005
    {0, 880, 921, 56, 54, -28, -25}, // mausoleum_ghost_e_hat_one_0006
    {0, 938, 921, 56, 54, -29, -25}, // mausoleum_ghost_e_hat_one_0007
    {0, 996, 921, 55, 54, -27, -25}, // mausoleum_ghost_e_hat_one_0008
    {0, 1515, 921, 55, 53, -28, -25}, // mausoleum_ghost_e_hat_two_0001
    {0, 1744, 921, 56, 52, -27, -25}, // mausoleum_ghost_e_hat_two_0002
    {0, 1053, 921, 57, 54, -27, -25}, // mausoleum_ghost_e_hat_two_0003
    {0, 535, 921, 55, 55, -25, -26}, // mausoleum_ghost_e_hat_two_0004
    {0, 477, 921, 56, 57, -25, -27}, // mausoleum_ghost_e_hat_two_0005
    {0, 1112, 921, 56, 54, -27, -27}, // mausoleum_ghost_e_hat_two_0006
    {0, 1572, 921, 55, 53, -25, -26}, // mausoleum_ghost_e_hat_two_0007
    {0, 1170, 921, 56, 54, -26, -28}, // mausoleum_ghost_e_hat_two_0008
    {0, 1228, 921, 57, 54, -29, -28}, // mausoleum_ghost_e_hat_two_0009
    {0, 1629, 921, 57, 53, -30, -28}, // mausoleum_ghost_e_hat_two_0010
    {0, 1688, 921, 54, 53, -28, -29}, // mausoleum_ghost_e_hat_two_0011
    {0, 592, 921, 56, 55, -30, -29}, // mausoleum_ghost_e_hat_two_0012
    {0, 650, 921, 55, 55, -30, -28}, // mausoleum_ghost_e_hat_two_0013
    {0, 1287, 921, 55, 54, -29, -26}, // mausoleum_ghost_e_hat_two_0014
    {0, 1344, 921, 54, 54, -28, -25}, // mausoleum_ghost_e_hat_two_0015
    {0, 1400, 921, 55, 54, -28, -24}, // mausoleum_ghost_e_hat_two_0016
    {1, 2, 951, 1724, 899, -864, -451}, // mausoleum_bg_w1
    {1, 2, 2, 1685, 947, -840, -484}, // mausoleum_fg_w1
    {2, 226, 1635, 222, 246, -108, -114}, // mausoleum_mg_w1_urn
    {2, 609, 1635, 164, 126, -76, -123}, // mausoleum_mg_w1_urn_back
    {2, 450, 1635, 157, 140, -78, -70}, // mausoleum_mg_w1_urn_lid
    {1, 1913, 2, 124, 151, -58, -64}, // mausoleum_mg_w1_urn_no_glow
    {2, 775, 1635, 78, 23, -35, -71}, // mausoleum_mg_w1_urn_back_no_glow
    {1, 1952, 951, 61, 39, -31, -22}, // mausoleum_mg_w1_urn_lid_no_glow
    {2, 1343, 2, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_shake0001
    {2, 1567, 2, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_shake0002
    {2, 1791, 2, 221, 270, -111, -138}, // mausoleum_mg_w1_urn_shake0003
    {2, 2, 277, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_shake0004
    {2, 226, 1093, 221, 269, -98, -137}, // mausoleum_mg_w1_urn_shake0005
    {2, 450, 2, 222, 272, -108, -140}, // mausoleum_mg_w1_urn_shake0006
    {2, 899, 2, 220, 271, -104, -139}, // mausoleum_mg_w1_urn_shake0007
    {2, 449, 1093, 222, 269, -108, -137}, // mausoleum_mg_w1_urn_shake0008
    {1, 1728, 951, 222, 273, -108, -141}, // mausoleum_mg_w1_urn_shake0009
    {2, 226, 277, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_shake0010
    {2, 450, 277, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_shake0011
    {2, 674, 277, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_shake0012
    {2, 898, 277, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_shake0013
    {2, 1122, 277, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_shake0014
    {2, 1346, 277, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_shake0015
    {2, 1570, 277, 221, 270, -111, -138}, // mausoleum_mg_w1_urn_shake0016
    {2, 1793, 277, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_shake0017
    {2, 673, 1093, 221, 269, -98, -137}, // mausoleum_mg_w1_urn_shake0018
    {2, 1121, 2, 220, 271, -104, -139}, // mausoleum_mg_w1_urn_shake0019
    {2, 896, 1093, 222, 269, -108, -137}, // mausoleum_mg_w1_urn_shake0020
    {2, 2, 2, 222, 273, -108, -141}, // mausoleum_mg_w1_urn_shake0021
    {2, 2, 549, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_shake0022
    {2, 226, 549, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_vibrateSMALL0001
    {2, 1120, 1093, 222, 269, -109, -137}, // mausoleum_mg_w1_urn_vibrateSMALL0002
    {2, 1344, 1093, 222, 269, -109, -137}, // mausoleum_mg_w1_urn_vibrateSMALL0003
    {2, 450, 549, 222, 270, -106, -138}, // mausoleum_mg_w1_urn_vibrateSMALL0004
    {2, 674, 549, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_vibrateSMALL0005
    {2, 226, 2, 222, 273, -107, -141}, // mausoleum_mg_w1_urn_vibrateSMALL0006
    {2, 898, 549, 222, 270, -107, -138}, // mausoleum_mg_w1_urn_vibrateSMALL0007
    {2, 1122, 549, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_vibrateSMALL0008
    {2, 1346, 549, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_vibrateSMALL0009
    {1, 1689, 2, 222, 274, -107, -142}, // mausoleum_mg_w1_urn_vibrateSMALL0010
    {2, 674, 2, 223, 272, -108, -140}, // mausoleum_mg_w1_urn_vibrateSMALL0011
    {2, 1570, 549, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_vibrateSMALL0012
    {2, 1794, 549, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_vibrateBIG0001
    {2, 1568, 1093, 222, 268, -108, -138}, // mausoleum_mg_w1_urn_vibrateBIG0002
    {2, 2, 821, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_vibrateBIG0003
    {2, 226, 821, 222, 270, -108, -141}, // mausoleum_mg_w1_urn_vibrateBIG0004
    {2, 1792, 1093, 222, 268, -108, -138}, // mausoleum_mg_w1_urn_vibrateBIG0005
    {2, 2, 1365, 222, 268, -108, -141}, // mausoleum_mg_w1_urn_vibrateBIG0006
    {2, 450, 821, 222, 270, -108, -144}, // mausoleum_mg_w1_urn_vibrateBIG0007
    {2, 226, 1365, 222, 268, -108, -138}, // mausoleum_mg_w1_urn_vibrateBIG0008
    {2, 450, 1365, 222, 268, -108, -144}, // mausoleum_mg_w1_urn_vibrateBIG0009
    {2, 674, 1365, 222, 268, -108, -138}, // mausoleum_mg_w1_urn_vibrateBIG0010
    {2, 898, 1365, 222, 268, -108, -144}, // mausoleum_mg_w1_urn_vibrateBIG0011
    {2, 674, 821, 222, 270, -108, -147}, // mausoleum_mg_w1_urn_vibrateBIG0012
    {2, 898, 821, 222, 270, -108, -144}, // mausoleum_mg_w1_urn_vibrateBIG0013
    {2, 1122, 821, 222, 270, -108, -147}, // mausoleum_mg_w1_urn_vibrateBIG0014
    {2, 1122, 1365, 222, 268, -108, -143}, // mausoleum_mg_w1_urn_vibrateBIG0015
    {2, 1346, 821, 222, 270, -108, -143}, // mausoleum_mg_w1_urn_vibrateBIG0016
    {2, 1346, 1365, 222, 268, -108, -143}, // mausoleum_mg_w1_urn_vibrateBIG0017
    {2, 1570, 821, 222, 270, -108, -140}, // mausoleum_mg_w1_urn_vibrateBIG0018
    {2, 1570, 1365, 222, 268, -108, -143}, // mausoleum_mg_w1_urn_vibrateBIG0019
    {2, 1794, 1365, 222, 268, -108, -139}, // mausoleum_mg_w1_urn_vibrateBIG0020
    {2, 2, 1635, 222, 268, -108, -143}, // mausoleum_mg_w1_urn_vibrateBIG0021
    {2, 1794, 821, 222, 270, -108, -139}, // mausoleum_mg_w1_urn_vibrateBIG0022
    {2, 2, 1093, 222, 270, -108, -138}, // mausoleum_mg_w1_urn_vibrateBIG0023
    {3, 2, 940, 1745, 899, -864, -451}, // mausoleum_bg_w2
    {3, 2, 2, 1685, 936, -840, -484}, // mausoleum_fg_w2
    {4, 1722, 1623, 245, 251, -120, -120}, // mausoleum_mg_w2_urn
    {5, 1185, 223, 157, 127, -75, -127}, // mausoleum_mg_w2_urn_back
    {5, 1034, 223, 149, 137, -71, -137}, // mausoleum_mg_w2_urn_lid
    {5, 342, 2, 145, 158, -69, -73}, // mausoleum_mg_w2_urn_no_glow
    {4, 1977, 274, 68, 25, -30, -76}, // mausoleum_mg_w2_urn_back_no_glow
    {4, 1975, 2, 52, 54, -25, -39}, // mausoleum_mg_w2_urn_lid_no_glow
    {4, 1235, 2, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0001
    {4, 1482, 2, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0002
    {4, 1729, 2, 244, 268, -124, -137}, // mausoleum_mg_w2_urn_shake0003
    {4, 2, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0004
    {4, 988, 1084, 244, 267, -108, -136}, // mausoleum_mg_w2_urn_shake0005
    {3, 1749, 940, 245, 270, -120, -139}, // mausoleum_mg_w2_urn_shake0006
    {4, 249, 2, 244, 269, -116, -138}, // mausoleum_mg_w2_urn_shake0007
    {4, 1234, 1084, 245, 267, -120, -136}, // mausoleum_mg_w2_urn_shake0008
    {4, 495, 2, 245, 269, -120, -138}, // mausoleum_mg_w2_urn_shake0009
    {4, 249, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0010
    {4, 496, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0011
    {4, 743, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0012
    {4, 990, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0013
    {4, 1237, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0014
    {4, 1484, 274, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0015
    {4, 1731, 274, 244, 268, -124, -137}, // mausoleum_mg_w2_urn_shake0016
    {4, 2, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0017
    {4, 1229, 1623, 244, 266, -108, -135}, // mausoleum_mg_w2_urn_shake0018
    {4, 742, 2, 244, 269, -116, -138}, // mausoleum_mg_w2_urn_shake0019
    {4, 1481, 1084, 245, 267, -120, -136}, // mausoleum_mg_w2_urn_shake0020
    {4, 988, 2, 245, 269, -120, -138}, // mausoleum_mg_w2_urn_shake0021
    {4, 249, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_shake0022
    {4, 496, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0001
    {4, 1728, 1084, 245, 267, -121, -136}, // mausoleum_mg_w2_urn_vibrateSMALL0002
    {4, 2, 1354, 245, 267, -121, -136}, // mausoleum_mg_w2_urn_vibrateSMALL0003
    {4, 743, 544, 245, 268, -118, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0004
    {4, 990, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0005
    {3, 1689, 2, 245, 271, -119, -140}, // mausoleum_mg_w2_urn_vibrateSMALL0006
    {4, 1475, 1623, 245, 266, -119, -135}, // mausoleum_mg_w2_urn_vibrateSMALL0007
    {4, 1237, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0008
    {4, 1484, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0009
    {4, 2, 2, 245, 270, -119, -139}, // mausoleum_mg_w2_urn_vibrateSMALL0010
    {4, 1731, 544, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0011
    {4, 2, 814, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateSMALL0012
    {4, 249, 814, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateBIG0001
    {4, 249, 1354, 243, 267, -118, -137}, // mausoleum_mg_w2_urn_vibrateBIG0002
    {4, 496, 814, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateBIG0003
    {4, 743, 814, 245, 268, -120, -140}, // mausoleum_mg_w2_urn_vibrateBIG0004
    {4, 494, 1354, 243, 267, -118, -137}, // mausoleum_mg_w2_urn_vibrateBIG0005
    {4, 739, 1354, 243, 267, -118, -140}, // mausoleum_mg_w2_urn_vibrateBIG0006
    {4, 990, 814, 245, 268, -120, -143}, // mausoleum_mg_w2_urn_vibrateBIG0007
    {4, 984, 1354, 243, 267, -118, -137}, // mausoleum_mg_w2_urn_vibrateBIG0008
    {4, 1229, 1354, 243, 267, -118, -143}, // mausoleum_mg_w2_urn_vibrateBIG0009
    {4, 1474, 1354, 243, 267, -118, -137}, // mausoleum_mg_w2_urn_vibrateBIG0010
    {4, 1719, 1354, 243, 267, -118, -143}, // mausoleum_mg_w2_urn_vibrateBIG0011
    {4, 1237, 814, 245, 268, -120, -146}, // mausoleum_mg_w2_urn_vibrateBIG0012
    {4, 1484, 814, 243, 268, -118, -143}, // mausoleum_mg_w2_urn_vibrateBIG0013
    {4, 1729, 814, 245, 268, -120, -146}, // mausoleum_mg_w2_urn_vibrateBIG0014
    {4, 2, 1623, 243, 267, -118, -142}, // mausoleum_mg_w2_urn_vibrateBIG0015
    {4, 2, 1084, 245, 268, -120, -142}, // mausoleum_mg_w2_urn_vibrateBIG0016
    {4, 247, 1623, 244, 267, -119, -142}, // mausoleum_mg_w2_urn_vibrateBIG0017
    {4, 249, 1084, 243, 268, -118, -139}, // mausoleum_mg_w2_urn_vibrateBIG0018
    {4, 493, 1623, 243, 267, -118, -142}, // mausoleum_mg_w2_urn_vibrateBIG0019
    {4, 738, 1623, 243, 267, -118, -138}, // mausoleum_mg_w2_urn_vibrateBIG0020
    {4, 983, 1623, 244, 267, -119, -142}, // mausoleum_mg_w2_urn_vibrateBIG0021
    {4, 494, 1084, 245, 268, -120, -138}, // mausoleum_mg_w2_urn_vibrateBIG0022
    {4, 741, 1084, 245, 268, -120, -137}, // mausoleum_mg_w2_urn_vibrateBIG0023
    {5, 944, 2, 114, 156, -55, -78}, // mausoleum_ghost_b_0001
    {5, 2, 223, 111, 154, -55, -76}, // mausoleum_ghost_b_0002
    {5, 489, 2, 113, 158, -58, -79}, // mausoleum_ghost_b_0003
    {5, 115, 223, 112, 154, -55, -78}, // mausoleum_ghost_b_0004
    {5, 229, 223, 115, 153, -55, -76}, // mausoleum_ghost_b_0005
    {5, 604, 2, 112, 158, -55, -80}, // mausoleum_ghost_b_0006
    {5, 225, 2, 115, 159, -55, -79}, // mausoleum_ghost_b_0007
    {5, 1060, 2, 113, 156, -55, -78}, // mausoleum_ghost_b_0008
    {5, 690, 223, 113, 152, -55, -76}, // mausoleum_ghost_b_0009
    {5, 346, 223, 113, 153, -55, -75}, // mausoleum_ghost_b_0010
    {5, 919, 223, 113, 151, -56, -74}, // mausoleum_ghost_b_0011
    {5, 1520, 2, 113, 155, -55, -77}, // mausoleum_ghost_b_0012
    {5, 1175, 2, 111, 156, -55, -77}, // mausoleum_ghost_b_0013
    {5, 1288, 2, 113, 156, -56, -78}, // mausoleum_ghost_b_0014
    {5, 1635, 2, 115, 155, -56, -77}, // mausoleum_ghost_b_0015
    {5, 1403, 2, 115, 156, -57, -79}, // mausoleum_ghost_b_0016
    {5, 1752, 2, 114, 155, -58, -77}, // mausoleum_ghost_b_0017
    {3, 1936, 2, 109, 159, -55, -79}, // mausoleum_ghost_b_0018
    {5, 718, 2, 111, 157, -55, -78}, // mausoleum_ghost_b_0019
    {5, 831, 2, 111, 157, -56, -78}, // mausoleum_ghost_b_0020
    {5, 1868, 2, 113, 155, -56, -76}, // mausoleum_ghost_b_0021
    {5, 805, 223, 112, 152, -55, -75}, // mausoleum_ghost_b_0022
    {5, 461, 223, 112, 153, -56, -76}, // mausoleum_ghost_b_0023
    {5, 575, 223, 113, 153, -56, -75}, // mausoleum_ghost_b_0024
    {5, 2, 2, 221, 219, -112, -111}, // death_card_mugshot_mausoleum_ghosts2
    {6, 2, 1007, 1724, 899, -864, -451}, // mausoleum_bg_w3
    {6, 2, 2, 1762, 1003, -881, -484}, // mausoleum_fg_w3
    {7, 1738, 1683, 246, 250, -122, -119}, // mausoleum_mg_w3_urn
    {8, 1717, 1289, 185, 123, -87, -124}, // mausoleum_mg_w3_urn_back
    {8, 1531, 1289, 184, 150, -88, -147}, // mausoleum_mg_w3_urn_lid
    {8, 350, 1289, 147, 154, -72, -68}, // mausoleum_mg_w3_urn_no_glow
    {8, 1904, 1289, 96, 20, -42, -73}, // mausoleum_mg_w3_urn_back_no_glow
    {8, 1936, 1037, 92, 47, -46, -30}, // mausoleum_mg_w3_urn_lid_no_glow
    {7, 744, 2, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0001
    {7, 992, 2, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0002
    {7, 1240, 2, 245, 278, -126, -147}, // mausoleum_mg_w3_urn_shake0003
    {7, 1487, 2, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0004
    {7, 994, 1124, 246, 277, -111, -146}, // mausoleum_mg_w3_urn_shake0005
    {6, 1728, 1007, 246, 280, -122, -149}, // mausoleum_mg_w3_urn_shake0006
    {7, 250, 2, 245, 279, -118, -148}, // mausoleum_mg_w3_urn_shake0007
    {7, 1242, 1124, 246, 277, -122, -146}, // mausoleum_mg_w3_urn_shake0008
    {7, 1735, 2, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0009
    {7, 2, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0010
    {7, 250, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0011
    {7, 498, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0012
    {7, 746, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0013
    {7, 994, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0014
    {7, 1242, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0015
    {7, 1490, 284, 245, 278, -126, -147}, // mausoleum_mg_w3_urn_shake0016
    {7, 1737, 284, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0017
    {7, 1490, 1124, 246, 277, -111, -146}, // mausoleum_mg_w3_urn_shake0018
    {7, 497, 2, 245, 279, -118, -148}, // mausoleum_mg_w3_urn_shake0019
    {7, 1738, 1124, 246, 277, -122, -146}, // mausoleum_mg_w3_urn_shake0020
    {7, 2, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0021
    {7, 250, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_shake0022
    {7, 498, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0001
    {7, 2, 1404, 246, 277, -123, -146}, // mausoleum_mg_w3_urn_vibrateSMALL0002
    {7, 250, 1404, 246, 277, -123, -146}, // mausoleum_mg_w3_urn_vibrateSMALL0003
    {7, 746, 564, 246, 278, -120, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0004
    {7, 994, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0005
    {6, 1766, 2, 246, 281, -121, -150}, // mausoleum_mg_w3_urn_vibrateSMALL0006
    {7, 746, 1404, 246, 276, -121, -145}, // mausoleum_mg_w3_urn_vibrateSMALL0007
    {7, 1242, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0008
    {7, 1490, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0009
    {7, 2, 2, 246, 280, -121, -149}, // mausoleum_mg_w3_urn_vibrateSMALL0010
    {7, 1738, 564, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0011
    {7, 2, 844, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateSMALL0012
    {7, 250, 844, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0001
    {7, 994, 1404, 246, 276, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0002
    {7, 498, 844, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0003
    {7, 746, 844, 246, 278, -122, -150}, // mausoleum_mg_w3_urn_vibrateBIG0004
    {7, 1242, 1404, 246, 276, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0005
    {7, 498, 1404, 246, 277, -122, -150}, // mausoleum_mg_w3_urn_vibrateBIG0006
    {7, 994, 844, 246, 278, -122, -153}, // mausoleum_mg_w3_urn_vibrateBIG0007
    {7, 1490, 1404, 246, 276, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0008
    {7, 1738, 1404, 246, 276, -122, -153}, // mausoleum_mg_w3_urn_vibrateBIG0009
    {7, 2, 1683, 246, 276, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0010
    {7, 250, 1683, 246, 276, -122, -153}, // mausoleum_mg_w3_urn_vibrateBIG0011
    {7, 1242, 844, 246, 278, -122, -156}, // mausoleum_mg_w3_urn_vibrateBIG0012
    {7, 1490, 844, 246, 278, -122, -153}, // mausoleum_mg_w3_urn_vibrateBIG0013
    {7, 1738, 844, 246, 278, -122, -156}, // mausoleum_mg_w3_urn_vibrateBIG0014
    {7, 498, 1683, 246, 276, -122, -152}, // mausoleum_mg_w3_urn_vibrateBIG0015
    {7, 2, 1124, 246, 278, -122, -152}, // mausoleum_mg_w3_urn_vibrateBIG0016
    {7, 746, 1683, 246, 276, -122, -152}, // mausoleum_mg_w3_urn_vibrateBIG0017
    {7, 250, 1124, 246, 278, -122, -149}, // mausoleum_mg_w3_urn_vibrateBIG0018
    {7, 994, 1683, 246, 276, -122, -152}, // mausoleum_mg_w3_urn_vibrateBIG0019
    {7, 1242, 1683, 246, 276, -122, -148}, // mausoleum_mg_w3_urn_vibrateBIG0020
    {7, 1490, 1683, 246, 276, -122, -152}, // mausoleum_mg_w3_urn_vibrateBIG0021
    {7, 498, 1124, 246, 278, -122, -148}, // mausoleum_mg_w3_urn_vibrateBIG0022
    {7, 746, 1124, 246, 278, -122, -147}, // mausoleum_mg_w3_urn_vibrateBIG0023
    {8, 1245, 1037, 114, 156, -55, -78}, // mausoleum_ghost_b_0001
    {8, 499, 1289, 111, 154, -55, -76}, // mausoleum_ghost_b_0002
    {8, 790, 1037, 113, 158, -58, -79}, // mausoleum_ghost_b_0003
    {8, 612, 1289, 112, 154, -55, -78}, // mausoleum_ghost_b_0004
    {8, 726, 1289, 115, 153, -55, -76}, // mausoleum_ghost_b_0005
    {8, 905, 1037, 112, 158, -55, -80}, // mausoleum_ghost_b_0006
    {8, 562, 1037, 115, 159, -55, -79}, // mausoleum_ghost_b_0007
    {8, 1361, 1037, 113, 156, -55, -78}, // mausoleum_ghost_b_0008
    {8, 1187, 1289, 113, 152, -55, -76}, // mausoleum_ghost_b_0009
    {8, 843, 1289, 113, 153, -55, -75}, // mausoleum_ghost_b_0010
    {8, 1416, 1289, 113, 151, -56, -74}, // mausoleum_ghost_b_0011
    {8, 1821, 1037, 113, 155, -55, -77}, // mausoleum_ghost_b_0012
    {8, 1476, 1037, 111, 156, -55, -77}, // mausoleum_ghost_b_0013
    {8, 1589, 1037, 113, 156, -56, -78}, // mausoleum_ghost_b_0014
    {8, 2, 1289, 115, 155, -56, -77}, // mausoleum_ghost_b_0015
    {8, 1704, 1037, 115, 156, -57, -79}, // mausoleum_ghost_b_0016
    {8, 119, 1289, 114, 155, -58, -77}, // mausoleum_ghost_b_0017
    {8, 679, 1037, 109, 159, -55, -79}, // mausoleum_ghost_b_0018
    {8, 1019, 1037, 111, 157, -55, -78}, // mausoleum_ghost_b_0019
    {8, 1132, 1037, 111, 157, -56, -78}, // mausoleum_ghost_b_0020
    {8, 235, 1289, 113, 155, -56, -76}, // mausoleum_ghost_b_0021
    {8, 1302, 1289, 112, 152, -55, -75}, // mausoleum_ghost_b_0022
    {8, 958, 1289, 112, 153, -56, -76}, // mausoleum_ghost_b_0023
    {8, 1072, 1289, 113, 153, -56, -75}, // mausoleum_ghost_b_0024
    {8, 339, 1037, 221, 219, -112, -111}, // death_card_mugshot_mausoleum_ghosts3
    {8, 718, 1446, 716, 150, -362, -241}, // mausoleum_mg_w3_torch_sconces_back
    {8, 2, 1446, 714, 152, -362, -241}, // mausoleum_mg_w3_torch_sconces_front
    {8, 2, 2, 334, 261, -158, -140}, // mausoleum_ghost_a_0001
    {8, 2, 525, 328, 255, -155, -139}, // mausoleum_ghost_a_0002
    {8, 996, 2, 318, 259, -148, -140}, // mausoleum_ghost_a_0003
    {8, 982, 265, 327, 256, -154, -139}, // mausoleum_ghost_a_0004
    {8, 1316, 2, 320, 259, -152, -143}, // mausoleum_ghost_a_0005
    {8, 1638, 2, 321, 259, -153, -143}, // mausoleum_ghost_a_0006
    {8, 329, 265, 323, 257, -156, -140}, // mausoleum_ghost_a_0007
    {8, 670, 2, 324, 260, -159, -141}, // mausoleum_ghost_a_0008
    {8, 332, 525, 326, 255, -161, -139}, // mausoleum_ghost_a_0009
    {8, 654, 265, 326, 257, -163, -140}, // mausoleum_ghost_a_0010
    {8, 2, 265, 325, 258, -166, -141}, // mausoleum_ghost_a_0011
    {8, 1311, 265, 327, 256, -168, -140}, // mausoleum_ghost_a_0012
    {8, 660, 525, 324, 255, -168, -138}, // mausoleum_ghost_a_0013
    {8, 2, 782, 324, 253, -167, -137}, // mausoleum_ghost_a_0014
    {8, 338, 2, 330, 261, -168, -135}, // mausoleum_ghost_a_0015
    {8, 1690, 782, 330, 250, -165, -133}, // mausoleum_ghost_a_0016
    {8, 1358, 782, 330, 251, -167, -133}, // mausoleum_ghost_a_0017
    {8, 674, 782, 340, 252, -175, -135}, // mausoleum_ghost_a_0018
    {8, 1640, 265, 338, 256, -176, -137}, // mausoleum_ghost_a_0019
    {8, 986, 525, 348, 255, -183, -137}, // mausoleum_ghost_a_0020
    {8, 328, 782, 344, 253, -174, -135}, // mausoleum_ghost_a_0021
    {8, 1336, 525, 344, 254, -170, -135}, // mausoleum_ghost_a_0022
    {8, 2, 1037, 335, 250, -162, -131}, // mausoleum_ghost_a_0023
    {8, 1016, 782, 340, 252, -160, -135}, // mausoleum_ghost_a_0024
    {8, 1682, 525, 333, 254, -161, -135}, // mausoleum_ghost_a_0025
    {14, 1954, 2, 79, 131, -12, -116}, // chalice_urn_sparkles_0001
    {12, 1939, 2, 86, 134, -17, -116}, // chalice_urn_sparkles_0002
    {17, 1629, 725, 152, 193, -82, -117}, // chalice_urn_sparkles_0003
    {17, 879, 725, 153, 200, -81, -120}, // chalice_urn_sparkles_0004
    {17, 488, 725, 177, 204, -85, -123}, // chalice_urn_sparkles_0005
    {17, 302, 725, 184, 209, -89, -123}, // chalice_urn_sparkles_0006
    {17, 1734, 497, 197, 214, -99, -121}, // chalice_urn_sparkles_0007
    {17, 1165, 497, 205, 217, -108, -123}, // chalice_urn_sparkles_0008
    {17, 2, 497, 210, 226, -109, -125}, // chalice_urn_sparkles_0009
    {17, 1034, 251, 194, 240, -97, -134}, // chalice_urn_sparkles_0010
    {16, 1602, 761, 160, 247, -61, -131}, // chalice_urn_sparkles_0011
    {17, 215, 2, 160, 246, -65, -124}, // chalice_urn_sparkles_0012
    {10, 1899, 2, 141, 251, -50, -122}, // chalice_urn_sparkles_0013
    {15, 1620, 2, 152, 255, -50, -120}, // chalice_urn_sparkles_0014
    {18, 617, 192, 175, 129, -63, -102}, // chalice_urn_sparkles_0015
    {18, 437, 192, 178, 135, -66, -104}, // chalice_urn_sparkles_0016
    {18, 255, 192, 180, 136, -68, -104}, // chalice_urn_sparkles_0017
    {18, 1031, 192, 126, 111, -46, -66}, // chalice_spark_0001
    {18, 1540, 192, 114, 109, -56, -79}, // chalice_spark_0002
    {18, 794, 192, 123, 124, -61, -85}, // chalice_spark_0003
    {18, 115, 192, 138, 141, -69, -94}, // chalice_spark_0004
    {18, 1797, 2, 161, 156, -82, -102}, // chalice_spark_0005
    {18, 1341, 2, 168, 162, -87, -104}, // chalice_spark_0006
    {18, 1637, 2, 158, 160, -80, -103}, // chalice_spark_0007
    {18, 1167, 2, 172, 170, -89, -109}, // chalice_spark_0008
    {18, 702, 2, 186, 176, -92, -113}, // chalice_spark_0009
    {18, 2, 2, 192, 188, -95, -121}, // chalice_spark_0010
    {17, 1783, 725, 198, 193, -98, -124}, // chalice_spark_0011
    {17, 1241, 725, 202, 196, -101, -125}, // chalice_spark_0012
    {17, 1034, 725, 205, 200, -100, -127}, // chalice_spark_0013
    {17, 667, 725, 210, 203, -104, -129}, // chalice_spark_0014
    {18, 1426, 192, 112, 110, -55, -65}, // chalice_appear_0001
    {18, 1159, 192, 110, 111, -52, -65}, // chalice_appear_0002
    {18, 919, 192, 110, 112, -52, -65}, // chalice_appear_0003
    {18, 2, 192, 111, 143, -54, -68}, // chalice_appear_0004
    {17, 1933, 497, 113, 151, -55, -63}, // chalice_appear_0005
    {16, 1923, 509, 113, 173, -54, -70}, // chalice_appear_0006
    {16, 1920, 2, 109, 177, -51, -69}, // chalice_appear_0007
    {17, 1813, 251, 185, 228, -90, -104}, // chalice_appear_0008
    {16, 1764, 761, 196, 247, -97, -112}, // chalice_appear_0009
    {15, 401, 570, 195, 254, -96, -115}, // chalice_appear_0010
    {16, 1165, 2, 190, 251, -89, -119}, // legendary_ghost_idle_0001
    {15, 1703, 570, 188, 252, -88, -118}, // legendary_ghost_idle_0002
    {15, 598, 570, 184, 254, -87, -118}, // legendary_ghost_idle_0003
    {15, 432, 2, 186, 256, -89, -118}, // legendary_ghost_idle_0004
    {15, 620, 2, 190, 256, -92, -118}, // legendary_ghost_idle_0005
    {16, 1357, 2, 185, 251, -90, -116}, // legendary_ghost_idle_0006
    {16, 994, 256, 184, 250, -88, -119}, // legendary_ghost_idle_0007
    {16, 1544, 2, 184, 251, -86, -121}, // legendary_ghost_idle_0008
    {16, 755, 509, 182, 249, -84, -121}, // legendary_ghost_idle_0009
    {15, 784, 570, 175, 254, -78, -123}, // legendary_ghost_idle_0010
    {16, 2, 2, 171, 252, -77, -124}, // legendary_ghost_idle_0011
    {16, 1180, 256, 176, 250, -80, -126}, // legendary_ghost_idle_0012
    {16, 2, 761, 188, 248, -90, -127}, // legendary_ghost_idle_0013
    {17, 583, 2, 186, 245, -91, -127}, // legendary_ghost_idle_0014
    {17, 1211, 2, 191, 244, -93, -128}, // legendary_ghost_idle_0015
    {17, 383, 251, 203, 243, -98, -128}, // legendary_ghost_idle_0016
    {17, 2, 2, 211, 247, -105, -129}, // legendary_ghost_idle_0017
    {15, 812, 2, 208, 256, -104, -127}, // legendary_ghost_idle_0018
    {17, 377, 2, 204, 246, -102, -124}, // legendary_ghost_idle_0019
    {16, 192, 761, 204, 248, -103, -124}, // legendary_ghost_idle_0020
    {16, 939, 509, 195, 249, -93, -122}, // legendary_ghost_idle_0021
    {16, 175, 2, 191, 252, -91, -123}, // legendary_ghost_idle_0022
    {16, 368, 2, 189, 252, -90, -120}, // legendary_ghost_idle_0023
    {16, 1136, 509, 190, 249, -91, -118}, // legendary_ghost_idle_0024
    {16, 1358, 256, 190, 250, -91, -120}, // legendary_ghost_talk_0001
    {16, 1730, 2, 188, 251, -90, -119}, // legendary_ghost_talk_0002
    {15, 1309, 570, 184, 253, -89, -119}, // legendary_ghost_talk_0003
    {15, 1022, 2, 187, 256, -90, -120}, // legendary_ghost_talk_0004
    {15, 1774, 2, 188, 255, -94, -119}, // legendary_ghost_talk_0005
    {16, 559, 2, 183, 252, -89, -118}, // legendary_ghost_talk_0006
    {16, 1328, 509, 183, 249, -90, -120}, // legendary_ghost_talk_0007
    {16, 2, 256, 182, 251, -88, -123}, // legendary_ghost_talk_0008
    {16, 398, 761, 182, 248, -86, -122}, // legendary_ghost_talk_0009
    {15, 961, 570, 171, 254, -75, -125}, // legendary_ghost_talk_0010
    {16, 186, 256, 192, 251, -98, -126}, // legendary_ghost_talk_0011
    {16, 1550, 256, 206, 250, -99, -127}, // legendary_ghost_talk_0012
    {16, 582, 761, 214, 248, -107, -129}, // legendary_ghost_talk_0013
    {17, 1404, 2, 234, 244, -118, -128}, // legendary_ghost_talk_0014
    {17, 1640, 2, 245, 244, -123, -130}, // legendary_ghost_talk_0015
    {17, 588, 251, 240, 242, -118, -129}, // legendary_ghost_talk_0016
    {17, 771, 2, 225, 245, -110, -130}, // legendary_ghost_talk_0017
    {15, 1211, 2, 207, 256, -99, -129}, // legendary_ghost_talk_0018
    {17, 998, 2, 211, 245, -101, -126}, // legendary_ghost_talk_0019
    {16, 798, 761, 216, 248, -104, -126}, // legendary_ghost_talk_0020
    {16, 1016, 761, 218, 248, -106, -123}, // legendary_ghost_talk_0021
    {16, 380, 256, 218, 251, -105, -124}, // legendary_ghost_talk_0022
    {16, 600, 256, 220, 251, -104, -122}, // legendary_ghost_talk_0023
    {16, 1513, 509, 219, 249, -104, -120}, // legendary_ghost_talk_0024
    {16, 1758, 256, 216, 250, -104, -120}, // legendary_ghost_talk_0025
    {16, 744, 2, 212, 252, -105, -119}, // legendary_ghost_talk_0026
    {15, 1495, 570, 206, 253, -98, -119}, // legendary_ghost_talk_0027
    {15, 1420, 2, 198, 256, -96, -120}, // legendary_ghost_talk_0028
    {15, 2, 570, 206, 255, -105, -119}, // legendary_ghost_talk_0029
    {16, 958, 2, 205, 252, -106, -118}, // legendary_ghost_talk_0030
    {16, 1734, 509, 187, 249, -94, -120}, // legendary_ghost_talk_0031
    {16, 2, 509, 176, 250, -82, -123}, // legendary_ghost_talk_0032
    {16, 1236, 761, 176, 248, -80, -122}, // legendary_ghost_talk_0033
    {15, 1134, 570, 173, 254, -79, -125}, // legendary_ghost_talk_0034
    {16, 822, 256, 170, 251, -78, -126}, // legendary_ghost_talk_0035
    {16, 180, 509, 187, 250, -94, -127}, // legendary_ghost_talk_0036
    {16, 1414, 761, 186, 248, -91, -129}, // legendary_ghost_talk_0037
    {17, 2, 251, 186, 244, -93, -128}, // legendary_ghost_talk_0038
    {17, 190, 251, 191, 244, -95, -130}, // legendary_ghost_talk_0039
    {17, 830, 251, 202, 242, -99, -129}, // legendary_ghost_talk_0040
    {17, 1230, 251, 195, 240, -107, 138}, // legendary_ghost_magic_0002
    {17, 1618, 251, 193, 230, -105, 147}, // legendary_ghost_magic_0003
    {17, 214, 497, 189, 223, -102, 156}, // legendary_ghost_magic_0004
    {17, 405, 497, 195, 223, -105, 156}, // legendary_ghost_magic_0005
    {17, 602, 497, 187, 220, -98, 158}, // legendary_ghost_magic_0006
    {17, 791, 497, 192, 220, -105, 159}, // legendary_ghost_magic_0007
    {17, 985, 497, 178, 220, -92, 160}, // legendary_ghost_magic_0008
    {17, 1372, 497, 178, 217, -90, 162}, // legendary_ghost_magic_0009
    {17, 1552, 497, 180, 216, -94, 163}, // legendary_ghost_magic_0010
    {17, 1427, 251, 189, 237, -102, 154}, // legendary_ghost_magic_0012
    {15, 210, 570, 189, 255, -99, 146}, // legendary_ghost_magic_0013
    {9, 1846, 2, 190, 478, -99, -60}, // legendary_ghost_magic_0014
    {15, 2, 2, 232, 566, -116, -140}, // legendary_ghost_magic_0016
    {14, 1726, 2, 226, 729, -113, -304}, // legendary_ghost_magic_0017
    {13, 1528, 2, 276, 805, -140, -375}, // legendary_ghost_magic_0018
    {12, 1080, 2, 326, 842, -167, -413}, // legendary_ghost_magic_0019
    {10, 1317, 2, 361, 854, -192, -425}, // legendary_ghost_magic_0020
    {9, 2, 2, 411, 865, -216, -434}, // legendary_ghost_magic_0021
    {11, 2, 2, 439, 852, -220, -423}, // legendary_ghost_magic_0022
    {11, 443, 2, 464, 852, -228, -427}, // legendary_ghost_magic_0023
    {14, 982, 2, 510, 798, -251, -372}, // legendary_ghost_magic_0024
    {12, 1408, 2, 529, 842, -263, -413}, // legendary_ghost_magic_0025
    {10, 775, 2, 540, 855, -268, -425}, // legendary_ghost_magic_0026
    {9, 864, 2, 545, 862, -270, -435}, // legendary_ghost_magic_0027
    {11, 1369, 2, 552, 851, -276, -423}, // legendary_ghost_magic_0028
    {10, 2, 2, 553, 856, -275, -426}, // legendary_ghost_magic_0029
    {14, 210, 2, 553, 800, -277, -371}, // legendary_ghost_magic_0030
    {13, 219, 2, 422, 838, -216, -411}, // legendary_ghost_magic_0031
    {12, 446, 2, 405, 848, -220, -423}, // legendary_ghost_magic_0032
    {9, 415, 2, 219, 864, -109, -435}, // legendary_ghost_magic_0033
    {10, 1680, 2, 217, 852, -108, -423}, // legendary_ghost_magic_0034
    {9, 1638, 2, 206, 856, -102, -427}, // legendary_ghost_magic_0035
    {14, 2, 2, 206, 801, -102, -370}, // legendary_ghost_magic_0036
    {13, 2, 2, 215, 840, -108, -411}, // legendary_ghost_magic_0037
    {12, 2, 2, 217, 851, -109, -424}, // legendary_ghost_magic_0038
    {9, 1411, 2, 225, 859, -112, -435}, // legendary_ghost_magic_0039
    {12, 221, 2, 223, 849, -111, -423}, // legendary_ghost_magic_0040
    {10, 557, 2, 216, 856, -107, -427}, // legendary_ghost_magic_0041
    {13, 1806, 2, 222, 802, -109, -372}, // legendary_ghost_magic_0042
    {13, 643, 2, 226, 837, -113, -410}, // legendary_ghost_magic_0043
    {12, 853, 2, 225, 848, -112, -420}, // legendary_ghost_magic_0044
    {9, 636, 2, 226, 864, -113, -435}, // legendary_ghost_magic_0045
    {11, 909, 2, 230, 852, -116, -423}, // legendary_ghost_magic_0046
    {11, 1141, 2, 226, 852, -115, -427}, // legendary_ghost_magic_0047
    {13, 1302, 2, 224, 811, -114, -388}, // legendary_ghost_magic_0048
    {14, 1494, 2, 230, 798, -117, -377}, // legendary_ghost_magic_0049
    {13, 871, 2, 225, 812, -115, -398}, // legendary_ghost_magic_0050
    {14, 765, 2, 215, 800, -112, -395}, // legendary_ghost_magic_0051
    {13, 1098, 2, 202, 812, -110, -415}, // legendary_ghost_magic_0052
    {15, 236, 2, 194, 259, -104, 131}, // legendary_ghost_magic_0053
    {16, 369, 509, 190, 250, -102, 130}, // legendary_ghost_magic_0054
    {16, 561, 509, 192, 250, -101, 130}, // legendary_ghost_magic_0055
    {16, 1976, 256, 54, 104, -9, -84}, // lv2-1_magician_sparkle_fx_0001
    {15, 1964, 2, 62, 109, -13, -84}, // lv2-1_magician_sparkle_fx_0002
    {18, 1511, 2, 124, 161, -75, -83}, // lv2-1_magician_sparkle_fx_0003
    {18, 1040, 2, 125, 171, -74, -87}, // lv2-1_magician_sparkle_fx_0004
    {18, 890, 2, 148, 174, -78, -90}, // lv2-1_magician_sparkle_fx_0005
    {18, 545, 2, 155, 178, -81, -89}, // lv2-1_magician_sparkle_fx_0006
    {18, 196, 2, 169, 185, -94, -90}, // lv2-1_magician_sparkle_fx_0007
    {18, 367, 2, 176, 185, -101, -90}, // lv2-1_magician_sparkle_fx_0008
    {17, 1445, 725, 182, 194, -102, -93}, // lv2-1_magician_sparkle_fx_0009
    {17, 136, 725, 164, 210, -90, -102}, // lv2-1_magician_sparkle_fx_0010
    {17, 1887, 2, 130, 218, -54, -99}, // lv2-1_magician_sparkle_fx_0011
    {17, 2, 725, 132, 214, -59, -91}, // lv2-1_magician_sparkle_fx_0012
    {11, 1923, 2, 113, 218, -44, -90}, // lv2-1_magician_sparkle_fx_0013
    {15, 1893, 570, 126, 220, -45, -87}, // lv2-1_magician_sparkle_fx_0014
    {18, 1656, 192, 145, 105, -57, -72}, // lv2-1_magician_sparkle_fx_0015
    {18, 1803, 192, 147, 105, -60, -70}, // lv2-1_magician_sparkle_fx_0016
    {18, 1271, 192, 153, 111, -63, -74}, // lv2-1_magician_sparkle_fx_0017
};

// assets/mausoleum_rays.png: 120 cuadros a 1/5, 13 por fila. `X`, `Y`: su esquina desde el pivote.
const int MAUS_RAYS = 120, MAUS_RAY_COLUMNS = 13, MAUS_RAY_W = 148, MAUS_RAY_H = 153, MAUS_RAY_STEP_X = 150,
          MAUS_RAY_STEP_Y = 155, MAUS_RAY_X = -419, MAUS_RAY_Y = -325, MAUS_RAY_SCALE = 5;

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
