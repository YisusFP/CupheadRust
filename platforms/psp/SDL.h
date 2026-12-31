#pragma once
// Solo las firmas que consumen los dibujantes compartidos. El backend es sceGu.
#include <cstdint>
using Uint8 = uint8_t;
using Uint32 = uint32_t;
using SDL_AudioDeviceID = unsigned;
struct SDL_Rect { int x, y, w, h; };
struct SDL_FRect { float x, y, w, h; };
struct SDL_FPoint { float x, y; };
struct SDL_Color { Uint8 r, g, b, a; };
struct SDL_Vertex {SDL_FPoint position; SDL_Color color; SDL_FPoint tex_coord;};
enum SDL_RendererFlip { SDL_FLIP_NONE=0, SDL_FLIP_HORIZONTAL=1, SDL_FLIP_VERTICAL=2 };
enum SDL_BlendMode { SDL_BLENDMODE_NONE, SDL_BLENDMODE_BLEND, SDL_BLENDMODE_ADD, SDL_BLENDMODE_MOD, SDL_BLENDMODE_SCREEN };
struct SDL_Renderer {
    SDL_Color color;
    SDL_BlendMode mode;
    float ox=0,oy=0;
    float zoom=1; // SDL_RenderSetScale, igual en los dos ejes: solo lo usa el mapa del infierno, y solo en los sprites.
    float tilt=0,tilt_c=1,tilt_s=0; // gu_tilt: todo gira estos grados con el centro de la pantalla (la camara de Chips Bettigan).
    bool upside_down=false; // Todo lo que se dibuje va reflejado de arriba abajo (Funhouse Frazzle, colgado del techo).
};
struct Cover { uint32_t some[64][2],full[64][2]; }; // occlusion.h
struct SDL_Texture {
    char path[64];
    int w, h, tw, th, slot;
    SDL_Color color;
    SDL_BlendMode mode;
    SDL_Rect crop;
    SDL_Texture* source;
    bool mugman;
    float u_scale,v_scale;
    const Cover* cover;  // Valido si coverLevel coincide con la carga actual.
    unsigned coverLevel;
    const struct PaletteTone* tone; // Paleta repintada (palette_tone.h), o nulo.
    float tone_level;
};
inline int SDL_SetTextureAlphaMod(SDL_Texture* t, Uint8 a) { t->color.a=a; return 0; }
inline int SDL_GetTextureAlphaMod(SDL_Texture* t, Uint8* a) { *a=t->color.a; return 0; }
inline int SDL_SetTextureBlendMode(SDL_Texture* t, SDL_BlendMode m) { t->mode=m; return 0; }
inline int SDL_GetTextureBlendMode(SDL_Texture* t, SDL_BlendMode* m) { *m=t->mode; return 0; }
inline int SDL_SetTextureColorMod(SDL_Texture* t, Uint8 r, Uint8 g, Uint8 b) {
    t->color={r,g,b,t->color.a}; return 0;
}
inline int SDL_GetTextureColorMod(SDL_Texture* t, Uint8* r, Uint8* g, Uint8* b) {
    *r=t->color.r; *g=t->color.g; *b=t->color.b; return 0;
}
inline int SDL_QueryTexture(SDL_Texture* t, Uint32*, int*, int* w, int* h) {
    if(w) *w=t->w;
    if(h) *h=t->h;
    return 0;
}
inline int SDL_RenderSetScale(SDL_Renderer* r, float x, float) { r->zoom=x; return 0; }
inline void SDL_RenderGetScale(SDL_Renderer* r, float* x, float* y) { *x=*y=r->zoom; }
inline int SDL_SetRenderDrawBlendMode(SDL_Renderer* r, SDL_BlendMode m) { r->mode=m; return 0; }
inline int SDL_SetRenderDrawColor(SDL_Renderer* r, Uint8 a, Uint8 b, Uint8 c, Uint8 d) {
    r->color={a,b,c,d}; return 0;
}
// Lo que piden solo los dibujos compartidos con version de PSP (render_djimmi*).
bool gu_mugman();
void gu_dunes(float shade);
void gu_group_hold(bool on); // occlusion.h
void gu_tilt(SDL_Renderer*,float degrees); // lo liso que llena la pantalla no gira; 0 lo quita
void gu_lamp_sprite(SDL_Texture*,const SDL_Rect& src,const SDL_FRect& dst,const Uint8* lamp,float shade);
// Un sprite girado (como SDL_RenderCopyExF) con un color por vertice de una rejilla: `knots` son las alturas de sus filas y
// `span`, las celdas de cada una que se pintan.
void gu_shaded_grid(SDL_Renderer*,SDL_Texture*,const SDL_Rect& src,const SDL_FRect& dst,float angle,const SDL_FPoint& pivot,
                    int cols,int rows,const float* knots,const Uint8 (*span)[2],const Uint32* color);
// `n` cuadrilateros (cuatro puntos de pantalla cada uno) con la imagen que da el mapa {u=ax+by+c, v=dx+ey+f}.
void gu_mapped_quads(SDL_Texture*,const SDL_FPoint*,int n,const float* map,bool solid);
// Triangulos sueltos con o sin textura, o un cuadrilatero liso con indices.
int SDL_RenderGeometry(SDL_Renderer*,SDL_Texture*,const SDL_Vertex*,int,const int*,int);
int SDL_RenderClear(SDL_Renderer*);
int SDL_RenderCopyExF(SDL_Renderer*,SDL_Texture*,const SDL_Rect*,const SDL_FRect*,float,const SDL_FPoint*,SDL_RendererFlip);
inline int SDL_RenderCopyF(SDL_Renderer* r,SDL_Texture* t,const SDL_Rect* s,const SDL_FRect* d) {
    return SDL_RenderCopyExF(r,t,s,d,0,nullptr,SDL_FLIP_NONE);
}
inline int SDL_RenderCopy(SDL_Renderer* r,SDL_Texture* t,const SDL_Rect* s,const SDL_Rect* d) {
    if(!d) return SDL_RenderCopyF(r,t,s,nullptr);
    SDL_FRect f={(float)d->x,(float)d->y,(float)d->w,(float)d->h};
    return SDL_RenderCopyF(r,t,s,&f);
}
int SDL_RenderFillRectF(SDL_Renderer*,const SDL_FRect*);
inline int SDL_RenderFillRect(SDL_Renderer* r,const SDL_Rect* d) {
    if(!d) return SDL_RenderFillRectF(r,nullptr);
    SDL_FRect f={(float)d->x,(float)d->y,(float)d->w,(float)d->h};
    return SDL_RenderFillRectF(r,&f);
}
int SDL_RenderDrawLineF(SDL_Renderer*,float,float,float,float);
