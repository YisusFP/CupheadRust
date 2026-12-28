#pragma once
#include "app.h"

// Kind 6 alone would leave the previous boss resident when switching planes.
// `flight`: el nivel custom que se juega es de avion y necesita sus hojas.
inline uint8_t isle2_kind(AppMode mode, bool flight)
{
    switch (mode)
    {
    case MODE_CLOWN: return LEVEL_CLOWN;
    case MODE_BARONESS: return LEVEL_BARONESS;
    case MODE_DJIMMI: return LEVEL_DJIMMI;
    case MODE_WALLY: return LEVEL_WALLY;
    case MODE_GRIM: return LEVEL_GRIM;
    case MODE_BEE: return LEVEL_BEE;
    case MODE_SALLY: return LEVEL_SALLY;
    case MODE_PIRATE: return LEVEL_PIRATE;
    case MODE_MOUSE: return LEVEL_MOUSE;
    case MODE_MERMAID: return LEVEL_MERMAID;
    case MODE_ROBOT: return LEVEL_ROBOT;
    case MODE_TRAIN: return LEVEL_TRAIN;
    case MODE_CUSTOM: return flight ? LEVEL_CUSTOM : 0;
    case MODE_CIRCUS: return LEVEL_CIRCUS;
    case MODE_MOUNTAIN: return LEVEL_MOUNTAIN;
    case MODE_FUNHOUSE: return LEVEL_FUNHOUSE;
    // En cajas todavia, pero con el cartel RUN 'N GUN! y el BRAVO!
    case MODE_HARBOUR: return LEVEL_HARBOUR;
    default: return 0;
    }
}
