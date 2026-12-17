// Ritmo de cuadros en PC: frecuencia del monitor y resolucion de 1 ms del temporizador de Windows.
#pragma once
#include <SDL.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#endif

inline int query_display_refresh_hz(SDL_Window *w)
{
    SDL_DisplayMode dm = {};
    int idx = w ? SDL_GetWindowDisplayIndex(w) : 0;
    if (idx < 0)
        idx = 0;
    if (SDL_GetCurrentDisplayMode(idx, &dm) == 0 && dm.refresh_rate > 0)
        return dm.refresh_rate;
    return 60;
}

struct WinTimerPeriodGuard
{
#ifdef _WIN32
    WinTimerPeriodGuard() { timeBeginPeriod(1); }
    ~WinTimerPeriodGuard() { timeEndPeriod(1); }
#endif
};
