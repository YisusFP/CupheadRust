#pragma once
#include "bee_timing.h"
#include "bee_art.h"
#include "render_isle2.h"
#include <algorithm>
#include <cmath>

// El policia, la reina en sus dos primeras formas y todo lo que lanzan. El core dice que hace cada uno y desde cuando;
// aqui solo se elige el clip. Quien va delante de quien lo decide render_bee.cpp.
namespace bee_cast
{
using isle2::Art;
using namespace bee_art;

// Cuadro `t` segundos despues de empezar un clip que solo se ve una vez (en Unity casi todos estan en bucle).
inline float held(int clip, float t) { return std::max(0.f, std::min(t, (clips[clip].count - .5f) / clips[clip].fps)); }
inline float length(int clip) { return clips[clip].count / clips[clip].fps; }

struct Actors
{
    const Art &a;
    const GameState &s;
    const BeeView &v;
    bool lit; // el destello de golpe esta encendido

    void once(int clip, float x, float y, float sx, float t, bool flash = false, float angle = 0) const
    {
        a.at(clip, x, y, sx, held(clip, t), flash, angle);
    }

    // La reina en la mesa mientras salen las tarjetas; se levanta con READY? y se va al decir WALLOP!
    void intro() const
    {
        float t;
        if (s.intro_state == INTRO_STATE_BATTLE)
        {
            if (s.intro_timer < INTRO_CARD_START) { a.at(IntroLoop, 0, 0, 1, s.intro_timer); return; }
            t = s.intro_timer - INTRO_CARD_START;
        }
        else if (s.intro_state == INTRO_STATE_SPAWN) t = INTRO_READY_LEN + s.intro_timer;
        else return;
        if (t < length(Intro)) once(Intro, 0, 0, 1, t);
    }

    // Enemies, 0
    void guard() const
    {
        if (v.guard_step >= GUARD_GONE) return;
        float t = v.guard_t / 60.f;
        int clip = GuardMove;
        if (v.guard_step == TURN) clip = GuardTurn;
        else if (v.guard_step == ATTACK) clip = GuardAttack;
        else if (v.guard_step >= LEAVE) { clip = GuardLeave; t += v.guard_step == FLY ? 2.f : 0.f; }
        a.at(clip, v.guard_x, v.guard_y, v.guard_side, t, lit);
    }

    // La mano que avisa antes de un hechizo, de la cadena y de la transformacion. Default, 10.
    void hand() const
    {
        const bool before = v.queen_act == WARNING || (v.queen_act == CHAIN && v.queen_t < 92) ||
                            (v.queen_act == MORPH && v.queen_t < 90);
        if (!before) return;
        const float f = v.queen_t;
        const float y = f < 10 ? 550 - 15 * f : f < 80 ? 400.f : 400 + 20 * (f - 80);
        if (y > 550) return;
        const float x = v.queen_x + v.queen_side * (v.queen_act == MORPH ? -22.f : 250.f);
        once(Warning, x, y, -v.queen_side, f / 60);
    }

    // Enemies, 2100 a 2300: los hechizos y la cadena.
    void queen() const
    {
        const float x = v.queen_x, y = v.queen_y, side = v.queen_side, t = v.queen_t / 60.f;
        switch (v.queen_act)
        {
        case SPELL_START: once(SpellStart, x, y, side, t, lit); break;
        case CHARGE: a.at(ChargeLoop, x, y, side, t, lit); break;
        case CHARGE_END: once(ChargeEnd, x, y, side, t, lit); break;
        case ATTACK_START: once(AttackStart, x, y, side, t, lit); break;
        case ATTACK_LOOP:
            a.at(AttackLoop, x, y, side, t, lit);
            a.at(CastFx, x + side * 11.6f, y - 42.9f, side, t);
            break;
        case REPEAT: once(Repeat, x, y, side, t, lit); break;
        case ATTACK_END: once(AttackEnd, x, y, side, t, lit); break;
        case CHAIN: chain(); break;
        default: break;
        }
    }

    // El cuerpo se queda arriba y de su hueco cuelga la cabeza de una cadena.
    void chain() const
    {
        if (!v.body_on) return;
        const float x = v.queen_x, side = v.queen_side, body = std::max(v.body_y, 300.f);
        a.at(ChainBody, x, body, side, -1, lit);
        a.at(Chain, x, v.body_y, side);
        a.at(ChainTop, x, body, side, -1, lit);
        if (!v.head_on) return;
        constexpr int HEAD[] = {HeadIdle, HeadStart, HeadPre, HeadDelay, HeadAttack, HeadEnd, HeadEndLoop};
        const int clip = HEAD[v.head_clip < 7 ? v.head_clip : 0];
        const float t = v.head_t / 60.f;
        const bool loop = clip == HeadIdle || clip == HeadDelay || clip == HeadEndLoop;
        a.at(clip, x, v.head_y, side, loop ? t : held(clip, t), lit);
    }

    // Transformacion: libro, hechizo y caida. Pasa a la capa Player, por delante del jugador.
    void morph() const
    {
        if (v.queen_act != MORPH || v.queen_t < ANTIC_AT) return;
        const float x = v.queen_x, y = v.queen_y, side = v.queen_side;
        const int f = v.queen_t;
        const auto from = [f](int start) { return (f - start) / 60.f; };
        if (f < TOSS_AT) a.at(Antic, x, y, side, from(ANTIC_AT));
        else if (f < CAST_AT) once(Toss, x, y, side, from(TOSS_AT));
        else if (f < MORPH_AT) once(bee_art::Cast, x, y, side, from(CAST_AT));
        else if (f < 543) once(Morph, x, y, side, from(MORPH_AT));
        else a.at(FlyDown, x, y, side, from(543));
    }

    // Default, 1: los chorros de vapor de la zambullida.
    void jets() const
    {
        if (v.queen_act != MORPH || v.queen_t < 543) return;
        const float t = (v.queen_t - 543) / 60.f;
        a.at(JetA, v.queen_x - v.queen_side * 274.7f, v.queen_y + 186.3f, v.queen_side, t);
        a.at(JetB, v.queen_x + v.queen_side * 237.3f, v.queen_y + 194.3f, v.queen_side, t);
    }

    // Foreground: el polvo y la chispa de la varita al empezar cada ataque.
    void wand() const
    {
        const int since = v.queen_act == ATTACK_START ? int(v.queen_t) : v.queen_act == ATTACK_LOOP ? v.queen_t + 13 : -1;
        const float t = (since - 2) / 60.f;
        if (since < 2) return;
        if (t < length(WandTrail)) once(WandTrail, v.queen_x, v.queen_y, v.queen_side, t);
        if (t < length(Spark)) once(Spark, v.queen_x, v.queen_y, v.queen_side, t);
    }

    template <class Fn> void each(int kind, Fn fn) const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == kind) fn(v.pieces[i]);
    }

    // Default, 0: las balas de los triangulos y la sombra redonda bajo cada seguidor.
    void low() const
    {
        each(BEE_SEED, [&](const BeePiece &p) { a.at(Seed, p.x, p.y, 1, -1, false, 90 - p.angle); });
        each(BEE_FOLLOWER, [&](const BeePiece &p) { a.at(Follower, p.x, p.y, .9f, p.t / 60.f, false, -p.angle); });
    }

    // Enemies: las obreras y su animacion de muerte (en Steam `bee_grunt_death` va en Enemies con espejo X/Y al azar).
    void grunts() const
    {
        each(BEE_GRUNT, [&](const BeePiece &p) {
            a.at(Grunt, p.x, p.y, p.facing ? -1.f : 1.f, -1, p.flash != 0);
        });
        for (int i = 0; i < v.n_fx; ++i)
        {
            const BeeFx &f = v.fx[i];
            if (f.kind != 2) continue;
            const SpriteFrame &fr = a.frame(GruntDie, held(GruntDie, f.t / 60.f), false);
            const bool fx = (f.variant & 1) != 0, fy = (f.variant & 2) != 0;
            const float dx = fx ? -float(fr.ox + fr.w) : float(fr.ox);
            const float dy = fy ? -float(fr.oy + fr.h) : float(fr.oy);
            const auto mode = SDL_RendererFlip((fx ? SDL_FLIP_HORIZONTAL : 0) | (fy ? SDL_FLIP_VERTICAL : 0));
            a.copy(fr, {to_screen_fx(f.x + dx), to_screen_fy(f.y - dy), fr.w * g_cam_zoom, fr.h * g_cam_zoom}, mode,
                   f.variant * 1.4f, false, {-dx * g_cam_zoom, -dy * g_cam_zoom});
        }
    }

    // Projectiles, -1000: las estelas, por detras de todo lo que se dispara.
    void trails() const
    {
        for (int i = 0; i < v.n_fx; ++i)
        {
            const BeeFx &f = v.fx[i];
            if (f.kind == 3 || f.kind == 4) once(Trail, f.x, f.y, 1, f.t / 60.f);
        }
    }

    // Projectiles, 0.
    void shots() const
    {
        each(BEE_FOLLOWER, [&](const BeePiece &p) { a.at(Follower, p.x, p.y, 1, p.t / 60.f, false, -p.angle); });
        each(BEE_BOMB, [&](const BeePiece &p) { a.at(p.h > 0 ? BombWarn : BombIdle, p.x, p.y, 1, p.t / 60.f); });
        each(BEE_BOMB_BIT, [&](const BeePiece &p) {
            a.at((p.pink ? StingerPinkA : StingerA) + int(p.h) % 3, p.x, p.y, 1, -1, false, -p.angle);
        });
        each(BEE_BRIEFCASE, [&](const BeePiece &p) {
            a.at(p.h > 0 ? CaseB : CaseA, p.x, p.y, p.facing ? -1.f : 1.f, p.t / 60.f);
        });
        each(BEE_TRIANGLE, [&](const BeePiece &p) {
            // tras cada rafaga las puntas se erizan
            const bool shooting = p.h < 10;
            a.at(shooting ? TriangleShoot : Triangle, p.x, p.y, 1, shooting ? p.h / 60.f : p.t / 60.f, false, -p.angle);
        });
        // la abeja escupida mira a la izquierda; hacia la derecha va en espejo
        each(BEE_SPIT, [&](const BeePiece &p) {
            a.at(Spit, p.x, p.y, p.facing ? -1.f : 1.f, p.t / 60.f, false, p.facing ? -p.angle : 180 - p.angle);
        });
        each(BEE_BOLT, [&](const BeePiece &p) {
            a.at(Punch, p.x, p.y, p.facing ? -1.f : 1.f, p.t / 60.f, false, 90 - p.angle);
        });
    }

    // Projectiles: bombas que revientan (en Steam `bee_bomb_explode` va en Projectiles).
    void bomb_blasts() const
    {
        for (int i = 0; i < v.n_fx; ++i)
        {
            const BeeFx &f = v.fx[i];
            if (f.kind == 1) once(BombBlast, f.x, f.y, 1, f.t / 60.f);
        }
    }

    void puffs() const
    {
        for (int i = 0; i < v.n_fx; ++i)
        {
            const BeeFx &f = v.fx[i];
            if (f.kind == 5) once(Puff, f.x, f.y, 1, f.t / 60.f, false, f.variant * 1.4f);
        }
    }
};
}
