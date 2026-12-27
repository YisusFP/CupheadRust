// Enemigos, monedas y efectos de Funhouse Frazzle: que clip toca a cada pieza que manda el core (pieces.rs) y en que
// SortingLayer y sortingOrder la dibuja Unity.
#include "render_funhouse.h"
#include <algorithm>
#include <cmath>

namespace funhouse
{
namespace
{
using namespace funhouse_art;

struct Layers
{
    Queue &out;
    const FunhousePiece &p;

    // Capa de la pieza: (dx, dy) es la posicion del hijo antes de la escala del padre.
    void put(uint8_t layer, int order, int clip, float dx = 0, float dy = 0, float turn = 0, float scale = 1,
             Blend blend = NORMAL) const
    {
        out.add({layer, int16_t(order), uint16_t(clip), p.t, p.x + dx * p.sx, p.y + dy * p.sy, p.sx * scale,
                 p.sy * scale, p.rot + turn, p.lit != 0, blend});
    }
};

void toys(const Layers &l)
{
    const FunhousePiece &p = l.p;
    switch (p.kind)
    {
    case FH_DUCK:
        if (p.act == 0 || p.act == 3)
        {
            l.put(PROJECTILES, -50, p.act ? BigDeath : BigDuck, -68, 227);
            l.put(ENEMIES, 4, p.act ? BigTireDeath : BigTire, -68, 227);
        }
        else
            l.put(ENEMIES, 50, p.act == 1 ? SmallDuck : PinkDuck, 0, 91);
        break;
    case FH_CAR:
    {
        const int body = CarA + (p.act & 3) * (CarB - CarA);
        l.put(PROJECTILES, 5, body, 0, 124);
        l.put(PROJECTILES, 6, body + (DomeA - CarA), 0, 124, 0, 1, SCREEN);
        break;
    }
    case FH_ROCKET:
    {
        const float turn = float(clips[RocketTurn].count) / clips[RocketTurn].fps;
        const int body = !p.act ? RocketIdle : p.t < turn ? RocketTurn : RocketSpin;
        l.put(ENEMIES, 39, RocketWheel, -.1f, 86.2f);
        l.put(ENEMIES, 40, body, 0, 80.3f);
        break;
    }
    default: break;
    }
}

// La cabeza sale por detras de la caja; de los sombreros solo el izquierdo pasa por delante, y la cara de la caja
// (BoxFront, ya recortada en el atlas) lo tapa.
void jack_box(const Layers &l)
{
    static const int EYES[] = {BoxEyeSpin, BoxEyeUp, BoxEyeLeft, BoxEyeDown, BoxEyeRight};
    static const int HATS[] = {HatTop, HatLeft, HatBottom, HatRight};
    static const int SHOTS[] = {ShotTop, ShotLeft, ShotBottom, ShotRight, ShotIdle, ShotAim, ShotMove};
    const FunhousePiece &p = l.p;
    switch (p.kind)
    {
    case FH_BOX:
        l.put(ENEMIES, 50, Box);
        l.put(ENEMIES, 53, BoxFront);
        l.put(ENEMIES, 54, BoxHole);
        break;
    case FH_BOX_EYE: l.put(ENEMIES, 55, EYES[std::min<int>(p.act, 4)]); break;
    case FH_BOX_HAT: l.put(ENEMIES, p.act == 1 ? 52 : 48, HATS[p.act & 3]); break;
    case FH_BOX_HEAD: l.put(ENEMIES, p.act == 1 ? 5 : -5, BoxHead); break;
    case FH_BOX_SHOT:
    {
        // Projectile_Move usa el hijo "Sprite", con flipX
        const int act = std::min<int>(p.act, 6);
        FunhousePiece mirrored = p;
        if (act == 6)
            mirrored.sx = -p.sx;
        Layers{l.out, mirrored}.put(PROJECTILES, 10, SHOTS[act]);
        break;
    }
    default: break;
    }
}

void cannon(const Layers &l)
{
    const FunhousePiece &p = l.p;
    if (p.kind == FH_CANNON)
    {
        const int barrels = Turn1Barrel1 + std::min<int>(p.act, 5);
        l.put(ENEMIES, 8, barrels, 0, -7);
        l.put(ENEMIES, 9, barrels + (Turn1Barrel2 - Turn1Barrel1), 0, -7);
    }
    else if (p.kind == FH_CANNON_FACE)
        l.put(ENEMIES, 10, (p.var ? StarBIdle : StarAIdle) + std::min<int>(p.act, 2));
    else
        l.put(ENEMIES, 0, StarShot);
}

void tuba(const Layers &l)
{
    const FunhousePiece &p = l.p;
    // Tuba (1), (4) y (3) de la escena: 0, -1 y -2
    const int order = -int(p.id & 0xff);
    if (p.kind == FH_TUBA_FX)
        l.put(PROJECTILES, 100, p.act ? TubaFxB : TubaFxA, -274, 157);
    else if (p.kind == FH_NOTE)
    {
        static const int NOTES[] = {NoteBW, NoteA1, NoteA2, NoteA3, NoteEnd};
        l.put(PROJECTILES, 0, NOTES[std::min<int>(p.act, 4)], 0, 0, 0, 1, CUT);
    }
    else
    {
        static const int POSES[] = {TubaIdle, TubaAnti, TubaAttack, TubaFinish, TubaDeath};
        l.put(ENEMIES, order, POSES[std::min<int>(p.act, 4)]);
        if (p.act < 4)
            return;
        l.put(EFFECTS, 0, TubaSmoke1, 18, -122.8f);
        l.put(EFFECTS, 0, TubaSmoke2, 18, -122.8f);
        l.put(EFFECTS, 0, TubaSmoke3, 198, 153);
        l.put(EFFECTS, 0, TubaSmoke4, -194, -132);
    }
}

void wall(const Layers &l)
{
    const FunhousePiece &p = l.p;
    const bool second = (p.id & 0xff) >= (p.kind == FH_WALL_HORN ? 2 : 1);
    const float x = second ? 129.f : 127.f, y = second ? -2.f : -7.f;
    switch (p.kind)
    {
    case FH_WALL:
    {
        static const int BODY[] = {WallClosed,    TopOpening, TopOpen,       TopClosing,
                                   BottomOpening, BottomOpen, BottomClosing, WallDead};
        const int act = std::min<int>(p.act, 7);
        l.put(DEFAULT, 10, BODY[act], x, y);
        if (act == 2 || act == 5)
        {
            l.put(FOREGROUND, 0, act == 2 ? TopCover : BottomCover, x, y);
            l.put(FOREGROUND, 2, act == 2 ? TopTeeth : BottomTeeth, x, y);
        }
        else if (act == 7)
            l.put(EFFECTS, 50, WallDeadCover, x, y);
        break;
    }
    case FH_WALL_EYE: l.put(second ? DEFAULT : ENEMIES, second ? 20 : 30, p.act ? EyeHit : EyeIdle); break;
    case FH_WALL_HORN:
        if (p.act)
            l.put(FOREGROUND, 100, HornBottom, 60, -274);
        else
            l.put(FOREGROUND, 100, HornTop, 57, 303);
        break;
    case FH_WALL_SIGN:
        if (p.act)
            l.put(DEFAULT, 20, SignBottom, -244, -102);
        else
            l.put(DEFAULT, 20, SignTop, -239, 79);
        break;
    case FH_TONGUE:
    {
        const int clip = p.act == 0 ? TongueIn : p.act == 1 ? Tongue : TongueOut;
        l.put(DEFAULT, 0, clip + (TongueShadow - Tongue));
        l.put(ENEMIES, 0, clip);
        break;
    }
    default: break;
    }
}

// `act` = fx.rs
void effect(const Layers &l)
{
    const FunhousePiece &p = l.p;
    switch (p.act)
    {
    case 1: l.put(HONKS, 0, HonkA + p.var % 3); break;
    case 2: l.put(FOREGROUND, 105, HornFxA + (p.var & 1)); break;
    case 3: // un humo por boca: Smoke_FX_Straight a 0 y 90 grados, Smoke_FX_Diag a +-45
        l.put(ENEMIES, 5, BarrelSmoke, 0, 0, p.var ? 45.f : 0.f);
        l.put(ENEMIES, 5, BarrelSmoke, 0, 0, p.var ? -45.f : 90.f);
        break;
    case 4: l.put(EFFECTS, 2, Pop1 + p.var % 3, 0, 0, 0, 1.25f); break;
    case 5: l.put(EFFECTS, 50, RocketFlash); break;
    case 6: l.put(EFFECTS, 30, RocketSmoke); break;
    case 7: l.put(EFFECTS, 20, RocketLines); break;
    case 8: l.put(EFFECTS, 10, RocketMiniA + p.var % 3); break;
    case 9: l.put(EFFECTS, 0, BlastA + p.var % 3); break;
    case 10: l.put(EFFECTS, 1, Lightning); break;
    case 11: l.put(EFFECTS, 2, StarsA + (p.var & 1)); break;
    default: break;
    }
}
} // namespace

void queue_pieces(const FunhouseEnemyView &v, Queue &out)
{
    for (uint32_t i = 0; i < v.count && i < FUNHOUSE_MAX_PIECES; ++i)
    {
        const FunhousePiece &p = v.items[i];
        const Layers l{out, p};
        if (p.kind == FH_SWITCH)
        {
            l.put(DEFAULT, 0, p.act == 0 ? CardIdle : p.act == 1 ? CardUp : CardSlow);
            l.put(DEFAULT, 1, CardStars);
        }
        else if (p.kind == FH_COIN)
            l.put(DEFAULT, 0, p.act ? CoinDeath : CoinIdle);
        else if (p.kind <= FH_ROCKET)
            toys(l);
        else if (p.kind == FH_JACK)
        {
            static const int POSES[] = {JackGreenA, JackGreenAB, JackGreenB, JackGreenBA,
                                        JackPinkA, JackPinkAB, JackPinkB, JackPinkBA};
            l.put(ENEMIES, 100, POSES[p.act & 7]);
        }
        else if (p.kind <= FH_BOX_SHOT)
            jack_box(l);
        else if (p.kind <= FH_STAR)
            cannon(l);
        else if (p.kind <= FH_NOTE)
            tuba(l);
        else if (p.kind <= FH_TONGUE)
            wall(l);
        else if (p.kind == FH_KISS)
            l.put(PROJECTILES, 100, Kiss);
        else
            effect(l);
    }
    std::stable_sort(out.items, out.items + out.n, [](const Item &a, const Item &b) {
        return a.layer != b.layer ? a.layer < b.layer : a.order < b.order;
    });
}
} // namespace funhouse
