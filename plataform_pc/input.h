#pragma once
#include <SDL.h>
#include "ffi_core.h"

struct InputTracker
{
    bool prev_jump;
    bool prev_dash;
    bool prev_ex;
    bool prev_retry;
    bool prev_debug;
    bool pending_jump;
    bool pending_dash;
    bool pending_ex;
};

struct FrameInput
{
    InputState game;
    bool retry_pressed;
    bool debug_toggled;
};

FrameInput poll_frame_input(InputTracker &tracker, const Uint8 *keys);
