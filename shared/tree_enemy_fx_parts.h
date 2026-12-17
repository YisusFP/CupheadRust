// Ayudantes compartidos por tree_enemy_fx.cpp (implementados en tree_enemy_fx_parts.cpp).
#pragma once
#include "ffi_core.h"
#include "tree_enemy_fx.h"
#include <cstdint>

namespace tree_fx
{
const float DT = 1.0f / 60.0f;
// CupheadLevelCamera del arbol (zoom 0.811): medio alto y medio ancho del rectangulo visible.
const float ORTHO = 360.0f / 0.811f;
const float HALF_W = ORTHO * 1280.0f / 720.0f;
// AbstractPlatformingLevelEnemy.CAMERA_DEATH_PADDING
const float DEATH_PAD = 100.0f;

float frand(float a, float b);
float rsign();
bool cam_contains(const TreeView &v, float x, float y, float px, float py);
TreeFx *spawn_fx(int clip, float x, float y, bool rnd_rot, bool mirror_x, bool mirror_y, float scale = 1.0f);
void explode(bool big, float x, float y, float scale = 1.0f);
void spawn_pieces(int log_type, float x, float y);
void step_flash(TreeObjFx &o, float hp);
void step_mosquito(TreeObjFx &o, uint8_t anim, uint32_t &sfx);
bool log_attack_state(int type, int st);
void init_obj(TreeObjFx &o, const ForestEnemySprite &it);
} // namespace tree_fx
