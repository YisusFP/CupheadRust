#include "input.h"

void input_init() {
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
}

FrameInput poll_frame_input(InputTracker &tracker, const SceCtrlData &pad) {
    FrameInput out = {};
    uint32_t btn = pad.Buttons;

    int8_t mx = 0;
    if (btn & PSP_CTRL_LEFT)  mx -= 1;
    if (btn & PSP_CTRL_RIGHT) mx += 1;
    if (mx == 0) {
        if (pad.Lx < 86)  mx = -1;
        else if (pad.Lx > 170) mx = 1;
    }
    out.game.move_x = mx;

    int8_t my = 0;
    if (btn & PSP_CTRL_UP)   my += 1;
    if (btn & PSP_CTRL_DOWN) my -= 1;
    if (my == 0) {
        if (pad.Ly < 86)  my = 1;
        else if (pad.Ly > 170) my = -1;
    }
    out.game.move_y = my;

    bool now_jump = (btn & PSP_CTRL_CROSS) != 0;
    if (now_jump && !tracker.prev_jump) tracker.pending_jump = true;
    out.game.jump_pressed = tracker.pending_jump;
    out.game.jump_held = now_jump;
    tracker.prev_jump = now_jump;

    bool now_dash = (btn & PSP_CTRL_CIRCLE) != 0;
    if (now_dash && !tracker.prev_dash) tracker.pending_dash = true;
    out.game.dash_pressed = tracker.pending_dash;
    out.game.dash_held = now_dash;
    tracker.prev_dash = now_dash;

    bool now_ex = (btn & PSP_CTRL_TRIANGLE) != 0;
    if (now_ex && !tracker.prev_ex) tracker.pending_ex = true;
    out.game.ex_pressed = tracker.pending_ex;
    tracker.prev_ex = now_ex;

    out.game.shoot_held = (btn & PSP_CTRL_SQUARE) != 0;
    out.game.lock_held  = (btn & PSP_CTRL_RTRIGGER) != 0;

    return out;
}
