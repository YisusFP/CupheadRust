#pragma once
#include <SDL.h>
#include "ffi_core.h"

struct MenuInput
{
    bool up;
    bool down;
    bool left;
    bool right;
    bool confirm;
    bool back;
    bool delete_pressed;
    bool any_key;
};

struct InputTracker
{
    bool prev_retry;
    bool prev_debug;
    bool prev_map_toggle;
    bool prev_devil_shortcut;
    bool pending_jump;
    bool pending_dash;
    bool pending_ex;
    bool pending_confirm;
    MenuInput menu;
};

struct FrameInput
{
    InputState game;
    int8_t map_move_x;
    int8_t map_move_y;
    bool retry_pressed;
    bool debug_toggled;
    bool map_toggled;
    bool devil_toggled;
    bool menu_up;
    bool menu_down;
    bool menu_confirm;
};

void queue_game_button_press(InputTracker &tracker, const SDL_KeyboardEvent &key);
FrameInput poll_frame_input(InputTracker &tracker, const Uint8 *keys);
