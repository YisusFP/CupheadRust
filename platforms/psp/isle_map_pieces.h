#pragma once
#include <SDL.h>
// Each rectangular cut contributes at most two grid boundaries per axis.
// Six cuts in worldmap_depth.h therefore leave at most 13x13 cells per tile.
struct MapPieces {
    SDL_Rect data[13*13]{};
    unsigned count=0;
    const SDL_Rect* begin() const {return data;}
    const SDL_Rect* end() const {return data+count;}
    void push_back(SDL_Rect rect) { if(count<13*13) data[count++]=rect; }
};
