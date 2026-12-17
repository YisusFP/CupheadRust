#include "input.h"
#include <cmath>
#include <cstdio>

namespace
{
constexpr int16_t STICK_DEADZONE = 12000;
constexpr int16_t MENU_STICK_ENGAGE = 16000;
constexpr int16_t MENU_STICK_RELEASE = 9000;
constexpr int16_t TRIGGER_THRESHOLD = 8000;

int8_t axis_dir(Sint16 value)
{
    if (value <= -STICK_DEADZONE)
        return -1;
    if (value >= STICK_DEADZONE)
        return 1;
    return 0;
}

int8_t menu_axis_dir(Sint16 value, int8_t prev)
{
    if (prev < 0)
        return (value <= -MENU_STICK_RELEASE) ? -1 : (value >= MENU_STICK_ENGAGE ? 1 : 0);
    if (prev > 0)
        return (value >= MENU_STICK_RELEASE) ? 1 : (value <= -MENU_STICK_ENGAGE ? -1 : 0);
    if (value <= -MENU_STICK_ENGAGE)
        return -1;
    if (value >= MENU_STICK_ENGAGE)
        return 1;
    return 0;
}

int clamp_axis(int value)
{
    if (value < -1)
        return -1;
    if (value > 1)
        return 1;
    return value;
}
} // namespace

void open_first_gamepad(InputTracker &tracker)
{
    if (tracker.pad)
        return;
    const int count = SDL_NumJoysticks();
    for (int i = 0; i < count; ++i)
    {
        if (!SDL_IsGameController(i))
            continue;
        SDL_GameController *ctrl = SDL_GameControllerOpen(i);
        if (!ctrl)
            continue;
        tracker.pad = ctrl;
        tracker.pad_id = SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(ctrl));
        std::printf("[Input] Mando conectado: %s\n", SDL_GameControllerName(ctrl));
        return;
    }
}

void close_gamepad(InputTracker &tracker)
{
    if (tracker.pad)
    {
        SDL_GameControllerClose(tracker.pad);
        tracker.pad = nullptr;
        tracker.pad_id = -1;
    }
}

void handle_gamepad_event(InputTracker &tracker, const SDL_Event &event)
{
    if (event.type == SDL_CONTROLLERDEVICEADDED)
    {
        open_first_gamepad(tracker);
        return;
    }
    if (event.type == SDL_CONTROLLERDEVICEREMOVED)
    {
        if (tracker.pad && event.cdevice.which == tracker.pad_id)
        {
            std::printf("[Input] Mando desconectado.\n");
            close_gamepad(tracker);
            open_first_gamepad(tracker);
        }
        return;
    }
    if (!tracker.pad)
        return;

    if (event.type == SDL_CONTROLLERBUTTONDOWN && event.cbutton.which == tracker.pad_id)
    {
        tracker.menu.any_key = true;
        switch (event.cbutton.button)
        {
            case SDL_CONTROLLER_BUTTON_A:
                tracker.pending_jump = true;
                tracker.pending_confirm = true;
                tracker.menu.confirm = true;
                break;
            case SDL_CONTROLLER_BUTTON_B:
                tracker.pending_ex = true;
                tracker.menu.back = true;
                break;
            case SDL_CONTROLLER_BUTTON_X:
                tracker.pending_dash = true;
                tracker.menu.delete_pressed = true;
                break;
            case SDL_CONTROLLER_BUTTON_Y:
                tracker.pending_equip = true;
                break;
            case SDL_CONTROLLER_BUTTON_START:
                tracker.pending_confirm = true;
                tracker.menu.confirm = true;
                tracker.pause_pressed = true;
                break;
            case SDL_CONTROLLER_BUTTON_BACK:
                tracker.menu.back = true;
                break;
            case SDL_CONTROLLER_BUTTON_DPAD_UP:
                tracker.menu.up = true;
                break;
            case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
                tracker.menu.down = true;
                break;
            case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
                tracker.menu.left = true;
                break;
            case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
                tracker.menu.right = true;
                break;
            default:
                break;
        }
        return;
    }

    if (event.type == SDL_CONTROLLERAXISMOTION && event.caxis.which == tracker.pad_id)
    {
        if (event.caxis.axis == SDL_CONTROLLER_AXIS_LEFTX)
        {
            const int8_t dir = menu_axis_dir(event.caxis.value, tracker.prev_pad_menu_x);
            if (dir != tracker.prev_pad_menu_x)
            {
                if (dir < 0)
                    tracker.menu.left = true;
                else if (dir > 0)
                    tracker.menu.right = true;
                tracker.prev_pad_menu_x = dir;
            }
        }
        else if (event.caxis.axis == SDL_CONTROLLER_AXIS_LEFTY)
        {
            const int8_t dir = menu_axis_dir(event.caxis.value, tracker.prev_pad_menu_y);
            if (dir != tracker.prev_pad_menu_y)
            {
                if (dir < 0)
                    tracker.menu.up = true;
                else if (dir > 0)
                    tracker.menu.down = true;
                tracker.prev_pad_menu_y = dir;
            }
        }
        else if (event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT)
        {
            const bool lt_down = event.caxis.value >= TRIGGER_THRESHOLD;
            if (lt_down && !tracker.prev_pad_lt)
                tracker.pending_weapon_switch = true;
            tracker.prev_pad_lt = lt_down;
        }
    }
}

void queue_game_button_press(InputTracker &tracker, const SDL_KeyboardEvent &key)
{
    if (key.keysym.scancode == SDL_SCANCODE_F4 || key.keysym.scancode == SDL_SCANCODE_PERIOD)
        tracker.pending_frame_step = true;
    if (key.keysym.scancode == SDL_SCANCODE_F5 || key.keysym.scancode == SDL_SCANCODE_COMMA)
        tracker.pending_frame_back = true;
    if (key.repeat)
        return;
    if (key.keysym.scancode != SDL_SCANCODE_M && key.keysym.scancode != SDL_SCANCODE_TAB
        && key.keysym.scancode != SDL_SCANCODE_F1 && key.keysym.scancode != SDL_SCANCODE_F2
        && key.keysym.scancode != SDL_SCANCODE_F3 && key.keysym.scancode != SDL_SCANCODE_F4
        && key.keysym.scancode != SDL_SCANCODE_F5 && key.keysym.scancode != SDL_SCANCODE_H
        && key.keysym.scancode != SDL_SCANCODE_P && key.keysym.scancode != SDL_SCANCODE_PERIOD
        && key.keysym.scancode != SDL_SCANCODE_COMMA)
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
        case SDL_SCANCODE_BACKSPACE:
            tracker.menu.back = true;
            tracker.pause_pressed = true;
            break;
        case SDL_SCANCODE_X:
        case SDL_SCANCODE_DELETE: tracker.menu.delete_pressed = true; break;
        case SDL_SCANCODE_LSHIFT: tracker.pending_dash = true; break;
        case SDL_SCANCODE_V:      tracker.pending_ex = true; break;
        case SDL_SCANCODE_Q:      tracker.pending_weapon_switch = true; break; // cambiar Shot-A / Shot-B
        case SDL_SCANCODE_TAB:
        case SDL_SCANCODE_E:      tracker.pending_equip = true; break;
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
    out.game.dash_held = keys[SDL_SCANCODE_LSHIFT] != 0;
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

    bool now_photo = (keys[SDL_SCANCODE_F3] != 0) || (keys[SDL_SCANCODE_P] != 0);
    out.photo_pause_toggled = now_photo && !tracker.prev_photo_pause;
    tracker.prev_photo_pause = now_photo;

    out.frame_step_pressed = tracker.pending_frame_step;
    tracker.pending_frame_step = false;
    out.frame_back_pressed = tracker.pending_frame_back;
    tracker.pending_frame_back = false;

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

    if (tracker.pad)
    {
        const float lx = (float)SDL_GameControllerGetAxis(tracker.pad, SDL_CONTROLLER_AXIS_LEFTX) / 32767.0f;
        const float ly = -(float)SDL_GameControllerGetAxis(tracker.pad, SDL_CONTROLLER_AXIS_LEFTY) / 32767.0f;
        const float mag = std::sqrt(lx * lx + ly * ly);
        int stick_x = 0, stick_y = 0;
        if (mag >= 0.375f)
        {
            const float ang = std::atan2(ly, lx);
            const float ux = std::cos(ang);
            const float uy = std::sin(ang);
            stick_x = (ux > 0.375f) ? 1 : (ux < -0.375f) ? -1 : 0;
            // Guarda anti-agachado accidental (-0.705f en Unity) al empujar en horizontal
            stick_y = (uy > 0.375f) ? 1 : (uy < ((stick_x != 0) ? -0.705f : -0.375f)) ? -1 : 0;
        }
        const int pad_x = stick_x
                        + (SDL_GameControllerGetButton(tracker.pad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT) ? 1 : 0)
                        - (SDL_GameControllerGetButton(tracker.pad, SDL_CONTROLLER_BUTTON_DPAD_LEFT) ? 1 : 0);
        const int pad_y = stick_y
                        + (SDL_GameControllerGetButton(tracker.pad, SDL_CONTROLLER_BUTTON_DPAD_UP) ? 1 : 0)
                        - (SDL_GameControllerGetButton(tracker.pad, SDL_CONTROLLER_BUTTON_DPAD_DOWN) ? 1 : 0);

        out.game.move_x = static_cast<int8_t>(clamp_axis(static_cast<int>(out.game.move_x) + clamp_axis(pad_x)));
        out.game.move_y = static_cast<int8_t>(clamp_axis(static_cast<int>(out.game.move_y) + clamp_axis(pad_y)));
        out.map_move_x = static_cast<int8_t>(clamp_axis(static_cast<int>(out.map_move_x) + clamp_axis(pad_x)));
        out.map_move_y = static_cast<int8_t>(clamp_axis(static_cast<int>(out.map_move_y) + clamp_axis(pad_y)));

        if (SDL_GameControllerGetButton(tracker.pad, SDL_CONTROLLER_BUTTON_A))
            out.game.jump_held = true;
        if (SDL_GameControllerGetAxis(tracker.pad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) >= TRIGGER_THRESHOLD)
            out.game.shoot_held = true;
        if (SDL_GameControllerGetButton(tracker.pad, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER))
            out.game.lock_held = true;
        if (SDL_GameControllerGetButton(tracker.pad, SDL_CONTROLLER_BUTTON_X))
            out.game.dash_held = true;
    }

    // Q o LT: queda pendiente hasta que main.cpp lo consuma en un tick fisico (como pending_jump)
    out.weapon_switch_pressed = tracker.pending_weapon_switch;

    return out;
}
