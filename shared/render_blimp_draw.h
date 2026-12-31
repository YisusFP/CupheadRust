#pragma once
// Dibujo de Hilda Berg compartido por render_blimp.cpp (jefa, luna, avion) y render_blimp_objects.cpp
// (esbirros, proyectiles, OVNIs). Hay dos atlas: el principal (pack_blimp_atlas.py) y el complementario
// (pack_blimp_extra_atlas.py: canonero B y peashot encogido).
#include "render_anim.h"
#include "blimp_atlas.h"
#include "blimp_extra_atlas.h"
#include "plane_bomb_atlas.h"
#include "plane_mugman.h"

struct BlimpAtlas
{
    const Sprite *pages;
    const SpriteAnimDef *anims;
    const SpriteFrame *frames;
    int count;
};

#ifdef __PSP__
extern const SpriteFrame *blimp_nat_frames();
extern const SpriteFrame *blimp_nat_extra_frames();
extern const SpriteFrame *blimp_nat_bomb_frames();
extern const Sprite *blimp_nat_pages();
extern const Sprite *blimp_nat_extra_pages();
extern const Sprite *blimp_nat_bomb_pages();

inline BlimpAtlas blimp_main_atlas(const Sprite *, SDL_Renderer * = nullptr)
{
    return {blimp_nat_pages(), BLIMP_ANIMS, blimp_nat_frames(), BLIMP_ANIM_COUNT};
}

inline BlimpAtlas blimp_extra_atlas(const Sprite *, SDL_Renderer * = nullptr)
{
    return {blimp_nat_extra_pages(), BLIMP_EXTRA_ANIMS, blimp_nat_extra_frames(), BLIMP_EXTRA_ANIM_COUNT};
}

inline BlimpAtlas blimp_bomb_atlas(const Sprite *)
{
    return {blimp_nat_bomb_pages(), PLANE_BOMB_ANIMS, blimp_nat_bomb_frames(), PLANE_BOMB_ANIM_COUNT};
}
#else
inline BlimpAtlas blimp_main_atlas(const Sprite *pages, SDL_Renderer *r = nullptr)
{
    BlimpAtlas a = {pages, BLIMP_ANIMS, BLIMP_FRAMES, BLIMP_ANIM_COUNT};
    plane_mugman(a, false, r);
    return a;
}

inline BlimpAtlas blimp_extra_atlas(const Sprite *pages, SDL_Renderer *r = nullptr)
{
    BlimpAtlas a = {pages, BLIMP_EXTRA_ANIMS, BLIMP_EXTRA_FRAMES, BLIMP_EXTRA_ANIM_COUNT};
    plane_mugman(a, true, r);
    return a;
}

inline BlimpAtlas blimp_bomb_atlas(const Sprite *page)
{
    return {page, PLANE_BOMB_ANIMS, PLANE_BOMB_FRAMES, PLANE_BOMB_ANIM_COUNT};
}
#endif

// Animacion `anim` del atlas en el punto del mundo (wx, wy). `angle` en grados de SDL (horario);
// `flip` espeja en x antes de rotar (escala -1 del transform). `flash`: HitFlash, el % de su
// material mat_boss_screen_NN (hit_screen.h) o 0.
void blimp_draw_anim(SDL_Renderer *r, const BlimpAtlas &a, int anim, float t, float wx, float wy, bool flip = false,
                     double angle = 0.0, Uint8 alpha = 255, int flash = 0, float scale = 1.0f);

// Duracion del clip en segundos (para encadenar un clip de entrada con su bucle).
float blimp_anim_len(const BlimpAtlas &a, int anim);

// Clip `intro` y luego su bucle `loop`, contando `t` desde que empezo la entrada.
void blimp_draw_chain(SDL_Renderer *r, const BlimpAtlas &a, int intro, int loop, float t, float wx, float wy,
                      bool flip = false, double angle = 0.0);

// render_blimp_objects.cpp
void draw_blimp_objects(SDL_Renderer *r, const BlimpAtlas &atlas, const BlimpAtlas &extra, const BlimpView &v,
                        float now);
void draw_blimp_ufos(SDL_Renderer *r, const BlimpAtlas &atlas, const BlimpView &v, float beam_dur = 0.5f);
