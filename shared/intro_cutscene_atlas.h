#pragma once

static const int INTRO_CUTSCENE_PAGES = 11;
static const int INTRO_CELL_W = 480;
static const int INTRO_CELL_H = 270;
static const int INTRO_OPEN_COLS = 4;
static const int INTRO_OPEN_ROWS = 4;
static const int INTRO_OPEN_SHEETS = 4;
static const int INTRO_OPEN_FRAMES = 51;
// Cuadros de cada clip original (anim_cutscene_intro_1..11, 24 por segundo; el ultimo es la pagina quieta).
static const float INTRO_FPS = 24.0f;
static const int INTRO_COVER_HOLD = 68; // La portada queda quieta 68 cuadros antes de abrirse.
static const int INTRO_KEYS[11] = {102, 25, 24, 24, 24, 25, 22, 24, 24, 22, 25};
static const int INTRO_TURN_COLS = 4;
static const int INTRO_TURN_FRAMES[10] = {12, 12, 12, 12, 12, 11, 12, 12, 11, 12};
