#pragma once
#include "app.h"

// Kind 6 alone would leave the previous boss resident when switching planes.
inline uint8_t isle2_kind(AppMode mode)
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
    default: return 0;
    }
}
