#pragma once
#include "render_isle2.h"
#include "wally_atlas.h"

// Wally, su hijo, el corazon y las enfermeras, en el orden (sortingOrder) de scene_level_flying_bird.unity. Que va
// delante de que lo decide render_wally.cpp.
namespace cuckoo
{
using namespace wally_art;
using isle2::Art;
constexpr float FRAME = 1.f / 24;

// Los SpriteRenderer del cuco en cada clip, en el orden de WallyClip; -1 = apagado.
struct Layers { int feet, house, head, top; };
constexpr Layers LAYERS[WALLY_CLIPS] = {
    {IntroLoopFeet, IntroLoopHouse, -1, IntroLoopTop},
    {IntroFeet, IntroHouse, IntroHead, -1},
    {IdleFeet, IdleHouse, IdleHead, -1},
    {BlinkFeet, BlinkHouse, BlinkHead, -1},
    {SpitFeet, SpitHouse, SpitHead, SpitTop},
    {LasersFeet, LasersHouse, LasersHead, -1},
    {WhistleFeet, WhistleHouse, WhistleHead, -1},
    {-1, -1, FeathersInHead, -1},
    {-1, -1, FeathersHead, -1},
    {-1, -1, FeathersOutHead, -1},
    {PantFeet, PantHouse, PantHead, -1},
    {PantOutFeet, PantOutHouse, PantOutHead, -1},
    {-1, -1, -1, -1}, // la muerte tiene sus propias piezas
    {-1, -1, BedIdleHead, -1},
    {-1, -1, BedNineHead, -1},
    {-1, -1, BedMiddleHead, -1},
    {-1, -1, BedEndHead, -1},
    {-1, -1, DumpInHead, -1},
    {-1, -1, DumpHead, DumpTop},
    {-1, -1, DumpPostHead, DumpPostTop},
    {-1, -1, DumpOutHead, -1},
    {-1, -1, HeartInHead, -1},
    {-1, -1, HeartLoopHead, HeartLoopTop},
    {-1, -1, HeartOutHead, -1},
    {-1, -1, BedDeathHead, -1},
};

struct Boss
{
    const Art &a;
    const WallyView &v;
    bool lit; // el destello de golpe esta en su cuadro encendido

    bool on_stage() const { return v.form != WALLY_GONE; }
    bool in_bed() const { return v.form >= WALLY_REVIVING; }

    // Enemies, de -20 a 1.
    void body() const
    {
        if (!on_stage()) return;
        if (v.clip == WALLY_DEATH)
        {
            house_falls_apart();
            return;
        }
        const Layers &l = LAYERS[v.clip];
        const bool flash = lit && !v.heart_on && v.son != WALLY_SON_ALIVE;
        for (int clip : {l.feet, l.house, l.head})
            if (clip >= 0) a.at(clip, v.x, v.y, 1, v.clip_t, flash);
    }

    // Projectiles, orden 1000: el pico que tapa el huevo, el corazon o la basura al salir.
    void beak() const
    {
        const int top = on_stage() && v.clip != WALLY_DEATH ? LAYERS[v.clip].top : -1;
        if (top >= 0) a.at(top, v.x, v.y, 1, v.clip_t, lit && !v.heart_on);
    }

    // Enemies, 2 y 3.
    void heart() const
    {
        if (!v.heart_on) return;
        const float sx = v.heart_faces_right ? -v.heart_scale : v.heart_scale;
        a.at(Heart, v.heart_x, v.heart_y, sx, v.heart_t, lit);
        const bool biting = v.mouth_t >= 0 && v.mouth_t < 10 * FRAME;
        a.at(biting ? MouthAttack : Mouth, v.heart_x, v.heart_y, sx, biting ? v.mouth_t : v.heart_t, lit);
    }

    // Enemies, 5 y 6: las enfermeras van delante de la camilla.
    void nurses() const
    {
        if (!in_bed()) return;
        if (v.dead)
        {
            a.at(Salt, v.x - 166, v.y - 8, 1, v.clip_t);
            a.at(Pepper, v.x + 137, v.y + 5, -1, v.clip_t);
            return;
        }
        a.at(throwing(0) ? NurseLThrow : NurseL, v.x, v.y + v.nurse_lift, 1, v.nurse_t[0]);
        a.at(throwing(1) ? NurseRThrow : NurseR, v.x, v.y + v.nurse_lift, 1, v.nurse_t[1]);
    }

    // Effects: la saliva de las enfermeras al lanzar y la del cuco al soltar el corazon.
    void spit() const
    {
        if (!in_bed() || v.dead) return;
        static const SDL_FPoint MOUTH[2] = {{-424, 244}, {342, 240}};
        for (int i = 0; i < 2; ++i)
            if (throwing(i) && v.nurse_t[i] >= 13 * FRAME)
                a.at(NurseSpit, v.x + MOUTH[i].x, v.y + MOUTH[i].y + v.nurse_lift, 1, v.nurse_t[i] - 13 * FRAME);
        if (v.heart_on && v.heart_t < 12 * FRAME) a.at(HeartSpit, v.x + 117, v.y + 149, 1, v.heart_t);
    }

    // Enemies, 0.
    void son() const
    {
        if (v.son == WALLY_SON_OFF) return;
        const float dir = v.son_faces_right ? -1.f : 1.f;
        float t = v.son_clip_t;
        int clip = Son;
        switch (v.son_clip)
        {
        case WALLY_SON_TURN: clip = SonTurn; break;
        case WALLY_SON_SHOOT: clip = SonShoot; break;
        case WALLY_SON_DIE:
            clip = t < 8 * FRAME ? SonDie : SonDead;
            if (clip == SonDead) t -= 8 * FRAME;
            break;
        }
        a.at(clip, v.son_x, v.son_y, dir, t, lit);
    }

private:
    bool throwing(int i) const { return v.nurse_throws >> i & 1; }

    // bird_death: en el cuadro 46 la casa se parte en seis, cada pieza con su propia curva de posicion.
    void house_falls_apart() const
    {
        const float x = v.x, y = v.y - 228, frame = v.clip_t * 24;
        if (frame >= 46)
        {
            static const struct { int clip; float x, y, end; } PART[6] = {
                {DeathLeft, -798, 745, 57}, {DeathBottom, 12, -794, 54}, {DeathBack, 912, 0, 52},
                {DeathTop, 0, 814, 55}, {DeathFront, -1414, 0, 57}, {DeathRight, 773, -690, 56}};
            for (const auto &p : PART)
            {
                const float t = std::min(1.f, (frame - 46) / (p.end - 46)), u = t + t * t * (1 - t);
                a.at(p.clip, x + p.x * u, y + 95 + (p.y - 95) * u, 1, v.clip_t);
            }
        }
        a.at(Death, x, y, 1, v.clip_t);
    }
};
}
