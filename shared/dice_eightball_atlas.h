#pragma once
#include "atlas_types.h"
// tools/pack_dice_eightball_atlas.py
namespace dice_eightball_art {
constexpr int pages = 8;
enum Clip { IntroStart, Intro, RightIdle, RightToMiddle, MiddleIdle, MiddleToLeft, LeftIdle, LeftToMiddle, MiddleToRight, AttackStart, Attack, AttackEnd, Death, ASmashStart, ASmashLoop, ASmashEnd, AIdle, AJump, AJumpBoil, ATurn, AFlipBoil, AFlipSmash, AFlipIdle, AFlipJump, AFlipJumpBoil, BSmashStart, BSmashLoop, BSmashEnd, BIdle, BJump, BJumpBoil, BTurn, BFlipBoil, BFlipSmash, BFlipIdle, BFlipJump, BFlipJumpBoil, CSmashStart, CSmashLoop, CSmashEnd, CIdle, CJump, CJumpBoil, CTurn, CFlipBoil, CFlipSmash, CFlipIdle, CFlipJump, CFlipJumpBoil, Portal, SplashBack, SplashFront, Shadow, DustBack, DustFront, Shot, Charge, ChargeBack, Flash, Portrait, LitIntroStart, LitIntro, LitRightIdle, LitRightToMiddle, LitMiddleIdle, LitMiddleToLeft, LitLeftIdle, LitLeftToMiddle, LitMiddleToRight, LitAttackStart, LitAttack, LitAttackEnd, LitDeath };
static constexpr SpriteAnimDef clips[] = {
    {0, 3, 12.00000f, true}, // IntroStart
    {3, 13, 24.00000f, true}, // Intro
    {16, 20, 24.00000f, true}, // RightIdle
    {36, 7, 24.00000f, true}, // RightToMiddle
    {43, 8, 24.00000f, true}, // MiddleIdle
    {51, 7, 24.00000f, true}, // MiddleToLeft
    {58, 20, 24.00000f, true}, // LeftIdle
    {78, 7, 24.00000f, true}, // LeftToMiddle
    {85, 7, 24.00000f, true}, // MiddleToRight
    {92, 7, 24.00000f, true}, // AttackStart
    {99, 3, 24.00000f, true}, // Attack
    {102, 6, 24.00000f, true}, // AttackEnd
    {108, 8, 24.00000f, true}, // Death
    {116, 8, 24.00000f, false}, // ASmashStart
    {124, 1, 24.00000f, false}, // ASmashLoop
    {125, 7, 24.00000f, false}, // ASmashEnd
    {132, 3, 12.00000f, true}, // AIdle
    {135, 5, 24.00000f, false}, // AJump
    {140, 3, 12.00000f, true}, // AJumpBoil
    {143, 7, 24.00000f, false}, // ATurn
    {150, 3, 12.00000f, true}, // AFlipBoil
    {153, 6, 24.00000f, false}, // AFlipSmash
    {159, 3, 12.00000f, true}, // AFlipIdle
    {162, 5, 24.00000f, false}, // AFlipJump
    {167, 4, 12.00000f, true}, // AFlipJumpBoil
    {171, 8, 24.00000f, false}, // BSmashStart
    {179, 1, 24.00000f, false}, // BSmashLoop
    {180, 7, 24.00000f, false}, // BSmashEnd
    {187, 3, 12.00000f, true}, // BIdle
    {190, 5, 24.00000f, false}, // BJump
    {195, 3, 12.00000f, true}, // BJumpBoil
    {198, 7, 24.00000f, false}, // BTurn
    {205, 3, 12.00000f, true}, // BFlipBoil
    {208, 6, 24.00000f, false}, // BFlipSmash
    {214, 3, 12.00000f, true}, // BFlipIdle
    {217, 5, 24.00000f, false}, // BFlipJump
    {222, 4, 12.00000f, true}, // BFlipJumpBoil
    {226, 8, 24.00000f, false}, // CSmashStart
    {234, 1, 24.00000f, false}, // CSmashLoop
    {235, 7, 24.00000f, false}, // CSmashEnd
    {242, 3, 12.00000f, true}, // CIdle
    {245, 5, 24.00000f, false}, // CJump
    {250, 3, 12.00000f, true}, // CJumpBoil
    {253, 7, 24.00000f, false}, // CTurn
    {260, 3, 12.00000f, true}, // CFlipBoil
    {263, 6, 24.00000f, false}, // CFlipSmash
    {269, 3, 12.00000f, true}, // CFlipIdle
    {272, 5, 24.00000f, false}, // CFlipJump
    {277, 4, 12.00000f, true}, // CFlipJumpBoil
    {281, 3, 24.00000f, true}, // Portal
    {284, 10, 24.00000f, true}, // SplashBack
    {294, 10, 24.00000f, true}, // SplashFront
    {304, 4, 24.00000f, false}, // Shadow
    {308, 17, 24.00000f, false}, // DustBack
    {325, 17, 24.00000f, false}, // DustFront
    {342, 16, 24.00000f, true}, // Shot
    {358, 14, 24.00000f, false}, // Charge
    {372, 14, 24.00000f, false}, // ChargeBack
    {386, 9, 24.00000f, true}, // Flash
    {395, 1, 12.00000f, true}, // Portrait
    {396, 3, 12.00000f, true}, // LitIntroStart
    {399, 13, 24.00000f, true}, // LitIntro
    {412, 20, 24.00000f, true}, // LitRightIdle
    {432, 7, 24.00000f, true}, // LitRightToMiddle
    {439, 8, 24.00000f, true}, // LitMiddleIdle
    {447, 7, 24.00000f, true}, // LitMiddleToLeft
    {454, 20, 24.00000f, true}, // LitLeftIdle
    {474, 7, 24.00000f, true}, // LitLeftToMiddle
    {481, 7, 24.00000f, true}, // LitMiddleToRight
    {488, 7, 24.00000f, true}, // LitAttackStart
    {495, 3, 24.00000f, true}, // LitAttack
    {498, 6, 24.00000f, true}, // LitAttackEnd
    {504, 8, 24.00000f, true}, // LitDeath
};
static constexpr SpriteFrame frames[] = {
    { 2, 420, 1153, 353, 359, -178, -206 }, // 8ball_intro_boil_0001
    { 4, 765, 1541, 354, 357, -179, -208 }, // 8ball_intro_boil_0002
    { 4, 770, 1141, 354, 357, -179, -207 }, // 8ball_intro_boil_0003
    { 3, 2, 415, 357, 358, -178, -205 }, // 8ball_intro_0001
    { 4, 775, 383, 358, 357, -179, -207 }, // 8ball_intro_0002
    { 4, 2, 779, 362, 386, -179, -235 }, // 8ball_intro_0003
    { 2, 1677, 418, 368, 388, -178, -235 }, // 8ball_intro_0004
    { 1, 1177, 421, 374, 389, -179, -240 }, // 8ball_intro_0005
    { 3, 1199, 1608, 378, 394, -179, -244 }, // 8ball_intro_0006
    { 4, 2, 1167, 385, 383, -178, -230 }, // 8ball_intro_0007
    { 4, 2, 395, 390, 382, -179, -233 }, // 8ball_intro_0008
    { 3, 1637, 1581, 400, 389, -179, -239 }, // 8ball_intro_0009
    { 3, 1637, 1220, 401, 359, -178, -206 }, // 8ball_intro_0010
    { 3, 1640, 2, 406, 357, -179, -208 }, // 8ball_intro_0011
    { 3, 2, 1550, 409, 357, -179, -207 }, // 8ball_intro_0012
    { 3, 2, 1189, 409, 359, -178, -206 }, // 8ball_intro_0013
    { 2, 1264, 2, 417, 371, -177, -204 }, // 8ball_idle_right_0001
    { 1, 850, 1657, 421, 385, -179, -204 }, // 8ball_idle_right_0002
    { 1, 1273, 1215, 420, 405, -174, -204 }, // 8ball_idle_right_0003
    { 1, 753, 428, 422, 412, -180, -206 }, // 8ball_idle_right_0004
    { 1, 387, 871, 422, 417, -178, -204 }, // 8ball_idle_right_0005
    { 1, 1553, 2, 421, 411, -177, -205 }, // 8ball_idle_right_0006
    { 1, 427, 1290, 421, 406, -178, -204 }, // 8ball_idle_right_0007
    { 2, 1260, 375, 415, 385, -174, -203 }, // 8ball_idle_right_0008
    { 1, 1273, 1622, 420, 366, -177, -203 }, // 8ball_idle_right_0009
    { 2, 807, 764, 415, 362, -176, -204 }, // 8ball_idle_right_0010
    { 2, 423, 2, 419, 358, -177, -203 }, // 8ball_idle_right_0011
    { 2, 1260, 762, 415, 367, -180, -204 }, // 8ball_idle_right_0012
    { 2, 2, 370, 416, 400, -179, -203 }, // 8ball_idle_right_0013
    { 3, 404, 2, 411, 388, -177, -201 }, // 8ball_idle_right_0014
    { 3, 824, 815, 408, 403, -174, -202 }, // 8ball_idle_right_0015
    { 3, 2, 782, 409, 405, -177, -203 }, // 8ball_idle_right_0016
    { 2, 834, 1514, 408, 413, -177, -202 }, // 8ball_idle_right_0017
    { 3, 1229, 2, 409, 406, -176, -204 }, // 8ball_idle_right_0018
    { 3, 817, 2, 410, 400, -176, -204 }, // 8ball_idle_right_0019
    { 2, 807, 1128, 414, 384, -179, -204 }, // 8ball_idle_right_0020
    { 3, 1638, 817, 401, 401, -173, -200 }, // 8ball_idle_trans_r_to_m_0001
    { 3, 797, 1220, 394, 390, -172, -201 }, // 8ball_idle_trans_r_to_m_0002
    { 1, 1657, 828, 386, 380, -172, -202 }, // 8ball_idle_trans_r_to_m_0003
    { 4, 366, 779, 379, 384, -176, -219 }, // 8ball_idle_trans_r_to_m_0004
    { 4, 389, 1165, 379, 374, -181, -200 }, // 8ball_idle_trans_r_to_m_0005
    { 4, 769, 2, 380, 379, -184, -201 }, // 8ball_idle_trans_r_to_m_0006
    { 2, 1659, 1542, 382, 399, -192, -204 }, // 8ball_idle_trans_r_to_m_0007
    { 0, 1584, 1560, 386, 440, -194, -204 }, // 8ball_idle_middle_0001
    { 0, 1195, 1541, 387, 444, -196, -202 }, // 8ball_idle_middle_0002
    { 0, 1192, 639, 386, 451, -193, -204 }, // 8ball_idle_middle_0003
    { 1, 2, 879, 383, 432, -194, -201 }, // 8ball_idle_middle_0004
    { 2, 420, 735, 385, 416, -194, -201 }, // 8ball_idle_middle_0005
    { 1, 742, 2, 386, 424, -195, -202 }, // 8ball_idle_middle_0006
    { 1, 362, 441, 389, 428, -194, -200 }, // 8ball_idle_middle_0007
    { 1, 2, 2, 385, 437, -194, -203 }, // 8ball_idle_middle_0008
    { 3, 413, 1214, 382, 399, -191, -204 }, // 8ball_idle_trans_m_to_l_0001
    { 4, 384, 1552, 379, 379, -197, -201 }, // 8ball_idle_trans_m_to_l_0002
    { 4, 2, 1552, 380, 374, -200, -200 }, // 8ball_idle_trans_m_to_l_0003
    { 4, 394, 384, 379, 384, -205, -219 }, // 8ball_idle_trans_m_to_l_0004
    { 4, 381, 2, 386, 380, -216, -202 }, // 8ball_idle_trans_m_to_l_0005
    { 3, 803, 1612, 394, 390, -224, -201 }, // 8ball_idle_trans_m_to_l_0006
    { 3, 1234, 815, 402, 401, -230, -200 }, // 8ball_idle_trans_m_to_l_0007
    { 2, 423, 362, 417, 371, -242, -204 }, // 8ball_idle_left_0001
    { 1, 1234, 828, 421, 385, -243, -204 }, // 8ball_idle_left_0002
    { 1, 850, 1250, 421, 405, -248, -204 }, // 8ball_idle_left_0003
    { 1, 2, 1313, 423, 412, -244, -206 }, // 8ball_idle_left_0004
    { 1, 1130, 2, 421, 417, -245, -204 }, // 8ball_idle_left_0005
    { 1, 1553, 415, 421, 411, -245, -205 }, // 8ball_idle_left_0006
    { 1, 811, 842, 421, 406, -245, -204 }, // 8ball_idle_left_0007
    { 2, 2, 772, 416, 385, -243, -203 }, // 8ball_idle_left_0008
    { 2, 2, 2, 419, 366, -244, -203 }, // 8ball_idle_left_0009
    { 2, 418, 1514, 414, 362, -240, -204 }, // 8ball_idle_left_0010
    { 2, 844, 2, 418, 358, -243, -203 }, // 8ball_idle_left_0011
    { 2, 2, 1514, 414, 367, -236, -204 }, // 8ball_idle_left_0012
    { 2, 842, 362, 416, 400, -239, -203 }, // 8ball_idle_left_0013
    { 3, 404, 392, 410, 388, -235, -201 }, // 8ball_idle_left_0014
    { 3, 1227, 410, 409, 403, -236, -202 }, // 8ball_idle_left_0015
    { 3, 1638, 410, 408, 405, -233, -203 }, // 8ball_idle_left_0016
    { 2, 1244, 1131, 408, 413, -233, -202 }, // 8ball_idle_left_0017
    { 3, 816, 404, 409, 406, -235, -204 }, // 8ball_idle_left_0018
    { 3, 413, 812, 409, 400, -235, -204 }, // 8ball_idle_left_0019
    { 2, 1244, 1546, 413, 384, -236, -204 }, // 8ball_idle_left_0020
    { 3, 1234, 815, 402, 401, -230, -200 }, // 8ball_idle_trans_m_to_l_0007
    { 3, 803, 1612, 394, 390, -224, -201 }, // 8ball_idle_trans_m_to_l_0006
    { 4, 381, 2, 386, 380, -216, -202 }, // 8ball_idle_trans_m_to_l_0005
    { 4, 394, 384, 379, 384, -205, -219 }, // 8ball_idle_trans_m_to_l_0004
    { 4, 2, 1552, 380, 374, -200, -200 }, // 8ball_idle_trans_m_to_l_0003
    { 4, 384, 1552, 379, 379, -197, -201 }, // 8ball_idle_trans_m_to_l_0002
    { 3, 413, 1214, 382, 399, -191, -204 }, // 8ball_idle_trans_m_to_l_0001
    { 2, 1659, 1542, 382, 399, -192, -204 }, // 8ball_idle_trans_r_to_m_0007
    { 4, 769, 2, 380, 379, -184, -201 }, // 8ball_idle_trans_r_to_m_0006
    { 4, 389, 1165, 379, 374, -181, -200 }, // 8ball_idle_trans_r_to_m_0005
    { 4, 366, 779, 379, 384, -176, -219 }, // 8ball_idle_trans_r_to_m_0004
    { 1, 1657, 828, 386, 380, -172, -202 }, // 8ball_idle_trans_r_to_m_0003
    { 3, 797, 1220, 394, 390, -172, -201 }, // 8ball_idle_trans_r_to_m_0002
    { 3, 1638, 817, 401, 401, -173, -200 }, // 8ball_idle_trans_r_to_m_0001
    { 0, 1580, 666, 384, 447, -193, -204 }, // 8ball_shoot_0001
    { 0, 1580, 214, 385, 450, -195, -203 }, // 8ball_shoot_0002
    { 0, 1195, 1092, 378, 447, -190, -203 }, // 8ball_shoot_0003
    { 0, 1584, 1115, 370, 443, -189, -206 }, // 8ball_shoot_0004
    { 1, 2, 441, 358, 436, -183, -204 }, // 8ball_shoot_0005
    { 1, 389, 2, 351, 425, -178, -204 }, // 8ball_shoot_0006
    { 2, 1683, 2, 362, 414, -183, -215 }, // 8ball_shoot_0007
    { 2, 1654, 1131, 383, 409, -195, -233 }, // 8ball_shoot_0008
    { 3, 413, 1615, 388, 398, -198, -227 }, // 8ball_shoot_0009
    { 3, 1234, 1218, 401, 388, -204, -222 }, // 8ball_shoot_0010
    { 2, 1683, 2, 362, 414, -183, -215 }, // 8ball_shoot_0007
    { 1, 389, 2, 351, 425, -178, -204 }, // 8ball_shoot_0006
    { 1, 2, 441, 358, 436, -183, -204 }, // 8ball_shoot_0005
    { 0, 1584, 1115, 370, 443, -189, -206 }, // 8ball_shoot_0004
    { 0, 1195, 1092, 378, 447, -190, -203 }, // 8ball_shoot_0003
    { 0, 1192, 639, 386, 451, -193, -204 }, // 8ball_idle_middle_0003
    { 0, 2, 1308, 391, 650, -192, -211 }, // 8ball_death_0001
    { 0, 800, 651, 390, 645, -192, -210 }, // 8ball_death_0002
    { 0, 405, 656, 393, 648, -191, -210 }, // 8ball_death_0003
    { 0, 395, 1308, 400, 649, -193, -210 }, // 8ball_death_0004
    { 0, 406, 2, 399, 647, -193, -212 }, // 8ball_death_0005
    { 0, 2, 656, 401, 650, -194, -212 }, // 8ball_death_0006
    { 0, 2, 2, 402, 652, -198, -213 }, // 8ball_death_0007
    { 0, 797, 1306, 396, 647, -197, -212 }, // 8ball_death_0008
    { 5, 1212, 2, 163, 163, -84, -93 }, // kd_8ball_cue_man_a_rightside_up_smash_0001
    { 4, 1746, 1007, 174, 172, -87, -99 }, // kd_8ball_cue_man_a_rightside_up_smash_0002
    { 4, 1746, 845, 175, 160, -89, -93 }, // kd_8ball_cue_man_a_rightside_up_smash_0003
    { 5, 1679, 289, 153, 130, -79, -74 }, // kd_8ball_cue_man_a_rightside_up_smash_0004
    { 4, 1531, 703, 176, 159, -91, -89 }, // kd_8ball_cue_man_a_rightside_up_smash_0005
    { 4, 1746, 147, 180, 172, -93, -97 }, // kd_8ball_cue_man_a_rightside_up_smash_0006
    { 5, 2, 460, 165, 164, -84, -91 }, // kd_8ball_cue_man_a_rightside_up_smash_0007
    { 5, 1216, 1004, 142, 140, -74, -80 }, // kd_8ball_cue_man_a_rightside_up_smash_0008
    { 5, 1216, 1004, 142, 140, -74, -80 }, // kd_8ball_cue_man_a_rightside_up_smash_0008
    { 4, 1126, 1097, 195, 155, -100, -72 }, // kd_8ball_cue_man_a_rightside_up_smash_0010
    { 4, 973, 1900, 204, 132, -105, -47 }, // kd_8ball_cue_man_a_rightside_up_smash_0009
    { 4, 1126, 1097, 195, 155, -100, -72 }, // kd_8ball_cue_man_a_rightside_up_smash_0010
    { 4, 973, 1900, 204, 132, -105, -47 }, // kd_8ball_cue_man_a_rightside_up_smash_0009
    { 4, 1851, 1328, 172, 147, -84, -68 }, // kd_8ball_cue_man_a_rightside_up_smash_0011
    { 5, 2, 308, 166, 150, -82, -71 }, // kd_8ball_cue_man_a_rightside_up_smash_0012
    { 5, 2, 308, 166, 150, -82, -71 }, // kd_8ball_cue_man_a_rightside_up_smash_0012
    { 4, 1563, 2, 181, 175, -79, -66 }, // kd_8ball_cue_man_a_idle_boil_0001
    { 5, 1516, 430, 149, 142, -78, -66 }, // kd_8ball_cue_man_a_idle_boil_0002
    { 5, 1278, 862, 146, 140, -77, -64 }, // kd_8ball_cue_man_a_idle_boil_0003
    { 4, 1693, 1359, 155, 139, -80, -61 }, // kd_8ball_cue_man_a_jump_0001
    { 5, 1362, 289, 158, 136, -81, -57 }, // kd_8ball_cue_man_a_jump_0002
    { 5, 1377, 2, 162, 135, -82, -55 }, // kd_8ball_cue_man_a_jump_0003
    { 5, 1377, 2, 162, 135, -82, -55 }, // kd_8ball_cue_man_a_jump_0003
    { 4, 1693, 1359, 155, 139, -80, -61 }, // kd_8ball_cue_man_a_jump_0001
    { 5, 893, 883, 141, 141, -73, -80 }, // kd_8ball_cue_man_a_jump_boil_0001
    { 5, 501, 595, 141, 142, -73, -78 }, // kd_8ball_cue_man_a_jump_boil_0002
    { 5, 1322, 1160, 140, 140, -72, -78 }, // kd_8ball_cue_man_a_jump_boil_0003
    { 5, 512, 280, 166, 161, -86, -91 }, // kd_8ball_cue_man_a_jump_turn_0001
    { 4, 1547, 528, 176, 173, -86, -99 }, // kd_8ball_cue_man_a_jump_turn_0002
    { 4, 1499, 1201, 174, 157, -86, -90 }, // kd_8ball_cue_man_a_jump_turn_0003
    { 5, 840, 477, 152, 132, -78, -73 }, // kd_8ball_cue_man_a_jump_turn_0004
    { 4, 1121, 1500, 197, 161, -112, -92 }, // kd_8ball_cue_man_a_jump_turn_0005
    { 4, 1320, 1568, 182, 172, -94, -98 }, // kd_8ball_cue_man_a_jump_turn_0006
    { 5, 2, 143, 168, 163, -87, -93 }, // kd_8ball_cue_man_a_jump_turn_0007
    { 5, 1479, 574, 138, 148, -73, -84 }, // kd_8ball_cue_man_a_jump_upsidedown_boil_0001
    { 5, 994, 589, 142, 148, -76, -84 }, // kd_8ball_cue_man_a_jump_upsidedown_boil_0002
    { 5, 1811, 586, 140, 147, -73, -84 }, // kd_8ball_cue_man_a_jump_upsidedown_boil_0003
    { 4, 1151, 136, 204, 130, -102, -38 }, // kd_8ball_cue_man_a_upsidedown_smash_0002
    { 2, 1677, 999, 218, 130, -111, -36 }, // kd_8ball_cue_man_a_upsidedown_smash_0001
    { 4, 1151, 136, 204, 130, -102, -38 }, // kd_8ball_cue_man_a_upsidedown_smash_0002
    { 2, 1677, 999, 218, 130, -111, -36 }, // kd_8ball_cue_man_a_upsidedown_smash_0001
    { 4, 1562, 1742, 182, 143, -94, -58 }, // kd_8ball_cue_man_a_upsidedown_smash_0003
    { 4, 1862, 1626, 172, 145, -90, -61 }, // kd_8ball_cue_man_a_upsidedown_smash_0004
    { 5, 1702, 139, 158, 148, -83, -66 }, // kd_8ball_cue_man_a_upsidedown_smash_boil_0001
    { 5, 510, 443, 163, 150, -86, -68 }, // kd_8ball_cue_man_a_upsidedown_smash_boil_0002
    { 5, 1869, 2, 161, 148, -86, -67 }, // kd_8ball_cue_man_a_upsidedown_smash_boil_0003
    { 5, 524, 137, 169, 141, -88, -59 }, // kd_8ball_cue_man_a_upsidedown_jump_0001
    { 5, 2, 2, 172, 139, -89, -55 }, // kd_8ball_cue_man_a_upsidedown_jump_0002
    { 3, 220, 1909, 172, 133, -89, -50 }, // kd_8ball_cue_man_a_upsidedown_jump_0003
    { 3, 220, 1909, 172, 133, -89, -50 }, // kd_8ball_cue_man_a_upsidedown_jump_0003
    { 5, 524, 137, 169, 141, -88, -59 }, // kd_8ball_cue_man_a_upsidedown_jump_0001
    { 5, 336, 621, 141, 142, -73, -80 }, // kd_8ball_cue_man_a_upsidedown_jump_boil_0001
    { 5, 479, 739, 136, 142, -71, -78 }, // kd_8ball_cue_man_a_upsidedown_jump_boil_0002
    { 5, 1569, 996, 142, 142, -74, -79 }, // kd_8ball_cue_man_a_upsidedown_jump_boil_0003
    { 5, 1426, 873, 141, 143, -73, -80 }, // kd_8ball_cue_man_a_upsidedown_jump_boil_0004
    { 5, 1034, 154, 163, 163, -84, -93 }, // kd_8ball_cue_man_b_rightside_up_smash_0001
    { 4, 1523, 1026, 174, 172, -87, -99 }, // kd_8ball_cue_man_b_rightside_up_smash_0002
    { 4, 1531, 864, 175, 160, -89, -93 }, // kd_8ball_cue_man_b_rightside_up_smash_0003
    { 5, 1173, 455, 153, 130, -79, -74 }, // kd_8ball_cue_man_b_rightside_up_smash_0004
    { 4, 1353, 704, 176, 159, -91, -89 }, // kd_8ball_cue_man_b_rightside_up_smash_0005
    { 4, 1554, 179, 180, 172, -93, -97 }, // kd_8ball_cue_man_b_rightside_up_smash_0006
    { 5, 169, 460, 165, 164, -84, -91 }, // kd_8ball_cue_man_b_rightside_up_smash_0007
    { 5, 1360, 1018, 142, 140, -74, -80 }, // kd_8ball_cue_man_b_rightside_up_smash_0008
    { 5, 1360, 1018, 142, 140, -74, -80 }, // kd_8ball_cue_man_b_rightside_up_smash_0008
    { 4, 1126, 1254, 195, 155, -100, -72 }, // kd_8ball_cue_man_b_rightside_up_smash_0010
    { 4, 1121, 963, 204, 132, -105, -47 }, // kd_8ball_cue_man_b_rightside_up_smash_0009
    { 4, 1126, 1254, 195, 155, -100, -72 }, // kd_8ball_cue_man_b_rightside_up_smash_0010
    { 4, 1121, 963, 204, 132, -105, -47 }, // kd_8ball_cue_man_b_rightside_up_smash_0009
    { 4, 1688, 1519, 172, 147, -84, -68 }, // kd_8ball_cue_man_b_rightside_up_smash_0011
    { 5, 1043, 2, 167, 150, -82, -71 }, // kd_8ball_cue_man_b_rightside_up_smash_0012
    { 5, 1043, 2, 167, 150, -82, -71 }, // kd_8ball_cue_man_b_rightside_up_smash_0012
    { 4, 1547, 353, 179, 173, -79, -66 }, // kd_8ball_cue_man_b_idle_boil_0001
    { 5, 1328, 568, 149, 142, -78, -66 }, // kd_8ball_cue_man_b_idle_boil_0002
    { 5, 1761, 735, 146, 140, -77, -64 }, // kd_8ball_cue_man_b_idle_boil_0003
    { 5, 1522, 289, 155, 139, -80, -61 }, // kd_8ball_cue_man_b_jump_0001
    { 5, 1199, 317, 158, 136, -81, -57 }, // kd_8ball_cue_man_b_jump_0002
    { 5, 1541, 2, 162, 135, -82, -55 }, // kd_8ball_cue_man_b_jump_0003
    { 5, 1541, 2, 162, 135, -82, -55 }, // kd_8ball_cue_man_b_jump_0003
    { 5, 1522, 289, 155, 139, -80, -61 }, // kd_8ball_cue_man_b_jump_0001
    { 5, 1036, 1025, 141, 141, -73, -80 }, // kd_8ball_cue_man_b_jump_boil_0001
    { 5, 644, 595, 141, 142, -73, -78 }, // kd_8ball_cue_man_b_jump_boil_0002
    { 5, 2, 626, 140, 140, -72, -78 }, // kd_8ball_cue_man_b_jump_boil_0003
    { 5, 342, 306, 166, 161, -86, -91 }, // kd_8ball_cue_man_b_jump_turn_0001
    { 4, 1353, 529, 176, 173, -86, -99 }, // kd_8ball_cue_man_b_jump_turn_0002
    { 4, 1517, 1360, 174, 157, -86, -90 }, // kd_8ball_cue_man_b_jump_turn_0003
    { 5, 1834, 302, 152, 132, -78, -73 }, // kd_8ball_cue_man_b_jump_turn_0004
    { 4, 1121, 1663, 197, 161, -112, -92 }, // kd_8ball_cue_man_b_jump_turn_0005
    { 4, 1378, 1742, 182, 172, -94, -98 }, // kd_8ball_cue_man_b_jump_turn_0006
    { 5, 342, 143, 168, 161, -87, -93 }, // kd_8ball_cue_man_b_jump_turn_0007
    { 5, 1319, 712, 138, 148, -73, -84 }, // kd_8ball_cue_man_b_jump_upsidedown_boil_0001
    { 5, 1833, 436, 142, 148, -76, -84 }, // kd_8ball_cue_man_b_jump_upsidedown_boil_0002
    { 5, 1619, 705, 140, 147, -73, -84 }, // kd_8ball_cue_man_b_jump_upsidedown_boil_0003
    { 4, 1341, 268, 204, 130, -102, -38 }, // kd_8ball_cue_man_b_upsidedown_smash_0002
    { 3, 2, 1909, 216, 130, -109, -36 }, // kd_8ball_cue_man_b_upsidedown_smash_0001
    { 4, 1341, 268, 204, 130, -102, -38 }, // kd_8ball_cue_man_b_upsidedown_smash_0002
    { 3, 2, 1909, 216, 130, -109, -36 }, // kd_8ball_cue_man_b_upsidedown_smash_0001
    { 4, 1562, 1887, 182, 143, -94, -58 }, // kd_8ball_cue_man_b_upsidedown_smash_0003
    { 4, 1851, 1181, 173, 145, -91, -61 }, // kd_8ball_cue_man_b_upsidedown_smash_0004
    { 5, 1540, 139, 160, 148, -84, -66 }, // kd_8ball_cue_man_b_upsidedown_smash_boil_0001
    { 5, 675, 443, 163, 150, -86, -68 }, // kd_8ball_cue_man_b_upsidedown_smash_boil_0002
    { 5, 1377, 139, 161, 148, -86, -67 }, // kd_8ball_cue_man_b_upsidedown_smash_boil_0003
    { 5, 872, 2, 169, 142, -88, -59 }, // kd_8ball_cue_man_b_upsidedown_jump_0001
    { 5, 176, 2, 172, 139, -89, -55 }, // kd_8ball_cue_man_b_upsidedown_jump_0002
    { 5, 524, 2, 172, 133, -89, -50 }, // kd_8ball_cue_man_b_upsidedown_jump_0003
    { 5, 524, 2, 172, 133, -89, -50 }, // kd_8ball_cue_man_b_upsidedown_jump_0003
    { 5, 872, 2, 169, 142, -88, -59 }, // kd_8ball_cue_man_b_upsidedown_jump_0001
    { 5, 787, 611, 141, 142, -73, -80 }, // kd_8ball_cue_man_b_upsidedown_jump_boil_0001
    { 5, 617, 739, 136, 142, -71, -78 }, // kd_8ball_cue_man_b_upsidedown_jump_boil_0002
    { 5, 1713, 1022, 142, 142, -74, -79 }, // kd_8ball_cue_man_b_upsidedown_jump_boil_0003
    { 5, 1749, 877, 141, 143, -73, -80 }, // kd_8ball_cue_man_b_upsidedown_jump_boil_0004
    { 5, 848, 312, 163, 163, -84, -93 }, // kd_8ball_cue_man_c_rightside_up_smash_0001
    { 4, 1327, 1027, 174, 172, -87, -99 }, // kd_8ball_cue_man_c_rightside_up_smash_0002
    { 4, 1346, 865, 175, 160, -89, -93 }, // kd_8ball_cue_man_c_rightside_up_smash_0003
    { 5, 1013, 457, 153, 130, -79, -74 }, // kd_8ball_cue_man_c_rightside_up_smash_0004
    { 4, 1323, 1201, 174, 159, -89, -89 }, // kd_8ball_cue_man_c_rightside_up_smash_0005
    { 4, 1746, 321, 180, 172, -93, -97 }, // kd_8ball_cue_man_c_rightside_up_smash_0006
    { 5, 866, 146, 166, 164, -84, -91 }, // kd_8ball_cue_man_c_rightside_up_smash_0007
    { 5, 1504, 1140, 142, 140, -74, -80 }, // kd_8ball_cue_man_c_rightside_up_smash_0008
    { 5, 1504, 1140, 142, 140, -74, -80 }, // kd_8ball_cue_man_c_rightside_up_smash_0008
    { 4, 1320, 1411, 195, 155, -100, -72 }, // kd_8ball_cue_man_c_rightside_up_smash_0010
    { 4, 1151, 2, 204, 132, -105, -47 }, // kd_8ball_cue_man_c_rightside_up_smash_0009
    { 4, 1320, 1411, 195, 155, -100, -72 }, // kd_8ball_cue_man_c_rightside_up_smash_0010
    { 4, 1151, 2, 204, 132, -105, -47 }, // kd_8ball_cue_man_c_rightside_up_smash_0009
    { 4, 1862, 1477, 172, 147, -84, -68 }, // kd_8ball_cue_man_c_rightside_up_smash_0011
    { 5, 170, 308, 166, 150, -82, -71 }, // kd_8ball_cue_man_c_rightside_up_smash_0012
    { 5, 170, 308, 166, 150, -82, -71 }, // kd_8ball_cue_man_c_rightside_up_smash_0012
    { 4, 1746, 495, 179, 173, -79, -66 }, // kd_8ball_cue_man_c_idle_boil_0001
    { 5, 1168, 587, 149, 142, -78, -66 }, // kd_8ball_cue_man_c_idle_boil_0002
    { 5, 1601, 854, 146, 140, -77, -64 }, // kd_8ball_cue_man_c_idle_boil_0003
    { 5, 1359, 427, 155, 139, -80, -61 }, // kd_8ball_cue_man_c_jump_0001
    { 5, 1013, 319, 158, 136, -81, -57 }, // kd_8ball_cue_man_c_jump_0002
    { 5, 1705, 2, 162, 135, -82, -55 }, // kd_8ball_cue_man_c_jump_0003
    { 5, 1705, 2, 162, 135, -82, -55 }, // kd_8ball_cue_man_c_jump_0003
    { 5, 1359, 427, 155, 139, -80, -61 }, // kd_8ball_cue_man_c_jump_0001
    { 5, 1179, 1146, 141, 141, -73, -80 }, // kd_8ball_cue_man_c_jump_boil_0001
    { 5, 930, 739, 141, 142, -73, -78 }, // kd_8ball_cue_man_c_jump_boil_0002
    { 5, 144, 626, 140, 140, -72, -78 }, // kd_8ball_cue_man_c_jump_boil_0003
    { 5, 680, 280, 166, 161, -86, -91 }, // kd_8ball_cue_man_c_jump_turn_0001
    { 4, 1746, 670, 176, 173, -86, -99 }, // kd_8ball_cue_man_c_jump_turn_0002
    { 4, 1675, 1200, 174, 157, -86, -90 }, // kd_8ball_cue_man_c_jump_turn_0003
    { 5, 1679, 421, 152, 132, -78, -73 }, // kd_8ball_cue_man_c_jump_turn_0004
    { 4, 1179, 1826, 197, 161, -112, -92 }, // kd_8ball_cue_man_c_jump_turn_0005
    { 4, 1504, 1568, 182, 172, -94, -98 }, // kd_8ball_cue_man_c_jump_turn_0006
    { 5, 172, 143, 168, 163, -87, -93 }, // kd_8ball_cue_man_c_jump_turn_0007
    { 5, 1138, 731, 138, 148, -73, -84 }, // kd_8ball_cue_man_c_jump_upsidedown_boil_0001
    { 5, 1667, 555, 142, 148, -76, -84 }, // kd_8ball_cue_man_c_jump_upsidedown_boil_0002
    { 5, 1459, 724, 140, 147, -73, -84 }, // kd_8ball_cue_man_c_jump_upsidedown_boil_0003
    { 4, 765, 1900, 206, 130, -104, -38 }, // kd_8ball_cue_man_c_upsidedown_smash_0002
    { 4, 1135, 601, 216, 130, -109, -36 }, // kd_8ball_cue_man_c_upsidedown_smash_0001
    { 4, 765, 1900, 206, 130, -104, -38 }, // kd_8ball_cue_man_c_upsidedown_smash_0002
    { 4, 1135, 601, 216, 130, -109, -36 }, // kd_8ball_cue_man_c_upsidedown_smash_0001
    { 4, 1746, 2, 182, 143, -94, -58 }, // kd_8ball_cue_man_c_upsidedown_smash_0003
    { 4, 1746, 1773, 172, 145, -90, -61 }, // kd_8ball_cue_man_c_upsidedown_smash_0004
    { 5, 1862, 152, 158, 148, -83, -66 }, // kd_8ball_cue_man_c_upsidedown_smash_boil_0001
    { 5, 336, 469, 163, 150, -86, -68 }, // kd_8ball_cue_man_c_upsidedown_smash_boil_0002
    { 5, 1199, 167, 161, 148, -86, -67 }, // kd_8ball_cue_man_c_upsidedown_smash_boil_0003
    { 5, 695, 137, 169, 141, -88, -59 }, // kd_8ball_cue_man_c_upsidedown_jump_0001
    { 5, 350, 2, 172, 139, -89, -55 }, // kd_8ball_cue_man_c_upsidedown_jump_0002
    { 5, 698, 2, 172, 133, -89, -50 }, // kd_8ball_cue_man_c_upsidedown_jump_0003
    { 5, 698, 2, 172, 133, -89, -50 }, // kd_8ball_cue_man_c_upsidedown_jump_0003
    { 5, 695, 137, 169, 141, -88, -59 }, // kd_8ball_cue_man_c_upsidedown_jump_0001
    { 5, 1073, 881, 141, 142, -73, -80 }, // kd_8ball_cue_man_c_upsidedown_jump_boil_0001
    { 5, 755, 755, 136, 142, -71, -78 }, // kd_8ball_cue_man_c_upsidedown_jump_boil_0002
    { 5, 1857, 1022, 142, 142, -74, -79 }, // kd_8ball_cue_man_c_upsidedown_jump_boil_0003
    { 5, 1892, 877, 141, 143, -73, -80 }, // kd_8ball_cue_man_c_upsidedown_jump_boil_0004
    { 0, 1195, 2, 471, 210, -235, -106 }, // 8ball_portal_effect_0001
    { 0, 807, 426, 469, 211, -235, -106 }, // 8ball_portal_effect_0002
    { 0, 807, 214, 471, 210, -235, -106 }, // 8ball_portal_effect_0003
    { 2, 2, 1883, 271, 154, -133, -12 }, // 8ball_death_splash_0006
    { 1, 1695, 1668, 314, 187, -138, -25 }, // 8ball_death_splash_0007
    { 1, 1695, 1210, 349, 227, -160, -44 }, // 8ball_death_splash_0008
    { 2, 1677, 808, 279, 189, -167, -50 }, // 8ball_death_splash_0009
    { 0, 807, 2, 349, 157, -190, 0 }, // 8ball_death_splash_0010
    { 2, 2, 1350, 272, 154, -156, -12 }, // 8ball_death_splash_0001
    { 1, 1695, 1857, 314, 187, -194, -25 }, // 8ball_death_splash_0002
    { 1, 1695, 1439, 348, 227, -206, -44 }, // 8ball_death_splash_0003
    { 2, 2, 1159, 279, 189, -130, -50 }, // 8ball_death_splash_0004
    { 0, 1668, 2, 350, 157, -177, 0 }, // 8ball_death_splash_0005
    { 2, 2, 1350, 272, 154, -156, -12 }, // 8ball_death_splash_0001
    { 1, 1695, 1857, 314, 187, -194, -25 }, // 8ball_death_splash_0002
    { 1, 1695, 1439, 348, 227, -206, -44 }, // 8ball_death_splash_0003
    { 2, 2, 1159, 279, 189, -130, -50 }, // 8ball_death_splash_0004
    { 0, 1668, 2, 350, 157, -177, 0 }, // 8ball_death_splash_0005
    { 2, 2, 1883, 271, 154, -133, -12 }, // 8ball_death_splash_0006
    { 1, 1695, 1668, 314, 187, -138, -25 }, // 8ball_death_splash_0007
    { 1, 1695, 1210, 349, 227, -160, -44 }, // 8ball_death_splash_0008
    { 2, 1677, 808, 279, 189, -167, -50 }, // 8ball_death_splash_0009
    { 0, 807, 2, 349, 157, -190, 0 }, // 8ball_death_splash_0010
    { 0, 1064, 1955, 108, 19, -59, 54 }, // kd_8ball_cue_men_jump_shadow_0001
    { 0, 535, 2032, 85, 13, -48, 57 }, // kd_8ball_cue_men_jump_shadow_0002
    { 0, 622, 2038, 62, 7, -35, 60 }, // kd_8ball_cue_men_jump_shadow_0003
    { 0, 797, 1955, 1, 1, 0, 0 }, // (vacio)
    { 1, 1273, 2015, 140, 26, -70, -47 }, // kd_8ball_cue_man_dust_back_0001
    { 2, 275, 1883, 139, 25, -68, -49 }, // kd_8ball_cue_man_dust_back_0002
    { 0, 1904, 2002, 141, 25, -69, -54 }, // kd_8ball_cue_man_dust_back_0003
    { 0, 1760, 2002, 142, 25, -69, -56 }, // kd_8ball_cue_man_dust_back_0004
    { 1, 1415, 2015, 140, 22, -68, -58 }, // kd_8ball_cue_man_dust_back_0005
    { 1, 1416, 1990, 139, 21, -68, -58 }, // kd_8ball_cue_man_dust_back_0006
    { 1, 1273, 1990, 141, 23, -70, -60 }, // kd_8ball_cue_man_dust_back_0007
    { 0, 1567, 2027, 141, 19, -70, -58 }, // kd_8ball_cue_man_dust_back_0008
    { 2, 1513, 1932, 137, 20, -66, -60 }, // kd_8ball_cue_man_dust_back_0009
    { 2, 275, 1910, 137, 21, -67, -64 }, // kd_8ball_cue_man_dust_back_0010
    { 1, 1557, 1990, 135, 21, -67, -64 }, // kd_8ball_cue_man_dust_back_0011
    { 0, 1064, 1976, 6, 9, -65, -64 }, // kd_8ball_cue_man_dust_back_0012
    { 0, 1064, 1976, 6, 9, -65, -64 }, // kd_8ball_cue_man_dust_back_0012
    { 0, 1064, 1976, 6, 9, -65, -64 }, // kd_8ball_cue_man_dust_back_0012
    { 0, 1064, 1976, 6, 9, -65, -64 }, // kd_8ball_cue_man_dust_back_0012
    { 0, 1064, 1976, 6, 9, -65, -64 }, // kd_8ball_cue_man_dust_back_0012
    { 0, 797, 1955, 1, 1, 0, 0 }, // (vacio)
    { 2, 800, 1932, 255, 110, -129, -39 }, // kd_8ball_cue_man_dust_front_0001
    { 2, 539, 1943, 259, 97, -131, -42 }, // kd_8ball_cue_man_dust_front_0002
    { 0, 269, 1960, 264, 85, -133, -44 }, // kd_8ball_cue_man_dust_front_0003
    { 0, 1278, 499, 264, 96, -131, -70 }, // kd_8ball_cue_man_dust_front_0004
    { 0, 2, 1960, 265, 73, -132, -57 }, // kd_8ball_cue_man_dust_front_0005
    { 0, 800, 1955, 262, 72, -129, -61 }, // kd_8ball_cue_man_dust_front_0006
    { 0, 535, 1959, 263, 71, -130, -63 }, // kd_8ball_cue_man_dust_front_0007
    { 2, 275, 1943, 262, 69, -130, -65 }, // kd_8ball_cue_man_dust_front_0008
    { 2, 418, 1878, 257, 63, -126, -64 }, // kd_8ball_cue_man_dust_front_0009
    { 0, 1668, 161, 253, 51, -128, -56 }, // kd_8ball_cue_man_dust_front_0010
    { 0, 807, 161, 251, 51, -126, -59 }, // kd_8ball_cue_man_dust_front_0011
    { 0, 1064, 1987, 250, 49, -126, -59 }, // kd_8ball_cue_man_dust_front_0012
    { 0, 1316, 1987, 249, 47, -126, -59 }, // kd_8ball_cue_man_dust_front_0013
    { 2, 1057, 1943, 248, 60, -125, -61 }, // kd_8ball_cue_man_dust_front_0014
    { 0, 1278, 597, 245, 34, -123, -51 }, // kd_8ball_cue_man_dust_front_0015
    { 0, 1567, 2002, 191, 23, -126, -50 }, // kd_8ball_cue_man_dust_front_0016
    { 0, 1567, 2002, 191, 23, -126, -50 }, // kd_8ball_cue_man_dust_front_0016
    { 0, 1956, 1206, 87, 89, -42, -49 }, // 8ball_projectile_0005
    { 2, 283, 1257, 95, 91, -45, -48 }, // 8ball_projectile_0006
    { 4, 1746, 1668, 93, 96, -44, -50 }, // 8ball_projectile_0007
    { 2, 283, 1159, 95, 96, -44, -50 }, // 8ball_projectile_0008
    { 1, 308, 1727, 97, 99, -46, -51 }, // 8ball_projectile_0009
    { 4, 1151, 268, 94, 95, -44, -49 }, // 8ball_projectile_0010
    { 2, 1772, 1943, 96, 97, -45, -51 }, // 8ball_projectile_0011
    { 4, 98, 1933, 92, 94, -42, -48 }, // 8ball_projectile_0012
    { 0, 1956, 1115, 89, 89, -41, -47 }, // 8ball_projectile_0013
    { 4, 192, 1933, 91, 93, -41, -48 }, // 8ball_projectile_0014
    { 2, 1870, 1943, 96, 97, -46, -50 }, // 8ball_projectile_0015
    { 4, 2, 1933, 94, 95, -45, -48 }, // 8ball_projectile_0016
    { 1, 308, 1828, 97, 98, -46, -50 }, // 8ball_projectile_0017
    { 2, 1897, 999, 92, 97, -43, -51 }, // 8ball_projectile_0018
    { 1, 308, 1928, 96, 98, -46, -51 }, // 8ball_projectile_0019
    { 4, 1247, 268, 91, 95, -44, -50 }, // 8ball_projectile_0020
    { 0, 1967, 161, 78, 74, -38, -38 }, // 8ball_projectile_zap_0001
    { 0, 1956, 1297, 87, 80, -43, -41 }, // 8ball_projectile_zap_0002
    { 2, 1513, 1954, 98, 90, -50, -46 }, // 8ball_projectile_zap_0003
    { 2, 1652, 1943, 118, 102, -58, -51 }, // 8ball_projectile_zap_0004
    { 4, 1378, 1916, 164, 130, -82, -66 }, // 8ball_projectile_zap_0005
    { 4, 1357, 129, 195, 130, -98, -66 }, // 8ball_projectile_zap_0006
    { 4, 1341, 400, 204, 127, -102, -65 }, // 8ball_projectile_zap_0007
    { 4, 1357, 2, 204, 125, -102, -65 }, // 8ball_projectile_zap_0008
    { 2, 1307, 1932, 204, 110, -102, -55 }, // 8ball_projectile_zap_0009
    { 0, 797, 1955, 1, 1, 0, 0 }, // (vacio)
    { 0, 797, 1955, 1, 1, 0, 0 }, // (vacio)
    { 0, 797, 1955, 1, 1, 0, 0 }, // (vacio)
    { 0, 797, 1955, 1, 1, 0, 0 }, // (vacio)
    { 0, 797, 1955, 1, 1, 0, 0 }, // (vacio)
    { 0, 1525, 597, 43, 39, -20, -26 }, // 8ball_projectile_0001
    { 0, 1956, 1503, 52, 52, -22, -29 }, // 8ball_projectile_0002
    { 0, 1972, 1445, 56, 56, -26, -30 }, // 8ball_projectile_0003
    { 0, 1972, 1379, 62, 64, -27, -34 }, // 8ball_projectile_0004
    { 2, 1772, 1943, 96, 97, -45, -51 }, // 8ball_projectile_0011
    { 4, 98, 1933, 92, 94, -42, -48 }, // 8ball_projectile_0012
    { 0, 1956, 1115, 89, 89, -41, -47 }, // 8ball_projectile_0013
    { 4, 192, 1933, 91, 93, -41, -48 }, // 8ball_projectile_0014
    { 2, 1870, 1943, 96, 97, -46, -50 }, // 8ball_projectile_0015
    { 4, 2, 1933, 94, 95, -45, -48 }, // 8ball_projectile_0016
    { 1, 308, 1828, 97, 98, -46, -50 }, // 8ball_projectile_0017
    { 2, 1897, 999, 92, 97, -43, -51 }, // 8ball_projectile_0018
    { 1, 308, 1928, 96, 98, -46, -51 }, // 8ball_projectile_0019
    { 4, 1247, 268, 91, 95, -44, -50 }, // 8ball_projectile_0020
    { 2, 276, 1350, 140, 150, -69, -93 }, // kd_8ball_attack_fx_0001
    { 4, 1135, 383, 204, 216, -98, -127 }, // kd_8ball_attack_fx_0002
    { 0, 1280, 214, 267, 283, -130, -154 }, // kd_8ball_attack_fx_0003
    { 1, 2, 1727, 304, 311, -146, -169 }, // kd_8ball_attack_fx_0004
    { 1, 427, 1698, 332, 345, -161, -182 }, // kd_8ball_attack_fx_0005
    { 4, 747, 770, 372, 369, -187, -193 }, // kd_8ball_attack_fx_0006
    { 4, 2, 2, 377, 391, -183, -199 }, // kd_8ball_attack_fx_0007
    { 3, 2, 2, 400, 411, -192, -204 }, // kd_8ball_attack_fx_0008
    { 0, 797, 1955, 1, 1, 0, 0 }, // (vacio)
    { 4, 1121, 742, 223, 219, -114, -111 }, // death_card_mugshot_8ball
    { 7, 2, 974, 177, 180, -89, -103 }, // lit 8ball_intro_boil_0001
    { 7, 2, 1156, 178, 179, -90, -104 }, // lit 8ball_intro_boil_0002
    { 7, 181, 974, 178, 179, -90, -104 }, // lit 8ball_intro_boil_0003
    { 6, 1423, 197, 179, 180, -89, -103 }, // lit 8ball_intro_0001
    { 6, 199, 1866, 180, 179, -90, -104 }, // lit 8ball_intro_0002
    { 7, 2, 2, 182, 194, -90, -118 }, // lit 8ball_intro_0003
    { 6, 1858, 1384, 184, 195, -89, -118 }, // lit 8ball_intro_0004
    { 6, 1858, 1187, 188, 195, -90, -120 }, // lit 8ball_intro_0005
    { 6, 1797, 1594, 190, 197, -90, -122 }, // lit 8ball_intro_0006
    { 7, 2, 198, 193, 192, -89, -115 }, // lit 8ball_intro_0007
    { 6, 1797, 1793, 196, 192, -90, -117 }, // lit 8ball_intro_0008
    { 6, 1447, 1392, 201, 195, -90, -120 }, // lit 8ball_intro_0009
    { 6, 1409, 1589, 201, 180, -89, -103 }, // lit 8ball_intro_0010
    { 6, 1241, 1213, 204, 179, -90, -104 }, // lit 8ball_intro_0011
    { 6, 999, 1865, 205, 179, -90, -104 }, // lit 8ball_intro_0012
    { 6, 999, 1683, 205, 180, -89, -103 }, // lit 8ball_intro_0013
    { 6, 1194, 184, 209, 186, -89, -102 }, // lit 8ball_idle_right_0001
    { 6, 786, 1625, 211, 193, -90, -102 }, // lit 8ball_idle_right_0002
    { 6, 822, 1066, 210, 203, -87, -102 }, // lit 8ball_idle_right_0003
    { 6, 396, 1212, 211, 206, -90, -103 }, // lit 8ball_idle_right_0004
    { 6, 978, 2, 211, 209, -89, -102 }, // lit 8ball_idle_right_0005
    { 6, 398, 882, 211, 206, -89, -103 }, // lit 8ball_idle_right_0006
    { 6, 592, 1420, 211, 203, -89, -102 }, // lit 8ball_idle_right_0007
    { 6, 1405, 2, 208, 193, -87, -102 }, // lit 8ball_idle_right_0008
    { 6, 805, 1295, 211, 184, -89, -102 }, // lit 8ball_idle_right_0009
    { 6, 1615, 196, 208, 181, -88, -102 }, // lit 8ball_idle_right_0010
    { 6, 982, 213, 210, 180, -89, -102 }, // lit 8ball_idle_right_0011
    { 6, 1825, 2, 208, 184, -90, -102 }, // lit 8ball_idle_right_0012
    { 6, 805, 621, 209, 201, -90, -102 }, // lit 8ball_idle_right_0013
    { 6, 1436, 607, 206, 195, -89, -101 }, // lit 8ball_idle_right_0014
    { 6, 1449, 1188, 204, 202, -87, -101 }, // lit 8ball_idle_right_0015
    { 6, 1644, 778, 205, 203, -89, -102 }, // lit 8ball_idle_right_0016
    { 6, 1423, 379, 205, 207, -89, -101 }, // lit 8ball_idle_right_0017
    { 6, 1435, 804, 205, 203, -88, -102 }, // lit 8ball_idle_right_0018
    { 6, 1034, 1173, 205, 200, -88, -102 }, // lit 8ball_idle_right_0019
    { 6, 1615, 2, 208, 192, -90, -102 }, // lit 8ball_idle_right_0020
    { 6, 1655, 1188, 201, 201, -87, -100 }, // lit 8ball_idle_trans_r_to_m_0001
    { 6, 1399, 1792, 197, 196, -86, -101 }, // lit 8ball_idle_trans_r_to_m_0002
    { 7, 186, 2, 193, 190, -86, -101 }, // lit 8ball_idle_trans_r_to_m_0003
    { 7, 2, 392, 190, 193, -88, -110 }, // lit 8ball_idle_trans_r_to_m_0004
    { 7, 381, 2, 190, 187, -91, -100 }, // lit 8ball_idle_trans_r_to_m_0005
    { 7, 194, 392, 190, 190, -92, -101 }, // lit 8ball_idle_trans_r_to_m_0006
    { 6, 1206, 1792, 191, 200, -96, -102 }, // lit 8ball_idle_trans_r_to_m_0007
    { 6, 407, 2, 193, 220, -97, -102 }, // lit 8ball_idle_middle_0001
    { 6, 396, 658, 194, 222, -98, -101 }, // lit 8ball_idle_middle_0002
    { 6, 199, 1638, 194, 226, -97, -102 }, // lit 8ball_idle_middle_0003
    { 6, 784, 2, 192, 217, -97, -101 }, // lit 8ball_idle_middle_0004
    { 6, 1017, 395, 193, 209, -97, -101 }, // lit 8ball_idle_middle_0005
    { 6, 786, 221, 194, 212, -98, -101 }, // lit 8ball_idle_middle_0006
    { 6, 395, 1540, 195, 214, -97, -100 }, // lit 8ball_idle_middle_0007
    { 6, 591, 224, 193, 219, -97, -102 }, // lit 8ball_idle_middle_0008
    { 6, 1206, 1590, 192, 200, -96, -102 }, // lit 8ball_idle_trans_m_to_l_0001
    { 7, 197, 194, 190, 190, -99, -101 }, // lit 8ball_idle_trans_m_to_l_0002
    { 7, 194, 584, 190, 187, -100, -100 }, // lit 8ball_idle_trans_m_to_l_0003
    { 7, 2, 587, 190, 193, -103, -110 }, // lit 8ball_idle_trans_m_to_l_0004
    { 7, 2, 782, 193, 190, -108, -101 }, // lit 8ball_idle_trans_m_to_l_0005
    { 6, 1598, 1771, 197, 196, -112, -101 }, // lit 8ball_idle_trans_m_to_l_0006
    { 6, 1655, 1391, 201, 201, -115, -100 }, // lit 8ball_idle_trans_m_to_l_0007
    { 6, 1212, 372, 209, 186, -121, -102 }, // lit 8ball_idle_left_0001
    { 6, 786, 1820, 211, 193, -122, -102 }, // lit 8ball_idle_left_0002
    { 6, 609, 1090, 211, 203, -124, -102 }, // lit 8ball_idle_left_0003
    { 6, 591, 445, 212, 206, -122, -103 }, // lit 8ball_idle_left_0004
    { 6, 573, 1756, 211, 209, -123, -102 }, // lit 8ball_idle_left_0005
    { 6, 592, 653, 211, 206, -123, -103 }, // lit 8ball_idle_left_0006
    { 6, 611, 861, 211, 203, -123, -102 }, // lit 8ball_idle_left_0007
    { 6, 1016, 621, 209, 193, -122, -102 }, // lit 8ball_idle_left_0008
    { 6, 805, 435, 210, 184, -122, -102 }, // lit 8ball_idle_left_0009
    { 6, 1227, 588, 207, 181, -120, -102 }, // lit 8ball_idle_left_0010
    { 6, 1191, 2, 210, 180, -122, -102 }, // lit 8ball_idle_left_0011
    { 6, 1837, 592, 207, 184, -118, -102 }, // lit 8ball_idle_left_0012
    { 6, 824, 824, 209, 201, -120, -102 }, // lit 8ball_idle_left_0013
    { 6, 1227, 771, 206, 195, -118, -101 }, // lit 8ball_idle_left_0014
    { 6, 1242, 1009, 205, 202, -118, -101 }, // lit 8ball_idle_left_0015
    { 6, 1035, 968, 205, 203, -117, -102 }, // lit 8ball_idle_left_0016
    { 6, 1630, 398, 205, 207, -117, -101 }, // lit 8ball_idle_left_0017
    { 6, 1642, 983, 205, 203, -118, -102 }, // lit 8ball_idle_left_0018
    { 6, 999, 1481, 205, 200, -118, -102 }, // lit 8ball_idle_left_0019
    { 6, 1837, 398, 207, 192, -118, -102 }, // lit 8ball_idle_left_0020
    { 6, 1655, 1391, 201, 201, -115, -100 }, // lit 8ball_idle_trans_m_to_l_0007
    { 6, 1598, 1771, 197, 196, -112, -101 }, // lit 8ball_idle_trans_m_to_l_0006
    { 7, 2, 782, 193, 190, -108, -101 }, // lit 8ball_idle_trans_m_to_l_0005
    { 7, 2, 587, 190, 193, -103, -110 }, // lit 8ball_idle_trans_m_to_l_0004
    { 7, 194, 584, 190, 187, -100, -100 }, // lit 8ball_idle_trans_m_to_l_0003
    { 7, 197, 194, 190, 190, -99, -101 }, // lit 8ball_idle_trans_m_to_l_0002
    { 6, 1206, 1590, 192, 200, -96, -102 }, // lit 8ball_idle_trans_m_to_l_0001
    { 6, 1206, 1792, 191, 200, -96, -102 }, // lit 8ball_idle_trans_r_to_m_0007
    { 7, 194, 392, 190, 190, -92, -101 }, // lit 8ball_idle_trans_r_to_m_0006
    { 7, 381, 2, 190, 187, -91, -100 }, // lit 8ball_idle_trans_r_to_m_0005
    { 7, 2, 392, 190, 193, -88, -110 }, // lit 8ball_idle_trans_r_to_m_0004
    { 7, 186, 2, 193, 190, -86, -101 }, // lit 8ball_idle_trans_r_to_m_0003
    { 6, 1399, 1792, 197, 196, -86, -101 }, // lit 8ball_idle_trans_r_to_m_0002
    { 6, 1655, 1188, 201, 201, -87, -100 }, // lit 8ball_idle_trans_r_to_m_0001
    { 6, 203, 986, 193, 224, -97, -102 }, // lit 8ball_shoot_0001
    { 6, 201, 1312, 193, 226, -98, -102 }, // lit 8ball_shoot_0002
    { 6, 205, 658, 189, 224, -95, -102 }, // lit 8ball_shoot_0003
    { 6, 403, 328, 186, 222, -95, -103 }, // lit 8ball_shoot_0004
    { 6, 602, 2, 180, 218, -92, -102 }, // lit 8ball_shoot_0005
    { 6, 395, 1756, 176, 213, -89, -102 }, // lit 8ball_shoot_0006
    { 6, 1825, 188, 182, 208, -92, -108 }, // lit 8ball_shoot_0007
    { 6, 1851, 778, 192, 205, -98, -117 }, // lit 8ball_shoot_0008
    { 6, 1849, 985, 194, 200, -99, -114 }, // lit 8ball_shoot_0009
    { 6, 1206, 1394, 201, 194, -102, -111 }, // lit 8ball_shoot_0010
    { 6, 1825, 188, 182, 208, -92, -108 }, // lit 8ball_shoot_0007
    { 6, 395, 1756, 176, 213, -89, -102 }, // lit 8ball_shoot_0006
    { 6, 602, 2, 180, 218, -92, -102 }, // lit 8ball_shoot_0005
    { 6, 403, 328, 186, 222, -95, -103 }, // lit 8ball_shoot_0004
    { 6, 205, 658, 189, 224, -95, -102 }, // lit 8ball_shoot_0003
    { 6, 199, 1638, 194, 226, -97, -102 }, // lit 8ball_idle_middle_0003
    { 6, 2, 331, 196, 326, -96, -106 }, // lit 8ball_death_0001
    { 6, 2, 1638, 195, 323, -96, -105 }, // lit 8ball_death_0002
    { 6, 2, 1312, 197, 324, -96, -105 }, // lit 8ball_death_0003
    { 6, 2, 659, 201, 325, -97, -105 }, // lit 8ball_death_0004
    { 6, 205, 2, 200, 324, -97, -106 }, // lit 8ball_death_0005
    { 6, 200, 331, 201, 325, -97, -106 }, // lit 8ball_death_0006
    { 6, 2, 2, 201, 327, -99, -107 }, // lit 8ball_death_0007
    { 6, 2, 986, 199, 324, -99, -106 }, // lit 8ball_death_0008
};
enum Group { Fight, Glow, GROUPS };
static constexpr int group_first[] = {0, 6};
static constexpr int group_count[] = {6, 2};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
// 8Ball/Mask: izquierda, arriba, ancho y alto, seguidos los cuadros de AttackStart, Attack y AttackEnd.
struct Hole { int16_t x, y, w, h; };
static constexpr Hole holes[] = {
    {-52, 39, 105, 77}, // 8ball_shoot_mask_0001
    {-65, 18, 126, 92}, // 8ball_shoot_mask_0002
    {-73, 26, 149, 86}, // 8ball_shoot_mask_0003
    {-90, -30, 175, 132}, // 8ball_shoot_mask_0004
    {-100, -77, 188, 176}, // 8ball_shoot_mask_0005
    {-97, -93, 190, 190}, // 8ball_shoot_mask_0006
    {-101, -105, 195, 189}, // 8ball_shoot_mask_0007
    {-107, -113, 205, 186}, // 8ball_shoot_mask_0008
    {-97, -111, 195, 173}, // 8ball_shoot_mask_0009
    {-109, -125, 217, 198}, // 8ball_shoot_mask_00010
    {-101, -105, 195, 189}, // 8ball_shoot_mask_0007
    {-97, -93, 190, 190}, // 8ball_shoot_mask_0006
    {-100, -77, 188, 176}, // 8ball_shoot_mask_0005
    {-90, -30, 175, 132}, // 8ball_shoot_mask_0004
    {-73, 26, 149, 86}, // 8ball_shoot_mask_0003
    {-73, 26, 149, 86}, // 8ball_shoot_mask_0003
};
}

namespace dice_eightball_bg {
constexpr int pages = 1;
enum Clip { Back, Red, Cue, Rack, Blue, Green, Purple, Stripe, Orange, Yolk, Table, FrontCue, FrontRed, FrontStripe };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // Back
    {1, 1, 12.00000f, true}, // Red
    {2, 1, 12.00000f, true}, // Cue
    {3, 1, 12.00000f, true}, // Rack
    {4, 1, 12.00000f, true}, // Blue
    {5, 1, 12.00000f, true}, // Green
    {6, 1, 12.00000f, true}, // Purple
    {7, 1, 12.00000f, true}, // Stripe
    {8, 1, 12.00000f, true}, // Orange
    {9, 1, 12.00000f, true}, // Yolk
    {10, 1, 12.00000f, true}, // Table
    {11, 1, 12.00000f, true}, // FrontCue
    {12, 1, 12.00000f, true}, // FrontRed
    {13, 1, 12.00000f, true}, // FrontStripe
};
static constexpr SpriteFrame frames[] = {
    { 0, 2, 349, 1421, 816, -710, -408 }, // 8ball_bg_background
    { 0, 1809, 549, 164, 163, -81, -82 }, // 8ball_bg_ball_red-solid
    { 0, 2, 2, 1430, 153, -715, -76 }, // 8ball_bg_cue_back
    { 0, 1434, 2, 380, 293, -190, -146 }, // 8ball_bg_triangle_rack
    { 0, 1809, 714, 146, 140, -71, -70 }, // 8ball_bg_ball_white-blue-stripe
    { 0, 1816, 2, 200, 187, -100, -93 }, // 8ball_bg_ball_white-green-stripe
    { 0, 1425, 527, 194, 195, -97, -97 }, // 8ball_bg_ball_purple-solid
    { 0, 1621, 549, 186, 189, -93, -94 }, // 8ball_bg_ball_white-orange-stripe
    { 0, 1425, 724, 170, 176, -85, -88 }, // 8ball_bg_ball_orange-solid
    { 0, 1928, 191, 113, 108, -57, -54 }, // 8ball_bg_ball_light-orange-solid
    { 0, 2, 157, 1425, 190, -712, -95 }, // 8ball_main
    { 0, 2, 1167, 1100, 247, -550, -123 }, // 8ball_fg_cue_green
    { 0, 1429, 297, 263, 228, -131, -114 }, // 8ball_fg_ball_red-solid
    { 0, 1694, 297, 232, 250, -116, -125 }, // 8ball_fg_ball_white-yellow-stripe
};
enum Group { Scenery, GROUPS };
static constexpr int group_first[] = {0};
static constexpr int group_count[] = {1};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
// Curvas de lo que se mece, de Back a Yolk: x, y, escala x, escala y y giro (primera clave y cuantas).
struct Key { float t, v, in, out; };
struct Track { uint8_t first, count; };
static constexpr Key keys[] = {
    {0.f, 1.f, 0.f, -0.00448f},
    {5.f, 0.9776f, 2.61934e-10f, 0.f},
    {10.f, 1.f, 0.00448f, 0.f},
    {0.f, 1.f, 0.f, -0.00448f},
    {5.f, 0.9776f, 2.61934e-10f, 0.f},
    {10.f, 1.f, 0.00448f, 0.f},
    {0.f, 382.f, 0.f, 0.f},
    {1.f, 382.f, 0.f, 0.f},
    {2.f, 382.f, 0.f, 0.f},
    {0.f, -133.f, 0.f, 9.f},
    {1.f, -124.f, 0.f, 0.f},
    {2.f, -133.f, -9.f, 0.f},
    {0.f, 0.f, 0.f, 0.411168f},
    {2.f, 0.822337f, -1.19209e-07f, 0.f},
    {4.f, 0.f, -0.411168f, 0.f},
    {0.f, -209.f, 0.f, 0.f},
    {1.5f, -209.f, 0.f, 0.f},
    {5.f, -209.f, 0.f, 0.f},
    {6.f, -209.f, 0.f, 0.f},
    {0.f, 157.f, 0.f, -1.33333f},
    {1.5f, 155.f, 0.904762f, 0.904762f},
    {5.f, 166.f, -2.92857f, -2.92857f},
    {6.f, 157.f, -9.f, 0.f},
    {0.f, 1.f, 0.f, -0.0166667f},
    {3.f, 0.95f, 1.04774e-09f, 0.f},
    {6.f, 1.f, 0.0166667f, 0.f},
    {0.f, 1.f, 0.f, -0.0166667f},
    {3.f, 0.95f, 1.04774e-09f, 0.f},
    {6.f, 1.f, 0.0166667f, 0.f},
    {0.f, -614.673f, 0.f, 0.f},
    {1.f, -614.673f, 0.f, 0.f},
    {2.f, -614.673f, 0.f, 0.f},
    {0.f, 122.028f, 0.f, 17.9724f},
    {1.f, 140.f, 0.f, 0.f},
    {2.f, 122.028f, -17.9724f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {1.f, 1.f, 0.f, 0.f},
    {0.f, 1.f, 0.f, -0.02f},
    {1.f, 0.98f, -0.02f, 0.f},
    {0.f, -130.f, 0.f, 0.f},
    {2.f, -130.f, 0.f, 0.f},
    {4.f, -130.f, 0.f, 0.f},
    {0.f, 338.f, 0.f, 13.f},
    {2.f, 364.f, 0.f, 0.f},
    {4.f, 338.f, -13.f, 0.f},
    {0.f, 542.f, 0.f, 0.f},
    {1.f, 542.f, 0.f, 0.f},
    {2.f, 542.f, 0.f, 0.f},
    {0.f, 309.839f, 0.f, -5.83908f},
    {1.f, 304.f, 0.f, 0.f},
    {2.f, 309.839f, 5.83908f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {0.416667f, 1.f, 0.f, 0.f},
    {1.f, 1.f, -0.02f, -0.02f},
    {1.5f, 0.98f, 0.f, 0.f},
    {2.f, 1.f, 0.04f, 0.f},
    {0.f, 1.f, 0.f, -0.048f},
    {0.416667f, 0.98f, -0.00685714f, -0.00685714f},
    {1.f, 1.f, 0.0171429f, 0.0171428f},
    {1.5f, 1.f, 0.f, 0.f},
    {2.f, 1.f, 0.f, 0.f},
    {0.f, 586.f, 0.f, -5.5f},
    {2.f, 575.f, 0.f, 0.f},
    {4.f, 586.f, 5.5f, 0.f},
    {0.f, 198.839f, 0.f, 0.0804596f},
    {2.f, 199.f, 0.f, 0.f},
    {4.f, 198.839f, -0.0804596f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {2.f, 1.f, 0.f, 0.f},
    {4.f, 1.f, 0.f, 0.f},
    {0.f, 1.f, 0.f, -0.00999999f},
    {2.f, 0.98f, 0.f, 0.f},
    {4.f, 1.f, 0.00999999f, 0.f},
    {0.f, -596.944f, 0.f, 0.f},
    {2.f, -596.944f, 0.f, 0.f},
    {4.00042f, -596.944f, 0.f, 0.f},
    {6.f, -596.944f, 0.f, 0.f},
    {0.f, 13.8391f, 0.f, -5.41954f},
    {2.f, 3.f, 8.03799f, 8.03799f},
    {4.00042f, 46.f, 2.70587f, 2.70585f},
    {6.f, 13.8391f, -16.0838f, 0.f},
    {0.f, -484.696f, 0.f, 0.f},
    {1.f, -484.696f, 0.f, 0.f},
    {2.f, -484.696f, 0.f, 0.f},
    {0.f, 261.839f, 0.f, -4.83908f},
    {1.f, 257.f, 0.f, 0.f},
    {2.f, 261.839f, 4.83908f, 0.f},
    {0.f, 1.f, 0.f, -0.0834972f},
    {1.f, 0.916503f, 0.f, 0.f},
    {2.f, 1.f, 0.0834972f, 0.f},
    {0.f, 1.f, 0.f, -0.0834972f},
    {1.f, 0.916503f, 0.f, 0.f},
    {2.f, 1.f, 0.0834972f, 0.f},
};
static constexpr Track tracks[][5] = {
    {{0, 0}, {0, 0}, {0, 3}, {3, 3}, {6, 0}},
    {{6, 3}, {9, 3}, {12, 0}, {12, 0}, {12, 0}},
    {{12, 0}, {12, 0}, {12, 0}, {12, 0}, {12, 3}},
    {{15, 4}, {19, 4}, {23, 3}, {26, 3}, {29, 0}},
    {{29, 3}, {32, 3}, {35, 2}, {37, 2}, {39, 0}},
    {{39, 3}, {42, 3}, {45, 0}, {45, 0}, {45, 0}},
    {{45, 3}, {48, 3}, {51, 5}, {56, 5}, {61, 0}},
    {{61, 3}, {64, 3}, {67, 3}, {70, 3}, {73, 0}},
    {{73, 4}, {77, 4}, {81, 0}, {81, 0}, {81, 0}},
    {{81, 3}, {84, 3}, {87, 3}, {90, 3}, {93, 0}},
};
static constexpr float lengths[] = {10.f, 2.f, 4.f, 6.f, 2.f, 4.f, 2.f, 4.f, 6.f, 2.f};
}
