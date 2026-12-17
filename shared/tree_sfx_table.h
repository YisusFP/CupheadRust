#pragma once
// Generado por tools/pack_tree_audio.py (AudioManager de scene_level_platforming_1_2F).
#include "forest_sfx_table.h"
enum TreeSfx : int
{
    TREE_SFX_WOODPECKER_ATTACK = 0,
    TREE_SFX_BEETLE_DEATH = 1,
    TREE_SFX_LADYBUG_DEATH = 2,
    TREE_SFX_LADYBUG_BOUNCE = 3,
    TREE_SFX_LOG_ATTACK = 4,
    TREE_SFX_LOG_DEATH = 5,
    TREE_SFX_MOSQ_STEP_ON = 6,
    TREE_SFX_MOSQ_DEATH = 7,
    TREE_SFX_DF_WARNING = 8,
    TREE_SFX_DF_ATTACK = 9,
    TREE_SFX_DF_DEATH = 10,
    TREE_SFX_COIN_PICKUP = 11,
    TREE_SFX_LADYBUG_GROUND_FAST = 12,
    TREE_SFX_LADYBUG_GROUND_SLOW = 13,
    TREE_SFX_LADYBUG_BOUNCE_SLOW = 14,
    TREE_SFX_LADYBUG_BOUNCE_FAST = 15,
    TREE_SFX_BEETLE_IDLE = 16,
    TREE_SFX_MOSQ_LOOP = 17,
    TREE_SFX_MOSQ_STRUGGLE = 18,
    TREE_SFX_AMB_TREECAVE = 19,
    TREE_SFX_ROWS = 20
};
static const ForestSfxDef TREE_SFX[TREE_SFX_ROWS] = {
    {"woodpecker_attack", 6, 0.500f, {1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f}}, // loop=0
    {"beetle_death", 4, 0.750f, {1.00f, 1.00f, 1.00f, 1.00f}}, // loop=0
    {"ladybug_death", 4, 1.000f, {1.00f, 1.00f, 1.00f, 1.00f}}, // loop=0
    {"ladybug_bounce", 6, 1.000f, {1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f}}, // loop=0
    {"log_attack", 4, 0.700f, {1.00f, 1.00f, 1.00f, 1.00f}}, // loop=0
    {"log_death", 4, 0.800f, {1.00f, 1.00f, 1.00f, 1.00f}}, // loop=0
    {"mosq_step_on", 6, 0.500f, {1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f}}, // loop=0
    {"mosq_death", 2, 1.000f, {1.00f, 1.00f}}, // loop=0
    {"df_warning", 4, 0.500f, {1.00f, 1.00f, 1.00f, 1.00f}}, // loop=0
    {"df_attack", 4, 0.700f, {1.00f, 1.00f, 1.00f, 1.00f}}, // loop=0
    {"df_death", 4, 1.000f, {1.00f, 1.00f, 1.00f, 1.00f}}, // loop=0
    {"coin_pickup", 3, 0.666f, {1.00f, 1.00f, 1.00f}}, // loop=0
    {"ladybug_ground_fast", 2, 0.450f, {1.20f, 1.20f}}, // loop=1
    {"ladybug_ground_slow", 2, 0.450f, {1.00f, 1.00f}}, // loop=1
    {"ladybug_bounce_slow", 2, 0.450f, {1.00f, 1.00f}}, // loop=1
    {"ladybug_bounce_fast", 2, 0.450f, {1.20f, 1.20f}}, // loop=1
    {"beetle_idle", 3, 0.500f, {1.00f, 1.00f, 1.00f}}, // loop=1
    {"mosq_loop", 2, 0.180f, {1.00f, 1.00f}}, // loop=1
    {"mosq_struggle", 1, 0.250f, {1.00f}}, // loop=1
    {"amb_treecave", 1, 0.350f, {1.00f}}, // loop=1
};
static const bool TREE_SFX_LOOP[TREE_SFX_ROWS] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1};
