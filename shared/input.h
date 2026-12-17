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
    bool prev_photo_pause;
    bool prev_map_toggle;
    bool prev_devil_shortcut;
    bool prev_pad_lt;
    bool pending_jump;
    bool pending_dash;
    bool pending_ex;
    bool pending_confirm;
    bool pending_weapon_switch;
    bool pending_equip; // Tab / E / boton Y: abre la tarjeta de equipamiento en el mapa (MapEquipUI)
    bool pending_frame_step;
    bool pending_frame_back;
    bool pause_pressed;
    MenuInput menu;
    SDL_GameController *pad;
    SDL_JoystickID pad_id;
    int8_t prev_pad_menu_x;
    int8_t prev_pad_menu_y;
};

struct FrameInput
{
    InputState game;
    int8_t map_move_x;
    int8_t map_move_y;
    bool retry_pressed;
    bool debug_toggled;
    bool photo_pause_toggled;
    bool frame_step_pressed;
    bool frame_back_pressed;
    bool map_toggled;
    bool devil_toggled;
    bool menu_up;
    bool menu_down;
    bool menu_confirm;
    bool weapon_switch_pressed;
};

void open_first_gamepad(InputTracker &tracker);
void close_gamepad(InputTracker &tracker);
void handle_gamepad_event(InputTracker &tracker, const SDL_Event &event);
void queue_game_button_press(InputTracker &tracker, const SDL_KeyboardEvent &key);
FrameInput poll_frame_input(InputTracker &tracker, const Uint8 *keys);
