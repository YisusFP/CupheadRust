#pragma once
#include "atlas_types.h"
#include <cstdint>

const int MDHR_ATLAS_PAGES = 34;
const int MDHR_FRAME_COUNT = 100;
const int TITLE_ATLAS_PAGES = 12;
const int TITLE_ANIM_COUNT = 34;
const int TITLE_SPR_BG = 1;
const int TITLE_SPR_CHIPS = 2;

const int SLOT_SPR_BG_TEACUP = 29;
const int SLOT_SPR_CARD = 4;
const int SLOT_SPR_BOX_UNSEL = 3;
const int SLOT_SPR_BOX_UNSEL_CHAOS = 13;
const int SLOT_SPR_BOX_SEL_CH = 25;
const int SLOT_SPR_BOX_SEL_CH_CHAOS = 11;
const int SLOT_SPR_BOX_SEL_MM = 23;
const int SLOT_SPR_BOX_SEL_MM_CHAOS = 16;
const int SLOT_SPR_BOX_A_EXPERT = 30;
const int SLOT_SPR_BOX_A_COMPLETE = 19;
const int SLOT_SPR_BOX_B_EXPERT = 22;
const int SLOT_SPR_BOX_B_COMPLETE = 31;
const int SLOT_SPR_WARNING = 1;
const int SLOT_SPR_WARNING_CHAOS = 5;
const int SLOT_SPR_AVATAR_CH = 32;
const int SLOT_SPR_AVATAR_MM = 12;
const int SLOT_SPR_BOTTOM_CH = 28;
const int SLOT_SPR_BOTTOM_MM = 6;

enum MenuUiSprite {
    UI_OPTIONS_CARD = 0,
    UI_PAUSE_CARD = 1,
    UI_PRESS_ANY_EN = 2,
    UI_PRESS_ANY_ES = 3,
    UI_MAIN_START_EN_SEL = 4,
    UI_MAIN_START_ES_SEL = 5,
    UI_MAIN_START_EN_UNSEL = 6,
    UI_MAIN_START_ES_UNSEL = 7,
    UI_MAIN_OPTIONS_EN_SEL = 8,
    UI_MAIN_OPTIONS_ES_SEL = 9,
    UI_MAIN_OPTIONS_EN_UNSEL = 10,
    UI_MAIN_OPTIONS_ES_UNSEL = 11,
    UI_MAIN_EXIT_EN_SEL = 12,
    UI_MAIN_EXIT_ES_SEL = 13,
    UI_MAIN_EXIT_EN_UNSEL = 14,
    UI_MAIN_EXIT_ES_UNSEL = 15,
    UI_SLOT_NEW_EN_SEL = 16,
    UI_SLOT_NEW_ES_SEL = 17,
    UI_SLOT_NEW_EN_UNSEL = 18,
    UI_SLOT_NEW_ES_UNSEL = 19,
    UI_SLOT_ISLE1_EN_SEL = 20,
    UI_SLOT_ISLE1_ES_SEL = 21,
    UI_SLOT_ISLE1_EN_UNSEL = 22,
    UI_SLOT_ISLE1_ES_UNSEL = 23,
    UI_SLOT_ISLE2_EN_SEL = 24,
    UI_SLOT_ISLE2_ES_SEL = 25,
    UI_SLOT_ISLE2_EN_UNSEL = 26,
    UI_SLOT_ISLE2_ES_UNSEL = 27,
    UI_SLOT_ISLE3_EN_SEL = 28,
    UI_SLOT_ISLE3_ES_SEL = 29,
    UI_SLOT_ISLE3_EN_UNSEL = 30,
    UI_SLOT_ISLE3_ES_UNSEL = 31,
    UI_SLOT_ISLE4_EN_SEL = 32,
    UI_SLOT_ISLE4_ES_SEL = 33,
    UI_SLOT_ISLE4_EN_UNSEL = 34,
    UI_SLOT_ISLE4_ES_UNSEL = 35,
    UI_PLEASE_SELECT_EN = 36,
    UI_PLEASE_SELECT_ES = 37,
    UI_SLOT_CH_A_SEL = 38,
    UI_SLOT_CH_A_UNSEL = 39,
    UI_DEL_CH_A = 40,
    UI_SLOT_MM_A_SEL = 41,
    UI_SLOT_MM_A_UNSEL = 42,
    UI_DEL_MM_A = 43,
    UI_SLOT_CH_B_SEL = 44,
    UI_SLOT_CH_B_UNSEL = 45,
    UI_DEL_CH_B = 46,
    UI_SLOT_MM_B_SEL = 47,
    UI_SLOT_MM_B_UNSEL = 48,
    UI_DEL_MM_B = 49,
    UI_SLOT_CH_C_SEL = 50,
    UI_SLOT_CH_C_UNSEL = 51,
    UI_DEL_CH_C = 52,
    UI_SLOT_MM_C_SEL = 53,
    UI_SLOT_MM_C_UNSEL = 54,
    UI_DEL_MM_C = 55,
    UI_DIG_0 = 56,
    UI_DIG_1 = 57,
    UI_DIG_2 = 58,
    UI_DIG_3 = 59,
    UI_DIG_4 = 60,
    UI_DIG_5 = 61,
    UI_DIG_6 = 62,
    UI_DIG_7 = 63,
    UI_DIG_8 = 64,
    UI_DIG_9 = 65,
    UI_DIG_10 = 66,
    UI_DIG_11 = 67,
    UI_DEL_PROMPT_EN = 68,
    UI_DEL_PROMPT_ES = 69,
    UI_DEL_YES_EN_SEL = 70,
    UI_DEL_YES_ES_SEL = 71,
    UI_DEL_YES_EN_UNSEL = 72,
    UI_DEL_YES_ES_UNSEL = 73,
    UI_DEL_NO_EN_SEL = 74,
    UI_DEL_NO_ES_SEL = 75,
    UI_DEL_NO_EN_UNSEL = 76,
    UI_DEL_NO_ES_UNSEL = 77,
    UI_OPT_CAT_AUDIO_EN_SEL = 78,
    UI_OPT_CAT_AUDIO_ES_SEL = 79,
    UI_OPT_CAT_AUDIO_EN_UNSEL = 80,
    UI_OPT_CAT_AUDIO_ES_UNSEL = 81,
    UI_OPT_CAT_VISUAL_EN_SEL = 82,
    UI_OPT_CAT_VISUAL_ES_SEL = 83,
    UI_OPT_CAT_VISUAL_EN_UNSEL = 84,
    UI_OPT_CAT_VISUAL_ES_UNSEL = 85,
    UI_OPT_CAT_CONTROLS_EN_SEL = 86,
    UI_OPT_CAT_CONTROLS_ES_SEL = 87,
    UI_OPT_CAT_CONTROLS_EN_UNSEL = 88,
    UI_OPT_CAT_CONTROLS_ES_UNSEL = 89,
    UI_OPT_CAT_LANGUAGE_EN_SEL = 90,
    UI_OPT_CAT_LANGUAGE_ES_SEL = 91,
    UI_OPT_CAT_LANGUAGE_EN_UNSEL = 92,
    UI_OPT_CAT_LANGUAGE_ES_UNSEL = 93,
    UI_OPT_BACK_EN_SEL = 94,
    UI_OPT_BACK_ES_SEL = 95,
    UI_OPT_BACK_EN_UNSEL = 96,
    UI_OPT_BACK_ES_UNSEL = 97,
    UI_OPT_MASTER_EN_SEL = 98,
    UI_OPT_MASTER_ES_SEL = 99,
    UI_OPT_MASTER_EN_UNSEL = 100,
    UI_OPT_MASTER_ES_UNSEL = 101,
    UI_OPT_SFX_EN_SEL = 102,
    UI_OPT_SFX_ES_SEL = 103,
    UI_OPT_SFX_EN_UNSEL = 104,
    UI_OPT_SFX_ES_UNSEL = 105,
    UI_OPT_MUSIC_EN_SEL = 106,
    UI_OPT_MUSIC_ES_SEL = 107,
    UI_OPT_MUSIC_EN_UNSEL = 108,
    UI_OPT_MUSIC_ES_UNSEL = 109,
    UI_OPT_VINTAGE_EN_SEL = 110,
    UI_OPT_VINTAGE_ES_SEL = 111,
    UI_OPT_VINTAGE_EN_UNSEL = 112,
    UI_OPT_VINTAGE_ES_UNSEL = 113,
    UI_OPT_RESOLUTION_EN_SEL = 114,
    UI_OPT_RESOLUTION_ES_SEL = 115,
    UI_OPT_RESOLUTION_EN_UNSEL = 116,
    UI_OPT_RESOLUTION_ES_UNSEL = 117,
    UI_OPT_DISPLAY_EN_SEL = 118,
    UI_OPT_DISPLAY_ES_SEL = 119,
    UI_OPT_DISPLAY_EN_UNSEL = 120,
    UI_OPT_DISPLAY_ES_UNSEL = 121,
    UI_OPT_VSYNC_EN_SEL = 122,
    UI_OPT_VSYNC_ES_SEL = 123,
    UI_OPT_VSYNC_EN_UNSEL = 124,
    UI_OPT_VSYNC_ES_UNSEL = 125,
    UI_OPT_OVERSCAN_EN_SEL = 126,
    UI_OPT_OVERSCAN_ES_SEL = 127,
    UI_OPT_OVERSCAN_EN_UNSEL = 128,
    UI_OPT_OVERSCAN_ES_UNSEL = 129,
    UI_OPT_BRIGHTNESS_EN_SEL = 130,
    UI_OPT_BRIGHTNESS_ES_SEL = 131,
    UI_OPT_BRIGHTNESS_EN_UNSEL = 132,
    UI_OPT_BRIGHTNESS_ES_UNSEL = 133,
    UI_OPT_COLORBLEED_EN_SEL = 134,
    UI_OPT_COLORBLEED_ES_SEL = 135,
    UI_OPT_COLORBLEED_EN_UNSEL = 136,
    UI_OPT_COLORBLEED_ES_UNSEL = 137,
    UI_OPT_FILTER_EN_SEL = 138,
    UI_OPT_FILTER_ES_SEL = 139,
    UI_OPT_FILTER_EN_UNSEL = 140,
    UI_OPT_FILTER_ES_UNSEL = 141,
    UI_VAL_RES_720_EN_SEL = 142,
    UI_VAL_RES_720_ES_SEL = 143,
    UI_VAL_RES_720_EN_UNSEL = 144,
    UI_VAL_RES_720_ES_UNSEL = 145,
    UI_VAL_RES_900_EN_SEL = 146,
    UI_VAL_RES_900_ES_SEL = 147,
    UI_VAL_RES_900_EN_UNSEL = 148,
    UI_VAL_RES_900_ES_UNSEL = 149,
    UI_VAL_RES_1080_EN_SEL = 150,
    UI_VAL_RES_1080_ES_SEL = 151,
    UI_VAL_RES_1080_EN_UNSEL = 152,
    UI_VAL_RES_1080_ES_UNSEL = 153,
    UI_VAL_ON_EN_SEL = 154,
    UI_VAL_ON_ES_SEL = 155,
    UI_VAL_ON_EN_UNSEL = 156,
    UI_VAL_ON_ES_UNSEL = 157,
    UI_VAL_OFF_EN_SEL = 158,
    UI_VAL_OFF_ES_SEL = 159,
    UI_VAL_OFF_EN_UNSEL = 160,
    UI_VAL_OFF_ES_UNSEL = 161,
    UI_VAL_WINDOWED_EN_SEL = 162,
    UI_VAL_WINDOWED_ES_SEL = 163,
    UI_VAL_WINDOWED_EN_UNSEL = 164,
    UI_VAL_WINDOWED_ES_UNSEL = 165,
    UI_VAL_FULLSCREEN_EN_SEL = 166,
    UI_VAL_FULLSCREEN_ES_SEL = 167,
    UI_VAL_FULLSCREEN_EN_UNSEL = 168,
    UI_VAL_FULLSCREEN_ES_UNSEL = 169,
    UI_VAL_F_NONE_EN_SEL = 170,
    UI_VAL_F_NONE_ES_SEL = 171,
    UI_VAL_F_NONE_EN_UNSEL = 172,
    UI_VAL_F_NONE_ES_UNSEL = 173,
    UI_VAL_F_2STRIP_EN_SEL = 174,
    UI_VAL_F_2STRIP_ES_SEL = 175,
    UI_VAL_F_2STRIP_EN_UNSEL = 176,
    UI_VAL_F_2STRIP_ES_UNSEL = 177,
    UI_VAL_F_BW_EN_SEL = 178,
    UI_VAL_F_BW_ES_SEL = 179,
    UI_VAL_F_BW_EN_UNSEL = 180,
    UI_VAL_F_BW_ES_UNSEL = 181,
    UI_OPT_LANG_HDR_EN = 182,
    UI_OPT_LANG_HDR_ES = 183,
    UI_LANG_EN_SEL = 184,
    UI_LANG_EN_UNSEL = 185,
    UI_LANG_ES_LA_SEL = 186,
    UI_LANG_ES_LA_UNSEL = 187,
    UI_LANG_ES_EU_SEL = 188,
    UI_LANG_ES_EU_UNSEL = 189,
    UI_SLIDER_0_SEL = 190,
    UI_SLIDER_0_UNSEL = 191,
    UI_SLIDER_1_SEL = 192,
    UI_SLIDER_1_UNSEL = 193,
    UI_SLIDER_2_SEL = 194,
    UI_SLIDER_2_UNSEL = 195,
    UI_SLIDER_3_SEL = 196,
    UI_SLIDER_3_UNSEL = 197,
    UI_SLIDER_4_SEL = 198,
    UI_SLIDER_4_UNSEL = 199,
    UI_SLIDER_5_SEL = 200,
    UI_SLIDER_5_UNSEL = 201,
    UI_SLIDER_6_SEL = 202,
    UI_SLIDER_6_UNSEL = 203,
    UI_SLIDER_7_SEL = 204,
    UI_SLIDER_7_UNSEL = 205,
    UI_SLIDER_8_SEL = 206,
    UI_SLIDER_8_UNSEL = 207,
    UI_SLIDER_9_SEL = 208,
    UI_SLIDER_9_UNSEL = 209,
    UI_SLIDER_10_SEL = 210,
    UI_SLIDER_10_UNSEL = 211,
    UI_CONTROLS_SHEET_EN = 212,
    UI_CONTROLS_SHEET_ES = 213,
    UI_PAUSE_RESUME_EN_SEL = 214,
    UI_PAUSE_RESUME_ES_SEL = 215,
    UI_PAUSE_RESUME_EN_UNSEL = 216,
    UI_PAUSE_RESUME_ES_UNSEL = 217,
    UI_PAUSE_RETRY_EN_SEL = 218,
    UI_PAUSE_RETRY_ES_SEL = 219,
    UI_PAUSE_RETRY_EN_UNSEL = 220,
    UI_PAUSE_RETRY_ES_UNSEL = 221,
    UI_PAUSE_OPTIONS_EN_SEL = 222,
    UI_PAUSE_OPTIONS_ES_SEL = 223,
    UI_PAUSE_OPTIONS_EN_UNSEL = 224,
    UI_PAUSE_OPTIONS_ES_UNSEL = 225,
    UI_PAUSE_EXIT_MAP_EN_SEL = 226,
    UI_PAUSE_EXIT_MAP_ES_SEL = 227,
    UI_PAUSE_EXIT_MAP_EN_UNSEL = 228,
    UI_PAUSE_EXIT_MAP_ES_UNSEL = 229,
    UI_PAUSE_EXIT_TITLE_EN_SEL = 230,
    UI_PAUSE_EXIT_TITLE_ES_SEL = 231,
    UI_PAUSE_EXIT_TITLE_EN_UNSEL = 232,
    UI_PAUSE_EXIT_TITLE_ES_UNSEL = 233,
    UI_PAUSE_QUIT_EN_SEL = 234,
    UI_PAUSE_QUIT_ES_SEL = 235,
    UI_PAUSE_QUIT_EN_UNSEL = 236,
    UI_PAUSE_QUIT_ES_UNSEL = 237,
    UI_PROMPT_CONFIRM_EN = 238,
    UI_PROMPT_CONFIRM_ES = 239,
    UI_PROMPT_BACK_EN = 240,
    UI_PROMPT_BACK_ES = 241,
    UI_PROMPT_DELETE_EN = 242,
    UI_PROMPT_DELETE_ES = 243,
    UI_COUNT = 244
};

static const SpriteFrame MENU_UI_SPRITES[UI_COUNT] = {
    {0, 2, 2, 592, 524, -296, -262}, // UI_OPTIONS_CARD
    {0, 2, 528, 512, 296, -256, -148}, // UI_PAUSE_CARD
    {0, 844, 528, 341, 50, -171, -25}, // UI_PRESS_ANY_EN
    {0, 1445, 528, 498, 49, -249, -25}, // UI_PRESS_ANY_ES
    {0, 1760, 1351, 105, 25, -53, -13}, // UI_MAIN_START_EN_SEL
    {0, 376, 1351, 154, 25, -77, -13}, // UI_MAIN_START_ES_SEL
    {0, 1867, 1351, 105, 25, -53, -13}, // UI_MAIN_START_EN_UNSEL
    {0, 532, 1351, 154, 25, -77, -13}, // UI_MAIN_START_ES_UNSEL
    {0, 1783, 1239, 150, 26, -75, -13}, // UI_MAIN_OPTIONS_EN_SEL
    {0, 1704, 1211, 173, 26, -87, -13}, // UI_MAIN_OPTIONS_ES_SEL
    {0, 2, 1267, 150, 26, -75, -13}, // UI_MAIN_OPTIONS_EN_UNSEL
    {0, 2, 1239, 173, 26, -87, -13}, // UI_MAIN_OPTIONS_ES_UNSEL
    {0, 1801, 1295, 71, 26, -36, -13}, // UI_MAIN_EXIT_EN_SEL
    {0, 214, 1378, 96, 25, -48, -13}, // UI_MAIN_EXIT_ES_SEL
    {0, 1874, 1295, 71, 26, -36, -13}, // UI_MAIN_EXIT_EN_UNSEL
    {0, 312, 1378, 96, 25, -48, -13}, // UI_MAIN_EXIT_ES_UNSEL
    {0, 410, 1378, 78, 25, -39, -13}, // UI_SLOT_NEW_EN_SEL
    {0, 1532, 1070, 111, 27, -56, -14}, // UI_SLOT_NEW_ES_SEL
    {0, 490, 1378, 78, 25, -39, -13}, // UI_SLOT_NEW_EN_UNSEL
    {0, 1645, 1070, 111, 27, -56, -14}, // UI_SLOT_NEW_ES_UNSEL
    {0, 1507, 1012, 206, 27, -103, -14}, // UI_SLOT_ISLE1_EN_SEL
    {0, 1706, 1127, 209, 26, -105, -13}, // UI_SLOT_ISLE1_ES_SEL
    {0, 1715, 1012, 206, 27, -103, -14}, // UI_SLOT_ISLE1_EN_UNSEL
    {0, 2, 1155, 209, 26, -105, -13}, // UI_SLOT_ISLE1_ES_UNSEL
    {0, 620, 1041, 202, 27, -101, -14}, // UI_SLOT_ISLE2_EN_SEL
    {0, 1473, 1155, 206, 26, -103, -13}, // UI_SLOT_ISLE2_ES_SEL
    {0, 824, 1041, 202, 27, -101, -14}, // UI_SLOT_ISLE2_EN_UNSEL
    {0, 1681, 1155, 206, 26, -103, -13}, // UI_SLOT_ISLE2_ES_UNSEL
    {0, 2, 1012, 223, 27, -112, -14}, // UI_SLOT_ISLE3_EN_SEL
    {0, 2, 1127, 211, 26, -106, -13}, // UI_SLOT_ISLE3_ES_SEL
    {0, 227, 1012, 223, 27, -112, -14}, // UI_SLOT_ISLE3_EN_UNSEL
    {0, 215, 1127, 211, 26, -106, -13}, // UI_SLOT_ISLE3_ES_UNSEL
    {0, 1588, 1041, 149, 27, -75, -14}, // UI_SLOT_ISLE4_EN_SEL
    {0, 1244, 1183, 203, 26, -102, -13}, // UI_SLOT_ISLE4_ES_SEL
    {0, 1739, 1041, 149, 27, -75, -14}, // UI_SLOT_ISLE4_EN_UNSEL
    {0, 1449, 1183, 203, 26, -102, -13}, // UI_SLOT_ISLE4_ES_UNSEL
    {0, 2, 826, 179, 48, -90, -24}, // UI_PLEASE_SELECT_EN
    {0, 183, 826, 159, 48, -80, -24}, // UI_PLEASE_SELECT_ES
    {0, 428, 1127, 211, 26, -106, -13}, // UI_SLOT_CH_A_SEL
    {0, 641, 1127, 211, 26, -106, -13}, // UI_SLOT_CH_A_UNSEL
    {0, 854, 1127, 211, 26, -106, -13}, // UI_DEL_CH_A
    {0, 213, 1155, 208, 26, -104, -13}, // UI_SLOT_MM_A_SEL
    {0, 423, 1155, 208, 26, -104, -13}, // UI_SLOT_MM_A_UNSEL
    {0, 633, 1155, 208, 26, -104, -13}, // UI_DEL_MM_A
    {0, 880, 1012, 207, 27, -104, -14}, // UI_SLOT_CH_B_SEL
    {0, 1089, 1012, 207, 27, -104, -14}, // UI_SLOT_CH_B_UNSEL
    {0, 1298, 1012, 207, 27, -104, -14}, // UI_DEL_CH_B
    {0, 2, 1041, 204, 27, -102, -14}, // UI_SLOT_MM_B_SEL
    {0, 208, 1041, 204, 27, -102, -14}, // UI_SLOT_MM_B_UNSEL
    {0, 414, 1041, 204, 27, -102, -14}, // UI_DEL_MM_B
    {0, 1067, 1127, 211, 26, -106, -13}, // UI_SLOT_CH_C_SEL
    {0, 1280, 1127, 211, 26, -106, -13}, // UI_SLOT_CH_C_UNSEL
    {0, 1493, 1127, 211, 26, -106, -13}, // UI_DEL_CH_C
    {0, 843, 1155, 208, 26, -104, -13}, // UI_SLOT_MM_C_SEL
    {0, 1053, 1155, 208, 26, -104, -13}, // UI_SLOT_MM_C_UNSEL
    {0, 1263, 1155, 208, 26, -104, -13}, // UI_DEL_MM_C
    {0, 529, 1323, 19, 26, 0, -13}, // UI_DIG_0
    {0, 813, 1378, 12, 25, 0, -13}, // UI_DIG_1
    {0, 734, 1378, 18, 25, 0, -13}, // UI_DIG_2
    {0, 794, 1378, 17, 25, 0, -13}, // UI_DIG_3
    {0, 692, 1378, 19, 25, 0, -13}, // UI_DIG_4
    {0, 571, 1323, 18, 26, 0, -13}, // UI_DIG_5
    {0, 713, 1378, 19, 25, 0, -13}, // UI_DIG_6
    {0, 754, 1378, 18, 25, 0, -13}, // UI_DIG_7
    {0, 550, 1323, 19, 26, 0, -13}, // UI_DIG_8
    {0, 774, 1378, 18, 25, 0, -13}, // UI_DIG_9
    {0, 493, 1323, 34, 26, 0, -13}, // UI_DIG_10
    {0, 591, 1323, 17, 26, 0, -13}, // UI_DIG_11
    {0, 1187, 528, 256, 50, -128, -25}, // UI_DEL_PROMPT_EN
    {0, 516, 528, 326, 54, -163, -27}, // UI_DEL_PROMPT_ES
    {0, 570, 1378, 59, 25, -30, -13}, // UI_DEL_YES_EN_SEL
    {0, 284, 948, 31, 32, -16, -16}, // UI_DEL_YES_ES_SEL
    {0, 631, 1378, 59, 25, -30, -13}, // UI_DEL_YES_EN_UNSEL
    {0, 317, 948, 31, 32, -16, -16}, // UI_DEL_YES_ES_UNSEL
    {0, 69, 1323, 51, 26, -26, -13}, // UI_DEL_NO_EN_SEL
    {0, 122, 1323, 51, 26, -26, -13}, // UI_DEL_NO_ES_SEL
    {0, 175, 1323, 51, 26, -26, -13}, // UI_DEL_NO_EN_UNSEL
    {0, 228, 1323, 51, 26, -26, -13}, // UI_DEL_NO_ES_UNSEL
    {0, 1385, 1295, 108, 26, -54, -13}, // UI_OPT_CAT_AUDIO_EN_SEL
    {0, 1546, 1267, 131, 26, -66, -13}, // UI_OPT_CAT_AUDIO_ES_SEL
    {0, 1495, 1295, 108, 26, -54, -13}, // UI_OPT_CAT_AUDIO_EN_UNSEL
    {0, 1679, 1267, 131, 26, -66, -13}, // UI_OPT_CAT_AUDIO_ES_UNSEL
    {0, 1060, 1070, 116, 27, -58, -14}, // UI_OPT_CAT_VISUAL_EN_SEL
    {0, 1178, 1070, 116, 27, -58, -14}, // UI_OPT_CAT_VISUAL_ES_SEL
    {0, 1296, 1070, 116, 27, -58, -14}, // UI_OPT_CAT_VISUAL_EN_UNSEL
    {0, 1414, 1070, 116, 27, -58, -14}, // UI_OPT_CAT_VISUAL_ES_UNSEL
    {0, 976, 1211, 183, 26, -92, -13}, // UI_OPT_CAT_CONTROLS_EN_SEL
    {0, 1654, 1183, 202, 26, -101, -13}, // UI_OPT_CAT_CONTROLS_ES_SEL
    {0, 1161, 1211, 183, 26, -92, -13}, // UI_OPT_CAT_CONTROLS_EN_UNSEL
    {0, 2, 1211, 202, 26, -101, -13}, // UI_OPT_CAT_CONTROLS_ES_UNSEL
    {0, 600, 1211, 186, 26, -93, -13}, // UI_OPT_CAT_LANGUAGE_EN_SEL
    {0, 651, 1295, 125, 26, -63, -13}, // UI_OPT_CAT_LANGUAGE_ES_SEL
    {0, 788, 1211, 186, 26, -93, -13}, // UI_OPT_CAT_LANGUAGE_EN_UNSEL
    {0, 778, 1295, 125, 26, -63, -13}, // UI_OPT_CAT_LANGUAGE_ES_UNSEL
    {0, 1758, 1070, 89, 27, -45, -14}, // UI_OPT_BACK_EN_SEL
    {0, 558, 1070, 125, 27, -63, -14}, // UI_OPT_BACK_ES_SEL
    {0, 1849, 1070, 89, 27, -45, -14}, // UI_OPT_BACK_EN_UNSEL
    {0, 685, 1070, 125, 27, -63, -14}, // UI_OPT_BACK_ES_UNSEL
    {0, 1280, 948, 284, 27, -142, -14}, // UI_OPT_MASTER_EN_SEL
    {0, 1542, 1323, 188, 25, -94, -13}, // UI_OPT_MASTER_ES_SEL
    {0, 1566, 948, 284, 27, -142, -14}, // UI_OPT_MASTER_EN_UNSEL
    {0, 1732, 1323, 188, 25, -94, -13}, // UI_OPT_MASTER_ES_UNSEL
    {0, 452, 1012, 212, 27, -106, -14}, // UI_OPT_SFX_EN_SEL
    {0, 859, 1239, 154, 26, -77, -13}, // UI_OPT_SFX_ES_SEL
    {0, 666, 1012, 212, 27, -106, -14}, // UI_OPT_SFX_EN_UNSEL
    {0, 1015, 1239, 154, 26, -77, -13}, // UI_OPT_SFX_ES_UNSEL
    {0, 528, 983, 258, 27, -129, -14}, // UI_OPT_MUSIC_EN_SEL
    {0, 2, 948, 139, 33, -70, -17}, // UI_OPT_MUSIC_ES_SEL
    {0, 788, 983, 258, 27, -129, -14}, // UI_OPT_MUSIC_EN_UNSEL
    {0, 143, 948, 139, 33, -70, -17}, // UI_OPT_MUSIC_ES_UNSEL
    {0, 2, 983, 261, 27, -131, -14}, // UI_OPT_VINTAGE_EN_SEL
    {0, 416, 948, 234, 29, -117, -15}, // UI_OPT_VINTAGE_ES_SEL
    {0, 265, 983, 261, 27, -131, -14}, // UI_OPT_VINTAGE_EN_UNSEL
    {0, 652, 948, 234, 29, -117, -15}, // UI_OPT_VINTAGE_ES_UNSEL
    {0, 1026, 1099, 220, 26, -110, -13}, // UI_OPT_RESOLUTION_EN_SEL
    {0, 888, 948, 194, 29, -97, -15}, // UI_OPT_RESOLUTION_ES_SEL
    {0, 1248, 1099, 220, 26, -110, -13}, // UI_OPT_RESOLUTION_EN_UNSEL
    {0, 1084, 948, 194, 29, -97, -15}, // UI_OPT_RESOLUTION_ES_UNSEL
    {0, 688, 1351, 144, 25, -72, -13}, // UI_OPT_DISPLAY_EN_SEL
    {0, 2, 1351, 185, 25, -93, -13}, // UI_OPT_DISPLAY_ES_SEL
    {0, 834, 1351, 144, 25, -72, -13}, // UI_OPT_DISPLAY_EN_UNSEL
    {0, 189, 1351, 185, 25, -93, -13}, // UI_OPT_DISPLAY_ES_UNSEL
    {0, 905, 1295, 118, 26, -59, -13}, // UI_OPT_VSYNC_EN_SEL
    {0, 1025, 1295, 118, 26, -59, -13}, // UI_OPT_VSYNC_ES_SEL
    {0, 1145, 1295, 118, 26, -59, -13}, // UI_OPT_VSYNC_EN_UNSEL
    {0, 1265, 1295, 118, 26, -59, -13}, // UI_OPT_VSYNC_ES_UNSEL
    {0, 1028, 1041, 189, 27, -95, -14}, // UI_OPT_OVERSCAN_EN_SEL
    {0, 827, 1378, 229, 24, -115, -12}, // UI_OPT_OVERSCAN_ES_SEL
    {0, 1219, 1041, 189, 27, -95, -14}, // UI_OPT_OVERSCAN_EN_UNSEL
    {0, 1058, 1378, 229, 24, -115, -12}, // UI_OPT_OVERSCAN_ES_UNSEL
    {0, 1470, 1099, 216, 26, -108, -13}, // UI_OPT_BRIGHTNESS_EN_SEL
    {0, 300, 1070, 127, 27, -64, -14}, // UI_OPT_BRIGHTNESS_ES_SEL
    {0, 1688, 1099, 216, 26, -108, -13}, // UI_OPT_BRIGHTNESS_EN_UNSEL
    {0, 429, 1070, 127, 27, -64, -14}, // UI_OPT_BRIGHTNESS_ES_UNSEL
    {0, 1562, 983, 235, 27, -118, -14}, // UI_OPT_COLORBLEED_EN_SEL
    {0, 133, 1295, 128, 26, -64, -13}, // UI_OPT_COLORBLEED_ES_SEL
    {0, 1799, 983, 235, 27, -118, -14}, // UI_OPT_COLORBLEED_EN_UNSEL
    {0, 263, 1295, 128, 26, -64, -13}, // UI_OPT_COLORBLEED_ES_UNSEL
    {0, 1272, 1351, 120, 25, -60, -13}, // UI_OPT_FILTER_EN_SEL
    {0, 393, 1295, 127, 26, -64, -13}, // UI_OPT_FILTER_ES_SEL
    {0, 1394, 1351, 120, 25, -60, -13}, // UI_OPT_FILTER_EN_UNSEL
    {0, 522, 1295, 127, 26, -64, -13}, // UI_OPT_FILTER_ES_UNSEL
    {0, 458, 1267, 134, 26, -67, -13}, // UI_VAL_RES_720_EN_SEL
    {0, 594, 1267, 134, 26, -67, -13}, // UI_VAL_RES_720_ES_SEL
    {0, 730, 1267, 134, 26, -67, -13}, // UI_VAL_RES_720_EN_UNSEL
    {0, 866, 1267, 134, 26, -67, -13}, // UI_VAL_RES_720_ES_UNSEL
    {0, 1002, 1267, 134, 26, -67, -13}, // UI_VAL_RES_900_EN_SEL
    {0, 1138, 1267, 134, 26, -67, -13}, // UI_VAL_RES_900_ES_SEL
    {0, 1274, 1267, 134, 26, -67, -13}, // UI_VAL_RES_900_EN_UNSEL
    {0, 1410, 1267, 134, 26, -67, -13}, // UI_VAL_RES_900_ES_UNSEL
    {0, 1171, 1239, 151, 26, -76, -13}, // UI_VAL_RES_1080_EN_SEL
    {0, 1324, 1239, 151, 26, -76, -13}, // UI_VAL_RES_1080_ES_SEL
    {0, 1477, 1239, 151, 26, -76, -13}, // UI_VAL_RES_1080_EN_UNSEL
    {0, 1630, 1239, 151, 26, -76, -13}, // UI_VAL_RES_1080_ES_UNSEL
    {0, 281, 1323, 51, 26, -26, -13}, // UI_VAL_ON_EN_SEL
    {0, 350, 948, 31, 32, -16, -16}, // UI_VAL_ON_ES_SEL
    {0, 334, 1323, 51, 26, -26, -13}, // UI_VAL_ON_EN_UNSEL
    {0, 383, 948, 31, 32, -16, -16}, // UI_VAL_ON_ES_UNSEL
    {0, 1947, 1295, 65, 26, -33, -13}, // UI_VAL_OFF_EN_SEL
    {0, 387, 1323, 51, 26, -26, -13}, // UI_VAL_OFF_ES_SEL
    {0, 2, 1323, 65, 26, -33, -13}, // UI_VAL_OFF_EN_UNSEL
    {0, 440, 1323, 51, 26, -26, -13}, // UI_VAL_OFF_ES_UNSEL
    {0, 206, 1211, 195, 26, -98, -13}, // UI_VAL_WINDOWED_EN_SEL
    {0, 1673, 1378, 181, 23, -91, -12}, // UI_VAL_WINDOWED_ES_SEL
    {0, 403, 1211, 195, 26, -98, -13}, // UI_VAL_WINDOWED_EN_UNSEL
    {0, 1856, 1378, 181, 23, -91, -12}, // UI_VAL_WINDOWED_ES_UNSEL
    {0, 418, 1183, 205, 26, -103, -13}, // UI_VAL_FULLSCREEN_EN_SEL
    {0, 2, 1405, 160, 23, -80, -12}, // UI_VAL_FULLSCREEN_ES_SEL
    {0, 625, 1183, 205, 26, -103, -13}, // UI_VAL_FULLSCREEN_EN_UNSEL
    {0, 164, 1405, 160, 23, -80, -12}, // UI_VAL_FULLSCREEN_ES_UNSEL
    {0, 1605, 1295, 96, 26, -48, -13}, // UI_VAL_F_NONE_EN_SEL
    {0, 527, 1239, 164, 26, -82, -13}, // UI_VAL_F_NONE_ES_SEL
    {0, 1703, 1295, 96, 26, -48, -13}, // UI_VAL_F_NONE_EN_UNSEL
    {0, 693, 1239, 164, 26, -82, -13}, // UI_VAL_F_NONE_ES_UNSEL
    {0, 1516, 1351, 120, 25, -60, -13}, // UI_VAL_F_2STRIP_EN_SEL
    {0, 1289, 1378, 190, 23, -95, -12}, // UI_VAL_F_2STRIP_ES_SEL
    {0, 1638, 1351, 120, 25, -60, -13}, // UI_VAL_F_2STRIP_EN_UNSEL
    {0, 1481, 1378, 190, 23, -95, -12}, // UI_VAL_F_2STRIP_ES_UNSEL
    {0, 1048, 983, 255, 27, -128, -14}, // UI_VAL_F_BW_EN_SEL
    {0, 370, 912, 59, 34, -30, -17}, // UI_VAL_F_BW_ES_SEL
    {0, 1305, 983, 255, 27, -128, -14}, // UI_VAL_F_BW_EN_UNSEL
    {0, 431, 912, 59, 34, -30, -17}, // UI_VAL_F_BW_ES_UNSEL
    {0, 326, 1405, 110, 15, -55, -8}, // UI_OPT_LANG_HDR_EN
    {0, 438, 1405, 77, 15, -39, -8}, // UI_OPT_LANG_HDR_ES
    {0, 980, 1351, 144, 25, -72, -13}, // UI_LANG_EN_SEL
    {0, 1126, 1351, 144, 25, -72, -13}, // UI_LANG_EN_UNSEL
    {0, 1046, 912, 254, 33, -127, -17}, // UI_LANG_ES_LA_SEL
    {0, 1302, 912, 254, 33, -127, -17}, // UI_LANG_ES_LA_UNSEL
    {0, 1558, 912, 223, 33, -112, -17}, // UI_LANG_ES_EU_SEL
    {0, 1783, 912, 223, 33, -112, -17}, // UI_LANG_ES_EU_UNSEL
    {0, 344, 826, 182, 34, -91, -17}, // UI_SLIDER_0_SEL
    {0, 528, 826, 182, 34, -91, -17}, // UI_SLIDER_0_UNSEL
    {0, 712, 826, 182, 34, -91, -17}, // UI_SLIDER_1_SEL
    {0, 896, 826, 182, 34, -91, -17}, // UI_SLIDER_1_UNSEL
    {0, 1080, 826, 182, 34, -91, -17}, // UI_SLIDER_2_SEL
    {0, 1264, 826, 182, 34, -91, -17}, // UI_SLIDER_2_UNSEL
    {0, 1448, 826, 182, 34, -91, -17}, // UI_SLIDER_3_SEL
    {0, 1632, 826, 182, 34, -91, -17}, // UI_SLIDER_3_UNSEL
    {0, 1816, 826, 182, 34, -91, -17}, // UI_SLIDER_4_SEL
    {0, 2, 876, 182, 34, -91, -17}, // UI_SLIDER_4_UNSEL
    {0, 186, 876, 182, 34, -91, -17}, // UI_SLIDER_5_SEL
    {0, 370, 876, 182, 34, -91, -17}, // UI_SLIDER_5_UNSEL
    {0, 554, 876, 182, 34, -91, -17}, // UI_SLIDER_6_SEL
    {0, 738, 876, 182, 34, -91, -17}, // UI_SLIDER_6_UNSEL
    {0, 922, 876, 182, 34, -91, -17}, // UI_SLIDER_7_SEL
    {0, 1106, 876, 182, 34, -91, -17}, // UI_SLIDER_7_UNSEL
    {0, 1290, 876, 182, 34, -91, -17}, // UI_SLIDER_8_SEL
    {0, 1474, 876, 182, 34, -91, -17}, // UI_SLIDER_8_UNSEL
    {0, 1658, 876, 182, 34, -91, -17}, // UI_SLIDER_9_SEL
    {0, 1842, 876, 182, 34, -91, -17}, // UI_SLIDER_9_UNSEL
    {0, 2, 912, 182, 34, -91, -17}, // UI_SLIDER_10_SEL
    {0, 186, 912, 182, 34, -91, -17}, // UI_SLIDER_10_UNSEL
    {0, 596, 2, 530, 396, -265, -198}, // UI_CONTROLS_SHEET_EN
    {0, 1128, 2, 530, 396, -265, -198}, // UI_CONTROLS_SHEET_ES
    {0, 1812, 1267, 129, 26, -65, -13}, // UI_PAUSE_RESUME_EN_SEL
    {0, 832, 1183, 204, 26, -102, -13}, // UI_PAUSE_RESUME_ES_SEL
    {0, 2, 1295, 129, 26, -65, -13}, // UI_PAUSE_RESUME_EN_UNSEL
    {0, 1038, 1183, 204, 26, -102, -13}, // UI_PAUSE_RESUME_ES_UNSEL
    {0, 2, 1378, 104, 25, -52, -13}, // UI_PAUSE_RETRY_EN_SEL
    {0, 1120, 1323, 209, 25, -105, -13}, // UI_PAUSE_RETRY_ES_SEL
    {0, 108, 1378, 104, 25, -52, -13}, // UI_PAUSE_RETRY_EN_UNSEL
    {0, 1331, 1323, 209, 25, -105, -13}, // UI_PAUSE_RETRY_ES_UNSEL
    {0, 154, 1267, 150, 26, -75, -13}, // UI_PAUSE_OPTIONS_EN_SEL
    {0, 177, 1239, 173, 26, -87, -13}, // UI_PAUSE_OPTIONS_ES_SEL
    {0, 306, 1267, 150, 26, -75, -13}, // UI_PAUSE_OPTIONS_EN_UNSEL
    {0, 352, 1239, 173, 26, -87, -13}, // UI_PAUSE_OPTIONS_ES_UNSEL
    {0, 2, 1183, 206, 26, -103, -13}, // UI_PAUSE_EXIT_MAP_EN_SEL
    {0, 610, 1323, 253, 25, -127, -13}, // UI_PAUSE_EXIT_MAP_ES_SEL
    {0, 210, 1183, 206, 26, -103, -13}, // UI_PAUSE_EXIT_MAP_EN_UNSEL
    {0, 865, 1323, 253, 25, -127, -13}, // UI_PAUSE_EXIT_MAP_ES_UNSEL
    {0, 576, 1099, 223, 26, -112, -13}, // UI_PAUSE_EXIT_TITLE_EN_SEL
    {0, 492, 912, 275, 33, -138, -17}, // UI_PAUSE_EXIT_TITLE_ES_SEL
    {0, 801, 1099, 223, 26, -112, -13}, // UI_PAUSE_EXIT_TITLE_EN_UNSEL
    {0, 769, 912, 275, 33, -138, -17}, // UI_PAUSE_EXIT_TITLE_ES_UNSEL
    {0, 1346, 1211, 177, 26, -89, -13}, // UI_PAUSE_QUIT_EN_SEL
    {0, 2, 1099, 285, 26, -143, -13}, // UI_PAUSE_QUIT_ES_SEL
    {0, 1525, 1211, 177, 26, -89, -13}, // UI_PAUSE_QUIT_EN_UNSEL
    {0, 289, 1099, 285, 26, -143, -13}, // UI_PAUSE_QUIT_ES_UNSEL
    {0, 153, 1070, 145, 27, -73, -14}, // UI_PROMPT_CONFIRM_EN
    {0, 1410, 1041, 176, 27, -88, -14}, // UI_PROMPT_CONFIRM_ES
    {0, 937, 1070, 121, 27, -61, -14}, // UI_PROMPT_BACK_EN
    {0, 1890, 1041, 149, 27, -75, -14}, // UI_PROMPT_BACK_ES
    {0, 812, 1070, 123, 27, -62, -14}, // UI_PROMPT_DELETE_EN
    {0, 2, 1070, 149, 27, -75, -14}, // UI_PROMPT_DELETE_ES
};

static const SpriteFrame MDHR_SPRITES[100] = {
    { 18,    2,  582, 1025,  578,  -512,  -289 }, // mdhr_logo_0001
    {  0,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0002
    { 31,    2, 1160, 1025,  577,  -512,  -289 }, // mdhr_logo_0003
    {  0,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0004
    { 18,    2, 1162, 1025,  578,  -512,  -289 }, // mdhr_logo_0005
    { 32,    2,    2, 1025,  577,  -512,  -289 }, // mdhr_logo_0006
    { 19,    2,    2, 1025,  578,  -512,  -289 }, // mdhr_logo_0007
    {  0,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0008
    { 19,    2,  582, 1025,  578,  -512,  -289 }, // mdhr_logo_0009
    { 19,    2, 1162, 1025,  578,  -512,  -289 }, // mdhr_logo_0010
    {  1,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0011
    {  1,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0012
    { 20,    2,    2, 1025,  578,  -512,  -289 }, // mdhr_logo_0013
    {  1,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0014
    {  2,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0015
    { 20,    2,  582, 1025,  578,  -512,  -289 }, // mdhr_logo_0016
    {  2,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0017
    {  2,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0018
    { 20,    2, 1162, 1025,  578,  -512,  -289 }, // mdhr_logo_0019
    {  3,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0020
    { 21,    2,    2, 1025,  578,  -512,  -289 }, // mdhr_logo_0021
    {  3,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0022
    {  3,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0023
    {  4,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0024
    {  4,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0025
    { 28,    2,  582, 1026,  577,  -513,  -289 }, // mdhr_logo_0026
    { 21,    2,  582, 1025,  578,  -512,  -289 }, // mdhr_logo_0027
    { 21,    2, 1162, 1025,  578,  -512,  -289 }, // mdhr_logo_0028
    {  4,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0029
    {  5,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0030
    {  5,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0031
    {  5,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0032
    { 22,    2,    2, 1025,  578,  -512,  -289 }, // mdhr_logo_0033
    {  6,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0034
    { 28,    2, 1161, 1026,  577,  -513,  -289 }, // mdhr_logo_0035
    { 22,    2,  582, 1025,  578,  -512,  -289 }, // mdhr_logo_0036
    {  6,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0037
    { 22,    2, 1162, 1025,  578,  -512,  -289 }, // mdhr_logo_0038
    { 23,    2,    2, 1025,  578,  -512,  -289 }, // mdhr_logo_0039
    { 23,    2,  582, 1025,  578,  -512,  -289 }, // mdhr_logo_0040
    {  6,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0041
    { 29,    2,    2, 1026,  577,  -513,  -289 }, // mdhr_logo_0042
    { 23,    2, 1162, 1025,  578,  -512,  -289 }, // mdhr_logo_0043
    {  7,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0044
    {  7,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0045
    {  7,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0046
    {  8,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0047
    { 24,    2,    2, 1025,  578,  -512,  -289 }, // mdhr_logo_0048
    { 32,    2,  581, 1025,  577,  -512,  -289 }, // mdhr_logo_0049
    { 24,    2,  582, 1025,  578,  -512,  -289 }, // mdhr_logo_0050
    { 24,    2, 1162, 1025,  578,  -512,  -289 }, // mdhr_logo_0051
    { 32,    2, 1160, 1025,  577,  -512,  -289 }, // mdhr_logo_0052
    {  8,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0053
    { 25,    2,    2, 1025,  578,  -512,  -289 }, // mdhr_logo_0054
    { 25,    2,  582, 1025,  578,  -512,  -289 }, // mdhr_logo_0055
    {  8,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0056
    {  9,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0057
    {  9,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0058
    {  9,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0059
    { 10,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0060
    { 10,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0061
    { 10,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0062
    { 25,    2, 1162, 1025,  578,  -512,  -289 }, // mdhr_logo_0063
    { 29,    2,  581, 1026,  577,  -513,  -289 }, // mdhr_logo_0064
    { 11,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0065
    { 11,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0066
    { 11,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0067
    { 12,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0068
    { 12,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0069
    { 12,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0070
    { 13,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0071
    { 13,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0072
    { 13,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0073
    { 14,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0074
    { 26,    2,    2, 1025,  578,  -512,  -289 }, // mdhr_logo_0075
    { 29,    2, 1160, 1026,  577,  -513,  -289 }, // mdhr_logo_0076
    { 26,    2,  582, 1025,  578,  -512,  -289 }, // mdhr_logo_0077
    { 14,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0078
    { 14,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0079
    { 15,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0080
    { 15,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0081
    { 30,    2,    2, 1026,  577,  -513,  -289 }, // mdhr_logo_0082
    { 26,    2, 1162, 1025,  578,  -512,  -289 }, // mdhr_logo_0083
    { 27,    2,    2, 1025,  578,  -512,  -289 }, // mdhr_logo_0084
    { 15,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0085
    { 16,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0086
    { 16,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0087
    { 27,    2,  582, 1025,  578,  -512,  -289 }, // mdhr_logo_0088
    { 16,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0089
    { 30,    2,  581, 1026,  577,  -513,  -289 }, // mdhr_logo_0090
    { 27,    2, 1162, 1025,  578,  -512,  -289 }, // mdhr_logo_0091
    { 17,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_0092
    { 30,    2, 1160, 1026,  577,  -513,  -289 }, // mdhr_logo_0093
    { 17,    2,  582, 1026,  578,  -513,  -289 }, // mdhr_logo_0094
    { 31,    2,    2, 1026,  577,  -513,  -289 }, // mdhr_logo_0095
    { 31,    2,  581, 1026,  577,  -513,  -289 }, // mdhr_logo_0096
    { 28,    2,    2, 1025,  578,  -512,  -289 }, // mdhr_logo_0097
    { 17,    2, 1162, 1026,  578,  -513,  -289 }, // mdhr_logo_0098
    { 33,    2,    2, 1025,  577,  -512,  -289 }, // mdhr_logo_0099
    { 18,    2,    2, 1026,  578,  -513,  -289 }, // mdhr_logo_00100
};

static const uint16_t MDHR_LOGO_SEQ[100] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
    48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63,
    64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
    80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95,
    96, 97, 98, 99,
};

static const SpriteFrame TITLE_SPRITES[37] = {
    { 11,    2, 1224, 1025,  578,  -512,  -289 }, // mdhr_logo_0001
    {  0,    2,    2, 1281,  720,  -640,  -360 }, // title_screen_background
    { 11,    2, 1804, 1323,  175,  -645,   210 }, // title_chips_left_0001
    {  3,    2,    2, 1091,  615,  -518,  -254 }, // cuphead_title_screen_0001_0
    {  3,    2,  619, 1091,  615,  -518,  -254 }, // cuphead_title_screen_0002_0
    {  3,    2, 1236, 1091,  615,  -518,  -254 }, // cuphead_title_screen_0003
    {  5,    2,  619, 1090,  615,  -517,  -254 }, // cuphead_title_screen_0004
    {  6,    2,    2, 1091,  614,  -518,  -254 }, // cuphead_title_screen_0005
    {  8,    2, 1232, 1089,  613,  -516,  -252 }, // cuphead_title_screen_0006_0
    {  9,    2,    2, 1089,  613,  -516,  -252 }, // cuphead_title_screen_0007
    {  6,    2,  618, 1091,  613,  -518,  -252 }, // cuphead_title_screen_0008
    { 11,    2,    2, 1091,  609,  -518,  -248 }, // cuphead_title_screen_0009
    {  2,    2, 1240, 1089,  616,  -516,  -255 }, // cuphead_title_screen_0010
    {  4,    2,    2, 1091,  615,  -518,  -254 }, // cuphead_title_screen_0011
    { 10,    2, 1229, 1091,  610,  -518,  -250 }, // cuphead_title_screen_0012_0
    {  1,    2,    2, 1091,  619,  -518,  -258 }, // cuphead_title_screen_0013
    {  0,    2, 1348, 1091,  621,  -518,  -260 }, // cuphead_title_screen_0014
    {  1,    2, 1244, 1091,  618,  -518,  -257 }, // cuphead_title_screen_0015
    {  7,    2, 1232, 1090,  613,  -517,  -252 }, // cuphead_title_screen_0016
    { 10,    2,    2, 1090,  612,  -517,  -252 }, // cuphead_title_screen_0017
    {  4,    2,  619, 1091,  615,  -518,  -254 }, // cuphead_title_screen_0018
    {  6,    2, 1233, 1091,  613,  -518,  -252 }, // cuphead_title_screen_0019
    {  4,    2, 1236, 1091,  615,  -518,  -254 }, // cuphead_title_screen_0020
    {  5,    2,    2, 1091,  615,  -518,  -254 }, // cuphead_title_screen_0021
    {  9,    2,  617, 1089,  613,  -516,  -252 }, // cuphead_title_screen_0022
    {  7,    2,    2, 1091,  613,  -518,  -252 }, // cuphead_title_screen_0023
    {  8,    2,    2, 1090,  613,  -517,  -252 }, // cuphead_title_screen_0024
    {  2,    2,    2, 1091,  618,  -518,  -257 }, // cuphead_title_screen_0025
    {  0,    2,  724, 1090,  622,  -517,  -262 }, // cuphead_title_screen_0026
    {  1,    2,  623, 1089,  619,  -516,  -258 }, // cuphead_title_screen_0027
    { 10,    2,  616, 1091,  611,  -518,  -250 }, // cuphead_title_screen_0028
    {  5,    2, 1236, 1089,  615,  -516,  -254 }, // cuphead_title_screen_0029
    {  2,    2,  622, 1091,  616,  -518,  -255 }, // cuphead_title_screen_0030
    { 11,    2,  613, 1091,  609,  -518,  -248 }, // cuphead_title_screen_0031
    {  7,    2,  617, 1091,  613,  -518,  -252 }, // cuphead_title_screen_0032
    {  8,    2,  617, 1090,  613,  -517,  -252 }, // cuphead_title_screen_0033
    {  9,    2, 1232, 1089,  613,  -516,  -252 }, // cuphead_title_screen_0034
};

static const uint16_t TITLE_IDLE_SEQ[34] = {
    3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18,
    19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
    35, 36,
};

static const SpriteFrame SLOT_SPRITES[89] = {
    {  0, 1346, 1776,   33,   38,   218,    13 }, // dlc_save_slot_complete_a
    {  0,    2,  845,  453,  268,  -226,  -134 }, // slot_warning_bg
    {  0, 1683, 1416,  113,  113,   -57,   -37 }, // player_select_cuphead_idle_lines_0001
    {  0, 1398, 1273,  540,  134,  -273,   -67 }, // slot_selection_box_a
    {  0, 1419,    2,  587,  584,  -297,  -294 }, // slot_selection_bg
    {  0,  715,  845,  439,  214,  -217,  -117 }, // slot_warning_chaos
    {  0, 1496, 1776,  524,   22,  -262,   -11 }, // slot_selection_bg_bottom_MM
    {  0, 1233, 1416,  113,  114,   -58,   -37 }, // player_select_cuphead_idle_0001
    {  0,  304, 1416,  128,  128,   -64,   -64 }, // img_sprite_white
    {  0,    2, 1416,  300,  134,  -273,   -66 }, // player_select_chaos_CH_
    {  0, 1416, 1776,   32,   34,   -15,   -17 }, // world_map_equip_console_glyph
    {  0,    2, 1273,  547,  141,  -274,   -64 }, // slot_selection_box_b_chaos
    {  0, 1822, 1667,  104,  103,   -52,   -52 }, // player_avatar_mugman
    {  0,  564, 1416,  555,  120,  -282,   -49 }, // slot_selection_box_a_chaos_mm
    {  0,    2, 1552,  106,  113,   -39,   -35 }, // player_select_mugman_idle_0001
    {  0, 1450, 1776,   44,   28,   -22,   -14 }, // world_map_equip_pc_glyph(long)
    {  0, 1155, 1115,  548,  141,  -275,   -64 }, // slot_selection_box_b_chaos_MM
    {  0, 1153, 1776,   35,   40,   216,    13 }, // dlc_save_slot_win_a
    {  0, 1096, 1273,  300,  135,  -273,   -66 }, // player_select_chaos_MM_
    {  0, 1113, 1776,   38,   40,   216,    13 }, // slot_selection_box_a_complete
    {  0,  457,  845,  256,  256,  -128,  -128 }, // sprite_circle_white_256
    {  0, 1381, 1776,   33,   38,   218,    13 }, // dlc_save_slot_complete_b
    {  0, 1226, 1776,   38,   38,   216,    14 }, // slot_selection_box_b_expert
    {  0,  551, 1273,  543,  139,  -274,   -69 }, // slot_selection_box_b_MM
    {  0,  431, 1552,  105,  111,   -38,   -35 }, // player_select_mugman_idle_lines_0001
    {  0,    2, 1115,  566,  156,  -298,   -78 }, // slot_selection_box_b
    {  0, 1190, 1776,   34,   39,   217,    13 }, // dlc_save_slot_win_b
    {  0,  434, 1416,  128,  127,   -64,   -63 }, // sprite_circled_square_white_128
    {  0,    2, 1879,  524,   22,  -262,   -11 }, // slot_selection_bg_bottom_CH
    {  0,    2,    2, 1415,  841,  -707,  -421 }, // cuphead_secondary_title_screen
    {  0, 1266, 1776,   38,   38,   216,    14 }, // slot_selection_box_a_expert
    {  0, 1306, 1776,   38,   38,   216,    14 }, // slot_selection_box_b_complete
    {  0, 1255, 1667,  104,  104,   -52,   -52 }, // player_avatar_cuphead
    {  0,  112, 1667,  107,  107,   -54,   -24 }, // player_select_cuphead_excited_0001
    {  0, 1428, 1552,  111,  108,   -56,   -21 }, // player_select_cuphead_excited_0002
    {  0, 1541, 1552,  109,  108,   -54,   -25 }, // player_select_cuphead_excited_0003
    {  0, 1664,  845,  132,  158,   -76,   -78 }, // player_select_cuphead_excited_0004
    {  0, 1156,  845,  115,  170,   -58,   -93 }, // player_select_cuphead_excited_0005
    {  0, 1385,  845,  138,  166,   -64,   -93 }, // player_select_cuphead_excited_0006
    {  0, 1525,  845,  137,  166,   -61,   -93 }, // player_select_cuphead_excited_0007
    {  0, 1273,  845,  110,  167,   -54,   -93 }, // player_select_cuphead_excited_0008
    {  0, 1885, 1552,  110,  107,   -55,   -32 }, // player_select_cuphead_wink_0001
    {  0, 1596, 1667,  112,  103,   -59,   -29 }, // player_select_cuphead_wink_0002
    {  0, 1142, 1667,  111,  104,   -58,   -31 }, // player_select_cuphead_wink_0003
    {  0, 1361, 1667,  116,  103,   -60,   -29 }, // player_select_cuphead_wink_0004
    {  0, 1769, 1552,  114,  107,   -57,   -32 }, // player_select_cuphead_wink_0005
    {  0, 1652, 1552,  115,  107,   -58,   -26 }, // player_select_cuphead_wink_0006
    {  0,  658, 1552,  112,  110,   -55,   -26 }, // player_select_cuphead_wink_0007
    {  0, 1565, 1416,  116,  113,   -55,   -26 }, // player_select_cuphead_wink_0008
    {  0,  538, 1552,  118,  110,   -66,   -35 }, // player_select_cuphead_ok_0001
    {  0, 1200, 1552,  119,  109,   -66,   -35 }, // player_select_cuphead_ok_0002
    {  0,    2, 1776,  122,  101,   -69,   -34 }, // player_select_cuphead_ok_0003
    {  0,  982, 1776,  129,   86,   -74,   -29 }, // player_select_cuphead_ok_0004
    {  0,  853, 1776,  127,   90,   -70,   -31 }, // player_select_cuphead_ok_0005
    {  0,  721, 1776,  130,   92,   -73,   -31 }, // player_select_cuphead_ok_0006
    {  0,  593, 1776,  126,   94,   -69,   -32 }, // player_select_cuphead_ok_0007
    {  0,  463, 1776,  128,   95,   -73,   -32 }, // player_select_cuphead_ok_0008
    {  0, 1348, 1416,  109,  114,   -56,   -37 }, // player_select_cuphead_idle_0002
    {  0, 1121, 1416,  110,  115,   -57,   -37 }, // player_select_cuphead_idle_0003
    {  0, 1798, 1416,  111,  113,   -56,   -37 }, // player_select_cuphead_idle_lines_0002
    {  0, 1911, 1416,  111,  113,   -56,   -37 }, // player_select_cuphead_idle_lines_0003
    {  0, 1459, 1416,  104,  114,   -39,   -26 }, // player_select_mugman_excited_0001
    {  0, 1321, 1552,  105,  109,   -38,   -19 }, // player_select_mugman_excited_0002
    {  0,  772, 1552,  106,  110,   -41,   -21 }, // player_select_mugman_excited_0003
    {  0, 1047, 1115,  106,  147,   -41,   -62 }, // player_select_mugman_excited_0004
    {  0,  833, 1115,  106,  153,   -39,   -71 }, // player_select_mugman_excited_0005
    {  0,  570, 1115,  130,  156,   -58,   -75 }, // player_select_mugman_excited_0006
    {  0,  702, 1115,  129,  155,   -55,   -74 }, // player_select_mugman_excited_0007
    {  0,  941, 1115,  104,  153,   -39,   -73 }, // player_select_mugman_excited_0008
    {  0,  221, 1667,  107,  107,   -39,   -32 }, // player_select_mugman_wink_0001
    {  0, 1710, 1667,  110,  103,   -41,   -28 }, // player_select_mugman_wink_0002
    {  0,  243, 1776,  108,  100,   -39,   -26 }, // player_select_mugman_wink_0003
    {  0,  353, 1776,  108,   97,   -39,   -24 }, // player_select_mugman_wink_0004
    {  0,    2, 1667,  108,  107,   -39,   -31 }, // player_select_mugman_wink_0005
    {  0,  799, 1667,  113,  105,   -44,   -21 }, // player_select_mugman_wink_0006
    {  0,  683, 1667,  114,  105,   -47,   -21 }, // player_select_mugman_wink_0007
    {  0,  448, 1667,  116,  105,   -47,   -19 }, // player_select_mugman_wink_0008
    {  0,  110, 1552,  107,  112,   -42,   -35 }, // player_select_mugman_ok_0001
    {  0,  880, 1552,  106,  110,   -41,   -34 }, // player_select_mugman_ok_0002
    {  0,  914, 1667,  108,  105,   -44,   -31 }, // player_select_mugman_ok_0003
    {  0,  126, 1776,  115,  101,   -48,   -29 }, // player_select_mugman_ok_0004
    {  0, 1479, 1667,  115,  103,   -48,   -31 }, // player_select_mugman_ok_0005
    {  0, 1024, 1667,  116,  104,   -48,   -31 }, // player_select_mugman_ok_0006
    {  0,  566, 1667,  115,  105,   -47,   -32 }, // player_select_mugman_ok_0007
    {  0,  330, 1667,  116,  106,   -47,   -34 }, // player_select_mugman_ok_0008
    {  0,  219, 1552,  104,  112,   -39,   -34 }, // player_select_mugman_idle_0002
    {  0,  325, 1552,  104,  112,   -39,   -34 }, // player_select_mugman_idle_0003
    {  0,  988, 1552,  105,  110,   -38,   -34 }, // player_select_mugman_idle_lines_0002
    {  0, 1095, 1552,  103,  110,   -38,   -34 }, // player_select_mugman_idle_lines_0003
};

static const uint16_t SLOT_CH_IDLE_SEQ[6] = {
    7, 7, 57, 57, 58, 58,
};

static const uint16_t SLOT_CH_LINES_SEQ[6] = {
    2, 2, 59, 59, 60, 60,
};

static const uint16_t SLOT_MM_IDLE_SEQ[6] = {
    14, 14, 85, 85, 86, 86,
};

static const uint16_t SLOT_MM_LINES_SEQ[6] = {
    24, 24, 87, 87, 88, 88,
};

static const uint16_t SLOT_CH_DEFAULT_SEQ[19] = {
    7, 41, 42, 43, 44, 45, 46, 47, 48, 48, 48, 48, 47, 46, 45, 44,
    43, 42, 41,
};

static const uint16_t SLOT_CH_DEVIL_SEQ[24] = {
    7, 49, 50, 51, 52, 53, 54, 55, 56, 55, 54, 53, 52, 53, 54, 55,
    56, 55, 54, 53, 52, 51, 50, 49,
};

static const uint16_t SLOT_CH_100_SEQ[21] = {
    7, 33, 34, 34, 34, 34, 35, 36, 37, 38, 39, 40, 39, 38, 39, 40,
    39, 38, 39, 40, 39,
};

static const uint16_t SLOT_MM_DEFAULT_SEQ[19] = {
    14, 69, 70, 71, 72, 73, 74, 75, 76, 76, 76, 76, 75, 74, 73, 72,
    71, 70, 69,
};

static const uint16_t SLOT_MM_DEVIL_SEQ[24] = {
    14, 77, 78, 79, 80, 81, 82, 83, 84, 83, 82, 81, 80, 81, 82, 83,
    84, 83, 82, 81, 80, 79, 78, 77,
};

static const uint16_t SLOT_MM_100_SEQ[21] = {
    14, 61, 62, 62, 62, 62, 63, 64, 65, 66, 67, 68, 67, 66, 67, 68,
    67, 66, 67, 68, 67,
};

