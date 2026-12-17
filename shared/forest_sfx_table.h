#pragma once
// Generado por tools/pack_forest_audio.py. Fila k = bit k de ForestEnemyView.sfx; 21-22 = reposo; 23 = moneda.
struct ForestSfxDef { const char *name; int count; float vol; float pitch[8]; };
const int FOREST_SFX_ROWS = 24;
const int FOREST_SFX_IDLE_BLOB = 21, FOREST_SFX_IDLE_GRUNT = 22, FOREST_SFX_COIN = 23;
static const ForestSfxDef FOREST_SFX[24] = {
    {"maker_idle", 8, 0.20f, {1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f}},
    {"maker_grunt", 8, 0.10f, {1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f}},
    {"maker_death", 3, 0.40f, {1.00f, 1.00f, 1.00f}},
    {"acorn_fly", 1, 0.70f, {1.00f}},
    {"", 0, 0.0f, {0}},
    {"acorn_drop", 3, 0.70f, {1.00f, 1.00f, 1.00f}},
    {"", 0, 0.0f, {0}},
    {"grunt_death", 5, 0.70f, {1.00f, 1.00f, 1.15f, 0.95f, 1.10f}},
    {"grunt_death", 5, 0.70f, {1.00f, 1.00f, 1.15f, 0.95f, 1.10f}},
    {"shell_pop", 1, 0.50f, {1.00f}},
    {"shell_pop", 1, 0.50f, {1.00f}},
    {"", 0, 0.0f, {0}},
    {"firefly_death", 4, 0.65f, {1.00f, 1.00f, 1.00f, 1.00f}},
    {"blob_reform", 2, 0.50f, {1.00f, 1.00f}},
    {"grunt_float", 4, 0.80f, {1.00f, 1.00f, 1.00f, 1.00f}},
    {"grunt_land", 4, 0.80f, {1.00f, 1.00f, 1.00f, 1.00f}},
    {"chomper_up", 3, 0.40f, {1.00f, 1.00f, 1.00f}},
    {"chomper_bite", 3, 0.45f, {1.00f, 1.00f, 1.00f}},
    {"mush_shoot", 3, 0.80f, {1.00f, 1.00f, 1.00f}},
    {"lobber_shoot", 3, 0.70f, {1.00f, 1.00f, 1.00f}},
    {"lobber_explode", 4, 1.00f, {1.00f, 1.00f, 1.00f, 1.00f}},
    {"blob_idle", 8, 0.60f, {1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f}},
    {"grunt_idle", 6, 0.80f, {1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f}},
    {"coin_pickup", 3, 0.45f, {1.00f, 1.00f, 1.00f}},
};
