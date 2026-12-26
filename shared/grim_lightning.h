#pragma once

// El dibujo y dispatch_tick_audio se ejecutan en el hilo principal.
// Un rayo puede iluminar varios cuadros, pero solo produce un trueno.
namespace matchstick
{
inline unsigned &lightning_serial()
{
    static unsigned serial = 0;
    return serial;
}
}
