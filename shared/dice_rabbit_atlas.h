#pragma once
#include "atlas_types.h"
// tools/pack_dice_rabbit_atlas.py
namespace dice_rabbit_art {
constexpr int pages = 9;
enum Clip { Intro, IntroContinue, IdleStart, Idle, AttackStart, Attack, AttackEnd, Death, HandContinue, HandIdle, HatBack, HatFront, Platform, OrbBlue, OrbGold, Dust, Spade, SpadeFly, Clover, CloverFly, Diamond, DiamondFly, Heart, HeartFly, Portrait };
static constexpr SpriteAnimDef clips[] = {
    {0, 3, 24.00000f, true}, // Intro
    {3, 32, 24.00000f, false}, // IntroContinue
    {35, 22, 24.00000f, true}, // IdleStart
    {57, 22, 24.00000f, true}, // Idle
    {79, 20, 24.00000f, true}, // AttackStart
    {99, 8, 24.00000f, true}, // Attack
    {107, 18, 24.00000f, true}, // AttackEnd
    {125, 74, 24.00000f, true}, // Death
    {199, 32, 24.00000f, false}, // HandContinue
    {231, 22, 24.00000f, true}, // HandIdle
    {253, 3, 24.00000f, true}, // HatBack
    {256, 3, 24.00000f, true}, // HatFront
    {259, 3, 12.00000f, false}, // Platform
    {262, 49, 24.00000f, true}, // OrbBlue
    {311, 20, 24.00000f, true}, // OrbGold
    {331, 18, 24.00000f, false}, // Dust
    {349, 16, 24.00000f, true}, // Spade
    {365, 6, 24.00000f, true}, // SpadeFly
    {371, 16, 24.00000f, true}, // Clover
    {387, 6, 24.00000f, true}, // CloverFly
    {393, 16, 24.00000f, true}, // Diamond
    {409, 6, 24.00000f, true}, // DiamondFly
    {415, 16, 24.00000f, true}, // Heart
    {431, 6, 24.00000f, true}, // HeartFly
    {437, 1, 12.00000f, true}, // Portrait
};
static constexpr SpriteFrame frames[] = {
    { 8, 901, 740, 496, 389, -217, -471 }, // kingdice_rabbit_intro_0001
    { 1, 2, 1449, 683, 546, -399, -494 }, // kingdice_rabbit_intro_0002
    { 8, 2, 958, 500, 323, -219, -403 }, // kingdice_rabbit_intro_0003
    { 8, 1136, 2, 539, 416, -237, -493 }, // kingdice_rabbit_intro_0004
    { 8, 1136, 420, 534, 318, -256, -384 }, // kingdice_rabbit_intro_0005
    { 7, 1421, 603, 585, 448, -293, -477 }, // kingdice_rabbit_intro_0006
    { 8, 2, 2, 566, 397, -319, -385 }, // kingdice_rabbit_intro_0007
    { 8, 570, 2, 564, 475, -341, -413 }, // kingdice_rabbit_intro_0008
    { 8, 2, 401, 511, 555, -368, -402 }, // kingdice_rabbit_intro_0009
    { 2, 2, 1434, 439, 612, -392, -414 }, // kingdice_rabbit_intro_0010
    { 6, 1450, 2, 421, 663, -392, -403 }, // kingdice_rabbit_intro_0011
    { 4, 1662, 2, 371, 688, -353, -419 }, // kingdice_rabbit_intro_0012
    { 2, 1128, 2, 324, 712, -313, -399 }, // kingdice_rabbit_intro_0013
    { 3, 1713, 2, 237, 686, -227, -396 }, // kingdice_rabbit_intro_0014
    { 2, 489, 717, 234, 713, -227, -415 }, // kingdice_rabbit_intro_0015
    { 3, 866, 708, 233, 684, -227, -396 }, // kingdice_rabbit_intro_0016
    { 2, 1166, 716, 234, 688, -230, -400 }, // kingdice_rabbit_intro_0017
    { 2, 2, 2, 230, 715, -227, -411 }, // kingdice_rabbit_intro_0018
    { 4, 931, 2, 374, 693, -262, -399 }, // kingdice_rabbit_intro_0019
    { 4, 481, 2, 448, 697, -280, -432 }, // kingdice_rabbit_intro_0020
    { 3, 2, 1420, 706, 623, -288, -365 }, // kingdice_rabbit_intro_0021
    { 0, 2, 503, 787, 658, -330, -381 }, // kingdice_rabbit_intro_0022
    { 0, 2, 2, 823, 499, -320, -271 }, // kingdice_rabbit_intro_0023
    { 1, 2, 2, 760, 544, -319, -275 }, // kingdice_rabbit_intro_0024
    { 1, 764, 2, 755, 531, -327, -259 }, // kingdice_rabbit_intro_0026
    { 0, 2, 1163, 775, 518, -331, -251 }, // kingdice_rabbit_intro_0027
    { 0, 779, 1163, 766, 528, -325, -253 }, // kingdice_rabbit_intro_0028
    { 1, 764, 535, 745, 514, -313, -249 }, // kingdice_rabbit_intro_0029
    { 0, 827, 2, 790, 540, -367, -257 }, // kingdice_rabbit_intro_0030
    { 1, 2, 904, 741, 543, -303, -253 }, // kingdice_rabbit_intro_0031
    { 6, 1731, 1313, 278, 438, -302, -182 }, // kingdice_rabbit_intro_0032
    { 8, 892, 1131, 380, 416, -379, -161 }, // kingdice_rabbit_intro_0033
    { 8, 459, 1457, 431, 438, -389, -185 }, // kingdice_rabbit_intro_0034
    { 8, 2, 1283, 455, 461, -395, -212 }, // kingdice_rabbit_intro_0035
    { 8, 2, 1283, 455, 461, -395, -212 }, // kingdice_rabbit_intro_0035
    { 1, 1511, 721, 486, 715, -424, -236 }, // kingdice_rabbit_idle_0001
    { 1, 1511, 721, 486, 715, -424, -236 }, // kingdice_rabbit_idle_0001
    { 2, 234, 2, 475, 713, -415, -233 }, // kingdice_rabbit_idle_0002
    { 3, 1208, 2, 503, 703, -425, -223 }, // kingdice_rabbit_idle_0003
    { 1, 745, 1051, 555, 729, -487, -232 }, // kingdice_rabbit_idle_0004
    { 4, 2, 705, 517, 700, -444, -219 }, // kingdice_rabbit_idle_0005
    { 5, 2, 2, 572, 687, -499, -209 }, // kingdice_rabbit_idle_0006
    { 5, 2, 1379, 565, 665, -502, -182 }, // kingdice_rabbit_idle_0007
    { 7, 432, 644, 540, 611, -486, -132 }, // kingdice_rabbit_idle_0008
    { 1, 1302, 1438, 536, 602, -490, -124 }, // kingdice_rabbit_idle_0009
    { 7, 1421, 2, 535, 599, -494, -124 }, // kingdice_rabbit_idle_0010
    { 7, 910, 2, 509, 602, -470, -124 }, // kingdice_rabbit_idle_0011
    { 7, 910, 2, 509, 602, -470, -124 }, // kingdice_rabbit_idle_0011
    { 7, 2, 1291, 500, 613, -461, -134 }, // kingdice_rabbit_idle_0012
    { 2, 725, 1426, 514, 616, -469, -141 }, // kingdice_rabbit_idle_0013
    { 3, 1334, 1412, 484, 632, -439, -154 }, // kingdice_rabbit_idle_0014
    { 7, 419, 2, 489, 640, -428, -160 }, // kingdice_rabbit_idle_0015
    { 3, 866, 1412, 466, 633, -408, -155 }, // kingdice_rabbit_idle_0016
    { 4, 937, 1391, 482, 655, -427, -177 }, // kingdice_rabbit_idle_0017
    { 4, 937, 697, 487, 692, -432, -213 }, // kingdice_rabbit_idle_0018
    { 4, 2, 2, 477, 701, -420, -222 }, // kingdice_rabbit_idle_0019
    { 2, 2, 719, 485, 713, -428, -236 }, // kingdice_rabbit_idle_0020
    { 1, 1511, 721, 486, 715, -424, -236 }, // kingdice_rabbit_idle_0001
    { 1, 1511, 721, 486, 715, -424, -236 }, // kingdice_rabbit_idle_0001
    { 2, 234, 2, 475, 713, -415, -233 }, // kingdice_rabbit_idle_0002
    { 3, 1208, 2, 503, 703, -425, -223 }, // kingdice_rabbit_idle_0003
    { 1, 745, 1051, 555, 729, -487, -232 }, // kingdice_rabbit_idle_0004
    { 4, 2, 705, 517, 700, -444, -219 }, // kingdice_rabbit_idle_0005
    { 5, 2, 2, 572, 687, -499, -209 }, // kingdice_rabbit_idle_0006
    { 5, 2, 1379, 565, 665, -502, -182 }, // kingdice_rabbit_idle_0007
    { 7, 432, 644, 540, 611, -486, -132 }, // kingdice_rabbit_idle_0008
    { 1, 1302, 1438, 536, 602, -490, -124 }, // kingdice_rabbit_idle_0009
    { 7, 1421, 2, 535, 599, -494, -124 }, // kingdice_rabbit_idle_0010
    { 7, 910, 2, 509, 602, -470, -124 }, // kingdice_rabbit_idle_0011
    { 7, 910, 2, 509, 602, -470, -124 }, // kingdice_rabbit_idle_0011
    { 7, 2, 1291, 500, 613, -461, -134 }, // kingdice_rabbit_idle_0012
    { 2, 725, 1426, 514, 616, -469, -141 }, // kingdice_rabbit_idle_0013
    { 3, 1334, 1412, 484, 632, -439, -154 }, // kingdice_rabbit_idle_0014
    { 7, 419, 2, 489, 640, -428, -160 }, // kingdice_rabbit_idle_0015
    { 3, 866, 1412, 466, 633, -408, -155 }, // kingdice_rabbit_idle_0016
    { 4, 937, 1391, 482, 655, -427, -177 }, // kingdice_rabbit_idle_0017
    { 4, 937, 697, 487, 692, -432, -213 }, // kingdice_rabbit_idle_0018
    { 4, 2, 2, 477, 701, -420, -222 }, // kingdice_rabbit_idle_0019
    { 2, 2, 719, 485, 713, -428, -236 }, // kingdice_rabbit_idle_0020
    { 3, 2, 711, 428, 707, -371, -231 }, // kingdice_rabbit_attack_0001
    { 3, 2, 711, 428, 707, -371, -231 }, // kingdice_rabbit_attack_0001
    { 3, 2, 711, 428, 707, -371, -231 }, // kingdice_rabbit_attack_0001
    { 3, 2, 711, 428, 707, -371, -231 }, // kingdice_rabbit_attack_0001
    { 3, 2, 711, 428, 707, -371, -231 }, // kingdice_rabbit_attack_0001
    { 3, 2, 711, 428, 707, -371, -231 }, // kingdice_rabbit_attack_0001
    { 3, 1208, 707, 415, 703, -368, -228 }, // kingdice_rabbit_attack_0002
    { 4, 521, 701, 414, 693, -374, -217 }, // kingdice_rabbit_attack_0003
    { 7, 2, 2, 415, 643, -399, -171 }, // kingdice_rabbit_attack_0004
    { 4, 1426, 1388, 401, 657, -404, -184 }, // kingdice_rabbit_attack_0005
    { 6, 426, 1355, 405, 674, -407, -198 }, // kingdice_rabbit_attack_0006
    { 6, 1319, 1350, 410, 656, -415, -184 }, // kingdice_rabbit_attack_0007
    { 4, 521, 1396, 391, 646, -401, -172 }, // kingdice_rabbit_attack_0008
    { 2, 1652, 1426, 382, 598, -393, -122 }, // kingdice_rabbit_attack_0009
    { 2, 1241, 1426, 409, 615, -373, -141 }, // kingdice_rabbit_attack_0010
    { 6, 1561, 667, 421, 644, -381, -170 }, // kingdice_rabbit_attack_0011
    { 4, 2, 1407, 425, 639, -375, -164 }, // kingdice_rabbit_attack_0012
    { 7, 2, 647, 428, 642, -376, -167 }, // kingdice_rabbit_attack_0013
    { 6, 1023, 2, 425, 668, -373, -194 }, // kingdice_rabbit_attack_0014
    { 6, 582, 2, 439, 673, -388, -200 }, // kingdice_rabbit_attack_0015
    { 5, 1432, 2, 424, 679, -376, -206 }, // kingdice_rabbit_attack_0016
    { 5, 537, 691, 423, 680, -370, -205 }, // kingdice_rabbit_attack_0017
    { 5, 576, 2, 426, 679, -374, -203 }, // kingdice_rabbit_attack_0018
    { 5, 1382, 683, 424, 678, -374, -202 }, // kingdice_rabbit_attack_0019
    { 5, 962, 683, 418, 679, -369, -203 }, // kingdice_rabbit_attack_0020
    { 5, 1522, 1363, 422, 675, -373, -201 }, // kingdice_rabbit_attack_0021
    { 6, 2, 1355, 422, 674, -375, -202 }, // kingdice_rabbit_attack_0022
    { 5, 1004, 2, 426, 679, -374, -203 }, // kingdice_rabbit_attack_0023
    { 3, 1625, 707, 420, 698, -342, -221 }, // kingdice_rabbit_attack_0024
    { 5, 2, 691, 533, 686, -473, -211 }, // kingdice_rabbit_attack_0025
    { 5, 962, 1364, 558, 678, -496, -205 }, // kingdice_rabbit_attack_0026
    { 6, 2, 2, 578, 675, -511, -202 }, // kingdice_rabbit_attack_0027
    { 6, 977, 677, 582, 671, -517, -198 }, // kingdice_rabbit_attack_0028
    { 6, 480, 679, 495, 673, -424, -201 }, // kingdice_rabbit_attack_0029
    { 6, 480, 679, 495, 673, -424, -201 }, // kingdice_rabbit_attack_0029
    { 6, 480, 679, 495, 673, -424, -201 }, // kingdice_rabbit_attack_0029
    { 6, 480, 679, 495, 673, -424, -201 }, // kingdice_rabbit_attack_0029
    { 6, 480, 679, 495, 673, -424, -201 }, // kingdice_rabbit_attack_0029
    { 6, 480, 679, 495, 673, -424, -201 }, // kingdice_rabbit_attack_0029
    { 6, 480, 679, 495, 673, -424, -201 }, // kingdice_rabbit_attack_0029
    { 6, 833, 1354, 484, 672, -421, -199 }, // kingdice_rabbit_attack_0030
    { 6, 2, 679, 476, 674, -415, -201 }, // kingdice_rabbit_attack_0031
    { 4, 1426, 697, 448, 689, -404, -216 }, // kingdice_rabbit_attack_0032
    { 2, 711, 2, 415, 712, -380, -238 }, // kingdice_rabbit_attack_0033
    { 0, 1559, 745, 455, 718, -386, -246 }, // kingdice_rabbit_attack_0034
    { 1, 1521, 2, 461, 717, -393, -244 }, // kingdice_rabbit_attack_0035
    { 7, 861, 1257, 363, 578, -362, -95 }, // kingdice_rabbit_death_0001
    { 7, 861, 1257, 363, 578, -362, -95 }, // kingdice_rabbit_death_0001
    { 3, 842, 2, 364, 704, -363, -221 }, // kingdice_rabbit_death_0002
    { 3, 432, 711, 432, 705, -365, -224 }, // kingdice_rabbit_death_0004
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 3, 432, 711, 432, 705, -365, -224 }, // kingdice_rabbit_death_0004
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 2, 725, 716, 439, 708, -360, -226 }, // kingdice_rabbit_death_0006
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 2, 1454, 2, 435, 710, -360, -227 }, // kingdice_rabbit_death_0007
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 2, 1454, 2, 435, 710, -360, -227 }, // kingdice_rabbit_death_0007
    { 2, 1454, 714, 433, 710, -358, -228 }, // kingdice_rabbit_death_0008
    { 2, 1454, 2, 435, 710, -360, -227 }, // kingdice_rabbit_death_0007
    { 2, 1454, 714, 433, 710, -358, -228 }, // kingdice_rabbit_death_0008
    { 2, 1454, 2, 435, 710, -360, -227 }, // kingdice_rabbit_death_0007
    { 2, 1454, 714, 433, 710, -358, -228 }, // kingdice_rabbit_death_0008
    { 3, 442, 2, 398, 704, -363, -220 }, // kingdice_rabbit_death_0009
    { 4, 1307, 2, 353, 693, -362, -213 }, // kingdice_rabbit_death_0010
    { 5, 569, 1373, 385, 594, -395, -109 }, // kingdice_rabbit_death_0011
    { 7, 974, 606, 391, 584, -402, -100 }, // kingdice_rabbit_death_0012
    { 7, 1226, 1192, 383, 577, -390, -97 }, // kingdice_rabbit_death_0013
    { 0, 1547, 1465, 392, 578, -365, -96 }, // kingdice_rabbit_death_0014
    { 7, 504, 1257, 355, 582, -364, -98 }, // kingdice_rabbit_death_0015
    { 7, 861, 1257, 363, 578, -362, -95 }, // kingdice_rabbit_death_0001
    { 7, 861, 1257, 363, 578, -362, -95 }, // kingdice_rabbit_death_0001
    { 7, 861, 1257, 363, 578, -362, -95 }, // kingdice_rabbit_death_0001
    { 7, 861, 1257, 363, 578, -362, -95 }, // kingdice_rabbit_death_0001
    { 3, 842, 2, 364, 704, -363, -221 }, // kingdice_rabbit_death_0002
    { 0, 1619, 2, 398, 741, -364, -257 }, // kingdice_rabbit_death_0003
    { 3, 432, 711, 432, 705, -365, -224 }, // kingdice_rabbit_death_0004
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 3, 432, 711, 432, 705, -365, -224 }, // kingdice_rabbit_death_0004
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 2, 725, 716, 439, 708, -360, -226 }, // kingdice_rabbit_death_0006
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 2, 1454, 2, 435, 710, -360, -227 }, // kingdice_rabbit_death_0007
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 2, 1454, 2, 435, 710, -360, -227 }, // kingdice_rabbit_death_0007
    { 2, 1454, 714, 433, 710, -358, -228 }, // kingdice_rabbit_death_0008
    { 2, 1454, 714, 433, 710, -358, -228 }, // kingdice_rabbit_death_0008
    { 2, 1454, 714, 433, 710, -358, -228 }, // kingdice_rabbit_death_0008
    { 2, 1454, 714, 433, 710, -358, -228 }, // kingdice_rabbit_death_0008
    { 2, 1454, 2, 435, 710, -360, -227 }, // kingdice_rabbit_death_0007
    { 2, 1454, 714, 433, 710, -358, -228 }, // kingdice_rabbit_death_0008
    { 3, 442, 2, 398, 704, -363, -220 }, // kingdice_rabbit_death_0009
    { 4, 1307, 2, 353, 693, -362, -213 }, // kingdice_rabbit_death_0010
    { 5, 569, 1373, 385, 594, -395, -109 }, // kingdice_rabbit_death_0011
    { 7, 974, 606, 391, 584, -402, -100 }, // kingdice_rabbit_death_0012
    { 7, 1226, 1192, 383, 577, -390, -97 }, // kingdice_rabbit_death_0013
    { 0, 1547, 1465, 392, 578, -365, -96 }, // kingdice_rabbit_death_0014
    { 7, 504, 1257, 355, 582, -364, -98 }, // kingdice_rabbit_death_0015
    { 7, 861, 1257, 363, 578, -362, -95 }, // kingdice_rabbit_death_0001
    { 3, 842, 2, 364, 704, -363, -221 }, // kingdice_rabbit_death_0002
    { 0, 1619, 2, 398, 741, -364, -257 }, // kingdice_rabbit_death_0003
    { 3, 432, 711, 432, 705, -365, -224 }, // kingdice_rabbit_death_0004
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 3, 432, 711, 432, 705, -365, -224 }, // kingdice_rabbit_death_0004
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 2, 725, 716, 439, 708, -360, -226 }, // kingdice_rabbit_death_0006
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 2, 1454, 2, 435, 710, -360, -227 }, // kingdice_rabbit_death_0007
    { 3, 2, 2, 438, 707, -362, -226 }, // kingdice_rabbit_death_0005
    { 2, 1454, 2, 435, 710, -360, -227 }, // kingdice_rabbit_death_0007
    { 2, 1454, 714, 433, 710, -358, -228 }, // kingdice_rabbit_death_0008
    { 2, 1454, 2, 435, 710, -360, -227 }, // kingdice_rabbit_death_0007
    { 2, 1454, 714, 433, 710, -358, -228 }, // kingdice_rabbit_death_0008
    { 2, 1454, 2, 435, 710, -360, -227 }, // kingdice_rabbit_death_0007
    { 2, 1454, 714, 433, 710, -358, -228 }, // kingdice_rabbit_death_0008
    { 3, 442, 2, 398, 704, -363, -220 }, // kingdice_rabbit_death_0009
    { 4, 1307, 2, 353, 693, -362, -213 }, // kingdice_rabbit_death_0010
    { 5, 569, 1373, 385, 594, -395, -109 }, // kingdice_rabbit_death_0011
    { 7, 974, 606, 391, 584, -402, -100 }, // kingdice_rabbit_death_0012
    { 7, 1226, 1192, 383, 577, -390, -97 }, // kingdice_rabbit_death_0013
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2, 1683, 770, 351, -286, -253 }, // kingdice_rabbit_intro_handsolo_0001
    { 1, 2, 548, 744, 354, -283, -252 }, // kingdice_rabbit_intro_handsolo_0002
    { 0, 791, 544, 766, 359, -285, -254 }, // kingdice_rabbit_intro_handsolo_0003
    { 0, 774, 1693, 702, 351, -231, -238 }, // kingdice_rabbit_intro_handsolo_0004
    { 7, 1226, 1771, 540, 266, -81, -181 }, // kingdice_rabbit_intro_handsolo_0005
    { 0, 791, 544, 766, 359, -285, -254 }, // kingdice_rabbit_intro_handsolo_0003
    { 0, 791, 544, 766, 359, -285, -254 }, // kingdice_rabbit_intro_handsolo_0003
    { 0, 774, 1693, 702, 351, -231, -238 }, // kingdice_rabbit_intro_handsolo_0004
    { 7, 1226, 1771, 540, 266, -81, -181 }, // kingdice_rabbit_intro_handsolo_0005
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1118, 993, 324, 87, -347, 164 }, // kingdice_rabbit_hat_boil_back_0001
    { 0, 791, 905, 331, 86, -354, 163 }, // kingdice_rabbit_hat_boil_back_0002
    { 0, 791, 993, 325, 88, -351, 163 }, // kingdice_rabbit_hat_boil_back_0003
    { 8, 2, 1746, 356, 274, -359, 206 }, // kingdice_rabbit_hat_boil_0001
    { 8, 892, 1549, 355, 293, -360, 187 }, // kingdice_rabbit_hat_boil_0002
    { 8, 1249, 1549, 354, 273, -361, 206 }, // kingdice_rabbit_hat_boil_0003
    { 0, 791, 1083, 275, 74, -144, -38 }, // kd_bunny_platform_0001
    { 0, 1124, 905, 275, 73, -144, -37 }, // kd_bunny_platform_0002
    { 0, 1068, 1083, 275, 74, -144, -38 }, // kd_bunny_platform_0003
    { 3, 1952, 2, 94, 101, -44, -52 }, // kd_bunny_skull_blue_0001
    { 3, 1952, 2, 94, 101, -44, -52 }, // kd_bunny_skull_blue_0001
    { 3, 1952, 414, 93, 100, -44, -51 }, // kd_bunny_skull_blue_0002
    { 3, 1952, 414, 93, 100, -44, -51 }, // kd_bunny_skull_blue_0002
    { 3, 1952, 414, 93, 100, -44, -51 }, // kd_bunny_skull_blue_0002
    { 1, 1376, 1156, 93, 102, -44, -52 }, // kd_bunny_skull_blue_0003
    { 1, 1376, 1156, 93, 102, -44, -52 }, // kd_bunny_skull_blue_0003
    { 1, 1376, 1156, 93, 102, -44, -52 }, // kd_bunny_skull_blue_0003
    { 1, 1004, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0004
    { 1, 1004, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0004
    { 1, 910, 1886, 91, 102, -43, -52 }, // kd_bunny_skull_blue_0005
    { 1, 910, 1886, 91, 102, -43, -52 }, // kd_bunny_skull_blue_0005
    { 0, 1941, 1898, 87, 104, -42, -51 }, // kd_bunny_skull_blue_0006
    { 0, 1941, 1898, 87, 104, -42, -51 }, // kd_bunny_skull_blue_0006
    { 0, 1941, 1898, 87, 104, -42, -51 }, // kd_bunny_skull_blue_0006
    { 1, 1096, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0007
    { 1, 1096, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0007
    { 1, 1096, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0007
    { 1, 1188, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0008
    { 1, 1188, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0008
    { 1, 1397, 1260, 92, 102, -43, -52 }, // kd_bunny_skull_blue_0009
    { 1, 1397, 1260, 92, 102, -43, -52 }, // kd_bunny_skull_blue_0009
    { 3, 1101, 708, 92, 100, -43, -51 }, // kd_bunny_skull_blue_0010
    { 3, 1101, 708, 92, 100, -43, -51 }, // kd_bunny_skull_blue_0010
    { 3, 1101, 708, 92, 100, -43, -51 }, // kd_bunny_skull_blue_0010
    { 3, 1952, 105, 94, 101, -44, -52 }, // kd_bunny_skull_blue_0011
    { 3, 1952, 105, 94, 101, -44, -52 }, // kd_bunny_skull_blue_0011
    { 3, 1952, 105, 94, 101, -44, -52 }, // kd_bunny_skull_blue_0011
    { 3, 1101, 708, 92, 100, -43, -51 }, // kd_bunny_skull_blue_0010
    { 3, 1101, 708, 92, 100, -43, -51 }, // kd_bunny_skull_blue_0010
    { 1, 1397, 1260, 92, 102, -43, -52 }, // kd_bunny_skull_blue_0009
    { 1, 1397, 1260, 92, 102, -43, -52 }, // kd_bunny_skull_blue_0009
    { 1, 1188, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0008
    { 1, 1188, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0008
    { 1, 1188, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0008
    { 1, 1096, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0007
    { 1, 1096, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0007
    { 1, 1096, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0007
    { 0, 1941, 1898, 87, 104, -42, -51 }, // kd_bunny_skull_blue_0006
    { 0, 1941, 1898, 87, 104, -42, -51 }, // kd_bunny_skull_blue_0006
    { 1, 910, 1886, 91, 102, -43, -52 }, // kd_bunny_skull_blue_0005
    { 1, 910, 1886, 91, 102, -43, -52 }, // kd_bunny_skull_blue_0005
    { 1, 1004, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0004
    { 1, 1004, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0004
    { 1, 1004, 1782, 90, 102, -42, -52 }, // kd_bunny_skull_blue_0004
    { 1, 1376, 1156, 93, 102, -44, -52 }, // kd_bunny_skull_blue_0003
    { 1, 1376, 1156, 93, 102, -44, -52 }, // kd_bunny_skull_blue_0003
    { 1, 1376, 1156, 93, 102, -44, -52 }, // kd_bunny_skull_blue_0003
    { 3, 1952, 414, 93, 100, -44, -51 }, // kd_bunny_skull_blue_0002
    { 3, 1952, 208, 94, 101, -44, -52 }, // kd_bunny_skull_gold_0011
    { 3, 1101, 810, 92, 100, -43, -51 }, // kd_bunny_skull_gold_0010
    { 1, 910, 1782, 92, 102, -43, -52 }, // kd_bunny_skull_gold_0009
    { 1, 1096, 1886, 90, 102, -42, -52 }, // kd_bunny_skull_gold_0008
    { 1, 1188, 1886, 90, 102, -42, -52 }, // kd_bunny_skull_gold_0007
    { 0, 1444, 905, 87, 104, -42, -51 }, // kd_bunny_skull_gold_0006
    { 1, 1003, 1886, 91, 102, -43, -52 }, // kd_bunny_skull_gold_0005
    { 2, 1889, 1099, 90, 102, -42, -52 }, // kd_bunny_skull_gold_0004
    { 1, 1302, 1260, 93, 102, -44, -52 }, // kd_bunny_skull_gold_0003
    { 3, 1952, 516, 93, 100, -44, -51 }, // kd_bunny_skull_gold_0002
    { 3, 1952, 311, 94, 101, -44, -52 }, // kd_bunny_skull_gold_0001
    { 3, 1952, 516, 93, 100, -44, -51 }, // kd_bunny_skull_gold_0002
    { 1, 1302, 1260, 93, 102, -44, -52 }, // kd_bunny_skull_gold_0003
    { 2, 1889, 1099, 90, 102, -42, -52 }, // kd_bunny_skull_gold_0004
    { 1, 1003, 1886, 91, 102, -43, -52 }, // kd_bunny_skull_gold_0005
    { 0, 1444, 905, 87, 104, -42, -51 }, // kd_bunny_skull_gold_0006
    { 1, 1188, 1886, 90, 102, -42, -52 }, // kd_bunny_skull_gold_0007
    { 1, 1096, 1886, 90, 102, -42, -52 }, // kd_bunny_skull_gold_0008
    { 1, 910, 1782, 92, 102, -43, -52 }, // kd_bunny_skull_gold_0009
    { 3, 1101, 810, 92, 100, -43, -51 }, // kd_bunny_skull_gold_0010
    { 6, 1731, 1753, 235, 281, -117, -137 }, // kd_bunny_skull_dust_0001
    { 8, 1747, 922, 291, 332, -146, -181 }, // kd_bunny_skull_dust_0002
    { 8, 1677, 2, 334, 384, -167, -217 }, // kd_bunny_skull_dust_0003
    { 8, 1399, 922, 346, 437, -170, -264 }, // kd_bunny_skull_dust_0004
    { 8, 504, 981, 360, 474, -178, -291 }, // kd_bunny_skull_dust_0005
    { 8, 1672, 420, 371, 500, -185, -316 }, // kd_bunny_skull_dust_0006
    { 8, 515, 479, 384, 500, -192, -307 }, // kd_bunny_skull_dust_0007
    { 7, 1611, 1053, 388, 504, -191, -303 }, // kd_bunny_skull_dust_0008
    { 5, 1808, 683, 208, 462, -130, -293 }, // kd_bunny_skull_dust_0009
    { 4, 1876, 1190, 157, 493, -83, -277 }, // kd_bunny_skull_dust_0010
    { 4, 1876, 692, 157, 496, -82, -271 }, // kd_bunny_skull_dust_0011
    { 3, 1820, 1407, 189, 513, -115, -263 }, // kd_bunny_skull_dust_0012
    { 2, 1891, 558, 152, 539, -80, -265 }, // kd_bunny_skull_dust_0013
    { 1, 1840, 1438, 153, 557, -79, -264 }, // kd_bunny_skull_dust_0014
    { 2, 1891, 2, 155, 554, -80, -251 }, // kd_bunny_skull_dust_0015
    { 2, 489, 1432, 195, 552, -124, -247 }, // kd_bunny_skull_dust_0016
    { 3, 710, 1418, 145, 484, -76, -209 }, // kd_bunny_skull_dust_0017
    { 0, 1478, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 1941, 1683, 75, 106, -38, -53 }, // kd_bunny_bubble_a_0001
    { 0, 1444, 1011, 76, 104, -38, -52 }, // kd_bunny_bubble_a_0002
    { 2, 1889, 1307, 78, 102, -40, -51 }, // kd_bunny_bubble_a_0003
    { 3, 1820, 1922, 80, 99, -40, -48 }, // kd_bunny_bubble_a_0004
    { 3, 1902, 1922, 84, 96, -43, -47 }, // kd_bunny_bubble_a_0005
    { 4, 429, 1872, 88, 86, -46, -40 }, // kd_bunny_bubble_a_0006
    { 4, 1923, 1848, 91, 82, -46, -38 }, // kd_bunny_bubble_a_0007
    { 4, 1924, 1765, 92, 81, -47, -37 }, // kd_bunny_bubble_a_0008
    { 3, 1101, 1089, 97, 80, -50, -36 }, // kd_bunny_bubble_a_0009
    { 4, 1924, 1765, 92, 81, -47, -37 }, // kd_bunny_bubble_a_0008
    { 4, 1923, 1848, 91, 82, -46, -38 }, // kd_bunny_bubble_a_0007
    { 4, 429, 1872, 88, 86, -46, -40 }, // kd_bunny_bubble_a_0006
    { 3, 1902, 1922, 84, 96, -43, -47 }, // kd_bunny_bubble_a_0005
    { 3, 1820, 1922, 80, 99, -40, -48 }, // kd_bunny_bubble_a_0004
    { 2, 1889, 1307, 78, 102, -40, -51 }, // kd_bunny_bubble_a_0003
    { 0, 1444, 1011, 76, 104, -38, -52 }, // kd_bunny_bubble_a_0002
    { 0, 1941, 1683, 75, 106, -38, -53 }, // kd_bunny_bubble_a_0001
    { 2, 1889, 1307, 78, 102, -40, -51 }, // kd_bunny_bubble_a_0003
    { 4, 429, 1872, 88, 86, -46, -40 }, // kd_bunny_bubble_a_0006
    { 3, 1101, 1089, 97, 80, -50, -36 }, // kd_bunny_bubble_a_0009
    { 4, 1924, 1765, 92, 81, -47, -37 }, // kd_bunny_bubble_a_0008
    { 3, 1902, 1922, 84, 96, -43, -47 }, // kd_bunny_bubble_a_0005
    { 0, 1941, 1465, 80, 108, -40, -54 }, // kd_bunny_bubble_b_0001
    { 0, 1941, 1575, 82, 106, -41, -52 }, // kd_bunny_bubble_b_0002
    { 0, 1941, 1791, 83, 105, -40, -52 }, // kd_bunny_bubble_b_0003
    { 2, 1889, 1203, 85, 102, -44, -49 }, // kd_bunny_bubble_b_0004
    { 3, 710, 1904, 86, 95, -43, -47 }, // kd_bunny_bubble_b_0005
    { 4, 1829, 1685, 93, 90, -49, -44 }, // kd_bunny_bubble_b_0006
    { 3, 1101, 999, 97, 88, -49, -45 }, // kd_bunny_bubble_b_0007
    { 3, 1101, 1247, 96, 86, -48, -44 }, // kd_bunny_bubble_b_0008
    { 3, 1101, 912, 100, 85, -51, -44 }, // kd_bunny_bubble_b_0009
    { 3, 1101, 1247, 96, 86, -48, -44 }, // kd_bunny_bubble_b_0008
    { 3, 1101, 999, 97, 88, -49, -45 }, // kd_bunny_bubble_b_0007
    { 4, 1829, 1685, 93, 90, -49, -44 }, // kd_bunny_bubble_b_0006
    { 3, 710, 1904, 86, 95, -43, -47 }, // kd_bunny_bubble_b_0005
    { 2, 1889, 1203, 85, 102, -44, -49 }, // kd_bunny_bubble_b_0004
    { 0, 1941, 1791, 83, 105, -40, -52 }, // kd_bunny_bubble_b_0003
    { 0, 1941, 1575, 82, 106, -41, -52 }, // kd_bunny_bubble_b_0002
    { 0, 1941, 1465, 80, 108, -40, -54 }, // kd_bunny_bubble_b_0001
    { 0, 1941, 1791, 83, 105, -40, -52 }, // kd_bunny_bubble_b_0003
    { 4, 1829, 1685, 93, 90, -49, -44 }, // kd_bunny_bubble_b_0006
    { 3, 1101, 912, 100, 85, -51, -44 }, // kd_bunny_bubble_b_0009
    { 3, 1101, 1247, 96, 86, -48, -44 }, // kd_bunny_bubble_b_0008
    { 3, 710, 1904, 86, 95, -43, -47 }, // kd_bunny_bubble_b_0005
    { 1, 1376, 1051, 70, 103, -37, -52 }, // kd_bunny_bubble_c_0001
    { 1, 1302, 1051, 72, 104, -38, -52 }, // kd_bunny_bubble_c_0002
    { 2, 1969, 1307, 73, 99, -38, -51 }, // kd_bunny_bubble_c_0003
    { 4, 429, 1407, 76, 95, -41, -46 }, // kd_bunny_bubble_c_0004
    { 4, 429, 1781, 78, 89, -42, -44 }, // kd_bunny_bubble_c_0005
    { 4, 1829, 1856, 88, 79, -49, -36 }, // kd_bunny_bubble_c_0006
    { 4, 1924, 1685, 93, 78, -49, -38 }, // kd_bunny_bubble_c_0007
    { 0, 1345, 1082, 97, 77, -51, -37 }, // kd_bunny_bubble_c_0008
    { 3, 1101, 1171, 97, 74, -51, -36 }, // kd_bunny_bubble_c_0009
    { 0, 1345, 1082, 97, 77, -51, -37 }, // kd_bunny_bubble_c_0008
    { 4, 1924, 1685, 93, 78, -49, -38 }, // kd_bunny_bubble_c_0007
    { 4, 1829, 1856, 88, 79, -49, -36 }, // kd_bunny_bubble_c_0006
    { 4, 429, 1781, 78, 89, -42, -44 }, // kd_bunny_bubble_c_0005
    { 4, 429, 1407, 76, 95, -41, -46 }, // kd_bunny_bubble_c_0004
    { 2, 1969, 1307, 73, 99, -38, -51 }, // kd_bunny_bubble_c_0003
    { 1, 1302, 1051, 72, 104, -38, -52 }, // kd_bunny_bubble_c_0002
    { 1, 1376, 1051, 70, 103, -37, -52 }, // kd_bunny_bubble_c_0001
    { 2, 1969, 1307, 73, 99, -38, -51 }, // kd_bunny_bubble_c_0003
    { 4, 1829, 1856, 88, 79, -49, -36 }, // kd_bunny_bubble_c_0006
    { 3, 1101, 1171, 97, 74, -51, -36 }, // kd_bunny_bubble_c_0009
    { 0, 1345, 1082, 97, 77, -51, -37 }, // kd_bunny_bubble_c_0008
    { 4, 429, 1781, 78, 89, -42, -44 }, // kd_bunny_bubble_c_0005
    { 4, 429, 1504, 78, 92, -41, -46 }, // kd_bunny_bubble_pink_0001
    { 4, 429, 1598, 82, 90, -43, -45 }, // kd_bunny_bubble_pink_0002
    { 4, 429, 1690, 82, 89, -42, -45 }, // kd_bunny_bubble_pink_0003
    { 4, 1829, 1937, 84, 87, -44, -43 }, // kd_bunny_bubble_pink_0004
    { 4, 429, 1960, 88, 84, -46, -41 }, // kd_bunny_bubble_pink_0005
    { 4, 1829, 1777, 92, 77, -49, -36 }, // kd_bunny_bubble_pink_0006
    { 3, 1952, 618, 94, 75, -48, -35 }, // kd_bunny_bubble_pink_0007
    { 3, 1101, 1335, 95, 74, -49, -34 }, // kd_bunny_bubble_pink_0008
    { 1, 1302, 1364, 98, 71, -51, -33 }, // kd_bunny_bubble_pink_0009
    { 3, 1101, 1335, 95, 74, -49, -34 }, // kd_bunny_bubble_pink_0008
    { 3, 1952, 618, 94, 75, -48, -35 }, // kd_bunny_bubble_pink_0007
    { 4, 1829, 1777, 92, 77, -49, -36 }, // kd_bunny_bubble_pink_0006
    { 4, 429, 1960, 88, 84, -46, -41 }, // kd_bunny_bubble_pink_0005
    { 4, 1829, 1937, 84, 87, -44, -43 }, // kd_bunny_bubble_pink_0004
    { 4, 429, 1690, 82, 89, -42, -45 }, // kd_bunny_bubble_pink_0003
    { 4, 429, 1598, 82, 90, -43, -45 }, // kd_bunny_bubble_pink_0002
    { 4, 429, 1504, 78, 92, -41, -46 }, // kd_bunny_bubble_pink_0001
    { 4, 429, 1690, 82, 89, -42, -45 }, // kd_bunny_bubble_pink_0003
    { 4, 1829, 1777, 92, 77, -49, -36 }, // kd_bunny_bubble_pink_0006
    { 1, 1302, 1364, 98, 71, -51, -33 }, // kd_bunny_bubble_pink_0009
    { 3, 1101, 1335, 95, 74, -49, -34 }, // kd_bunny_bubble_pink_0008
    { 4, 429, 1960, 88, 84, -46, -41 }, // kd_bunny_bubble_pink_0005
    { 1, 687, 1782, 221, 219, -112, -111 }, // death_card_mugshot_rabbit
};
enum Group { Actors, GROUPS };
static constexpr int group_first[] = {0};
static constexpr int group_count[] = {9};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
}
// tools/pack_dice_rabbit_atlas.py
namespace dice_rabbit_bg {
constexpr int pages = 3;
enum Clip { Back, Fog, Rose, Cards, Roses, Ground, Banners, Yellow, Blue, Skull, Flowers, Mist };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // Back
    {1, 1, 12.00000f, true}, // Fog
    {2, 1, 12.00000f, true}, // Rose
    {3, 1, 12.00000f, true}, // Cards
    {4, 1, 12.00000f, true}, // Roses
    {5, 1, 12.00000f, true}, // Ground
    {6, 1, 12.00000f, true}, // Banners
    {7, 1, 12.00000f, true}, // Yellow
    {8, 1, 12.00000f, true}, // Blue
    {9, 1, 12.00000f, true}, // Skull
    {10, 1, 12.00000f, true}, // Flowers
    {11, 1, 12.00000f, true}, // Mist
};
static constexpr SpriteFrame frames[] = {
    { 1, 2, 2, 1427, 724, -714, -362 }, // bunny_bg
    { 0, 2, 486, 1544, 430, -772, -215 }, // bunny_bg_fog_loop
    { 0, 1876, 2, 165, 205, -83, -103 }, // bunny_bg_rose
    { 1, 2, 728, 1415, 684, -708, -342 }, // bunny_bg_cards
    { 0, 2, 1322, 1441, 537, -721, -269 }, // bunny_bg_roses
    { 0, 2, 918, 1506, 402, -753, -201 }, // bunny_bg_ground_a
    { 0, 2, 2, 1571, 482, -786, -241 }, // bunny_bg_banners
    { 2, 2, 837, 1177, 862, -589, -431 }, // bunny_bg_yellow_spotlight
    { 2, 2, 2, 1189, 833, -595, -417 }, // bunny_bg_blue_spotlight
    { 0, 1510, 918, 364, 402, 389, -201 }, // bunny_bg_ground_b
    { 0, 1445, 1322, 575, 293, -288, -147 }, // bunny_fg_flowers
    { 1, 2, 1414, 1023, 353, -512, -177 }, // bunny_fg_fog
};
enum Group { Scenery, GROUPS };
static constexpr int group_first[] = {0};
static constexpr int group_count[] = {3};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
}
