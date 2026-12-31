// Lo que esta quieto, en un pixel entero de la pantalla: en PSP cada texel de sus hojas cae entonces en el suyo
// (platforms/psp/pack_palace.py). En PC no cambia nada.
#pragma once
#include "render.h"

struct StillPoint { float x, y; };

#ifdef __PSP__
namespace still_grid
{
constexpr float ACROSS = 480.f / 1280.f, DOWN = 272.f / 720.f;
constexpr float whole(float v, float k)
{
    const float t = v * k + .5f;
    const int n = int(t);
    return float(n > t ? n - 1 : n) / k;
}
}
constexpr StillPoint still(StillPoint p) { return {still_grid::whole(p.x, still_grid::ACROSS), still_grid::whole(p.y, still_grid::DOWN)}; }
inline void still_camera()
{
    g_cam_x = still_grid::whole(g_cam_x, still_grid::ACROSS);
    g_cam_y = still_grid::whole(g_cam_y, still_grid::DOWN);
}
#else
constexpr StillPoint still(StillPoint p) { return p; }
inline void still_camera() {}
#endif
