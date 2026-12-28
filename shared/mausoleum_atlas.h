#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_isle1_extras.py a partir de Cuphead oficial (Isla 1).

#ifdef __PSP__
#include "isle1_rooms_native_sheets.h"
const int MAUS_ATLAS_PAGES = MAUSOLEUM_NAT_PAGES;
#else
const int MAUS_ATLAS_PAGES = 8;
#endif
const int MAUS_FRAME_COUNT = 344;

enum MausSpriteId {
    MAUS_CHALICE_APPEAR_0001 = 0,
    MAUS_CHALICE_APPEAR_0002 = 1,
    MAUS_CHALICE_APPEAR_0003 = 2,
    MAUS_CHALICE_APPEAR_0004 = 3,
    MAUS_CHALICE_APPEAR_0005 = 4,
    MAUS_CHALICE_APPEAR_0006 = 5,
    MAUS_CHALICE_APPEAR_0007 = 6,
    MAUS_CHALICE_APPEAR_0008 = 7,
    MAUS_CHALICE_APPEAR_0009 = 8,
    MAUS_CHALICE_APPEAR_0010 = 9,
    MAUS_CHALICE_HELP_0001 = 10,
    MAUS_CHALICE_HELP_0002 = 11,
    MAUS_CHALICE_HELP_0003 = 12,
    MAUS_CHALICE_HELP_0004 = 13,
    MAUS_CHALICE_HELP_0005 = 14,
    MAUS_CHALICE_HELP_0006 = 15,
    MAUS_CHALICE_SPARK_0001 = 16,
    MAUS_CHALICE_SPARK_0002 = 17,
    MAUS_CHALICE_SPARK_0003 = 18,
    MAUS_CHALICE_SPARK_0004 = 19,
    MAUS_CHALICE_SPARK_0005 = 20,
    MAUS_CHALICE_SPARK_0006 = 21,
    MAUS_CHALICE_SPARK_0007 = 22,
    MAUS_CHALICE_SPARK_0008 = 23,
    MAUS_CHALICE_SPARK_0009 = 24,
    MAUS_CHALICE_SPARK_0010 = 25,
    MAUS_CHALICE_SPARK_0011 = 26,
    MAUS_CHALICE_SPARK_0012 = 27,
    MAUS_CHALICE_SPARK_0013 = 28,
    MAUS_CHALICE_SPARK_0014 = 29,
    MAUS_CHALICE_URN_SPARKLES_0001 = 30,
    MAUS_CHALICE_URN_SPARKLES_0002 = 31,
    MAUS_CHALICE_URN_SPARKLES_0003 = 32,
    MAUS_CHALICE_URN_SPARKLES_0004 = 33,
    MAUS_CHALICE_URN_SPARKLES_0005 = 34,
    MAUS_CHALICE_URN_SPARKLES_0006 = 35,
    MAUS_CHALICE_URN_SPARKLES_0007 = 36,
    MAUS_CHALICE_URN_SPARKLES_0008 = 37,
    MAUS_CHALICE_URN_SPARKLES_0009 = 38,
    MAUS_CHALICE_URN_SPARKLES_0010 = 39,
    MAUS_CHALICE_URN_SPARKLES_0011 = 40,
    MAUS_CHALICE_URN_SPARKLES_0012 = 41,
    MAUS_CHALICE_URN_SPARKLES_0013 = 42,
    MAUS_CHALICE_URN_SPARKLES_0014 = 43,
    MAUS_CHALICE_URN_SPARKLES_0015 = 44,
    MAUS_CHALICE_URN_SPARKLES_0016 = 45,
    MAUS_CHALICE_URN_SPARKLES_0017 = 46,
    MAUS_LEGENDARY_GHOST_IDLE_0001 = 47,
    MAUS_LEGENDARY_GHOST_IDLE_0002 = 48,
    MAUS_LEGENDARY_GHOST_IDLE_0003 = 49,
    MAUS_LEGENDARY_GHOST_IDLE_0004 = 50,
    MAUS_LEGENDARY_GHOST_IDLE_0005 = 51,
    MAUS_LEGENDARY_GHOST_IDLE_0006 = 52,
    MAUS_LEGENDARY_GHOST_IDLE_0007 = 53,
    MAUS_LEGENDARY_GHOST_IDLE_0008 = 54,
    MAUS_LEGENDARY_GHOST_IDLE_0009 = 55,
    MAUS_LEGENDARY_GHOST_IDLE_0010 = 56,
    MAUS_LEGENDARY_GHOST_IDLE_0011 = 57,
    MAUS_LEGENDARY_GHOST_IDLE_0012 = 58,
    MAUS_LEGENDARY_GHOST_IDLE_0013 = 59,
    MAUS_LEGENDARY_GHOST_IDLE_0014 = 60,
    MAUS_LEGENDARY_GHOST_IDLE_0015 = 61,
    MAUS_LEGENDARY_GHOST_IDLE_0016 = 62,
    MAUS_LEGENDARY_GHOST_IDLE_0017 = 63,
    MAUS_LEGENDARY_GHOST_IDLE_0018 = 64,
    MAUS_LEGENDARY_GHOST_IDLE_0019 = 65,
    MAUS_LEGENDARY_GHOST_IDLE_0020 = 66,
    MAUS_LEGENDARY_GHOST_IDLE_0021 = 67,
    MAUS_LEGENDARY_GHOST_IDLE_0022 = 68,
    MAUS_LEGENDARY_GHOST_IDLE_0023 = 69,
    MAUS_LEGENDARY_GHOST_IDLE_0024 = 70,
    MAUS_LEGENDARY_GHOST_MAGIC_0002 = 71,
    MAUS_LEGENDARY_GHOST_MAGIC_0003 = 72,
    MAUS_LEGENDARY_GHOST_MAGIC_0004 = 73,
    MAUS_LEGENDARY_GHOST_MAGIC_0005 = 74,
    MAUS_LEGENDARY_GHOST_MAGIC_0006 = 75,
    MAUS_LEGENDARY_GHOST_MAGIC_0007 = 76,
    MAUS_LEGENDARY_GHOST_MAGIC_0008 = 77,
    MAUS_LEGENDARY_GHOST_MAGIC_0009 = 78,
    MAUS_LEGENDARY_GHOST_MAGIC_0010 = 79,
    MAUS_LEGENDARY_GHOST_MAGIC_0012 = 80,
    MAUS_LEGENDARY_GHOST_MAGIC_0013 = 81,
    MAUS_LEGENDARY_GHOST_MAGIC_0014 = 82,
    MAUS_LEGENDARY_GHOST_MAGIC_0016 = 83,
    MAUS_LEGENDARY_GHOST_MAGIC_0017 = 84,
    MAUS_LEGENDARY_GHOST_MAGIC_0018 = 85,
    MAUS_LEGENDARY_GHOST_MAGIC_0019 = 86,
    MAUS_LEGENDARY_GHOST_MAGIC_0020 = 87,
    MAUS_LEGENDARY_GHOST_MAGIC_0021 = 88,
    MAUS_LEGENDARY_GHOST_MAGIC_0022 = 89,
    MAUS_LEGENDARY_GHOST_MAGIC_0023 = 90,
    MAUS_LEGENDARY_GHOST_MAGIC_0024 = 91,
    MAUS_LEGENDARY_GHOST_MAGIC_0025 = 92,
    MAUS_LEGENDARY_GHOST_MAGIC_0026 = 93,
    MAUS_LEGENDARY_GHOST_MAGIC_0027 = 94,
    MAUS_LEGENDARY_GHOST_MAGIC_0028 = 95,
    MAUS_LEGENDARY_GHOST_MAGIC_0029 = 96,
    MAUS_LEGENDARY_GHOST_MAGIC_0030 = 97,
    MAUS_LEGENDARY_GHOST_MAGIC_0031 = 98,
    MAUS_LEGENDARY_GHOST_MAGIC_0032 = 99,
    MAUS_LEGENDARY_GHOST_MAGIC_0033 = 100,
    MAUS_LEGENDARY_GHOST_MAGIC_0034 = 101,
    MAUS_LEGENDARY_GHOST_MAGIC_0035 = 102,
    MAUS_LEGENDARY_GHOST_MAGIC_0036 = 103,
    MAUS_LEGENDARY_GHOST_MAGIC_0037 = 104,
    MAUS_LEGENDARY_GHOST_MAGIC_0038 = 105,
    MAUS_LEGENDARY_GHOST_MAGIC_0039 = 106,
    MAUS_LEGENDARY_GHOST_MAGIC_0040 = 107,
    MAUS_LEGENDARY_GHOST_MAGIC_0041 = 108,
    MAUS_LEGENDARY_GHOST_MAGIC_0042 = 109,
    MAUS_LEGENDARY_GHOST_MAGIC_0043 = 110,
    MAUS_LEGENDARY_GHOST_MAGIC_0044 = 111,
    MAUS_LEGENDARY_GHOST_MAGIC_0045 = 112,
    MAUS_LEGENDARY_GHOST_MAGIC_0046 = 113,
    MAUS_LEGENDARY_GHOST_MAGIC_0047 = 114,
    MAUS_LEGENDARY_GHOST_MAGIC_0048 = 115,
    MAUS_LEGENDARY_GHOST_MAGIC_0049 = 116,
    MAUS_LEGENDARY_GHOST_MAGIC_0050 = 117,
    MAUS_LEGENDARY_GHOST_MAGIC_0051 = 118,
    MAUS_LEGENDARY_GHOST_MAGIC_0052 = 119,
    MAUS_LEGENDARY_GHOST_MAGIC_0053 = 120,
    MAUS_LEGENDARY_GHOST_MAGIC_0054 = 121,
    MAUS_LEGENDARY_GHOST_MAGIC_0055 = 122,
    MAUS_LEGENDARY_GHOST_TALK_0001 = 123,
    MAUS_LEGENDARY_GHOST_TALK_0002 = 124,
    MAUS_LEGENDARY_GHOST_TALK_0003 = 125,
    MAUS_LEGENDARY_GHOST_TALK_0004 = 126,
    MAUS_LEGENDARY_GHOST_TALK_0005 = 127,
    MAUS_LEGENDARY_GHOST_TALK_0006 = 128,
    MAUS_LEGENDARY_GHOST_TALK_0007 = 129,
    MAUS_LEGENDARY_GHOST_TALK_0008 = 130,
    MAUS_LEGENDARY_GHOST_TALK_0009 = 131,
    MAUS_LEGENDARY_GHOST_TALK_0010 = 132,
    MAUS_LEGENDARY_GHOST_TALK_0011 = 133,
    MAUS_LEGENDARY_GHOST_TALK_0012 = 134,
    MAUS_LEGENDARY_GHOST_TALK_0013 = 135,
    MAUS_LEGENDARY_GHOST_TALK_0014 = 136,
    MAUS_LEGENDARY_GHOST_TALK_0015 = 137,
    MAUS_LEGENDARY_GHOST_TALK_0016 = 138,
    MAUS_LEGENDARY_GHOST_TALK_0017 = 139,
    MAUS_LEGENDARY_GHOST_TALK_0018 = 140,
    MAUS_LEGENDARY_GHOST_TALK_0019 = 141,
    MAUS_LEGENDARY_GHOST_TALK_0020 = 142,
    MAUS_LEGENDARY_GHOST_TALK_0021 = 143,
    MAUS_LEGENDARY_GHOST_TALK_0022 = 144,
    MAUS_LEGENDARY_GHOST_TALK_0023 = 145,
    MAUS_LEGENDARY_GHOST_TALK_0024 = 146,
    MAUS_LEGENDARY_GHOST_TALK_0025 = 147,
    MAUS_LEGENDARY_GHOST_TALK_0026 = 148,
    MAUS_LEGENDARY_GHOST_TALK_0027 = 149,
    MAUS_LEGENDARY_GHOST_TALK_0028 = 150,
    MAUS_LEGENDARY_GHOST_TALK_0029 = 151,
    MAUS_LEGENDARY_GHOST_TALK_0030 = 152,
    MAUS_LEGENDARY_GHOST_TALK_0031 = 153,
    MAUS_LEGENDARY_GHOST_TALK_0032 = 154,
    MAUS_LEGENDARY_GHOST_TALK_0033 = 155,
    MAUS_LEGENDARY_GHOST_TALK_0034 = 156,
    MAUS_LEGENDARY_GHOST_TALK_0035 = 157,
    MAUS_LEGENDARY_GHOST_TALK_0036 = 158,
    MAUS_LEGENDARY_GHOST_TALK_0037 = 159,
    MAUS_LEGENDARY_GHOST_TALK_0038 = 160,
    MAUS_LEGENDARY_GHOST_TALK_0039 = 161,
    MAUS_LEGENDARY_GHOST_TALK_0040 = 162,
    MAUS_MAUSOLEUM_BG_W1 = 163,
    MAUS_MAUSOLEUM_FG_W1 = 164,
    MAUS_MAUSOLEUM_GHOST_A_0001 = 165,
    MAUS_MAUSOLEUM_GHOST_A_0002 = 166,
    MAUS_MAUSOLEUM_GHOST_A_0003 = 167,
    MAUS_MAUSOLEUM_GHOST_A_0004 = 168,
    MAUS_MAUSOLEUM_GHOST_A_0005 = 169,
    MAUS_MAUSOLEUM_GHOST_A_0006 = 170,
    MAUS_MAUSOLEUM_GHOST_A_0007 = 171,
    MAUS_MAUSOLEUM_GHOST_A_0008 = 172,
    MAUS_MAUSOLEUM_GHOST_A_0009 = 173,
    MAUS_MAUSOLEUM_GHOST_A_0010 = 174,
    MAUS_MAUSOLEUM_GHOST_A_0011 = 175,
    MAUS_MAUSOLEUM_GHOST_A_0012 = 176,
    MAUS_MAUSOLEUM_GHOST_A_0013 = 177,
    MAUS_MAUSOLEUM_GHOST_A_0014 = 178,
    MAUS_MAUSOLEUM_GHOST_A_0015 = 179,
    MAUS_MAUSOLEUM_GHOST_A_0016 = 180,
    MAUS_MAUSOLEUM_GHOST_A_0017 = 181,
    MAUS_MAUSOLEUM_GHOST_A_0018 = 182,
    MAUS_MAUSOLEUM_GHOST_A_0019 = 183,
    MAUS_MAUSOLEUM_GHOST_A_0020 = 184,
    MAUS_MAUSOLEUM_GHOST_A_0021 = 185,
    MAUS_MAUSOLEUM_GHOST_A_0022 = 186,
    MAUS_MAUSOLEUM_GHOST_A_0023 = 187,
    MAUS_MAUSOLEUM_GHOST_A_0024 = 188,
    MAUS_MAUSOLEUM_GHOST_A_0025 = 189,
    MAUS_MAUSOLEUM_GHOST_B_0001 = 190,
    MAUS_MAUSOLEUM_GHOST_B_0002 = 191,
    MAUS_MAUSOLEUM_GHOST_B_0003 = 192,
    MAUS_MAUSOLEUM_GHOST_B_0004 = 193,
    MAUS_MAUSOLEUM_GHOST_B_0005 = 194,
    MAUS_MAUSOLEUM_GHOST_B_0006 = 195,
    MAUS_MAUSOLEUM_GHOST_B_0007 = 196,
    MAUS_MAUSOLEUM_GHOST_B_0008 = 197,
    MAUS_MAUSOLEUM_GHOST_B_0009 = 198,
    MAUS_MAUSOLEUM_GHOST_B_0010 = 199,
    MAUS_MAUSOLEUM_GHOST_B_0011 = 200,
    MAUS_MAUSOLEUM_GHOST_B_0012 = 201,
    MAUS_MAUSOLEUM_GHOST_B_0013 = 202,
    MAUS_MAUSOLEUM_GHOST_B_0014 = 203,
    MAUS_MAUSOLEUM_GHOST_B_0015 = 204,
    MAUS_MAUSOLEUM_GHOST_B_0016 = 205,
    MAUS_MAUSOLEUM_GHOST_B_0017 = 206,
    MAUS_MAUSOLEUM_GHOST_B_0018 = 207,
    MAUS_MAUSOLEUM_GHOST_B_0019 = 208,
    MAUS_MAUSOLEUM_GHOST_B_0020 = 209,
    MAUS_MAUSOLEUM_GHOST_B_0021 = 210,
    MAUS_MAUSOLEUM_GHOST_B_0022 = 211,
    MAUS_MAUSOLEUM_GHOST_B_0023 = 212,
    MAUS_MAUSOLEUM_GHOST_B_0024 = 213,
    MAUS_MAUSOLEUM_GHOST_C_0001 = 214,
    MAUS_MAUSOLEUM_GHOST_C_0002 = 215,
    MAUS_MAUSOLEUM_GHOST_C_0003 = 216,
    MAUS_MAUSOLEUM_GHOST_C_0004 = 217,
    MAUS_MAUSOLEUM_GHOST_C_0005 = 218,
    MAUS_MAUSOLEUM_GHOST_C_0006 = 219,
    MAUS_MAUSOLEUM_GHOST_C_0007 = 220,
    MAUS_MAUSOLEUM_GHOST_C_0008 = 221,
    MAUS_MAUSOLEUM_GHOST_C_0009 = 222,
    MAUS_MAUSOLEUM_GHOST_C_0010 = 223,
    MAUS_MAUSOLEUM_GHOST_C_0011 = 224,
    MAUS_MAUSOLEUM_GHOST_C_0012 = 225,
    MAUS_MAUSOLEUM_GHOST_C_0013 = 226,
    MAUS_MAUSOLEUM_GHOST_C_0014 = 227,
    MAUS_MAUSOLEUM_GHOST_C_0015 = 228,
    MAUS_MAUSOLEUM_GHOST_C_0016 = 229,
    MAUS_MAUSOLEUM_GHOST_C_0017 = 230,
    MAUS_MAUSOLEUM_GHOST_C_0018 = 231,
    MAUS_MAUSOLEUM_GHOST_C_0019 = 232,
    MAUS_MAUSOLEUM_GHOST_C_0020 = 233,
    MAUS_MAUSOLEUM_GHOST_D_0001 = 234,
    MAUS_MAUSOLEUM_GHOST_D_0002 = 235,
    MAUS_MAUSOLEUM_GHOST_D_0003 = 236,
    MAUS_MAUSOLEUM_GHOST_D_0004 = 237,
    MAUS_MAUSOLEUM_GHOST_D_0005 = 238,
    MAUS_MAUSOLEUM_GHOST_D_0006 = 239,
    MAUS_MAUSOLEUM_GHOST_D_0007 = 240,
    MAUS_MAUSOLEUM_GHOST_D_0008 = 241,
    MAUS_MAUSOLEUM_GHOST_D_0009 = 242,
    MAUS_MAUSOLEUM_GHOST_D_0010 = 243,
    MAUS_MAUSOLEUM_GHOST_D_0011 = 244,
    MAUS_MAUSOLEUM_GHOST_D_0012 = 245,
    MAUS_MAUSOLEUM_GHOST_D_0013 = 246,
    MAUS_MAUSOLEUM_GHOST_D_0014 = 247,
    MAUS_MAUSOLEUM_GHOST_D_0015 = 248,
    MAUS_MAUSOLEUM_GHOST_D_0016 = 249,
    MAUS_MAUSOLEUM_GHOST_D_0017 = 250,
    MAUS_MAUSOLEUM_GHOST_D_0018 = 251,
    MAUS_MAUSOLEUM_GHOST_D_0019 = 252,
    MAUS_MAUSOLEUM_GHOST_D_0020 = 253,
    MAUS_MAUSOLEUM_GHOST_D_0021 = 254,
    MAUS_MAUSOLEUM_GHOST_D_0022 = 255,
    MAUS_MAUSOLEUM_GHOST_D_0023 = 256,
    MAUS_MAUSOLEUM_GHOST_D_0024 = 257,
    MAUS_MAUSOLEUM_GHOST_E_0001 = 258,
    MAUS_MAUSOLEUM_GHOST_E_0002 = 259,
    MAUS_MAUSOLEUM_GHOST_E_0003 = 260,
    MAUS_MAUSOLEUM_GHOST_E_0004 = 261,
    MAUS_MAUSOLEUM_GHOST_E_0005 = 262,
    MAUS_MAUSOLEUM_GHOST_E_0006 = 263,
    MAUS_MAUSOLEUM_GHOST_E_0007 = 264,
    MAUS_MAUSOLEUM_GHOST_E_0008 = 265,
    MAUS_MAUSOLEUM_GHOST_E_0009 = 266,
    MAUS_MAUSOLEUM_GHOST_E_0010 = 267,
    MAUS_MAUSOLEUM_GHOST_E_0011 = 268,
    MAUS_MAUSOLEUM_GHOST_E_0012 = 269,
    MAUS_MAUSOLEUM_GHOST_E_0013 = 270,
    MAUS_MAUSOLEUM_GHOST_E_0014 = 271,
    MAUS_MAUSOLEUM_GHOST_E_0015 = 272,
    MAUS_MAUSOLEUM_GHOST_E_0016 = 273,
    MAUS_MAUSOLEUM_GHOST_E_0017 = 274,
    MAUS_MAUSOLEUM_GHOST_E_0018 = 275,
    MAUS_MAUSOLEUM_GHOST_E_0019 = 276,
    MAUS_MAUSOLEUM_GHOST_E_0020 = 277,
    MAUS_MAUSOLEUM_GHOST_E_0021 = 278,
    MAUS_MAUSOLEUM_GHOST_E_0022 = 279,
    MAUS_MAUSOLEUM_MG_W1_URN = 280,
    MAUS_MAUSOLEUM_MG_W1_URN_BACK = 281,
    MAUS_MAUSOLEUM_MG_W1_URN_BACK_NO_GLOW = 282,
    MAUS_MAUSOLEUM_MG_W1_URN_LID = 283,
    MAUS_MAUSOLEUM_MG_W1_URN_LID_NO_GLOW = 284,
    MAUS_MAUSOLEUM_MG_W1_URN_NO_GLOW = 285,
    MAUS_MAUSOLEUM_MG_W1_URN_NO_GLOW_SINGLE = 286,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0001 = 287,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0002 = 288,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0003 = 289,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0004 = 290,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0005 = 291,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0006 = 292,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0007 = 293,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0008 = 294,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0009 = 295,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0010 = 296,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0011 = 297,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0012 = 298,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0013 = 299,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0014 = 300,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0015 = 301,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0016 = 302,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0017 = 303,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0018 = 304,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0019 = 305,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0020 = 306,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0021 = 307,
    MAUS_MAUSOLEUM_MG_W1_URN_SHAKE0022 = 308,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0001 = 309,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0002 = 310,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0003 = 311,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0004 = 312,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0005 = 313,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0006 = 314,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0007 = 315,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0008 = 316,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0009 = 317,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0010 = 318,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0011 = 319,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0012 = 320,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0013 = 321,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0014 = 322,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0015 = 323,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0016 = 324,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0017 = 325,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0018 = 326,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0019 = 327,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0020 = 328,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0021 = 329,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0022 = 330,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATEBIG0023 = 331,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0001 = 332,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0002 = 333,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0003 = 334,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0004 = 335,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0005 = 336,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0006 = 337,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0007 = 338,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0008 = 339,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0009 = 340,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0010 = 341,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0011 = 342,
    MAUS_MAUSOLEUM_MG_W1_URN_VIBRATESMALL0012 = 343,
};

#ifndef __PSP__
static const SpriteFrame MAUS_FRAMES[MAUS_FRAME_COUNT] = {
    {7,  587, 1629,  112,  110,   -55,   -65}, // chalice_appear_0001
    {7,  217, 1629,  110,  111,   -52,   -65}, // chalice_appear_0002
    {7,  105, 1629,  110,  112,   -52,   -65}, // chalice_appear_0003
    {7, 1530, 1063,  111,  143,   -54,   -68}, // chalice_appear_0004
    {7,  128,  909,  113,  151,   -55,   -63}, // chalice_appear_0005
    {7,  173,  416,  113,  173,   -54,   -70}, // chalice_appear_0006
    {7, 1105,  221,  109,  177,   -51,   -69}, // chalice_appear_0007
    {6,  585, 1763,  185,  228,   -90,  -104}, // chalice_appear_0008
    {6,  190, 1267,  196,  247,   -97,  -112}, // chalice_appear_0009
    {5, 1734, 1325,  195,  254,   -96,  -115}, // chalice_appear_0010
    {7, 1355, 1629,  131,   32,   -66,    27}, // chalice_help_0001
    {7, 1166, 1629,  124,   67,   -63,    -9}, // chalice_help_0002
    {7,    2, 1629,  101,  114,   -51,   -62}, // chalice_help_0003
    {7,  817, 1629,  111,  100,   -56,   -50}, // chalice_help_0004
    {7,  930, 1629,  114,   96,   -59,   -44}, // chalice_help_0005
    {7, 1046, 1629,  118,   92,   -60,   -38}, // chalice_help_0006
    {7,  329, 1629,  126,  111,   -46,   -66}, // chalice_spark_0001
    {7,  701, 1629,  114,  109,   -56,   -79}, // chalice_spark_0002
    {7, 1317, 1496,  123,  124,   -61,   -85}, // chalice_spark_0003
    {7,  228, 1212,  138,  141,   -69,   -94}, // chalice_spark_0004
    {7,  834,  592,  161,  156,   -82,  -102}, // chalice_spark_0005
    {7,  991,  416,  168,  162,   -87,  -104}, // chalice_spark_0006
    {7, 1548,  416,  158,  160,   -80,  -103}, // chalice_spark_0007
    {7,  288,  416,  172,  170,   -89,  -109}, // chalice_spark_0008
    {7, 1562,  221,  186,  176,   -92,  -113}, // chalice_spark_0009
    {7,  356,  221,  192,  188,   -95,  -121}, // chalice_spark_0010
    {7,    2,  221,  198,  193,   -98,  -124}, // chalice_spark_0011
    {7, 1709,    2,  202,  196,  -101,  -125}, // chalice_spark_0012
    {7, 1347,    2,  205,  200,  -100,  -127}, // chalice_spark_0013
    {7, 1135,    2,  210,  203,  -104,  -129}, // chalice_spark_0014
    {7, 1810, 1356,   79,  131,   -12,  -116}, // chalice_urn_sparkles_0001
    {7, 1455, 1356,   86,  134,   -17,  -116}, // chalice_urn_sparkles_0002
    {7,  202,  221,  152,  193,   -82,  -117}, // chalice_urn_sparkles_0003
    {7, 1554,    2,  153,  200,   -81,  -120}, // chalice_urn_sparkles_0004
    {7,  956,    2,  177,  204,   -85,  -123}, // chalice_urn_sparkles_0005
    {7,  770,    2,  184,  209,   -89,  -123}, // chalice_urn_sparkles_0006
    {7,  571,    2,  197,  214,   -99,  -121}, // chalice_urn_sparkles_0007
    {7,    2,    2,  205,  217,  -108,  -123}, // chalice_urn_sparkles_0008
    {6,  772, 1763,  210,  226,  -109,  -125}, // chalice_urn_sparkles_0009
    {6, 1710, 1517,  194,  240,   -97,  -134}, // chalice_urn_sparkles_0010
    {6,  388, 1267,  160,  247,   -61,  -131}, // chalice_urn_sparkles_0011
    {6,  763, 1267,  160,  246,   -65,  -124}, // chalice_urn_sparkles_0012
    {6,  686,  257,  141,  251,   -50,  -122}, // chalice_urn_sparkles_0013
    {5, 1598, 1067,  152,  255,   -50,  -120}, // chalice_urn_sparkles_0014
    {7,  402, 1496,  175,  129,   -63,  -102}, // chalice_urn_sparkles_0015
    {7, 1275, 1356,  178,  135,   -66,  -104}, // chalice_urn_sparkles_0016
    {7,  938, 1356,  180,  136,   -68,  -104}, // chalice_urn_sparkles_0017
    {6,  829,  257,  190,  251,   -89,  -119}, // legendary_ghost_idle_0001
    {6,  683,    2,  188,  252,   -88,  -118}, // legendary_ghost_idle_0002
    {5,    2, 1582,  184,  254,   -87,  -118}, // legendary_ghost_idle_0003
    {5, 1305,  806,  186,  256,   -89,  -118}, // legendary_ghost_idle_0004
    {5, 1493,  806,  190,  256,   -92,  -118}, // legendary_ghost_idle_0005
    {6, 1021,  257,  185,  251,   -90,  -116}, // legendary_ghost_idle_0006
    {6,  948,  511,  184,  250,   -88,  -119}, // legendary_ghost_idle_0007
    {6, 1208,  257,  184,  251,   -86,  -121}, // legendary_ghost_idle_0008
    {6, 1464,  764,  182,  249,   -84,  -121}, // legendary_ghost_idle_0009
    {5,  188, 1582,  175,  254,   -78,  -123}, // legendary_ghost_idle_0010
    {6,  873,    2,  171,  252,   -77,  -124}, // legendary_ghost_idle_0011
    {6, 1134,  511,  176,  250,   -80,  -126}, // legendary_ghost_idle_0012
    {6,  599, 1016,  188,  248,   -90,  -127}, // legendary_ghost_idle_0013
    {6, 1355, 1267,  186,  245,   -91,  -127}, // legendary_ghost_idle_0014
    {6,    2, 1517,  191,  244,   -93,  -128}, // legendary_ghost_idle_0015
    {6, 1059, 1517,  203,  243,   -98,  -128}, // legendary_ghost_idle_0016
    {6,  550, 1267,  211,  247,  -105,  -129}, // legendary_ghost_idle_0017
    {5, 1685,  806,  208,  256,  -104,  -127}, // legendary_ghost_idle_0018
    {6,  925, 1267,  204,  246,  -102,  -124}, // legendary_ghost_idle_0019
    {6,  789, 1016,  204,  248,  -103,  -124}, // legendary_ghost_idle_0020
    {6, 1648,  764,  195,  249,   -93,  -122}, // legendary_ghost_idle_0021
    {6, 1046,    2,  191,  252,   -91,  -123}, // legendary_ghost_idle_0022
    {6, 1239,    2,  189,  252,   -90,  -120}, // legendary_ghost_idle_0023
    {6, 1845,  764,  190,  249,   -91,  -118}, // legendary_ghost_idle_0024
    {6,    2, 1763,  195,  240,  -107,   138}, // legendary_ghost_magic_0002
    {6,  390, 1763,  193,  230,  -105,   147}, // legendary_ghost_magic_0003
    {6,  984, 1763,  189,  223,  -102,   156}, // legendary_ghost_magic_0004
    {6, 1175, 1763,  195,  223,  -105,   156}, // legendary_ghost_magic_0005
    {6, 1372, 1763,  187,  220,   -98,   158}, // legendary_ghost_magic_0006
    {6, 1561, 1763,  192,  220,  -105,   159}, // legendary_ghost_magic_0007
    {6, 1755, 1763,  178,  220,   -92,   160}, // legendary_ghost_magic_0008
    {7,  209,    2,  178,  217,   -90,   162}, // legendary_ghost_magic_0009
    {7,  389,    2,  180,  216,   -94,   163}, // legendary_ghost_magic_0010
    {6,  199, 1763,  189,  237,  -102,   154}, // legendary_ghost_magic_0012
    {5, 1752, 1067,  189,  255,   -99,   146}, // legendary_ghost_magic_0013
    {4, 1208,    2,  190,  478,   -99,   -60}, // legendary_ghost_magic_0014
    {4,  974,    2,  232,  566,  -116,  -140}, // legendary_ghost_magic_0016
    {4,  746,    2,  226,  729,  -113,  -304}, // legendary_ghost_magic_0017
    {3,  228,  846,  276,  805,  -140,  -375}, // legendary_ghost_magic_0018
    {2, 1634,  856,  326,  842,  -167,  -413}, // legendary_ghost_magic_0019
    {1, 1525,  869,  361,  854,  -192,  -425}, // legendary_ghost_magic_0020
    {1,    2,    2,  411,  865,  -216,  -434}, // legendary_ghost_magic_0021
    {2,    2,    2,  439,  852,  -220,  -423}, // legendary_ghost_magic_0022
    {2,  443,    2,  464,  852,  -228,  -427}, // legendary_ghost_magic_0023
    {4,    2,    2,  510,  798,  -251,  -372}, // legendary_ghost_magic_0024
    {3,    2,    2,  529,  842,  -263,  -413}, // legendary_ghost_magic_0025
    {1,  983,  869,  540,  855,  -268,  -425}, // legendary_ghost_magic_0026
    {1,  864,    2,  545,  862,  -270,  -435}, // legendary_ghost_magic_0027
    {2,    2,  856,  552,  851,  -276,  -423}, // legendary_ghost_magic_0028
    {1,    2,  869,  553,  856,  -275,  -426}, // legendary_ghost_magic_0029
    {3,  939,  846,  553,  800,  -277,  -371}, // legendary_ghost_magic_0030
    {3,  750,    2,  422,  838,  -216,  -411}, // legendary_ghost_magic_0031
    {2, 1000,  856,  405,  848,  -220,  -423}, // legendary_ghost_magic_0032
    {1,  415,    2,  219,  864,  -109,  -435}, // legendary_ghost_magic_0033
    {2,  909,    2,  217,  852,  -108,  -423}, // legendary_ghost_magic_0034
    {1,  557,  869,  206,  856,  -102,  -427}, // legendary_ghost_magic_0035
    {3,  731,  846,  206,  801,  -102,  -370}, // legendary_ghost_magic_0036
    {3,  533,    2,  215,  840,  -108,  -411}, // legendary_ghost_magic_0037
    {2,  556,  856,  217,  851,  -109,  -424}, // legendary_ghost_magic_0038
    {1, 1411,    2,  225,  859,  -112,  -435}, // legendary_ghost_magic_0039
    {2,  775,  856,  223,  849,  -111,  -423}, // legendary_ghost_magic_0040
    {1,  765,  869,  216,  856,  -107,  -427}, // legendary_ghost_magic_0041
    {3,  506,  846,  223,  802,  -109,  -372}, // legendary_ghost_magic_0042
    {3, 1174,    2,  226,  837,  -113,  -410}, // legendary_ghost_magic_0043
    {2, 1407,  856,  225,  848,  -112,  -420}, // legendary_ghost_magic_0044
    {1,  636,    2,  226,  864,  -113,  -435}, // legendary_ghost_magic_0045
    {2, 1128,    2,  230,  852,  -116,  -423}, // legendary_ghost_magic_0046
    {2, 1360,    2,  226,  852,  -115,  -427}, // legendary_ghost_magic_0047
    {3,    2,  846,  224,  811,  -114,  -388}, // legendary_ghost_magic_0048
    {4,  514,    2,  230,  798,  -117,  -377}, // legendary_ghost_magic_0049
    {3, 1402,    2,  225,  812,  -115,  -398}, // legendary_ghost_magic_0050
    {3, 1494,  846,  215,  800,  -112,  -395}, // legendary_ghost_magic_0051
    {3, 1629,    2,  202,  812,  -110,  -415}, // legendary_ghost_magic_0052
    {5,  996,  543,  194,  259,  -104,   131}, // legendary_ghost_magic_0053
    {6, 1312,  511,  190,  250,  -102,   130}, // legendary_ghost_magic_0054
    {6, 1504,  511,  192,  250,  -101,   130}, // legendary_ghost_magic_0055
    {6, 1698,  511,  190,  250,   -91,  -120}, // legendary_ghost_talk_0001
    {6, 1394,  257,  188,  251,   -90,  -119}, // legendary_ghost_talk_0002
    {5, 1059, 1582,  184,  253,   -89,  -119}, // legendary_ghost_talk_0003
    {5,    2, 1067,  187,  256,   -90,  -120}, // legendary_ghost_talk_0004
    {5,    2, 1325,  188,  255,   -94,  -119}, // legendary_ghost_talk_0005
    {6, 1430,    2,  183,  252,   -89,  -118}, // legendary_ghost_talk_0006
    {6,    2, 1016,  183,  249,   -90,  -120}, // legendary_ghost_talk_0007
    {6, 1584,  257,  182,  251,   -88,  -123}, // legendary_ghost_talk_0008
    {6,  995, 1016,  182,  248,   -86,  -122}, // legendary_ghost_talk_0009
    {5,  365, 1582,  171,  254,   -75,  -125}, // legendary_ghost_talk_0010
    {6, 1768,  257,  192,  251,   -98,  -126}, // legendary_ghost_talk_0011
    {6,    2,  764,  206,  250,   -99,  -127}, // legendary_ghost_talk_0012
    {6, 1179, 1016,  214,  248,  -107,  -129}, // legendary_ghost_talk_0013
    {6,  195, 1517,  234,  244,  -118,  -128}, // legendary_ghost_talk_0014
    {6,  431, 1517,  245,  244,  -123,  -130}, // legendary_ghost_talk_0015
    {6, 1264, 1517,  240,  242,  -118,  -129}, // legendary_ghost_talk_0016
    {6, 1543, 1267,  225,  245,  -110,  -130}, // legendary_ghost_talk_0017
    {5,  191, 1067,  207,  256,   -99,  -129}, // legendary_ghost_talk_0018
    {6, 1770, 1267,  211,  245,  -101,  -126}, // legendary_ghost_talk_0019
    {6, 1395, 1016,  216,  248,  -104,  -126}, // legendary_ghost_talk_0020
    {6, 1613, 1016,  218,  248,  -106,  -123}, // legendary_ghost_talk_0021
    {6,    2,  511,  218,  251,  -105,  -124}, // legendary_ghost_talk_0022
    {6,  222,  511,  220,  251,  -104,  -122}, // legendary_ghost_talk_0023
    {6,  187, 1016,  221,  249,  -104,  -120}, // legendary_ghost_talk_0024
    {6,  210,  764,  216,  250,  -104,  -120}, // legendary_ghost_talk_0025
    {6, 1615,    2,  212,  252,  -105,  -119}, // legendary_ghost_talk_0026
    {5, 1245, 1582,  206,  253,   -98,  -119}, // legendary_ghost_talk_0027
    {5,  400, 1067,  198,  256,   -96,  -120}, // legendary_ghost_talk_0028
    {5,  192, 1325,  206,  255,  -105,  -119}, // legendary_ghost_talk_0029
    {6, 1829,    2,  205,  252,  -106,  -118}, // legendary_ghost_talk_0030
    {6,  410, 1016,  187,  249,   -94,  -120}, // legendary_ghost_talk_0031
    {6,  428,  764,  176,  250,   -82,  -123}, // legendary_ghost_talk_0032
    {6, 1833, 1016,  176,  248,   -80,  -122}, // legendary_ghost_talk_0033
    {5,  538, 1582,  173,  254,   -79,  -125}, // legendary_ghost_talk_0034
    {6,  444,  511,  170,  251,   -78,  -126}, // legendary_ghost_talk_0035
    {6,  606,  764,  187,  250,   -94,  -127}, // legendary_ghost_talk_0036
    {6,    2, 1267,  186,  248,   -91,  -129}, // legendary_ghost_talk_0037
    {6,  678, 1517,  186,  244,   -93,  -128}, // legendary_ghost_talk_0038
    {6,  866, 1517,  191,  244,   -95,  -130}, // legendary_ghost_talk_0039
    {6, 1506, 1517,  202,  242,   -99,  -129}, // legendary_ghost_talk_0040
    {0,    2,  952, 1724,  899,  -864,  -451}, // mausoleum_bg_w1
    {0,    2,    2, 1685,  948,  -840,  -485}, // mausoleum_fg_w1
    {5,    2,  543,  334,  261,  -158,  -140}, // mausoleum_ghost_a_0001
    {5,  400, 1325,  328,  255,  -155,  -139}, // mausoleum_ghost_a_0002
    {5, 1192,  543,  318,  259,  -148,  -140}, // mausoleum_ghost_a_0003
    {5,  600, 1067,  327,  256,  -154,  -139}, // mausoleum_ghost_a_0004
    {5, 1512,  543,  320,  259,  -152,  -143}, // mausoleum_ghost_a_0005
    {5,    2,  806,  321,  259,  -153,  -143}, // mausoleum_ghost_a_0006
    {5,  652,  806,  323,  257,  -156,  -140}, // mausoleum_ghost_a_0007
    {5,  670,  543,  324,  260,  -159,  -141}, // mausoleum_ghost_a_0008
    {5,  730, 1325,  326,  255,  -161,  -139}, // mausoleum_ghost_a_0009
    {5,  977,  806,  326,  257,  -163,  -140}, // mausoleum_ghost_a_0010
    {5,  325,  806,  325,  258,  -166,  -141}, // mausoleum_ghost_a_0011
    {5,  929, 1067,  327,  256,  -168,  -140}, // mausoleum_ghost_a_0012
    {5, 1058, 1325,  324,  255,  -168,  -138}, // mausoleum_ghost_a_0013
    {5, 1453, 1582,  324,  253,  -167,  -137}, // mausoleum_ghost_a_0014
    {5,  338,  543,  330,  261,  -168,  -135}, // mausoleum_ghost_a_0015
    {6,  795,  764,  330,  250,  -165,  -133}, // mausoleum_ghost_a_0016
    {6,  616,  511,  330,  251,  -167,  -133}, // mausoleum_ghost_a_0017
    {6,    2,  257,  340,  252,  -175,  -135}, // mausoleum_ghost_a_0018
    {5, 1258, 1067,  338,  256,  -176,  -137}, // mausoleum_ghost_a_0019
    {5, 1384, 1325,  348,  255,  -183,  -137}, // mausoleum_ghost_a_0020
    {6,    2,    2,  344,  253,  -174,  -135}, // mausoleum_ghost_a_0021
    {5,  713, 1582,  344,  254,  -170,  -135}, // mausoleum_ghost_a_0022
    {6, 1127,  764,  335,  250,  -162,  -131}, // mausoleum_ghost_a_0023
    {6,  344,  257,  340,  252,  -160,  -135}, // mausoleum_ghost_a_0024
    {6,  348,    2,  333,  253,  -161,  -135}, // mausoleum_ghost_a_0025
    {7,  997,  592,  114,  156,   -55,   -78}, // mausoleum_ghost_b_0001
    {7,  465,  752,  111,  154,   -55,   -76}, // mausoleum_ghost_b_0002
    {7,    2,  592,  113,  158,   -58,   -79}, // mausoleum_ghost_b_0003
    {7,  578,  752,  112,  154,   -55,   -78}, // mausoleum_ghost_b_0004
    {7,  692,  752,  115,  153,   -55,   -76}, // mausoleum_ghost_b_0005
    {7,  117,  592,  112,  158,   -55,   -80}, // mausoleum_ghost_b_0006
    {7, 1708,  416,  115,  159,   -55,   -79}, // mausoleum_ghost_b_0007
    {7, 1113,  592,  113,  156,   -55,   -78}, // mausoleum_ghost_b_0008
    {7, 1353,  752,  113,  152,   -55,   -76}, // mausoleum_ghost_b_0009
    {7,  809,  752,  113,  153,   -55,   -75}, // mausoleum_ghost_b_0010
    {7,  243,  909,  113,  151,   -56,   -74}, // mausoleum_ghost_b_0011
    {7,    2,  752,  113,  155,   -55,   -77}, // mausoleum_ghost_b_0012
    {7, 1228,  592,  111,  156,   -55,   -77}, // mausoleum_ghost_b_0013
    {7, 1341,  592,  113,  156,   -56,   -78}, // mausoleum_ghost_b_0014
    {7,  117,  752,  115,  155,   -56,   -77}, // mausoleum_ghost_b_0015
    {7, 1456,  592,  115,  156,   -57,   -79}, // mausoleum_ghost_b_0016
    {7,  234,  752,  114,  155,   -58,   -77}, // mausoleum_ghost_b_0017
    {7, 1825,  416,  109,  159,   -55,   -79}, // mausoleum_ghost_b_0018
    {7,  608,  592,  111,  157,   -55,   -78}, // mausoleum_ghost_b_0019
    {7,  721,  592,  111,  157,   -56,   -78}, // mausoleum_ghost_b_0020
    {7,  350,  752,  113,  155,   -56,   -76}, // mausoleum_ghost_b_0021
    {7, 1468,  752,  112,  152,   -55,   -75}, // mausoleum_ghost_b_0022
    {7,  924,  752,  112,  153,   -56,   -76}, // mausoleum_ghost_b_0023
    {7, 1038,  752,  113,  153,   -56,   -75}, // mausoleum_ghost_b_0024
    {7, 1216,  221,  167,  177,   -76,   -88}, // mausoleum_ghost_c_0001
    {7,  736,  221,  175,  178,   -83,   -89}, // mausoleum_ghost_c_0002
    {7,  913,  221,  190,  178,   -97,   -90}, // mausoleum_ghost_c_0003
    {7, 1750,  221,  192,  174,  -100,   -92}, // mausoleum_ghost_c_0004
    {7, 1161,  416,  194,  162,  -102,   -91}, // mausoleum_ghost_c_0005
    {7, 1573,  592,  192,  156,  -100,   -93}, // mausoleum_ghost_c_0006
    {7, 1582,  752,  187,  152,   -96,   -93}, // mausoleum_ghost_c_0007
    {7, 1767,  592,  193,  156,   -95,   -92}, // mausoleum_ghost_c_0008
    {7, 1357,  416,  189,  161,   -92,   -91}, // mausoleum_ghost_c_0009
    {7,  462,  416,  187,  170,   -88,   -89}, // mausoleum_ghost_c_0010
    {7,  550,  221,  184,  179,   -85,   -84}, // mausoleum_ghost_c_0011
    {7, 1385,  221,  175,  177,   -77,   -85}, // mausoleum_ghost_c_0012
    {7,    2,  416,  169,  174,   -71,   -88}, // mausoleum_ghost_c_0013
    {7,  651,  416,  166,  166,   -67,   -88}, // mausoleum_ghost_c_0014
    {7,  231,  592,  166,  158,   -66,   -88}, // mausoleum_ghost_c_0015
    {7,  358,  909,  164,  151,   -67,   -90}, // mausoleum_ghost_c_0016
    {7,  524,  909,  171,  151,   -68,   -92}, // mausoleum_ghost_c_0017
    {7, 1101,  909,  165,  148,   -67,   -90}, // mausoleum_ghost_c_0018
    {7, 1771,  752,  191,  152,   -93,   -90}, // mausoleum_ghost_c_0019
    {7,  819,  416,  170,  164,   -72,   -90}, // mausoleum_ghost_c_0020
    {7,  368, 1212,  207,  141,   -97,   -67}, // mausoleum_ghost_d_0001
    {7,  577, 1212,  222,  141,  -110,   -67}, // mausoleum_ghost_d_0002
    {7,  801, 1212,  224,  141,  -111,   -65}, // mausoleum_ghost_d_0003
    {7, 1643, 1063,  228,  143,  -115,   -65}, // mausoleum_ghost_d_0004
    {7, 1665, 1212,  218,  139,  -105,   -64}, // mausoleum_ghost_d_0005
    {7,  508, 1356,  215,  137,  -101,   -61}, // mausoleum_ghost_d_0006
    {7,  725, 1356,  211,  137,   -96,   -64}, // mausoleum_ghost_d_0007
    {7,    2, 1356,  219,  138,  -105,   -64}, // mausoleum_ghost_d_0008
    {7,    2, 1212,  224,  142,  -108,   -67}, // mausoleum_ghost_d_0009
    {7, 1082, 1063,  228,  144,  -112,   -69}, // mausoleum_ghost_d_0010
    {7,  423, 1063,  217,  145,  -103,   -71}, // mausoleum_ghost_d_0011
    {7,  215, 1063,  206,  146,  -100,   -74}, // mausoleum_ghost_d_0012
    {7, 1682,  909,  193,  147,   -92,   -74}, // mausoleum_ghost_d_0013
    {7, 1268,  909,  202,  148,  -100,   -75}, // mausoleum_ghost_d_0014
    {7,  399,  592,  207,  158,  -104,   -77}, // mausoleum_ghost_d_0015
    {7,    2, 1063,  211,  147,  -110,   -75}, // mausoleum_ghost_d_0016
    {7,  895,  909,  204,  149,  -103,   -76}, // mausoleum_ghost_d_0017
    {7, 1153,  752,  198,  153,   -98,   -79}, // mausoleum_ghost_d_0018
    {7,  697,  909,  196,  150,   -95,   -76}, // mausoleum_ghost_d_0019
    {7, 1472,  909,  208,  148,  -104,   -74}, // mausoleum_ghost_d_0020
    {7,  642, 1063,  214,  145,  -109,   -71}, // mausoleum_ghost_d_0021
    {7,  858, 1063,  222,  145,  -116,   -73}, // mausoleum_ghost_d_0022
    {7, 1312, 1063,  216,  144,  -106,   -71}, // mausoleum_ghost_d_0023
    {7, 1027, 1212,  210,  141,  -100,   -68}, // mausoleum_ghost_d_0024
    {7,  223, 1356,  141,  138,   -71,   -66}, // mausoleum_ghost_e_0001
    {7, 1891, 1356,  146,  131,   -72,   -57}, // mausoleum_ghost_e_0002
    {7, 1442, 1496,  148,  119,   -73,   -44}, // mausoleum_ghost_e_0003
    {7, 1876, 1496,  146,  115,   -72,   -41}, // mausoleum_ghost_e_0004
    {7, 1592, 1496,  150,  118,   -74,   -46}, // mausoleum_ghost_e_0005
    {7,  579, 1496,  144,  129,   -73,   -60}, // mausoleum_ghost_e_0006
    {7,  871, 1496,  147,  127,   -73,   -61}, // mausoleum_ghost_e_0007
    {7,  725, 1496,  144,  129,   -72,   -65}, // mausoleum_ghost_e_0008
    {7,  264, 1496,  136,  130,   -64,   -65}, // mausoleum_ghost_e_0009
    {7,    2, 1496,  129,  131,   -57,   -65}, // mausoleum_ghost_e_0010
    {7, 1543, 1356,  129,  133,   -58,   -63}, // mausoleum_ghost_e_0011
    {7,  133, 1496,  129,  131,   -57,   -56}, // mausoleum_ghost_e_0012
    {7, 1020, 1496,  129,  126,   -57,   -50}, // mausoleum_ghost_e_0013
    {7, 1744, 1496,  130,  116,   -58,   -40}, // mausoleum_ghost_e_0014
    {7,  457, 1629,  128,  111,   -58,   -34}, // mausoleum_ghost_e_0015
    {7, 1674, 1356,  134,  133,   -65,   -57}, // mausoleum_ghost_e_0016
    {7, 1383, 1212,  137,  140,   -69,   -69}, // mausoleum_ghost_e_0017
    {7, 1522, 1212,  141,  140,   -71,   -71}, // mausoleum_ghost_e_0018
    {7, 1873, 1063,  142,  143,   -74,   -74}, // mausoleum_ghost_e_0019
    {7, 1239, 1212,  142,  141,   -74,   -74}, // mausoleum_ghost_e_0020
    {7, 1885, 1212,  142,  139,   -72,   -76}, // mausoleum_ghost_e_0021
    {7,  366, 1356,  140,  138,   -70,   -71}, // mausoleum_ghost_e_0022
    {6, 1131, 1267,  222,  246,  -108,  -114}, // mausoleum_mg_w1_urn
    {7, 1151, 1496,  164,  126,   -76,  -123}, // mausoleum_mg_w1_urn_back
    {7, 1488, 1629,   78,   23,   -35,   -71}, // mausoleum_mg_w1_urn_back_no_glow
    {7, 1120, 1356,  153,  136,   -84,  -130}, // mausoleum_mg_w1_urn_lid
    {7, 1292, 1629,   61,   39,   -31,   -22}, // mausoleum_mg_w1_urn_lid_no_glow
    {7,    2,  909,  124,  152,   -58,   -65}, // mausoleum_mg_w1_urn_no_glow
    {7, 1572, 1629,    1,    2,    -1,    -1}, // mausoleum_mg_w1_urn_no_glow_single
    {4, 1343,  802,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_shake0001
    {4, 1567,  802,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_shake0002
    {4, 1791,  802,  221,  270,  -111,  -138}, // mausoleum_mg_w1_urn_shake0003
    {4,    2, 1077,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_shake0004
    {5,    2,    2,  221,  269,   -98,  -137}, // mausoleum_mg_w1_urn_shake0005
    {4,  450,  802,  222,  272,  -108,  -140}, // mausoleum_mg_w1_urn_shake0006
    {4,  899,  802,  220,  271,  -104,  -139}, // mausoleum_mg_w1_urn_shake0007
    {5,  225,    2,  222,  269,  -108,  -137}, // mausoleum_mg_w1_urn_shake0008
    {4, 1624,    2,  222,  273,  -108,  -141}, // mausoleum_mg_w1_urn_shake0009
    {4,  226, 1077,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_shake0010
    {4,  450, 1077,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_shake0011
    {4,  674, 1077,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_shake0012
    {4,  898, 1077,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_shake0013
    {4, 1122, 1077,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_shake0014
    {4, 1346, 1077,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_shake0015
    {4, 1570, 1077,  221,  270,  -111,  -138}, // mausoleum_mg_w1_urn_shake0016
    {4, 1793, 1077,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_shake0017
    {5,  449,    2,  221,  269,   -98,  -137}, // mausoleum_mg_w1_urn_shake0018
    {4, 1121,  802,  220,  271,  -104,  -139}, // mausoleum_mg_w1_urn_shake0019
    {5,  672,    2,  222,  269,  -108,  -137}, // mausoleum_mg_w1_urn_shake0020
    {4,    2,  802,  222,  273,  -108,  -141}, // mausoleum_mg_w1_urn_shake0021
    {7, 1568, 1629,    2,    3,    -1,    -1}, // mausoleum_mg_w1_urn_shake0022
    {4,    2, 1349,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateBIG0001
    {5, 1344,    2,  222,  268,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateBIG0002
    {4,  226, 1349,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateBIG0003
    {4,  450, 1349,  222,  270,  -108,  -141}, // mausoleum_mg_w1_urn_vibrateBIG0004
    {5, 1568,    2,  222,  268,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateBIG0005
    {5, 1792,    2,  222,  268,  -108,  -141}, // mausoleum_mg_w1_urn_vibrateBIG0006
    {4,  674, 1349,  222,  270,  -108,  -144}, // mausoleum_mg_w1_urn_vibrateBIG0007
    {5,    2,  273,  222,  268,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateBIG0008
    {5,  226,  273,  222,  268,  -108,  -144}, // mausoleum_mg_w1_urn_vibrateBIG0009
    {5,  450,  273,  222,  268,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateBIG0010
    {5,  674,  273,  222,  268,  -108,  -144}, // mausoleum_mg_w1_urn_vibrateBIG0011
    {4,  898, 1349,  222,  270,  -108,  -147}, // mausoleum_mg_w1_urn_vibrateBIG0012
    {4, 1122, 1349,  222,  270,  -108,  -144}, // mausoleum_mg_w1_urn_vibrateBIG0013
    {4, 1346, 1349,  222,  270,  -108,  -147}, // mausoleum_mg_w1_urn_vibrateBIG0014
    {5,  898,  273,  222,  268,  -108,  -143}, // mausoleum_mg_w1_urn_vibrateBIG0015
    {4, 1570, 1349,  222,  270,  -108,  -143}, // mausoleum_mg_w1_urn_vibrateBIG0016
    {5, 1122,  273,  222,  268,  -108,  -143}, // mausoleum_mg_w1_urn_vibrateBIG0017
    {4, 1794, 1349,  222,  270,  -108,  -140}, // mausoleum_mg_w1_urn_vibrateBIG0018
    {5, 1346,  273,  222,  268,  -108,  -143}, // mausoleum_mg_w1_urn_vibrateBIG0019
    {5, 1570,  273,  222,  268,  -108,  -139}, // mausoleum_mg_w1_urn_vibrateBIG0020
    {5, 1794,  273,  222,  268,  -108,  -143}, // mausoleum_mg_w1_urn_vibrateBIG0021
    {4,    2, 1621,  222,  270,  -108,  -139}, // mausoleum_mg_w1_urn_vibrateBIG0022
    {4,  226, 1621,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateBIG0023
    {4,  450, 1621,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateSMALL0001
    {5,  896,    2,  222,  269,  -109,  -137}, // mausoleum_mg_w1_urn_vibrateSMALL0002
    {5, 1120,    2,  222,  269,  -109,  -137}, // mausoleum_mg_w1_urn_vibrateSMALL0003
    {4,  674, 1621,  222,  270,  -106,  -138}, // mausoleum_mg_w1_urn_vibrateSMALL0004
    {4,  898, 1621,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateSMALL0005
    {4,  226,  802,  222,  273,  -107,  -141}, // mausoleum_mg_w1_urn_vibrateSMALL0006
    {4, 1122, 1621,  222,  270,  -107,  -138}, // mausoleum_mg_w1_urn_vibrateSMALL0007
    {4, 1346, 1621,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateSMALL0008
    {4, 1570, 1621,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateSMALL0009
    {4, 1400,    2,  222,  274,  -107,  -142}, // mausoleum_mg_w1_urn_vibrateSMALL0010
    {4,  674,  802,  223,  272,  -108,  -140}, // mausoleum_mg_w1_urn_vibrateSMALL0011
    {4, 1794, 1621,  222,  270,  -108,  -138}, // mausoleum_mg_w1_urn_vibrateSMALL0012
};
#endif
