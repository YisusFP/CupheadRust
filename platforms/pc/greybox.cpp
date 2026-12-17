#include "greybox.h"
#include "input.h"
#include <algorithm>
#include <cstdio>

int run_greybox(SDL_Window *window, SDL_Renderer *renderer, const GreyboxScene &scene)
{
    constexpr double step = 1.0 / 60.0;
    const double counter_frequency = static_cast<double>(SDL_GetPerformanceFrequency());
    Uint64 previous = SDL_GetPerformanceCounter();
    double accumulated = 0.0;
    GameState state{};
    InputTracker input{};
    open_first_gamepad(input);
    bool hitboxes = scene.show_hitboxes;
    uint32_t seed = SDL_GetTicks();
    scene.init(&state, seed);
    std::puts("Greybox: flechas para moverte y apuntar, Z salto/parry, X disparo, Shift dash, C fijar mira, V EX, F1 hitboxes, R reiniciar, Esc salir.");
    scene.update_title(window, state, hitboxes);
    Uint32 last_title = SDL_GetTicks();

    while (true)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT ||
                (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_ESCAPE))
            {
                close_gamepad(input);
                return 0;
            }
            if (event.type == SDL_KEYDOWN)
                queue_game_button_press(input, event.key);
            else
                handle_gamepad_event(input, event);
        }

        FrameInput frame = poll_frame_input(input, SDL_GetKeyboardState(nullptr));
        if (frame.debug_toggled)
            hitboxes = !hitboxes;
        if (frame.retry_pressed)
            scene.init(&state, ++seed);

        const Uint64 now = SDL_GetPerformanceCounter();
        accumulated += std::min(static_cast<double>(now - previous) / counter_frequency, 0.1);
        previous = now;
        while (accumulated >= step)
        {
            if (!scene.stop_on_result || (!state.level_won && state.hp > 0))
                game_update(&state, &frame.game, static_cast<float>(step));
            accumulated -= step;
            frame.game.jump_pressed = input.pending_jump = false;
            frame.game.dash_pressed = input.pending_dash = false;
            frame.game.ex_pressed = input.pending_ex = false;
        }
        const Uint32 ticks = SDL_GetTicks();
        if (frame.debug_toggled || frame.retry_pressed || ticks - last_title >= 250)
        {
            scene.update_title(window, state, hitboxes);
            last_title = ticks;
        }
        scene.draw(renderer, state, hitboxes);
        SDL_RenderPresent(renderer);
        SDL_Delay(1);
    }
}
