#pragma once
// Cuanto se corre cada color de la imagen final (ChromaticAberrationFilmGrain: `r`, `g`, `b`), en pixeles de 1280x720 y
// con la y hacia abajo; `blur` es el paso del desenfoque de mas (BlurGamma), tambien en pixeles.
struct ChromaShift
{
    float r_dx, r_dy, g_dx, g_dy, b_dx, b_dy;
    float blur;
};
