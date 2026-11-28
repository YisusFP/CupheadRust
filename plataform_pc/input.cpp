#include "input.h"

void queue_game_button_press(InputTracker &tracker, const SDL_KeyboardEvent &key)
{
    if (key.repeat)
        return;
    if (key.keysym.scancode != SDL_SCANCODE_M && key.keysym.scancode != SDL_SCANCODE_TAB
        && key.keysym.scancode != SDL_SCANCODE_F1 && key.keysym.scancode != SDL_SCANCODE_F2
        && key.keysym.scancode != SDL_SCANCODE_H)
    {
        tracker.menu.any_key = true;
    }
    switch (key.keysym.scancode)
    {
        case SDL_SCANCODE_Z:
            tracker.pending_jump = true;
            tracker.pending_confirm = true;
            tracker.menu.confirm = true;
            break;
        case SDL_SCANCODE_RETURN:
        case SDL_SCANCODE_KP_ENTER:
            tracker.pending_confirm = true;
            tracker.menu.confirm = true;
            break;
        case SDL_SCANCODE_SPACE: tracker.menu.confirm = true; break;
        case SDL_SCANCODE_UP:
        case SDL_SCANCODE_W: tracker.menu.up = true; break;
        case SDL_SCANCODE_DOWN:
        case SDL_SCANCODE_S: tracker.menu.down = true; break;
        case SDL_SCANCODE_LEFT:
        case SDL_SCANCODE_A: tracker.menu.left = true; break;
        case SDL_SCANCODE_RIGHT:
        case SDL_SCANCODE_D: tracker.menu.right = true; break;
        case SDL_SCANCODE_ESCAPE:
        case SDL_SCANCODE_BACKSPACE: tracker.menu.back = true; break;
        case SDL_SCANCODE_X:
        case SDL_SCANCODE_DELETE: tracker.menu.delete_pressed = true; break;
        case SDL_SCANCODE_LSHIFT: tracker.pending_dash = true; break;
        case SDL_SCANCODE_V:      tracker.pending_ex = true; break;
        default: break;
    }
}

FrameInput poll_frame_input(InputTracker &tracker, const Uint8 *keys)
{
    FrameInput out = {};
    if (!keys)
        return out;

    if (keys[SDL_SCANCODE_LEFT])
        out.game.move_x -= 1;
    if (keys[SDL_SCANCODE_RIGHT])
        out.game.move_x += 1;

    out.game.jump_pressed = tracker.pending_jump;
    out.game.jump_held = keys[SDL_SCANCODE_Z] != 0;
    out.game.dash_pressed = tracker.pending_dash;
    out.game.ex_pressed = tracker.pending_ex;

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

    out.menu_up = tracker.menu.up;
    out.menu_down = tracker.menu.down;
    out.menu_confirm = tracker.menu.confirm;

    if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A])
        out.map_move_x -= 1;
    if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D])
        out.map_move_x += 1;
    if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W])
        out.map_move_y += 1;
    if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S])
        out.map_move_y -= 1;

    bool now_map_toggle = (keys[SDL_SCANCODE_M] != 0) || (keys[SDL_SCANCODE_TAB] != 0);
    out.map_toggled = now_map_toggle && !tracker.prev_map_toggle;
    tracker.prev_map_toggle = now_map_toggle;

    bool now_devil = keys[SDL_SCANCODE_F2] != 0;
    out.devil_toggled = now_devil && !tracker.prev_devil_shortcut;
    tracker.prev_devil_shortcut = now_devil;

    return out;
}
