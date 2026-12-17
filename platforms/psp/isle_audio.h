#pragma once
#include "audio.h"
#include "native.h"
#include <algorithm>
#include <cstring>
#include <cstdlib>
struct SDL_GameController;
inline bool SDL_RectEmpty(const SDL_Rect*r){return !r || r->w<=0 || r->h<=0;}
struct SDL_Event;
struct SDL_KeyboardEvent;
using SDL_JoystickID=int;
inline unsigned SDL_GetTicks(){return sceKernelGetSystemTimeWide()/1000;}
inline void SDL_DestroyTexture(SDL_Texture*){}
inline bool SDL_IntersectRect(const SDL_Rect*a,const SDL_Rect*b,SDL_Rect*out){
    int x=std::max(a->x,b->x),y=std::max(a->y,b->y);
    *out={x,y,std::min(a->x+a->w,b->x+b->w)-x,std::min(a->y+a->h,b->y+b->h)-y};
    return out->w>0&&out->h>0;
}
inline void SDL_RenderDrawRectF(SDL_Renderer*r,const SDL_FRect*d){
    float x=d->x,y=d->y,a=x+d->w,b=y+d->h;
    SDL_RenderDrawLineF(r,x,y,a,y); SDL_RenderDrawLineF(r,a,y,a,b);
    SDL_RenderDrawLineF(r,a,b,x,b); SDL_RenderDrawLineF(r,x,b,x,y);
}
inline void audio_play_sfx(AudioEngine& a,const SoundClip& c,float v){
    audio_lock(&a);
    audio_play_sfx_unlocked(&a,&c,v);
    audio_unlock(&a);
}
inline void isle_play(AudioEngine* a,const SoundClip*c,float v=.65f,float=1.f){
    audio_play_sfx_unlocked(a,c,v);
}
inline void audio_play_sfx_loop_unlocked(AudioEngine*a,const SoundClip*c,float v){
    audio_play_sfx_unlocked(a,c,v,true);
}
inline void music_open_stream_playlist(AudioEngine* a,const char*first,const char*,float v){
    music_open_stream(a,first,v);
}
int isle_commit(const char*temp,const char*path);
extern "C" void isle_shop_tick(void*,float);
