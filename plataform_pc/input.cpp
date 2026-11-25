#include "input.h"

FrameInput poll_frame_input(InputTracker &tracker, const Uint8 *keys)
{
    FrameInput out = {};
    if (!keys)
        return out;

    if (keys[SDL_SCANCODE_LEFT])
        out.game.move_x -= 1;
    if (keys[SDL_SCANCODE_RIGHT])
        out.game.move_x += 1;

    bool now_jump = keys[SDL_SCANCODE_Z] != 0;
    if (now_jump && !tracker.prev_jump)
        tracker.pending_jump = true;
    out.game.jump_pressed = tracker.pending_jump;
    out.game.jump_held = now_jump;
    tracker.prev_jump = now_jump;

    bool now_dash = keys[SDL_SCANCODE_LSHIFT] != 0;
    if (now_dash && !tracker.prev_dash)
        tracker.pending_dash = true;
    out.game.dash_pressed = tracker.pending_dash;
    tracker.prev_dash = now_dash;

    bool now_ex = keys[SDL_SCANCODE_V] != 0;
    if (now_ex && !tracker.prev_ex)
        tracker.pending_ex = true;
    out.game.ex_pressed = tracker.pending_ex;
    tracker.prev_ex = now_ex;

    if (keys[SDL_SCANCODE_UP])
        out.game.move_y += 1;
    if (keys[SDL_SCANCODE_DOWN])
        out.game.move_y -= 1;
    out.game.lock_held = keys[SDL_SCANCODE_C] != 0;
    out.game.shoot_held = keys[SDL_SCANCODE_X] != 0;

    bool now_retry = keys[SDL_SCANCODE_R] != 0;
    out.retry_pressed = now_retry && !tracker.prev_retry;
    tracker.prev_retry = now_retry;

    bool now_debug = (keys[SDL_SCANCODE_F1] != 0) || (keys[SDL_SCANCODE_H] != 0);
    out.debug_toggled = now_debug && !tracker.prev_debug;
    tracker.prev_debug = now_debug;

    return out;
}
