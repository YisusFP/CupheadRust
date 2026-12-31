#pragma once
#include "render_djimmi_masks.h"

// Djimmi en sus tres cuerpos, su alfombra, su cofre, las manos y los titeres, con los sortingOrder de
// scene_level_flying_genie.unity. Que va delante de que lo decide render_djimmi.cpp.
namespace genie
{
// Los SpriteRenderer del genio en cada DjimmiClip; -1 = apagado. `box` y `lid` van por delante del cuerpo y dejan
// sitio entre los dos a lo que sale del cofre.
struct Layers { int under, body, box, lid, top; };
constexpr Layers LAYERS[DJIMMI_CLIPS] = {
    {-1, -1, -1, -1, -1},
    {-1, WaitBody, -1, -1, -1},
    {-1, AppearBody, -1, -1, -1},
    {-1, AppearEndBody, -1, -1, AppearEndTop},
    {-1, IdleBody, -1, -1, -1},
    {-1, ChestInBody, ChestInBox, ChestInLid, -1},
    {-1, ChestIdleBody, ChestBox, ChestLid, -1},
    {-1, SkullBody, ChestBox, ChestLid, -1},
    {ChestOutUnder, ChestOutBody, ChestOutBox, -1, -1},
    {-1, MeditateBody, -1, -1, -1},
    {-1, HeadTurnBody, -1, -1, -1},
    {-1, HeadRollBody, -1, -1, -1},
    {MorphUnder, MorphBody, -1, -1, MorphTop},
    {-1, PuppetInBody, -1, -1, -1},
    {-1, PuppetIdleBody, -1, -1, -1},
    {-1, AimInBody, -1, -1, -1},
    {-1, AimBody, -1, -1, -1},
    {-1, AimOutBody, -1, -1, -1},
    {-1, PuppetDeathBody, -1, -1, -1},
    {-1, HandPuppetBody, -1, -1, -1},
    {-1, HandPuppetLoopBody, -1, -1, -1},
    {-1, GiantInBody, -1, -1, -1},
    {-1, GiantSettleBody, -1, -1, -1},
    {-1, GiantIdleBody, -1, -1, -1},
    {-1, GiantAttackBody, -1, -1, -1},
    {-1, GiantDeathBody, -1, -1, -1},
};

// `genie_morph`, hijo Top: los 19 cuadros en que la espiral de la cabeza sigue dando vueltas y se encoge (x, y, escala).
// Despues el mismo hijo vuelve al centro del genio y es el destello.
constexpr float MORPH_SPIRAL[][3] = {
    {113.9f, 267.8f, 1.000f}, {116.9f, 266.6f, 0.965f}, {115.7f, 263.4f, 0.940f}, {119.0f, 263.0f, 0.923f},
    {121.7f, 256.1f, 0.911f}, {126.0f, 250.2f, 0.902f}, {134.6f, 249.6f, 0.895f}, {144.0f, 247.1f, 0.888f},
    {155.2f, 251.2f, 0.877f}, {172.0f, 258.0f, 0.862f}, {191.9f, 265.7f, 0.840f}, {206.3f, 272.5f, 0.808f},
    {211.0f, 284.8f, 0.766f}, {211.4f, 287.4f, 0.710f}, {210.8f, 290.8f, 0.639f}, {212.1f, 288.7f, 0.551f},
    {209.2f, 291.9f, 0.443f}, {204.7f, 292.5f, 0.313f}, {199.7f, 293.2f, 0.072f},
};

struct Boss
{
    const Art &a;
    const DjimmiView &v;
    bool lit; // el destello de golpe esta en su cuadro encendido

    const Layers &layers() const { return LAYERS[v.clip < DJIMMI_CLIPS ? v.clip : 0]; }

    // En las cajas del cofre el reloj es el suyo, no el del cuerpo.
    void part(int clip, float t, bool flash = false) const
    {
        if (clip >= 0) a.at(clip, v.x, v.y, 1, t, flash);
    }

    // Enemies: la alfombra y el cuerpo.
    void body() const
    {
        faded(a, Carpet, v.carpet_x, v.carpet_y, v.carpet_alpha);
        const Layers &l = layers();
        part(l.under, v.clip_t);
        if (l.body >= 0)
        {
            blend(a, l.body, v.alpha);
            part(l.body, v.clip_t, lit && v.stage != DJIMMI_COFFIN);
            blend(a, l.body, 1);
        }
        constexpr int MORPH_N = int(sizeof(MORPH_SPIRAL) / sizeof(MORPH_SPIRAL[0]));
        const int f = int(v.clip_t * 24);
        if (v.clip == DJIMMI_MORPHING && f >= 0 && f < MORPH_N)
            a.at(l.top, v.x + MORPH_SPIRAL[f][0], v.y + MORPH_SPIRAL[f][1], MORPH_SPIRAL[f][2], v.clip_t);
        else
            part(l.top, v.clip_t);
        // la espiral que le da vueltas en la cabeza
        if (v.clip == DJIMMI_HEAD_ROLL)
        {
            constexpr int N = int(sizeof(SPIRAL_AT) / sizeof(SPIRAL_AT[0]));
            const int f = int(v.clip_t * 24) % N;
            a.at(Spiral, v.x + SPIRAL_AT[f][0], v.y + SPIRAL_AT[f][1], 1, 0, false, -360.f * f / N);
        }
        if (v.clip == DJIMMI_HAND_PUPPET_LOOP) toys();
    }

    // scene_level_flying_genie: Chest y ChestTop estan en (-27, 20) respecto al genio.
    void chest_box() const
    {
        const int clip = layers().box;
        if (clip >= 0) a.at(clip, v.x - 27.f, v.y + 20.f, 1, chest_t());
    }
    void chest_lid() const
    {
        const int clip = layers().lid;
        if (clip >= 0) a.at(clip, v.x - 27.f, v.y + 20.f, 1, chest_t());
    }

    // Enemies, 200: el humo con el que aparecio, que se va por la izquierda.
    void smoke() const
    {
        if (v.smoke_t < 0) return;
        const float t = v.smoke_t - 14 * FRAME, x = -10 - 200 * std::max(0.f, t);
        if (t < 0)
            a.at(Puff, -10, -66, 1, v.smoke_t);
        else if (x > -740)
            faded(a, PuffLoop, x, -66, (x + 740) / 200, t);
    }

    // Enemies: la espiral sobre el avion. Aparece en un segundo, gira a saltos y al soltarlo se encoge.
    void spiral() const
    {
        if (v.spiral_t < 0) return;
        const float left = v.spiral_out < 0 ? 1.f : 1 - v.spiral_out;
        if (left <= 0) return;
        const float turns = v.spiral_out < 0 && v.spiral_t > 1 ? std::floor((v.spiral_t - 1) * 12) / 12 : 0;
        faded(a, Spiral, v.plane.x, v.plane.y, v.spiral_t, 0, v.spiral_out < 0 ? .5f : left, -360 * turns);
    }

    // Effects: las chispas de la boca mientras dispara y el humo de la muerte del gigante.
    void effects() const
    {
        if (v.clip == DJIMMI_AIM) a.at(Spark, v.x, v.y, 1, v.clip_t);
        if (v.clip == DJIMMI_GIANT_DEATH)
        {
            const float t = std::fmod(v.clip_t, 19 * FRAME);
            puff(7.6f, 88.9f, t - 4 * FRAME);
            puff(-55, -205, t - 12 * FRAME);
        }
    }

    // La de atras va con el fondo; la de delante, por encima del avion.
    void hand(int clip) const
    {
        constexpr float RISE = 1.25f, HOLD = .8f, LOW = -645, HIGH = -145;
        const float t = v.hands_t;
        if (t < 0 || t > 2 * RISE + HOLD) return;
        const float k = t < RISE ? t / RISE : t < RISE + HOLD ? 1 : (2 * RISE + HOLD - t) / RISE;
        a.at(clip, -34, LOW + (HIGH - LOW) * k, 2, t);
    }

    // El titere pequeno: cuerpo, hilos y, por separado, la cabeza que apunta.
    void tiny() const
    {
        if (!v.tiny_on) return;
        const float t = v.tiny_t;
        const int look = std::min<int>(v.tiny_look, 4), turn = std::min(look, 3);
        switch (v.tiny)
        {
        case DJIMMI_TINY_IN: a.at(TinyIn, v.tiny_x, v.tiny_y, 1, t, v.tiny_flash); break;
        case DJIMMI_TINY_DANCE: tiny_part(TinyDance, t); break;
        case DJIMMI_TINY_WARN_UP:
            tiny_part(TinyWarnUp, t);
            tiny_part(TinyWarnUpSmokeA, t);
            tiny_part(TinyWarnUpSmokeB, t);
            break;
        case DJIMMI_TINY_WARN_DOWN:
            tiny_part(TinyWarnDown, t);
            for (int smoke : {TinyWarnDownSmokeA, TinyWarnDownSmokeB}) upside_down(smoke, t);
            break;
        case DJIMMI_TINY_AIM:
            tiny_part(TinyBoil, a.clock);
            tiny_part(TinyAim0 + look, t);
            break;
        case DJIMMI_TINY_SHOOT:
            if (t >= 6 * FRAME && t < 13 * FRAME) tiny_part(TinyString, t);
            tiny_part(TinyShoot0 + look, t);
            tiny_part(TinyShootHead0 + look, t);
            break;
        case DJIMMI_TINY_TURN_DOWN:
        case DJIMMI_TINY_TURN_UP:
            tiny_part(TinyBoil, a.clock);
            tiny_part(TinyTurn0 + turn, v.tiny == DJIMMI_TINY_TURN_DOWN ? t : 2.9f * FRAME - t);
            break;
        case DJIMMI_TINY_DEATH: tiny_part(TinyDeath, t); break;
        case DJIMMI_TINY_DEAD: tiny_part(TinyDead, t); break;
        }
    }

private:
    // `Sprite`, el hijo que lleva los dibujos desde que baila.
    static constexpr float TINY_X = -1.7f, TINY_Y = 167.9f;

    float chest_t() const { return v.clip == DJIMMI_CHEST_IN || v.clip == DJIMMI_CHEST_OUT ? v.clip_t : -1; }

    void puff(float x, float y, float t) const
    {
        if (t >= 0 && t < 9 * FRAME) a.at(GiantPuff, v.x + x, v.y + y, 1, t);
    }

    // Lo que cuelga de la mano gigante en la ruta secreta, 110; los hilos, 140 y 150.
    void toys() const
    {
        a.at(Robot, v.x + 86.7f, v.y - 446, 1, v.clip_t);
        a.at(Rock, v.x + 33.4f, v.y - 328.4f, 1, v.clip_t);
        a.at(Dino, v.x - 104, v.y - 426.4f, 1, v.clip_t);
        if (!v.tiny_on) a.at(TinyIn, v.x - 53.3f, v.y - 842.6f, 1, 0);
        part(StringB, v.clip_t);
        part(StringA, v.clip_t);
    }

    void tiny_part(int clip, float t) const
    {
        const float side = v.tiny_flip ? -1.f : 1.f;
        a.at(clip, v.tiny_x + TINY_X * side, v.tiny_y + TINY_Y, side, std::max(0.f, t), v.tiny_flash);
    }

    // SpriteTop_Flipped: el humo del aviso, boca abajo.
    void upside_down(int clip, float t) const
    {
        const SpriteFrame &f = a.frame(clip, t, false);
        const float side = v.tiny_flip ? -1.f : 1.f, x = v.tiny_x - 29 * side, y = v.tiny_y - 465;
        SDL_Texture *tex = a.pages[f.page].tex;
        if (!tex) return;
        const SDL_Rect src{f.x, f.y, f.w, f.h};
        const float left = side > 0 ? f.ox : -float(f.ox + f.w);
        const SDL_FRect dst{to_screen_fx(x + left), to_screen_fy(y + f.oy + f.h), float(f.w), float(f.h)};
        const int mirror = SDL_FLIP_VERTICAL | (side < 0 ? SDL_FLIP_HORIZONTAL : 0);
        SDL_RenderCopyExF(a.r, tex, &src, &dst, 0, nullptr, SDL_RendererFlip(mirror));
    }
};
}
