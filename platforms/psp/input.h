#pragma once
#include "ffi_psp.h"
#include <pspctrl.h>

struct InputTracker {
    bool prev_jump;
    bool prev_dash;
    bool prev_ex;
    bool pending_jump;
    bool pending_dash;
    bool pending_ex;
};

struct FrameInput {
    InputState game;
};

void input_init();
FrameInput poll_frame_input(InputTracker &tracker, const SceCtrlData &pad);
