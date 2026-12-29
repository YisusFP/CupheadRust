#pragma once
#include "atlas_types.h"
// tools/pack_dice_domino_atlas.py
namespace dice_domino_art {
constexpr int pages = 9;
enum Clip { IntroStart, Intro, Idle, BirdAttack, BallAttack, DeathStart, Death, BirdLeft, BirdDropStart, BirdDrop, BirdDropEnd, BirdRight, BirdDeath, GemBlue, GemOrange, GemPink, GemLines, HitA, HitB, HitC, Blast, Poof, Top1, Top2, Mid1, Mid2, Btm1, Btm2, MeltStart, Melt, Dots, Portrait };
static constexpr SpriteAnimDef clips[] = {
    {0, 6, 24.00000f, true}, // IntroStart
    {6, 24, 24.00000f, true}, // Intro
    {30, 55, 24.00000f, true}, // Idle
    {85, 51, 24.00000f, true}, // BirdAttack
    {136, 50, 24.00000f, true}, // BallAttack
    {186, 14, 24.00000f, true}, // DeathStart
    {200, 45, 24.00000f, true}, // Death
    {245, 7, 24.00000f, true}, // BirdLeft
    {252, 1, 24.00000f, true}, // BirdDropStart
    {253, 12, 24.00000f, true}, // BirdDrop
    {265, 1, 24.00000f, true}, // BirdDropEnd
    {266, 7, 24.00000f, true}, // BirdRight
    {273, 5, 24.00000f, true}, // BirdDeath
    {278, 8, 30.00000f, true}, // GemBlue
    {286, 8, 30.00000f, true}, // GemOrange
    {294, 8, 30.00000f, true}, // GemPink
    {302, 8, 30.00000f, true}, // GemLines
    {310, 8, 24.00000f, false}, // HitA
    {318, 6, 24.00000f, false}, // HitB
    {324, 7, 24.00000f, false}, // HitC
    {331, 15, 24.00000f, false}, // Blast
    {346, 11, 24.00000f, false}, // Poof
    {357, 3, 12.00000f, true}, // Top1
    {360, 3, 12.00000f, true}, // Top2
    {363, 3, 12.00000f, true}, // Mid1
    {366, 3, 12.00000f, true}, // Mid2
    {369, 3, 12.00000f, true}, // Btm1
    {372, 3, 12.00000f, true}, // Btm2
    {375, 6, 24.00000f, false}, // MeltStart
    {381, 4, 12.00000f, true}, // Melt
    {385, 6, 12.00000f, true}, // Dots
    {391, 1, 12.00000f, true}, // Portrait
};
static constexpr SpriteFrame frames[] = {
    { 3, 1475, 2, 296, 893, -54, -456 }, // kd_domino_intro_0001
    { 3, 1518, 897, 296, 893, -54, -456 }, // kd_domino_intro_0002
    { 3, 898, 2, 296, 895, -54, -456 }, // kd_domino_intro_0003
    { 3, 1219, 899, 297, 894, -54, -456 }, // kd_domino_intro_0004
    { 4, 2, 2, 296, 893, -54, -456 }, // kd_domino_intro_0005
    { 3, 921, 899, 296, 895, -54, -456 }, // kd_domino_intro_0006
    { 3, 921, 899, 296, 895, -54, -456 }, // kd_domino_intro_0006
    { 3, 921, 899, 296, 895, -54, -456 }, // kd_domino_intro_0006
    { 3, 921, 899, 296, 895, -54, -456 }, // kd_domino_intro_0006
    { 3, 921, 899, 296, 895, -54, -456 }, // kd_domino_intro_0006
    { 3, 921, 899, 296, 895, -54, -456 }, // kd_domino_intro_0006
    { 2, 653, 905, 313, 901, -53, -455 }, // kd_domino_intro_0007
    { 3, 285, 903, 301, 898, -52, -449 }, // kd_domino_intro_0008
    { 0, 769, 2, 306, 910, -52, -456 }, // kd_domino_intro_0009
    { 1, 2, 912, 311, 908, -54, -453 }, // kd_domino_intro_0010
    { 0, 1297, 913, 306, 909, -52, -452 }, // kd_domino_intro_0011
    { 1, 1033, 909, 308, 905, -50, -452 }, // kd_domino_intro_0012
    { 0, 2, 924, 311, 915, -53, -458 }, // kd_domino_intro_0013
    { 0, 2, 924, 311, 915, -53, -458 }, // kd_domino_intro_0013
    { 0, 2, 924, 311, 915, -53, -458 }, // kd_domino_intro_0013
    { 0, 2, 924, 311, 915, -53, -458 }, // kd_domino_intro_0013
    { 0, 2, 924, 311, 915, -53, -458 }, // kd_domino_intro_0013
    { 0, 2, 924, 311, 915, -53, -458 }, // kd_domino_intro_0013
    { 0, 2, 924, 311, 915, -53, -458 }, // kd_domino_intro_0013
    { 0, 2, 924, 311, 915, -53, -458 }, // kd_domino_intro_0013
    { 0, 2, 924, 311, 915, -53, -458 }, // kd_domino_intro_0013
    { 4, 561, 897, 301, 892, -46, -453 }, // kd_domino_intro_0014
    { 6, 838, 878, 317, 873, -60, -451 }, // kd_domino_intro_0015
    { 6, 892, 2, 317, 869, -68, -453 }, // kd_domino_intro_0016
    { 7, 2, 2, 317, 858, -71, -450 }, // kd_domino_intro_0017
    { 6, 531, 878, 305, 874, -72, -452 }, // kd_domino_idle_0004
    { 4, 2, 897, 290, 893, -70, -454 }, // kd_domino_idle_0005
    { 3, 1196, 2, 277, 895, -80, -450 }, // kd_domino_idle_0006
    { 3, 345, 2, 286, 897, -87, -450 }, // kd_domino_idle_0007
    { 2, 1564, 2, 291, 900, -93, -451 }, // kd_domino_idle_0008
    { 2, 968, 905, 294, 901, -97, -451 }, // kd_domino_idle_0009
    { 2, 2, 2, 302, 902, -101, -454 }, // kd_domino_idle_0010
    { 3, 2, 903, 281, 899, -95, -450 }, // kd_domino_idle_0011
    { 1, 1035, 2, 276, 905, -87, -458 }, // kd_domino_idle_0012
    { 3, 1773, 2, 267, 893, -78, -448 }, // kd_domino_idle_0013
    { 5, 2, 892, 289, 887, -77, -454 }, // kd_domino_idle_0014
    { 6, 530, 2, 360, 874, -88, -450 }, // kd_domino_idle_0015
    { 6, 1157, 873, 320, 865, -80, -452 }, // kd_domino_idle_0016
    { 6, 1533, 867, 326, 860, -81, -452 }, // kd_domino_idle_0017
    { 7, 2, 862, 322, 855, -76, -452 }, // kd_domino_idle_0018
    { 7, 583, 2, 323, 848, -74, -448 }, // kd_domino_idle_0001
    { 6, 1211, 2, 320, 865, -75, -460 }, // kd_domino_idle_0002
    { 6, 1533, 2, 316, 863, -72, -451 }, // kd_domino_idle_0003
    { 6, 531, 878, 305, 874, -72, -452 }, // kd_domino_idle_0004
    { 4, 2, 897, 290, 893, -70, -454 }, // kd_domino_idle_0005
    { 3, 1196, 2, 277, 895, -80, -450 }, // kd_domino_idle_0006
    { 3, 345, 2, 286, 897, -87, -450 }, // kd_domino_idle_0007
    { 2, 1564, 2, 291, 900, -93, -451 }, // kd_domino_idle_0008
    { 2, 968, 905, 294, 901, -97, -451 }, // kd_domino_idle_0009
    { 2, 2, 2, 302, 902, -101, -454 }, // kd_domino_idle_0010
    { 3, 2, 903, 281, 899, -95, -450 }, // kd_domino_idle_0011
    { 1, 1035, 2, 276, 905, -87, -458 }, // kd_domino_idle_0012
    { 1, 1035, 2, 276, 905, -87, -458 }, // kd_domino_idle_0012
    { 3, 1773, 2, 267, 893, -78, -448 }, // kd_domino_idle_0013
    { 5, 2, 892, 289, 887, -77, -454 }, // kd_domino_idle_0014
    { 6, 530, 2, 360, 874, -88, -450 }, // kd_domino_idle_0015
    { 6, 1157, 873, 320, 865, -80, -452 }, // kd_domino_idle_0016
    { 6, 1533, 867, 326, 860, -81, -452 }, // kd_domino_idle_0017
    { 7, 2, 862, 322, 855, -76, -452 }, // kd_domino_idle_0018
    { 6, 1211, 2, 320, 865, -75, -460 }, // kd_domino_idle_0002
    { 6, 1533, 2, 316, 863, -72, -451 }, // kd_domino_idle_0003
    { 6, 531, 878, 305, 874, -72, -452 }, // kd_domino_idle_0004
    { 4, 2, 897, 290, 893, -70, -454 }, // kd_domino_idle_0005
    { 3, 1196, 2, 277, 895, -80, -450 }, // kd_domino_idle_0006
    { 3, 345, 2, 286, 897, -87, -450 }, // kd_domino_idle_0007
    { 2, 1564, 2, 291, 900, -93, -451 }, // kd_domino_idle_0008
    { 2, 968, 905, 294, 901, -97, -451 }, // kd_domino_idle_0009
    { 2, 2, 2, 302, 902, -101, -454 }, // kd_domino_idle_0010
    { 3, 2, 903, 281, 899, -95, -450 }, // kd_domino_idle_0011
    { 1, 1035, 2, 276, 905, -87, -458 }, // kd_domino_idle_0012
    { 1, 1035, 2, 276, 905, -87, -458 }, // kd_domino_idle_0012
    { 3, 1773, 2, 267, 893, -78, -448 }, // kd_domino_idle_0013
    { 5, 2, 892, 289, 887, -77, -454 }, // kd_domino_idle_0014
    { 6, 530, 2, 360, 874, -88, -450 }, // kd_domino_idle_0015
    { 6, 1157, 873, 320, 865, -80, -452 }, // kd_domino_idle_0016
    { 6, 1533, 867, 326, 860, -81, -452 }, // kd_domino_idle_0017
    { 7, 2, 862, 322, 855, -76, -452 }, // kd_domino_idle_0018
    { 7, 583, 2, 323, 848, -74, -448 }, // kd_domino_idle_0001
    { 6, 1211, 2, 320, 865, -75, -460 }, // kd_domino_idle_0002
    { 6, 1533, 2, 316, 863, -72, -451 }, // kd_domino_idle_0003
    { 6, 531, 878, 305, 874, -72, -452 }, // kd_domino_idle_0004
    { 4, 2, 897, 290, 893, -70, -454 }, // kd_domino_idle_0005
    { 3, 1196, 2, 277, 895, -80, -450 }, // kd_domino_idle_0006
    { 3, 345, 2, 286, 897, -87, -450 }, // kd_domino_idle_0007
    { 2, 1564, 2, 291, 900, -93, -451 }, // kd_domino_idle_0008
    { 2, 968, 905, 294, 901, -97, -451 }, // kd_domino_idle_0009
    { 2, 2, 2, 302, 902, -101, -454 }, // kd_domino_idle_0010
    { 3, 2, 903, 281, 899, -95, -450 }, // kd_domino_idle_0011
    { 1, 1035, 2, 276, 905, -87, -458 }, // kd_domino_idle_0012
    { 3, 1773, 2, 267, 893, -78, -448 }, // kd_domino_idle_0013
    { 5, 2, 892, 289, 887, -77, -454 }, // kd_domino_idle_0014
    { 6, 530, 2, 360, 874, -88, -450 }, // kd_domino_idle_0015
    { 6, 1157, 873, 320, 865, -80, -452 }, // kd_domino_idle_0016
    { 6, 1533, 867, 326, 860, -81, -452 }, // kd_domino_idle_0017
    { 7, 2, 862, 322, 855, -76, -452 }, // kd_domino_idle_0018
    { 5, 1332, 2, 303, 881, -71, -458 }, // kd_domino_hat_lift_0001
    { 2, 1265, 2, 297, 900, -78, -458 }, // kd_domino_hat_lift_0002
    { 0, 1026, 914, 269, 910, -57, -460 }, // kd_domino_hat_lift_0003
    { 4, 564, 2, 265, 892, -62, -460 }, // kd_domino_hat_lift_0004
    { 4, 1398, 2, 260, 890, -57, -459 }, // kd_domino_hat_lift_0005
    { 4, 300, 2, 262, 893, -59, -461 }, // kd_domino_hat_lift_0006
    { 4, 1133, 895, 263, 891, -59, -459 }, // kd_domino_hat_lift_0007
    { 3, 633, 2, 263, 896, -59, -465 }, // kd_domino_hat_lift_0008
    { 4, 294, 897, 265, 893, -60, -458 }, // kd_domino_hat_lift_0009
    { 0, 1605, 913, 272, 909, -62, -462 }, // kd_domino_hat_lift_0010
    { 0, 315, 924, 351, 913, -119, -461 }, // kd_domino_hat_lift_0011
    { 1, 1343, 908, 387, 903, -144, -456 }, // kd_domino_hat_lift_0012
    { 0, 1077, 2, 406, 909, -155, -465 }, // kd_domino_hat_lift_0013
    { 0, 341, 2, 426, 910, -155, -467 }, // kd_domino_hat_lift_0014
    { 1, 623, 911, 408, 906, -156, -465 }, // kd_domino_hat_lift_0015
    { 1, 1313, 2, 411, 904, -157, -464 }, // kd_domino_hat_lift_0016
    { 1, 1313, 2, 411, 904, -157, -464 }, // kd_domino_hat_lift_0016
    { 1, 1313, 2, 411, 904, -157, -464 }, // kd_domino_hat_lift_0016
    { 1, 1313, 2, 411, 904, -157, -464 }, // kd_domino_hat_lift_0016
    { 1, 1313, 2, 411, 904, -157, -464 }, // kd_domino_hat_lift_0016
    { 1, 1313, 2, 411, 904, -157, -464 }, // kd_domino_hat_lift_0016
    { 2, 276, 906, 375, 901, -126, -460 }, // kd_domino_hat_lift_0017
    { 1, 315, 912, 306, 908, -87, -464 }, // kd_domino_hat_lift_0018
    { 1, 1732, 908, 297, 903, -92, -464 }, // kd_domino_hat_lift_0019
    { 2, 969, 2, 294, 901, -101, -461 }, // kd_domino_hat_lift_0020
    { 2, 1566, 904, 280, 900, -96, -458 }, // kd_domino_hat_lift_0021
    { 2, 2, 906, 272, 902, -91, -459 }, // kd_domino_hat_lift_0022
    { 3, 588, 901, 331, 896, -100, -459 }, // kd_domino_hat_lift_0023
    { 5, 293, 891, 289, 885, -85, -460 }, // kd_domino_hat_lift_0024
    { 6, 530, 2, 360, 874, -88, -450 }, // kd_domino_idle_0015
    { 6, 1157, 873, 320, 865, -80, -452 }, // kd_domino_idle_0016
    { 6, 1533, 867, 326, 860, -81, -452 }, // kd_domino_idle_0017
    { 7, 2, 862, 322, 855, -76, -452 }, // kd_domino_idle_0018
    { 7, 583, 2, 323, 848, -74, -448 }, // kd_domino_idle_0001
    { 6, 1211, 2, 320, 865, -75, -460 }, // kd_domino_idle_0002
    { 6, 1533, 2, 316, 863, -72, -451 }, // kd_domino_idle_0003
    { 6, 531, 878, 305, 874, -72, -452 }, // kd_domino_idle_0004
    { 4, 2, 897, 290, 893, -70, -454 }, // kd_domino_idle_0005
    { 3, 1196, 2, 277, 895, -80, -450 }, // kd_domino_idle_0006
    { 3, 345, 2, 286, 897, -87, -450 }, // kd_domino_idle_0007
    { 2, 1564, 2, 291, 900, -93, -451 }, // kd_domino_idle_0008
    { 2, 968, 905, 294, 901, -97, -451 }, // kd_domino_idle_0009
    { 2, 2, 2, 302, 902, -101, -454 }, // kd_domino_idle_0010
    { 2, 670, 2, 297, 901, -97, -451 }, // kd_domino_attack_0001
    { 1, 1726, 2, 302, 904, -100, -456 }, // kd_domino_attack_0002
    { 2, 670, 2, 297, 901, -97, -451 }, // kd_domino_attack_0001
    { 1, 1726, 2, 302, 904, -100, -456 }, // kd_domino_attack_0002
    { 2, 1264, 905, 300, 900, -104, -450 }, // kd_domino_attack_0003
    { 1, 1726, 2, 302, 904, -100, -456 }, // kd_domino_attack_0002
    { 2, 1264, 905, 300, 900, -104, -450 }, // kd_domino_attack_0003
    { 1, 364, 2, 307, 907, -113, -455 }, // kd_domino_attack_0004
    { 2, 1264, 905, 300, 900, -104, -450 }, // kd_domino_attack_0003
    { 1, 364, 2, 307, 907, -113, -455 }, // kd_domino_attack_0004
    { 3, 2, 2, 341, 899, -135, -451 }, // kd_domino_attack_0005
    { 1, 364, 2, 307, 907, -113, -455 }, // kd_domino_attack_0004
    { 0, 1485, 2, 344, 909, -102, -454 }, // kd_domino_attack_0006
    { 3, 2, 2, 341, 899, -135, -451 }, // kd_domino_attack_0005
    { 0, 1485, 2, 344, 909, -102, -454 }, // kd_domino_attack_0006
    { 1, 2, 2, 360, 908, -104, -452 }, // kd_domino_attack_0007
    { 1, 673, 2, 360, 905, -98, -451 }, // kd_domino_attack_0008
    { 2, 306, 2, 362, 901, -98, -450 }, // kd_domino_attack_0009
    { 2, 306, 2, 362, 901, -98, -450 }, // kd_domino_attack_0009
    { 2, 306, 2, 362, 901, -98, -450 }, // kd_domino_attack_0009
    { 2, 306, 2, 362, 901, -98, -450 }, // kd_domino_attack_0009
    { 2, 306, 2, 362, 901, -98, -450 }, // kd_domino_attack_0009
    { 2, 306, 2, 362, 901, -98, -450 }, // kd_domino_attack_0009
    { 2, 306, 2, 362, 901, -98, -450 }, // kd_domino_attack_0009
    { 2, 306, 2, 362, 901, -98, -450 }, // kd_domino_attack_0009
    { 2, 306, 2, 362, 901, -98, -450 }, // kd_domino_attack_0009
    { 2, 306, 2, 362, 901, -98, -450 }, // kd_domino_attack_0009
    { 0, 668, 914, 356, 910, -95, -451 }, // kd_domino_attack_0010
    { 0, 2, 2, 337, 920, -92, -450 }, // kd_domino_attack_0011
    { 4, 831, 2, 296, 891, -73, -448 }, // kd_domino_attack_0012
    { 5, 266, 2, 263, 887, -55, -452 }, // kd_domino_attack_0013
    { 6, 263, 2, 265, 877, -53, -446 }, // kd_domino_attack_0014
    { 6, 263, 2, 265, 877, -53, -446 }, // kd_domino_attack_0014
    { 5, 852, 888, 262, 884, -44, -450 }, // kd_domino_attack_0015
    { 4, 1660, 892, 275, 888, -45, -449 }, // kd_domino_attack_0016
    { 5, 1637, 2, 299, 879, -59, -452 }, // kd_domino_attack_0017
    { 6, 530, 2, 360, 874, -88, -450 }, // kd_domino_idle_0015
    { 6, 1157, 873, 320, 865, -80, -452 }, // kd_domino_idle_0016
    { 6, 1533, 867, 326, 860, -81, -452 }, // kd_domino_idle_0017
    { 7, 2, 862, 322, 855, -76, -452 }, // kd_domino_idle_0018
    { 7, 583, 2, 323, 848, -74, -448 }, // kd_domino_idle_0001
    { 6, 1211, 2, 320, 865, -75, -460 }, // kd_domino_idle_0002
    { 6, 1533, 2, 316, 863, -72, -451 }, // kd_domino_idle_0003
    { 4, 864, 895, 267, 891, -53, -453 }, // kd_domino_death_0001
    { 5, 531, 2, 271, 885, -62, -453 }, // kd_domino_death_0002
    { 5, 584, 889, 266, 885, -54, -451 }, // kd_domino_death_0003
    { 5, 531, 2, 271, 885, -62, -453 }, // kd_domino_death_0002
    { 5, 584, 889, 266, 885, -54, -451 }, // kd_domino_death_0003
    { 5, 804, 2, 264, 884, -56, -451 }, // kd_domino_death_0004
    { 5, 584, 889, 266, 885, -54, -451 }, // kd_domino_death_0003
    { 5, 804, 2, 264, 884, -56, -451 }, // kd_domino_death_0004
    { 4, 1129, 2, 267, 891, -53, -456 }, // kd_domino_death_0005
    { 5, 804, 2, 264, 884, -56, -451 }, // kd_domino_death_0004
    { 4, 1129, 2, 267, 891, -53, -456 }, // kd_domino_death_0005
    { 5, 804, 2, 264, 884, -56, -451 }, // kd_domino_death_0004
    { 4, 1129, 2, 267, 891, -53, -456 }, // kd_domino_death_0005
    { 4, 1129, 2, 267, 891, -53, -456 }, // kd_domino_death_0005
    { 6, 263, 881, 266, 875, -56, -451 }, // kd_domino_death_0006
    { 8, 2, 2, 281, 828, -56, -453 }, // kd_domino_death_0007
    { 7, 1589, 841, 306, 837, -67, -455 }, // kd_domino_death_0008
    { 7, 326, 855, 334, 848, -75, -459 }, // kd_domino_death_0009
    { 7, 662, 852, 370, 846, -79, -460 }, // kd_domino_death_0010
    { 7, 1034, 848, 350, 842, -82, -453 }, // kd_domino_death_0011
    { 7, 908, 2, 352, 844, -84, -458 }, // kd_domino_death_0012
    { 7, 1589, 2, 358, 837, -85, -452 }, // kd_domino_death_0013
    { 7, 1589, 2, 358, 837, -85, -452 }, // kd_domino_death_0013
    { 7, 1262, 2, 325, 841, -76, -461 }, // kd_domino_death_0014
    { 8, 2, 832, 284, 825, -54, -450 }, // kd_domino_death_0015
    { 7, 321, 2, 260, 851, -53, -452 }, // kd_domino_death_0016
    { 5, 2, 2, 262, 888, -51, -453 }, // kd_domino_death_0017
    { 5, 1070, 2, 260, 883, -53, -450 }, // kd_domino_death_0018
    { 4, 1660, 2, 278, 888, -68, -453 }, // kd_domino_death_0019
    { 4, 1398, 894, 258, 886, -53, -454 }, // kd_domino_death_0020
    { 5, 1637, 883, 261, 879, -51, -448 }, // kd_domino_death_0021
    { 5, 1116, 887, 256, 882, -51, -452 }, // kd_domino_death_0022
    { 6, 2, 2, 259, 879, -49, -450 }, // kd_domino_death_0023
    { 6, 2, 883, 259, 878, -52, -452 }, // kd_domino_death_0024
    { 5, 1374, 885, 261, 879, -51, -452 }, // kd_domino_death_0025
    { 6, 263, 881, 266, 875, -56, -451 }, // kd_domino_death_0006
    { 8, 2, 2, 281, 828, -56, -453 }, // kd_domino_death_0007
    { 7, 1589, 841, 306, 837, -67, -455 }, // kd_domino_death_0008
    { 7, 326, 855, 334, 848, -75, -459 }, // kd_domino_death_0009
    { 7, 662, 852, 370, 846, -79, -460 }, // kd_domino_death_0010
    { 7, 1034, 848, 350, 842, -82, -453 }, // kd_domino_death_0011
    { 7, 908, 2, 352, 844, -84, -458 }, // kd_domino_death_0012
    { 7, 1589, 2, 358, 837, -85, -452 }, // kd_domino_death_0013
    { 7, 1589, 2, 358, 837, -85, -452 }, // kd_domino_death_0013
    { 7, 1262, 2, 325, 841, -76, -461 }, // kd_domino_death_0014
    { 7, 1262, 2, 325, 841, -76, -461 }, // kd_domino_death_0014
    { 8, 2, 832, 284, 825, -54, -450 }, // kd_domino_death_0015
    { 7, 321, 2, 260, 851, -53, -452 }, // kd_domino_death_0016
    { 5, 2, 2, 262, 888, -51, -453 }, // kd_domino_death_0017
    { 5, 1070, 2, 260, 883, -53, -450 }, // kd_domino_death_0018
    { 4, 1660, 2, 278, 888, -68, -453 }, // kd_domino_death_0019
    { 4, 1398, 894, 258, 886, -53, -454 }, // kd_domino_death_0020
    { 5, 1637, 883, 261, 879, -51, -448 }, // kd_domino_death_0021
    { 5, 1116, 887, 256, 882, -51, -452 }, // kd_domino_death_0022
    { 6, 2, 2, 259, 879, -49, -450 }, // kd_domino_death_0023
    { 6, 2, 883, 259, 878, -52, -452 }, // kd_domino_death_0024
    { 5, 1374, 885, 261, 879, -51, -452 }, // kd_domino_death_0025
    { 5, 1374, 885, 261, 879, -51, -452 }, // kd_domino_death_0025
    { 5, 1374, 885, 261, 879, -51, -452 }, // kd_domino_death_0025
    { 2, 2, 1810, 159, 138, -83, -36 }, // kd_domino_bird_fly_0001
    { 2, 1848, 1274, 175, 135, -89, -34 }, // kd_domino_bird_fly_0002
    { 1, 844, 1819, 195, 138, -97, -35 }, // kd_domino_bird_fly_0003
    { 1, 1238, 1816, 192, 150, -100, -42 }, // kd_domino_bird_fly_0004
    { 2, 1857, 633, 180, 140, -89, -35 }, // kd_domino_bird_fly_0005
    { 1, 225, 1822, 208, 135, -105, -31 }, // kd_domino_bird_fly_0006
    { 2, 774, 1808, 158, 153, -81, -52 }, // kd_domino_bird_fly_0007
    { 0, 1879, 1605, 156, 165, -82, -62 }, // kd_domino_bird_fly_0008
    { 0, 1893, 597, 136, 213, -80, -109 }, // kd_domino_bird_fly_0009
    { 0, 1893, 381, 138, 214, -86, -111 }, // kd_domino_bird_fly_0010
    { 0, 1893, 164, 147, 215, -88, -109 }, // kd_domino_bird_fly_0011
    { 0, 1893, 597, 136, 213, -80, -109 }, // kd_domino_bird_fly_0009
    { 0, 1893, 381, 138, 214, -86, -111 }, // kd_domino_bird_fly_0010
    { 0, 1893, 164, 147, 215, -88, -109 }, // kd_domino_bird_fly_0011
    { 0, 1893, 597, 136, 213, -80, -109 }, // kd_domino_bird_fly_0009
    { 0, 1893, 381, 138, 214, -86, -111 }, // kd_domino_bird_fly_0010
    { 0, 1893, 164, 147, 215, -88, -109 }, // kd_domino_bird_fly_0011
    { 0, 1893, 597, 136, 213, -80, -109 }, // kd_domino_bird_fly_0009
    { 0, 1893, 381, 138, 214, -86, -111 }, // kd_domino_bird_fly_0010
    { 0, 1893, 164, 147, 215, -88, -109 }, // kd_domino_bird_fly_0011
    { 2, 1848, 1804, 156, 165, -76, -62 }, // kd_domino_bird_fly_0012
    { 2, 934, 1808, 158, 153, -79, -52 }, // kd_domino_bird_fly_0013
    { 1, 435, 1822, 208, 135, -105, -31 }, // kd_domino_bird_fly_0014
    { 2, 1857, 775, 179, 140, -93, -35 }, // kd_domino_bird_fly_0015
    { 1, 1432, 1813, 191, 150, -94, -42 }, // kd_domino_bird_fly_0016
    { 1, 1041, 1816, 195, 138, -100, -35 }, // kd_domino_bird_fly_0017
    { 2, 1848, 1411, 175, 135, -89, -34 }, // kd_domino_bird_fly_0018
    { 2, 613, 1809, 159, 138, -78, -36 }, // kd_domino_bird_fly_0019
    { 0, 1432, 1824, 234, 146, -107, -61 }, // kd_domino_bird_death_0001
    { 0, 2, 1951, 349, 58, -182, -25 }, // kd_domino_bird_death_0002
    { 0, 353, 1951, 336, 60, -169, -24 }, // kd_domino_bird_death_0003
    { 0, 2, 1841, 362, 108, -186, -34 }, // kd_domino_bird_death_0004
    { 0, 2, 1841, 362, 108, -186, -34 }, // kd_domino_bird_death_0004
    { 3, 1127, 1802, 122, 129, -60, -63 }, // kd_domino_gem_spin_blue_0001
    { 3, 1816, 1406, 123, 130, -60, -64 }, // kd_domino_gem_spin_blue_0002
    { 3, 1816, 1538, 123, 130, -59, -64 }, // kd_domino_gem_spin_blue_0003
    { 3, 1816, 1670, 123, 130, -60, -64 }, // kd_domino_gem_spin_blue_0004
    { 3, 2, 1804, 123, 130, -61, -63 }, // kd_domino_gem_spin_blue_0005
    { 3, 1816, 1010, 124, 130, -61, -63 }, // kd_domino_gem_spin_blue_0006
    { 3, 1499, 1802, 121, 129, -59, -63 }, // kd_domino_gem_spin_blue_0007
    { 3, 1868, 1802, 123, 128, -61, -63 }, // kd_domino_gem_spin_blue_0008
    { 3, 1251, 1802, 122, 129, -60, -63 }, // kd_domino_gem_spin_orange_0001
    { 3, 127, 1804, 123, 130, -60, -64 }, // kd_domino_gem_spin_orange_0002
    { 3, 252, 1804, 123, 130, -59, -64 }, // kd_domino_gem_spin_orange_0003
    { 3, 377, 1803, 123, 130, -60, -64 }, // kd_domino_gem_spin_orange_0004
    { 3, 502, 1803, 123, 130, -61, -63 }, // kd_domino_gem_spin_orange_0005
    { 3, 1816, 1142, 124, 130, -61, -63 }, // kd_domino_gem_spin_orange_0006
    { 3, 1622, 1792, 121, 129, -59, -63 }, // kd_domino_gem_spin_orange_0007
    { 4, 2, 1792, 123, 128, -61, -63 }, // kd_domino_gem_spin_orange_0008
    { 3, 1375, 1802, 122, 129, -60, -63 }, // kd_domino_gem_spin_pink_0001
    { 3, 627, 1802, 123, 130, -60, -64 }, // kd_domino_gem_spin_pink_0002
    { 3, 752, 1802, 123, 130, -59, -64 }, // kd_domino_gem_spin_pink_0003
    { 3, 877, 1802, 123, 130, -60, -64 }, // kd_domino_gem_spin_pink_0004
    { 3, 1002, 1802, 123, 130, -61, -63 }, // kd_domino_gem_spin_pink_0005
    { 3, 1816, 1274, 124, 130, -61, -63 }, // kd_domino_gem_spin_pink_0006
    { 3, 1745, 1802, 121, 129, -59, -63 }, // kd_domino_gem_spin_pink_0007
    { 4, 127, 1792, 123, 128, -61, -63 }, // kd_domino_gem_spin_pink_0008
    { 0, 688, 1826, 1, 1, 0, 0 }, // (vacio)
    { 0, 821, 1969, 91, 70, -45, -31 }, // kd_domino_gem_motion_lines_0001
    { 0, 1577, 1972, 84, 73, -42, -39 }, // kd_domino_gem_motion_lines_0002
    { 1, 1230, 1968, 85, 76, -41, -33 }, // kd_domino_gem_motion_lines_0003
    { 0, 688, 1826, 1, 1, 0, 0 }, // (vacio)
    { 0, 688, 1826, 1, 1, 0, 0 }, // (vacio)
    { 0, 688, 1826, 1, 1, 0, 0 }, // (vacio)
    { 0, 688, 1826, 1, 1, 0, 0 }, // (vacio)
    { 0, 691, 1969, 128, 77, -70, -23 }, // kd_domino_gem_hit_fx_a_0001
    { 2, 1094, 1808, 157, 116, -80, -62 }, // kd_domino_gem_hit_fx_a_0002
    { 1, 645, 1819, 197, 122, -98, -80 }, // kd_domino_gem_hit_fx_a_0003
    { 0, 1831, 2, 215, 160, -109, -113 }, // kd_domino_gem_hit_fx_a_0004
    { 0, 1668, 1824, 223, 167, -110, -135 }, // kd_domino_gem_hit_fx_a_0005
    { 0, 1191, 1826, 239, 151, -119, -160 }, // kd_domino_gem_hit_fx_a_0006
    { 0, 943, 1826, 246, 152, -122, -171 }, // kd_domino_gem_hit_fx_a_0007
    { 0, 691, 1826, 250, 141, -123, -179 }, // kd_domino_gem_hit_fx_a_0008
    { 0, 1432, 1972, 143, 73, -78, -24 }, // kd_domino_gem_hit_fx_b_0001
    { 0, 1893, 1936, 124, 110, -77, -62 }, // kd_domino_gem_hit_fx_b_0002
    { 2, 1253, 1808, 156, 126, -92, -92 }, // kd_domino_gem_hit_fx_b_0003
    { 2, 1848, 1548, 174, 132, -100, -115 }, // kd_domino_gem_hit_fx_b_0004
    { 2, 1857, 508, 182, 123, -105, -119 }, // kd_domino_gem_hit_fx_b_0005
    { 1, 1625, 1933, 187, 113, -108, -125 }, // kd_domino_gem_hit_fx_b_0006
    { 0, 556, 1839, 130, 74, -71, -24 }, // kd_domino_gem_hit_fx_c_0001
    { 1, 834, 1959, 102, 85, -61, -37 }, // kd_domino_gem_hit_fx_c_0002
    { 3, 1816, 897, 132, 111, -76, -73 }, // kd_domino_gem_hit_fx_c_0003
    { 2, 1094, 1926, 151, 120, -87, -100 }, // kd_domino_gem_hit_fx_c_0004
    { 2, 1848, 1682, 172, 120, -101, -114 }, // kd_domino_gem_hit_fx_c_0005
    { 1, 1625, 1813, 188, 118, -109, -122 }, // kd_domino_gem_hit_fx_c_0006
    { 0, 1831, 812, 190, 98, -109, -126 }, // kd_domino_gem_hit_fx_c_0007
    { 1, 1317, 1968, 68, 72, -15, -45 }, // xs_explosion_light_0001
    { 4, 252, 1792, 116, 127, -41, -69 }, // xs_explosion_light_0002
    { 2, 1693, 1806, 126, 141, -47, -74 }, // xs_explosion_light_0003
    { 2, 1558, 1807, 133, 152, -47, -79 }, // xs_explosion_light_0004
    { 2, 1411, 1807, 145, 155, -56, -83 }, // xs_explosion_light_0005
    { 0, 1893, 1772, 149, 162, -55, -84 }, // xs_explosion_light_0006
    { 0, 1893, 1262, 152, 170, -59, -90 }, // xs_explosion_light_0007
    { 0, 1879, 1088, 161, 172, -65, -94 }, // xs_explosion_light_0008
    { 0, 1879, 1434, 157, 169, -60, -92 }, // xs_explosion_light_0009
    { 0, 1879, 912, 165, 174, -63, -93 }, // xs_explosion_light_0010
    { 2, 1848, 1096, 172, 176, -70, -98 }, // xs_explosion_light_0011
    { 2, 1848, 917, 171, 177, -67, -97 }, // xs_explosion_light_0012
    { 2, 1857, 2, 171, 183, -65, -100 }, // xs_explosion_light_0013
    { 2, 1857, 324, 175, 182, -71, -103 }, // xs_explosion_light_0014
    { 0, 688, 1826, 1, 1, 0, 0 }, // (vacio)
    { 2, 276, 1809, 335, 237, -156, -112 }, // kd_domino_bird_death_explode_0001
    { 5, 1116, 1771, 337, 275, -160, -136 }, // kd_domino_bird_death_explode_0002
    { 7, 2, 1719, 348, 299, -167, -146 }, // kd_domino_bird_death_explode_0003
    { 7, 695, 1700, 339, 311, -162, -151 }, // kd_domino_bird_death_explode_0004
    { 7, 1374, 1692, 336, 304, -160, -155 }, // kd_domino_bird_death_explode_0005
    { 7, 352, 1705, 341, 308, -169, -159 }, // kd_domino_bird_death_explode_0006
    { 6, 1479, 1729, 352, 313, -184, -162 }, // kd_domino_bird_death_explode_0007
    { 7, 1036, 1692, 336, 315, -168, -159 }, // kd_domino_bird_death_explode_0008
    { 8, 2, 1659, 323, 322, -171, -165 }, // kd_domino_bird_death_explode_0009
    { 7, 1712, 1680, 310, 328, -168, -168 }, // kd_domino_bird_death_explode_0010
    { 0, 688, 1826, 1, 1, 0, 0 }, // (vacio)
    { 4, 1940, 2, 105, 119, -98, -62 }, // kd_domino_spikes_floor_one_a_boil_0001
    { 3, 1942, 1010, 102, 121, -97, -63 }, // kd_domino_spikes_floor_one_a_boil_0002
    { 4, 1940, 364, 103, 118, -97, -61 }, // kd_domino_spikes_floor_one_a_boil_0003
    { 3, 1941, 1500, 100, 120, -95, -63 }, // kd_domino_spikes_floor_two_a_boil_0001
    { 3, 1622, 1923, 103, 122, -98, -64 }, // kd_domino_spikes_floor_two_a_boil_0002
    { 3, 1942, 1378, 101, 120, -98, -64 }, // kd_domino_spikes_floor_two_a_boil_0003
    { 3, 1942, 1133, 99, 121, -45, -62 }, // kd_domino_spikes_floor_one_b_boil_0001
    { 3, 1941, 1622, 99, 120, -46, -61 }, // kd_domino_spikes_floor_one_b_boil_0002
    { 4, 125, 1922, 100, 119, -46, -61 }, // kd_domino_spikes_floor_one_b_boil_0003
    { 3, 1942, 1133, 99, 121, -45, -62 }, // kd_domino_spikes_floor_one_b_boil_0001
    { 3, 1941, 1622, 99, 120, -46, -61 }, // kd_domino_spikes_floor_one_b_boil_0002
    { 4, 125, 1922, 100, 119, -46, -61 }, // kd_domino_spikes_floor_one_b_boil_0003
    { 4, 1940, 244, 104, 118, 2, -60 }, // kd_domino_spikes_floor_one_c_boil_0001
    { 4, 1940, 123, 102, 119, 1, -60 }, // kd_domino_spikes_floor_one_c_boil_0002
    { 3, 1942, 1256, 104, 120, 1, -61 }, // kd_domino_spikes_floor_one_c_boil_0003
    { 4, 1940, 484, 103, 118, 3, -61 }, // kd_domino_spikes_floor_two_c_boil_0001
    { 2, 163, 1810, 105, 123, 1, -65 }, // kd_domino_spikes_floor_two_c_boil_0002
    { 4, 1940, 604, 103, 118, 0, -61 }, // kd_domino_spikes_floor_two_c_boil_0003
    { 4, 2, 1922, 121, 121, -99, -62 }, // kd_domino_spikes_floor_melt_0001
    { 4, 1940, 724, 104, 116, -98, -58 }, // kd_domino_spikes_floor_melt_0002
    { 3, 1868, 1932, 104, 114, -98, -55 }, // kd_domino_spikes_floor_melt_0003
    { 3, 1868, 1932, 104, 114, -98, -55 }, // kd_domino_spikes_floor_melt_0003
    { 2, 1247, 1936, 104, 107, -98, -47 }, // kd_domino_spikes_floor_melt_0004
    { 2, 1857, 187, 183, 135, -100, -75 }, // kd_domino_spikes_floor_melt_0005
    { 3, 216, 1936, 104, 101, -99, -41 }, // kd_domino_spikes_floor_melt_0006
    { 3, 109, 1936, 105, 101, -100, -40 }, // kd_domino_spikes_floor_melt_0007
    { 3, 2, 1936, 105, 103, -100, -41 }, // kd_domino_spikes_floor_melt_0008
    { 2, 163, 1935, 105, 104, -101, -42 }, // kd_domino_spikes_floor_melt_0009
    { 0, 2, 2013, 36, 22, -18, -15 }, // kd_domino_indented_dots_0001
    { 1, 1815, 1813, 186, 88, -94, -47 }, // kd_domino_indented_dots_0002
    { 0, 366, 1839, 188, 88, -94, -47 }, // kd_domino_indented_dots_0003
    { 1, 645, 1943, 187, 91, -95, -49 }, // kd_domino_indented_dots_0004
    { 1, 1041, 1956, 187, 89, -95, -48 }, // kd_domino_indented_dots_0005
    { 1, 1814, 1933, 187, 88, -95, -49 }, // kd_domino_indented_dots_0006
    { 1, 2, 1822, 221, 219, -112, -111 }, // death_card_mugshot_domino
};
enum Group { Actors, GROUPS };
static constexpr int group_first[] = {0};
static constexpr int group_count[] = {9};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
}
// tools/pack_dice_domino_atlas.py
namespace dice_domino_bg {
constexpr int pages = 3;
enum Clip { White, Far, Mid, Close, Cog4, Cog3, Casing, Cog2, Cog1, Under, Teeth, Floor, WallShadow, FloorShadow, Back1, Tube1, Top1, Back2, Tube2, Top2, Wall, BackWall, Tile4, Tile5, GearSmall, GearMid, GearBig, Wheel, Tile1, Tile2, Tile3, Vignette };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // White
    {1, 1, 12.00000f, true}, // Far
    {2, 1, 12.00000f, true}, // Mid
    {3, 1, 12.00000f, true}, // Close
    {4, 1, 12.00000f, true}, // Cog4
    {5, 1, 12.00000f, true}, // Cog3
    {6, 1, 12.00000f, true}, // Casing
    {7, 1, 12.00000f, true}, // Cog2
    {8, 1, 12.00000f, true}, // Cog1
    {9, 1, 12.00000f, true}, // Under
    {10, 1, 12.00000f, true}, // Teeth
    {11, 1, 12.00000f, true}, // Floor
    {12, 1, 12.00000f, true}, // WallShadow
    {13, 1, 12.00000f, true}, // FloorShadow
    {14, 1, 12.00000f, true}, // Back1
    {15, 1, 12.00000f, true}, // Tube1
    {16, 1, 12.00000f, true}, // Top1
    {17, 1, 12.00000f, true}, // Back2
    {18, 1, 12.00000f, true}, // Tube2
    {19, 1, 12.00000f, true}, // Top2
    {20, 1, 12.00000f, true}, // Wall
    {21, 3, 12.00000f, true}, // BackWall
    {24, 1, 12.00000f, true}, // Tile4
    {25, 1, 12.00000f, true}, // Tile5
    {26, 1, 12.00000f, true}, // GearSmall
    {27, 1, 12.00000f, true}, // GearMid
    {28, 1, 12.00000f, true}, // GearBig
    {29, 1, 12.00000f, true}, // Wheel
    {30, 1, 12.00000f, true}, // Tile1
    {31, 1, 12.00000f, true}, // Tile2
    {32, 1, 12.00000f, true}, // Tile3
    {33, 1, 12.00000f, true}, // Vignette
};
static constexpr SpriteFrame frames[] = {
    { 0, 2, 50, 1412, 865, -706, -432 }, // kd_domino_bg_white_background
    { 2, 3, 3, 1038, 714, -519, -357 }, // Far
    { 1, 3, 818, 1260, 809, -630, -404 }, // Mid
    { 1, 3, 3, 1391, 811, -696, -406 }, // Close
    { 0, 2, 1949, 93, 90, -46, -45 }, // kd_domino_mg_gear_004
    { 0, 1606, 1305, 149, 148, -74, -74 }, // kd_domino_mg_gear_003
    { 1, 290, 1910, 134, 135, -67, -67 }, // kd_domino_mg_gear_002_casing
    { 0, 1644, 924, 113, 120, -57, -65 }, // kd_domino_mg_gear_002
    { 1, 290, 1750, 160, 158, -80, -79 }, // kd_domino_mg_gear_001
    { 0, 2, 2, 1956, 46, -978, -23 }, // kd_domino_mg_floor_undercarriage
    { 0, 3, 1765, 972, 41, -486, -20 }, // Teeth
    { 0, 3, 1810, 936, 136, -468, -68 }, // Floor
    { 1, 2, 1630, 798, 118, -404, -48 }, // kd_domino_mg_floor_wall_shadow
    { 0, 942, 1809, 831, 192, -410, -98 }, // kd_domino_mg_floor_shadow
    { 0, 1698, 570, 68, 170, -34, -85 }, // kd_domino_mg_hydraulic_1_back
    { 0, 1400, 1558, 556, 169, -278, -84 }, // kd_domino_mg_hydraulic_1_tube
    { 1, 2, 1750, 136, 182, -68, -91 }, // kd_domino_mg_hydraulic_1_top
    { 0, 1698, 396, 52, 172, -26, -86 }, // kd_domino_mg_hydraulic_2_back
    { 0, 1400, 1457, 557, 99, -278, -50 }, // kd_domino_mg_hydraulic_2_tube
    { 1, 140, 1750, 148, 180, -74, -90 }, // kd_domino_mg_hydraulic_2_top
    { 0, 1775, 50, 147, 715, -74, -358 }, // kd_domino_mg_wall
    { 0, 1775, 767, 102, 688, -45, -347 }, // kd_domino_spikes_backwall_boil_0001
    { 0, 1924, 741, 98, 689, -44, -347 }, // kd_domino_spikes_backwall_boil_0002
    { 0, 1924, 50, 99, 689, -43, -347 }, // kd_domino_spikes_backwall_boil_0003
    { 0, 1640, 1067, 130, 236, -65, -118 }, // kd_domino_fg-domino-004
    { 0, 1400, 1067, 238, 130, -119, -65 }, // kd_domino_fg-domino-005
    { 0, 1400, 1199, 204, 206, -102, -103 }, // kd_domino_fg_gear_small
    { 0, 1416, 396, 280, 282, -140, -141 }, // kd_domino_fg_gear_med
    { 0, 1416, 50, 347, 344, -174, -172 }, // kd_domino_fg_gear_big
    { 0, 1775, 1729, 257, 257, -128, -128 }, // kd_domino_fg_wheel
    { 0, 1555, 680, 134, 242, -67, -121 }, // kd_domino_fg-domino-001
    { 0, 1400, 931, 242, 134, -121, -67 }, // kd_domino_fg-domino-002
    { 0, 1416, 680, 137, 249, -68, -124 }, // kd_domino_fg-domino-003
    { 0, 2, 917, 1396, 845, -698, -422 }, // kd_domino_vignette
};
enum Group { Scenery, GROUPS };
static constexpr int group_first[] = {0};
static constexpr int group_count[] = {3};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
struct Key { float t, v, in, out; };
struct Track { uint8_t first, count; };
enum Curve { MidX, WallX, WallShadowX, HydraulicX, Tube1X, Back1X, Top1X, Tube2X, Tile1X, Tile2Y, Tile3Y, Tile4X, Tile5Y, TurnLeft, TurnRight };
static constexpr Key keys[] = {
    {0.0000f, -425.0000f, 0.0000f, -15.0000f},
    {2.0000f, -455.0000f, -0.0000f, -0.0000f},
    {2.6667f, -445.0000f, -0.0000f, -0.0000f},
    {3.0000f, -450.0000f, -3.1000f, -3.1000f},
    {5.5000f, -428.0000f, 5.4000f, 5.4000f},
    {7.0000f, -425.0000f, 2.0000f, 0.0000f},
    {0.0000f, -130.8605f, 0.0000f, 17.4302f},
    {2.0000f, -96.0000f, 5.2291f, 5.2291f},
    {7.0000f, -130.8605f, -6.9721f, 0.0000f},
    {0.0000f, -417.0000f, 0.0000f, 30.5000f},
    {2.0000f, -356.0000f, 16.2500f, 16.2500f},
    {3.0000f, -354.0000f, -6.8750f, -6.8750f},
    {7.0000f, -417.0000f, -15.7500f, 0.0000f},
    {0.0000f, -2.5525f, 0.0000f, 10.2763f},
    {2.0000f, 18.0000f, 3.9953f, 3.9953f},
    {5.5000f, 10.0000f, -5.3270f, -5.3270f},
    {7.0000f, -2.5525f, -8.3683f, 0.0000f},
    {0.0000f, -442.0000f, 0.0000f, 23.5000f},
    {2.0000f, -395.0000f, 7.0500f, 7.0500f},
    {7.0000f, -442.0000f, -9.4000f, 0.0000f},
    {0.0000f, -205.6000f, 0.0000f, 4.3000f},
    {2.0000f, -197.0000f, -6.8500f, -6.8500f},
    {2.5000f, -206.0000f, 0.0000f, 0.0000f},
    {3.0000f, -197.0000f, 7.9250f, 7.9250f},
    {7.0000f, -205.6000f, -2.1500f, 0.0000f},
    {0.0000f, -264.0000f, 0.0000f, 4.5000f},
    {2.0000f, -255.0000f, -6.7500f, -6.7500f},
    {2.5000f, -264.0000f, 0.0000f, 0.0000f},
    {3.0000f, -255.0000f, 7.8750f, 7.8750f},
    {7.0000f, -264.0000f, -2.2500f, 0.0000f},
    {0.0000f, -404.0000f, 0.0000f, 23.5000f},
    {2.0000f, -357.0000f, 11.7500f, 11.7500f},
    {3.0000f, -357.0000f, -5.8750f, -5.8750f},
    {7.0000f, -404.0000f, -11.7500f, 0.0000f},
    {0.0000f, -509.0000f, 0.0000f, 14.6667f},
    {1.5000f, -487.0000f, 0.0000f, 0.0000f},
    {3.0000f, -509.0000f, -14.6667f, 0.0000f},
    {0.0000f, -365.0000f, 0.0000f, 30.6667f},
    {1.5000f, -319.0000f, -0.0000f, 0.0000f},
    {3.0000f, -365.0000f, -30.6667f, 0.0000f},
    {0.0000f, -274.0000f, 0.0000f, -12.6667f},
    {1.5000f, -293.0000f, -0.0000f, 0.0000f},
    {3.0000f, -274.0000f, 12.6667f, 0.0000f},
    {0.0000f, -322.0000f, 0.0000f, -3.3333f},
    {1.5000f, -327.0000f, 0.0000f, 0.0000f},
    {3.0000f, -322.0000f, 3.3333f, 0.0000f},
    {0.0000f, -319.0000f, 0.0000f, 4.9333f},
    {1.5000f, -311.6000f, -0.0000f, 0.0000f},
    {3.0000f, -319.0000f, -4.9333f, 0.0000f},
    {0.0000f, 0.0000f, 0.0000f, 120.0000f},
    {1.5000f, 180.0000f, 119.6667f, 119.6667f},
    {3.0000f, 359.0001f, 119.3334f, 0.0000f},
    {0.0000f, 359.0001f, 0.0000f, -119.3333f},
    {1.5000f, 180.0000f, -119.6667f, -119.6667f},
    {3.0000f, 0.0000f, -120.0001f, 0.0000f},
};
static constexpr Track curves[] = {{0, 6}, {6, 3}, {9, 4}, {13, 4}, {17, 3}, {20, 5}, {25, 5}, {30, 4}, {34, 3}, {37, 3}, {40, 3}, {43, 3}, {46, 3}, {49, 3}, {52, 3}};
}
